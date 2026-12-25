/*
 * mtk/MtkConfig.cpp
 * Port of the mtkclient config layer:
 *   - mtkclient/config/mtk_config.py  (MtkConfig methods)
 *   - mtkclient/config/usb_ids.py     (default_ids)
 *   - mtkclient/config/payloads.py    (PathConfig -> SMtkPathConfig::discover)
 */
#include "qunlocking/mtk/mtk_config.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace qunlocking {
namespace mtk {
namespace {

/* Python `bytes.hex()` equivalent (lowercase, no separators). */
std::string toHex(const std::vector<uint8_t> &bytes) {
    static const char kHexDigits[] = "0123456789abcdef";
    std::string out;
    out.reserve(bytes.size() * 2);
    for (const uint8_t b : bytes) {
        out.push_back(kHexDigits[b >> 4]);
        out.push_back(kHexDigits[b & 0xF]);
    }
    return out;
}

/* Inverse of toHex; nullopt on odd length or non-hex characters. */
std::optional<std::vector<uint8_t>> fromHex(const std::string &hex) {
    if ((hex.size() % 2u) != 0u)
        return std::nullopt;
    const auto nibble = [](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return 10 + (c - 'a');
        if (c >= 'A' && c <= 'F') return 10 + (c - 'A');
        return -1;
    };
    std::vector<uint8_t> out;
    out.reserve(hex.size() / 2u);
    for (size_t i = 0; i + 1 < hex.size(); i += 2) {
        const int hi = nibble(hex[i]);
        const int lo = nibble(hex[i + 1]);
        if (hi < 0 || lo < 0)
            return std::nullopt;
        out.push_back(static_cast<uint8_t>((hi << 4) | lo));
    }
    return out;
}

} // namespace

/* ---- MtkConfig.init_hwcode / default_values ------------------------------ */

void SMtkClientConfig::initHwcode(uint32_t hwcodeValue) {
    hwcode = hwcodeValue;
    const SMtkChipConfig *found = findChipConfig(static_cast<uint16_t>(hwcodeValue));
    chipConfig = (found != nullptr) ? *found : defaultChipConfig();
    defaultValues(hwcodeValue);
}

void SMtkClientConfig::defaultValues(uint32_t hwcodeValue) {
    SMtkChipConfig &c = chipConfig;
    if (!c.var1)            c.var1 = 0xA;
    if (!c.watchdog)       c.watchdog = 0x10007000;
    if (!c.uart)           c.uart = 0x11002000;
    if (!c.bromPayloadAddr) c.bromPayloadAddr = 0x100A00;
    if (!c.daPayloadAddr)   c.daPayloadAddr = 0x200000;
    /* Python no-ops kept for fidelity: `if iot is None`, cqdma/gcpu/sej/dxcc/
     * meid/socid/prov `= None` branches never fire (bool / already None). */
    if (!c.dacode)          c.dacode = hwcodeValue;
    if (!c.apDmaMem)        c.apDmaMem = 0x11000000 + 0x1A0;
    if (!c.damode)          c.damode = EMtkDaMode::Legacy;
}

/* ---- MtkConfig.get_watchdog_addr ---------------------------------------- */

std::optional<std::pair<uint32_t, uint32_t>> SMtkClientConfig::getWatchdogAddr() const {
    const std::optional<uint32_t> wdt = chipConfig.watchdog;
    /* Python: `if wdt != 0:` — None enters the chain and falls through to the
     * else branch ([None, 0x22000064]); 0 returns implicit None. C++ models
     * both degenerate cases as nullopt. */
    if (!wdt.has_value() || (*wdt == 0u))
        return std::nullopt;
    const uint32_t w = *wdt;
    if (w == 0x10007000) return std::make_pair(w, 0x22000064u);
    if (w == 0x10212000) return std::make_pair(w, 0x22000000u);
    if (w == 0x10211000) return std::make_pair(w, 0x22000064u);
    if (w == 0x10007400) return std::make_pair(w, 0x22000000u);
    if (w == 0xC0000000) return std::make_pair(w, 0x2264u);
    if (w == 0xA0030000) return std::make_pair(w, 0x2200u);
    if (w == 0x1C00A000) return std::make_pair(w, 0x22000064u);
    if (w == 0x2200) {
        const uint32_t hw = hwcode.value_or(0);
        if (hw == 0x6276 || hw == 0x8163) return std::make_pair(w, 0x610C0000u);
        if (hw == 0x6251 || hw == 0x6516) return std::make_pair(w, 0x80030000u);
        if (hw == 0x6255) return std::make_pair(w, 0x701E0000u);
        return std::make_pair(w, 0x70025000u);
    }
    return std::make_pair(w, 0x22000064u);
}

/* ---- MtkConfig.bmtsettings ---------------------------------------------- */

SMtkBmtSettings SMtkClientConfig::applyBmtSettings(uint32_t hwcodeValue, std::string_view flashType) {
    SMtkBmtSettings settings; /* Python initial values: flag=1, count=0, size=0 */
    const bool isEmmc = (flashType == "emmc");
    const bool isNand = (flashType == "nand");

    if (hwcodeValue == 0x6592 || hwcodeValue == 0x8127 || hwcodeValue == 0x6571) {
        if (isEmmc) {
            settings.flag = 1;
            settings.blockCount = 0xA8;
            settings.partSize = 0x1500000;
        }
        /* Python quirk: 0x8127/0x6571 are also listed in the *next* elif
         * branches, but the first `if` always wins (elif chain) — and for
         * 0x6571+nand the `elif hwcode in [0x6571]` branch below is DEAD.
         * Ported faithfully (no-op here). */
    } else if (hwcodeValue == 0x6570 || hwcodeValue == 0x8167 || hwcodeValue == 0x6580 ||
               hwcodeValue == 0x6735 || hwcodeValue == 0x6753 || hwcodeValue == 0x6755 ||
               hwcodeValue == 0x6752 || hwcodeValue == 0x6595 || hwcodeValue == 0x6795 ||
               hwcodeValue == 0x6767 || hwcodeValue == 0x6797 || hwcodeValue == 0x8163 ||
               hwcodeValue == 0x8127) {
        settings.flag = 1;
        settings.partSize = 0;
    } else if (hwcodeValue == 0x6571) {
        /* Dead branch in Python (0x6571 matched by the first `if`); kept for
         * fidelity so a future upstream re-order keeps working. */
        if (isNand) {
            settings.flag = 0;
            settings.blockCount = 0x38;
            settings.partSize = 0xE00000;
        } else if (isEmmc) {
            settings.flag = 1;
            settings.blockCount = 0xA8;
            settings.partSize = 0x1500000;
        }
    } else if (hwcodeValue == 0x6575) {
        if (isNand) {
            settings.flag = 0;
            settings.blockCount = 0x50;
        } else if (isEmmc) {
            settings.flag = 1;
            settings.blockCount = 0xA8;
            settings.partSize = 0x1500000;
        }
    } else if (hwcodeValue == 0x6582) {
        if (isEmmc) {
            settings.flag = 2;
            settings.blockCount = 0xA8;
            settings.partSize = 0x1500000;
        }
    } else if (hwcodeValue == 0x6572) {
        if (isNand) {
            settings.flag = 0;
            settings.partSize = 0x1500000;
            settings.blockCount = 0xA8;
        } else if (isEmmc) {
            /* Python quirk: the emmc branch assigns partsize=0xA8 and
             * blockcount=0x50 — swapped relative to every other branch. */
            settings.flag = 0;
            settings.partSize = 0xA8;
            settings.blockCount = 0x50;
        }
    } else if (hwcodeValue == 0x6577 || hwcodeValue == 0x6583 || hwcodeValue == 0x6589) {
        if (isNand) {
            settings.flag = 0;
            settings.partSize = 0xA00000;
            settings.blockCount = 0xA8;
        }
    }

    bmtflag = settings.flag;
    bmtblockcount = settings.blockCount;
    bmtpartsize = settings.partSize;
    return settings;
}

/* ---- MtkConfig.get_otp --------------------------------------------------- */

const std::vector<uint8_t> &SMtkClientConfig::getOtp() {
    if (!otp.has_value() && hwParamLoad) {
        const std::optional<std::string> hexStr = hwParamLoad("otp");
        if (hexStr.has_value()) {
            if (auto decoded = fromHex(*hexStr))
                otp = std::move(*decoded);
        }
    }
    if (preloader.has_value()) {
        const std::vector<uint8_t> &pl = *preloader;
        /* Magic b"\x4D\x4D\x4D\x01\x30"; otp = preloader[idx+0xC : idx+0xC+32]
         * (Python slice semantics: truncate at buffer end). */
        for (size_t i = 0; (i + 5u) <= pl.size(); ++i) {
            if (pl[i] == 0x4D && pl[i + 1] == 0x4D && pl[i + 2] == 0x4D &&
                pl[i + 3] == 0x01 && pl[i + 4] == 0x30) {
                const size_t start = i + 0xC;
                const size_t end = std::min(pl.size(), start + 32u);
                if (start < end) {
                    otp.emplace(pl.begin() + static_cast<ptrdiff_t>(start),
                                pl.begin() + static_cast<ptrdiff_t>(end));
                    if (hwParamSave)
                        hwParamSave("otp", toHex(*otp));
                }
                break;
            }
        }
    }
    if (!otp.has_value())
        otp = std::vector<uint8_t>(32, 0);
    return *otp;
}

/* ---- MtkConfig.get_hwcode / get_meid / get_socid ------------------------- */

std::optional<uint32_t> SMtkClientConfig::getHwcode() {
    if (!hwcode.has_value() && peek) {
        const std::vector<uint8_t> raw = peek(0x800000, 4);
        if (raw.size() >= 4) {
            hwcode = (static_cast<uint32_t>(raw[0]) << 24) |
                     (static_cast<uint32_t>(raw[1]) << 16) |
                     (static_cast<uint32_t>(raw[2]) << 8) |
                     static_cast<uint32_t>(raw[3]);
        }
    }
    return hwcode;
}

std::optional<std::vector<uint8_t>> SMtkClientConfig::getMeid() {
    if (!meid.has_value() && peek) {
        if (chipConfig.meidAddr.has_value())
            meid = peek(*chipConfig.meidAddr, 0x10);
        /* Python quirk: unconditional overwrite — the meid_addr read above
         * is always replaced by peek(0x1008ec, 0x10). */
        meid = peek(0x1008ec, 0x10);
    }
    return meid;
}

std::optional<std::vector<uint8_t>> SMtkClientConfig::getSocId() {
    if (!socid.has_value() && chipConfig.socidAddr.has_value() && peek) {
        /* Python quirk: socid_addr gates the read but the address used is
         * 0x1008ec (not socid_addr). */
        socid = peek(0x1008ec, 0x20);
        if (socid.has_value() && hwParamSave)
            hwParamSave("socid", toHex(*socid));
    }
    return socid;
}

/* ---- MtkConfig hwparam-backed setters/getters ----------------------------- */

std::optional<std::vector<uint8_t>> SMtkClientConfig::getCid() {
    if (!cid.has_value() && hwParamLoad) {
        const std::optional<std::string> hexStr = hwParamLoad("cid");
        if (hexStr.has_value()) {
            if (auto decoded = fromHex(*hexStr))
                cid = std::move(*decoded);
        }
    }
    return cid;
}

void SMtkClientConfig::setCid(const std::vector<uint8_t> &cidBytes) {
    cid = cidBytes;
    if (hwParamSave)
        hwParamSave("cid", toHex(cidBytes));
}

void SMtkClientConfig::setHwcodeSetting(uint32_t hwcodeValue) {
    /* Python: hwparam.writesetting("hwcode", hex(hwcode)) — `hex(int)` form
     * ("0x6765", lowercase, unpadded), not bytes hex. */
    if (hwParamSave) {
        char buf[16];
        std::snprintf(buf, sizeof(buf), "0x%x", hwcodeValue);
        hwParamSave("hwcode", buf);
    }
}

void SMtkClientConfig::setMeidSetting(const std::vector<uint8_t> &meidBytes) {
    meid = meidBytes;
    if (hwParamSave)
        hwParamSave("meid", toHex(meidBytes));
}

void SMtkClientConfig::setSocIdSetting(const std::vector<uint8_t> &socidBytes) {
    socid = socidBytes;
    if (hwParamSave)
        hwParamSave("socid", toHex(socidBytes));
}

void SMtkClientConfig::setOtp(const std::vector<uint8_t> &otpBytes) {
    otp = otpBytes;
    if (hwParamSave)
        hwParamSave("otp", toHex(otpBytes));
}

/* ---- usb_ids.py default_ids ------------------------------------------------ */

const std::vector<SMtkUsbIdEntry> &defaultUsbIdEntries() {
    static const std::vector<SMtkUsbIdEntry> entries = {
        /* 0x0E8D — MediaTek */
        { 0x0E8D, 0x0003, -1 }, /* MTK Brom */
        { 0x0E8D, 0x6000,  2 }, /* MTK Preloader */
        { 0x0E8D, 0x2000, -1 }, /* MTK Preloader */
        { 0x0E8D, 0x2001, -1 }, /* MTK Preloader */
        { 0x0E8D, 0x201D, -1 }, /* MTK Preloader */
        { 0x0E8D, 0x20FF, -1 }, /* MTK Preloader */
        { 0x0E8D, 0x3000, -1 }, /* MTK Preloader */
        /* 0x1004 — LG Preloader */
        { 0x1004, 0x6000,  2 },
        /* 0x22D9 — OPPO Preloader */
        { 0x22D9, 0x0006, -1 },
        /* 0x0FCE — Sony: Python *set* {0xF200, -1, 0xD1E9, 0xD1E2, 0xD1EC,
         * 0xD1DD}; the bare -1 element is modelled as pid 0xFFFF. */
        { 0x0FCE, 0xF200, -1 }, /* Sony Brom */
        { 0x0FCE, 0xD1E9, -1 }, /* Sony Brom XA1 */
        { 0x0FCE, 0xD1E2, -1 }, /* Sony Brom */
        { 0x0FCE, 0xD1EC, -1 }, /* Sony Brom L1 */
        { 0x0FCE, 0xD1DD, -1 }, /* Sony F3111 */
        { 0x0FCE, 0xFFFF, -1 }, /* the literal -1 set element */
        /* 0x0403 — FTDI */
        { 0x0403, 0x6001, -1 },
        /* 0x1A86 — QinHeng CH34x */
        { 0x1A86, 0x55D3, -1 }, /* CH343G */
        { 0x1A86, 0x7523, -1 }, /* CH340C */
        { 0x1A86, 0x5523, -1 }, /* CH341 */
        { 0x1A86, 0x5512, -1 }, /* CH341A */
        /* 0x4348 — WCH CH340 */
        { 0x4348, 0x5523, -1 },
        /* 0x10C4 / 0x11CA — CP2102 */
        { 0x10C4, 0xEA60, -1 },
        { 0x11CA, 0x0211, -1 },
    };
    return entries;
}

bool findUsbInterface(int vid, int pid, int *outInterface) {
    for (const SMtkUsbIdEntry &entry : defaultUsbIdEntries()) {
        if ((static_cast<int>(entry.vid) == vid) && (static_cast<int>(entry.pid) == pid)) {
            if (outInterface != nullptr)
                *outInterface = entry.interface;
            return true;
        }
    }
    return false;
}

/* ---- payloads.py PathConfig -> SMtkPathConfig::discover --------------------- */

SMtkPathConfig SMtkPathConfig::discover(std::string *outError) {
    /* 1. QUNLOCKING_MTK_ROOT environment override */
    if (const char *env = std::getenv("QUNLOCKING_MTK_ROOT"); env != nullptr && *env != '\0') {
        const std::filesystem::path candidate{env};
        if (std::filesystem::is_directory(candidate / "loaders"))
            return SMtkPathConfig(candidate);
    }
    /* 2. Current working directory */
    std::error_code ec;
    const std::filesystem::path cwd = std::filesystem::current_path(ec);
    if (!ec && std::filesystem::is_directory(cwd / "loaders"))
        return SMtkPathConfig(cwd);
    /* 3. Executable directory (Windows) */
#ifdef _WIN32
    wchar_t buf[MAX_PATH] = {};
    const DWORD written = GetModuleFileNameW(nullptr, buf, MAX_PATH);
    if (written > 0 && written < MAX_PATH) {
        const std::filesystem::path exeDir = std::filesystem::path(buf).parent_path();
        if (std::filesystem::is_directory(exeDir / "loaders"))
            return SMtkPathConfig(exeDir);
        if (outError != nullptr)
            *outError = "loaders/ not found near the executable";
        return SMtkPathConfig(exeDir);
    }
#endif
    if (outError != nullptr)
        *outError = "could not locate a directory containing loaders/";
    return SMtkPathConfig(ec ? std::filesystem::path(".") : cwd);
}

} // namespace mtk
} // namespace qunlocking
