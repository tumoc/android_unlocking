/*
 * mtk/MtkDaConfig.cpp
 * Implementation of include/qunlocking/mtk/mtk_daconfig.h
 * (daconfig.py DAconfig: loader scan/parse, EMI extraction, setup()).
 */
#include "qunlocking/mtk/mtk_daconfig.h"

#include <algorithm>
#include <fstream>
#include <iterator>
#include <system_error>

namespace qunlocking {
namespace mtk {

CDaConfig::CDaConfig(SMtkClientConfig &config)
    : m_config(config), m_storage(config), m_legacyStorage() {
}

/* ============================================================================
 * Loader scan (`DAconfig.__init__` loader handling)
 * ========================================================================== */

bool CDaConfig::scanLoaders(const std::filesystem::path &loaderDir) {
    m_loaderFiles.clear();

    std::error_code ec;
    if (!std::filesystem::is_directory(loaderDir, ec)) {
        return false;
    }

    /* Python: os.walk(path, topdown=False) collecting files whose name
     * contains "MTK_AllInOne_DA" or "MTK_DA". */
    std::filesystem::recursive_directory_iterator it(loaderDir, ec);
    if (ec) {
        return false;
    }
    const std::filesystem::recursive_directory_iterator endIt;
    while (it != endIt) {
        const bool isFile = it->is_regular_file(ec);
        if (!ec && isFile) {
            const std::string name = it->path().filename().u8string();
            if (name.find("MTK_AllInOne_DA") != std::string::npos ||
                name.find("MTK_DA") != std::string::npos) {
                m_loaderFiles.push_back(it->path());
            }
        }
        it.increment(ec);
        if (ec) break;
    }

    /* Python: `loaders = sorted(loaders)[::-1]` -- reverse-lexicographic. */
    std::sort(m_loaderFiles.begin(), m_loaderFiles.end(),
              [](const std::filesystem::path &a, const std::filesystem::path &b) {
                  return a.u8string() < b.u8string();
              });
    std::reverse(m_loaderFiles.begin(), m_loaderFiles.end());
    return true;
}

bool CDaConfig::loadDaSetups(const std::filesystem::path &loaderDir,
                             const std::optional<std::filesystem::path> &loaderOverride) {
    if (loaderOverride) {
        /* daconfig.py:113-118 — custom loader: missing file -> warn, empty
         * dasetup (Python continues with an empty setup). */
        std::error_code ec;
        if (!std::filesystem::is_regular_file(*loaderOverride, ec)) {
            m_lastError = "Couldn't open " + loaderOverride->u8string();
            return false;
        }
        return parseDaLoader(*loaderOverride);
    }

    if (!scanLoaders(loaderDir)) {
        m_lastError = "Loader directory not found: " + loaderDir.u8string();
        return false;
    }
    /* Per-file parse failures only log in Python (try/except) -- scanning
     * continues with the remaining loaders. */
    for (const std::filesystem::path &loaderFile : m_loaderFiles) {
        parseDaLoader(loaderFile);
    }
    return true;
}

/* ============================================================================
 * parse_da_loader
 * ========================================================================== */

bool CDaConfig::parseDaLoader(const std::filesystem::path &loaderPath) {
    const std::string key = loaderPath.u8string();

    /* The container parser already implements the Python `DA`/`EntryRegion`
     * layout: 0x68-byte header scan for "MTK_DA_v6", count_da u32@0x68,
     * `\xDA\xDA` probe @0x6C+0xD8 -> stride 0xD8 (old) / 0xDC, LE fields and
     * hw_code == 0 skipping. Divergence: a count_da == 0 file fails the
     * container parse (Python returns True with an empty setup). */
    CMtkDaContainer cont;
    if (!cont.loadFromFile(key)) {
        m_lastError = "Couldn't open loader: " + key + ". Reason: " + cont.lastError();
        return false;
    }

    const bool isMt6590 = key.find("mt6590") != std::string::npos;

    for (const SMtkDaEntry &entry : cont.entries()) {
        /* daconfig.py:185-187 — 0x6500-range filter: dropped unless
         * hw_code == 0x6580 or the loader path contains "mt6590". */
        if ((entry.hwCode & 0xFF00U) == 0x6500U && !isMt6590 &&
            entry.hwCode != 0x6580U) {
            continue;
        }

        std::vector<SMtkDaEntry> &vec = m_daSetup[entry.hwCode];
        /* daconfig.py:188-201 — dedup by (hw_version, sw_version,
         * hw_sub_code) across ALL loader files. */
        bool found = false;
        for (const SMtkDaEntry &existing : vec) {
            if (existing.hwVersion == entry.hwVersion &&
                existing.swVersion == entry.swVersion &&
                existing.hwSubCode == entry.hwSubCode) {
                found = true;
                break;
            }
        }
        if (!found) {
            vec.push_back(entry);
        }
    }

    m_containers[key] = std::move(cont);
    return true;
}

const CMtkDaContainer *CDaConfig::containerFor(const std::string &loaderPath) const {
    auto it = m_containers.find(loaderPath);
    return (it != m_containers.end()) ? &it->second : nullptr;
}

/* ============================================================================
 * extract_emi (daconfig.py:120-163)
 * ========================================================================== */

bool CDaConfig::extractEmi(const uint8_t *preloader, size_t size) {
    if (!preloader || size == 0) {
        /* Python `extract_emi(None)` -> emi = None (emiver untouched). */
        m_emi.reset();
        return false;
    }

    /* daconfig.py:137 — `idx == 0 and damode == DAmodes.XFLASH` returns the
     * whole (GFH-stripped) buffer; other damodes fall through to MTK_BIN. */
    const bool wholeWhenTagAtStart =
        m_config.chipConfig.damode.has_value() &&
        *m_config.chipConfig.damode == EMtkDaMode::XFlash;

    int ver = 0;
    std::vector<uint8_t> emi;
    if (extractEmiFromPreloader(preloader, size, ver, emi, wholeWhenTagAtStart)) {
        m_emiVersion = ver;
        m_emi = std::move(emi);
        return true;
    }
    /* Python: m_extract_emi -> None (unpack TypeError) or exception ->
     * emiver = 0, emi = None. */
    m_emi.reset();
    m_emiVersion = 0;
    return false;
}

bool CDaConfig::extractEmiFromFile(const std::filesystem::path &preloaderPath) {
    std::error_code ec;
    if (!std::filesystem::is_regular_file(preloaderPath, ec)) {
        /* Python quirk: `exit(1)`; modelled as false + error message. */
        m_lastError = "Preloader : " + preloaderPath.u8string() + " doesn't exist. Aborting.";
        return false;
    }
    std::ifstream ifs(preloaderPath, std::ios::binary);
    if (!ifs.is_open()) {
        m_lastError = "Preloader : " + preloaderPath.u8string() + " doesn't exist. Aborting.";
        return false;
    }
    const std::vector<uint8_t> data((std::istreambuf_iterator<char>(ifs)),
                                    std::istreambuf_iterator<char>());
    return extractEmi(data.data(), data.size());
}

/* ============================================================================
 * setup() (daconfig.py:207-222)
 * ========================================================================== */

bool CDaConfig::setup() {
    const std::optional<uint32_t> dacode = m_config.chipConfig.dacode;

    if (dacode) {
        auto it = m_daSetup.find(static_cast<uint16_t>(*dacode));
        if (it != m_daSetup.end()) {
            for (const SMtkDaEntry &loader : it->second) {
                if (loader.hwVersion <= m_config.hwver || m_config.hwver == 0) {
                    if (loader.swVersion <= m_config.swver || m_config.swver == 0) {
                        /* Python: da_loader assigned exactly once. */
                        if (!m_daLoader) {
                            if (loader.isV6) {
                                m_config.chipConfig.damode = EMtkDaMode::Xml;
                            }
                            m_daLoader = &loader;
                            m_daContainer = containerFor(loader.loaderPath);
                            m_loaderFile = loader.loaderPath;
                        }
                    }
                }
            }
        }
    }

    /* daconfig.py:219-220 — dacode 0x6261 is exempt from the error. */
    if (!m_daLoader && !(dacode.has_value() && *dacode == 0x6261U)) {
        m_lastError = "No da_loader config set up";
    }
    return m_daLoader != nullptr;
}

} // namespace mtk
} // namespace qunlocking
