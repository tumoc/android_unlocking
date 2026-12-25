/*
 * include/qunlocking/mtk/mtk_preloader.h
 * BROM / Preloader protocol layer in C++17.
 *
 * Ports:
 *   - `Library/mtk_preloader.py` (Preloader class, calc_xflash_checksum,
 *     USBDL_* constants, Cmd/Rsp/Cap enums)
 *   - `Library/Port.py` primitives consumed by Preloader:
 *     `echo`, `mtk_cmd`, `handshake`/`run_handshake`
 *   - `Library/Connection/usblib.py` UsbClass.usbread/usbwrite semantics
 *     (timeout retry, rxleft, endearly) and `devicehandler.py`
 *     rdword/rword/rbyte
 *
 * Python -> C++ mapping:
 *   - `[]` / `None` / `-1` / struct.error / RuntimeError -> std::optional /
 *     bool + lastError()
 *   - Cmd/Rsp byte enums -> `kCmd*` / `kRsp*` constants (only the members
 *     this layer touches; I2C/PWR/OLD_SLA commands land with the DA layers)
 *   - `time.sleep` -> `mtkSleepMs` (WIN32 Sleep / std::this_thread)
 *   - gui status/tr calls -> omitted (single MtkPreloaderLogFn hook, cf.
 *     SurgicalLogFn); Python `config.set_gui_status` has no C++ counterpart
 *   - `HwParam(config, meid, path)` + `writesetting` -> SMtkClientConfig
 *     hwParamSave hook (setHwcodeSetting/setMeidSetting/setSocIdSetting)
 *   - `Port.serial_handshake` branch (serialportname) -> omitted; the C++
 *     caller picks CMtkSerialTransport and reuses the USB handshake
 *   - run_handshake's set_line_coding(921600)/setcontrollinestate(RTS) ->
 *     CDC control transfers, omitted (transport concern); the pid-dependent
 *     leading 0xA0 write uses config.pid (brom_pids [0x3, 0xF200, 0xD1E9,
 *     0xD1E2, 0xD1EC, 0xD1DD] skip it; pid -1 == unknown -> skipped).
 *   - handshake()'s `while not cdc.connected` loop is modelled with a
 *     m_cdcConnected flag: connect() success latches it, Port.close() clears
 *     it (init's retry path closes the port between handshake rounds).
 *
 * Python quirks preserved (documented inline at each site in the .cpp):
 *   - usbread timeout retries: `timeout >= max(1, min(maxtimeout, 3))` ->
 *     b"" DISCARDING any partial result; maxtimeout=0 (echo) => 2 attempts.
 *   - usbread(resplen=None) => endearly: 512-byte cap, first non-empty read.
 *   - usbread reads full EP_IN packets; surplus lands in rxleft (m_rxLeft).
 *   - echo ignores usbwrite's return; failure comes from read-back mismatch.
 *   - echo(int) -> pack(">I") single 4-byte BE chunk; the 1-element tuple
 *     Cmd values (UART1_SET_BAUDRATE 0xDC, BROM_DEBUGLOG 0xDD, JUMP_DA64
 *     0xDE, GET_BROM_LOG_NEW 0xDF, SEND_CERT 0xE0) behave as their byte form.
 *   - mtk_cmd: 50 ms sleep after write; first-byte mismatch -> -1 (nullopt);
 *     empty first read -> IndexError (nullopt).
 *   - rword raises on short reads (no None check); rdword -> None (nullopt).
 *   - init(): 0xFD double echo -- `return False` sits INSIDE the outer if,
 *     so the first failed echo fails init (second is log-only).
 *   - init() iot branch: read_a2 failure assigns Python `[]`; C++ leaves the
 *     optional field untouched (documented deviation, never hit in practice).
 *   - read(): status2 > 0xFF still returns the payload (dead gate); only
 *     echo/status/empty-read failures produce [] / None.
 *   - jump_da: resaddr != addr -> Python NameError on undefined `status`
 *     -> modelled as false.
 *   - send_env_prepare discards every tmp read (kept for RX consumption).
 *   - upload_data chunks by EP_IN.wMaxPacketSize (IN packet size for OUT
 *     writes), flushes b"" every pos % 0x2000 and a final b"" unless
 *     hwcode == 0x2531.
 *   - dump_internal_flash writes hardcoded "internal_flash.bin" ignoring the
 *     filename param, then returns b""; BE->LE swap is per-4-byte group with
 *     zero-pad for partial tails.
 *   - brom_register_access: short status read keeps `bytes` status ->
 *     "Kamakiri2 failed :("; 0x1A1D -> "Kamakiri2 failed, cache issue :(".
 *   - calc_xflash_checksum: len % 4 == 1 -> Python IndexError; C++ clamps
 *     (tail reads past the end contribute 0).
 *   - prepare_data: odd-padding checks len(data) + len(sigdata) (not
 *     len(data)); `data[-1:]` xor branch is dead; odd length reaches
 *     unpack("<H", 1 byte) -> struct.error (modelled via ok flag).
 */
#ifndef MOBILEDIT_QUNLOCKING_MTK_PRELOADER_H
#define MOBILEDIT_QUNLOCKING_MTK_PRELOADER_H

#include "qunlocking/mtk/mtk_config.h"
#include "qunlocking/mtk/mtk_transport.h"

#include <array>
#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace qunlocking {
namespace mtk {

/* Consolidated log hook (info/warning/error all funnel here; empty = no-op).
 * Mirrors the SurgicalLogFn pattern -- level distinction is dropped because
 * the C++ callers log through a single sink. */
using MtkPreloaderLogFn = std::function<void(const std::string &msg)>;

/* ---- mtk_preloader.py module constants ---- */
static constexpr uint32_t kUsbdlBitEn        = 0x00000001U; /* 1: download bit enabled          */
static constexpr uint32_t kUsbdlBrom         = 0x00000002U; /* 0: usbdl by brom; 1: bootloader  */
static constexpr uint32_t kUsbdlTimeoutMask  = 0x0000FFFCU; /* 14-bit timeout, 0x3FFFF = none   */
static constexpr uint32_t kUsbdlTimeoutMax   = kUsbdlTimeoutMask >> 2; /* 0x3FFF: no timeout     */
static constexpr uint32_t kUsbdlMagic        = 0x444C0000U; /* Brom checks this magic            */
static constexpr uint16_t kMiscLockKeyMagic  = 0xAD98U;

/* Preloader.Rsp */
static constexpr uint8_t kRspConf = 0x69U;
static constexpr uint8_t kRspStop = 0x96U;
static constexpr uint8_t kRspAck  = 0x5AU;
static constexpr uint8_t kRspNack = 0xA5U;

/* Preloader.Cap */
enum EMtkPreloaderCap : uint32_t {
    kPlCap0XflashSupport = 0x1U << 0,
    kPlCap0MeidSupport   = 0x1U << 1,
    kPlCap0SocidSupport  = 0x1U << 2,
};

/* Preloader.Cmd members used by this layer (raw byte values). */
static constexpr uint8_t kCmdSendPartitionData  = 0x70U;
static constexpr uint8_t kCmdJumpToPartition    = 0x71U;
static constexpr uint8_t kCmdCheckUsb           = 0x72U;
static constexpr uint8_t kCmdRead16A2           = 0xA2U;
static constexpr uint8_t kCmdCmdC8              = 0xC8U; /* cache control (run_ext_cmd) */
static constexpr uint8_t kCmdRead16             = 0xD0U;
static constexpr uint8_t kCmdRead32             = 0xD1U;
static constexpr uint8_t kCmdWrite16            = 0xD2U;
static constexpr uint8_t kCmdWrite32            = 0xD4U;
static constexpr uint8_t kCmdJumpDa             = 0xD5U;
static constexpr uint8_t kCmdJumpBl             = 0xD6U;
static constexpr uint8_t kCmdSendDa             = 0xD7U;
static constexpr uint8_t kCmdGetTargetConfig    = 0xD8U;
static constexpr uint8_t kCmdSendEnvPrepare     = 0xD9U;
static constexpr uint8_t kCmdBromRegisterAccess = 0xDAU;
static constexpr uint8_t kCmdUart1LogEn         = 0xDBU;
static constexpr uint8_t kCmdUart1SetBaudrate   = 0xDCU;
static constexpr uint8_t kCmdBromDebuglog        = 0xDDU;
static constexpr uint8_t kCmdJumpDa64            = 0xDEU;
static constexpr uint8_t kCmdGetBromLogNew       = 0xDFU;
static constexpr uint8_t kCmdSendCert            = 0xE0U;
static constexpr uint8_t kCmdGetMeId             = 0xE1U;
static constexpr uint8_t kCmdSendAuth            = 0xE2U;
static constexpr uint8_t kCmdSla                 = 0xE3U;
static constexpr uint8_t kCmdGetSocId            = 0xE7U;
static constexpr uint8_t kCmdGetPlCap            = 0xFBU;
static constexpr uint8_t kCmdGetHwSwVer          = 0xFCU;
static constexpr uint8_t kCmdGetHwCode           = 0xFDU;
static constexpr uint8_t kCmdGetBlVer            = 0xFEU;
static constexpr uint8_t kCmdGetVersion          = 0xFFU;

/* Status codes special-cased in Preloader / ErrorHandler mini-table. */
static constexpr uint16_t kStatusNoAuthNeeded     = 0x1D0CU; /* "NO_AUTH_NEEDED"     */
static constexpr uint16_t kStatusSlaError        = 0x1D0DU; /* "SLA_ERROR"          */
static constexpr uint16_t kStatusDaaSecurityError = 0x7017U; /* "DAA_Security_Error" */
static constexpr uint16_t kStatusKamakiri2Cache  = 0x1A1DU;

/* `calc_xflash_checksum(data)`: sum of LE u32 words + tail bytes & 0xFFFFFFFF.
 * Python raises IndexError for len % 4 == 1; C++ clamps (reads past the end
 * contribute 0). */
uint32_t calcXflashChecksum(const uint8_t *data, size_t length);
uint32_t calcXflashChecksum(const std::vector<uint8_t> &data);

/* `ErrorHandler.status` minimal subset (full ErrorCodes table lands with the
 * error layer, P4): known codes + "Unknown: 0x..". */
std::string mtkStatusText(uint32_t status);

/* `Preloader.prepare_data` result pair. `ok == false` models the Python
 * struct.error on odd length reaching unpack("<H", 1 byte). */
struct SMtkPreparedData {
    uint32_t checksum = 0;
    std::vector<uint8_t> data;
    bool ok = true;
};

class CMtkPreloader {
public:
    CMtkPreloader(IMtkUsbTransport &transport, SMtkClientConfig &config);

    void setLogFn(const MtkPreloaderLogFn &logFn) { m_logFn = logFn; }
    const std::string &lastError() const { return m_lastError; }
    const SMtkClientConfig &clientConfig() const { return m_config; }

    /* ---- Port.py / usblib.py primitives ---- */

    /* `Port.echo(bytes)`: write chunk, read back the same length
     * (maxtimeout=0 => 2 attempts), byte-compare. int echo goes through
     * echoBe32; 1-element tuple cmds equal their byte form. */
    bool echo(const std::vector<uint8_t> &chunk);
    bool echoBe32(uint32_t value);
    bool echoByte(uint8_t value);

    /* `UsbClass.usbread(resplen, maxtimeout)`: timeout retry threshold
     * max(1, min(maxtimeout, 3)) + final attempt; on exhaustion returns {}
     * DISCARDING partial bytes (Python returns b""). endEarly models
     * resplen=None (512-byte cap, first non-empty read wins). Surplus beyond
     * the requested length is retained in m_rxLeft (Python rxleft). */
    std::vector<uint8_t> usbRead(size_t resplen, int maxTimeout = 100,
                                 bool endEarly = false);
    void clearRxLeft() { m_rxLeft.clear(); }

    /* `UsbClass.usbwrite`: zero-length write == short flush (returns true). */
    bool usbWrite(const uint8_t *data, size_t length);
    bool usbWrite(const std::vector<uint8_t> &data) {
        return usbWrite(data.data(), data.size());
    }

    /* `devicehandler.rbyte(count)` == usbread(count). */
    std::vector<uint8_t> rbyte(size_t count = 1);

    /* `devicehandler.rdword`: None on empty read -> nullopt. */
    std::optional<uint32_t> rdword();

    /* `devicehandler.rword`: struct.error on short read -> nullopt. */
    std::optional<uint16_t> rword();

    /* `rword(2)` (upload_data): BE checksum+status pair; short read -> nullopt. */
    std::optional<std::pair<uint16_t, uint16_t>> rword2();

    /* `Port.mtk_cmd(value, bytestoread)`: write, sleep 50 ms, read dlen
     * bytes back and compare the first byte, then read bytestoread.
     * -1 / IndexError / write-fail -> nullopt; bytestoread==0 -> {}. */
    std::optional<std::vector<uint8_t>> mtkCmd(const std::vector<uint8_t> &cmd,
                                               size_t bytesToRead = 0);

    /* ---- handshake (Port.run_handshake / Port.handshake) ---- */

    /* 4-byte sync echo a0 0a 50 05 / ~b, up to 5 internal attempts
     * (run_handshake's retries=5; 10 ms backoff between attempts). */
    bool runHandshakeOnce();

    /* `Port.handshake(maxtries)`: `while not connected` loop with a single
     * wait_for_device attempt per iteration (0.3 s hint sleeps omitted). */
    bool handshake(int maxTries);

    /* ---- init (Preloader.init: full identification flow) ---- */

    /* Removes `<hwparamPath>/.state`, handshake loop (tries < 1000 x
     * handshake(100)), GET_HW_CODE (0xFD) double-echo quirk, iot vs regular
     * hwcode/hwver detection, initHwcode, WDT disable, target config,
     * blver/bromver, hw/sw ver, meid/socid hwparam persistence, auth/cert
     * upload, MT6261/2503 PMU-GPIO-RTC block and the final SLA challenge
     * (XML damode). `directory` sets hwparamPath when non-empty. */
    bool init(bool display = true, const std::string &directory = "");

    /* ---- memory operations ---- */

    /* `read_a2(0xA2, addr)`: BE16 result; Python `[]` on failure -> nullopt. */
    std::optional<uint16_t> readA2(uint32_t addr);

    /* `read(addr, dwords, length, direct)` core: 0xD0 (16-bit) / 0xD1
     * (32-bit), echo+status<=0xFF gated; payload via rdword/rword; status2
     * read but NOT gating (dead gate quirk). Non-direct: dwords BE values
     * (u16 widened to u32 for 0xD0). Direct: raw bytes. Python [] / None /
     * raise -> nullopt. */
    std::optional<std::vector<uint32_t>> read32(uint32_t addr, uint32_t dwords = 1);
    std::optional<std::vector<uint32_t>> read16(uint32_t addr, uint32_t dwords = 1);
    std::optional<std::vector<uint8_t>> read32Direct(uint32_t addr, uint32_t dwords = 1);

    /* Single-word conveniences for the Python count==1 (int) call sites. */
    std::optional<uint32_t> read32Value(uint32_t addr);
    std::optional<uint32_t> read16Value(uint32_t addr);

    /* `write(addr, values, length)`: 0xD2 (16-bit) / 0xD4 (32-bit);
     * status<=0xFF gate, then <=3 gate, per-value echo pack, final rword
     * status2 <= 0xFF. Raise sites -> false. */
    bool write(uint32_t addr, const std::vector<uint32_t> &values, uint32_t length);
    bool write32(uint32_t addr, uint32_t value);
    bool write32(uint32_t addr, const std::vector<uint32_t> &values);
    bool write16(uint32_t addr, uint16_t value);
    bool write16(uint32_t addr, const std::vector<uint16_t> &words);

    /* `writemem`: zero-padded 4-byte LE chunks -> write32 per chunk. */
    bool writeMem(uint32_t addr, const std::vector<uint8_t> &data);

    /* ---- device commands ---- */

    /* `reset_to_brom(en, timeout)`: USBDL register sequence via misc_lock.
     * Python `misc_lock + 8` on None raises -> false. */
    bool resetToBrom(bool en = true, uint32_t timeout = 0);

    /* `run_ext_cmd(0xC8 + cmd)`: asserts modelled as false. */
    bool runExtCmd(uint8_t cmd = 0xB1);

    bool jumpBl();

    /* `jump_to_partition(name)`: utf8[:64] zero-padded to 64, 0x71. */
    bool jumpToPartition(const std::string &partitionName);

    /* `send_partition_data(name, data)`: checksum, name pad, 0x70, 0x200
     * chunks. Python returns None; C++ reports the echo+status gate. */
    bool sendPartitionData(const std::string &partitionName,
                          const std::vector<uint8_t> &data);

    /* `setreg_disablewatchdogtimer(hwcode, hwver)`: per-hwcode WDT register
     * dance (0x2625/0x2523/0x7682/0x7686/0x5932, 0x6261 PMU/CTIRQ/EMI remap,
     * 0x6575/0x6577 16-bit I/O, 0x6592 extra register). */
    bool setregDisablewatchdogtimer(uint32_t hwcode, uint32_t hwver);

    /* `get_bromver` (0xFF) / `get_blver` (0xFE, res==0xFE -> isBrom).
     * Python returns -1 on write failure; unpack raises on short reads. */
    std::optional<int32_t> getBromver();
    std::optional<int32_t> getBlver();

    /* `get_target_config(display)`: echo fail -> all-false dict (true);
     * status > 0xFF -> Python raise -> false. Fills SMtkBromTargetConfig
     * (incl. cmdC8 bit 0x100). */
    bool getTargetConfig(SMtkBromTargetConfig &outCfg, bool display = true);

    bool jumpDa(uint32_t addr);
    bool jumpDa64(uint32_t addr);
    bool uart1LogEnable();
    bool uart1SetBaud(uint32_t baudrate);

    /* `send_root_cert(cert)`: prepare_data(b"", cert) then upload of the
     * ORIGINAL cert bytes (quirk). */
    bool sendRootCert(const std::vector<uint8_t> &cert);

    /* `send_auth(auth)`: BE length echo, rlen check, EP_IN-sized chunks,
     * b"" flush + 35 ms, crc read discarded, status gate. 0x1D0C ->
     * "No auth needed." -> false. */
    bool sendAuth(const std::vector<uint8_t> &auth);

    /* `handle_sla(isbrom)`: iterates bromSlaKeys(); 0x7017 -> true;
     * generate_brom_sla_challenge with the d=key.n / e=key.d argument swap;
     * resplen LE u32 + rlen echo gate; rdword < 0xFF -> true.
     * The Python `func` parameter is unused (never referenced). */
    bool handleSla(bool isBrom = true);

    /* `get_brom_log` (0xDD) / `get_brom_log_new` (0xDF + status==0).
     * Empty vector on failure (Python b""). */
    std::vector<uint8_t> getBromLog();
    std::vector<uint8_t> getBromLogNew();

    /* `get_hwcode`: sendcmd(0xFD, 4) -> unpack(">HH") == {hwcode, hwver}. */
    std::optional<std::array<uint16_t, 2>> getHwcode();

    /* `brom_register_access(address, length, data, check_status, mode)`:
     * mode -1 -> data ? 1 : 0; mode 0/2 reads into outData, 1/3 writes
     * data[:length]. LE u16 status; 0x1A1D special message. */
    bool bromRegisterAccess(uint32_t address, uint32_t length,
                            const std::vector<uint8_t> *data,
                            bool checkStatus = true, int mode = -1,
                            std::vector<uint8_t> *outData = nullptr);

    /* `get_plcap` (0xFB, 8) -> config.plcap; `get_hw_sw_ver` (0xFC, 8) ->
     * {hwsub, hwver, swver, status4}. -1/raise -> nullopt. */
    std::optional<std::array<uint32_t, 2>> getPlcap();
    std::optional<std::array<uint16_t, 4>> getHwSwVer();

    /* `get_meid` (0xFE/0xE1): res==0xFE -> brom branch (isBrom=true on
     * status 0); else res[0] > 2 -> non-brom branch (isBrom=false).
     * Python None -> nullopt; sets config.meid. */
    std::optional<std::vector<uint8_t>> getMeid();

    /* `get_socid` (0xFE/0xE7): same branches (brom branch does NOT set
     * isBrom -- quirk); Python returns b"" on failure -> empty vector. */
    std::vector<uint8_t> getSocId();

    /* ---- upload / env / DA transfer ---- */

    /* `upload_data(data, gen_chksum)`: EP_IN-sized chunks, b"" flush every
     * 0x2000, final flush + 120 ms unless hwcode==0x2531; rword(2)
     * checksum/status; checksum mismatch is warning-only. */
    bool uploadData(const std::vector<uint8_t> &data, uint32_t genChksum);

    /* `send_env_prepare(address, size, dadata)`: 0xD9 + address/len/
     * 0x400A000/0x1000 echoes + upload + the 5A/00/69 exchange whose reads
     * are all discarded (kept for RX consumption). */
    bool sendEnvPrepare(uint32_t address, uint32_t size,
                       const std::vector<uint8_t> &dadata);

    /* `send_da(address, size, sig_len, dadata)`: prepare_data split with the
     * `dadata[:-0] == b""` quirk; 0x1D0D -> handleSla then status=0;
     * 0 <= status <= 0xFF -> uploadData. */
    bool sendDa(uint32_t address, uint32_t size, uint32_t sigLen,
               const std::vector<uint8_t> &dadata);

    /* `prepare_data(data, sigdata, maxsize)`: truncate+concat, odd-padding
     * on len(data)+len(sigdata), LE u16 XOR checksum. ok==false models the
     * Python struct.error on an odd tail. */
    static SMtkPreparedData prepareData(const std::vector<uint8_t> &data,
                                        const std::vector<uint8_t> &sigdata = {},
                                        size_t maxsize = 0);

    /* ---- internal flash dump ---- */

    /* `dump_internal_flash(offset, length, step, filename, dump_flash)`:
     * 0x6261 EMI remap, direct-read loop, per-4-byte-group BE->LE swap on
     * failure/no-file paths, hardcoded "internal_flash.bin" write. Progress
     * bar omitted. Empty vector == Python b"". */
    std::vector<uint8_t> dumpInternalFlash(uint32_t offset = 0, uint32_t length = 0,
                                          uint32_t step = 0,
                                          const std::string &filename = "internal_flash.bin",
                                          bool dumpFlash = true);

private:
    void info(const std::string &msg) const;
    void warning(const std::string &msg) const;
    void error(const std::string &msg) const;

    /* Python read() core outcome: payload / empty list / None-or-raise.
     * kOk  -> result assigned (bytes via outBytes when direct, words via
     *         outWords otherwise)
     * kEmpty -> Python [] (echo gate fail, or status > 0xFF)
     * kFail   -> Python None (rdword) or struct.error raise (rword / status2) */
    enum class EReadState { kOk, kEmpty, kFail };
    EReadState readCore(uint32_t addr, uint32_t dwords, uint32_t length, bool direct,
                       std::vector<uint8_t> &outBytes, std::vector<uint32_t> &outWords);

    /* BE/LE packing helpers. */
    static void wrBe32(uint8_t *dst, uint32_t v);
    static void wrBe16(uint8_t *dst, uint16_t v);
    static uint32_t rdBe32(const uint8_t *src);
    static uint16_t rdBe16(const uint8_t *src);
    static uint16_t rdLe16(const uint8_t *src);
    static std::vector<uint8_t> be32(uint32_t v);
    static std::vector<uint8_t> be16(uint16_t v);
    static std::vector<uint8_t> le32(uint32_t v);

    /* Python hex()/hexlify() string helpers for log parity. */
    static std::string pyHex(uint64_t value);
    static std::string hexLower(const std::vector<uint8_t> &data);
    static std::string hexUpper(const std::vector<uint8_t> &data);

    IMtkUsbTransport  &m_transport;
    SMtkClientConfig &m_config;
    MtkPreloaderLogFn m_logFn;
    mutable std::string m_lastError;
    std::vector<uint8_t> m_rxLeft;    /* usblib rxleft (cross-call surplus) */
    bool                 m_cdcConnected = false; /* Port.handshake cdc.connected flag */
};

} // namespace mtk
} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_MTK_PRELOADER_H */
