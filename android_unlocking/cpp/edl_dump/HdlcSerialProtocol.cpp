/*
 * edl_dump/HdlcSerialProtocol.cpp
 * Reconstructed C++17 — Original compilation unit:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\edl_dump\HdlcSerialProtocol.cpp
 * Source carved unit: ../src/12_edl_dump_qualcomm.c (VA 0x1401013a0..0x140101600)
 *
 * VA Accountability Ledger (100% of carved VAs in HdlcSerialProtocol.cpp range):
 *   - 0x1401013a0 (FUN_1401013a0): hdlc::CHdlcSerialProtocol::~CHdlcSerialProtocol
 *   - 0x140101410 (FUN_140101410): hdlc::CHdlcSerialProtocol::readHdlc
 *   - 0x140101600 (FUN_140101600): hdlc::CHdlcSerialProtocol::writeHdlc
 */

#include "qunlocking/edl/hdlc_protocol.h"

#include <chrono>
#include <thread>
#include <vector>

namespace hdlc {

CHdlcSerialProtocol::CHdlcSerialProtocol(serial::CSerialPort *port)
    : protocol::CProtocol(port) {}

/* [VA: 0x1401013a0 | MOBILeditForensic.exe.c:90644 | FUN_1401013a0]
 * Reconstructed: hdlc::CHdlcSerialProtocol::~CHdlcSerialProtocol (scalar deleting dtor)
 * Original unit: HdlcSerialProtocol.cpp
 */
CHdlcSerialProtocol::~CHdlcSerialProtocol() = default;

/* [VA: 0x140101410 | MOBILeditForensic.exe.c:90658 | FUN_140101410]
 * Reconstructed: hdlc::CHdlcSerialProtocol::readHdlc
 * Original unit: HdlcSerialProtocol.cpp (QMessageLogger lines 0x14, 0x1d)
 */
size_t CHdlcSerialProtocol::readHdlc(void *buf, size_t maxLen, uint8_t flags) {
    if (!m_port || !buf || maxLen == 0) {
        return 0;
    }

    size_t rawRead = m_port->read(buf, maxLen);
    if ((flags & HdlcFlagDecodeOnRead) == 0) {
        return rawRead;
    }

    while (rawRead != 0) {
        if ((flags & HdlcFlagQuietLog) == 0) {
            qDebug() << "Packed encoded read:\n"
                     << edl::formatPacketHexDump(buf, rawRead).c_str(); // HdlcSerialProtocol.cpp:20
        }

        auto *byteBuf = static_cast<uint8_t *>(buf);
        const size_t decodedLen = CHdlcEncoder::decodeFromBuffer(byteBuf, rawRead, byteBuf);
        if (decodedLen == CHdlcEncoder::kInvalidFrame) {
            return 0;
        }
        if (decodedLen > maxLen) {
            qCritical() << "HDLC decoded response is larger than provided read buffer"; // HdlcSerialProtocol.cpp:29
            return 0;
        }
        if (decodedLen != 0) {
            return decodedLen;
        }

        /* Empty HDLC delimiter frame (`0x7E 0x7E`): sleep 10ms (`local_58 = 10; FUN_1400f2f50`) and re-read */
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
        rawRead = m_port->read(buf, maxLen);
    }

    return 0;
}

/* [VA: 0x140101600 | MOBILeditForensic.exe.c:90745 | FUN_140101600]
 * Reconstructed: hdlc::CHdlcSerialProtocol::writeHdlc
 * Original unit: HdlcSerialProtocol.cpp (QMessageLogger line 0x35)
 */
bool CHdlcSerialProtocol::writeHdlc(const uint8_t *data, size_t len, uint8_t flags) {
    if (!m_port || !data) {
        return false;
    }

    if ((flags & HdlcFlagEncodeOnWrite) == 0) {
        return m_port->write(data, len) == len;
    }

    std::vector<uint8_t> encoded(len * 2 + 4, 0);
    const size_t encodedLen = CHdlcEncoder::encodeToBuffer(data, len, encoded.data());
    if (encodedLen == 0) {
        return false;
    }

    if ((flags & HdlcFlagQuietLog) == 0) {
        qDebug() << "Packed encoded write:\n"
                 << edl::formatPacketHexDump(encoded.data(), encodedLen).c_str(); // HdlcSerialProtocol.cpp:53
    }

    return m_port->write(encoded.data(), encodedLen) == encodedLen;
}

} // namespace hdlc
