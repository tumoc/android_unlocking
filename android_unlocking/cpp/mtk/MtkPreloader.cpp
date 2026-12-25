/*
 * mtk/MtkPreloader.cpp
 * BROM / Preloader protocol layer: Port echo/mtk_cmd primitives, usbread
 * retry/rxleft/endearly semantics, Preloader.init identification flow,
 * memory read/write protocol (0xD0-0xD4), device commands, OEM auth
 * (cert/auth/SLA challenge) and the DA transfer helpers (prepare_data /
 * upload_data / send_env_prepare / send_da).
 */
#include "qunlocking/mtk/mtk_preloader.h"

#include "qunlocking/mtk/mtk_sla.h"

#if defined(_WIN32)
#  include <windows.h>
#else
#  include <chrono>
#  include <thread>
#endif

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <utility>

namespace qunlocking {
namespace mtk {

namespace {

/* `time.sleep` -> WIN32 Sleep / std::this_thread (cf. MtkXflashProtocol). */
void mtkSleepMs(int ms) {
#if defined(_WIN32)
    Sleep(static_cast<DWORD>(ms));
#else
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
#endif
}

/* usblib.py usbread() retry threshold: `timeout >= max(1, min(maxtimeout,3))`
 * -> return b"". maxtimeout=0 (echo) => 1 retry (2 attempts total);
 * default 100 => 3 retries (4 attempts). */
int usbReadAttempts(int maxTimeout) {
    const int capped = std::max(1, std::min(maxTimeout, 3));
    return capped; /* number of timeout strikes before b"" */
}

std::vector<uint8_t> readFileBytes(const std::string &path) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return {};
    return std::vector<uint8_t>(std::istreambuf_iterator<char>(f),
                               std::istreambuf_iterator<char>());
}

} // namespace

/* ============================================================================
 * Module-level ports: calc_xflash_checksum / ErrorHandler.status subset /
 * Preloader.prepare_data
 * ============================================================================ */

/* `calc_xflash_checksum(data)`: sum of LE u32 words + tail bytes.
 * Python IndexError when len % 4 == 1 (tail loop reads past the end);
 * C++ clamps -- reads past the end contribute 0 (documented deviation). */
uint32_t calcXflashChecksum(const uint8_t *data, size_t length) {
    uint32_t checksum = 0;
    size_t pos = 0;
    for (size_t i = 0; i < length / 4; ++i) {
        checksum += static_cast<uint32_t>(data[i * 4]) |
                    (static_cast<uint32_t>(data[i * 4 + 1]) << 8) |
                    (static_cast<uint32_t>(data[i * 4 + 2]) << 16) |
                    (static_cast<uint32_t>(data[i * 4 + 3]) << 24);
        pos += 4;
    }
    if (length % 4 != 0) {
        for (size_t i = 0; i < 4 - (length % 4); ++i) {
            checksum += (pos < length) ? data[pos] : 0;
            ++pos;
        }
    }
    return checksum & 0xFFFFFFFFU;
}

uint32_t calcXflashChecksum(const std::vector<uint8_t> &data) {
    return calcXflashChecksum(data.data(), data.size());
}

/* `ErrorHandler.status` minimal subset: "NAME (0xhex)" or "Unknown: 0xhex".
 * Python hex() is lowercase unpadded ("0x1d0c"). Full ErrorCodes table
 * lands with the error layer (P4). */
std::string mtkStatusText(uint32_t status) {
    char hexBuf[16];
    std::snprintf(hexBuf, sizeof(hexBuf), "0x%x", status);
    switch (status) {
    case kStatusNoAuthNeeded:
        return std::string("NO_AUTH_NEEDED (") + hexBuf + ")";
    case kStatusSlaError:
        return std::string("SLA_ERROR (") + hexBuf + ")";
    case kStatusDaaSecurityError:
        return std::string("DAA_Security_Error (") + hexBuf + ")";
    default:
        return std::string("Unknown: ") + hexBuf;
    }
}

/* `Preloader.prepare_data(data, sigdata, maxsize)`.
 * Python quirks preserved:
 *   - `data[:maxsize]` with maxsize=0 -> EMPTY first part (not no-truncate)
 *   - odd-padding check uses len(data) + len(sigdata) AFTER truncation
 *   - odd final length reaches unpack("<H", 1 byte) -> struct.error
 *     (modelled via ok == false; the `data[-1:]` xor branch is dead)
 */
SMtkPreparedData CMtkPreloader::prepareData(const std::vector<uint8_t> &data,
                                            const std::vector<uint8_t> &sigdata,
                                            size_t maxsize) {
    SMtkPreparedData out;
    std::vector<uint8_t> buf;
    const size_t trunc = std::min(data.size(), maxsize);
    buf.insert(buf.end(), data.begin(), data.begin() + trunc);
    buf.insert(buf.end(), sigdata.begin(), sigdata.end());

    if ((buf.size() + sigdata.size()) % 2 != 0)
        buf.push_back(0x00); /* odd pad */

    uint32_t checksum = 0;
    for (size_t x = 0; x < buf.size(); x += 2) {
        if (buf.size() - x < 2) { /* unpack("<H", 1 byte) -> struct.error */
            out.ok = false;
            break;
        }
        checksum ^= static_cast<uint16_t>(buf[x]) |
                    (static_cast<uint16_t>(buf[x + 1]) << 8);
    }
    out.checksum = checksum;
    out.data = std::move(buf);
    return out;
}

/* ============================================================================
 * Packing helpers / log helpers
 * ============================================================================ */

void CMtkPreloader::wrBe32(uint8_t *dst, uint32_t v) {
    dst[0] = static_cast<uint8_t>((v >> 24) & 0xFF);
    dst[1] = static_cast<uint8_t>((v >> 16) & 0xFF);
    dst[2] = static_cast<uint8_t>((v >> 8) & 0xFF);
    dst[3] = static_cast<uint8_t>(v & 0xFF);
}

void CMtkPreloader::wrBe16(uint8_t *dst, uint16_t v) {
    dst[0] = static_cast<uint8_t>((v >> 8) & 0xFF);
    dst[1] = static_cast<uint8_t>(v & 0xFF);
}

uint32_t CMtkPreloader::rdBe32(const uint8_t *src) {
    return (static_cast<uint32_t>(src[0]) << 24) |
           (static_cast<uint32_t>(src[1]) << 16) |
           (static_cast<uint32_t>(src[2]) << 8) |
           static_cast<uint32_t>(src[3]);
}

uint16_t CMtkPreloader::rdBe16(const uint8_t *src) {
    return static_cast<uint16_t>((static_cast<uint16_t>(src[0]) << 8) |
                                src[1]);
}

uint16_t CMtkPreloader::rdLe16(const uint8_t *src) {
    return static_cast<uint16_t>(src[0] | (static_cast<uint16_t>(src[1]) << 8));
}

std::vector<uint8_t> CMtkPreloader::be32(uint32_t v) {
    uint8_t b[4];
    wrBe32(b, v);
    return {b[0], b[1], b[2], b[3]};
}

std::vector<uint8_t> CMtkPreloader::be16(uint16_t v) {
    uint8_t b[2];
    wrBe16(b, v);
    return {b[0], b[1]};
}

std::vector<uint8_t> CMtkPreloader::le32(uint32_t v) {
    return {static_cast<uint8_t>(v & 0xFF),
            static_cast<uint8_t>((v >> 8) & 0xFF),
            static_cast<uint8_t>((v >> 16) & 0xFF),
            static_cast<uint8_t>((v >> 24) & 0xFF)};
}

/* Python hex(int): lowercase, unpadded, "0x" prefix. */
std::string CMtkPreloader::pyHex(uint64_t value) {
    char buf[24];
    std::snprintf(buf, sizeof(buf), "0x%llx",
                 static_cast<unsigned long long>(value));
    return buf;
}

std::string CMtkPreloader::hexLower(const std::vector<uint8_t> &data) {
    static const char *kHex = "0123456789abcdef";
    std::string s;
    s.reserve(data.size() * 2);
    for (uint8_t b : data) {
        s.push_back(kHex[b >> 4]);
        s.push_back(kHex[b & 0xF]);
    }
    return s;
}

std::string CMtkPreloader::hexUpper(const std::vector<uint8_t> &data) {
    std::string s = hexLower(data);
    for (char &c : s)
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    return s;
}

void CMtkPreloader::info(const std::string &msg) const {
    if (m_logFn) m_logFn(msg);
}

void CMtkPreloader::warning(const std::string &msg) const {
    if (m_logFn) m_logFn(msg);
}

void CMtkPreloader::error(const std::string &msg) const {
    m_lastError = msg;
    if (m_logFn) m_logFn(msg);
}

CMtkPreloader::CMtkPreloader(IMtkUsbTransport &transport, SMtkClientConfig &config)
    : m_transport(transport), m_config(config) {}

/* ============================================================================
 * Port.py / usblib.py primitives
 * ============================================================================ */

/* `Port.echo(chunk)`: usbwrite (return IGNORED -- quirk), then
 * usbread(len, maxtimeout=0) and byte-compare. */
bool CMtkPreloader::echo(const std::vector<uint8_t> &chunk) {
    usbWrite(chunk.data(), chunk.size());
    const std::vector<uint8_t> tmp = usbRead(chunk.size(), 0);
    return tmp.size() == chunk.size() &&
           (chunk.empty() || std::memcmp(tmp.data(), chunk.data(), chunk.size()) == 0);
}

bool CMtkPreloader::echoBe32(uint32_t value) {
    const std::vector<uint8_t> chunk = be32(value);
    return echo(chunk);
}

bool CMtkPreloader::echoByte(uint8_t value) {
    return echo(std::vector<uint8_t>{value});
}

/* `UsbClass.usbread(resplen, maxtimeout)`.
 * - Requests FULL EP_IN packets; surplus beyond the trimmed size lands in
 *   m_rxLeft (Python rxleft) and is consumed first on later calls.
 * - m_rxLeft takes precedence (rxleft branch, endEarly breaks there).
 * - Timeout strikes: `timeout >= max(1, min(maxtimeout, 3))` -> b""
 *   DISCARDING partial bytes (quirk).
 * - endEarly (resplen=None in Python): 512-byte cap, first non-empty read.
 * Python `queue` (self.queue) is always empty in these flows; the
 * `maxtimeout == -1` short-read break has no C++ caller. */
std::vector<uint8_t> CMtkPreloader::usbRead(size_t resplen, int maxTimeout, bool endEarly) {
    std::vector<uint8_t> res;
    if (resplen == 0)
        return res; /* Python: "Warning !" + b"" */

    const size_t pktSize = m_transport.maxReadPacketSize(); /* EP_IN.wMaxPacketSize */
    if (pktSize == 0)
        return res;
    const size_t buflen = std::min(resplen, pktSize);
    const int strikes = usbReadAttempts(maxTimeout);
    int timeout = 0;
    std::vector<uint8_t> dt(pktSize);

    while (true) {
        const size_t bytestoread = (res.size() < resplen) ? (resplen - res.size()) : 0;
        if (bytestoread == 0)
            break;

        if (!m_rxLeft.empty()) {
            const size_t take = std::min(m_rxLeft.size(), bytestoread);
            res.insert(res.end(), m_rxLeft.begin(),
                      m_rxLeft.begin() + static_cast<ptrdiff_t>(take));
            m_rxLeft.erase(m_rxLeft.begin(),
                          m_rxLeft.begin() + static_cast<ptrdiff_t>(take));
            if (endEarly)
                break;
            continue;
        }

        const size_t sz = std::min(buflen, bytestoread);
        const size_t rlen = m_transport.read(dt.data(), pktSize, 2000);
        if (rlen == 0) { /* USBError "timed out" */
            if (timeout >= strikes)
                return std::vector<uint8_t>(); /* b"" -- partial discarded */
            ++timeout;
            continue;
        }

        size_t take = rlen;
        if (rlen > sz) { /* "Buffer overflow" -> rxleft surplus */
            m_rxLeft.insert(m_rxLeft.end(), dt.begin() + static_cast<ptrdiff_t>(sz),
                           dt.begin() + static_cast<ptrdiff_t>(rlen));
            take = sz;
        }
        res.insert(res.end(), dt.begin(), dt.begin() + static_cast<ptrdiff_t>(take));

        if (endEarly && take != 0)
            break;
    }

    if (res.size() > resplen)
        res.resize(resplen); /* res[:resplen] */
    return res;
}

/* `UsbClass.usbwrite`: zero-length write == EP_OUT.write(b"") flush -> true. */
bool CMtkPreloader::usbWrite(const uint8_t *data, size_t length) {
    if (length == 0)
        return true;
    return m_transport.write(data, length);
}

/* `DeviceClass.rbyte(count)` == usbread(count). */
std::vector<uint8_t> CMtkPreloader::rbyte(size_t count) {
    return usbRead(count);
}

/* `DeviceClass.rdword`: None (nullopt) on empty read; struct.error on
 * short read (unreachable: usbRead returns resplen or empty). BE u32. */
std::optional<uint32_t> CMtkPreloader::rdword() {
    const std::vector<uint8_t> value = usbRead(4);
    if (value.empty())
        return std::nullopt;
    if (value.size() != 4)
        return std::nullopt; /* struct.error */
    return rdBe32(value.data());
}

/* `DeviceClass.rword`: BE u16; unpack raises on short/empty read -> nullopt. */
std::optional<uint16_t> CMtkPreloader::rword() {
    const std::vector<uint8_t> value = usbRead(2);
    if (value.size() != 2)
        return std::nullopt; /* struct.error (incl. empty) */
    return rdBe16(value.data());
}

/* `rword(2)` (upload_data): BE u16 checksum + status pair; short -> nullopt. */
std::optional<std::pair<uint16_t, uint16_t>> CMtkPreloader::rword2() {
    const std::vector<uint8_t> value = usbRead(4);
    if (value.size() != 4)
        return std::nullopt;
    return std::make_pair(rdBe16(value.data()), rdBe16(value.data() + 2));
}

/* `Port.mtk_cmd(value, bytestoread)`.
 * Python `cmdrsp[0] is not value[0]` is int-identity but the small-int
 * cache makes it a value compare. -1 (write fail / first-byte mismatch)
 * and IndexError (empty read) -> nullopt; bytestoread==0 -> empty vector.
 * 50 ms sleep after the write happens even on write failure. */
std::optional<std::vector<uint8_t>> CMtkPreloader::mtkCmd(const std::vector<uint8_t> &cmd,
                                                         size_t bytesToRead) {
    if (cmd.empty())
        return std::nullopt; /* len(value)==0 -> usbread(0) -> b"" -> IndexError */
    const bool wr = usbWrite(cmd);
    mtkSleepMs(50);
    if (!wr) {
        warning("Couldn't send cmd");
        return std::nullopt; /* Python returns b"" (resp) */
    }
    const std::vector<uint8_t> cmdrsp = usbRead(cmd.size());
    if (cmdrsp.empty())
        return std::nullopt; /* IndexError -> caller raise */
    if (cmdrsp[0] != cmd[0]) {
        error("Cmd error :" + hexLower(cmdrsp));
        return std::nullopt; /* Python -1 */
    }
    if (bytesToRead > 0)
        return usbRead(bytesToRead);
    return std::vector<uint8_t>(); /* b"" */
}

/* ============================================================================
 * Port.run_handshake / Port.handshake
 * ============================================================================ */

/* 4-byte sync echo a0 0a 50 05 / ~b, up to 5 internal attempts (10 ms
 * backoff + stale-input flush between attempts). CDC control transfers
 * (set_line_coding 921600 / RTS) are transport concerns -> omitted. The
 * pid-dependent leading 0xA0 write uses config.pid (brom_pids skip it;
 * pid -1 == unknown -> not in brom_pids -> sent). */
bool CMtkPreloader::runHandshakeOnce() {
    static const uint8_t kStartCmd[4] = {0xA0U, 0x0AU, 0x50U, 0x05U};
    static const uint8_t kExpectedEcho[4] = {0x5FU, 0xF5U, 0xAFU, 0xFAU};
    static const int kBrOmPids[6] = {0x3, 0xF200, 0xD1E9, 0xD1E2, 0xD1EC, 0xD1DD};

    bool isBromPid = false;
    for (int p : kBrOmPids) {
        if (m_config.pid == p) {
            isBromPid = true;
            break;
        }
    }
    if (!isBromPid) {
        const uint8_t a0 = 0xA0U; /* no read-back (quirk) */
        m_transport.write(&a0, 1);
    }

    for (int attempt = 0; attempt < 5; ++attempt) {
        bool ok = true;
        for (int i = 0; i < 4; ++i) {
            const uint8_t b = kStartCmd[i];
            if (!m_transport.write(&b, 1)) { /* written != 1 -> ValueError */
                ok = false;
                break;
            }
            uint8_t echoByte = 0;
            const size_t got = m_transport.read(&echoByte, 1, 500);
            if (got != 1 || echoByte != kExpectedEcho[i]) {
                ok = false;
                break;
            }
        }
        if (ok) {
            info("Device detected :)");
            return true;
        }
        mtkSleepMs(10); /* short backoff */
        /* flush stale input: ep_in(maxinsize, timeout=50) */
        std::vector<uint8_t> buf(m_transport.maxReadPacketSize());
        m_transport.read(buf.data(), buf.size(), 50);
    }
    info("Handshake failed after retries");
    return false;
}

/* `Port.handshake(maxtries)`: `while not connected` loop; connect()
 * success latches m_cdcConnected so the loop exits after ONE round even
 * when run_handshake fails (Python one-shot semantics). Port.close()
 * (init's retry path) clears the latch. 0.3 s hint sleeps omitted. */
bool CMtkPreloader::handshake(int maxTries) {
    int counter = 0;
    while (!m_cdcConnected) {
        if (counter == maxTries)
            break;
        ++counter;
        const bool connected = m_transport.open();
        if (connected)
            m_cdcConnected = true;
        if (connected && runHandshakeOnce())
            return true;
        mtkSleepMs(300);
    }
    return false;
}

/* ============================================================================
 * Memory protocol: read() core (0xD0/0xD1) + read_a2 (0xA2)
 * ============================================================================ */

/* Python read() core outcome mapping:
 *   kOk    -> result assigned (bytes via outBytes when direct, words via
 *            outWords; 0xD0 u16 words WIDENED to u32)
 *   kEmpty -> Python [] (echo/addr/ack gate fail, or status > 0xFF)
 *   kFail  -> Python None (rdword empty) or struct.error raise (rword /
 *            status2 short read); the status2 read is still CONSUMED on
 *            the None path (Python keeps going after rdword -> None).
 * Quirk: status2 > 0xFF does NOT gate -- read() returns the payload
 * anyway (dead gate, header lines 50-51).
 * Python quirk: rword() is called unconditionally (RX consumption) even
 * when ack == false. */
CMtkPreloader::EReadState CMtkPreloader::readCore(uint32_t addr, uint32_t dwords,
                                                 uint32_t length, bool direct,
                                                 std::vector<uint8_t> &outBytes,
                                                 std::vector<uint32_t> &outWords) {
    outBytes.clear();
    outWords.clear();

    const uint8_t cmd = (length == 16) ? kCmdRead16 : kCmdRead32;
    if (!echoByte(cmd))
        return EReadState::kEmpty;
    if (!echoBe32(addr))
        return EReadState::kEmpty;
    const bool ack = echoBe32(dwords);

    std::optional<uint16_t> status = rword(); /* unconditional (consumption) */
    if (!status)
        return EReadState::kFail; /* struct.error raise */
    if (!ack || *status > 0xFF)
        return EReadState::kEmpty; /* error(eh.status(status)) -> [] */

    const size_t payloadLen = (length == 16) ? static_cast<size_t>(2u * dwords)
                                             : static_cast<size_t>(4u * dwords);
    std::vector<uint8_t> raw = usbRead(payloadLen);

    if (raw.size() != payloadLen) {
        /* rdword None / rword+unpack raise; status2 still consumed. */
        const std::vector<uint8_t> st2 = usbRead(2);
        (void)st2;
        return EReadState::kFail;
    }

    if (length == 16) {
        outWords.reserve(dwords);
        for (uint32_t i = 0; i < dwords; ++i)
            outWords.push_back(rdBe16(raw.data() + 2u * i)); /* widen u16->u32 */
    } else if (direct) {
        outBytes = raw;
    } else {
        outWords.reserve(dwords);
        for (uint32_t i = 0; i < dwords; ++i)
            outWords.push_back(rdBe32(raw.data() + 4u * i));
    }

    const std::vector<uint8_t> st2 = usbRead(2); /* status2 (dead gate) */
    if (st2.size() != 2)
        return EReadState::kFail; /* unpack raises */
    return EReadState::kOk;
}

/* `read_a2(addr, dwords=1)` (0xA2): BE16 result; Python [] on failure ->
 * nullopt; unpack(">H") raise on short read -> nullopt. */
std::optional<uint16_t> CMtkPreloader::readA2(uint32_t addr) {
    if (!echoByte(kCmdRead16A2))
        return std::nullopt;
    if (!echoBe32(addr))
        return std::nullopt;
    echoBe32(1); /* dwords (echo result ignored in Python) */
    const std::vector<uint8_t> res = usbRead(2);
    if (res.size() != 2)
        return std::nullopt; /* [] -> unpack raise / empty */
    return rdBe16(res.data());
}

std::optional<std::vector<uint32_t>> CMtkPreloader::read32(uint32_t addr, uint32_t dwords) {
    std::vector<uint8_t> bytes;
    std::vector<uint32_t> words;
    const EReadState st = readCore(addr, dwords, 32, false, bytes, words);
    if (st == EReadState::kFail)
        return std::nullopt; /* None / raise */
    return words;              /* kOk payload; kEmpty -> empty vector ([]) */
}

std::optional<std::vector<uint32_t>> CMtkPreloader::read16(uint32_t addr, uint32_t dwords) {
    std::vector<uint8_t> bytes;
    std::vector<uint32_t> words;
    const EReadState st = readCore(addr, dwords, 16, false, bytes, words);
    if (st == EReadState::kFail)
        return std::nullopt;
    return words; /* u16 words widened to u32 */
}

std::optional<std::vector<uint8_t>> CMtkPreloader::read32Direct(uint32_t addr, uint32_t dwords) {
    std::vector<uint8_t> bytes;
    std::vector<uint32_t> words;
    const EReadState st = readCore(addr, dwords, 32, true, bytes, words);
    if (st == EReadState::kFail)
        return std::nullopt;
    return bytes;
}

/* Python count==1 call sites: rdword/rword return an INT (not a list);
 * [] / None / raise -> TypeError sites -> nullopt. */
std::optional<uint32_t> CMtkPreloader::read32Value(uint32_t addr) {
    std::vector<uint8_t> bytes;
    std::vector<uint32_t> words;
    if (readCore(addr, 1, 32, false, bytes, words) != EReadState::kOk)
        return std::nullopt;
    return words[0];
}

std::optional<uint32_t> CMtkPreloader::read16Value(uint32_t addr) {
    std::vector<uint8_t> bytes;
    std::vector<uint32_t> words;
    if (readCore(addr, 1, 16, false, bytes, words) != EReadState::kOk)
        return std::nullopt;
    return words[0];
}

/* ============================================================================
 * Memory protocol: write() (0xD2/0xD4) + writemem
 * ============================================================================ */

/* Python write(): status rword() is unconditional; raise sites (status /
 * status2) -> false. Per-value echo aborts the loop on failure (break),
 * then status2 still gets read. */
bool CMtkPreloader::write(uint32_t addr, const std::vector<uint32_t> &values,
                         uint32_t length) {
    const uint8_t cmd = (length == 16) ? kCmdWrite16 : kCmdWrite32;
    if (!echoByte(cmd)) {
        error("Error on da_write" + std::to_string(length) + ", addr " + pyHex(addr) +
              ", send cmd");
        return false;
    }
    if (!echoBe32(addr)) {
        error("Error on da_write" + std::to_string(length) + ", addr " + pyHex(addr) +
              ", write address");
        return false;
    }
    const bool ack = echoBe32(static_cast<uint32_t>(values.size()));
    std::optional<uint16_t> status = rword();
    if (!status)
        return false; /* raise */
    if (*status > 0xFF) {
        error("Error on da_write" + std::to_string(length) + ", addr " + pyHex(addr) +
              ", " + mtkStatusText(*status));
        return false;
    }
    if (ack && *status <= 3) {
        for (uint32_t val : values) {
            uint8_t buf[4];
            std::vector<uint8_t> chunk;
            if (length == 16) {
                wrBe16(buf, static_cast<uint16_t>(val));
                chunk = {buf[0], buf[1]};
            } else {
                wrBe32(buf, val);
                chunk = {buf[0], buf[1], buf[2], buf[3]};
            }
            if (!echo(chunk))
                break;
        }
        std::optional<uint16_t> status2 = rword();
        if (!status2)
            return false; /* raise */
        if (*status2 <= 0xFF)
            return true;
        error("Error on da_write" + std::to_string(length) + ", addr " + pyHex(addr) +
              ", " + mtkStatusText(*status2));
    }
    return false;
}

bool CMtkPreloader::write32(uint32_t addr, uint32_t value) {
    return write(addr, std::vector<uint32_t>{value}, 32);
}

bool CMtkPreloader::write32(uint32_t addr, const std::vector<uint32_t> &values) {
    return write(addr, values, 32);
}

bool CMtkPreloader::write16(uint32_t addr, uint16_t value) {
    return write(addr, std::vector<uint32_t>{value}, 16);
}

bool CMtkPreloader::write16(uint32_t addr, const std::vector<uint16_t> &words) {
    std::vector<uint32_t> values;
    values.reserve(words.size());
    for (uint16_t w : words)
        values.push_back(w);
    return write(addr, values, 16);
}

/* `writemem`: zero-padded 4-byte LE chunks -> write32 per chunk. */
bool CMtkPreloader::writeMem(uint32_t addr, const std::vector<uint8_t> &data) {
    bool ok = true;
    for (size_t i = 0; i < data.size(); i += 4) {
        uint8_t chunk[4] = {0, 0, 0, 0};
        const size_t n = std::min<size_t>(4, data.size() - i);
        std::memcpy(chunk, data.data() + i, n);
        const uint32_t value = static_cast<uint32_t>(chunk[0]) |
                               (static_cast<uint32_t>(chunk[1]) << 8) |
                               (static_cast<uint32_t>(chunk[2]) << 16) |
                               (static_cast<uint32_t>(chunk[3]) << 24);
        if (!write32(addr + static_cast<uint32_t>(i), value))
            ok = false;
    }
    return ok;
}

/* ============================================================================
 * Device commands
 * ============================================================================ */

/* `reset_to_brom`: USBDL register sequence via misc_lock. Python returns
 * None; misc_lock None -> `None + 8` TypeError -> false. Write results
 * are ignored by Python (kept ignored). */
bool CMtkPreloader::resetToBrom(bool en, uint32_t timeout) {
    if (!m_config.chipConfig.miscLock.has_value())
        return false; /* TypeError model */

    uint32_t t = (timeout == 0) ? kUsbdlTimeoutMax : (timeout / 1000u);
    t <<= 2;
    t &= kUsbdlTimeoutMask;
    uint32_t usbdlreg = t;
    if (en)
        usbdlreg |= kUsbdlBitEn;
    else
        usbdlreg &= ~kUsbdlBitEn;
    usbdlreg &= ~kUsbdlBrom;
    usbdlreg |= kUsbdlMagic; /* MT6582 magic */

    const uint32_t miscLock = *m_config.chipConfig.miscLock;
    const uint32_t rstCon = miscLock + 8;
    const uint32_t usbdlFlag = miscLock - 0x20;
    write32(miscLock, kMiscLockKeyMagic);
    write32(rstCon, 1);
    write32(miscLock, 0);
    write32(usbdlFlag, usbdlreg);
    return true;
}

/* `run_ext_cmd(0xC8 + cmd)`: asserts modelled as false. */
bool CMtkPreloader::runExtCmd(uint8_t cmd) {
    usbWrite(&kCmdCmdC8, 1);
    std::vector<uint8_t> r1 = usbRead(1);
    if (r1.size() != 1 || r1[0] != kCmdCmdC8)
        return false; /* AssertionError */
    usbWrite(&cmd, 1);
    std::vector<uint8_t> r2 = usbRead(1);
    if (r2.size() != 1 || r2[0] != cmd)
        return false;
    usbRead(1);
    usbRead(2);
    return true;
}

bool CMtkPreloader::jumpBl() {
    if (!echoByte(kCmdJumpBl))
        return false;
    std::optional<uint16_t> status = rword();
    if (!status || *status > 0xFF)
        return false;
    std::optional<uint16_t> status2 = rword();
    if (!status2 || *status2 > 0xFF)
        return false;
    return true;
}

/* `jump_to_partition(name)`: utf8[:64] zero-padded to 64, 0x71.
 * Python returns None on echo fail / status > 0xFF -> false. */
bool CMtkPreloader::jumpToPartition(const std::string &partitionName) {
    std::vector<uint8_t> name(partitionName.begin(), partitionName.end());
    if (name.size() > 64)
        name.resize(64);
    name.resize(64, 0x00);
    if (!echoByte(kCmdJumpToPartition))
        return false;
    usbWrite(name);
    std::optional<uint16_t> status2 = rword();
    if (!status2 || *status2 > 0xFF)
        return false;
    return true;
}

/* `send_partition_data(name, data)`: Python returns None; C++ reports the
 * echo+status gate (header-documented). 0x200-byte chunks. */
bool CMtkPreloader::sendPartitionData(const std::string &partitionName,
                                     const std::vector<uint8_t> &data) {
    const uint32_t checksum = calcXflashChecksum(data);
    std::vector<uint8_t> name(partitionName.begin(), partitionName.end());
    if (name.size() > 64)
        name.resize(64);
    name.resize(64, 0x00);

    if (!echoByte(kCmdSendPartitionData))
        return false;
    usbWrite(name);
    const std::vector<uint8_t> lenBytes = be32(static_cast<uint32_t>(data.size()));
    usbWrite(lenBytes);
    std::optional<uint16_t> status = rword();
    if (!status || *status > 0xFF)
        return false;

    uint32_t length = static_cast<uint32_t>(data.size());
    uint32_t pos = 0;
    while (length > 0) {
        const uint32_t dsize = std::min(length, 0x200u);
        if (!usbWrite(data.data() + pos, dsize))
            break;
        pos += dsize;
        length -= dsize;
    }
    usbWrite(be32(checksum));
    return true;
}

/* `setreg_disablewatchdogtimer(hwcode, hwver)`.
 * get_watchdog_addr None -> Python TypeError -> false.
 * 0x6261 branch: `read32(0xA0510000, 1) | 2` -- read32 returns an INT for
 * dwords==1; failed read ([]/None) -> TypeError -> value_or(0) | 2. */
bool CMtkPreloader::setregDisablewatchdogtimer(uint32_t hwcode, uint32_t hwver) {
    const std::optional<std::pair<uint32_t, uint32_t>> wdt = m_config.getWatchdogAddr();
    if (!wdt) {
        error("SetReg_DisableWatchDogTimer: no watchdog address");
        return false; /* TypeError model */
    }
    const uint32_t addr = wdt->first;
    const uint32_t value = wdt->second;

    bool res = false;
    if (hwcode == 0x2625u || hwcode == 0x2523u || hwcode == 0x7682u ||
        hwcode == 0x7686u || hwcode == 0x5932u) {
        write16(0xA2050000u, 0x2200);
        res = true;
    } else if (hwcode == 0x6261u) {
        if (hwver == 0xCA02u || hwver == 0xCB01u) {
            /* Disable watchdog / avoid CTIRQ assert / EMI remap */
            write16(0xA0030000u, 0x2200);
            write16(0x83070008u, 0xABCD);
            write16(0x83070010u, 0x0003);
            const std::optional<uint32_t> emi = read32Value(0xA0510000u);
            write32(0xA0510000u, emi.value_or(0) | 2u);
        } else {
            write16(0xA0030000u, 0x2200);
        }
        res = true;
    } else if (hwcode == 0x6575u || hwcode == 0x6577u) {
        /* Shared mt6577 watchdog IP: 16-bit I/O. */
        res = write16(addr, static_cast<uint16_t>(value));
    } else {
        res = write32(addr, value);
        if (res && hwcode == 0x6592u)
            res = write32(0x10000500u, 0x22000000u);
    }
    if (!res) {
        error("Received wrong SetReg_DisableWatchDogTimer response");
        return false;
    }
    return true;
}

/* `get_bromver` (0xFF) / `get_blver` (0xFE, res==0xFE -> isBrom).
 * Python returns -1 on write failure (a VALUE); unpack raises on empty
 * read -> nullopt. Both persist into config.bromVer / config.blVer. */
std::optional<int32_t> CMtkPreloader::getBromver() {
    const uint8_t cmd = kCmdGetVersion;
    if (!usbWrite(&cmd, 1))
        return -1;
    const std::vector<uint8_t> res = usbRead(1);
    if (res.empty())
        return std::nullopt; /* unpack raise */
    m_config.bromVer = static_cast<int32_t>(res[0]);
    return m_config.bromVer;
}

std::optional<int32_t> CMtkPreloader::getBlver() {
    const uint8_t cmd = kCmdGetBlVer;
    if (!usbWrite(&cmd, 1))
        return -1;
    const std::vector<uint8_t> res = usbRead(1);
    if (res.empty())
        return std::nullopt; /* unpack raise */
    if (res[0] == kCmdGetBlVer) {
        info("BROM mode detected.");
        m_config.isBrom = true;
    }
    m_config.blVer = static_cast<int32_t>(res[0]);
    return m_config.blVer;
}

/* `get_target_config(display)`.
 * Echo fail -> all-false dict -> TRUE (Python returns the dict).
 * rbyte(6) short / status > 0xFF -> raise -> false.
 * Quirk: swjtag (bit 0x8) is parsed but DROPPED from the returned dict. */
bool CMtkPreloader::getTargetConfig(SMtkBromTargetConfig &outCfg, bool display) {
    outCfg = SMtkBromTargetConfig{};
    if (!echoByte(kCmdGetTargetConfig)) {
        warning("CMD Get_Target_Config not supported.");
        return true; /* all-false dict */
    }
    const std::vector<uint8_t> raw = usbRead(6);
    if (raw.size() != 6)
        return false; /* unpack raise */

    const uint32_t targetConfig = rdBe32(raw.data());
    const uint16_t status = rdBe16(raw.data() + 4);
    outCfg.rawFlags = targetConfig;
    outCfg.sbc = (targetConfig & 0x1u) != 0;
    outCfg.sla = (targetConfig & 0x2u) != 0;
    outCfg.daa = (targetConfig & 0x4u) != 0;
    /* swjtag (0x8) intentionally dropped (Python dict quirk) */
    outCfg.epp = (targetConfig & 0x10u) != 0;
    outCfg.cert = (targetConfig & 0x20u) != 0;
    outCfg.memread = (targetConfig & 0x40u) != 0;
    outCfg.memwrite = (targetConfig & 0x80u) != 0;
    outCfg.cmdC8 = (targetConfig & 0x100u) != 0;

    if (display) {
        info("Target config:\t\t" + pyHex(targetConfig));
        info(std::string("\tSBC enabled:\t\t") + (outCfg.sbc ? "True" : "False"));
        info(std::string("\tSLA enabled:\t\t") + (outCfg.sla ? "True" : "False"));
        info(std::string("\tDAA enabled:\t\t") + (outCfg.daa ? "True" : "False"));
        info(std::string("\tSWJTAG enabled:\t\t") + ((targetConfig & 0x8u) ? "True" : "False"));
        info(std::string("\tEPP_PARAM at 0x600 after EMMC_BOOT/SDMMC_BOOT:\t") +
             (outCfg.epp ? "True" : "False"));
        info(std::string("\tRoot cert required:\t") + (outCfg.cert ? "True" : "False"));
        info(std::string("\tMem read auth:\t\t") + (outCfg.memread ? "True" : "False"));
        info(std::string("\tMem write auth:\t\t") + (outCfg.memwrite ? "True" : "False"));
        info(std::string("\tCmd 0xC8 blocked:\t") + (outCfg.cmdC8 ? "True" : "False"));
    }

    if (status > 0xFF)
        return false; /* raise Exception("Get Target Config Error") */
    return true;
}

/* `jump_da(addr)`: rdword None / resaddr mismatch -> Python NameError on
 * undefined `status` -> false. 100 ms sleep AFTER the status read. */
bool CMtkPreloader::jumpDa(uint32_t addr) {
    info("Jumping to " + pyHex(addr));
    if (!echoByte(kCmdJumpDa))
        return false;
    usbWrite(be32(addr));
    const std::optional<uint32_t> resaddr = rdword();
    if (!resaddr || *resaddr != addr)
        return false; /* NameError model */
    const std::optional<uint16_t> status = rword();
    if (!status)
        return false; /* raise model */
    mtkSleepMs(100); /* "Do NOT read status after sleep !" */
    if (*status == 0) {
        info("Jumping to " + pyHex(addr) + ": ok.");
        return true;
    }
    error("Jump_DA status error:" + mtkStatusText(*status));
    return false;
}

bool CMtkPreloader::jumpDa64(uint32_t addr) {
    if (!echoByte(kCmdJumpDa64))
        return false;
    usbWrite(be32(addr));
    const std::optional<uint32_t> resaddr = rdword();
    if (!resaddr || *resaddr != addr)
        return false;
    echoByte(0x01); /* for 64Bit, 0 for 32Bit */
    const std::optional<uint16_t> status = rword();
    if (!status)
        return false; /* raise model */
    if (*status == 0)
        return true;
    error("Jump_DA64 status error:" + mtkStatusText(*status));
    return false;
}

/* `uart1_log_enable`: Python passes the raw ENUM to echo (latent
 * TypeError, never exercised) -> byte echo deviation (header-documented). */
bool CMtkPreloader::uart1LogEnable() {
    if (!echoByte(kCmdUart1LogEn))
        return false;
    const std::optional<uint16_t> status = rword();
    if (!status)
        return false;
    if (*status == 0)
        return true;
    error("Uart1 log enable error:" + mtkStatusText(*status));
    return false;
}

bool CMtkPreloader::uart1SetBaud(uint32_t baudrate) {
    if (!echoByte(kCmdUart1SetBaudrate))
        return false;
    usbWrite(be32(baudrate));
    const std::optional<uint16_t> status = rword();
    if (!status)
        return false;
    if (*status == 0)
        return true;
    error("Uart1 set baudrate error:" + mtkStatusText(*status));
    return false;
}

/* ============================================================================
 * Device identification: meid / socid / hwcode / plcap / hw_sw_ver /
 * brom_register_access
 * ============================================================================ */

/* `get_meid` (0xFE/0xE1).
 * res==0xFE -> brom branch (isBrom=true ONLY on status 0); else
 * res[0] > 2 -> non-brom branch (isBrom=false on ALL paths). config.meid
 * is assigned even when status != 0. None -> nullopt. */
std::optional<std::vector<uint8_t>> CMtkPreloader::getMeid() {
    const uint8_t blVerCmd = kCmdGetBlVer;
    if (!usbWrite(&blVerCmd, 1))
        return std::nullopt; /* Python: skips to `return None` */
    const std::vector<uint8_t> res = usbRead(1);
    if (res.empty())
        return std::nullopt; /* int.from_bytes(b'') == 0 -> no branch */

    const bool bromBranch = (res[0] == kCmdGetBlVer);
    const bool nonBromBranch = (!bromBranch && static_cast<int>(res[0]) > 2);
    if (!bromBranch && !nonBromBranch)
        return std::nullopt; /* res in {0,1,2} -> None */

    if (nonBromBranch) {
        const uint8_t meIdCmd = kCmdGetMeId;
        usbWrite(&meIdCmd, 1);
        const std::vector<uint8_t> echoRes = usbRead(1);
        if (echoRes.size() == 1 && echoRes[0] == kCmdGetMeId) {
            const std::vector<uint8_t> lenBytes = usbRead(4);
            if (lenBytes.size() != 4)
                return std::nullopt; /* unpack raise */
            const uint32_t length = rdBe32(lenBytes.data());
            m_config.meid = usbRead(length);
            const std::vector<uint8_t> st = usbRead(2);
            if (st.size() != 2)
                return std::nullopt; /* unpack raise */
            const uint16_t status = rdLe16(st.data());
            m_config.isBrom = false;
            if (status == 0)
                return m_config.meid;
            error("Error on get_meid: " + mtkStatusText(status));
        }
        m_config.isBrom = false; /* executes on every non-brom path */
        return std::nullopt;
    }

    /* brom branch */
    const uint8_t meIdCmd = kCmdGetMeId;
    usbWrite(&meIdCmd, 1);
    const std::vector<uint8_t> echoRes = usbRead(1);
    if (echoRes.size() == 1 && echoRes[0] == kCmdGetMeId) {
        const std::vector<uint8_t> lenBytes = usbRead(4);
        if (lenBytes.size() != 4)
            return std::nullopt;
        const uint32_t length = rdBe32(lenBytes.data());
        m_config.meid = usbRead(length);
        const std::vector<uint8_t> st = usbRead(2);
        if (st.size() != 2)
            return std::nullopt;
        const uint16_t status = rdLe16(st.data());
        if (status == 0) {
            m_config.isBrom = true; /* quirk: brom branch sets isBrom here */
            return m_config.meid;
        }
        error("Error on get_meid: " + mtkStatusText(status));
    }
    return std::nullopt; /* inner echo fail / status != 0 -> None */
}

/* `get_socid` (0xFE/0xE7): same branches; the brom branch does NOT set
 * isBrom (quirk). Failure -> b"" (empty vector, NOT nullopt); raise sites
 * also collapse to the empty vector. */
std::vector<uint8_t> CMtkPreloader::getSocId() {
    const uint8_t blVerCmd = kCmdGetBlVer;
    if (!usbWrite(&blVerCmd, 1))
        return {};
    const std::vector<uint8_t> res = usbRead(1);
    if (res.empty())
        return {};

    const bool bromBranch = (res[0] == kCmdGetBlVer);
    const bool nonBromBranch = (!bromBranch && static_cast<int>(res[0]) > 2);
    if (!bromBranch && !nonBromBranch)
        return {};

    const uint8_t socIdCmd = kCmdGetSocId;
    usbWrite(&socIdCmd, 1);
    const std::vector<uint8_t> echoRes = usbRead(1);
    if (echoRes.size() == 1 && echoRes[0] == kCmdGetSocId) {
        const std::vector<uint8_t> lenBytes = usbRead(4);
        if (lenBytes.size() != 4)
            return {};
        const uint32_t length = rdBe32(lenBytes.data());
        m_config.socid = usbRead(length);
        const std::vector<uint8_t> st = usbRead(2);
        if (st.size() != 2)
            return {};
        const uint16_t status = rdLe16(st.data());
        if (!bromBranch)
            m_config.isBrom = false; /* non-brom branch only */
        if (status == 0)
            return m_config.socid.value_or(std::vector<uint8_t>{});
        error("Error on get_socid: " + mtkStatusText(status));
    } else if (!bromBranch) {
        m_config.isBrom = false;
    }
    return {};
}

/* `get_hwcode` (0xFD, 4) -> unpack(">HH"). */
std::optional<std::array<uint16_t, 2>> CMtkPreloader::getHwcode() {
    const std::vector<uint8_t> cmd = {kCmdGetHwCode};
    const std::optional<std::vector<uint8_t>> res = mtkCmd(cmd, 4);
    if (!res || res->size() != 4)
        return std::nullopt;
    return std::array<uint16_t, 2>{rdBe16(res->data()), rdBe16(res->data() + 2)};
}

/* `get_plcap` (0xFB, 8) -> unpack(">II") -> config.plcap. */
std::optional<std::array<uint32_t, 2>> CMtkPreloader::getPlcap() {
    const std::vector<uint8_t> cmd = {kCmdGetPlCap};
    const std::optional<std::vector<uint8_t>> res = mtkCmd(cmd, 8);
    if (!res || res->size() != 8)
        return std::nullopt;
    m_config.plcap = std::array<uint32_t, 2>{rdBe32(res->data()),
                                            rdBe32(res->data() + 4)};
    return m_config.plcap;
}

/* `get_hw_sw_ver` (0xFC, 8) -> unpack(">HHHH").
 * Python write-fail returns -1 (init keeps zeros); short read raises.
 * C++ collapses both to nullopt; init keeps zeros + warning. */
std::optional<std::array<uint16_t, 4>> CMtkPreloader::getHwSwVer() {
    const std::vector<uint8_t> cmd = {kCmdGetHwSwVer};
    const std::optional<std::vector<uint8_t>> res = mtkCmd(cmd, 8);
    if (!res || res->size() != 8)
        return std::nullopt;
    return std::array<uint16_t, 4>{rdBe16(res->data()),
                                   rdBe16(res->data() + 2),
                                   rdBe16(res->data() + 4),
                                   rdBe16(res->data() + 6)};
}

/* `brom_register_access(address, length, data, check_status, mode)`.
 * mode -1 -> data ? 1 : 0. LE u16 status; short status read keeps `bytes`
 * -> "Kamakiri2 failed :("; 0x1A1D -> "Kamakiri2 failed, cache issue :(".
 * Echo fails / raises -> false (Python returns None / RuntimeError). */
bool CMtkPreloader::bromRegisterAccess(uint32_t address, uint32_t length,
                                      const std::vector<uint8_t> *data,
                                      bool checkStatus, int mode,
                                      std::vector<uint8_t> *outData) {
    if (mode == -1)
        mode = data ? 1 : 0;

    if (!echoByte(kCmdBromRegisterAccess))
        return false;
    echoBe32(static_cast<uint32_t>(mode)); /* echo results ignored */
    echoBe32(address);
    echoBe32(length);

    const std::vector<uint8_t> st = usbRead(2);
    if (st.size() != 2) {
        error("Kamakiri2 failed :("); /* bytes status != 0 branch */
        return false;
    }
    const uint16_t status = rdLe16(st.data());
    if (status != 0) {
        if (status == kStatusKamakiri2Cache) {
            error("Kamakiri2 failed, cache issue :(");
        } else {
            error(mtkStatusText(status));
        }
        return false;
    }

    if (mode == 0 || mode == 2) {
        if (outData)
            *outData = usbRead(length);
    } else {
        if (!data)
            return false; /* None[:length] TypeError model */
        const size_t n = std::min(static_cast<size_t>(length), data->size());
        usbWrite(data->data(), n);
    }

    if (checkStatus) {
        const std::vector<uint8_t> st2 = usbRead(2);
        if (st2.size() != 2)
            return false; /* hex(bytes) TypeError model */
        const uint16_t status2 = rdLe16(st2.data());
        if (status2 != 0) {
            error(mtkStatusText(status2));
            return false;
        }
    }
    return true;
}

/* ============================================================================
 * DA transfer: upload_data / send_env_prepare / send_da / send_root_cert /
 * send_auth / handle_sla
 * ============================================================================ */

/* `upload_data(data, gen_chksum)`: chunks by EP_IN.wMaxPacketSize, b""
 * flush every pos % 0x2000, final flush + 120 ms unless hwcode == 0x2531.
 * Checksum mismatch is warning-only. rword(2) short read -> raise caught
 * by the Python try/except -> false. */
bool CMtkPreloader::uploadData(const std::vector<uint8_t> &data, uint32_t genChksum) {
    const size_t maxinsize = (std::max<size_t>)(m_transport.maxReadPacketSize(), 1u);
    size_t bytestowrite = data.size();
    size_t pos = 0;
    while (bytestowrite > 0) {
        const size_t sz = std::min(bytestowrite, maxinsize);
        usbWrite(data.data() + pos, sz); /* usbwrite return IGNORED (quirk) */
        bytestowrite -= sz;
        pos += sz;
        if (pos % 0x2000 == 0)
            usbWrite(nullptr, 0);
    }
    const bool hwcodeIs2531 = m_config.hwcode.has_value() && *m_config.hwcode == 0x2531u;
    if (!hwcodeIs2531) {
        usbWrite(nullptr, 0);
        mtkSleepMs(120);
    }

    const std::optional<std::pair<uint16_t, uint16_t>> res = rword2();
    if (!res) {
        error("upload_data resp error"); /* "No reply"/raise path */
        return false;
    }
    const uint16_t checksum = res->first;
    const uint16_t status = res->second;
    if (genChksum != checksum && checksum != 0)
        warning("Checksum of upload doesn't match !");
    if (status <= 0xFF)
        return true;
    error("upload_data failed with error: " + mtkStatusText(status));
    return false;
}

/* `send_env_prepare(address, size, dadata)`: 0xD9 + address/len/0x400A000/
 * 0x1000 echoes + upload, then the 5A/00/69 exchange whose tmp reads are
 * ALL discarded (kept for RX consumption). rword nullopt -> raise ->
 * false; rdword nullopt -> None (fine). */
bool CMtkPreloader::sendEnvPrepare(uint32_t address, uint32_t size,
                                  const std::vector<uint8_t> &dadata) {
    const SMtkPreparedData prep = prepareData(dadata, {}, size);
    if (!prep.ok)
        return false; /* struct.error raise model */

    if (!echoByte(kCmdSendEnvPrepare)) {
        error("Error on ENV cmd");
        return false;
    }
    if (!echoBe32(address)) {
        error("Error on ENV address");
        return false;
    }
    if (!echoBe32(static_cast<uint32_t>(prep.data.size()))) {
        error("Error on ENV size");
        return false;
    }
    if (!echoBe32(0x400A000u)) {
        error("Error on ENV Addr1");
        return false;
    }
    if (!echoBe32(0x1000u)) {
        error("Error on ENV Size1");
        return false;
    }
    const std::optional<uint16_t> status = rword();
    if (!status || *status != 0)
        return false;
    if (!uploadData(prep.data, prep.checksum))
        return false;

    const uint8_t k5A = 0x5AU, k00 = 0x00U, k69 = 0x69U;
    rdword(); /* tmp  -- discarded */
    if (!rword()) return false;          /* tmp2 */
    usbWrite(&k5A, 1);
    if (!rword()) return false;
    usbWrite(&k5A, 1);
    usbWrite(&k00, 1);
    if (!rword()) return false;
    usbWrite(&k5A, 1);
    if (!rword()) return false;
    usbWrite(&k5A, 1);
    usbWrite(&k69, 1);
    if (!rword()) return false;
    usbWrite(&k5A, 1);
    if (!rword()) return false;
    usbWrite(&k5A, 1);
    if (!rword()) return false;
    rdword(); /* tmp -- discarded */
    usbWrite(&k5A, 1);
    if (!rword()) return false;
    rdword(); /* tmp -- discarded */
    return true;
}

/* `send_da(address, size, sig_len, dadata)`.
 * Python slice quirk: sig_len == 0 -> dadata[:-0] is EMPTY (the whole
 * dadata becomes sigdata). 0x1D0D -> handleSla(isBrom) then status = 0. */
bool CMtkPreloader::sendDa(uint32_t address, uint32_t size, uint32_t sigLen,
                          const std::vector<uint8_t> &dadata) {
    std::vector<uint8_t> firstPart, lastPart;
    if (sigLen == 0) {
        firstPart.clear(); /* dadata[:-0] == b"" */
        lastPart = dadata; /* dadata[-0:] == whole */
    } else {
        const size_t n = std::min(static_cast<size_t>(sigLen), dadata.size());
        firstPart.assign(dadata.begin(), dadata.end() - n);
        lastPart.assign(dadata.end() - n, dadata.end());
    }
    const SMtkPreparedData prep = prepareData(firstPart, lastPart, size);
    if (!prep.ok)
        return false;

    if (!echoByte(kCmdSendDa)) {
        error("Error on DA_Send cmd");
        return false;
    }
    if (!echoBe32(address)) {
        error("Error on DA_Send address");
        return false;
    }
    if (!echoBe32(static_cast<uint32_t>(prep.data.size()))) {
        error("Error on DA_Send size");
        return false;
    }
    if (!echoBe32(sigLen)) {
        error("Error on DA_Send sig_len");
        return false;
    }

    const std::optional<uint16_t> statusOpt = rword();
    if (!statusOpt)
        return false;
    uint32_t status = *statusOpt;
    if (status == kStatusSlaError) { /* 0x1D0D */
        info("SLA required ...");
        if (!handleSla(m_config.isBrom)) {
            info("Bad sla challenge :(");
            return false;
        }
        status = 0;
    }
    if (status <= 0xFF) {
        if (!uploadData(prep.data, prep.checksum)) {
            error("Error on uploading da data");
            return false;
        }
        return true;
    }
    error("DA_Send status error:" + mtkStatusText(status));
    return false;
}

/* `send_root_cert(cert)`: prepare_data(b"", cert) then upload of the
 * ORIGINAL cert bytes (quirk -- identical bytes here since data == cert). */
bool CMtkPreloader::sendRootCert(const std::vector<uint8_t> &cert) {
    const SMtkPreparedData prep = prepareData({}, cert);
    if (!prep.ok)
        return false; /* struct.error raise model */
    if (!echoByte(kCmdSendCert))
        return false;
    if (!echoBe32(static_cast<uint32_t>(prep.data.size())))
        return false;
    const std::optional<uint16_t> status = rword();
    if (!status)
        return false;
    if (*status <= 0xFF) {
        if (!uploadData(cert, prep.checksum)) {
            error("Error on uploading certificate.");
            return false;
        }
        return true;
    }
    error("Send cert error:" + mtkStatusText(*status));
    return false;
}

/* `send_auth(auth)`: BE length echo, rlen check, EP_IN-sized chunks (IN
 * size for OUT -- quirk), b"" flush + 35 ms, crc read discarded, status
 * gate. 0x1D0C -> "No auth needed." -> false. */
bool CMtkPreloader::sendAuth(const std::vector<uint8_t> &auth) {
    const SMtkPreparedData prep = prepareData(auth, {}, auth.size());
    if (!prep.ok)
        return false;
    if (!echoByte(kCmdSendAuth))
        return false;

    const uint32_t length = static_cast<uint32_t>(prep.data.size());
    usbWrite(be32(length));
    const std::optional<uint32_t> rlen = rdword();
    if (!rlen || *rlen != length)
        return false;

    std::optional<uint16_t> status = rword();
    if (!status)
        return false;
    if (*status < 0xFF) { /* STRICT < quirk */
        const size_t maxoutsize = (std::max<size_t>)(m_transport.maxReadPacketSize(), 1u); /* EP_IN quirk */
        size_t bytestowrite = prep.data.size();
        size_t pos = 0;
        while (bytestowrite > 0) {
            const size_t sz = std::min(bytestowrite, maxoutsize);
            usbWrite(prep.data.data() + pos, sz); /* return ignored */
            bytestowrite -= sz;
            pos += sz;
        }
        usbWrite(nullptr, 0);
        mtkSleepMs(35);
        if (!rword())
            return false; /* crc (discarded) -- raise model */
        status = rword();
        if (!status)
            return false;
        if (*status <= 0xFF)
            return true;
    }
    if (*status == kStatusNoAuthNeeded)
        info("No auth needed.");
    else
        error("Send auth error:" + mtkStatusText(*status));
    return false;
}

/* `handle_sla(isbrom)`: iterates brom_sla_keys (36); 0x7017 -> true;
 * generate_brom_sla_challenge with the d=key.n / e=key.d ARGUMENT SWAP;
 * resplen echoed as LE u32; rlen None/mismatch -> next key; final
 * rdword None (< 0xFF TypeError) -> false. */
bool CMtkPreloader::handleSla(bool isBrom) {
    if (!isBrom)
        return true;

    for (const SMtkSlaKey &key : bromSlaKeys()) {
        if (!echoByte(kCmdSla))
            continue; /* echo fail -> next key (no else in Python) */

        std::optional<uint16_t> status = rword();
        if (!status)
            return false; /* raise model */
        if (*status == kStatusDaaSecurityError) /* 0x7017 */
            return true;
        if (*status > 0xFF) {
            error("Send auth error:" + mtkStatusText(*status));
            return false;
        }

        const std::optional<uint32_t> challengeLength = rdword();
        std::vector<uint8_t> challenge;
        if (challengeLength.has_value())
            challenge = usbRead(*challengeLength);
        else
            challenge = usbRead(512, 100, true); /* rbyte(None) -> endEarly */

        /* Python: generate_brom_sla_challenge(data=challenge, d=n, e=d)
         * -- the d=key.n / e=key.d argument swap lives here. */
        std::vector<uint8_t> response =
            generateBromSlaChallenge(key.n, key.d, challenge);
        const uint32_t resplen = static_cast<uint32_t>(response.size());
        usbWrite(le32(resplen));

        const std::optional<uint32_t> rlen = rdword();
        if (!rlen || *rlen != resplen)
            continue; /* None / mismatch -> next key */

        status = rword();
        if (!status)
            return false;
        if (*status > 0xFF) {
            error("Send sla challenge response len error:" + mtkStatusText(*status));
            return false;
        }
        usbWrite(response.data(), resplen); /* response[:resplen] == whole */

        const std::optional<uint32_t> finalStatus = rdword();
        if (!finalStatus)
            return false; /* None < 0xFF TypeError -> false */
        if (*finalStatus < 0xFF)
            return true;
        error("Send auth error:" + mtkStatusText(*finalStatus));
        /* else: continue -> next key */
    }
    return false;
}

/* `get_brom_log` (0xDD) / `get_brom_log_new` (0xDF + status==0).
 * rdword None -> rbyte(None) -> endEarly 512-byte read (quirk).
 * Empty vector on failure (Python b""). */
std::vector<uint8_t> CMtkPreloader::getBromLog() {
    if (!echoByte(kCmdBromDebuglog)) {
        error("Brom log cmd not supported.");
        return {};
    }
    const std::optional<uint32_t> length = rdword();
    if (length.has_value())
        return usbRead(*length);
    return usbRead(512, 100, true);
}

std::vector<uint8_t> CMtkPreloader::getBromLogNew() {
    if (!echoByte(kCmdGetBromLogNew))
        return {}; /* no error message in Python (quirk) */
    const std::optional<uint32_t> length = rdword();
    std::vector<uint8_t> logdata;
    if (length.has_value())
        logdata = usbRead(*length);
    else
        logdata = usbRead(512, 100, true);
    const std::optional<uint16_t> status = rword();
    if (!status)
        return {}; /* raise model -> b"" */
    if (*status == 0)
        return logdata;
    error("Brom log status error:" + mtkStatusText(*status));
    return {};
}

/* ============================================================================
 * dump_internal_flash
 * ============================================================================ */

/* Per-4-byte-group BE->LE swap with ZERO-EXTEND on partial tails
 * (`int.from_bytes(...,"big").to_bytes(4,"little")`) -> output size is
 * ceil(len/4)*4, not len. */
static std::vector<uint8_t> swapBeLeGroups(const std::vector<uint8_t> &flash) {
    std::vector<uint8_t> out;
    out.reserve(((flash.size() + 3) / 4) * 4);
    for (size_t p = 0; p < flash.size(); p += 4) {
        uint32_t v = 0;
        for (size_t i = 0; i < 4 && p + i < flash.size(); ++i)
            v = (v << 8) | flash[p + i];
        out.push_back(static_cast<uint8_t>(v & 0xFF));
        out.push_back(static_cast<uint8_t>((v >> 8) & 0xFF));
        out.push_back(static_cast<uint8_t>((v >> 16) & 0xFF));
        out.push_back(static_cast<uint8_t>((v >> 24) & 0xFF));
    }
    return out;
}

/* `dump_internal_flash(offset, length, step, filename, dump_flash)`.
 * Loop: read(direct) kEmpty -> Python [] -> rlen==0 break; kFail ->
 * len(None) TypeError -> except -> swap path + return. File write uses the
 * HARDCODED "internal_flash.bin" (filename param ignored -- quirk) and
 * returns b"". Progress bar omitted. */
std::vector<uint8_t> CMtkPreloader::dumpInternalFlash(uint32_t offset, uint32_t length,
                                                     uint32_t step,
                                                     const std::string &filename,
                                                     bool dumpFlash) {
    if (m_config.hwcode.has_value() && *m_config.hwcode == 0x6261u && dumpFlash) {
        const uint32_t emiRemap = 0xA0510000u;
        const std::optional<uint32_t> v = read32Value(emiRemap);
        write32(emiRemap, v.value_or(0) | 2u);
    }

    std::vector<uint8_t> flash;
    uint32_t pos = offset;
    int64_t bytestoread = static_cast<int64_t>(length);
    bool swapPath = false;

    while (bytestoread > 0) {
        std::vector<uint8_t> tmp;
        std::vector<uint32_t> tmpWords;
        const EReadState st =
            readCore(pos, step / 4u, 32, true, tmp, tmpWords);
        if (st == EReadState::kFail) { /* len(None)/raise -> except */
            swapPath = true;
            break;
        }
        if (st == EReadState::kEmpty || tmp.empty())
            break; /* rlen == 0 -> break */
        flash.insert(flash.end(), tmp.begin(), tmp.end());
        pos += static_cast<uint32_t>(tmp.size());
        bytestoread -= static_cast<int64_t>(tmp.size());
    }

    if (swapPath)
        return swapBeLeGroups(flash);

    if (!flash.empty() && !filename.empty()) {
        std::ofstream wf("internal_flash.bin", std::ios::binary);
        if (wf) {
            wf.write(reinterpret_cast<const char *>(flash.data()),
                     static_cast<std::streamsize>(flash.size()));
            info("Done reading internal flash to \"internal_flash.bin\"");
        }
    } else if (!flash.empty()) {
        return swapBeLeGroups(flash);
    }
    return std::vector<uint8_t>(); /* b"" */
}

/* ============================================================================
 * Preloader.init -- full identification flow
 * ============================================================================ */

/* Sequence: .state removal -> handshake retry loop (tries < 1000 x
 * handshake(100)) -> 0xFD double-echo quirk -> iot/regular hwcode/hwver
 * detection -> initHwcode -> display dump -> WDT disable -> target config
 * -> blver/bromver -> hw/sw ver -> meid/socid hwparam persistence ->
 * auth/cert upload -> MT6261/2503 PMU-GPIO-RTC block -> final SLA
 * challenge (XML damode only; result discarded -- Python quirk).
 *
 * Raise sites (get_target_config status, get_blver/get_bromver unpack)
 * model as init-false. getHwSwVer nullopt (-1/raise) keeps zeros +
 * warning (checkpoint deviation, documented in the header). */
bool CMtkPreloader::init(bool display, const std::string &directory) {
    if (!directory.empty())
        m_config.hwparamPath = directory;
    {
        const std::string hwParamPath = m_config.hwparamPath.value_or(".");
        std::error_code ec;
        std::filesystem::remove(std::filesystem::path(hwParamPath) / ".state", ec);
    }

    bool readsocid = m_config.readsocid;
    if (m_config.chipConfig.damode.has_value() &&
        *m_config.chipConfig.damode == EMtkDaMode::Xml)
        readsocid = true;
    const bool skipwdt = m_config.skipwdt;

    info("Status: Waiting for PreLoader VCOM, please reconnect mobile/iot device to brom mode");
    bool res = false;
    int tries = 0;
    while (!res && tries < 1000) {
        res = handshake(100);
        if (!res) {
            error("Status: Handshake failed, retrying...");
            m_transport.close();
            m_cdcConnected = false; /* Port.close() clears cdc.connected */
            ++tries;
        }
    }
    if (tries == 1000)
        return false;

    /* 0xFD double echo: `return False` sits INSIDE the outer if -- the
     * first failed echo fails init, the second is log-only. */
    if (!echoByte(kCmdGetHwCode)) {
        if (!echoByte(kCmdGetHwCode))
            error("Sync error. Please power off the device and retry.");
        return false;
    }

    std::optional<uint32_t> val;
    if (!m_config.iot)
        val = rdword();
    if (!val.has_value() || m_config.iot) {
        /* iot branch: read_a2 via 0xA2; [] -> hwcode REQUIRED (Python
         * init_hwcode([]) TypeError), hwver/hwSubCode untouched, swver
         * untouched on read32 failure (checkpoint deviations). */
        const std::optional<uint16_t> hwver = readA2(0x80000000u);
        const std::optional<uint16_t> hwcode = readA2(0x80000008u);
        const std::optional<uint16_t> hwsub = readA2(0x8000000Cu);
        if (hwver.has_value())
            m_config.hwver = *hwver;
        if (!hwcode.has_value())
            return false;
        m_config.hwcode = *hwcode;
        if (hwsub.has_value())
            m_config.hwSubCode = *hwsub;
        const std::optional<uint32_t> swv = read32Value(0xA01C0108u);
        if (swv.has_value())
            m_config.swver = (*swv & 0xFFFF0000u) >> 16;
        m_config.iot = true;
        info("Detected iot mode !");
    } else {
        m_config.hwcode = (*val >> 16) & 0xFFFFu;
        m_config.hwver = *val & 0xFFFFu;
        info("Detected regular mode !");
    }
    m_config.initHwcode(*m_config.hwcode);

    const std::string cpu = m_config.chipConfig.name;
    if (display) {
        info("\tCPU:\t\t\t" + cpu + "(" + m_config.chipConfig.description + ")");
        m_config.cpu = cpu;
        for (char &c : m_config.cpu)
            if (c == '/')
                c = '_';
        info("\tHW version:\t\t" + pyHex(m_config.hwver));
        info("\tWDT:\t\t\t" + pyHex(m_config.chipConfig.watchdog.value_or(0)));
        info("\tUart:\t\t\t" + pyHex(m_config.chipConfig.uart.value_or(0)));
        info("\tBrom payload addr:\t" + pyHex(m_config.chipConfig.bromPayloadAddr.value_or(0)));
        info("\tDA payload addr:\t" + pyHex(m_config.chipConfig.daPayloadAddr.value_or(0)));
        if (m_config.chipConfig.cqdmaBase.has_value())
            info("\tCQ_DMA addr:\t\t" + pyHex(*m_config.chipConfig.cqdmaBase));
        info("\tVar1:\t\t\t" + pyHex(m_config.chipConfig.var1.value_or(0)));
    }

    if (!skipwdt && !m_config.chipConfig.has64bit) {
        if (display)
            info("Disabling Watchdog...");
        setregDisablewatchdogtimer(*m_config.hwcode, m_config.hwver);
    }
    if (display)
        info("HW code:\t\t\t" + pyHex(*m_config.hwcode));

    SMtkBromTargetConfig tc;
    if (!getTargetConfig(tc, display))
        return false; /* raise Exception("Get Target Config Error") model */
    m_config.targetConfig = tc;
    info("Get Target info");
    if (!getBlver())
        return false;
    if (!getBromver())
        return false;

    std::optional<std::vector<uint8_t>> meid;
    if (m_config.chipConfig.iot)
        m_config.iot = true;
    if (m_config.hwcode.has_value() && *m_config.hwcode == 0x6261u)
        m_config.iot = true;

    if (!m_config.iot) {
        const std::optional<std::array<uint16_t, 4>> hwsw = getHwSwVer();
        m_config.hwSubCode = 0;
        m_config.hwver = 0;
        m_config.swver = 0;
        if (hwsw.has_value()) {
            m_config.hwSubCode = (*hwsw)[0];
            m_config.hwver = (*hwsw)[1];
            m_config.swver = (*hwsw)[2];
        } else {
            warning("get_hw_sw_ver failed; keeping hw subcode/hwver/swver zeros");
        }
    }
    if (display) {
        info("\tHW subcode:\t\t" + pyHex(m_config.hwSubCode.value_or(0)));
        info("\tHW Ver:\t\t\t" + pyHex(m_config.hwver));
        info("\tSW Ver:\t\t\t" + pyHex(m_config.swver));
    }

    if (!m_config.iot)
        meid = getMeid();

    /* HwParam(config, meid.hex(), hwparam_path): persistence runs through
     * the config hwParamSave hook (setHwcodeSetting/setMeidSetting). */
    if (meid.has_value()) {
        m_config.setHwcodeSetting(*m_config.hwcode);
        m_config.setMeidSetting(*meid);
        if (display)
            info("ME_ID:\t\t\t" + hexUpper(*meid));
        if (readsocid || m_config.chipConfig.socidAddr.has_value() ||
            m_config.chipConfig.has64bit) {
            std::vector<uint8_t> socid = getSocId();
            if (socid.size() >= 16)
                m_config.setSocIdSetting(socid);
            if (display && !socid.empty()) {
                info("SOC_ID:\t\t\t" + hexUpper(socid));
                if (m_config.hwParamSave)
                    m_config.hwParamSave("socid", hexLower(socid));
            }
        }
    }

    const bool daa = m_config.targetConfig.has_value() && m_config.targetConfig->daa;
    if (m_config.auth.has_value() && m_config.isBrom && daa) {
        std::error_code ec;
        if (std::filesystem::exists(*m_config.auth, ec))
            sendAuth(readFileBytes(*m_config.auth)); /* result discarded */
        else
            error("Couldn't find auth file " + *m_config.auth);
    } else if (m_config.isBrom && daa) {
        warning("Auth file is required. Use --auth option.");
    }
    if (m_config.cert.has_value() && m_config.isBrom && daa) {
        std::error_code ec;
        if (std::filesystem::exists(*m_config.cert, ec))
            sendRootCert(readFileBytes(*m_config.cert));
        else
            error("Couldn't find cert file " + *m_config.cert);
    }

    if (m_config.iot && m_config.hwcode.has_value() && *m_config.hwcode == 0x6261u) {
        const uint32_t kRtcBase = 0xA0710000u;
        const uint32_t kPmuBase = 0xA0700000u;
        const uint32_t kRguBase = 0xA0030000u;
        const uint32_t kGpioBase = 0xA0020000u;
        const bool sub8000 = m_config.hwSubCode.has_value() && *m_config.hwSubCode == 0x8000u;
        const bool sw35C0 = m_config.swver == 0x35C0u && sub8000;

        if (sw35C0) {
            info(m_config.hwver == 0xcb01u ? "MTK 6261DA detected :)"
                                           : "MTK 6261MA detected :)");
            write16(kRguBase, 0x2200);               /* disable system wdg */
            write16(kPmuBase + 0xA28u, 0x8000);      /* enter USB download */
            write16(kPmuBase + 0xA24u, 2);            /* disable battery wdg */
        } else if (sub8000) {
            if (m_config.swver == 0x3600u)
                info("MTK 2503 detected :)");
            else if (m_config.swver == 0x7640u)
                info("MTK 2503DV detected :)");
            /* Python read-addr quirk: 0xa0700a28 | 0x4000 == 0xA0704A28;
             * failed reads -> value_or(0) (checkpoint deviation). */
            const std::optional<uint32_t> pmu28 = read16Value((kPmuBase + 0xA28u) | 0x4000u);
            write16(kPmuBase + 0xA28u, static_cast<uint16_t>(pmu28.value_or(0)));
            const std::optional<uint32_t> pmu00 = read16Value(kPmuBase + 0xA00u);
            write16(kPmuBase + 0xA00u, static_cast<uint16_t>(pmu00.value_or(0) | 0x10u));
            write16(kRguBase, 0x2200); /* disable system wdg */
            write32(kGpioBase + 0x318u, 0x00002000u); /* SetLSRSTB */
            write32(kGpioBase + 0x14u, 0x00002000u);
            write32(kGpioBase + 0xC58u, 0x00700000u);
            write16(kRtcBase + 0x4Cu, 0x1A57); /* SetupRTC32K */
            write16(kRtcBase + 0x4Cu, 0x2B68);
            write16(kRtcBase + 0x4Cu, 0x042E);
            write16(kRtcBase + 0x10u, 0x0000); /* PowerKeysMatched */
            write16(kRtcBase + 0x8u, 0x0000);
            write16(kRtcBase + 0xCu, 0x0000);
            write16(kRtcBase + 0x74u, 0x0001);
            write16(kRtcBase + 0x50u, 0xA357);
            write16(kRtcBase + 0x54u, 0x67D2);
            write16(kRtcBase + 0x74u, 0x0001);
            write16(kRtcBase + 0x68u, 0x586A); /* RTC_V4::Unlock */
            write16(kRtcBase + 0x74u, 0x0001);
            write16(kRtcBase + 0x68u, 0x9136);
            write16(kRtcBase + 0x74u, 0x0001);
            write16(kRtcBase, 0x430E);
            write16(kRtcBase + 0x74u, 0x0001);
        }
    }

    if (m_config.targetConfig.has_value() && m_config.targetConfig->sla) {
        if (m_config.chipConfig.damode.has_value() &&
            *m_config.chipConfig.damode == EMtkDaMode::Xml)
            handleSla(m_config.isBrom); /* result discarded (quirk) */
    }
    return true;
}

} // namespace mtk
} // namespace qunlocking
