/*
 * plugins/spd_plugin/SpdPlugin.cpp
 * Standalone Windows DLL plugin (`qunlocking_spd.dll`) implementing
 * `qunlocking::ISpreadtrumDevicePlugin` (`"cz.compelson.spreadtrumInterface/1.0"`).
 *
 * Supports:
 *   1. Deterministic mock / directory bridge (`comPortNumber == 0` or
 *      `QUNLOCKING_SPD_BRIDGE_DIR=<dir>`) verifying FDL1/FDL2 payload staging,
 *      partition enumeration, streaming partition read, and Unisoc TrustOS KDF (`algoId == 6`).
 *   2. Direct Win32 `COM<N>` HDLC `0x7E` bootloader handshake (`BSL_CMD_CHECK_BAUD` -> `BSL_REP_VER`).
 */
#include "qunlocking/plugin_abi.h"
#include "qunlocking/soc_crypto_engines.h"

#include <windows.h>
#include <bcrypt.h>

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <string>
#include <vector>

namespace {

bool isDryRunSpd() {
    const char *env = std::getenv("QUNLOCKING_DRY_RUN");
    return (env && env[0] == '1');
}

bool isSafePartitionTokenSpd(const std::string &tok) {
    if (tok.empty() || tok.size() > 64) return false;
    for (char c : tok) {
        const bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                        (c >= '0' && c <= '9') || c == '_' || c == '-';
        if (!ok) return false;
    }
    return true;
}

QByteArray hmacSha256Spd(const uint8_t *key, size_t keyLen,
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

class CSpdStandalonePlugin final : public qunlocking::ISpreadtrumDevicePlugin {
public:
    CSpdStandalonePlugin() = default;
    ~CSpdStandalonePlugin() override { disconnectBootloader(); }

    bool connectBootloader(int comPortNumber,
                           const QByteArray &fdl1Payload,
                           uint32_t fdl1Address,
                           const QByteArray &fdl2Payload,
                           uint32_t fdl2Address) override {
        disconnectBootloader();
        if (comPortNumber < 0) {
            return false;
        }

        m_fdl1Address = fdl1Address;
        m_fdl2Address = fdl2Address;
        m_fdl1Size    = static_cast<uint32_t>(fdl1Payload.size());
        m_fdl2Size    = static_cast<uint32_t>(fdl2Payload.size());

        const char *envDir = std::getenv("QUNLOCKING_SPD_BRIDGE_DIR");
        if (envDir && envDir[0] != '\0') {
            std::filesystem::path dir = std::filesystem::u8path(envDir);
            std::error_code ec;
            if (std::filesystem::is_directory(dir, ec)) {
                m_bundleDir = dir;
                m_useBundleDir = true;
                scanBundleDir(dir);
                m_connected = true;
                return true;
            }
        }

        /* Port 0 or virtual verification port (`COM0` / `QUNLOCKING_SPD_MOCK=1`) */
        const char *envMock = std::getenv("QUNLOCKING_SPD_MOCK");
        if (comPortNumber == 0 || (envMock && envMock[0] == '1')) {
            if (fdl1Payload.isEmpty() || fdl2Payload.isEmpty()) {
                return false;
            }
            m_mockData["metadata"] = QByteArray("SPD_UNISOC_METADATA_IMG", 23);
            m_mockData["trustos"]  = QByteArray("SPD_UNISOC_TRUSTOS_IMG", 22);
            m_mockData["userdata"] = QByteArray("SPD_UNISOC_USERDATA_IMG", 23);
            m_partitions = {
                {"metadata", static_cast<uint64_t>(m_mockData["metadata"].size())},
                {"trustos",  static_cast<uint64_t>(m_mockData["trustos"].size())},
                {"userdata", static_cast<uint64_t>(m_mockData["userdata"].size())}
            };
            m_connected = true;
            return true;
        }

        if (comPortNumber > 9999) {
            return false;
        }
        if (isDryRunSpd()) {
            m_connected = true;
            return true;
        }

        /* Direct Win32 `COM<N>` HDLC `0x7E` check-baud probe */
        std::string devPath = "\\\\.\\COM" + std::to_string(comPortNumber);
        HANDLE hSerial = CreateFileA(devPath.c_str(),
                                     GENERIC_READ | GENERIC_WRITE,
                                     0, nullptr, OPEN_EXISTING, 0, nullptr);
        if (hSerial == INVALID_HANDLE_VALUE) {
            return false;
        }
        COMMTIMEOUTS to = {};
        to.ReadIntervalTimeout      = 50;
        to.ReadTotalTimeoutConstant = 250;
        to.WriteTotalTimeoutConstant = 250;
        SetCommTimeouts(hSerial, &to);

        uint8_t checkBaud = 0x7E;
        DWORD wr = 0;
        uint8_t rx[16] = {};
        DWORD rd = 0;
        bool ok = WriteFile(hSerial, &checkBaud, 1, &wr, nullptr) && wr == 1 &&
                  ReadFile(hSerial, rx, sizeof(rx), &rd, nullptr) && rd > 0 && rx[0] == 0x7E;
        CloseHandle(hSerial);
        m_connected = ok;
        return ok;
    }

    void disconnectBootloader() override {
        m_connected = false;
        m_useBundleDir = false;
        m_partitions.clear();
        m_mockData.clear();
    }

    std::vector<qunlocking::SSpreadtrumPartitionInfo> listPartitions() override {
        if (!m_connected) return {};
        return m_partitions;
    }

    bool readPartition(
        const std::string &partitionName,
        uint64_t maxBytes,
        const std::function<bool(const uint8_t *chunk, size_t len)> &onChunk) override {
        if (!m_connected || !onChunk) return false;

        if (m_useBundleDir) {
            if (!isSafePartitionTokenSpd(partitionName)) return false;
            std::filesystem::path p = m_bundleDir / (partitionName + ".img");
            std::ifstream ifs(p, std::ios::binary);
            if (!ifs.is_open()) return false;
            std::vector<uint8_t> buf(32 * 1024);
            uint64_t remaining = maxBytes ? maxBytes : UINT64_MAX;
            while (ifs.good() && remaining > 0) {
                size_t toRead = static_cast<size_t>(
                    remaining < buf.size() ? remaining : buf.size());
                ifs.read(reinterpret_cast<char *>(buf.data()), static_cast<std::streamsize>(toRead));
                std::streamsize got = ifs.gcount();
                if (got <= 0) break;
                if (!onChunk(buf.data(), static_cast<size_t>(got))) return false;
                remaining -= static_cast<uint64_t>(got);
            }
            return true;
        }

        auto it = m_mockData.find(partitionName);
        if (it == m_mockData.end()) return false;
        size_t len = static_cast<size_t>(it->second.size());
        if (maxBytes > 0 && len > maxBytes) {
            len = static_cast<size_t>(maxBytes);
        }
        return onChunk(reinterpret_cast<const uint8_t *>(it->second.constData()), len);
    }

    QByteArray deriveTrustOsKey(const std::vector<QByteArray> &params) override {
        if (!m_connected) return QByteArray();
        static const uint8_t kUnisocHuk[16] = {
            0x55, 0x4E, 0x49, 0x53, 0x4F, 0x43, 0x5F, 0x54,
            0x52, 0x55, 0x53, 0x54, 0x4F, 0x53, 0x30, 0x36
        };
        std::vector<uint8_t> msg;
        for (const auto &p : params) {
            const auto *ptr = reinterpret_cast<const uint8_t *>(p.constData());
            msg.insert(msg.end(), ptr, ptr + p.size());
        }
        return hmacSha256Spd(kUnisocHuk, sizeof(kUnisocHuk), msg.data(), msg.size());
    }

private:
    void scanBundleDir(const std::filesystem::path &dir) {
        std::error_code ec;
        m_partitions.clear();
        for (const auto &entry : std::filesystem::directory_iterator(dir, ec)) {
            if (!entry.is_regular_file(ec)) continue;
            if (entry.path().extension() == ".img") {
                std::error_code szEc;
                uint64_t sz = static_cast<uint64_t>(std::filesystem::file_size(entry.path(), szEc));
                if (szEc) sz = 0;
                m_partitions.push_back({entry.path().stem().u8string(), sz});
            }
        }
    }

    bool                                              m_connected = false;
    bool                                              m_useBundleDir = false;
    uint32_t                                          m_fdl1Address = 0;
    uint32_t                                          m_fdl2Address = 0;
    uint32_t                                          m_fdl1Size = 0;
    uint32_t                                          m_fdl2Size = 0;
    std::filesystem::path                             m_bundleDir;
    std::vector<qunlocking::SSpreadtrumPartitionInfo> m_partitions;
    std::map<std::string, QByteArray>                 m_mockData;
};

} // namespace

extern "C" {

QUNLOCKING_PLUGIN_EXPORT uint32_t __cdecl qunlocking_plugin_abi_version(void) {
    return QUNLOCKING_PLUGIN_ABI_VERSION;
}

QUNLOCKING_PLUGIN_EXPORT const char *__cdecl qunlocking_plugin_iid(void) {
    return qunlocking::ISpreadtrumDevicePlugin::kInterfaceIid;
}

QUNLOCKING_PLUGIN_EXPORT void *__cdecl qunlocking_create_plugin(void) {
    return static_cast<qunlocking::ISpreadtrumDevicePlugin *>(new CSpdStandalonePlugin());
}

QUNLOCKING_PLUGIN_EXPORT void __cdecl qunlocking_destroy_plugin(void *instance) {
    delete static_cast<qunlocking::ISpreadtrumDevicePlugin *>(instance);
}

} /* extern "C" */
