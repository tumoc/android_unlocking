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

#include <windows.h>
#include <bcrypt.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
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
            c == '$' || c == '\n' || c == '\r' ||
            c == '%' || c == '^' || c == '>' || c == '<' ||
            c == '(' || c == ')' || c == '!') {
            return true;
        }
    }
    return false;
}

bool isStrictComPortName(const std::string &port) {
    if (port.size() < 4 || port.size() > 8) return false;
    if (!startsWithNoCase(port, "COM")) return false;
    unsigned long num = 0;
    for (size_t i = 3; i < port.size(); ++i) {
        if (port[i] < '0' || port[i] > '9') return false;
        num = num * 10UL + static_cast<unsigned long>(port[i] - '0');
    }
    return num >= 1UL && num <= 9999UL;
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
    /* Tokenize baseClientCmd across all ASCII whitespace and strip surrounding quotes so
     * tabs, quotes, or embedded mutating mtkclient verbs / `python -c` cannot slip through. */
    static const char *const kForbiddenInBase[] = {
        "w", "wf", "wl", "wb", "wo", "ws", "e", "es",
        "erase", "format", "unlock", "flash", "write",
        "da", "seccfg", "payload", "script", "xflash",
        "stage", "plstage", "reset", "-c"
    };
    {
        std::string curTok;
        auto checkTok = [&](const std::string &rawTok) -> bool {
            if (rawTok.empty()) return true;
            std::string tok = toLowerAscii(rawTok);
            while (!tok.empty() && (tok.front() == '"' || tok.front() == '\'')) tok.erase(tok.begin());
            while (!tok.empty() && (tok.back() == '"' || tok.back() == '\'')) tok.pop_back();
            for (const char *bad : kForbiddenInBase) {
                if (tok == bad) {
                    if (outReason) *outReason = std::string("Rejected mutating token in base command: ") + bad;
                    return false;
                }
            }
            return true;
        };
        for (char c : baseClientCmd) {
            if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
                if (!checkTok(curTok)) return false;
                curTok.clear();
            } else {
                curTok.push_back(c);
            }
        }
        if (!checkTok(curTok)) return false;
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
    /* Refuse writing directly to raw Windows device namespaces (`\\.\PhysicalDrive*`, `\\?\PhysicalDrive*`, `\\.\COM*`) */
    if (startsWithNoCase(hostOutPath, "\\\\.\\") || startsWithNoCase(hostOutPath, "//./") ||
        startsWithNoCase(hostOutPath, "\\\\?\\") || startsWithNoCase(hostOutPath, "//?/")) {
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

int runProcessWithLiveTee(const std::string &cmdLine,
                          const std::filesystem::path &logFile) {
    /* Invoke child directly via `CreateProcessA` (NEVER `cmd.exe` / `_popen`) so shell
     * metacharacters cannot be interpreted, and stream merged stdout+stderr live via pipe. */
    SECURITY_ATTRIBUTES sa = {};
    sa.nLength = sizeof(sa);
    sa.bInheritHandle = TRUE;

    HANDLE hReadPipe = nullptr;
    HANDLE hWritePipe = nullptr;
    if (!CreatePipe(&hReadPipe, &hWritePipe, &sa, 0)) {
        return -1;
    }
    SetHandleInformation(hReadPipe, HANDLE_FLAG_INHERIT, 0);

    STARTUPINFOA si = {};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdOutput = hWritePipe;
    si.hStdError  = hWritePipe;
    si.hStdInput  = GetStdHandle(STD_INPUT_HANDLE);

    /* Force Python child stdout/stderr to be unbuffered when connected to a pipe so
     * sparse/surgical log lines appear immediately instead of stalling in a 4 KB stdio buffer. */
    SetEnvironmentVariableA("PYTHONUNBUFFERED", "1");

    PROCESS_INFORMATION pi = {};
    std::string mutableCmd = cmdLine;
    BOOL ok = CreateProcessA(
        nullptr,
        &mutableCmd[0],
        nullptr,
        nullptr,
        TRUE,
        0,
        nullptr,
        nullptr,
        &si,
        &pi);
    CloseHandle(hWritePipe);
    if (!ok) {
        CloseHandle(hReadPipe);
        return -1;
    }

    std::ofstream ofs(logFile, std::ios::binary | std::ios::trunc);
    char buf[1024];
    DWORD got = 0;
    while (ReadFile(hReadPipe, buf, sizeof(buf), &got, nullptr) && got > 0) {
        std::fwrite(buf, 1, static_cast<size_t>(got), stdout);
        std::fflush(stdout);
        if (ofs.is_open()) {
            ofs.write(buf, static_cast<std::streamsize>(got));
            ofs.flush();
        }
    }
    if (ofs.is_open()) {
        ofs.flush();
    }

    CloseHandle(hReadPipe);
    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD exitCode = 1;
    GetExitCodeProcess(pi.hProcess, &exitCode);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return static_cast<int>(exitCode);
}

std::string buildSerialFlagSuffix(const std::string &baseClientCmd,
                                  const std::string &explicitPortOverride = std::string()) {
    /* Use libusb + UsbDk backend by default so USB control transfers on `0E8D:0003`
     * work directly without `COMx` serial driver conflicts; pass `--serialport` only
     * when explicitly requested via override or `QUNLOCKING_MTK_SERIALPORT`. */
    if (toLowerAscii(baseClientCmd).find("--serialport") != std::string::npos) {
        return std::string();
    }
    if (!explicitPortOverride.empty() && isSafeIdentifierToken(explicitPortOverride)) {
        return " --serialport " + explicitPortOverride;
    }
    const char *explicitCom = std::getenv("QUNLOCKING_MTK_SERIALPORT");
    if (explicitCom && explicitCom[0] != '\0') {
        std::string portTok(explicitCom);
        if (isSafeIdentifierToken(portTok)) {
            return " --serialport " + portTok;
        }
    }
    return std::string();
}

int executeGuardedReadOnlyMtkCommand(const std::string &baseClientCmd,
                                     const std::string &verb,
                                     const std::string &partitionTarget,
                                     const std::filesystem::path &hostOutFile,
                                     const std::filesystem::path &auditDir,
                                     const std::string &explicitPortOverride = std::string()) {
    const std::string outU8 = hostOutFile.u8string();
    std::string reason;
    if (!verifyStrictReadOnlyMtkAction(baseClientCmd, verb, partitionTarget, outU8, &reason)) {
        std::fprintf(stderr, "[READ-ONLY-GUARD BLOCKED] verb='%s' target='%s': %s\n",
                     verb.c_str(), partitionTarget.c_str(), reason.c_str());
        return -1;
    }

    const std::string serialFlag = buildSerialFlagSuffix(baseClientCmd, explicitPortOverride);
    /* Place `--serialport` AFTER the subcommand (`mtk.py r ... --serialport [PORT]`)
     * because in `mtk.py` `--serialport` takes an optional `nargs='?'` value and placing
     * bare `--serialport` before `r` causes Python `argparse` to consume `r` as the port name! */
    std::string fullCmd;
    if (verb == "printgpt") {
        fullCmd = baseClientCmd + " printgpt" + serialFlag;
    } else {
        fullCmd = baseClientCmd + " r " + partitionTarget + " \"" + outU8 + "\"" + serialFlag;
    }

    /* Append immutable audit record in staging/bundle directory */
    if (!auditDir.empty()) {
        std::error_code ec;
        std::filesystem::create_directories(auditDir, ec);
        std::ofstream auditLog(auditDir / "readonly_audit.log", std::ios::app);
        if (auditLog.is_open()) {
            auditLog << (isDryRunEnabled() ? "[DRY-RUN] " : "[EXEC-RO] ")
                     << fullCmd << "\n";
        }
    }

    if (isDryRunEnabled()) {
        std::printf("[READ-ONLY DRY-RUN] Would execute: %s\n", fullCmd.c_str());
        return 0;
    }

    std::printf("[READ-ONLY GUARD OK] Pre-warmed USB/VCOM listener ready: %s\n", fullCmd.c_str());
    std::fflush(stdout);
    if (verb == "printgpt") {
        return runProcessWithLiveTee(fullCmd, hostOutFile);
    }
    std::filesystem::path stepLog = auditDir.empty()
        ? (hostOutFile.parent_path() / "mtk_read_last.log")
        : (auditDir / "mtk_read_last.log");
    return runProcessWithLiveTee(fullCmd, stepLog);
}

int executeGuardedReadOnlyMtkBatchRead(const std::string &baseClientCmd,
                                       const std::vector<std::string> &partNames,
                                       const std::vector<std::filesystem::path> &outFiles,
                                       const std::filesystem::path &auditDir,
                                       const std::string &explicitPortOverride = std::string()) {
    if (partNames.empty() || partNames.size() != outFiles.size()) return -1;
    std::string joinedParts;
    std::string joinedFiles;
    for (size_t i = 0; i < partNames.size(); ++i) {
        std::string outU8 = outFiles[i].u8string();
        std::string reason;
        if (!verifyStrictReadOnlyMtkAction(baseClientCmd, "r", partNames[i], outU8, &reason)) {
            std::fprintf(stderr, "[READ-ONLY-GUARD BLOCKED] batch target='%s': %s\n",
                         partNames[i].c_str(), reason.c_str());
            return -1;
        }
        if (i > 0) {
            joinedParts.push_back(',');
            joinedFiles.push_back(',');
        }
        joinedParts += partNames[i];
        joinedFiles += "\"" + outU8 + "\"";
    }

    const std::string serialFlag = buildSerialFlagSuffix(baseClientCmd, explicitPortOverride);
    std::string fullCmd = baseClientCmd + " r " + joinedParts + " " + joinedFiles + " --generatekeys" + serialFlag;
    if (!auditDir.empty()) {
        std::error_code ec;
        std::filesystem::create_directories(auditDir, ec);
        std::ofstream auditLog(auditDir / "readonly_audit.log", std::ios::app);
        if (auditLog.is_open()) {
            auditLog << (isDryRunEnabled() ? "[DRY-RUN] " : "[EXEC-RO] ")
                     << fullCmd << "\n";
        }
    }
    if (isDryRunEnabled()) {
        std::printf("[READ-ONLY DRY-RUN] Would execute single-session batch read:\n  %s\n", fullCmd.c_str());
        return 0;
    }
    std::printf("[READ-ONLY GUARD OK] Pre-warmed single-session batch listener ready:\n  %s\n", fullCmd.c_str());
    std::fflush(stdout);
    std::filesystem::path batchLog = auditDir.empty()
        ? (outFiles[0].parent_path() / "mtk_batch_read.log")
        : (auditDir / "mtk_batch_read.log");
    return runProcessWithLiveTee(fullCmd, batchLog);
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
    bool ok = false;
    if (BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_SHA256_ALGORITHM, nullptr,
                                    BCRYPT_ALG_HANDLE_HMAC_FLAG) == 0) {
        if (BCryptCreateHash(hAlg, &hHash, nullptr, 0,
                             const_cast<PUCHAR>(key), static_cast<ULONG>(keyLen), 0) == 0) {
            NTSTATUS st = 0;
            if (msgLen > 0 && msg) {
                st = BCryptHashData(hHash, const_cast<PUCHAR>(msg), static_cast<ULONG>(msgLen), 0);
            }
            if (st == 0 && BCryptFinishHash(hHash, digest, sizeof(digest), 0) == 0) {
                ok = true;
            }
            BCryptDestroyHash(hHash);
        }
        BCryptCloseAlgorithmProvider(hAlg, 0);
    }
    return ok ? QByteArray(reinterpret_cast<const char *>(digest), sizeof(digest)) : QByteArray();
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
    if (!isStrictComPortName(comPort)) {
        std::fprintf(stderr, "[READ-ONLY-GUARD BLOCKED] Invalid COM port name: '%s'\n", comPort.c_str());
        return false;
    }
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

        /* Mode 3A: External `mtkclient` command bridge (`QUNLOCKING_MTKCLIENT_CMD` / `QUNLOCKING_MTK_CLIENT_CMD` or auto-detected `mtk.py`) */
        const char *envCmd = std::getenv("QUNLOCKING_MTKCLIENT_CMD");
        if (!envCmd || envCmd[0] == '\0') {
            envCmd = std::getenv("QUNLOCKING_MTK_CLIENT_CMD");
        }
        auto resolveAutoMtkClientCmd = []() -> std::string {
            static const char *const kProbePaths[] = {
                "F:\\tools\\mtkclient\\mtk.py",
                "F:\\mtkclient\\mtk.py",
                "C:\\tools\\mtkclient\\mtk.py",
                "C:\\mtkclient\\mtk.py"
            };
            std::error_code ec;
            for (const char *p : kProbePaths) {
                if (std::filesystem::is_regular_file(std::filesystem::u8path(p), ec)) {
                    return std::string("python \"") + p + "\"";
                }
            }
            return std::string("python -m mtk");
        };
        if (startsWithNoCase(port, "mtkclient") || (envCmd && envCmd[0] != '\0')) {
            m_mtkClientCmd = (envCmd && envCmd[0] != '\0') ? std::string(envCmd) : resolveAutoMtkClientCmd();
            /* Optional `mtkclient:COM4` suffix passes explicit VCOM port without mutating process env */
            m_explicitSerialPort.clear();
            if (startsWithNoCase(port, "mtkclient:") && port.size() > 10) {
                std::string subPort = port.substr(10);
                if (isStrictComPortName(subPort)) {
                    m_explicitSerialPort = subPort;
                }
            }
            std::error_code ec;
            /* Write directly to `QUNLOCKING_MTK_OUT_DIR` (e.g. `F:\...\bundles\redmi_note9`) when set
             * so large `userdata.img` (~110 GB) never fills `C:\Temp` and never needs copying twice! */
            const char *directOutEnv = std::getenv("QUNLOCKING_MTK_OUT_DIR");
            if (directOutEnv && directOutEnv[0] != '\0') {
                m_bundleDir = std::filesystem::u8path(directOutEnv);
            } else {
                m_bundleDir = std::filesystem::temp_directory_path(ec) / "qunlocking_mtkclient_staging";
            }
            std::filesystem::create_directories(m_bundleDir, ec);
            /* Stale-artifact cleanup policy:
             *  - default temp staging dir: always clean (unless QUNLOCKING_KEEP_STAGING=1);
             *  - direct output dir (`QUNLOCKING_MTK_OUT_DIR`): clean only when the caller
             *    explicitly asks for a fresh single-pass run (`--fresh` / `QUNLOCKING_MTK_FRESH=1`),
             *    so EVERY partition is re-read from offset 0 in ONE BROM session instead of
             *    resuming partial files across runs. `readonly_audit.log` (append-only audit
             *    trail) always survives the wipe. */
            const char *keepStaged = std::getenv("QUNLOCKING_KEEP_STAGING");
            const char *freshEnv = std::getenv("QUNLOCKING_MTK_FRESH");
            const bool freshRequested = (freshEnv && freshEnv[0] == '1');
            const bool directOut = (directOutEnv && directOutEnv[0] != '\0');
            const bool wipeStale = directOut ? freshRequested : (!keepStaged || keepStaged[0] != '1');
            if (!isDryRunEnabled() && wipeStale) {
                for (const auto &entry : std::filesystem::directory_iterator(m_bundleDir, ec)) {
                    if (entry.is_regular_file(ec) && entry.path().filename() != "readonly_audit.log") {
                        std::filesystem::remove(entry.path(), ec);
                    }
                }
            }
            m_mode = Mode::MtkClientBridge;
            m_hwCode = 0x0707;
            m_teeType = ANDROID_TEE_TRUSTONIC_KINIBI;
            /* Run single-session batch read directly during `connectDevice` so Python is already
             * pre-warmed BEFORE cable plug and extracts all keymaster/metadata partitions in ONE
             * single handshake without dropping back to battery charging between processes! */
            m_connected = runMtkClientSingleSessionAcquire();
            queryProviderAssets();
            return m_connected;
        }

        /* Mode 3B: Direct Win32 COMx BROM probe */
        if (isStrictComPortName(port)) {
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
        m_explicitSerialPort.clear();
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
            if (m_mode == Mode::BundleDir || m_mode == Mode::MtkClientBridge) {
                std::filesystem::path rpmbFile = m_bundleDir / "rpmb.bin";
                std::error_code ec;
                if (isDryRunEnabled()) {
                    if (m_mode == Mode::MtkClientBridge) {
                        executeGuardedReadOnlyMtkCommand(m_mtkClientCmd, "r", "rpmb", rpmbFile, m_bundleDir, m_explicitSerialPort);
                    }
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
            if (m_mode == Mode::BundleDir || m_mode == Mode::MtkClientBridge) {
                const char *dumpUserEnv = std::getenv("QUNLOCKING_MTK_DUMP_USERDATA");
                const bool dumpFullUserdata = (dumpUserEnv && dumpUserEnv[0] == '1');

                if (m_mode == Mode::MtkClientBridge) {
                    if (isDryRunEnabled()) {
                        for (const auto &p : m_partitions) {
                            if (!dumpFullUserdata && p.name == "userdata") continue;
                            callback->onDataChunk(reinterpret_cast<const uint8_t *>(p.name.data()), p.name.size());
                        }
                        return true;
                    }
                    /* When individual `.img` partition files were already written directly into `m_bundleDir`
                     * on disk, do NOT duplicate 110+ GB into a concatenated `physical.img` file! Instead,
                     * stream only `gpt.img` (or a small header marker) into `physical.img` so `unlock-fbe`
                     * mounts `metadata.img` / `md_udc.img` and `userdata.img` directly with zero disk waste. */
                    inspectExtractedTeeImages(m_bundleDir);
                    std::error_code ec;
                    std::filesystem::path gptFile = m_bundleDir / "gpt.img";
                    if (std::filesystem::is_regular_file(gptFile, ec)) {
                        return streamFileToCallback(gptFile, callback);
                    }
                }

                std::filesystem::path physImg = m_bundleDir / "physical.img";
                std::error_code ec;
                if (std::filesystem::is_regular_file(physImg, ec)) {
                    return streamFileToCallback(physImg, callback);
                }

                size_t dumpedCount = 0;
                for (const auto &p : m_partitions) {
                    if (m_mode == Mode::MtkClientBridge && !dumpFullUserdata && p.name == "userdata") {
                        continue;
                    }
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
        if (!m_connected || !callback || !isSafeIdentifierToken(partitionName)) {
            return false;
        }

        if (m_mode == Mode::BundleDir || m_mode == Mode::MtkClientBridge) {
            std::error_code ec;
            std::filesystem::path p1 = m_bundleDir / (partitionName + ".img");
            std::filesystem::path p2 = m_bundleDir / (partitionName + ".bin");
            std::filesystem::path p3 = m_bundleDir / partitionName;
            if (m_mode == Mode::MtkClientBridge && isDryRunEnabled()) {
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
        MtkClientBridge,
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
                std::error_code sizeEc;
                uint64_t sz = static_cast<uint64_t>(std::filesystem::file_size(p, sizeEc));
                if (sizeEc) sz = 0;
                m_partitions.push_back({stem, runningOffset, sz, 0U});
                runningOffset += sz;
            }
        }
        if (m_partitions.empty() && std::filesystem::is_regular_file(dir / "physical.img", ec)) {
            std::error_code sizeEc;
            uint64_t sz = static_cast<uint64_t>(std::filesystem::file_size(dir / "physical.img", sizeEc));
            if (sizeEc) sz = 0;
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
                if (m_preloadedKeys.find(2U) == m_preloadedKeys.end()) {
                    cacheHexKey(2U, "mtee");
                }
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

    bool runMtkClientSingleSessionAcquire() {
        const char *dumpUserEnv = std::getenv("QUNLOCKING_MTK_DUMP_USERDATA");
        const bool dumpFullUserdata = (dumpUserEnv && dumpUserEnv[0] == '1');
        const char *surgicalEnv = std::getenv("QUNLOCKING_MTK_SURGICAL_KEYS");
        const bool surgicalUserdata = (!dumpFullUserdata && surgicalEnv && surgicalEnv[0] == '1');

#if defined(_WIN32)
        if (surgicalUserdata) {
            _putenv_s("QUNLOCKING_SURGICAL_USERDATA", "1");
        } else {
            _putenv_s("QUNLOCKING_SURGICAL_USERDATA", "0");
        }
#endif

        std::vector<std::string> candidateParts = {
            "gpt", "md_udc", "metadata", "tee1", "tee2", "vbmeta", "nvcfg", "nvdata", "protect1", "seccfg"
        };
        if (dumpFullUserdata || surgicalUserdata) {
            candidateParts.push_back("userdata");
        }

        /* Snapshot on-disk size of all candidate images so a zero-progress attempt (deterministic
         * cable/link problem) can stop the auto-retry loop instead of spinning forever. */
        const auto sumCandidateImgBytes = [&]() -> uint64_t {
            std::error_code sec;
            uint64_t total = 0;
            for (const auto &p : candidateParts) {
                const std::filesystem::path fImg = m_bundleDir / (p + ".img");
                if (std::filesystem::is_regular_file(fImg, sec) && !sec) {
                    std::error_code szEc;
                    const uint64_t sz = static_cast<uint64_t>(std::filesystem::file_size(fImg, szEc));
                    if (!szEc) {
                        total += sz;
                    }
                }
            }
            return total;
        };

        /* Bounded auto-retry: a mid-packet USB stall can still abort a batch run even with the
         * per-partition recovery inside mtkclient (`status()` short-read guard + clear_halt).
         * Each re-run re-handshakes BROM and mtkclient's `readflash()` resumes partial partitions
         * from their 64 KB-aligned on-disk size, so transient link errors self-heal within ONE
         * `acquire-device` invocation. Stops early when an attempt produced no on-disk progress. */
        const int kMaxAcquireAttempts = 3;
        int rc = -1;
        for (int attempt = 0; attempt < kMaxAcquireAttempts; ++attempt) {
            /* Pass all candidate partitions to mtkclient so `readflash()` performs exact-size
             * GPT skip for completed images and 64 KB-aligned resume for any truncated/failed
             * images (e.g., `tee1.img` / `tee2.img` aborted mid-packet at 1.2 MB / 5 MB). */
            std::error_code ec;
            std::vector<std::string> targetParts;
            std::vector<std::filesystem::path> outFiles;
            for (const auto &p : candidateParts) {
                std::filesystem::path fImg = m_bundleDir / (p + ".img");
                /* When switching from an aborted partial sequential userdata dump (< 1 GB non-sparse)
                 * to `--surgical-keys`, remove the small prefix file; if an NTFS Sparse `userdata.img`
                 * of full partition size already exists, keep it so `surgical_userdata.py` resumes
                 * instantly from `FSCTL_QUERY_ALLOCATED_RANGES` without re-reading completed USB blocks! */
                if (!isDryRunEnabled() && p == "userdata" && surgicalUserdata &&
                    std::filesystem::is_regular_file(fImg, ec)) {
                    bool isSparseAttr = false;
#if defined(_WIN32)
                    DWORD attrs = GetFileAttributesW(fImg.c_str());
                    if (attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_SPARSE_FILE) != 0) {
                        isSparseAttr = true;
                    }
#endif
                    if (!isSparseAttr) {
                        std::filesystem::remove(fImg, ec);
                    }
                }
                targetParts.push_back(p);
                outFiles.push_back(fImg);
            }
            if (targetParts.empty()) {
                loadBundleMetadata(m_bundleDir);
                return !m_partitions.empty();
            }

            const uint64_t bytesBefore = sumCandidateImgBytes();
            if (attempt > 0) {
                std::printf("[MTK-BRIDGE] Retry %d/%d: resuming partial/failed partitions from on-disk state\n",
                            attempt + 1, kMaxAcquireAttempts);
                std::fflush(stdout);
            }
            rc = executeGuardedReadOnlyMtkBatchRead(m_mtkClientCmd, targetParts, outFiles, m_bundleDir, m_explicitSerialPort);

            if (isDryRunEnabled()) {
                m_partitions.clear();
                uint64_t off = 0;
                for (const auto &name : targetParts) {
                    m_partitions.push_back({name, off, 4096ULL, 0U});
                    off += 4096ULL;
                }
                return (rc == 0);
            }

            /* Check batch log for per-partition USB read failures ("Failed to dump sector")
             * because `mtk.py` continues to subsequent partitions and can still exit 0! */
            std::vector<std::string> failedDumpLines;
            {
                std::ifstream logIfs(m_bundleDir / "mtk_batch_read.log");
                std::string logLine;
                while (std::getline(logIfs, logLine)) {
                    if (logLine.find("Failed to dump sector") != std::string::npos) {
                        failedDumpLines.push_back(logLine);
                    }
                }
            }
            if (rc == 0 && failedDumpLines.empty()) {
                break;
            }
            if (!failedDumpLines.empty()) {
                std::fprintf(stderr, "[MTK-BRIDGE] Detected %zu failed/truncated partition dump(s) in batch log:\n",
                             failedDumpLines.size());
                for (const auto &fl : failedDumpLines) {
                    std::fprintf(stderr, "  %s\n", fl.c_str());
                }
                if (rc == 0) {
                    rc = 2; /* Trigger bounded retry to resume truncated partitions */
                }
            }

            const uint64_t bytesAfter = sumCandidateImgBytes();
            if (bytesAfter <= bytesBefore) {
                std::fprintf(stderr, "[MTK-BRIDGE] Attempt %d wrote no new bytes (%llu total on disk); "
                                     "stopping auto-retry — check USB cable/port and re-run to resume.\n",
                             attempt + 1, static_cast<unsigned long long>(bytesAfter));
                break;
            }
            std::fprintf(stderr, "[MTK-BRIDGE] Batch read exited with code %d after +%.1f MB; re-handshaking BROM to resume...\n",
                         rc, static_cast<double>(bytesAfter - bytesBefore) / (1024.0 * 1024.0));
        }

        if (rc != 0) {
            std::fprintf(stderr, "[MTK-BRIDGE] Batch read exited with non-zero code (%d). Re-run to resume remaining blocks.\n", rc);
            return false;
        }

        /* Parse hwCode (`0x0766`, `0x0707`, ...) from live batch log and load extracted `.img` files */
        parseHwCodeAndPartitionsFromLog(m_bundleDir / "mtk_batch_read.log");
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
    std::string                                m_mtkClientCmd;
    std::string                                m_serialPort;
    std::string                                m_explicitSerialPort;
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
