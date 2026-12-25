/*
 * include/qunlocking/mtk/mtk_config.h
 * Client configuration layer in C++17.
 *
 * Ports:
 *   - `mtkclient/config/mtk_config.py` (`MtkConfig`)     -> `SMtkClientConfig`
 *   - `mtkclient/config/usb_ids.py`    (`default_ids`)   -> `defaultUsbIdEntries()`
 *   - `mtkclient/config/payloads.py`   (`PathConfig`)    -> `SMtkPathConfig`
 *   - `Library/Partitions/gpt.py`      (`GptSettings`)    -> `SMtkGptSettings`
 *   - `Library/settings.py`            (`HwParam`)        -> `hwParamLoad/hwParamSave` hooks
 *
 * The Python `MtkConfig` is a mutable settings bag with methods; the C++ port
 * keeps the same field/method surface on `SMtkClientConfig`. Fields only the
 * Qt GUI consumes (gui, guiprogress, update_status_text, loglevel, tr) are
 * omitted; `peek` and hwparam persistence are modelled as std::function hooks
 * so the DA layer (P2) can inject them without a circular include.
 *
 * Python quirks preserved (documented inline at each site):
 *   - `get_watchdog_addr`: watchdog==0 -> implicit None; None -> [None, 0x22000064]
 *   - `bmtsettings`: 0x6571/nand dead branch; 0x6572/emmc partsize/blockcount swap
 *   - `get_meid`: unconditional 0x1008ec overwrite; `get_socid`: socid_addr gates
 *     but address 0x1008ec is read
 *   - `usb_ids` 0x0FCE entry is a Python *set* (unordered, contains a bare -1)
 */
#ifndef MOBILEDIT_QUNLOCKING_MTK_CONFIG_H
#define MOBILEDIT_QUNLOCKING_MTK_CONFIG_H

#include "qunlocking/mtk/mtk_brom_config.h"
#include "qunlocking/mtk/mtk_xflash.h" /* SMtkBromTargetConfig */

#include <array>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace qunlocking {
namespace mtk {

/* `MtkConfig.set_peek(mtk.daloader.peek)`: DA-level register/memory peek
 * returning raw bytes (DAloader.peek -> peek_reg / custom_read). */
using MtkPeekFn = std::function<std::vector<uint8_t>(uint32_t addr, uint32_t length)>;

/* Port of `Partitions/gpt.py GptSettings` (GPT geometry hints from CLI args). */
struct SMtkGptSettings {
    uint32_t numPartEntries = 0;    /* gpt_num_part_entries   */
    uint32_t partEntrySize = 0;      /* gpt_part_entry_size   */
    uint32_t partEntryStartLba = 0;  /* gpt_part_entry_start_lba */
};

/* Result of `MtkConfig.bmtsettings()` (BMT partition settings, dalegacy). */
struct SMtkBmtSettings {
    uint32_t flag = 1;       /* bmtflag        (Python initial value 1) */
    uint32_t blockCount = 0; /* bmtblockcount  */
    uint32_t partSize = 0;   /* bmtpartsize    */
};

struct SMtkClientConfig {
    /* ---- USB identity (Port / mtk_class.setup) ---- */
    int pid = -1;
    int vid = -1;
    std::optional<std::vector<uint8_t>> cid; /* Python: cid = None; hwparam "cid" */
    int interface = -1;

    /* ---- Chip identification ---- */
    std::optional<uint32_t> hwcode;
    std::optional<uint32_t> hwSubCode;   /* `hwsubcode` (get_hw_sw_ver res[1]); Python unset */
    uint32_t hwver = 0xca00;
    uint32_t swver = 0;
    int32_t blVer = -2;                       /* Python: blver = -2 */
    int32_t bromVer = -1;                     /* Python: bromver unset until get_bromver() */
    SMtkChipConfig chipConfig;                 /* `Chipconfig()`; filled by initHwcode() */
    std::optional<SMtkBromTargetConfig> targetConfig; /* `target_config` {sbc,sla,daa,...} */
    std::optional<std::array<uint32_t, 2>> plcap;     /* `get_plcap` result (">II") */

    /* ---- Flash geometry / protocol ---- */
    uint32_t packetsizeRead = 0x400; /* packetsizeread */
    uint32_t spareSize = 16;         /* sparesize     */
    uint32_t pageSize = 512;          /* pagesize      */
    uint32_t sectorSize = 4096;       /* SECTOR_SIZE_IN_BYTES (Python "# fixme") */
    uint32_t readSize = 0;            /* readsize      */
    uint32_t baudrate = 115200;
    int uartloglevel = 2;
    std::string logchannel = "UART";
    std::vector<std::string> uartlog;

    /* ---- BMT settings cache (applyBmtSettings) ---- */
    std::optional<uint32_t> bmtflag;
    std::optional<uint32_t> bmtblockcount;
    std::optional<uint32_t> bmtpartsize;

    /* ---- Files & payloads ---- */
    std::optional<std::string> auth;    /* .auth path (CLI --auth)  */
    std::optional<std::string> cert;    /* .cert path (CLI --cert)  */
    std::optional<std::string> preloaderFilename;
    std::optional<std::string> payloadfile;
    std::optional<std::string> loader;   /* overrides chipConfig.loader */
    std::optional<std::string> gptFile;
    std::optional<std::string> hwparamPath = std::string("."); /* default "." */

    /* ---- Runtime flags ---- */
    bool isBrom = false;
    bool skipwdt = false;
    bool readsocid = false;
    bool enforcecrash = false;
    bool debugmode = false;
    bool iot = false;
    bool internalFlash = false;
    bool writePreloaderToFile = false;
    bool stock = false;
    bool reconnect = true;

    /* ---- Exploit / misc runtime state ---- */
    std::optional<uint32_t> var1 = 0xA;  /* config-level var1 (chipConfig.var1 separate) */
    std::string ptype = "kamakiri2";     /* exploit type (pltools selection) */
    std::string cpu;
    std::optional<bool> generatekeys;    /* CLI --generatekeys truthiness */
    std::optional<SMtkGptSettings> gptSettings;
    std::optional<std::map<std::string, std::string>> flashInfo; /* unused in Python (dead field) */

    /* ---- Cached device data ---- */
    std::optional<std::vector<uint8_t>> otp;
    std::optional<std::vector<uint8_t>> meid;
    std::optional<std::vector<uint8_t>> socid;
    std::optional<std::vector<uint8_t>> preloader; /* raw preloader bytes (otp scan source) */
    std::optional<std::vector<uint8_t>> sram;
    std::optional<std::vector<uint8_t>> dram;

    /* ---- Injected hooks ---- */
    MtkPeekFn peek; /* set_peek() */
    std::function<std::optional<std::string>(const std::string &key)> hwParamLoad; /* HwParam.loadsetting  */
    std::function<void(const std::string &key, const std::string &value)> hwParamSave; /* HwParam.writesetting */

    /* ---- Methods (ports of MtkConfig methods) ---- */

    /* `init_hwcode` + `default_values`: table lookup (falls back to a fresh
     * `Chipconfig()` for unknown hwcode), then fills unset defaults
     * (var1=0xA, watchdog=0x10007000, uart=0x11002000,
     *  brom_payload_addr=0x100A00, da_payload_addr=0x200000, dacode=hwcode,
     *  ap_dma_mem=0x11000000+0x1A0, damode=LEGACY). */
    void initHwcode(uint32_t hwcodeValue);
    void defaultValues(uint32_t hwcodeValue);

    /* `get_watchdog_addr` -> (wdt base, wdt value).
     * Python quirks: watchdog==0 -> implicit None; watchdog None ->
     * [None, 0x22000064]. Both are modelled as nullopt (callers run
     * defaultValues first, so watchdog is always set in practice). */
    std::optional<std::pair<uint32_t, uint32_t>> getWatchdogAddr() const;

    /* `bmtsettings`: BMT flag/blockcount/partsize per hwcode + flash type.
     * `flashType` replaces Python `self.daconfig.storage.flashtype`
     * ("emmc" / "nand" / other). Updates the bmtflag/bmtblockcount/bmtpartsize
     * cache members, mirroring the Python method. */
    SMtkBmtSettings applyBmtSettings(uint32_t hwcodeValue, std::string_view flashType);

    /* `get_otp`: hwparam "otp" -> preloader "MMM\x01\x30" magic scan (otp at
     * magic+0xC, 32 bytes) -> 32 zero bytes. Persists via hwParamSave. */
    const std::vector<uint8_t> &getOtp();

    /* `get_hwcode`: peek(0x800000, 4) fallback, big-endian u32. (Python
     * would TypeError on hex(bytes); the real path gets hwcode from the
     * preloader handshake.) */
    std::optional<uint32_t> getHwcode();

    /* `get_meid`: Python quirk — the meid_addr read is unconditionally
     * overwritten by peek(0x1008ec, 0x10). */
    std::optional<std::vector<uint8_t>> getMeid();

    /* `get_socid`: socid_addr only gates the read; the address read is
     * 0x1008ec (Python quirk). Persists via hwParamSave (set_socid). */
    std::optional<std::vector<uint8_t>> getSocId();

    /* hwparam-backed setters/getters (Python get_cid/set_cid/set_hwcode/
     * set_meid/set_socid/set_otp). `setHwcodeSetting` writes Python-style
     * `hex(int)` ("0x...") rather than bytes hex. */
    std::optional<std::vector<uint8_t>> getCid();
    void setCid(const std::vector<uint8_t> &cidBytes);
    void setHwcodeSetting(uint32_t hwcodeValue);
    void setMeidSetting(const std::vector<uint8_t> &meidBytes);
    void setSocIdSetting(const std::vector<uint8_t> &socidBytes);
    void setOtp(const std::vector<uint8_t> &otpBytes);
};

/* ---- usb_ids.py `default_ids` port ----
 * Python shape: { vid: { pid: interface } } with two oddities:
 *   - value -1 means "BROM / any interface" (see usb_ids.py comments)
 *   - the 0x0FCE (Sony) value is a *set* of pids, not a dict, and contains a
 *     bare -1 element; modelled as an extra pid-0xFFFF entry. */
struct SMtkUsbIdEntry {
    uint16_t vid = 0;
    uint16_t pid = 0;
    int interface = -1;
};

const std::vector<SMtkUsbIdEntry> &defaultUsbIdEntries();

/* Lookup helper: find the interface for (vid, pid); false when not listed. */
bool findUsbInterface(int vid, int pid, int *outInterface);

/* ---- payloads.py `PathConfig` port ----
 * Python: scriptpath = dirname(brom_config.py); loader/payloads/gui paths
 * resolve relative to the mtkclient checkout. C++: a base directory that
 * contains `loaders/` (DA bins, auth keys, Payloads/, Preloader/, Images/),
 * matching the search convention used by plugins/mtk_plugin/MtkPlugin.cpp
 * (bundle dir -> cwd -> exe dir). */
struct SMtkPathConfig {
    explicit SMtkPathConfig(std::filesystem::path baseDir) : m_baseDir(std::move(baseDir)) {}

    const std::filesystem::path &baseDir() const { return m_baseDir; }
    std::filesystem::path loaderPath() const { return m_baseDir / "loaders"; }      /* PathConfig.get_loader_path  */
    std::filesystem::path payloadsPath() const { return loaderPath() / "Payloads"; } /* get_payloads_path           */
    std::filesystem::path authPath() const { return loaderPath() / "auth"; }
    std::filesystem::path preloaderPath() const { return loaderPath() / "Preloader"; }
    std::filesystem::path imagePath(const std::string &file = "") const {            /* get_images_path */
        std::filesystem::path path = loaderPath() / "Images";
        if (!file.empty())
            path /= file;
        return path;
    }

    /* Search QUNLOCKING_MTK_ROOT -> cwd -> exe dir for a directory that
     * contains `loaders/`; falls back to cwd (or exe dir) with *outError set. */
    static SMtkPathConfig discover(std::string *outError = nullptr);

private:
    std::filesystem::path m_baseDir;
};

} // namespace mtk
} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_MTK_CONFIG_H */
