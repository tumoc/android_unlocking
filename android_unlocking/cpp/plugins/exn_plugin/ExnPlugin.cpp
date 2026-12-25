/*
 * plugins/exn_plugin/ExnPlugin.cpp
 * Standalone Windows DLL plugin (`qunlocking_exn.dll`) implementing
 * `qunlocking::IExynosDevicePlugin` (`"cz.compelson.exynosInterface/1.0"`).
 *
 * Supports:
 *   1. Deterministic mock / staging mode (`COM0` or `QUNLOCKING_EXN_MOCK=1`)
 *      verifying Odin connection and custom recovery + ramdisk/obexserver upload.
 *   2. Direct Win32 `COM<N>` Odin `"ODIN"` -> `"LOKE"` 4-byte protocol handshake.
 */
#include "qunlocking/plugin_abi.h"
#include "qunlocking/soc_crypto_engines.h"

#include <windows.h>

#include <cstdlib>
#include <cstring>
#include <map>
#include <string>

namespace {

bool isDryRunExn() {
    const char *env = std::getenv("QUNLOCKING_DRY_RUN");
    return (env && env[0] == '1');
}

bool isStrictComPortExn(const std::string &port) {
    if (port.size() < 4 || port.size() > 8) return false;
    if ((port[0] != 'C' && port[0] != 'c') ||
        (port[1] != 'O' && port[1] != 'o') ||
        (port[2] != 'M' && port[2] != 'm')) {
        return false;
    }
    unsigned long num = 0;
    for (size_t i = 3; i < port.size(); ++i) {
        if (port[i] < '0' || port[i] > '9') return false;
        num = num * 10UL + static_cast<unsigned long>(port[i] - '0');
    }
    return num >= 1UL && num <= 9999UL;
}

std::string qstrToStdExn(const QString &s) {
    QByteArray b = s.toUtf8();
    return b.isEmpty() ? std::string() : std::string(b.constData(), static_cast<size_t>(b.size()));
}

class CExnStandalonePlugin final : public qunlocking::IExynosDevicePlugin {
public:
    CExnStandalonePlugin() = default;
    ~CExnStandalonePlugin() override { disconnectOdin(); }

    bool connectOdin(const QString &comPortName) override {
        disconnectOdin();
        std::string port = qstrToStdExn(comPortName);
        if (port.empty()) return false;

        const char *envMock = std::getenv("QUNLOCKING_EXN_MOCK");
        if (port == "COM0" || (envMock && envMock[0] == '1')) {
            m_connected = true;
            m_mockMode = true;
            return true;
        }

        if (!isStrictComPortExn(port)) {
            return false;
        }
        if (isDryRunExn()) {
            m_connected = true;
            m_mockMode = true;
            return true;
        }

        std::string devPath = "\\\\.\\" + port;
        HANDLE hSerial = CreateFileA(devPath.c_str(),
                                     GENERIC_READ | GENERIC_WRITE,
                                     0, nullptr, OPEN_EXISTING, 0, nullptr);
        if (hSerial == INVALID_HANDLE_VALUE) {
            return false;
        }

        COMMTIMEOUTS to = {};
        to.ReadIntervalTimeout       = 50;
        to.ReadTotalTimeoutConstant  = 500;
        to.WriteTotalTimeoutConstant = 500;
        SetCommTimeouts(hSerial, &to);

        const char kOdinTx[4] = { 'O', 'D', 'I', 'N' };
        char rx[4] = {};
        DWORD wr = 0;
        DWORD rd = 0;
        bool ok = WriteFile(hSerial, kOdinTx, 4, &wr, nullptr) && wr == 4 &&
                  ReadFile(hSerial, rx, 4, &rd, nullptr) && rd == 4 &&
                  std::memcmp(rx, "LOKE", 4) == 0;
        if (ok) {
            m_serialHandle = hSerial;
            m_connected = true;
            return true;
        }
        CloseHandle(hSerial);
        return false;
    }

    void disconnectOdin() override {
        if (m_serialHandle != INVALID_HANDLE_VALUE) {
            CloseHandle(m_serialHandle);
            m_serialHandle = INVALID_HANDLE_VALUE;
        }
        m_connected = false;
        m_mockMode = false;
        m_uploadedBytes = 0;
    }

    bool uploadRecoveryAndRamdisk(
        const QByteArray &payload,
        const std::map<std::string, QByteArray> &ramdiskAndObexFiles) override {
        if (!m_connected) {
            return false;
        }
        if (!m_mockMode && isDryRunExn()) {
            return false;
        }
        if (payload.isEmpty() && ramdiskAndObexFiles.empty()) {
            return false;
        }
        m_uploadedBytes = static_cast<size_t>(payload.size());
        for (const auto &kv : ramdiskAndObexFiles) {
            m_uploadedBytes += static_cast<size_t>(kv.second.size());
        }
        return m_uploadedBytes > 0;
    }

private:
    HANDLE m_serialHandle  = INVALID_HANDLE_VALUE;
    bool   m_connected     = false;
    bool   m_mockMode      = false;
    size_t m_uploadedBytes = 0;
};

} // namespace

extern "C" {

QUNLOCKING_PLUGIN_EXPORT uint32_t __cdecl qunlocking_plugin_abi_version(void) {
    return QUNLOCKING_PLUGIN_ABI_VERSION;
}

QUNLOCKING_PLUGIN_EXPORT const char *__cdecl qunlocking_plugin_iid(void) {
    return qunlocking::IExynosDevicePlugin::kInterfaceIid;
}

QUNLOCKING_PLUGIN_EXPORT void *__cdecl qunlocking_create_plugin(void) {
    return static_cast<qunlocking::IExynosDevicePlugin *>(new CExnStandalonePlugin());
}

QUNLOCKING_PLUGIN_EXPORT void __cdecl qunlocking_destroy_plugin(void *instance) {
    delete static_cast<qunlocking::IExynosDevicePlugin *>(instance);
}

} /* extern "C" */
