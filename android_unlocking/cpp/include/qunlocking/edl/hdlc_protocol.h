/*
 * include/qunlocking/edl/hdlc_protocol.h
 * Reconstructed Qualcomm HDLC CRC-16/X-25 (`0x8408` reflected, init `0xFFFF`, final `~crc`)
 * byte-stuffing encoder/decoder (`0x7E` flag, `0x7D` escape XOR `0x20`) and
 * `hdlc::CHdlcSerialProtocol` base transport for Streaming DLOAD.
 *
 * Original units:
 *   - qme\src\edl_dump\HdlcEncoder.cpp        (0x1401017a0..0x140101cb0)
 *   - qme\src\edl_dump\HdlcSerialProtocol.cpp (0x1401013a0..0x140101600)
 */
#ifndef MOBILEDIT_QUNLOCKING_EDL_HDLC_PROTOCOL_H
#define MOBILEDIT_QUNLOCKING_EDL_HDLC_PROTOCOL_H

#include <cstddef>
#include <cstdint>
#include <vector>
#include "edl_protocol.h"

namespace hdlc {

inline constexpr uint8_t  kHdlcFlagByte     = 0x7E;
inline constexpr uint8_t  kHdlcEscapeByte   = 0x7D;
inline constexpr uint8_t  kHdlcEscapeXor    = 0x20;
inline constexpr size_t   kHdlcMaxDecodeLen = 0x808; /* 2056 bytes (`param_2 < 0x808` in FUN_140101af0) */

enum EHdlcIoFlags : uint8_t {
    HdlcFlagDecodeOnRead  = 0x01, /* `param_4 & 1` in FUN_140101410 */
    HdlcFlagEncodeOnWrite = 0x02, /* `param_4 & 2` in FUN_140101600 */
    HdlcFlagQuietLog      = 0x04  /* `param_4 & 4` suppresses debug hex dump */
};

/* ============================================================================
 * CHdlcEncoder — Qualcomm HDLC framing + CRC-16/X-25 (poly 0x8408 reflected)
 * ============================================================================ */
class CHdlcEncoder {
public:
    static constexpr size_t kInvalidFrame = static_cast<size_t>(-1);

    /* Computes reflected CRC-16/X-25 (init 0xFFFF, poly 0x8408, final ~crc) */
    static uint16_t computeCrc16(const uint8_t *data, size_t len) noexcept;

    /* [VA: 0x1401019e0] Encodes `src[0..srcLen)` with leading 0x7E, byte-stuffed payload +
     * byte-stuffed 16-bit LE FCS (~crc), and trailing 0x7E into `dst`.
     * Caller must provide `srcLen * 2 + 4` bytes in `dst`. Returns encoded length (0 if srcLen == 0). */
    static size_t encodeToBuffer(const uint8_t *src, size_t srcLen, uint8_t *dst) noexcept;

    /* [VA: 0x140101af0] Decodes HDLC frame `src[0..srcLen)` into `dst` (supports in-place `src == dst`).
     * Returns payload length (excluding 2-byte CRC), `0` for empty frame, or `kInvalidFrame` on error.
     * Note: Exact binary behavior on CRC mismatch returns `decodedWithCrcLen` (`uVar5`) after logging warning! */
    static size_t decodeFromBuffer(const uint8_t *src, size_t srcLen, uint8_t *dst);

    /* [VA: 0x1401017a0] Vector convenience wrapper around `encodeToBuffer` */
    static std::vector<uint8_t> encode(const uint8_t *src, size_t srcLen);

    /* [VA: 0x140101850] Vector convenience wrapper around `decodeFromBuffer` */
    static std::vector<uint8_t> decode(const uint8_t *src, size_t srcLen, bool *outOk = nullptr);
};

/* ============================================================================
 * CHdlcSerialProtocol — Intermediate base between `protocol::CProtocol` and
 * `streaming_dload::CStreamingDload` providing HDLC-framed serial read/write.
 * ============================================================================ */
class CHdlcSerialProtocol : public protocol::CProtocol {
public:
    explicit CHdlcSerialProtocol(serial::CSerialPort *port = nullptr);
    ~CHdlcSerialProtocol() override; /* FUN_1401013a0 */

    /* [VA: 0x140101410] Reads from serial port and optionally HDLC-decodes in-place (`flags & 1`) */
    size_t readHdlc(void *buf, size_t maxLen, uint8_t flags = HdlcFlagDecodeOnRead);

    /* [VA: 0x140101600] Optionally HDLC-encodes (`flags & 2`) and writes to serial port */
    bool writeHdlc(const uint8_t *data, size_t len, uint8_t flags = HdlcFlagEncodeOnWrite);
};

} // namespace hdlc

#endif /* MOBILEDIT_QUNLOCKING_EDL_HDLC_PROTOCOL_H */
