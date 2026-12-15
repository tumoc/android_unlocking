/*
 * edl_dump/StreamingDloadProtocol.cpp
 * Reconstructed Qualcomm Streaming DLOAD protocol over HDLC (`"QCOM fast download protocol host"`,
 * Hello `0x01`/`0x02`, Read `0x03`/`0x04`, Nop `0x09`/`0x0A`, Reset `0x0B`/`0x0C`,
 * Error `0x0D`, Log `0x0E`, Close `0x15`/`0x16`, SecurityMode `0x17`/`0x18`,
 * OpenMultiImage `0x1B` mode `0x21` / `0x1C`).
 *
 * Original unit: c:\Build\Temporary\ExpressRelease2601\qme\src\edl_dump\StreamingDloadProtocol.cpp
 * Carved VA coverage ledger (100% of 0x1400fd3d0..0x1400ffa30 accounted for):
 *   Domain functions reconstructed below:
 *     - 0x1400fd3d0 (FUN_1400fd3d0) : streaming_dload::CStreamingDload::CStreamingDload
 *     - 0x1400fd500 (FUN_1400fd500) : streaming_dload::SStreamingDloadHelloConfig::SStreamingDloadHelloConfig
 *     - 0x1400fd580 (FUN_1400fd580) : streaming_dload::CStreamingDload scalar deleting dtor
 *     - 0x1400fd640 (FUN_1400fd640) : streaming_dload::CStreamingDload::~CStreamingDload
 *     - 0x1400fd6e0 (FUN_1400fd6e0) : streaming_dload::CStreamingDload::connectProtocol (vft[2])
 *     - 0x1400fd7d0 (FUN_1400fd7d0) : streaming_dload::CStreamingDload::probeMode (vft[1], NOP 0x09/0x0A)
 *     - 0x1400fdac0 (FUN_1400fdac0) : streaming_dload::CStreamingDload::uploadProgrammer (vft[3])
 *     - 0x1400fdb20 (FUN_1400fdb20) : streaming_dload::CStreamingDload::resetDevice (vft[4])
 *     - 0x1400fdde0 (FUN_1400fdde0) : streaming_dload::CStreamingDload::getSectorSize (vft[5])
 *     - 0x1400fdee0 (FUN_1400fdee0) : streaming_dload::CStreamingDload::readSectors (vft[6])
 *     - 0x1400fe450 (FUN_1400fe450) : streaming_dload::CStreamingDload::sendHelloHandshake
 *     - 0x1400fe9e0 (FUN_1400fe9e0) : streaming_dload::CStreamingDload::sendOpenMultiImage
 *     - 0x1400fecb0 (FUN_1400fecb0) : streaming_dload::CStreamingDload::closeMultiImageIfOpen
 *     - 0x1400fef80 (FUN_1400fef80) : streaming_dload::CStreamingDload::sendSecurityMode
 *     - 0x1400ff240 (FUN_1400ff240) : streaming_dload::CStreamingDload::validateResponse
 *   Folded MSVC STL / CRT boilerplate helpers (RAII std::vector / std::string / memcpy_s):
 *     - 0x1400ff660..0x1400ff7d0    : std::allocator<uint8_t>::allocate / aligned operator new thunks
 *     - 0x1400ff7e0                 : std::char_traits<char>::copy
 *     - 0x1400ff800..0x1400ff910    : std::string::_Construct<1, const char*>
 *     - 0x1400ffa30                 : memcpy_s CRT wrapper
 */

#include "qunlocking/edl/streaming_dload.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <string>

namespace streaming_dload {

/* [VA: 0x1400fd500 | MOBILeditForensic.exe.c:87972 | FUN_1400fd500] */
SStreamingDloadHelloConfig::SStreamingDloadHelloConfig() noexcept
{
    static constexpr char kHostMagic[32] = {
        'Q','C','O','M',' ','f','a','s',
        't',' ','d','o','w','n','l','o',
        'a','d',' ','p','r','o','t','o',
        'c','o','l',' ','h','o','s','t'
    };
    std::memcpy(magic, kHostMagic, sizeof(magic));
    std::memset(padText, 0, sizeof(padText));
    maxVersion        = 0x05;
    compatibleVersion = 0x02; /* 0x0205 LE word at +0x100 */
}

/* [VA: 0x1400fd3d0 | MOBILeditForensic.exe.c:87932 | FUN_1400fd3d0] */
CStreamingDload::CStreamingDload(serial::CSerialPort *port)
    : hdlc::CHdlcSerialProtocol(port),
      m_helloCfg(),
      m_helloNegotiated(false),
      m_openMultiMode(0),
      m_maxBlockSize(0x400),
      m_featureBits(0),
      m_ioBuffer(kStreamingDloadBufferSize, 0)
{
    std::memset(m_memoryName, 0, sizeof(m_memoryName));
    std::memcpy(m_memoryName, "emmc", 4);
}

/* [VA: 0x1400fd580 | MOBILeditForensic.exe.c:87987 | FUN_1400fd580]
 * [VA: 0x1400fd640 | MOBILeditForensic.exe.c:88020 | FUN_1400fd640] */
CStreamingDload::~CStreamingDload()
{
    closeMultiImageIfOpen();
}

/* [VA: 0x1400fd6e0 | MOBILeditForensic.exe.c:88050 | FUN_1400fd6e0] */
bool CStreamingDload::connectProtocol()
{
    if (m_port) {
        m_port->purge();
    }

    if (!sendHelloHandshake()) {
        return false;
    }

    if ((m_featureBits & kDloadFeatureUncompressed) == 0) {
        qCritical() << "Compressed download not supported.";
        return false;
    }

    if ((m_featureBits & kDloadFeatureMultiImage) == 0) {
        qCritical() << "Legacy open mode not supported.";
        return false;
    }

    if (!sendSecurityMode()) {
        return false;
    }

    return sendOpenMultiImage();
}

/* [VA: 0x1400fd7d0 | MOBILeditForensic.exe.c:88094 | FUN_1400fd7d0] */
bool CStreamingDload::probeMode()
{
    uint8_t nopReq[5] = {};
    nopReq[0] = DloadCmdNopReq; /* 0x09 */
    const int32_t identifier = std::rand();
    std::memcpy(nopReq + 1, &identifier, sizeof(identifier));

    qDebug() << "Packet write:\n" << edl::formatPacketHexDump(nopReq, sizeof(nopReq)).c_str();

    if (!writeHdlc(nopReq, sizeof(nopReq), hdlc::HdlcFlagEncodeOnWrite)) {
        qCritical() << "Failed to write nop request.";
        return false;
    }

    const size_t respLen = readHdlc(m_ioBuffer.data(), m_ioBuffer.size(), hdlc::HdlcFlagDecodeOnRead);
    qDebug() << "Packet read:\n"
             << edl::formatPacketHexDump(m_ioBuffer.data(),
                                         respLen <= m_ioBuffer.size() ? respLen : 0).c_str();

    if (respLen == hdlc::CHdlcEncoder::kInvalidFrame ||
        !validateResponse(DloadCmdNopResp, m_ioBuffer.data(), respLen)) {
        qCritical() << "Invalid nop request response.";
        return false;
    }

    int32_t echoedId = 0;
    if (respLen >= 5) {
        std::memcpy(&echoedId, m_ioBuffer.data() + 1, sizeof(echoedId));
    }
    if (respLen < 5 || echoedId != identifier) {
        qCritical() << "Received NOP response but identifier did not match.";
        return false;
    }

    return true;
}

/* [VA: 0x1400fdac0 | MOBILeditForensic.exe.c:88211 | FUN_1400fdac0] */
bool CStreamingDload::uploadProgrammer(edl::IProgrammerStream * /*prog*/)
{
    qCritical() << "Not implemented.";
    return false;
}

/* [VA: 0x1400fdb20 | MOBILeditForensic.exe.c:88232 | FUN_1400fdb20] */
bool CStreamingDload::resetDevice()
{
    closeMultiImageIfOpen();

    const uint8_t resetReq = DloadCmdResetReq; /* 0x0B */
    qDebug() << "Packet write:\n" << edl::formatPacketHexDump(&resetReq, 1).c_str();

    if (!writeHdlc(&resetReq, 1, hdlc::HdlcFlagEncodeOnWrite)) {
        qCritical() << "Failed to write reset request.";
        return false;
    }

    const size_t respLen = readHdlc(m_ioBuffer.data(), m_ioBuffer.size(), hdlc::HdlcFlagDecodeOnRead);
    qDebug() << "Packet read:\n"
             << edl::formatPacketHexDump(m_ioBuffer.data(),
                                         respLen <= m_ioBuffer.size() ? respLen : 0).c_str();

    if (respLen == hdlc::CHdlcEncoder::kInvalidFrame ||
        !validateResponse(DloadCmdResetResp, m_ioBuffer.data(), respLen)) {
        qCritical() << "Invalid reset request response.";
        return false;
    }

    return true;
}

/* [VA: 0x1400fdde0 | MOBILeditForensic.exe.c:88337 | FUN_1400fdde0] */
uint32_t CStreamingDload::getSectorSize() const
{
    if (_stricmp(m_memoryName, "ufs") == 0) {
        qInfo() << "Streaming dload protocol with ufs memory!";
        return 0x1000U;
    }
    if (_stricmp(m_memoryName, "emmc") != 0) {
        qCritical() << "Unknown memory name: " << m_memoryName;
    }
    return 0x200U;
}

/* [VA: 0x1400fdee0 | MOBILeditForensic.exe.c:88379 | FUN_1400fdee0] */
int64_t CStreamingDload::readSectors(const uint8_t *cancelFlag,
                                     edl::IOutputByteSink *sink,
                                     int64_t startSector,
                                     int64_t numSectors,
                                     uint8_t /*physicalPartition*/)
{
    if (m_port) {
        m_port->purge();
    }

    const uint32_t sectorSize = getSectorSize();
    if (sectorSize == 0 || numSectors < 0) {
        return 0;
    }

    uint64_t remainingBytes = static_cast<uint64_t>(sectorSize) * static_cast<uint64_t>(numSectors);
    uint16_t maxChunk = static_cast<uint16_t>(m_ioBuffer.size());
    if (m_helloNegotiated && m_maxBlockSize != 0 && m_maxBlockSize < maxChunk) {
        maxChunk = static_cast<uint16_t>(m_maxBlockSize);
    } else if (maxChunk > 0x400U) {
        maxChunk = 0x400U;
    }

    uint32_t currentSector = static_cast<uint32_t>(startSector);
    m_progressBytes = 0;

    uint8_t encodedFrame[32] = {};

    while (remainingBytes > 0) {
        if (cancelFlag && *cancelFlag != 0) {
            qInfo() << "User canceled download.";
            break;
        }

        const uint16_t reqLen = static_cast<uint16_t>(
            remainingBytes > maxChunk ? maxChunk : remainingBytes);

        /* 7-byte Streaming DLOAD Read packet: [0]=0x03, [1..4]=sector LE, [5..6]=length LE */
        uint8_t readReq[7];
        readReq[0] = DloadCmdReadReq;
        readReq[1] = static_cast<uint8_t>(currentSector & 0xFFU);
        readReq[2] = static_cast<uint8_t>((currentSector >> 8) & 0xFFU);
        readReq[3] = static_cast<uint8_t>((currentSector >> 16) & 0xFFU);
        readReq[4] = static_cast<uint8_t>((currentSector >> 24) & 0xFFU);
        readReq[5] = static_cast<uint8_t>(reqLen & 0xFFU);
        readReq[6] = static_cast<uint8_t>((reqLen >> 8) & 0xFFU);

        const size_t encodedLen = hdlc::CHdlcEncoder::encodeToBuffer(
            readReq, sizeof(readReq), encodedFrame);

        if (encodedLen == 0 || !m_port ||
            m_port->write(encodedFrame, encodedLen) != encodedLen) {
            qCritical() << "Failed to send read packet.";
            return 0;
        }

        const size_t respLen = readHdlc(
            m_ioBuffer.data(),
            m_ioBuffer.size(),
            static_cast<uint8_t>(hdlc::HdlcFlagDecodeOnRead | hdlc::HdlcFlagQuietLog));

        if (respLen == hdlc::CHdlcEncoder::kInvalidFrame ||
            !validateResponse(DloadCmdReadResp, m_ioBuffer.data(), respLen)) {
            qCritical() << "Invalid read data response.";
            return 0;
        }

        uint32_t respSector = 0;
        if (respLen >= 5) {
            std::memcpy(&respSector, m_ioBuffer.data() + 1, sizeof(respSector));
        }
        if (respLen < 5 || respSector != currentSector) {
            qCritical() << "Packet address and response address differ";
            return 0;
        }

        const size_t payloadBytes = respLen - 5;
        if (!sink || !sink->writeBytes(m_ioBuffer.data() + 5, payloadBytes)) {
            qCritical() << "Failed to store bytes.";
            return 0;
        }

        currentSector += static_cast<uint32_t>(payloadBytes / sectorSize);
        m_progressBytes += reqLen;
        remainingBytes  -= reqLen;
    }

    qDebug() << "Raw read finished; progress: " << m_progressBytes << " bytes: " << remainingBytes;
    return static_cast<int64_t>(m_progressBytes);
}

/* [VA: 0x1400fe450 | MOBILeditForensic.exe.c:88617 | FUN_1400fe450] */
bool CStreamingDload::sendHelloHandshake()
{
    /* 36-byte (0x24) Hello request:
     *   [0]      = 0x01 (DloadCmdHelloReq)
     *   [1..32]  = "QCOM fast download protocol host"
     *   [33]     = maxVersion (5)
     *   [34]     = compatibleVersion (2)
     *   [35]     = featureBits (0x1F)
     */
    uint8_t helloReq[0x24] = {};
    helloReq[0] = DloadCmdHelloReq;
    std::memcpy(helloReq + 1, m_helloCfg.magic, 32);
    helloReq[33] = m_helloCfg.maxVersion;
    helloReq[34] = m_helloCfg.compatibleVersion;
    helloReq[35] = 0x1FU;

    qDebug() << "Packet write:\n" << edl::formatPacketHexDump(helloReq, sizeof(helloReq)).c_str();

    if (!writeHdlc(helloReq, sizeof(helloReq), hdlc::HdlcFlagEncodeOnWrite)) {
        qCritical() << "Failed to write hello request.";
        return false;
    }

    const size_t respLen = readHdlc(m_ioBuffer.data(), m_ioBuffer.size(), hdlc::HdlcFlagDecodeOnRead);
    qDebug() << "Packet read:\n"
             << edl::formatPacketHexDump(m_ioBuffer.data(),
                                         respLen <= m_ioBuffer.size() ? respLen : 0).c_str();

    if (respLen == hdlc::CHdlcEncoder::kInvalidFrame ||
        !validateResponse(DloadCmdHelloResp, m_ioBuffer.data(), respLen)) {
        /* Exact binary diagnostic string at StreamingDloadProtocol.cpp:211 (0xd3) */
        qCritical() << "Invalid nop request response";
        return false;
    }

    if (respLen < 0x2CU) {
        qCritical() << "Flash id overflow.";
        return false;
    }

    const uint8_t *buf = m_ioBuffer.data();
    uint32_t negotiatedMaxBlockSize = 0;
    std::memcpy(&negotiatedMaxBlockSize, buf + 0x23, sizeof(negotiatedMaxBlockSize));
    const size_t flashIdLen = buf[0x2B];

    if (respLen < flashIdLen + 0x2CU || flashIdLen > 0x20U) {
        qCritical() << "Flash id overflow.";
        return false;
    }

    if (respLen < flashIdLen + 0x2EU) {
        qCritical() << "Window Size overflow";
        return false;
    }

    const size_t sectorsTableOffset = flashIdLen + 0x30U;
    if (respLen < sectorsTableOffset) {
        qCritical() << "Number of sectors overflow";
        return false;
    }

    uint16_t numSectors = 0;
    std::memcpy(&numSectors, buf + flashIdLen + 0x2EU, sizeof(numSectors));

    const size_t featureByteOffset = sectorsTableOffset + static_cast<size_t>(numSectors) * 4U;
    if (featureByteOffset > respLen || featureByteOffset >= m_ioBuffer.size()) {
        qCritical() << "Sectors overflow";
        return false;
    }

    m_featureBits     = (featureByteOffset < respLen) ? buf[featureByteOffset] : 0;
    m_helloNegotiated = true;
    m_maxBlockSize    = negotiatedMaxBlockSize;
    return true;
}

/* [VA: 0x1400fe9e0 | MOBILeditForensic.exe.c:88850 | FUN_1400fe9e0] */
bool CStreamingDload::sendOpenMultiImage()
{
    const uint8_t openMultiReq[2] = { DloadCmdOpenMultiReq, kDloadMultiImageEmmcUser }; /* {0x1B, 0x21} */
    qDebug() << "Packet write:\n" << edl::formatPacketHexDump(openMultiReq, sizeof(openMultiReq)).c_str();

    if (!writeHdlc(openMultiReq, sizeof(openMultiReq), hdlc::HdlcFlagEncodeOnWrite)) {
        qCritical() << "Failed to write multi mode request.";
        return false;
    }

    const size_t respLen = readHdlc(m_ioBuffer.data(), m_ioBuffer.size(), hdlc::HdlcFlagDecodeOnRead);
    qDebug() << "Packet read:\n"
             << edl::formatPacketHexDump(m_ioBuffer.data(),
                                         respLen <= m_ioBuffer.size() ? respLen : 0).c_str();

    if (respLen == hdlc::CHdlcEncoder::kInvalidFrame ||
        !validateResponse(DloadCmdOpenMultiResp, m_ioBuffer.data(), respLen)) {
        qCritical() << "Invalid multi mode request response";
        return false;
    }

    m_openMultiMode = kDloadMultiImageEmmcUser;
    return true;
}

/* [VA: 0x1400fecb0 | MOBILeditForensic.exe.c:88956 | FUN_1400fecb0] */
void CStreamingDload::closeMultiImageIfOpen()
{
    if (m_openMultiMode == 0) {
        return;
    }

    const uint8_t closeReq = DloadCmdCloseReq; /* 0x15 */
    qDebug() << "Packet write:\n" << edl::formatPacketHexDump(&closeReq, 1).c_str();

    if (!writeHdlc(&closeReq, 1, hdlc::HdlcFlagEncodeOnWrite)) {
        qCritical() << "Failed to write close request.";
        return;
    }

    const size_t respLen = readHdlc(m_ioBuffer.data(), m_ioBuffer.size(), hdlc::HdlcFlagDecodeOnRead);
    qDebug() << "Packet read:\n"
             << edl::formatPacketHexDump(m_ioBuffer.data(),
                                         respLen <= m_ioBuffer.size() ? respLen : 0).c_str();

    if (respLen != hdlc::CHdlcEncoder::kInvalidFrame &&
        validateResponse(DloadCmdCloseResp, m_ioBuffer.data(), respLen)) {
        m_openMultiMode = 0;
        return;
    }

    qCritical() << "Invalid close request response";
}

/* [VA: 0x1400fef80 | MOBILeditForensic.exe.c:89064 | FUN_1400fef80] */
bool CStreamingDload::sendSecurityMode()
{
    const uint8_t secReq[2] = { DloadCmdSecurityModeReq, 0x00 }; /* {0x17, 0x00} */
    qDebug() << "Packet write:\n" << edl::formatPacketHexDump(secReq, sizeof(secReq)).c_str();

    if (!writeHdlc(secReq, sizeof(secReq), hdlc::HdlcFlagEncodeOnWrite)) {
        qCritical() << "Failed to write security mode request.";
        return false;
    }

    const size_t respLen = readHdlc(m_ioBuffer.data(), m_ioBuffer.size(), hdlc::HdlcFlagDecodeOnRead);
    qDebug() << "Packet read:\n"
             << edl::formatPacketHexDump(m_ioBuffer.data(),
                                         respLen <= m_ioBuffer.size() ? respLen : 0).c_str();

    if (respLen == hdlc::CHdlcEncoder::kInvalidFrame ||
        !validateResponse(DloadCmdSecurityModeResp, m_ioBuffer.data(), respLen)) {
        qCritical() << "Invalid security mode request response";
        return false;
    }

    return true;
}

/* [VA: 0x1400ff240 | MOBILeditForensic.exe.c:89171 | FUN_1400ff240] */
bool CStreamingDload::validateResponse(uint8_t expectedCmd,
                                       const uint8_t *data,
                                       size_t len)
{
    if (!data || len == 0 || len == hdlc::CHdlcEncoder::kInvalidFrame) {
        return false;
    }

    const uint8_t cmd = data[0];
    if (cmd == expectedCmd) {
        if (cmd == DloadCmdOpenMultiResp) { /* 0x1C: [0]=0x1C, [1]=open_multi_status (0 == success) */
            if (len < 2 || data[1] != 0) {
                const uint32_t stateVal = (len >= 2) ? static_cast<uint32_t>(data[1]) : 0xFFU;
                qCritical() << "Invalid multi image open state: " << stateVal;
                return false;
            }
        }
        return true;
    }

    if (cmd == DloadCmdLogResp) { /* 0x0E: 1-byte cmd + 64-byte text == 0x41 bytes */
        if (len != 0x41U) {
            qCritical() << "Response size doesn't match log response size";
            return false;
        }
        const std::string logText(reinterpret_cast<const char *>(data + 1), 0x40U);
        qCritical() << "Log: " << logText.c_str();
        return false;
    }

    if (cmd == DloadCmdErrorResp) { /* 0x0D: 1-byte cmd + 4-byte code + 64-byte text == 0x45 bytes */
        if (len != 0x45U) {
            qCritical() << "Response size doesn't match error response size";
            return false;
        }
        uint32_t errorCode = 0;
        std::memcpy(&errorCode, data + 1, sizeof(errorCode));
        const std::string errText(reinterpret_cast<const char *>(data + 5), 0x40U);
        qCritical() << "Error(" << errorCode << "): " << errText.c_str();
        return false;
    }

    return false;
}

} // namespace streaming_dload
