/*
 * include/qunlocking/mtk/mtk_brom_config.h
 * MediaTek chip configuration database in C++17.
 *
 * Port of `mtkclient/config/brom_config.py`:
 *   - `DAmodes`   -> `EMtkDaMode`
 *   - `Chipconfig`-> `SMtkChipConfig` (std::optional<T> == Python `None`)
 *   - `hwconfig`  -> generated table `detail::ChipConfigTable()`
 *                   (tools/gen_mtk_brom_config.py, do not hand-edit)
 *   - `Efuse`    -> `SMtkEfuseRow` + `findEfuseRow()` / `resolveEfuses()`
 *
 * Python quirks preserved (documented inline):
 *   - `Chipconfig.__init__` wraps `blacklist_count`, `send_ptr`, `ctrl_buffer`,
 *     `cmd_handler`, `brom_register_access` into single-element tuples
 *     (trailing commas). mtkclient consumers read `send_ptr[0][1]` and
 *     `brom_register_access[0][1]` — the C++ equivalents are `pair.second`.
 *   - `cc_clk_base` defaults to 0x10000000 and is never overridden in the
 *     89-entry table (generator asserts on drift).
 */
#ifndef MOBILEDIT_QUNLOCKING_MTK_BROM_CONFIG_H
#define MOBILEDIT_QUNLOCKING_MTK_BROM_CONFIG_H

#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace qunlocking {
namespace mtk {

/* Port of `brom_config.DAmodes` (chip DA protocol selector). */
enum class EMtkDaMode : uint8_t {
    Legacy = 3, /* DAmodes.LEGACY  — dalegacy_lib protocol  */
    XFlash = 5, /* DAmodes.XFLASH  — xflash_lib protocol    */
    Xml    = 6  /* DAmodes.XML     — xmlflash v6 protocol   */
};

/* Port of `brom_config.Chipconfig` (per-hwcode addresses & capabilities).
 * `std::nullopt` mirrors Python `None` (unset) semantics. */
struct SMtkChipConfig {
    /* Payload / register addresses */
    std::optional<uint32_t> var1;             /* Kamakiri var1 selector      */
    std::optional<uint32_t> watchdog;         /* WDT register base           */
    std::optional<uint32_t> uart;             /* UART base                   */
    std::optional<uint32_t> bromPayloadAddr;  /* brom_payload_addr          */
    std::optional<uint32_t> daPayloadAddr;    /* da_payload_addr             */
    std::optional<uint32_t> plPayloadAddr;    /* pl_payload_addr             */

    /* Crypto / DMA engine bases (HwCrypto dispatch keys) */
    std::optional<uint32_t> cqdmaBase;
    std::optional<uint32_t> apDmaMem;         /* ap_dma_mem                  */
    std::optional<uint32_t> sejBase;
    std::optional<uint32_t> dxccBase;
    std::optional<uint32_t> ssrBase;
    std::optional<uint32_t> ssrClkBase;       /* ssr_clk_base                */
    std::optional<uint32_t> gcpuBase;

    std::optional<uint32_t> dacode;           /* DA loader hwcode key        */
    std::optional<uint32_t> meidAddr;
    std::optional<uint32_t> socidAddr;
    std::optional<uint32_t> provAddr;
    std::optional<uint32_t> miscLock;
    std::optional<uint32_t> efuseAddr;

    /* Python quirk: these are stored tuple-wrapped by `Chipconfig.__init__`
     * (`self.send_ptr = send_ptr,` etc.). Consumers index `send_ptr[0][1]`
     * / `brom_register_access[0][1]` — here that is `pair.second`. */
    std::optional<uint32_t> blacklistCount;   /* blacklist_count[0]          */
    std::optional<std::pair<uint32_t, uint32_t>> sendPtr;          /* (addr, value) */
    std::optional<uint32_t> ctrlBuffer;       /* ctrl_buffer[0] (legacy)    */
    std::optional<uint32_t> cmdHandler;       /* cmd_handler[0]  (legacy)    */
    std::optional<std::pair<uint32_t, uint32_t>> bromRegisterAccess; /* (start, end) */

    /* DRAM blacklist ranges: (start, mask) pairs (HwCrypto range blacklist). */
    std::vector<std::pair<uint32_t, uint32_t>> blacklist;

    /* DA protocol selection; `Chipconfig.__init__` defaults to DAmodes.LEGACY. */
    std::optional<EMtkDaMode> damode;

    std::string name;        /* e.g. "MT6765" */
    std::string description; /* Python "" default */
    std::string loader;      /* custom payload file name; Python None -> "" */

    uint32_t ccClkBase = 0x10000000u; /* constant across the generated table */
    bool has64bit = false;            /* 64-bit DA (arm64)                    */
    bool iot = false;                 /* IoT variant (MTK_AllInOne_DA_iot)   */
};

/* Efuse layout slot: `baseRelative == true` means `base + value`,
 * otherwise `value` is an absolute constant (see generator diff-encoding). */
struct SMtkEfuseSlot {
    uint32_t value = 0;
    bool baseRelative = false;
};

/* Port of `brom_config.Efuse` (per-hwcode OTP fuse address layout).
 * `internalFuses` mirrors Python 9-tuples `(addr, mask, 0, type, bit, idx,
 * addr2, mask2, flag)` as rows of 9 `SMtkEfuseSlot`s. NOTE: vector-of-vector
 * (not vector<array>) because MSVC rejects braced-init-lists of
 * `std::array<SMtkEfuseSlot,9>` inside `std::initializer_list`. */
struct SMtkEfuseRow {
    uint16_t hwCode = 0;
    std::vector<SMtkEfuseSlot> efuses;
    std::vector<std::vector<SMtkEfuseSlot>> internalFuses;
    std::vector<SMtkEfuseSlot> externalFuses;
};

/* ---------------------------------------------------------------------------
 * Lookup API
 * ------------------------------------------------------------------------ */

/* Full generated `hwconfig` table (89 entries; regenerated by
 * tools/gen_mtk_brom_config.py). */
const std::unordered_map<uint16_t, SMtkChipConfig> &chipConfigTable();

/* Table lookup; returns nullptr when the hwcode is unknown (Python
 * `hwcode in hwconfig` check in `MtkConfig.init_hwcode`). */
const SMtkChipConfig *findChipConfig(uint16_t hwCode);

/* Python `Chipconfig()` defaults after `__init__`: damode == Legacy,
 * ccClkBase == 0x10000000, everything else nullopt/empty. */
SMtkChipConfig defaultChipConfig();

/* Efuse layout lookup (nullptr when hwcode has no branch, Python else-[]). */
const SMtkEfuseRow *findEfuseRow(uint16_t hwCode);

/* Fully-resolved efuse layout: every slot evaluated against `base`
 * (baseRelative slots -> base + offset; others kept absolute).
 * Empty members when the hwcode has no layout. */
struct SMtkEfuseLayout {
    std::vector<uint32_t> efuses;
    std::vector<std::vector<uint32_t>> internalFuses;
    std::vector<uint32_t> externalFuses;
};

/* Resolve every slot of `findEfuseRow(hwCode)` against `base`.
 * Returns an empty vector when no layout exists. */
std::vector<uint32_t> resolveEfuses(uint32_t base, uint16_t hwCode);

/* Resolve the full layout (efuses + internal + external fuses). */
SMtkEfuseLayout resolveEfuseLayout(uint32_t base, uint16_t hwCode);

} // namespace mtk
} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_MTK_BROM_CONFIG_H */
