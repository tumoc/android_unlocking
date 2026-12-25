/*
 * include/qunlocking/mtk/mtk_daloader.h
 * DA loader orchestration layer in C++17: flashmode (DA protocol) selection,
 * DA hash computation/patching, flash read/write/format dispatch over the three
 * protocol sessions, partition-table helpers, memory peek/poke and the
 * `.state` persistence pair.
 *
 * Ports:
 *   - `Library/DA/mtk_daloader.py` (`DAloader`)
 *
 * Composition (no re-port):
 *   - protocol sessions  -> `CMtkXflashSession` / `CMtkLegacyDaSession` /
 *     `CMtkXmlFlashSession` (mtk_xflash.h / mtk_legacy_da.h / mtk_xmlflash.h)
 *   - storage resolution -> `CStorage::getStorage` / `CLegacyStorage::partitionTypeAndSize`
 *   - DA loader selection -> `CDaConfig` (mtk_daconfig.h)
 *
 * Python -> C++ mapping:
 *   - `self.flashmode` (DAmodes)  -> `std::optional<EMtkDaMode> m_flashMode`
 *     (nullopt == Python `flashmode = None` before set_da()/reinit()).
 *   - `self.da` (DAXFlash/DALegacy/DAXML) -> the three member sessions; the
 *     active one is chosen by `m_flashMode`. All three share the transport
 *     reference (only the selected one exchanges bytes).
 *   - `self.xft/lft/xmlft` (XFlashExt/LegacyExt/XmlFlashExt Ext layer) are NOT
 *     ported yet (P4). Every Ext-layer method (custom_read/custom_read_reg/
 *     custom_write/custom_writeregister, readmem, generate_keys, keyserver,
 *     readfuses, seccfg, nvitem, encrypt_nvitem, *_rpmb, patch_da2,
 *     upload_da1/upload_da/boot_to/shutdown/set_meta) is a `std::function`
 *     hook on `SMtkDaLoaderExtHooks`; an empty hook mirrors Python `None`/no-op.
 *   - `hashlib.{md5,sha1,sha256}` -> `qunlocking_cng::computeHash`.
 *   - `.state` JSON -> `QJsonObject`/`QJsonDocument` (qt_ghidra_compat). Numbers
 *     wider than int (flash sizes) round-trip through the QJsonValue `data`
 *     uint64 field (kJsonNumber == 2).
 *
 * Python quirks preserved (documented inline at each site in the .cpp):
 *   - `calc_da_hash` returns `(hashmode, idx)` but `find_da_hash_v5/v6` return
 *     `(idx, hashmode)` -- reversed tuple order; the C++ helpers keep each
 *     function's own order and `computeHashPos` re-assembles them.
 *   - `compute_hash_pos` first tries `da2[:len-da2sig_len]`, then the whole
 *     `da2`, then the v5/v6 positional hash search; only the v6 branch reports
 *     "Hash computation failed." (returns the nullopt triple).
 *   - `set_da` precedence: LEGACY default; XFLASH when `plcap[0] & 1 && blver
 *     > 1`; XFLASH when `chipconfig.damode == XFLASH`; else XML when
 *     `chipconfig.damode == XML` OR the selected loader is v6.
 *   - `partition_table_category()` always returns "GPT" (the XFLASH PMT branch
 *     is commented out upstream).
 *   - `peek_reg` 4-byte alignment + tail slice; `None` when flashmode unset.
 *   - `writestate` LEGACY branch: NOR-info dacodes (0x2625/0x2523/0x7682/
 *     0x7686/0x5932) persist only nor sizes (+ IoT base addr); every other
 *     chip persists emmc/nand/nor/sdmmc sizes. `m_emmc_gp_size` is a 4-qword
 *     array; `m_nor_physical_offset` == IoT `m_nor_base_addr` (nullopt when the
 *     NOR info has no base addr).
 *   - `reinit` re-reads `.state`; a missing legacy size key leaves the field at
 *     its freshly-constructed default (Python would KeyError -- modelled lenient).
 */
#ifndef MOBILEDIT_QUNLOCKING_MTK_DALOADER_H
#define MOBILEDIT_QUNLOCKING_MTK_DALOADER_H

#include "qunlocking/mtk/mtk_config.h"
#include "qunlocking/mtk/mtk_daconfig.h"
#include "qunlocking/mtk/mtk_legacy_da.h"
#include "qunlocking/mtk/mtk_transport.h"
#include "qunlocking/mtk/mtk_xflash.h"
#include "qunlocking/mtk/mtk_xmlflash.h"

#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <vector>

namespace qunlocking {
namespace mtk {

/* Consolidated log hook (info/warning/error funnel here; empty = no-op).
 * Mirrors MtkPreloaderLogFn. */
using MtkDaLoaderLogFn = std::function<void(const std::string &msg)>;

/* `DAloader.ShutDownModes`. */
enum class EMtkShutDownMode : int {
    Normal     = 0,
    HomeScreen = 1,
    Fastboot   = 2,
};

/* `compute_hash_pos` result. `ok == false` models the Python
 * `return None, None, None` (v6 hash search failed). */
struct SMtkDaHashResult {
    int    idx = -1;      /* hash position inside da1 (-1 == not found) */
    int    hashMode = -1; /* 0=MD5, 1=SHA1, 2=SHA256, -1=none          */
    size_t hashLen = 0;   /* length of the hashed da2 prefix            */
    bool   ok = false;
};

/* ---- Ext-layer hooks (P4) ----------------------------------------------
 * Each `std::function` mirrors one `XFlashExt`/`LegacyExt`/`XmlFlashExt`
 * method. Empty hook == Python `None` (the CDaLoader method returns its
 * "no hook" default: empty vector / false). */
struct SMtkDaLoaderExtHooks {
    /* peek()/poke() -> xft/lft/xmlft custom_read / custom_read_reg /
     * custom_write / custom_writeregister. */
    std::function<std::vector<uint8_t>(uint32_t addr, uint32_t length, bool registers)> customRead;
    std::function<std::vector<uint8_t>(uint32_t addr, uint32_t length)> customReadReg;
    std::function<bool(uint32_t addr, const std::vector<uint8_t> &data)> customWrite;
    std::function<bool(uint32_t addr, const std::vector<uint8_t> &data)> customWriteRegister;

    /* dump_brom() -> xft/lft/xmlft readmem (returns `count` 32-bit words). */
    std::function<std::vector<uint32_t>(uint32_t addr, uint32_t count)> readMem;

    /* keys() / keyserver(). */
    std::function<std::vector<uint8_t>()> generateKeys;
    std::function<std::vector<uint8_t>()> keyServer;

    /* readfuses() (XML only). */
    std::function<std::vector<uint8_t>()> readFuses;

    /* seccfg(lockflag, critical). */
    std::function<bool(uint32_t lockFlag, bool critical)> seccfg;

    /* nvitem(data, encrypt, otp, seed, aeskey, display). Pointer members
     * nullopt == Python `None` arguments. `filename` is consumed by
     * `CDaLoader::nvItem` (Python `DAloader.nvitem` opens the file and passes
     * its bytes as `data`); the hook itself only sees `data`. */
    struct SNvItemArgs {
        const std::vector<uint8_t> *data = nullptr;
        std::string filename; /* Python `filename=""` default; "" = unused */
        bool encrypt = false;
        const std::vector<uint8_t> *otp = nullptr;
        const std::vector<uint8_t> *seed = nullptr;
        const std::vector<uint8_t> *aesKey = nullptr;
        bool display = true;
    };
    std::function<bool(const SNvItemArgs &args)> nvItem;
    std::function<std::vector<uint8_t>(const std::vector<uint8_t> &data, bool encrypt,
                                      const std::vector<uint8_t> *otp,
                                      const std::vector<uint8_t> *seed,
                                      const std::vector<uint8_t> *aesKey)> encryptNvItem;

    /* read/write/erase/auth_rpmb. */
    std::function<bool(const std::string &filename, uint64_t sector, uint64_t sectors)> readRpmb;
    std::function<bool(const std::string &filename, uint64_t sector, uint64_t sectors)> writeRpmb;
    std::function<bool(uint64_t sector, uint64_t sectors)> eraseRpmb;
    /* Pointer member: nullptr == Python `auth_rpmb(rpmbkey=None)`. */
    std::function<bool(const std::vector<uint8_t> *rpmbKey)> authRpmb;

    /* patch_da2(da2) -> xft/lft/xmlft patch_da2 (in-place). */
    std::function<bool(std::vector<uint8_t> &da2)> patchDa2;

    /* DA-level upload / boot / shutdown / meta (the `self.da` side). */
    std::function<bool()> uploadDa1;
    std::function<bool()> uploadDa;
    std::function<bool(uint64_t addr, const std::vector<uint8_t> &data)> bootTo;
    std::function<bool(int asyncMode, int dlBit, int bootMode)> shutdown;
    std::function<bool(const std::string &portType)> setMeta;
};

class CDaLoader {
public:
    CDaLoader(IMtkUsbTransport &transport, SMtkClientConfig &config, CDaConfig &daConfig);

    void setLogFn(const MtkDaLoaderLogFn &logFn) { m_logFn = logFn; }
    const std::string &lastError() const { return m_lastError; }

    /* ---- set_da / flashmode selection ----
     * `setDa()` ports `DAloader.set_da`: LEGACY default, XFLASH on
     * `plcap[0] & 1 && blVer > 1`, XFLASH on `chipConfig.damode == XFlash`,
     * XML on `chipConfig.damode == Xml` or a v6 da_loader. Does NOT touch the
     * sessions (they are constructed lazily on first use); it only resolves
     * `m_flashMode`. */
    void setDa();
    std::optional<EMtkDaMode> flashMode() const { return m_flashMode; }

    bool isPatched() const { return m_patch; }
    void setPatch(bool patched) { m_patch = patched; }

    /* Strict Read-Only policy propagated to all three sessions (default true;
     * write/format calls need an explicit SMtkWriteAuthorization opt-out). */
    bool isStrictReadOnly() const;
    void setStrictReadOnly(bool strict);
    void setWriteAuthorization(const SMtkWriteAuthorization &auth) { m_writeAuth = auth; }
    const SMtkWriteAuthorization &writeAuthorization() const { return m_writeAuth; }

    /* ---- Hash utilities (mtk_daloader.py:90-162) ---- */

    /* `calc_da_hash(da1, da2)`: search MD5/SHA1/SHA256 of `da2` inside `da1`.
     * Returns (hashMode, idx) -- 0/1/2 == MD5/SHA1/SHA256, -1 == not found. */
    static void calcDaHash(const std::vector<uint8_t> &da1,
                           const std::vector<uint8_t> &da2,
                           int &outHashMode, int &outIdx);

    /* `find_da_hash_v6(da1, siglen)`: positional hash at len-siglen-0x30 whose
     * last 4 bytes are zero -> SHA256 (mode 2). Returns (idx, hashMode). */
    static bool findDaHashV6(const std::vector<uint8_t> &da1, uint32_t sigLen,
                            int &outIdx, int &outHashMode);

    /* `find_da_hash_v5(da1)`: "MMU MAP: VA" marker; SHA256 when the 0x30-byte
     * prefix ends in 4 zero bytes, else SHA1 over the last 0x14 bytes.
     * Returns (idx, hashMode). */
    bool findDaHashV5(const std::vector<uint8_t> &da1, int &outIdx, int &outHashMode) const;

    /* `compute_hash_pos(da1, da2, da1sig_len, da2sig_len, v6)`. */
    SMtkDaHashResult computeHashPos(const std::vector<uint8_t> &da1,
                                   const std::vector<uint8_t> &da2,
                                   uint32_t da1SigLen, uint32_t da2SigLen, bool v6) const;

    /* `fix_hash(da1, da2, hashpos, hashmode, hashlen)`: recompute the hash over
     * `da2[:hashLen]` and overwrite `da1[hashPos .. +len]`. Returns a copy. */
    static std::vector<uint8_t> fixHash(const std::vector<uint8_t> &da1,
                                        const std::vector<uint8_t> &da2,
                                        size_t hashPos, int hashMode, size_t hashLen);

    /* ---- Partition table (always the "GPT" branch) ---- */

    const char *partitionTableCategory() const { return "GPT"; }

    /* `get_gpt(parttype)` -> the session's readGptPartitions. Returns false when
     * the GPT header is absent (Python `guid_gpt is None`). */
    bool getGpt(std::vector<SMtkGptPartition> &outParts,
                const std::optional<std::string> &partType, uint32_t sectorSize);

    /* `detect_partition(partitionname, parttype)`: getGpt + case-insensitive
     * name search. `outFound` mirrors the Python `[True/False, ...]` first
     * element; `outParts` always holds every parsed partition. */
    bool detectPartition(const std::string &partitionName,
                         const std::optional<std::string> &partType, uint32_t sectorSize,
                         bool &outFound, std::vector<SMtkGptPartition> &outParts,
                         SMtkGptPartition *outMatch = nullptr);

    /* `get_partition_data(parttype)`: every partition entry. */
    bool getPartitionData(std::vector<SMtkGptPartition> &outParts,
                          const std::optional<std::string> &partType, uint32_t sectorSize);

    /* ---- Flash read / write / format dispatch ----
     * Storage parttype resolution happens here (CStorage / CLegacyStorage),
     * then the selected session performs the wire transfer. `filename == ""`
     * means "into outBuffer"; otherwise the session streams to the file. */

    bool readFlash(uint64_t addr, uint64_t length, const std::string &filename,
                   const std::optional<std::string> &partType, std::vector<uint8_t> *outBuffer);

    bool writeFlash(uint64_t addr, uint64_t length, const std::string &filename,
                   uint64_t offset, const std::optional<std::string> &partType,
                   const std::vector<uint8_t> *wdata);

    bool formatFlash(uint64_t addr, uint64_t length,
                     const std::optional<std::string> &partType);

    /* `get_packet_length()`: XFLASH queries the DA; every other mode is 512. */
    uint32_t getPacketLength();

    /* ---- peek / poke (Ext hooks) ---- */

    /* `peek(addr, length, registers)`: registers -> peekReg, else customRead.
     * Empty vector models Python `None`. */
    std::vector<uint8_t> peek(uint32_t addr, uint32_t length, bool registers);

    /* `peek_reg(addr, length)`: 4-byte aligned read + tail slice. Empty vector
     * when flashmode is unset or no customReadReg hook. */
    std::vector<uint8_t> peekReg(uint32_t addr, uint32_t length);

    /* `poke(addr, data, registers)`: customWriteRegister / customWrite. */
    bool poke(uint32_t addr, const std::vector<uint8_t> &data, bool registers);

    /* ---- Ext-layer dispatch (hooks; empty hook -> default) ---- */

    bool readRpmb(const std::string &filename, const std::optional<std::string> &sector,
                  const std::optional<std::string> &sectors);
    bool writeRpmb(const std::string &filename, const std::optional<std::string> &sector,
                   const std::optional<std::string> &sectors);
    bool eraseRpmb(const std::optional<std::string> &sector,
                   const std::optional<std::string> &sectors);
    bool authRpmb(const std::vector<uint8_t> *rpmbKey);

    bool nvItem(const SMtkDaLoaderExtHooks::SNvItemArgs &args);
    std::vector<uint8_t> encryptNvItem(const std::vector<uint8_t> &data, bool encrypt,
                                       const std::vector<uint8_t> *otp,
                                       const std::vector<uint8_t> *seed,
                                       const std::vector<uint8_t> *aesKey);
    bool seccfg(uint32_t lockFlag, bool critical = false);

    std::vector<uint8_t> keys();
    std::vector<uint8_t> keyserver();
    std::vector<uint8_t> readFuses();

    /* `dump_brom(filename)`: readmem 0x10 words every 0x40 bytes up to 0x200000. */
    bool dumpBrom(const std::string &filename);

    bool patchDa2(std::vector<uint8_t> &da2);

    /* ---- DA-level upload / boot / shutdown / meta ---- */

    bool upload();                                  /* da.upload_da1()   */
    /* `upload_da(preloader)`: daConfig.setup() + extractEmi(preloader) +
     * setDa() + hook uploadDa. Preloader nullopt == Python `None`
     * (extractEmi(nullptr, 0) leaves the EMI cache untouched-reset). */
    bool uploadDa(const std::optional<std::vector<uint8_t>> &preloader = std::nullopt);
    bool bootTo(uint64_t addr, const std::vector<uint8_t> &data);
    bool shutdown(int bootMode = static_cast<int>(EMtkShutDownMode::Normal));
    bool setMetaMode(const std::string &portType);  /* xflash set_meta    */

    /* ---- `.state` persistence (hwparamPath/.state) ---- */

    bool writeState() const;
    bool reinit();

    /* ---- session access (loopback tests / P4 hooks) ---- */

    CMtkXflashSession &xflashSession() { return m_xflash; }
    CMtkLegacyDaSession &legacySession() { return m_legacy; }
    CMtkXmlFlashSession &xmlSession() { return m_xml; }
    SMtkDaLoaderExtHooks &extHooks() { return m_hooks; }
    const SMtkDaLoaderExtHooks &extHooks() const { return m_hooks; }

    /* `str_to_int(arg)`: "0x.." -> base 16, else base 10; None -> 0. */
    static uint64_t strToInt(const std::optional<std::string> &arg);

private:
    void info(const std::string &msg) const;
    void warning(const std::string &msg) const;
    void error(const std::string &msg) const;

    /* Lowercase-ASCII helper for detect_partition name matching. */
    static std::string toLowerAscii(const std::string &s);

    /* Resolve a parttype string into session dispatch parameters for the active
     * flashmode. Fills the applicable subset. */
    bool resolveStorage(const std::optional<std::string> &partType, uint64_t length,
                        SMtkStoragePartInfo &outPart, SMtkLegacyPartInfo &outLegacy);

    IMtkUsbTransport &m_transport;
    SMtkClientConfig &m_config;
    CDaConfig        &m_daConfig;

    std::optional<EMtkDaMode> m_flashMode;
    bool m_patch = false;

    /* Three protocol sessions sharing one transport; the active one is picked
     * by m_flashMode. */
    CMtkXflashSession   m_xflash;
    CMtkLegacyDaSession m_legacy;
    CMtkXmlFlashSession m_xml;

    SMtkWriteAuthorization m_writeAuth;
    SMtkDaLoaderExtHooks   m_hooks;
    MtkDaLoaderLogFn       m_logFn;
    mutable std::string     m_lastError; /* error() is const (log-fn pattern) */
};

} // namespace mtk
} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_MTK_DALOADER_H */
