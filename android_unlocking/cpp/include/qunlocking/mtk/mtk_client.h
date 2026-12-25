/*
 * include/qunlocking/mtk/mtk_client.h
 * Top-level MediaTek client orchestration in C++17.
 *
 * Ports:
 *   - `Library/mtk_class.py` (`Mtk`)
 *
 * Composition:
 *   - `CMtkPreloader` (`mtk_preloader.h`)
 *   - `CDaConfig` (`mtk_daconfig.h`)
 *   - `CDaLoader` (`mtk_daloader.h`)
 */
#ifndef MOBILEDIT_QUNLOCKING_MTK_CLIENT_H
#define MOBILEDIT_QUNLOCKING_MTK_CLIENT_H

#include "qunlocking/mtk/mtk_config.h"
#include "qunlocking/mtk/mtk_daconfig.h"
#include "qunlocking/mtk/mtk_daloader.h"
#include "qunlocking/mtk/mtk_preloader.h"
#include "qunlocking/mtk/mtk_transport.h"

#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <vector>

namespace qunlocking {
namespace mtk {

using MtkClientLogFn = std::function<void(const std::string &msg)>;

class CMtkClient {
public:
    /* Hook for P4 PLTools::crash(mode) / runpayload when needed. */
    using CrashHookFn = std::function<bool(int mode)>;

    CMtkClient(IMtkUsbTransport &transport, SMtkClientConfig &config,
               bool preinit = true);

    void setLogFn(const MtkClientLogFn &logFn);
    const std::string &lastError() const { return m_lastError; }

    /* `Mtk.setup(vid, pid, interface)`: resolves interface from
     * `defaultUsbIdEntries()` when `vid != -1 && pid != -1 && interface == -1`. */
    void setup(int vid = -1, int pid = -1, int iface = -1);

    /* `Mtk.parse_preloader(data / filename)`: parses GFH header `0x014D4D4D`
     * (`MMM\x01`), returning `daaddr + jump_offset` and `data[jump_offset:]`.
     * Non-GFH shellcode falls back to `chipConfig.daPayloadAddr`. */
    bool parsePreloader(const std::vector<uint8_t> &preloader,
                        uint32_t &outDaAddr,
                        std::vector<uint8_t> &outDaData) const;
    bool parsePreloaderFromFile(const std::string &path,
                                uint32_t &outDaAddr,
                                std::vector<uint8_t> &outDaData) const;

    /* `Mtk.patch_preloader_security_da1` / `patch_preloader_security_da2`.
     * `outPatched` is set to true if at least one signature matched. */
    std::vector<uint8_t> patchPreloaderSecurityDa1(
        const std::vector<uint8_t> &data, bool *outPatched = nullptr) const;
    std::vector<uint8_t> patchPreloaderSecurityDa2(
        const std::vector<uint8_t> &data, bool *outPatched = nullptr) const;

    /* `Mtk.crasher(display, mode)`: attempts to crash DA into BROM using the
     * crash hook (modes 0..3 or explicit mode) and re-runs `preloader.init()`. */
    bool crasher(bool display = true, std::optional<int> mode = std::nullopt);

    void setCrashHook(CrashHookFn fn) { m_crashHook = std::move(fn); }

    bool isReinited() const { return m_reinited; }
    void setReinited(bool r) { m_reinited = r; }

    IMtkUsbTransport &transport() { return m_transport; }
    SMtkClientConfig &config() { return m_config; }
    const SMtkClientConfig &config() const { return m_config; }
    CDaConfig &daConfig() { return m_daConfig; }
    const CDaConfig &daConfig() const { return m_daConfig; }
    CMtkPreloader &preloader() { return m_preloader; }
    CDaLoader &daLoader() { return m_daLoader; }

private:
    void info(const std::string &msg) const;
    void warning(const std::string &msg) const;
    void error(const std::string &msg) const;

    IMtkUsbTransport &m_transport;
    SMtkClientConfig &m_config;
    CDaConfig         m_daConfig;
    CMtkPreloader     m_preloader;
    CDaLoader         m_daLoader;
    bool              m_reinited = false;
    CrashHookFn       m_crashHook;
    MtkClientLogFn    m_logFn;
    mutable std::string m_lastError;
};

} // namespace mtk
} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_MTK_CLIENT_H */
