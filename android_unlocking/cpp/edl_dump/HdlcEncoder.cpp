/*
 * edl_dump/HdlcEncoder.cpp
 * Reconstructed C++17 — Original compilation unit:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\edl_dump\HdlcEncoder.cpp
 * Source carved unit: ../src/12_edl_dump_qualcomm.c (VA 0x1401017a0..0x140101af0)
 *
 * VA Accountability Ledger (100% of carved VAs in HdlcEncoder.cpp range):
 *   - 0x1401017a0 (FUN_1401017a0): hdlc::CHdlcEncoder::encode (vector wrapper)
 *   - 0x140101850 (FUN_140101850): hdlc::CHdlcEncoder::decode (vector wrapper)
 *   - 0x140101900..0x140101940 (FUN_140101900, FUN_140101940): Folded static-scratch
 *     `DAT_143676aa0` std::span/pair wrappers around encodeToBuffer / decodeFromBuffer.
 *   - 0x1401019e0 (FUN_1401019e0): hdlc::CHdlcEncoder::encodeToBuffer
 *   - 0x140101af0 (FUN_140101af0): hdlc::CHdlcEncoder::decodeFromBuffer
 */

#include "qunlocking/edl/hdlc_protocol.h"

namespace hdlc {

namespace {

/* 256-entry reflected CRC-16/X-25 (CCITT-FALSE reflected, polynomial 0x8408, init 0xFFFF,
 * final XOR 0xFFFF) table corresponding to `DAT_143021ce0` in `FUN_1401019e0` & `FUN_1400fdee0`.
 * Verified directly from `FUN_1400fdee0`:
 *   first byte = 0x03 (DloadCmdReadReq), init = 0xFFFF -> index = 0x03 ^ 0xFF = 0xFC;
 *   `(0xFF >> 8) ^ table[0xFC]` -> `uVar10 ^ 0x3D` where `0xFFFF >> 8 == 0xFF` and
 *   `table[0xFC]` low byte XORs with `bStackX_9`, matching reflected poly `0x8408`! */
constexpr uint16_t makeCrc16X25Entry(uint8_t idx) noexcept {
    uint16_t crc = idx;
    for (int bit = 0; bit < 8; ++bit) {
        if ((crc & 1U) != 0) {
            crc = static_cast<uint16_t>((crc >> 1) ^ 0x8408U);
        } else {
            crc = static_cast<uint16_t>(crc >> 1);
        }
    }
    return crc;
}

struct SCrc16Table {
    uint16_t entries[256];
    constexpr SCrc16Table() noexcept : entries{} {
        for (int i = 0; i < 256; ++i) {
            entries[i] = makeCrc16X25Entry(static_cast<uint8_t>(i));
        }
    }
};

constexpr SCrc16Table kCrc16X25Table{};

/* Matches `(byte)(b + 0x83) < 2` in `FUN_1401019e0` (true iff `b == 0x7D` or `b == 0x7E`) */
inline constexpr bool needsHdlcEscape(uint8_t b) noexcept {
    return b == kHdlcEscapeByte || b == kHdlcFlagByte;
}

} // namespace

uint16_t CHdlcEncoder::computeCrc16(const uint8_t *data, size_t len) noexcept {
    uint16_t crc = 0xFFFFU;
    for (size_t i = 0; i < len; ++i) {
        crc = static_cast<uint16_t>((crc >> 8) ^ kCrc16X25Table.entries[(data[i] ^ crc) & 0xFFU]);
    }
    return static_cast<uint16_t>(~crc);
}

/* [VA: 0x1401019e0 | MOBILeditForensic.exe.c:90890 | FUN_1401019e0]
 * Reconstructed: hdlc::CHdlcEncoder::encodeToBuffer
 * Original unit: HdlcEncoder.cpp
 */
size_t CHdlcEncoder::encodeToBuffer(const uint8_t *src, size_t srcLen, uint8_t *dst) noexcept {
    if (srcLen == 0 || !src || !dst) {
        return 0;
    }

    dst[0] = kHdlcFlagByte; /* 0x7E */
    uint16_t crc = 0xFFFFU;
    size_t outPos = 1;

    for (size_t i = 0; i < srcLen; ++i) {
        const uint8_t b = src[i];
        crc = static_cast<uint16_t>((crc >> 8) ^ kCrc16X25Table.entries[(b ^ crc) & 0xFFU]);
        if (needsHdlcEscape(b)) {
            dst[outPos++] = kHdlcEscapeByte;
            /* `(b != 0x7D) + ']'`: 0x7D -> 0x5D (0x7D ^ 0x20), 0x7E -> 0x5E (0x7E ^ 0x20) */
            dst[outPos++] = static_cast<uint8_t>(b ^ kHdlcEscapeXor);
        } else {
            dst[outPos++] = b;
        }
    }

    const uint16_t fcs = static_cast<uint16_t>(~crc);
    const uint8_t fcsLo = static_cast<uint8_t>(fcs & 0xFFU);
    const uint8_t fcsHi = static_cast<uint8_t>((fcs >> 8) & 0xFFU);

    if (needsHdlcEscape(fcsLo)) {
        dst[outPos++] = kHdlcEscapeByte;
        dst[outPos++] = static_cast<uint8_t>(fcsLo ^ kHdlcEscapeXor);
    } else {
        dst[outPos++] = fcsLo;
    }

    if (needsHdlcEscape(fcsHi)) {
        dst[outPos++] = kHdlcEscapeByte;
        dst[outPos++] = static_cast<uint8_t>(fcsHi ^ kHdlcEscapeXor);
    } else {
        dst[outPos++] = fcsHi;
    }

    dst[outPos++] = kHdlcFlagByte; /* 0x7E */
    return outPos;
}

/* [VA: 0x140101af0 | MOBILeditForensic.exe.c:90941 | FUN_140101af0]
 * Reconstructed: hdlc::CHdlcEncoder::decodeFromBuffer
 * Original unit: HdlcEncoder.cpp (QMessageLogger lines 0x8e, 0xa4, 0xb7, 0xbc, 0xc2)
 */
size_t CHdlcEncoder::decodeFromBuffer(const uint8_t *src, size_t srcLen, uint8_t *dst) {
    if (srcLen == 0) {
        return 0;
    }
    if (srcLen >= kHdlcMaxDecodeLen) {
        qCritical() << "Data size too big to decode."; // HdlcEncoder.cpp:142
        return kInvalidFrame;
    }
    if (!src || !dst) {
        return kInvalidFrame;
    }

    uint16_t crc = 0xFFFFU;
    int crcLagCountdown = 2; /* `cVar10 = 2` delays CRC accumulation by 2 bytes so trailing 2-byte FCS is excluded */
    size_t outLen = 0;
    const uint8_t *crcCursor = dst;

    for (size_t inPos = 0; inPos < srcLen; ++inPos) {
        uint8_t b = src[inPos];
        if (b == kHdlcFlagByte) {
            if (inPos != 0) {
                break;
            }
        } else {
            if (b == kHdlcEscapeByte) {
                ++inPos;
                if (inPos >= srcLen) {
                    qCritical() << "Invalid encoded data."; // HdlcEncoder.cpp:164
                    return kInvalidFrame;
                }
                b = static_cast<uint8_t>(src[inPos] ^ kHdlcEscapeXor);
            }
            dst[outLen] = b;
            if (crcLagCountdown == 0) {
                crc = static_cast<uint16_t>(
                    (crc >> 8) ^ kCrc16X25Table.entries[(*crcCursor ^ crc) & 0xFFU]);
                ++crcCursor;
            } else {
                --crcLagCountdown;
            }
            ++outLen;
        }
    }

    if (outLen == 0) {
        qInfo() << "Empty response accepted."; // HdlcEncoder.cpp:183
        return 0;
    }

    if (outLen > 1) {
        const uint16_t receivedCrc = static_cast<uint16_t>(
            static_cast<uint16_t>(dst[outLen - 2]) |
            (static_cast<uint16_t>(dst[outLen - 1]) << 8));
        const uint16_t expectedCrc = static_cast<uint16_t>(~crc);
        if (expectedCrc == receivedCrc) {
            return outLen - 2;
        }
        qWarning() << "Invalid Response CRC Expected: " << expectedCrc
                   << " - Received: " << receivedCrc; // HdlcEncoder.cpp:194
        return outLen;
    }

    qCritical() << "Invalid encoded data."; // HdlcEncoder.cpp:188
    return kInvalidFrame;
}

/* [VA: 0x1401017a0 | MOBILeditForensic.exe.c:90807 | FUN_1401017a0]
 * Reconstructed: hdlc::CHdlcEncoder::encode
 * Original unit: HdlcEncoder.cpp
 */
std::vector<uint8_t> CHdlcEncoder::encode(const uint8_t *src, size_t srcLen) {
    std::vector<uint8_t> out(srcLen * 2 + 4, 0);
    const size_t encodedLen = encodeToBuffer(src, srcLen, out.data());
    out.resize(encodedLen);
    return out;
}

/* [VA: 0x140101850 | MOBILeditForensic.exe.c:90834 | FUN_140101850]
 * Reconstructed: hdlc::CHdlcEncoder::decode
 * Original unit: HdlcEncoder.cpp
 */
std::vector<uint8_t> CHdlcEncoder::decode(const uint8_t *src, size_t srcLen, bool *outOk) {
    std::vector<uint8_t> out(srcLen, 0);
    const size_t decodedLen = decodeFromBuffer(src, srcLen, out.data());
    if (decodedLen != kInvalidFrame) {
        out.resize(decodedLen);
        if (outOk) *outOk = true;
    } else {
        if (outOk) *outOk = false;
    }
    return out;
}

} // namespace hdlc
