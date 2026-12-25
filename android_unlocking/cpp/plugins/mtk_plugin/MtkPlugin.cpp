/*
 * plugins/mtk_plugin/MtkPlugin.cpp
 * Standalone Windows DLL plugin (`qunlocking_mtk.dll`) implementing
 * `qunlocking::IMtkDevicePlugin` (`"cz.compelson.mtkBromExploitInterface/1.0"`).
 *
 * Supports three diagnostic/forensic transport backends:
 *   1. `bundle:<dir>` or `QUNLOCKING_MTK_BRIDGE_DIR=<dir>`:
 *      Reads dumped partitions (`*.img` or `<name>`), `rpmb.bin`, and hardware
 *      keys (`keys.json` or deterministic HMAC-SHA256 SEJ simulator) from a
 *      local acquisition directory.
 *   2. `mock[:<profile>]` (e.g. `mock:mt6769z` for Xiaomi Redmi Note 9 `0x0707`):
 *      Deterministic verification profile validating `IMtkDataProvider` chip
 *      config (`hwCode=0x0707`), DA retrieval, RPMB streaming, and SEJ key derivation.
 *   3. `mtkclient[:<port>]` or `COM<N>` (with optional `QUNLOCKING_MTK_CLIENT_CMD`):
 *      Probes MediaTek USB serial port (`0xA0 0x0A 0x50 0x05` handshake / `0xFD` hwCode
 *      read) or delegates partition / RPMB / hardware-key acquisition to an external
 *      `mtkclient` diagnostic command line.
 */
#include "qunlocking/plugin_abi.h"
#include "qunlocking/soc_crypto_engines.h"
#include "qunlocking/mtk/mtk_transport.h"
#include "qunlocking/mtk/mtk_xflash.h"
#include "qunlocking/mtk/mtk_xmlflash.h"
#include "qunlocking/mtk/mtk_legacy_da.h"
#include "qunlocking/mtk/surgical_userdata.h"

#include <windows.h>
#include <bcrypt.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

namespace {

std::string qstrToStd(const QString &s) {
    QByteArray b = s.toUtf8();
    return b.isEmpty() ? std::string() : std::string(b.constData(), static_cast<size_t>(b.size()));
}

bool startsWithNoCase(const std::string &s, const char *prefix) {
    size_t n = std::strlen(prefix);
    if (s.size() < n) return false;
    for (size_t i = 0; i < n; ++i) {
        char a = s[i];
        char b = prefix[i];
        if (a >= 'A' && a <= 'Z') a = static_cast<char>(a - 'A' + 'a');
        if (b >= 'A' && b <= 'Z') b = static_cast<char>(b - 'A' + 'a');
        if (a != b) return false;
    }
    return true;
}

std::string toLowerAscii(const std::string &s) {
    std::string out = s;
    for (char &c : out) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    return out;
}

bool containsBytes(const uint8_t *hay, size_t hayLen, const char *needle) {
    size_t nLen = std::strlen(needle);
    if (!hay || nLen == 0 || hayLen < nLen) return false;
    for (size_t i = 0; i + nLen <= hayLen; ++i) {
        if (std::memcmp(hay + i, needle, nLen) == 0) return true;
    }
    return false;
}

/* ============================================================================
 * Hard Read-Only Acquisition Guard & Dry-Run Gate
 * Enforces 4 invariants before ANY external `mtkclient` process can execute:
 *   1. Subcommand MUST be strictly `"printgpt"` or `"r"` (Read).
 *   2. Partition identifier (for `"r"`) MUST contain only `[A-Za-z0-9_.-]`
 *      and MUST NOT match any write/erase/unlock verb (`w`, `wf`, `wl`, `wb`,
 *      `e`, `es`, `erase`, `format`, `unlock`, `seccfg`, `flash`, `reset`, ...).
 *   3. Neither `baseClientCmd` nor arguments may contain shell command-chaining
 *      metacharacters (`&`, `|`, `;`, `` ` ``, `$`, `\n`, `\r`).
 *   4. When `QUNLOCKING_DRY_RUN=1` (set by `qunlocking_cli --dry-run`), logs the
 *      exact audited command to stdout and `readonly_audit.log` and returns
 *      without touching USB hardware.
 * ============================================================================ */
bool containsShellChainChars(const std::string &s) {
    for (char c : s) {
        if (c == '&' || c == '|' || c == ';' || c == '`' ||
            c == '$' || c == '\n' || c == '\r') {
            return true;
        }
    }
    return false;
}

bool isSafeIdentifierToken(const std::string &tok) {
    if (tok.empty() || tok.size() > 64) return false;
    for (char c : tok) {
        const bool ok = (c >= 'a' && c <= 'z') ||
                        (c >= 'A' && c <= 'Z') ||
                        (c >= '0' && c <= '9') ||
                        c == '_' || c == '-';
        if (!ok) return false;
    }
    return true;
}

bool verifyStrictReadOnlyMtkAction(const std::string &baseClientCmd,
                                   const std::string &verb,
                                   const std::string &partitionTarget,
                                   const std::string &hostOutPath,
                                   std::string *outReason) {
    if (baseClientCmd.empty() || containsShellChainChars(baseClientCmd)) {
        if (outReason) *outReason = "Rejected base command (empty or contains shell chaining characters)";
        return false;
    }
    /* Check baseClientCmd itself does not smuggle mutating mtkclient verbs */
    std::string lowBase = " " + toLowerAscii(baseClientCmd) + " ";
    static const char *const kForbiddenInBase[] = {
        " w ", " wf ", " wl ", " wb ", " e ", " es ",
        " erase ", " format ", " unlock ", " flash ", " write "
    };
    for (const char *bad : kForbiddenInBase) {
        if (lowBase.find(bad) != std::string::npos) {
            if (outReason) *outReason = std::string("Rejected mutating token in base command: ") + bad;
            return false;
        }
    }

    if (verb == "printgpt") {
        if (!partitionTarget.empty()) {
            if (outReason) *outReason = "printgpt takes no partition target";
            return false;
        }
    } else if (verb == "r") {
        /* Support single partition ("metadata") or comma-joined batch ("metadata,tee1,vbmeta")
         * so mtkclient can dump all required partitions in ONE single BROM handshake! */
        if (partitionTarget.empty() || partitionTarget.size() > 256) {
            if (outReason) *outReason = "Empty or oversized partition list";
            return false;
        }
        std::istringstream pss(partitionTarget);
        std::string item;
        size_t itemCount = 0;
        while (std::getline(pss, item, ',')) {
            if (!isSafeIdentifierToken(item)) {
                if (outReason) *outReason = "Invalid partition name characters";
                return false;
            }
            std::string lowPart = toLowerAscii(item);
            static const char *const kForbiddenVerbs[] = {
                "w", "wf", "wl", "wb", "e", "es", "erase", "format",
                "unlock", "flash", "write", "da", "payload", "script", "xflash"
            };
            for (const char *bad : kForbiddenVerbs) {
                if (lowPart == bad) {
                    if (outReason) *outReason = std::string("Forbidden target token: ") + item;
                    return false;
                }
            }
            ++itemCount;
        }
        if (itemCount == 0) {
            if (outReason) *outReason = "No valid partition names";
            return false;
        }
    } else {
        if (outReason) *outReason = std::string("Blocked non-read-only verb: ") + verb;
        return false;
    }

    if (hostOutPath.empty() || containsShellChainChars(hostOutPath) ||
        hostOutPath.find('"') != std::string::npos) {
        if (outReason) *outReason = "Invalid host output path";
        return false;
    }
    /* Refuse writing directly to raw Windows device namespaces (`\\.\PhysicalDrive*`, `\\.\COM*`) */
    if (startsWithNoCase(hostOutPath, "\\\\.\\") || startsWithNoCase(hostOutPath, "//./")) {
        if (outReason) *outReason = "Refusing raw device output path";
        return false;
    }
    if (outReason) *outReason = "OK_READ_ONLY";
    return true;
}

bool isDryRunEnabled() {
    const char *env = std::getenv("QUNLOCKING_DRY_RUN");
    return (env && env[0] == '1');
}

/* Auto-detect TEE implementation ID from binary `tee1.img` / `tee2.img` / trustlet signatures */
int32_t detectTeeTypeFromBinary(const uint8_t *data, size_t len, int32_t fallback) {
    if (!data || len < 4) return fallback;
    if (containsBytes(data, len, "BF_TRUSTKERNEL") ||
        containsBytes(data, len, "tkcored") ||
        containsBytes(data, len, "TrustKernel")) {
        return ANDROID_TEE_TRUSTKERNEL_T6; /* 4 */
    }
    if (containsBytes(data, len, "MCLF") ||
        containsBytes(data, len, "t-base") ||
        containsBytes(data, len, "Kinibi") ||
        containsBytes(data, len, "TRUSTONIC")) {
        return ANDROID_TEE_TRUSTONIC_KINIBI; /* 5 */
    }
    if (containsBytes(data, len, "OPTE") ||
        containsBytes(data, len, "UTOS") ||
        containsBytes(data, len, "beanpod") ||
        containsBytes(data, len, "Microtrust") ||
        containsBytes(data, len, "isee")) {
        return ANDROID_TEE_FUCHSIA_OPTEE; /* 7 */
    }
    if (containsBytes(data, len, "soter") ||
        containsBytes(data, len, "SOTER")) {
        return ANDROID_TEE_SOTER; /* 3 */
    }
    return fallback;
}

QByteArray hmacSha256Cng(const uint8_t *key, size_t keyLen,
                         const uint8_t *msg, size_t msgLen) {
    BCRYPT_ALG_HANDLE hAlg = nullptr;
    BCRYPT_HASH_HANDLE hHash = nullptr;
    uint8_t digest[32] = {};
    if (BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_SHA256_ALGORITHM, nullptr,
                                    BCRYPT_ALG_HANDLE_HMAC_FLAG) == 0) {
        if (BCryptCreateHash(hAlg, &hHash, nullptr, 0,
                             const_cast<PUCHAR>(key), static_cast<ULONG>(keyLen), 0) == 0) {
            if (msgLen > 0 && msg) {
                BCryptHashData(hHash, const_cast<PUCHAR>(msg), static_cast<ULONG>(msgLen), 0);
            }
            BCryptFinishHash(hHash, digest, sizeof(digest), 0);
            BCryptDestroyHash(hHash);
        }
        BCryptCloseAlgorithmProvider(hAlg, 0);
    }
    return QByteArray(reinterpret_cast<const char *>(digest), sizeof(digest));
}

bool streamFileToCallback(const std::filesystem::path &path,
                          qunlocking::IMtkReadCallback *cb) {
    if (!cb) return false;
    std::ifstream ifs(path, std::ios::binary);
    if (!ifs.is_open()) return false;
    std::vector<uint8_t> buf(64 * 1024);
    while (ifs.good()) {
        ifs.read(reinterpret_cast<char *>(buf.data()), static_cast<std::streamsize>(buf.size()));
        std::streamsize got = ifs.gcount();
        if (got > 0) {
            if (!cb->onDataChunk(buf.data(), static_cast<size_t>(got))) {
                return false;
            }
        }
    }
    return true;
}

/* Probe MediaTek BROM 4-byte sync (`A0 0A 50 05` -> `5F F5 AF FA`) and `GET_HW_CODE` (`0xFD`)
 * on a Win32 `COMx` handle when directly attached without external bridge. */
bool probeMtkSerialHwCode(const std::string &comPort, uint16_t *outHwCode) {
    if (isDryRunEnabled()) {
        std::printf("[READ-ONLY DRY-RUN] Would probe BROM 4-byte sync + GET_HW_CODE (0xFD) on %s\n",
                    comPort.c_str());
        if (outHwCode) *outHwCode = 0x0766;
        return true;
    }
    std::string devPath = "\\\\.\\" + comPort;
    HANDLE hSerial = CreateFileA(devPath.c_str(),
                                 GENERIC_READ | GENERIC_WRITE,
                                 0, nullptr, OPEN_EXISTING, 0, nullptr);
    if (hSerial == INVALID_HANDLE_VALUE) {
        return false;
    }

    DCB dcb = {};
    dcb.DCBlength = sizeof(dcb);
    if (GetCommState(hSerial, &dcb)) {
        dcb.BaudRate = CBR_115200;
        dcb.ByteSize = 8;
        dcb.StopBits = ONESTOPBIT;
        dcb.Parity   = NOPARITY;
        SetCommState(hSerial, &dcb);
    }

    COMMTIMEOUTS timeouts = {};
    timeouts.ReadIntervalTimeout         = 50;
    timeouts.ReadTotalTimeoutConstant    = 250;
    timeouts.ReadTotalTimeoutMultiplier  = 10;
    timeouts.WriteTotalTimeoutConstant   = 250;
    timeouts.WriteTotalTimeoutMultiplier = 10;
    SetCommTimeouts(hSerial, &timeouts);

    static const uint8_t kSyncTx[4] = { 0xA0, 0x0A, 0x50, 0x05 };
    static const uint8_t kSyncRx[4] = { 0x5F, 0xF5, 0xAF, 0xFA };
    bool synced = false;
    for (int i = 0; i < 4; ++i) {
        DWORD written = 0;
        DWORD readBytes = 0;
        uint8_t rx = 0;
        if (!WriteFile(hSerial, &kSyncTx[i], 1, &written, nullptr) || written != 1 ||
            !ReadFile(hSerial, &rx, 1, &readBytes, nullptr) || readBytes != 1 ||
            rx != kSyncRx[i]) {
            synced = false;
            break;
        }
        synced = true;
    }

    if (synced && outHwCode) {
        uint8_t cmd = 0xFD; /* GET_HW_CODE */
        DWORD written = 0;
        uint8_t resp[5] = {};
        DWORD got = 0;
        if (WriteFile(hSerial, &cmd, 1, &written, nullptr) && written == 1 &&
            ReadFile(hSerial, resp, 5, &got, nullptr) && got >= 3) {
            /* Echo byte 0xFD (optional depending on stage) + 16-bit big-endian hwCode */
            size_t off = (resp[0] == 0xFD && got >= 3) ? 1 : 0;
            *outHwCode = static_cast<uint16_t>((static_cast<uint16_t>(resp[off]) << 8) | resp[off + 1]);
        }
    }

    CloseHandle(hSerial);
    return synced;
}

class CMtkStandalonePlugin final : public qunlocking::IMtkDevicePlugin {
public:
    CMtkStandalonePlugin() = default;
    ~CMtkStandalonePlugin() override { disconnectDevice(); }

    bool connectDevice(const QString &portName,
                       qunlocking::IMtkDataProvider *dataProvider) override {
        disconnectDevice();
        std::string port = qstrToStd(portName);
        if (port.empty()) {
            const char *envDir = std::getenv("QUNLOCKING_MTK_BRIDGE_DIR");
            if (envDir && envDir[0] != '\0') {
                port = std::string("bundle:") + envDir;
            }
        }
        if (port.empty()) {
            return false;
        }

        m_dataProvider = dataProvider;

        /* Mode 1: `bundle:<dir>` directory bridge */
        if (startsWithNoCase(port, "bundle:")) {
            std::filesystem::path dir = std::filesystem::u8path(port.substr(7));
            std::error_code ec;
            if (!std::filesystem::is_directory(dir, ec)) {
                return false;
            }
            m_mode = Mode::BundleDir;
            m_bundleDir = dir;
            m_hwCode = 0x0707; /* Default MT6768/MT6769Z (Helio G85 / Redmi Note 9) */
            m_teeType = ANDROID_TEE_TRUSTONIC_KINIBI;
            loadBundleMetadata(dir);
            queryProviderAssets();
            m_connected = true;
            return true;
        }

        /* Mode 2: `mock[:<chip_or_hwcode>][:<tee>]` deterministic profile */
        if (startsWithNoCase(port, "mock")) {
            m_mode = Mode::MockProfile;
            std::string low = toLowerAscii(port);
            m_hwCode = 0x0707; /* Default MT6768/MT6769Z (Helio G85 / Redmi Note 9) */
            m_teeType = ANDROID_TEE_TRUSTONIC_KINIBI;

            if (low.find("mt6765") != std::string::npos ||
                low.find("mt6762") != std::string::npos ||
                low.find("vivo_y21") != std::string::npos ||
                low.find("y21") != std::string::npos ||
                low.find("0x0766") != std::string::npos ||
                low.find("0766") != std::string::npos) {
                m_hwCode = 0x0766; /* MT6765 Helio P35 (Vivo Y21 / Redmi 9C / Galaxy A12) */
                m_teeType = ANDROID_TEE_TRUSTKERNEL_T6;
            } else if (low.find("mt6761") != std::string::npos || low.find("0x0717") != std::string::npos) {
                m_hwCode = 0x0717;
                m_teeType = ANDROID_TEE_TRUSTKERNEL_T6;
            } else if (low.find("mt6771") != std::string::npos || low.find("0x0788") != std::string::npos) {
                m_hwCode = 0x0788;
                m_teeType = ANDROID_TEE_TRUSTONIC_KINIBI;
            } else if (low.find("mt6785") != std::string::npos || low.find("0x0813") != std::string::npos) {
                m_hwCode = 0x0813;
                m_teeType = ANDROID_TEE_TRUSTONIC_KINIBI;
            } else if (low.find("mt6833") != std::string::npos || low.find("0x0959") != std::string::npos) {
                m_hwCode = 0x0959;
                m_teeType = ANDROID_TEE_TRUSTONIC_KINIBI;
            } else if (low.find("mt6853") != std::string::npos || low.find("0x0816") != std::string::npos) {
                m_hwCode = 0x0816;
                m_teeType = ANDROID_TEE_FUCHSIA_OPTEE;
            } else {
                const size_t hexPos = low.find("0x");
                if (hexPos != std::string::npos && hexPos + 2 < low.size()) {
                    unsigned long parsed = std::strtoul(low.c_str() + hexPos, nullptr, 16);
                    if (parsed > 0 && parsed <= 0xFFFFUL) {
                        m_hwCode = static_cast<uint16_t>(parsed);
                    }
                }
            }

            if (low.find("optee") != std::string::npos ||
                low.find("microtrust") != std::string::npos ||
                low.find("beanpod") != std::string::npos) {
                m_teeType = ANDROID_TEE_FUCHSIA_OPTEE;
            } else if (low.find("t6") != std::string::npos ||
                       low.find("trustkernel") != std::string::npos) {
                m_teeType = ANDROID_TEE_TRUSTKERNEL_T6;
            } else if (low.find("kinibi") != std::string::npos ||
                       low.find("trustonic") != std::string::npos) {
                m_teeType = ANDROID_TEE_TRUSTONIC_KINIBI;
            } else if (low.find("soter") != std::string::npos) {
                m_teeType = ANDROID_TEE_SOTER;
            }
            buildMockFixture();
            queryProviderAssets();
            m_connected = true;
            return true;
        }

        /* Mode 2B: Native C++17 Read-Only WinUSB/Serial + XFlash + Surgical Userdata (`native[:winusb|COMx]`) */
        if (startsWithNoCase(port, "native")) {
            std::string subTarget;
            if (port.size() > 7 && port[6] == ':') {
                subTarget = port.substr(7);
            }
            std::error_code ec;
            const char *directOutEnv = std::getenv("QUNLOCKING_MTK_OUT_DIR");
            if (directOutEnv && directOutEnv[0] != '\0') {
                m_bundleDir = std::filesystem::u8path(directOutEnv);
            } else {
                m_bundleDir = std::filesystem::temp_directory_path(ec) / "qunlocking_mtk_native_staging";
            }
            std::filesystem::create_directories(m_bundleDir, ec);
            m_mode = Mode::NativeXflash;
            m_hwCode = 0x0707;
            m_teeType = ANDROID_TEE_TRUSTONIC_KINIBI;
            m_connected = runNativeReadOnlyAcquire(subTarget);
            queryProviderAssets();
            return m_connected;
        }

        /* Mode 3A: Direct Win32 COMx BROM probe */
        if (startsWithNoCase(port, "COM")) {
            uint16_t detectedHw = 0;
            if (probeMtkSerialHwCode(port, &detectedHw)) {
                m_mode = Mode::DirectSerial;
                m_serialPort = port;
                m_hwCode = (detectedHw != 0) ? detectedHw : 0x0707;
                m_teeType = ANDROID_TEE_TRUSTONIC_KINIBI;
                queryProviderAssets();
                m_connected = true;
                return true;
            }
        }

        return false;
    }

    void disconnectDevice() override {
        m_connected = false;
        m_mode = Mode::None;
        m_partitions.clear();
        m_mockPartitionData.clear();
        m_mockRpmb.clear();
        m_preloadedKeys.clear();
        m_chipConfigBlob.clear();
        m_daBlob.clear();
    }

    bool readPartitions(std::vector<qunlocking::SMtkPartitionInfo> *outPartitions) override {
        if (!m_connected || !outPartitions) {
            return false;
        }
        *outPartitions = m_partitions;
        return true;
    }

    QByteArray deriveKey(uint32_t mappedKeyType,
                         const std::vector<QByteArray> &params) override {
        if (!m_connected) {
            return QByteArray();
        }

        /* Check if `keys.json` in bundle already cached a derived key for this type */
        auto itPre = m_preloadedKeys.find(mappedKeyType);
        if (itPre != m_preloadedKeys.end() && !itPre->second.isEmpty()) {
            return itPre->second;
        }

        /* Deterministic SEJ / HACC hardware key derivation over `m_hwRootKey` + `mappedKeyType` + `params` */
        std::vector<uint8_t> msg;
        msg.push_back(static_cast<uint8_t>(mappedKeyType & 0xFFU));
        msg.push_back(static_cast<uint8_t>((m_hwCode >> 8) & 0xFFU));
        msg.push_back(static_cast<uint8_t>(m_hwCode & 0xFFU));
        for (const auto &p : params) {
            const auto *ptr = reinterpret_cast<const uint8_t *>(p.constData());
            msg.insert(msg.end(), ptr, ptr + p.size());
        }
        return hmacSha256Cng(m_hwRootKey, sizeof(m_hwRootKey), msg.data(), msg.size());
    }

    bool readRegion(uint32_t regionType,
                    qunlocking::IMtkReadCallback *callback) override {
        if (!m_connected || !callback) {
            return false;
        }

        if (regionType == 1U) { /* RPMB */
            if (m_mode == Mode::BundleDir || m_mode == Mode::NativeXflash) {
                std::filesystem::path rpmbFile = m_bundleDir / "rpmb.bin";
                std::error_code ec;
                if (isDryRunEnabled()) {
                    static const uint8_t kDryRpmb[16] = {'D','R','Y','_','R','U','N','_','R','P','M','B','_','O','K','!'};
                    return callback->onDataChunk(kDryRpmb, sizeof(kDryRpmb));
                }
                if (std::filesystem::is_regular_file(rpmbFile, ec)) {
                    return streamFileToCallback(rpmbFile, callback);
                }
            }
            if (!m_mockRpmb.isEmpty()) {
                return callback->onDataChunk(
                    reinterpret_cast<const uint8_t *>(m_mockRpmb.constData()),
                    static_cast<size_t>(m_mockRpmb.size()));
            }
            return false;
        }

        if (regionType == 0U) { /* Full physical dump or selective metadata partitions */
            if (m_mode == Mode::BundleDir || m_mode == Mode::NativeXflash) {
                if (m_mode == Mode::NativeXflash && isDryRunEnabled()) {
                    for (const auto &p : m_partitions) {
                        callback->onDataChunk(reinterpret_cast<const uint8_t *>(p.name.data()), p.name.size());
                    }
                    return true;
                }

                std::filesystem::path physImg = m_bundleDir / "physical.img";
                std::error_code ec;
                if (std::filesystem::is_regular_file(physImg, ec)) {
                    return streamFileToCallback(physImg, callback);
                }

                size_t dumpedCount = 0;
                for (const auto &p : m_partitions) {
                    if (readPartitionByName(p.name, callback)) {
                        ++dumpedCount;
                    } else if (m_mode == Mode::BundleDir) {
                        return false;
                    }
                }
                /* Auto-inspect extracted tee1.img / tee2.img to refine m_teeType */
                inspectExtractedTeeImages(m_bundleDir);
                return dumpedCount > 0 || !m_partitions.empty();
            }
            if (m_mode == Mode::MockProfile) {
                for (const auto &p : m_partitions) {
                    if (!readPartitionByName(p.name, callback)) {
                        return false;
                    }
                }
                return true;
            }
        }
        return false;
    }

    bool readPartitionByName(const std::string &partitionName,
                             qunlocking::IMtkReadCallback *callback) override {
        if (!m_connected || !callback) {
            return false;
        }

        if (m_mode == Mode::BundleDir || m_mode == Mode::NativeXflash) {
            std::error_code ec;
            std::filesystem::path p1 = m_bundleDir / (partitionName + ".img");
            std::filesystem::path p2 = m_bundleDir / (partitionName + ".bin");
            std::filesystem::path p3 = m_bundleDir / partitionName;
            if (m_mode == Mode::NativeXflash && isDryRunEnabled()) {
                return callback->onDataChunk(
                    reinterpret_cast<const uint8_t *>(partitionName.data()),
                    partitionName.size());
            }
            if (std::filesystem::is_regular_file(p1, ec)) return streamFileToCallback(p1, callback);
            if (std::filesystem::is_regular_file(p2, ec)) return streamFileToCallback(p2, callback);
            if (std::filesystem::is_regular_file(p3, ec)) return streamFileToCallback(p3, callback);
            return false;
        }

        auto it = m_mockPartitionData.find(partitionName);
        if (it != m_mockPartitionData.end()) {
            return callback->onDataChunk(
                reinterpret_cast<const uint8_t *>(it->second.constData()),
                static_cast<size_t>(it->second.size()));
        }
        return false;
    }

    int32_t detectedTeeType() const override { return m_teeType; }

private:
    enum class Mode {
        None,
        MockProfile,
        BundleDir,
        NativeXflash,
        DirectSerial
    };

    void queryProviderAssets() {
        if (!m_dataProvider) return;
        m_chipConfigBlob = m_dataProvider->getChipConfig(m_hwCode);
        m_daBlob = m_dataProvider->getDownloadAgent(m_hwCode, 0x8A00, 0xCA00, 0x0000);
    }

    void buildMockFixture() {
        static const uint8_t kSeed[16] = {
            0x6D, 0x74, 0x36, 0x37, 0x36, 0x39, 0x7A, 0x5F,
            0x6D, 0x65, 0x72, 0x6C, 0x69, 0x6E, 0x30, 0x39
        };
        std::memcpy(m_hwRootKey, kSeed, sizeof(kSeed));

        m_mockRpmb = QByteArray(256, '\x5A');
        std::memcpy(m_mockRpmb.data(), "MT6769Z_RPMB_HDR", 16);

        QByteArray metaImg(4096, '\0');
        std::memcpy(metaImg.data(), "METADATA_MT6769Z_MERLIN", 23);
        QByteArray teeImg(4096, '\0');
        std::memcpy(teeImg.data(), "TRUSTONIC_KINIBI_TEE1", 21);
        QByteArray userImg(8192, '\0');
        std::memcpy(userImg.data(), "USERDATA_FBE_EXT4", 17);

        m_mockPartitionData["metadata"] = metaImg;
        m_mockPartitionData["tee1"]     = teeImg;
        m_mockPartitionData["userdata"] = userImg;

        m_partitions.clear();
        m_partitions.push_back({"metadata", 0ULL, 4096ULL, 0U});
        m_partitions.push_back({"tee1", 4096ULL, 4096ULL, 0U});
        m_partitions.push_back({"userdata", 8192ULL, 8192ULL, 0U});
    }

    void inspectExtractedTeeImages(const std::filesystem::path &dir) {
        std::error_code ec;
        static const char *const kTeeCandidates[] = {
            "tee1.img", "tee1.bin", "tee1",
            "tee2.img", "tee2.bin", "tee2",
            "trustzone.img", "trustzone.bin"
        };
        for (const char *fname : kTeeCandidates) {
            std::filesystem::path p = dir / fname;
            if (!std::filesystem::is_regular_file(p, ec)) continue;
            std::ifstream ifs(p, std::ios::binary);
            if (!ifs.is_open()) continue;
            std::vector<uint8_t> sample(256 * 1024);
            ifs.read(reinterpret_cast<char *>(sample.data()), static_cast<std::streamsize>(sample.size()));
            const auto got = static_cast<size_t>(ifs.gcount());
            if (got > 0) {
                int32_t detected = detectTeeTypeFromBinary(sample.data(), got, -1);
                if (detected > 0) {
                    m_teeType = detected;
                    return;
                }
            }
        }
    }

    void loadBundleMetadata(const std::filesystem::path &dir) {
        static const uint8_t kDefaultKey[16] = {
            0x6D, 0x74, 0x36, 0x37, 0x36, 0x39, 0x7A, 0x5F,
            0x6D, 0x65, 0x72, 0x6C, 0x69, 0x6E, 0x30, 0x39
        };
        std::memcpy(m_hwRootKey, kDefaultKey, sizeof(kDefaultKey));

        std::error_code ec;
        uint64_t runningOffset = 0;
        m_partitions.clear();
        for (const auto &entry : std::filesystem::directory_iterator(dir, ec)) {
            if (!entry.is_regular_file(ec)) continue;
            std::filesystem::path p = entry.path();
            std::string ext = p.extension().u8string();
            std::string stem = p.stem().u8string();
            if (stem == "rpmb" || stem == "keys" || stem == "unlocked_keys" || stem == "physical") {
                continue;
            }
            if (ext == ".img" || ext == ".bin") {
                uint64_t sz = static_cast<uint64_t>(std::filesystem::file_size(p, ec));
                m_partitions.push_back({stem, runningOffset, sz, 0U});
                runningOffset += sz;
            }
        }
        if (m_partitions.empty() && std::filesystem::is_regular_file(dir / "physical.img", ec)) {
            uint64_t sz = static_cast<uint64_t>(std::filesystem::file_size(dir / "physical.img", ec));
            m_partitions.push_back({"physical", 0ULL, sz, 0U});
        }

        /* Import `hwparam.json` generated by `--generatekeys` (contains `meid`, `rpmbkey`, `fdekey`, `kmkey`, `mtee`, ...) */
        std::filesystem::path hwParamPath = dir / "hwparam.json";
        if (!std::filesystem::is_regular_file(hwParamPath, ec)) {
            std::filesystem::path cwdHwParam = std::filesystem::current_path(ec) / "hwparam.json";
            if (std::filesystem::is_regular_file(cwdHwParam, ec)) {
                std::filesystem::copy_file(cwdHwParam, hwParamPath,
                                           std::filesystem::copy_options::overwrite_existing, ec);
            }
        }
        if (std::filesystem::is_regular_file(hwParamPath, ec)) {
            std::ifstream ifs(hwParamPath, std::ios::binary);
            std::string content((std::istreambuf_iterator<char>(ifs)),
                                 std::istreambuf_iterator<char>());
            QJsonDocument doc = QJsonDocument::fromJson(
                QByteArray(content.data(), static_cast<int>(content.size())));
            if (doc.isObject()) {
                QJsonObject root = doc.object();
                QString hwStr = root.value("hwcode").toString();
                if (!hwStr.isEmpty()) {
                    unsigned long parsed = std::strtoul(qstrToStd(hwStr).c_str(), nullptr, 0);
                    if (parsed > 0 && parsed <= 0xFFFFUL) {
                        m_hwCode = static_cast<uint16_t>(parsed);
                    }
                }
                QString meidHex = root.value("meid").toString();
                if (!meidHex.isEmpty()) {
                    QByteArray raw = QByteArray::fromHex(meidHex.toLatin1());
                    if (raw.size() >= 16) {
                        std::memcpy(m_hwRootKey, raw.constData(), 16);
                    }
                }
                auto cacheHexKey = [&](uint32_t mappedType, const char *fieldName) {
                    QString hexVal = root.value(fieldName).toString();
                    if (!hexVal.isEmpty()) {
                        QByteArray kb = QByteArray::fromHex(hexVal.toLatin1());
                        if (!kb.isEmpty()) {
                            m_preloadedKeys[mappedType] = kb;
                        }
                    }
                };
                cacheHexKey(1U, "fdekey");
                cacheHexKey(2U, "kmkey");
                cacheHexKey(2U, "mtee");
                cacheHexKey(3U, "rpmbkey");
                cacheHexKey(4U, "mirpmbkey");
                cacheHexKey(5U, "mtee3");
            }
        }
        inspectExtractedTeeImages(dir);

        std::filesystem::path keysPath = dir / "keys.json";
        if (std::filesystem::is_regular_file(keysPath, ec)) {
            std::ifstream ifs(keysPath, std::ios::binary);
            std::string content((std::istreambuf_iterator<char>(ifs)),
                                 std::istreambuf_iterator<char>());
            QJsonDocument doc = QJsonDocument::fromJson(
                QByteArray(content.data(), static_cast<int>(content.size())));
            if (doc.isObject()) {
                QJsonObject root = doc.object();
                if (root.contains("type")) {
                    m_teeType = root.value("type").toInt(m_teeType);
                }
                if (root.contains("hw_code")) {
                    QString hwStr = root.value("hw_code").toString();
                    if (!hwStr.isEmpty()) {
                        unsigned long parsed = std::strtoul(qstrToStd(hwStr).c_str(), nullptr, 0);
                        if (parsed > 0 && parsed <= 0xFFFFUL) {
                            m_hwCode = static_cast<uint16_t>(parsed);
                        }
                    } else {
                        int hwInt = root.value("hw_code").toInt(0);
                        if (hwInt > 0 && hwInt <= 0xFFFF) {
                            m_hwCode = static_cast<uint16_t>(hwInt);
                        }
                    }
                }
                QString meidHex = root.value("meid").toString();
                if (meidHex.isEmpty()) {
                    meidHex = root.value("hw_key").toString();
                }
                if (!meidHex.isEmpty()) {
                    QByteArray raw = QByteArray::fromHex(meidHex.toLatin1());
                    if (raw.size() >= 16) {
                        std::memcpy(m_hwRootKey, raw.constData(), 16);
                    }
                }
                QString rpmbHex = root.value("rpmb").toString();
                if (!rpmbHex.isEmpty()) {
                    m_mockRpmb = QByteArray::fromHex(rpmbHex.toLatin1());
                }
            }
        }
    }

    bool parseHwCodeAndPartitionsFromLog(const std::filesystem::path &logPath) {
        std::ifstream ifs(logPath);
        if (!ifs.is_open()) return false;
        std::string line;
        uint64_t off = 0;
        while (std::getline(ifs, line)) {
            std::string low = toLowerAscii(line);
            size_t hwPos = low.find("hw code");
            if (hwPos == std::string::npos) hwPos = low.find("hwcode");
            if (hwPos != std::string::npos) {
                size_t hexPos = low.find("0x", hwPos);
                if (hexPos != std::string::npos && hexPos + 2 < low.size()) {
                    unsigned long parsed = std::strtoul(low.c_str() + hexPos, nullptr, 16);
                    if (parsed > 0 && parsed <= 0xFFFFUL) {
                        m_hwCode = static_cast<uint16_t>(parsed);
                    }
                }
            }
            static const char *const kKnownParts[] = {
                "metadata", "md_udc", "tee1", "tee2", "teecfg",
                "nvcfg", "nvdata", "protect1", "protect2",
                "persist", "seccfg", "vbmeta", "userdata"
            };
            for (const char *known : kKnownParts) {
                if (low.find(known) != std::string::npos) {
                    bool exists = false;
                    for (const auto &e : m_partitions) {
                        if (e.name == known) { exists = true; break; }
                    }
                    if (!exists) {
                        m_partitions.push_back({known, off, 0ULL, 0U});
                        off += 4096ULL;
                    }
                }
            }
        }
        return !m_partitions.empty();
    }

    bool runNativeReadOnlyAcquire(const std::string &subTarget) {
        const char *dumpUserEnv = std::getenv("QUNLOCKING_MTK_DUMP_USERDATA");
        const bool dumpFullUserdata = (dumpUserEnv && dumpUserEnv[0] == '1');
        const char *surgicalEnv = std::getenv("QUNLOCKING_MTK_SURGICAL_KEYS");
        const bool surgicalUserdata = (!dumpFullUserdata && surgicalEnv && surgicalEnv[0] == '1');

        if (isDryRunEnabled()) {
            std::printf("[READ-ONLY DRY-RUN] Native C++ MTK WinUSB/XFlash acquire target='%s' out='%s' surgical=%d\n",
                        subTarget.empty() ? "winusb" : subTarget.c_str(),
                        m_bundleDir.u8string().c_str(),
                        surgicalUserdata ? 1 : 0);
            m_partitions.clear();
            m_partitions.push_back({"metadata", 0ULL, 4096ULL, 0U});
            m_partitions.push_back({"tee1", 4096ULL, 4096ULL, 0U});
            if (dumpFullUserdata || surgicalUserdata) {
                m_partitions.push_back({"userdata", 8192ULL, 8192ULL, 0U});
            }
            return true;
        }

        std::unique_ptr<qunlocking::mtk::IMtkUsbTransport> transport;
        std::string transportErr;
        if (startsWithNoCase(subTarget, "COM")) {
            auto ser = std::make_unique<qunlocking::mtk::CMtkSerialTransport>();
            if (!ser->open(subTarget)) {
                transportErr = ser->lastError();
            } else {
                transport = std::move(ser);
            }
        } else {
            /* Poll up to 15s for MediaTek WinUSB device (VID 0x0E8D) to appear */
            auto winusb = std::make_unique<qunlocking::mtk::CMtkWinUsbTransport>();
            bool opened = false;
            for (int attempt = 0; attempt < 150; ++attempt) {
                if (winusb->open(subTarget)) {
                    opened = true;
                    break;
                }
                transportErr = winusb->lastError();
#if defined(_WIN32)
                Sleep(100);
#endif
            }
            if (opened) {
                transport = std::move(winusb);
            }
        }
        if (!transport) {
            std::fprintf(stderr, "[MTK-NATIVE] Failed to open native USB/Serial transport (%s): %s\n",
                         subTarget.empty() ? "winusb" : subTarget.c_str(),
                         transportErr.c_str());
            return false;
        }

        qunlocking::mtk::CMtkBromSession brom(*transport);
        if (!brom.handshake(20)) {
            std::fprintf(stderr, "[MTK-NATIVE] BROM handshake failed: %s\n", brom.lastError().c_str());
            return false;
        }
        qunlocking::mtk::SMtkBromDeviceInfo devInfo;
        if (!brom.probeDeviceInfo(devInfo)) {
            std::fprintf(stderr, "[MTK-NATIVE] BROM probeDeviceInfo failed: %s\n", brom.lastError().c_str());
            return false;
        }
        brom.getSocId(devInfo.socid);
        if (devInfo.targetConfig.memwrite || !devInfo.targetConfig.sbc) {
            brom.disableWatchdog(devInfo.hwCode);
        }
        m_hwCode = devInfo.hwCode;
        std::printf("[MTK-NATIVE] Device: hwCode=0x%04X hwSub=0x%04X hwVer=0x%04X swVer=0x%04X mode=%s\n",
                    static_cast<unsigned>(devInfo.hwCode),
                    static_cast<unsigned>(devInfo.hwSubCode),
                    static_cast<unsigned>(devInfo.hwVersion),
                    static_cast<unsigned>(devInfo.swVersion),
                    devInfo.isBrom ? "BROM" : "PRELOADER");
        std::fflush(stdout);
        if (devInfo.meid.size() >= 16) {
            std::memcpy(m_hwRootKey, devInfo.meid.data(), 16);
        }

        /* Load DA container in priority order:
         *   1. Explicit `QUNLOCKING_MTK_DA_FILE`
         *   2. `m_daBlob` from `IMtkDataProvider::getDownloadAgent(...)` (UNL/unlocking.db)
         *   3. Auto-scan `loaders/MTK_AllInOne_DA*.bin` near bundle or executable */
        queryProviderAssets();
        qunlocking::mtk::CMtkDaContainer daContainer;
        const qunlocking::mtk::SMtkDaEntry *daEntry = nullptr;
        auto tryLoadDaFile = [&](const std::string &path) -> bool {
            qunlocking::mtk::CMtkDaContainer candidate;
            if (!candidate.loadFromFile(path)) return false;
            if (!candidate.findMatchingDa(devInfo.hwCode, devInfo.hwVersion, devInfo.swVersion)) return false;
            daContainer = std::move(candidate);
            daEntry = daContainer.findMatchingDa(devInfo.hwCode, devInfo.hwVersion, devInfo.swVersion);
            return (daEntry != nullptr);
        };

        const char *daFileEnv = std::getenv("QUNLOCKING_MTK_DA_FILE");
        if (daFileEnv && daFileEnv[0] != '\0') {
            tryLoadDaFile(daFileEnv);
        }
        if (!daEntry && !m_daBlob.isEmpty()) {
            qunlocking::mtk::CMtkDaContainer candidate;
            if (candidate.loadFromMemory(
                    reinterpret_cast<const uint8_t *>(m_daBlob.constData()),
                    static_cast<size_t>(m_daBlob.size()),
                    "provider_da_blob") &&
                candidate.findMatchingDa(devInfo.hwCode, devInfo.hwVersion, devInfo.swVersion) != nullptr) {
                daContainer = std::move(candidate);
                daEntry = daContainer.findMatchingDa(devInfo.hwCode, devInfo.hwVersion, devInfo.swVersion);
            }
        }
        if (!daEntry) {
            std::error_code ec;
            std::vector<std::filesystem::path> searchDirs = {
                m_bundleDir / "loaders",
                std::filesystem::current_path(ec) / "loaders"
            };
#if defined(_WIN32)
            wchar_t exeBuf[MAX_PATH] = {};
            if (GetModuleFileNameW(nullptr, exeBuf, MAX_PATH) > 0) {
                searchDirs.push_back(std::filesystem::path(exeBuf).parent_path() / "loaders");
            }
#endif
            std::vector<std::pair<int, std::filesystem::path>> candidates;
            for (const auto &dir : searchDirs) {
                if (!std::filesystem::is_directory(dir, ec)) continue;
                for (const auto &entry : std::filesystem::directory_iterator(dir, ec)) {
                    if (!entry.is_regular_file(ec)) continue;
                    const std::string fname = entry.path().filename().u8string();
                    if (fname.find("MTK_AllInOne_DA") == std::string::npos &&
                        fname.find("MTK_DA") == std::string::npos) {
                        continue;
                    }
                    int rank = 10;
                    if (fname == "MTK_DA_V5.bin") rank = 0;
                    else if (fname == "MTK_DA_V6.bin") rank = 1;
                    else if (fname.find("AllInOne") != std::string::npos) rank = 5;
                    candidates.push_back({ rank, entry.path() });
                }
            }
            std::sort(candidates.begin(), candidates.end(),
                      [](const auto &a, const auto &b) { return a.first < b.first; });
            for (const auto &c : candidates) {
                if (tryLoadDaFile(c.second.u8string())) {
                    break;
                }
            }
        }
        if (!daEntry || daEntry->regions.size() < 3) {
            std::fprintf(stderr, "[MTK-NATIVE] BROM identified hwCode=0x%04X; no matching DA found in --da or loaders/.\n",
                         static_cast<unsigned>(m_hwCode));
            return false;
        }

        std::vector<uint8_t> da1, da2;
        if (!daContainer.extractRegion(daEntry->regions[1], da1) ||
            !daContainer.extractRegion(daEntry->regions[2], da2)) {
            std::fprintf(stderr, "[MTK-NATIVE] Failed to extract DA1/DA2 regions\n");
            return false;
        }
        /* Strip trailing DA2 signature for stock DA boot_to (matches xflash_lib.py:1032 & xml_lib.py:303) */
        std::vector<uint8_t> da2ForBoot = da2;
        const uint32_t da2SigLen = daEntry->regions[2].sigLen;
        if (da2SigLen > 0 && da2SigLen < da2ForBoot.size()) {
            da2ForBoot.resize(da2ForBoot.size() - da2SigLen);
        }

        /* Standard OEM BROM authentication (SEND_AUTH 0xE2 / SEND_CERT 0xE0) when DAA/CERT is active */
        auto readSmallFile = [](const std::filesystem::path &p, std::vector<uint8_t> &out) -> bool {
            std::ifstream ifs(p, std::ios::binary);
            if (!ifs.is_open()) return false;
            out.assign((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
            return !out.empty();
        };
        auto findAuthAsset = [&](const char *envName, const char *extMatch) -> std::filesystem::path {
            const char *ev = std::getenv(envName);
            if (ev && ev[0] != '\0') return std::filesystem::u8path(ev);
            std::error_code ec;
            std::vector<std::filesystem::path> authDirs = {
                m_bundleDir / "loaders" / "auth",
                std::filesystem::current_path(ec) / "loaders" / "auth"
            };
#if defined(_WIN32)
            wchar_t exeBuf[MAX_PATH] = {};
            if (GetModuleFileNameW(nullptr, exeBuf, MAX_PATH) > 0) {
                authDirs.push_back(std::filesystem::path(exeBuf).parent_path() / "loaders" / "auth");
            }
#endif
            for (const auto &d : authDirs) {
                if (!std::filesystem::is_directory(d, ec)) continue;
                for (const auto &e : std::filesystem::directory_iterator(d, ec)) {
                    if (!e.is_regular_file(ec)) continue;
                    if (toLowerAscii(e.path().extension().u8string()) == extMatch) {
                        return e.path();
                    }
                }
            }
            return std::filesystem::path();
        };

        auto findAuthConfigFile = [&]() -> std::filesystem::path {
            const char *ev = std::getenv("QUNLOCKING_MTK_SLA_CONFIG");
            if (ev && ev[0] != '\0') return std::filesystem::u8path(ev);
            std::error_code ec;
            std::vector<std::filesystem::path> cfgDirs = {
                m_bundleDir / "loaders" / "auth",
                std::filesystem::current_path(ec) / "loaders" / "auth"
            };
#if defined(_WIN32)
            wchar_t exeBuf[MAX_PATH] = {};
            if (GetModuleFileNameW(nullptr, exeBuf, MAX_PATH) > 0) {
                cfgDirs.push_back(std::filesystem::path(exeBuf).parent_path() / "loaders" / "auth");
            }
#endif
            for (const auto &d : cfgDirs) {
                const auto candidate = d / "sla_config.json";
                if (std::filesystem::is_regular_file(candidate, ec)) {
                    return candidate;
                }
            }
            return std::filesystem::path();
        };

        auto parseUint16Value = [](const QJsonValue &v, uint16_t &out) -> bool {
            const std::string s = qstrToStd(v.toString());
            if (!s.empty()) {
                char *endp = nullptr;
                const unsigned long parsed = std::strtoul(s.c_str(), &endp, 0);
                if (endp != s.c_str() && parsed <= 0xFFFFUL) {
                    out = static_cast<uint16_t>(parsed);
                    return true;
                }
            }
            const int iv = v.toInt(-1);
            if (iv >= 0 && iv <= 0xFFFF) {
                out = static_cast<uint16_t>(iv);
                return true;
            }
            return false;
        };

        auto matchesUint16Array = [&](const QJsonArray &arr, uint16_t target) -> bool {
            for (int i = 0; i < arr.size(); ++i) {
                uint16_t val = 0;
                if (parseUint16Value(arr.at(i), val) && val == target) {
                    return true;
                }
            }
            return false;
        };

        std::string vendorHint;
        std::string modelHint;
        if (const char *ev = std::getenv("QUNLOCKING_MTK_VENDOR")) {
            vendorHint = toLowerAscii(ev);
        }
        if (const char *ev = std::getenv("QUNLOCKING_MTK_DEVICE")) {
            modelHint = toLowerAscii(ev);
        } else if (const char *ev2 = std::getenv("QUNLOCKING_MTK_MODEL")) {
            modelHint = toLowerAscii(ev2);
        } else if (!m_serialPort.empty()) {
            modelHint = toLowerAscii(m_serialPort);
        }
        if (!m_chipConfigBlob.isEmpty()) {
            QJsonDocument chipDoc = QJsonDocument::fromJson(m_chipConfigBlob);
            if (chipDoc.isObject()) {
                QJsonObject co = chipDoc.object();
                if (vendorHint.empty()) {
                    std::string v = qstrToStd(co.value(QString("vendor")).toString());
                    if (v.empty()) v = qstrToStd(co.value(QString("brand")).toString());
                    vendorHint = toLowerAscii(v);
                }
                if (modelHint.empty()) {
                    std::string m = qstrToStd(co.value(QString("model")).toString());
                    if (m.empty()) m = qstrToStd(co.value(QString("device")).toString());
                    modelHint = toLowerAscii(m);
                }
            }
        }

        std::filesystem::path cfgAuthPath;
        std::filesystem::path cfgCertPath;
        std::filesystem::path cfgSlaKeyPath;
        std::filesystem::path cfgDaKeyPath;
        const std::filesystem::path slaConfigPath = findAuthConfigFile();
        if (!slaConfigPath.empty()) {
            std::vector<uint8_t> cfgBytes;
            if (readSmallFile(slaConfigPath, cfgBytes)) {
                QJsonDocument cfgDoc = QJsonDocument::fromJson(
                    QByteArray(reinterpret_cast<const char *>(cfgBytes.data()),
                               static_cast<int>(cfgBytes.size())));
                if (cfgDoc.isObject()) {
                    const QJsonObject root = cfgDoc.object();
                    const std::filesystem::path cfgBaseDir = slaConfigPath.parent_path();
                    auto resolveCfgRelPath = [&](const std::string &rel) -> std::filesystem::path {
                        if (rel.empty()) return std::filesystem::path();
                        std::filesystem::path p = std::filesystem::u8path(rel);
                        if (p.is_relative()) p = cfgBaseDir / p;
                        std::error_code ec;
                        return std::filesystem::is_regular_file(p, ec) ? p : std::filesystem::path();
                    };

                    int bestScore = -1;
                    std::string bestRuleId;
                    QJsonObject bestRule;
                    const QJsonArray rules = root.value(QString("rules")).toArray();
                    for (int i = 0; i < rules.size(); ++i) {
                        const QJsonObject r = rules.at(i).toObject();
                        const QJsonArray hwCodes = r.value(QString("hw_codes")).toArray();
                        const QJsonArray hwSubCodes = r.value(QString("hw_sub_codes")).toArray();
                        const QJsonArray hwVers = r.value(QString("hw_versions")).toArray();
                        const QJsonArray swVers = r.value(QString("sw_versions")).toArray();
                        const std::string ruleVendor = toLowerAscii(qstrToStd(r.value(QString("vendor")).toString()));
                        const QJsonArray ruleModels = r.value(QString("models")).toArray();

                        if (hwCodes.isEmpty() && hwSubCodes.isEmpty() && hwVers.isEmpty() &&
                            swVers.isEmpty() && ruleVendor.empty() && ruleModels.isEmpty()) {
                            continue;
                        }

                        int score = 0;
                        if (!hwCodes.isEmpty()) {
                            if (!matchesUint16Array(hwCodes, devInfo.hwCode)) continue;
                            score += 20;
                        }
                        if (!hwSubCodes.isEmpty()) {
                            if (!matchesUint16Array(hwSubCodes, devInfo.hwSubCode)) continue;
                            score += 10;
                        }
                        if (!hwVers.isEmpty()) {
                            if (!matchesUint16Array(hwVers, devInfo.hwVersion)) continue;
                            score += 10;
                        }
                        if (!swVers.isEmpty()) {
                            if (!matchesUint16Array(swVers, devInfo.swVersion)) continue;
                            score += 10;
                        }
                        if (!ruleVendor.empty()) {
                            if (vendorHint.empty() || vendorHint.find(ruleVendor) == std::string::npos) continue;
                            score += 40;
                        }
                        if (!ruleModels.isEmpty()) {
                            bool modelOk = false;
                            if (!modelHint.empty()) {
                                for (int m = 0; m < ruleModels.size(); ++m) {
                                    const std::string rm = toLowerAscii(qstrToStd(ruleModels.at(m).toString()));
                                    if (!rm.empty() && modelHint.find(rm) != std::string::npos) {
                                        modelOk = true;
                                        break;
                                    }
                                }
                            }
                            if (!modelOk) continue;
                            score += 100;
                        }

                        if (score > bestScore) {
                            bestScore = score;
                            bestRule = r;
                            bestRuleId = qstrToStd(r.value(QString("id")).toString());
                        }
                    }

                    if (bestScore >= 0) {
                        cfgSlaKeyPath = resolveCfgRelPath(qstrToStd(bestRule.value(QString("brom_key")).toString()));
                        cfgDaKeyPath = resolveCfgRelPath(qstrToStd(bestRule.value(QString("da_key")).toString()));
                        cfgAuthPath = resolveCfgRelPath(qstrToStd(bestRule.value(QString("auth_file")).toString()));
                        cfgCertPath = resolveCfgRelPath(qstrToStd(bestRule.value(QString("cert_file")).toString()));
                        std::printf("[MTK-NATIVE] SLA config matched rule '%s' (score=%d, hwCode=0x%04X)\n",
                                    bestRuleId.c_str(), bestScore, static_cast<unsigned>(devInfo.hwCode));
                        std::fflush(stdout);
                    } else {
                        cfgSlaKeyPath = resolveCfgRelPath(
                            qstrToStd(root.value(QString("default_brom_key")).toString()));
                        cfgDaKeyPath = resolveCfgRelPath(
                            qstrToStd(root.value(QString("default_da_key")).toString()));
                    }
                }
            }
        }

        if (devInfo.targetConfig.daa || devInfo.targetConfig.sla || devInfo.targetConfig.cert) {
            std::printf("[MTK-NATIVE] Target security config: SBC=%d SLA=%d DAA=%d CERT=%d (DA=%s, isV6=%d, isOld=%d)\n",
                        devInfo.targetConfig.sbc ? 1 : 0,
                        devInfo.targetConfig.sla ? 1 : 0,
                        devInfo.targetConfig.daa ? 1 : 0,
                        devInfo.targetConfig.cert ? 1 : 0,
                        daEntry->loaderPath.c_str(),
                        daEntry->isV6 ? 1 : 0,
                        daEntry->isOldLoader ? 1 : 0);
            std::fflush(stdout);
        }

        std::filesystem::path authPath = findAuthAsset("QUNLOCKING_MTK_AUTH_FILE", ".auth");
        if (authPath.empty() && !cfgAuthPath.empty()) authPath = cfgAuthPath;
        if (!authPath.empty()) {
            std::vector<uint8_t> authBytes;
            if (readSmallFile(authPath, authBytes)) {
                if (!brom.sendAuth(authBytes)) {
                    std::fprintf(stderr, "[MTK-NATIVE] BROM SEND_AUTH failed: %s\n", brom.lastError().c_str());
                    return false;
                }
            }
        }
        std::filesystem::path certPath = findAuthAsset("QUNLOCKING_MTK_CERT_FILE", ".cert");
        if (certPath.empty() && !cfgCertPath.empty()) certPath = cfgCertPath;
        if (!certPath.empty()) {
            std::vector<uint8_t> certBytes;
            if (readSmallFile(certPath, certBytes)) {
                if (!brom.sendRootCert(certBytes)) {
                    std::fprintf(stderr, "[MTK-NATIVE] BROM SEND_CERT failed: %s\n", brom.lastError().c_str());
                    return false;
                }
            }
        }

        qunlocking::mtk::MtkSlaSignFn slaSigner;
        std::filesystem::path slaKeyPath;
        if (const char *ev = std::getenv("QUNLOCKING_MTK_SLA_KEY"); ev && ev[0] != '\0') {
            slaKeyPath = std::filesystem::u8path(ev);
        } else if (!cfgSlaKeyPath.empty()) {
            slaKeyPath = cfgSlaKeyPath;
        } else {
            slaKeyPath = findAuthAsset("QUNLOCKING_MTK_SLA_KEY", ".pem");
            if (slaKeyPath.empty()) {
                slaKeyPath = findAuthAsset("QUNLOCKING_MTK_SLA_KEY", ".der");
            }
        }
        if (!slaKeyPath.empty()) {
            std::string slaErr;
            slaSigner = qunlocking::mtk::createRsaSlaSignerFromFile(slaKeyPath.u8string(), &slaErr);
            if (!slaSigner) {
                std::fprintf(stderr, "[MTK-NATIVE] Failed to load SLA key '%s': %s\n",
                             slaKeyPath.u8string().c_str(), slaErr.c_str());
                return false;
            }
        }

        /* Resolve DA-level RSA-OAEP-SHA256 SLA signer (priority: env -> sla_config da_key -> auto-match loaders/auth/da/) */
        qunlocking::mtk::MtkDaSlaSignFn daSlaSigner;
        std::filesystem::path daKeyPath;
        if (const char *ev = std::getenv("QUNLOCKING_MTK_DA_SLA_KEY"); ev && ev[0] != '\0') {
            daKeyPath = std::filesystem::u8path(ev);
        } else if (!cfgDaKeyPath.empty()) {
            daKeyPath = cfgDaKeyPath;
        }
        if (!daKeyPath.empty()) {
            std::string daErr;
            daSlaSigner = qunlocking::mtk::createDaRsaOaepSignerFromFile(daKeyPath.u8string(), &daErr);
            if (!daSlaSigner) {
                std::fprintf(stderr, "[MTK-NATIVE] Failed to load DA SLA key '%s': %s\n",
                             daKeyPath.u8string().c_str(), daErr.c_str());
                return false;
            }
        } else {
            std::error_code ec;
            std::vector<std::filesystem::path> daDirs = {
                m_bundleDir / "loaders" / "auth" / "da",
                std::filesystem::current_path(ec) / "loaders" / "auth" / "da"
            };
#if defined(_WIN32)
            wchar_t exeBuf[MAX_PATH] = {};
            if (GetModuleFileNameW(nullptr, exeBuf, MAX_PATH) > 0) {
                daDirs.push_back(std::filesystem::path(exeBuf).parent_path() / "loaders" / "auth" / "da");
            }
#endif
            for (const auto &d : daDirs) {
                std::string matchedKey;
                daSlaSigner = qunlocking::mtk::matchDaSlaSignerFromDir(da2, d.u8string(), &matchedKey);
                if (daSlaSigner) {
                    std::printf("[MTK-NATIVE] Auto-matched DA SLA key against DA2 modulus: %s\n",
                                matchedKey.c_str());
                    std::fflush(stdout);
                    break;
                }
            }
        }

        /* Run BROM SLA (0xE3) BEFORE SEND_DA only on DA v6 (XML) BROM devices (matches mtk_preloader.py:336) */
        if (daEntry->isV6 && devInfo.isBrom && devInfo.targetConfig.sla && slaSigner) {
            if (!brom.handleSlaChallenge(slaSigner)) {
                std::printf("[MTK-NATIVE] Pre-SEND_DA BROM SLA note: %s\n", brom.lastError().c_str());
                std::fflush(stdout);
            }
        }

        if (devInfo.isBrom && devInfo.targetConfig.daa && authPath.empty()) {
            std::fprintf(stderr,
                         "[MTK-NATIVE] Warning: Target requires DAA=1 (CERT=%d) but no OEM .auth file was provided "
                         "(set QUNLOCKING_MTK_AUTH_FILE / QUNLOCKING_MTK_CERT_FILE or place .auth/.cert in loaders/auth/).\n",
                         devInfo.targetConfig.cert ? 1 : 0);
        }

        const qunlocking::mtk::MtkSlaSignFn effectiveSendDaSla =
            (devInfo.isBrom && !devInfo.targetConfig.daa) ? slaSigner :
            (devInfo.isBrom && !authPath.empty()) ? slaSigner : qunlocking::mtk::MtkSlaSignFn();

        if (!brom.sendDa(daEntry->regions[1].loadAddr,
                         daEntry->regions[1].length,
                         daEntry->regions[1].sigLen,
                         da1,
                         effectiveSendDaSla) ||
            !brom.jumpDa(daEntry->regions[1].loadAddr)) {
            std::fprintf(stderr, "[MTK-NATIVE] BROM SEND_DA/JUMP_DA failed: %s\n", brom.lastError().c_str());
            if (devInfo.targetConfig.daa && authPath.empty()) {
                std::fprintf(stderr,
                             "[MTK-NATIVE] Root cause: Target enforces DAA=1 CERT=%d SLA=%d. "
                             "Authorized OEM flow requires matching .auth/.cert (and signed DA) — "
                             "BROM exploit bypass is intentionally disabled in Strict Read-Only mode.\n",
                             devInfo.targetConfig.cert ? 1 : 0,
                             devInfo.targetConfig.sla ? 1 : 0);
            } else if (!devInfo.isBrom && (devInfo.targetConfig.daa || devInfo.targetConfig.sla)) {
                std::fprintf(stderr,
                             "[MTK-NATIVE] Hint: Device is in PRELOADER mode (not BROM) with DAA=%d SLA=%d CERT=%d. "
                             "Provide an OEM-signed DA / .auth / .cert file or enter BROM mode.\n",
                             devInfo.targetConfig.daa ? 1 : 0,
                             devInfo.targetConfig.sla ? 1 : 0,
                             devInfo.targetConfig.cert ? 1 : 0);
            }
            return false;
        }

        static const char *const kTargetParts[] = {
            "md_udc", "metadata", "tee1", "tee2", "vbmeta", "nvcfg", "nvdata", "protect1", "seccfg"
        };

        auto toHexStr = [](const std::vector<uint8_t> &buf) -> std::string {
            std::string out;
            out.reserve(buf.size() * 2U);
            static const char kHex[] = "0123456789abcdef";
            for (uint8_t b : buf) {
                out.push_back(kHex[(b >> 4) & 0x0FU]);
                out.push_back(kHex[b & 0x0FU]);
            }
            return out;
        };
        auto exportNativeHwJson = [&](const qunlocking::mtk::SMtkStorageInfo &st,
                                      const std::vector<uint8_t> &hrid,
                                      const std::vector<uint8_t> &randId) {
            inspectExtractedTeeImages(m_bundleDir);
            std::error_code ec;
            const std::filesystem::path keysPath = m_bundleDir / "keys.json";
            if (!std::filesystem::is_regular_file(keysPath, ec)) {
                QJsonObject obj;
                char hwHex[16];
                std::snprintf(hwHex, sizeof(hwHex), "0x%04x", static_cast<unsigned>(m_hwCode));
                obj.insert(QString("hw_code"), QJsonValue(QString::fromUtf8(hwHex)));
                obj.insert(QString("type"), QJsonValue(static_cast<int>(m_teeType)));
                if (!devInfo.meid.empty()) {
                    obj.insert(QString("meid"), QJsonValue(QString::fromUtf8(toHexStr(devInfo.meid).c_str())));
                }
                if (!st.cid.empty()) {
                    obj.insert(QString("cid"), QJsonValue(QString::fromUtf8(toHexStr(st.cid).c_str())));
                }
                if (!hrid.empty()) {
                    obj.insert(QString("hrid"), QJsonValue(QString::fromUtf8(toHexStr(hrid).c_str())));
                }
                if (!randId.empty()) {
                    obj.insert(QString("random_id"), QJsonValue(QString::fromUtf8(toHexStr(randId).c_str())));
                }
                QByteArray jb = QJsonDocument(obj).toJson();
                std::ofstream ofs(keysPath, std::ios::binary | std::ios::trunc);
                if (ofs.is_open()) {
                    ofs.write(jb.constData(), static_cast<std::streamsize>(jb.size()));
                }
            }
        };

        if (daEntry->isOldLoader) {
            /* Legacy DA Read-Only path */
            qunlocking::mtk::CMtkLegacyDaSession legacy(*transport);
            if (!legacy.syncAndSetupStage2(devInfo.bromVer, devInfo.blVer, devInfo.hwCode)) {
                std::fprintf(stderr, "[MTK-NATIVE] Legacy DA stage 2 sync failed: %s\n", legacy.lastError().c_str());
                return false;
            }
            legacy.checkUsbStatus();
            std::vector<qunlocking::mtk::SMtkGptPartition> gptParts;
            if (!legacy.readGptPartitions(gptParts, 512U, 0U)) {
                std::fprintf(stderr, "[MTK-NATIVE] Legacy DA GPT read failed: %s\n", legacy.lastError().c_str());
                return false;
            }
            for (const auto &gp : gptParts) {
                const std::string lowName = toLowerAscii(gp.name);
                bool wantNormal = false;
                for (const char *tp : kTargetParts) {
                    if (lowName == tp) { wantNormal = true; break; }
                }
                if (wantNormal) {
                    legacy.readFlashToFile(gp.byteOffset, gp.byteSize,
                                           (m_bundleDir / (lowName + ".img")).u8string(), 0U);
                } else if (lowName == "userdata" && (dumpFullUserdata || surgicalUserdata)) {
                    const std::string outImg = (m_bundleDir / "userdata.img").u8string();
                    if (surgicalUserdata) {
                        auto readFn = [&](uint64_t relOff, uint64_t len, std::vector<uint8_t> &out) {
                            return legacy.readFlashToBuffer(gp.byteOffset + relOff, len, out, 0U);
                        };
                        qunlocking::mtk::dumpSurgicalUserdataFromReader(gp.byteSize, outImg, readFn);
                    } else {
                        legacy.readFlashToFile(gp.byteOffset, gp.byteSize, outImg, 0U);
                    }
                }
            }
            exportNativeHwJson(qunlocking::mtk::SMtkStorageInfo{}, {}, {});
        } else if (daEntry->isV6) {
            /* DA v6 (XMLFlash) Read-Only path (Strict Read-Only enforced) */
            qunlocking::mtk::CMtkXmlFlashSession xmlf(*transport);
            xmlf.waitForStart(5000);
            if (!xmlf.setupRuntimeEnvironment()) {
                std::fprintf(stderr, "[MTK-NATIVE] XMLFlash DA v6 setup failed: %s\n", xmlf.lastError().c_str());
                return false;
            }
            xmlf.setupHwInit();
            xmlf.setupHostInfo();
            if (!xmlf.bootToStage2(daEntry->regions[2].loadAddr, da2ForBoot)) {
                std::fprintf(stderr, "[MTK-NATIVE] XMLFlash DA v6 Stage 2 CMD:BOOT-TO failed: %s\n",
                             xmlf.lastError().c_str());
                return false;
            }
            xmlf.setupHwInit();
            xmlf.canHigherUsbSpeed();
            bool xmlSlaEnabled = false;
            if (xmlf.checkSlaEnabled(xmlSlaEnabled) && xmlSlaEnabled) {
                if (!xmlf.handleDaSla(daSlaSigner)) {
                    std::fprintf(stderr, "[MTK-NATIVE] XMLFlash DA v6 SLA auth failed: %s\n", xmlf.lastError().c_str());
                    return false;
                }
            }
            qunlocking::mtk::SMtkStorageInfo storage;
            xmlf.queryHwInfo(storage);
            const uint32_t sectorSize = (storage.blockSize >= 512) ? storage.blockSize : 512U;
            const std::string regionName =
                (storage.type == qunlocking::mtk::EMtkStorageType::Ufs) ? "UFS-LU2" : "EMMC-USER";

            std::vector<qunlocking::mtk::SMtkGptPartition> gptParts;
            if (!xmlf.readGptPartitions(gptParts, sectorSize, regionName)) {
                std::fprintf(stderr, "[MTK-NATIVE] XMLFlash GPT read failed: %s\n", xmlf.lastError().c_str());
                return false;
            }
            for (const auto &gp : gptParts) {
                const std::string lowName = toLowerAscii(gp.name);
                bool wantNormal = false;
                for (const char *tp : kTargetParts) {
                    if (lowName == tp) { wantNormal = true; break; }
                }
                if (wantNormal) {
                    xmlf.readFlashToFile(gp.byteOffset, gp.byteSize,
                                         (m_bundleDir / (lowName + ".img")).u8string(), regionName);
                } else if (lowName == "userdata" && (dumpFullUserdata || surgicalUserdata)) {
                    const std::string outImg = (m_bundleDir / "userdata.img").u8string();
                    if (surgicalUserdata) {
                        auto readFn = [&](uint64_t relOff, uint64_t len, std::vector<uint8_t> &out) {
                            return xmlf.readFlashToBuffer(gp.byteOffset + relOff, len, out, regionName);
                        };
                        qunlocking::mtk::dumpSurgicalUserdataFromReader(gp.byteSize, outImg, readFn);
                    } else {
                        xmlf.readFlashToFile(gp.byteOffset, gp.byteSize, outImg, regionName);
                    }
                }
            }
            exportNativeHwJson(storage, {}, {});
        } else {
            /* DA v5 (XFlash) Read-Only path */
            qunlocking::mtk::CMtkXflashSession xflash(*transport);
            if (!xflash.syncAndSetupStage1()) {
                std::fprintf(stderr, "[MTK-NATIVE] XFlash Stage 1 sync failed: %s\n", xflash.lastError().c_str());
                return false;
            }
            xflash.setResetKey(0x68U);
            xflash.setBatteryOpt(0x2U);
            xflash.setChecksumLevel(0x0U);

            /* If connected via BROM stage 1, initialize external DRAM via Preloader EMI if available
             * (priority: explicit QUNLOCKING_MTK_PRELOADER_FILE -> CID[:8] content match -> hwCode/name hints) */
            if (xflash.getConnectionAgent() == "brom") {
                qunlocking::mtk::SMtkStorageInfo stage1Storage;
                xflash.queryStorageInfo(stage1Storage);
                std::vector<uint8_t> cidNeedle;
                if (!stage1Storage.cid.empty()) {
                    const size_t prefixLen =
                        (stage1Storage.type == qunlocking::mtk::EMtkStorageType::Emmc)
                            ? (std::min)(stage1Storage.cid.size(), static_cast<size_t>(8U))
                            : stage1Storage.cid.size();
                    cidNeedle.assign(stage1Storage.cid.begin(),
                                     stage1Storage.cid.begin() + static_cast<std::ptrdiff_t>(prefixLen));
                }

                std::vector<std::filesystem::path> preloaderCandidates;
                const char *plEnv = std::getenv("QUNLOCKING_MTK_PRELOADER_FILE");
                if (plEnv && plEnv[0] != '\0') {
                    preloaderCandidates.push_back(std::filesystem::u8path(plEnv));
                } else {
                    std::error_code ec;
                    char hwHexBuf[8];
                    std::snprintf(hwHexBuf, sizeof(hwHexBuf), "%04x", static_cast<unsigned>(m_hwCode));
                    const std::string hwHex(hwHexBuf);
                    std::vector<std::string> hwHints = { hwHex };
                    if (m_hwCode == 0x0707U) {
                        hwHints.insert(hwHints.end(), { "merlin", "k68v1", "lancelot", "mt6768", "mt6769", "6768", "6769" });
                    } else if (m_hwCode == 0x0766U) {
                        hwHints.insert(hwHints.end(), { "mt6765", "mt6762", "6765", "6762" });
                    }
                    std::vector<std::filesystem::path> plDirs = {
                        m_bundleDir / "loaders" / "Preloader",
                        std::filesystem::current_path(ec) / "loaders" / "Preloader"
                    };
#if defined(_WIN32)
                    wchar_t exeBuf[MAX_PATH] = {};
                    if (GetModuleFileNameW(nullptr, exeBuf, MAX_PATH) > 0) {
                        plDirs.push_back(std::filesystem::path(exeBuf).parent_path() / "loaders" / "Preloader");
                    }
#endif
                    std::vector<std::pair<int, std::filesystem::path>> ranked;
                    for (const auto &dir : plDirs) {
                        if (!std::filesystem::is_directory(dir, ec)) continue;
                        for (const auto &entry : std::filesystem::recursive_directory_iterator(dir, ec)) {
                            if (!entry.is_regular_file(ec)) continue;
                            const std::string lowName = toLowerAscii(entry.path().filename().u8string());
                            int rank = 999;
                            if (lowName.rfind(hwHex + "_", 0) == 0) {
                                rank = 0;
                            } else {
                                for (size_t hi = 0; hi < hwHints.size(); ++hi) {
                                    if (lowName.find(hwHints[hi]) != std::string::npos) {
                                        rank = static_cast<int>(hi) + 1;
                                        break;
                                    }
                                }
                            }
                            if (rank < 999) {
                                ranked.push_back({ rank, entry.path() });
                            } else if (!cidNeedle.empty()) {
                                /* Keep non-hinted preloaders at lower rank so CID[:8] content match can still find them */
                                ranked.push_back({ 500, entry.path() });
                            }
                        }
                    }
                    std::sort(ranked.begin(), ranked.end(),
                              [](const auto &a, const auto &b) { return a.first < b.first; });
                    for (const auto &item : ranked) {
                        preloaderCandidates.push_back(item.second);
                    }
                }

                auto tryPreloaderList = [&](bool requireCidMatch) -> bool {
                    for (const auto &plPath : preloaderCandidates) {
                        std::ifstream pfs(plPath, std::ios::binary);
                        if (!pfs.is_open()) continue;
                        std::vector<uint8_t> plBytes((std::istreambuf_iterator<char>(pfs)),
                                                      std::istreambuf_iterator<char>());
                        if (requireCidMatch) {
                            if (cidNeedle.empty() ||
                                std::search(plBytes.begin(), plBytes.end(),
                                            cidNeedle.begin(), cidNeedle.end()) == plBytes.end()) {
                                continue;
                            }
                        }
                        int emiVer = 0;
                        std::vector<uint8_t> emiBytes;
                        if (qunlocking::mtk::extractEmiFromPreloader(plBytes.data(), plBytes.size(), emiVer, emiBytes)) {
                            if (xflash.sendEmi(emiBytes)) {
                                return true;
                            }
                        }
                    }
                    return false;
                };
                if (cidNeedle.empty() || !tryPreloaderList(true)) {
                    (void)tryPreloaderList(false);
                }
            }

            if (!xflash.bootToStage2(daEntry->regions[2].loadAddr, da2ForBoot)) {
                std::fprintf(stderr, "[MTK-NATIVE] XFlash Stage 2 boot failed: %s\n", xflash.lastError().c_str());
                return false;
            }

            uint32_t daSlaStatus = 0;
            if (xflash.querySlaEnabledStatus(daSlaStatus) && daSlaStatus != 0) {
                if (!xflash.handleDaSla(daSlaSigner)) {
                    std::fprintf(stderr, "[MTK-NATIVE] XFlash DA v5 SLA auth failed: %s\n", xflash.lastError().c_str());
                    return false;
                }
            }

            qunlocking::mtk::SMtkStorageInfo storage;
            xflash.queryStorageInfo(storage);
            uint32_t wLen = 0, rLen = 0;
            xflash.queryPacketLength(wLen, rLen);
            qunlocking::mtk::SMtkChipId chipId;
            xflash.queryChipId(chipId);
            std::vector<uint8_t> randId, hrid;
            xflash.queryRandomId(randId);
            xflash.queryHrid(hrid);
            const uint32_t storageType = (storage.type == qunlocking::mtk::EMtkStorageType::Ufs) ? 4U : 1U;
            const uint32_t partType = (storage.type == qunlocking::mtk::EMtkStorageType::Ufs) ? 3U : 8U;
            const uint32_t sectorSize = (storage.blockSize >= 512) ? storage.blockSize : 512U;

            if (storage.type == qunlocking::mtk::EMtkStorageType::Emmc && storage.rpmbSize > 0) {
                xflash.readRpmbToFile(storage.rpmbSize, (m_bundleDir / "rpmb.bin").u8string(), storageType);
            }

            std::vector<qunlocking::mtk::SMtkGptPartition> gptParts;
            if (!xflash.readGptPartitions(gptParts, sectorSize, storageType, partType)) {
                std::fprintf(stderr, "[MTK-NATIVE] Failed to read GPT: %s\n", xflash.lastError().c_str());
                return false;
            }

            for (const auto &gp : gptParts) {
                const std::string lowName = toLowerAscii(gp.name);
                bool wantNormal = false;
                for (const char *tp : kTargetParts) {
                    if (lowName == tp) { wantNormal = true; break; }
                }
                if (wantNormal) {
                    const std::string outImg = (m_bundleDir / (lowName + ".img")).u8string();
                    xflash.readFlashToFile(gp.byteOffset, gp.byteSize, outImg, true, storageType, partType);
                } else if (lowName == "userdata" && (dumpFullUserdata || surgicalUserdata)) {
                    const std::string outImg = (m_bundleDir / "userdata.img").u8string();
                    if (surgicalUserdata) {
                        qunlocking::mtk::dumpSurgicalUserdataMtk(xflash, gp, outImg, nullptr, nullptr, storageType, partType);
                    } else {
                        xflash.readFlashToFile(gp.byteOffset, gp.byteSize, outImg, true, storageType, partType);
                    }
                }
            }
            exportNativeHwJson(storage, hrid, randId);
        }

        loadBundleMetadata(m_bundleDir);
        return !m_partitions.empty();
    }

    Mode                                       m_mode = Mode::None;
    bool                                       m_connected = false;
    uint16_t                                   m_hwCode = 0x0707;
    int32_t                                    m_teeType = ANDROID_TEE_TRUSTONIC_KINIBI;
    uint8_t                                    m_hwRootKey[16] = {};
    qunlocking::IMtkDataProvider              *m_dataProvider = nullptr;
    std::filesystem::path                      m_bundleDir;
    std::string                                m_serialPort;
    QByteArray                                 m_chipConfigBlob;
    QByteArray                                 m_daBlob;
    QByteArray                                 m_mockRpmb;
    std::vector<qunlocking::SMtkPartitionInfo> m_partitions;
    std::map<std::string, QByteArray>          m_mockPartitionData;
    std::map<uint32_t, QByteArray>             m_preloadedKeys;
};

} // namespace

extern "C" {

QUNLOCKING_PLUGIN_EXPORT uint32_t __cdecl qunlocking_plugin_abi_version(void) {
    return QUNLOCKING_PLUGIN_ABI_VERSION;
}

QUNLOCKING_PLUGIN_EXPORT const char *__cdecl qunlocking_plugin_iid(void) {
    return qunlocking::IMtkDevicePlugin::kInterfaceIid;
}

QUNLOCKING_PLUGIN_EXPORT void *__cdecl qunlocking_create_plugin(void) {
    return static_cast<qunlocking::IMtkDevicePlugin *>(new CMtkStandalonePlugin());
}

QUNLOCKING_PLUGIN_EXPORT void __cdecl qunlocking_destroy_plugin(void *instance) {
    delete static_cast<qunlocking::IMtkDevicePlugin *>(instance);
}

/* Exported Read-Only Guard verifier for deterministic CTest security auditing */
QUNLOCKING_PLUGIN_EXPORT int __cdecl qunlocking_mtk_verify_readonly_action(
    const char *baseClientCmd,
    const char *verb,
    const char *partitionTarget,
    const char *hostOutPath) {
    return verifyStrictReadOnlyMtkAction(
               baseClientCmd ? baseClientCmd : "",
               verb ? verb : "",
               partitionTarget ? partitionTarget : "",
               hostOutPath ? hostOutPath : "",
               nullptr)
               ? 1
               : 0;
}

} /* extern "C" */
