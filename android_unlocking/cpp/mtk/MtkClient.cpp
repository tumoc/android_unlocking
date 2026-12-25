/*
 * mtk/MtkClient.cpp
 * Top-level MediaTek client orchestration (`Library/mtk_class.py` `Mtk`).
 */
#include "qunlocking/mtk/mtk_client.h"

#include <cstring>
#include <fstream>
#include <iterator>

namespace qunlocking {
namespace mtk {

namespace {

struct SPatchRule {
    const char *patternHex;
    const char *replaceHex;
    const char *label;
    bool        wildcardByte4; /* `\x14\x2C\xF6.\xFE\xE7` wildcard at index 3 */
};

std::vector<uint8_t> hexToBytes(const char *hex) {
    auto nib = [](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        return -1;
    };
    std::vector<uint8_t> out;
    if (!hex) return out;
    for (size_t i = 0; hex[i] != '\0' && hex[i + 1] != '\0'; i += 2) {
        const int hi = nib(hex[i]);
        const int lo = nib(hex[i + 1]);
        if (hi < 0 || lo < 0) break;
        out.push_back(static_cast<uint8_t>((hi << 4) | lo));
    }
    return out;
}

uint32_t rdLe32(const uint8_t *p) {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

const SPatchRule kDa1Patches[] = {
    {"A3687BB12846", "0123A3602846", "oppo security", false},
    {"B3F5807F01D1", "B3F5807F01D14FF000004FF000007047", "mt6739 c30", false},
    {"B3F5807F04BF4FF4807305F011B84FF0FF307047",
     "B3F5807F04BF4FF480734FF000004FF000007047", "regular", false},
    {"10B50C680268", "10B5012010BD", "ram blacklist", false},
    {"08B5104B7B441B681B68", "00207047000000000000", "seclib_sec_usbdl_enabled", false},
    {"5072656C6F61646572205374617274", "50617463686564204C205374617274", "Patched loader msg", false},
    {"F0B58BB002AE20250C460746", "002070470000000000205374617274", "sec_img_auth", false},
    {"FFC0F3400008BD", "FF4FF0000008BD", "get_vfy_policy", false},
    {"040007C0", "00000000", "hash_check", false},
    {"CCF20709", "4FF00009", "hash_check2", false},
    {"142CF600FEE7", "000000000000", "hash_check3", true},
};

const SPatchRule kDa2Patches[] = {
    {"A3687BB12846", "0123A3602846", "oppo security", false},
    {"B3F5807F01D1", "B3F5807F01D14FF000004FF000007047", "mt6739 c30", false},
    {"B3F5807F04BF4FF4807305F011B84FF0FF307047",
     "B3F5807F04BF4FF480734FF000004FF000007047", "regular", false},
    {"10B50C680268", "10B5012010BD", "ram blacklist", false},
    {"08B5104B7B441B681B68", "00207047000000000000", "seclib_sec_usbdl_enabled", false},
    {"5072656C6F61646572205374617274", "50617463686564204C205374617274", "Patched loader msg", false},
    {"F0B58BB002AE20250C460746", "002070470000000000205374617274", "sec_img_auth", false},
    {"FFC0F3400008BD", "FF4FF0000008BD", "get_vfy_policy", false},
};

std::vector<uint8_t> applyPatchRules(const std::vector<uint8_t> &input,
                                     const SPatchRule *rules,
                                     size_t ruleCount,
                                     bool &outPatched,
                                     const MtkClientLogFn &logFn) {
    outPatched = false;
    std::vector<uint8_t> data = input;
    for (size_t r = 0; r < ruleCount; ++r) {
        const SPatchRule &rule = rules[r];
        const std::vector<uint8_t> pat = hexToBytes(rule.patternHex);
        const std::vector<uint8_t> rep = hexToBytes(rule.replaceHex);
        if (pat.empty() || data.size() < pat.size())
            continue;
        for (size_t i = 0; i + pat.size() <= data.size(); ++i) {
            bool match = true;
            for (size_t j = 0; j < pat.size(); ++j) {
                if (rule.wildcardByte4 && j == 3)
                    continue;
                if (data[i + j] != pat[j]) {
                    match = false;
                    break;
                }
            }
            if (match) {
                const size_t wrLen = (i + rep.size() <= data.size())
                                         ? rep.size()
                                         : (data.size() - i);
                std::memcpy(data.data() + i, rep.data(), wrLen);
                if (logFn)
                    logFn(std::string("Patched \"") + rule.label + "\" in preloader");
                outPatched = true;
                break;
            }
        }
    }
    if (!outPatched && logFn)
        logFn("Failed to patch preloader security");
    return data;
}

} // namespace

CMtkClient::CMtkClient(IMtkUsbTransport &transport, SMtkClientConfig &config,
                       bool preinit)
    : m_transport(transport),
      m_config(config),
      m_daConfig(config),
      m_preloader(transport, config),
      m_daLoader(transport, config, m_daConfig) {
    if (preinit)
        setup(config.vid, config.pid, config.interface);
}

void CMtkClient::setLogFn(const MtkClientLogFn &logFn) {
    m_logFn = logFn;
    m_preloader.setLogFn(logFn);
    m_daLoader.setLogFn(logFn);
}

void CMtkClient::info(const std::string &msg) const {
    if (m_logFn) m_logFn(msg);
}

void CMtkClient::warning(const std::string &msg) const {
    if (m_logFn) m_logFn(msg);
}

void CMtkClient::error(const std::string &msg) const {
    m_lastError = msg;
    if (m_logFn) m_logFn(msg);
}

void CMtkClient::setup(int vid, int pid, int iface) {
    if (vid == -1) vid = m_config.vid;
    if (pid == -1) pid = m_config.pid;
    if (iface == -1) iface = m_config.interface;

    if (vid != -1 && pid != -1 && iface == -1)
        findUsbInterface(vid, pid, &iface);

    m_config.vid = vid;
    m_config.pid = pid;
    m_config.interface = iface;
}

bool CMtkClient::parsePreloader(const std::vector<uint8_t> &preloader,
                                uint32_t &outDaAddr,
                                std::vector<uint8_t> &outDaData) const {
    outDaAddr = 0;
    outDaData.clear();
    if (preloader.size() < 4) {
        warning("Preloader too small.");
        return false;
    }
    const uint32_t magic = rdLe32(preloader.data());
    if (magic == 0x014D4D4Du && preloader.size() >= 0x34u) {
        info("Valid preloader detected.");
        const uint32_t daaddr = rdLe32(preloader.data() + 0x1Cu);
        const uint32_t jumpOffset = rdLe32(preloader.data() + 0x30u);
        outDaAddr = daaddr + jumpOffset;
        if (jumpOffset <= preloader.size()) {
            outDaData.assign(preloader.begin() + static_cast<ptrdiff_t>(jumpOffset),
                             preloader.end());
        }
        return true;
    }
    warning("Preloader detected as shellcode, might fail to run.");
    outDaAddr = m_config.chipConfig.daPayloadAddr.value_or(0u);
    outDaData = preloader;
    return true;
}

bool CMtkClient::parsePreloaderFromFile(const std::string &path,
                                        uint32_t &outDaAddr,
                                        std::vector<uint8_t> &outDaData) const {
    std::ifstream rf(path, std::ios::binary);
    if (!rf) {
        error("Cannot open preloader file: " + path);
        return false;
    }
    const std::vector<uint8_t> data(
        (std::istreambuf_iterator<char>(rf)),
        std::istreambuf_iterator<char>());
    return parsePreloader(data, outDaAddr, outDaData);
}

std::vector<uint8_t> CMtkClient::patchPreloaderSecurityDa1(
    const std::vector<uint8_t> &data, bool *outPatched) const {
    bool patched = false;
    std::vector<uint8_t> res = applyPatchRules(
        data, kDa1Patches, sizeof(kDa1Patches) / sizeof(kDa1Patches[0]),
        patched, m_logFn);
    if (outPatched) *outPatched = patched;
    return res;
}

std::vector<uint8_t> CMtkClient::patchPreloaderSecurityDa2(
    const std::vector<uint8_t> &data, bool *outPatched) const {
    bool patched = false;
    std::vector<uint8_t> res = applyPatchRules(
        data, kDa2Patches, sizeof(kDa2Patches) / sizeof(kDa2Patches[0]),
        patched, m_logFn);
    if (outPatched) *outPatched = patched;
    return res;
}

bool CMtkClient::crasher(bool display, std::optional<int> mode) {
    if (!m_config.enforcecrash && m_config.meid.has_value() && m_config.isBrom)
        return true;

    info("We're not in bootrom, trying to crash da...");
    if (!mode.has_value()) {
        for (int crashMode = 0; crashMode < 4; ++crashMode) {
            if (m_crashHook)
                m_crashHook(crashMode);
            m_transport.close();
            if (m_preloader.init(display)) {
                if (m_config.isBrom)
                    return true;
            }
        }
        return false;
    }
    if (m_crashHook)
        m_crashHook(*mode);
    m_transport.close();
    return m_preloader.init(display);
}

} // namespace mtk
} // namespace qunlocking
