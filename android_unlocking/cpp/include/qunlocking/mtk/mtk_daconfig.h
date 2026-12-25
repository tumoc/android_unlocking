/*
 * include/qunlocking/mtk/mtk_daconfig.h
 * DA loader configuration layer in C++17: dasetup scan/parse, EMI
 * extraction and DA loader selection.
 *
 * Ports:
 *   - `Library/DA/daconfig.py` (`DAconfig`)
 *
 * Composed instead of re-ported (P2 decision):
 *   - `DA` / `EntryRegion` header layout -> `CMtkDaContainer` (mtk_xflash.h):
 *     "MTK_DA_v6" hdr scan, count_da u32@0x68, old-loader `\xDA\xDA` probe
 *     @0x6C+0xD8 -> stride 0xD8 (old) / 0xDC, per-entry regions.
 *   - `m_extract_emi` -> `extractEmiFromPreloader` (mtk_xflash.h) with the
 *     damode-aware `wholeBufferWhenTagAtStart` flag.
 *
 * Python quirks preserved (documented inline at each site):
 *   - Loader scan: recursive dir walk, filename contains "MTK_AllInOne_DA"
 *     or "MTK_DA", then `sorted(loaders)[::-1]` (reverse-lexicographic)
 *     parse order.
 *   - 0x6500-range filter: entries with (hw_code & 0xFF00) == 0x6500 are
 *     dropped unless hw_code == 0x6580 or the loader path contains
 *     "mt6590" (daconfig.py:185).
 *   - Dedup: per hw_code, entries with identical (hw_version, sw_version,
 *     hw_sub_code) are skipped -- shared across ALL loader files.
 *   - setup(): first entry with (hw_version <= hwver || hwver == 0) &&
 *     (sw_version <= swver || swver == 0); a v6 entry flips
 *     chipconfig.damode to XML; dacode 0x6261 is exempt from the
 *     "No da_loader config set up" error; da_loader is set exactly once.
 *   - extract_emi file-missing quirk: Python `exit(1)`; C++ returns false.
 *   - `DAconfig` also caches reconnect/uartloglevel/logchannel from config
 *     at construction; consumers here read SMtkClientConfig directly
 *     (stale-copy semantics only matter to Python GUI code paths).
 */
#ifndef MOBILEDIT_QUNLOCKING_MTK_DACONFIG_H
#define MOBILEDIT_QUNLOCKING_MTK_DACONFIG_H

#include "qunlocking/mtk/mtk_config.h"
#include "qunlocking/mtk/mtk_storage.h"
#include "qunlocking/mtk/mtk_xflash.h"

#include <cstdint>
#include <filesystem>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace qunlocking {
namespace mtk {

class CDaConfig {
public:
    explicit CDaConfig(SMtkClientConfig &config);

    /* ---- `DAconfig.__init__` loader handling ----
     * `loaderOverride` set: parse that single file (missing file -> false,
     * Python warns and leaves dasetup empty). Otherwise recursive scan of
     * `loaderDir` (Python `pathconfig.get_loader_path()`). */
    bool loadDaSetups(const std::filesystem::path &loaderDir,
                      const std::optional<std::filesystem::path> &loaderOverride);

    /* os.walk scan + `sorted(loaders)[::-1]` reverse-lexicographic order. */
    bool scanLoaders(const std::filesystem::path &loaderDir);

    /* parse_da_loader: container parse + 0x65xx filter + dedup into daSetup. */
    bool parseDaLoader(const std::filesystem::path &loaderPath);

    /* ---- extract_emi ----
     * `wholeBufferWhenTagAtStart` is derived from damode == XFlash (Python
     * `idx == 0 and chipconfig.damode == DAmodes.XFLASH`). */
    bool extractEmi(const uint8_t *preloader, size_t size);
    bool extractEmiFromFile(const std::filesystem::path &preloaderPath);

    /* ---- setup() ----
     * Selects the DA loader for `chipConfig.dacode`; on success sets
     * daLoader()/daLoaderContainer()/loaderFile(). May flip
     * config.chipConfig.damode to Xml for v6 loaders. */
    bool setup();

    /* ---- accessors ---- */
    const std::map<uint16_t, std::vector<SMtkDaEntry>> &daSetup() const { return m_daSetup; }
    /* scanLoaders() result in Python `sorted()[::-1]` order (reverse
     * lexicographic); empty until loadDaSetups/scanLoaders ran. */
    const std::vector<std::filesystem::path> &loaderFiles() const { return m_loaderFiles; }
    const std::optional<std::vector<uint8_t>> &emi() const { return m_emi; }
    int emiVersion() const { return m_emiVersion; }
    const SMtkDaEntry *daLoader() const { return m_daLoader; }
    /* Container owning `daLoader()->regions` file offsets (nullptr when the
     * selected entry has no matching container -- defensive only). */
    const CMtkDaContainer *daLoaderContainer() const { return m_daContainer; }
    const std::optional<std::string> &loaderFile() const { return m_loaderFile; }

    CStorage &storage() { return m_storage; }
    const CStorage &storage() const { return m_storage; }
    CLegacyStorage &legacyStorage() { return m_legacyStorage; }
    const CLegacyStorage &legacyStorage() const { return m_legacyStorage; }

    /* DAconfig fixed fields (legacy seccfg reads `daconfig.pagesize`). */
    uint32_t pagesize() const { return m_pagesize; }
    uint32_t sparesize() const { return m_sparesize; }
    uint32_t readsize() const { return m_readsize; }
    /* `DAconfig.readsize` write site: `dalegacy_lib.readflash` assigns
     * `self.daconfig.readsize = self.daconfig.storage.flashsize` (emmc/nor
     * branches) after the READ_CMD ack. */
    void setReadsize(uint32_t size) { m_readsize = size; }

    const SMtkClientConfig &clientConfig() const { return m_config; }
    std::string lastError() const { return m_lastError; }

private:
    const CMtkDaContainer *containerFor(const std::string &loaderPath) const;

    SMtkClientConfig &m_config;
    std::map<uint16_t, std::vector<SMtkDaEntry>> m_daSetup;
    std::map<std::string, CMtkDaContainer> m_containers; /* keyed by loader path (u8string) */
    std::vector<std::filesystem::path> m_loaderFiles;     /* scanLoaders() result (reverse-sorted) */
    CStorage m_storage;
    CLegacyStorage m_legacyStorage;
    std::optional<std::vector<uint8_t>> m_emi;
    int m_emiVersion = 0;
    const SMtkDaEntry *m_daLoader = nullptr;
    const CMtkDaContainer *m_daContainer = nullptr;
    std::optional<std::string> m_loaderFile;
    std::string m_lastError;
    uint32_t m_pagesize = 512; /* DAconfig.pagesize */
    uint32_t m_sparesize = 0;  /* DAconfig.sparesize */
    uint32_t m_readsize = 0;   /* DAconfig.readsize  */
};

} // namespace mtk
} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_MTK_DACONFIG_H */
