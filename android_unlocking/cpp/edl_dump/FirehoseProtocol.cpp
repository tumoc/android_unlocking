/*
 * edl_dump/FirehoseProtocol.cpp
 * Reconstructed C++17 — Original compilation unit:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\edl_dump\FirehoseProtocol.cpp
 * Source carved unit: ../src/12_edl_dump_qualcomm.c (VA 0x1400f5d30..0x1400fd2d0)
 *
 * Uses header-only `runtime/minimal_xml_dom.h` (`edl::xml::CXmlDocument`) so zero
 * external RapidXML / QtXml / pugixml SDK headers are required.
 *
 * VA Accountability Ledger (100% of carved VAs in FirehoseProtocol.cpp range):
 *   - 0x1400f5d30..0x1400f5d60 (FUN_1400f5d30, FUN_1400f5d50, FUN_1400f5d60):
 *     `rapidxml_ns::parse_error` ctor/what/dtor -> replaced by `edl::xml::CXmlParseError`.
 *   - 0x1400f5dd0 (FUN_1400f5dd0): firehose::CFirehose::CFirehose
 *   - 0x1400f5f60 (FUN_1400f5f60): firehose::SFirehoseConfig::SFirehoseConfig
 *   - 0x1400f5fc0..0x1400f60d0 (FUN_1400f5fc0, FUN_1400f60d0): firehose::CFirehose::~CFirehose
 *   - 0x1400f61c0 (FUN_1400f61c0): firehose::CFirehose::probeMode (`<nop/>`, vft [1])
 *   - 0x1400f6370 (FUN_1400f6370): firehose::CFirehose::connectProtocol (`<configure/>`, vft [2])
 *   - 0x1400f63e0 (FUN_1400f63e0): firehose::CFirehose::uploadProgrammer ("Not available.", vft [3])
 *   - 0x1400f6440 (FUN_1400f6440): firehose::CFirehose::resetDevice (`<power value="reset"/>`, vft [4])
 *   - 0x1400f6520 (FUN_1400f6520): firehose::CFirehose::getSectorSize ("ufs"->4096, "emmc"->512, vft [5])
 *   - 0x1400f65d0 (FUN_1400f65d0): firehose::CFirehose::readSectors (32,768-sector chunks, vft [6])
 *   - 0x1400f66f0 (FUN_1400f66f0): firehose::CFirehose::readSectorChunk (`<read .../>` + raw stream)
 *   - 0x1400f6bf0 (FUN_1400f6bf0): firehose::CFirehose::sendConfigure (`<configure .../>` + NAK negotiation)
 *   - 0x1400f73f0 (FUN_1400f73f0): firehose::CFirehose::readBufferedData (3-mode lookahead reader)
 *   - 0x1400f7960 (FUN_1400f7960): firehose::CFirehose::readXmlStatusResponse (`FirehoseProtocol_configureAndRead` alias)
 *   - 0x1400f84d0 (FUN_1400f84d0): firehose::CFirehose::sendXiaomiAuthCode (`<sig TargetName="sig" size_in_bytes="256" verbose="1"/>` + 256B RSA signature)
 *   - 0x1400f8910..0x1400fd2d0 (FUN_1400f8910, FUN_1400f8990, FUN_1400f8a50, FUN_1400f8b60,
 *     FUN_1400f8b90, FUN_1400f8c80, FUN_1400f8d80, FUN_1400f8e60, FUN_1400f8f40, FUN_1400f92b0,
 *     FUN_1400f96e0, FUN_1400f97a0, FUN_1400f99f0, FUN_1400f9b50, FUN_1400f9cf0, FUN_1400f9ee0,
 *     FUN_1400fa000, FUN_1400fa260, FUN_1400fa2c0, FUN_1400fa320, FUN_1400fa380, FUN_1400fa440,
 *     FUN_1400fa4f0, FUN_1400fa750, FUN_1400fa8f0, FUN_1400faa00, FUN_1400faab0, FUN_1400fac60,
 *     FUN_1400faf80, FUN_1400fb1e0, FUN_1400fb440, FUN_1400fb4d0, FUN_1400fb520, FUN_1400fb560,
 *     FUN_1400fb910, FUN_1400fba70, FUN_1400fbac0, FUN_1400fbb30, FUN_1400fbdb0, FUN_1400fc010,
 *     FUN_1400fc270, FUN_1400fc370, FUN_1400fc550, FUN_1400fc6c0, FUN_1400fc920, FUN_1400fcbe0,
 *     FUN_1400fced0, FUN_1400fcfd0, FUN_1400fd100, FUN_1400fd140, FUN_1400fd180, FUN_1400fd1c0,
 *     FUN_1400fd210, FUN_1400fd2d0): Folded `rapidxml_ns::xml_document<>` memory_pool/DOM parser,
 *     `std::from_chars` (`FUN_1400fced0`/`FUN_1400fcfd0`), `std::string_view::find` (`FUN_1400f8b90`),
 *     and `sprintf_s` locale options (`FUN_1400fd2d0`) into `edl::xml::CXmlDocument` and C++17 stdlib.
 */

#include "qunlocking/edl/firehose_protocol.h"
#include "../runtime/minimal_xml_dom.h"

#include <algorithm>
#include <cerrno>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <thread>

namespace firehose {

/* [VA: 0x1400f5f60 | MOBILeditForensic.exe.c:83202 | FUN_1400f5f60]
 * Reconstructed: firehose::SFirehoseConfig::SFirehoseConfig
 * Original unit: FirehoseProtocol.cpp
 */
SFirehoseConfig::SFirehoseConfig() noexcept {
    std::memset(this, 0, sizeof(*this));
    std::memcpy(memoryName, "emmc", 5); /* 0x636d6d65 */
    skipWrite                     = 0;
    skipStorageInit               = 0;
    zlpAwareHost                  = 1; /* `*(uint16_t*)(+9) = 0x100` -> byte[9]=0, byte[10]=1 */
    maxPayloadSizeToTargetInBytes = static_cast<int32_t>(kDefaultFirehosePayloadSize); /* 0x100000 */
    ackRawDataEveryNumPackets     = 4;
}

/* [VA: 0x1400f5dd0 | MOBILeditForensic.exe.c:83148 | FUN_1400f5dd0]
 * Reconstructed: firehose::CFirehose::CFirehose
 * Original unit: FirehoseProtocol.cpp
 */
CFirehose::CFirehose(serial::CSerialPort *port)
    : protocol::CProtocol(port),
      m_config(),
      m_activeMaxPayloadSize(static_cast<int32_t>(kDefaultFirehosePayloadSize)),
      m_workBuffer(kDefaultFirehosePayloadSize + 1, 0),
      m_rxBuffer(kDefaultFirehosePayloadSize, 0),
      m_rxReadOffset(0),
      m_rxAvailable(0) {}

/* [VA: 0x1400f5fc0 | MOBILeditForensic.exe.c:83218 | FUN_1400f5fc0]
 * [VA: 0x1400f60d0 | MOBILeditForensic.exe.c:83262 | FUN_1400f60d0]
 * Reconstructed: firehose::CFirehose::~CFirehose
 * Original unit: FirehoseProtocol.cpp
 */
CFirehose::~CFirehose() = default;

/* [VA: 0x1400f61c0 | MOBILeditForensic.exe.c:83303 | FUN_1400f61c0]
 * Reconstructed: firehose::CFirehose::probeMode (vft slot [1])
 * Original unit: FirehoseProtocol.cpp (QMessageLogger lines 0x25, 0x28, 0x2d)
 */
bool CFirehose::probeMode() {
    if (!m_port) {
        return false;
    }

    m_port->purge();

    static constexpr char kNopXml[] =
        "<?xml version=\"1.0\"  encoding=\"UTF-8\" ?><data><nop/></data>";
    static constexpr size_t kNopXmlLen = sizeof(kNopXml) - 1; /* 0x3C == 60 bytes */

    qDebug() << "Writing xml:\n" << kNopXml; // FirehoseProtocol.cpp:37

    if (m_port->write(kNopXml, kNopXmlLen) != kNopXmlLen) {
        qCritical() << "Failed to send xml."; // FirehoseProtocol.cpp:40
        return false;
    }

    const int32_t status = readXmlStatusResponse(nullptr, FirehoseReadXmlBlocking);
    qInfo() << "Nop status: " << status; // FirehoseProtocol.cpp:45
    return status == FirehoseStatusAck;
}

/* [VA: 0x1400f6370 | MOBILeditForensic.exe.c:83352 | FUN_1400f6370]
 * Reconstructed: firehose::CFirehose::connectProtocol (vft slot [2])
 * Original unit: FirehoseProtocol.cpp (QMessageLogger line 0x33)
 */
bool CFirehose::connectProtocol() {
    qInfo() << "Connecting to programmer."; // FirehoseProtocol.cpp:51
    return sendConfigure(&m_config);
}

/* [VA: 0x1400f63e0 | MOBILeditForensic.exe.c:83373 | FUN_1400f63e0]
 * Reconstructed: firehose::CFirehose::uploadProgrammer (vft slot [3])
 * Original unit: FirehoseProtocol.cpp (QMessageLogger line 0x3a)
 */
bool CFirehose::uploadProgrammer(edl::IProgrammerStream * /*prog*/) {
    qCritical() << "Not available."; // FirehoseProtocol.cpp:58
    return false;
}

/* [VA: 0x1400f6440 | MOBILeditForensic.exe.c:83394 | FUN_1400f6440]
 * Reconstructed: firehose::CFirehose::resetDevice (vft slot [4])
 * Original unit: FirehoseProtocol.cpp (QMessageLogger line 0x45)
 */
bool CFirehose::resetDevice() {
    if (!m_port) {
        return false;
    }

    static constexpr char kResetXml[] =
        "<?xml version=\"1.0\"  encoding=\"UTF-8\" ?><data><power value=\"reset\"/></data>";
    static constexpr size_t kResetXmlLen = sizeof(kResetXml) - 1; /* 0x4C == 76 bytes */

    qDebug() << "Writing xml:\n" << kResetXml; // FirehoseProtocol.cpp:69
    return m_port->write(kResetXml, kResetXmlLen) == kResetXmlLen;
}

/* [VA: 0x1400f6520 | MOBILeditForensic.exe.c:83422 | FUN_1400f6520]
 * Reconstructed: firehose::CFirehose::getSectorSize (vft slot [5])
 * Original unit: FirehoseProtocol.cpp (QMessageLogger line 0x53)
 */
uint32_t CFirehose::getSectorSize() const {
    if (_stricmp(m_config.memoryName, "ufs") == 0) {
        return 0x1000U; /* 4096 bytes */
    }
    if (_stricmp(m_config.memoryName, "emmc") != 0) {
        qCritical() << "Unknown memory name: " << m_config.memoryName; // FirehoseProtocol.cpp:83
    }
    return 0x200U; /* 512 bytes */
}

/* [VA: 0x1400f65d0 | MOBILeditForensic.exe.c:83454 | FUN_1400f65d0]
 * Reconstructed: firehose::CFirehose::readSectors (vft slot [6])
 * Original unit: FirehoseProtocol.cpp (QMessageLogger line 99)
 */
int64_t CFirehose::readSectors(const uint8_t *cancelFlag,
                               edl::IOutputByteSink *sink,
                               int64_t startSector,
                               int64_t numSectors,
                               uint8_t physicalPartition) {
    m_progressBytes = 0;
    int64_t remaining = numSectors;
    int64_t curSector = startSector;

    while (remaining > 0) {
        if (cancelFlag && *cancelFlag != 0) {
            qInfo() << "User canceled download."; // FirehoseProtocol.cpp:99
            return static_cast<int64_t>(m_progressBytes);
        }

        const int64_t batchSectors = std::min<int64_t>(remaining, kFirehoseMaxSectorsPerRead); /* 0x8000 */
        const int64_t chunkProgress = readSectorChunk(sink,
                                                      curSector,
                                                      static_cast<uint64_t>(batchSectors),
                                                      physicalPartition);
        if (chunkProgress == 0) {
            return 0;
        }
        curSector += batchSectors;
        remaining -= batchSectors;
    }

    return static_cast<int64_t>(m_progressBytes);
}

/* [VA: 0x1400f66f0 | MOBILeditForensic.exe.c:83499 | FUN_1400f66f0]
 * Reconstructed: firehose::CFirehose::readSectorChunk
 * Original unit: FirehoseProtocol.cpp (QMessageLogger lines 0x77, 0x8b, 0x8f, 0x92, 0x99, 0xaa, 0xb2, 0xbc)
 */
int64_t CFirehose::readSectorChunk(edl::IOutputByteSink *sink,
                                   int64_t startSector,
                                   uint64_t numSectors,
                                   uint8_t physicalPartition) {
    if (!m_port || !sink) {
        return 0;
    }

    /* Drain any leftover buffered bytes before issuing `<read .../>` */
    if (m_rxAvailable != 0) {
        const size_t drained = readBufferedData(m_workBuffer.data(),
                                                m_workBuffer.size() - 1,
                                                FirehoseReadRawBytes);
        if (drained != 0) {
            qDebug() << "Unprocessed data:\n"
                     << edl::formatPacketHexDump(m_workBuffer.data(), drained).c_str(); // FirehoseProtocol.cpp:119
        }
    }

    const uint32_t sectorSize = getSectorSize();
    const char *startPrefix = (startSector < 0) ? "NUM_DISK_SECTORS" : "";

    char xmlCmd[512] = {};
    const int xmlLen = std::snprintf(
        xmlCmd,
        sizeof(xmlCmd),
        "<?xml version=\"1.0\" encoding=\"UTF-8\" ?><data><read SECTOR_SIZE_IN_BYTES=\"%u\" num_partition_sectors=\"%llu\" physical_partition_number=\"%u\" start_sector=\"%s%lld\"/></data>",
        sectorSize,
        static_cast<unsigned long long>(numSectors),
        static_cast<unsigned int>(physicalPartition),
        startPrefix,
        static_cast<long long>(startSector));
    if (xmlLen < 0 || static_cast<size_t>(xmlLen) >= sizeof(xmlCmd)) {
        qCritical() << "Error: internal."; // FirehoseProtocol.cpp:139
        return 0;
    }

    qDebug() << "Writing xml:\n" << xmlCmd; // FirehoseProtocol.cpp:143
    if (m_port->write(xmlCmd, static_cast<size_t>(xmlLen)) != static_cast<size_t>(xmlLen)) {
        qCritical() << "Failed to send xml."; // FirehoseProtocol.cpp:146
        return 0;
    }

    if (!m_skipSleepForTesting) {
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }

    /* Peek initial `<response value="ACK" rawmode="true"/>` (or raw sector stream if programmer skips pre-ACK) */
    const int32_t preStatus = readXmlStatusResponse(nullptr, FirehoseReadXmlIfPresent);
    if (preStatus != FirehoseStatusAck && preStatus != FirehoseStatusRawStream) {
        qWarning() << "Unexpected status returned: " << preStatus; // FirehoseProtocol.cpp:153
    }

    uint64_t sectorsLeft = numSectors;
    while (sectorsLeft != 0) {
        const uint64_t maxPayloadBytes = (m_activeMaxPayloadSize > 0)
                                             ? static_cast<uint64_t>(m_activeMaxPayloadSize)
                                             : static_cast<uint64_t>(kDefaultFirehosePayloadSize);
        uint64_t chunkBytes = maxPayloadBytes;
        if (sectorsLeft < (maxPayloadBytes / static_cast<uint64_t>(sectorSize))) {
            chunkBytes = static_cast<uint64_t>(sectorSize) * sectorsLeft;
        }

        if (m_workBuffer.size() < chunkBytes) {
            m_workBuffer.resize(static_cast<size_t>(chunkBytes));
        }

        size_t gotBytes = 0;
        while (gotBytes < chunkBytes) {
            const size_t n = readBufferedData(m_workBuffer.data() + gotBytes,
                                              static_cast<size_t>(chunkBytes) - gotBytes,
                                              FirehoseReadRawBytes);
            if (n == 0) {
                qCritical() << "No bytes to read."; // FirehoseProtocol.cpp:170
                return 0;
            }
            gotBytes += n;
        }

        if (!sink->writeBytes(m_workBuffer.data(), static_cast<size_t>(chunkBytes))) {
            qCritical() << "Failed to store bytes."; // FirehoseProtocol.cpp:178
            return 0;
        }

        m_progressBytes += chunkBytes;
        sectorsLeft -= (chunkBytes / static_cast<uint64_t>(sectorSize));
    }

    if (!m_skipSleepForTesting) {
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }

    /* Consume trailing `<response value="ACK" rawmode="false"/>` */
    const int32_t postStatus = readXmlStatusResponse(nullptr, FirehoseReadXmlIfPresent);
    if (postStatus != FirehoseStatusAck && postStatus != FirehoseStatusRawStream) {
        qWarning() << "Unexpected status returned: " << postStatus; // FirehoseProtocol.cpp:188
    }

    return static_cast<int64_t>(m_progressBytes);
}

/* [VA: 0x1400f6bf0 | MOBILeditForensic.exe.c:83683 | FUN_1400f6bf0]
 * Reconstructed: firehose::CFirehose::sendConfigure
 * Original unit: FirehoseProtocol.cpp (QMessageLogger lines 0xc4, 0xcb, 0xde, 0xe1, 0xe4, 0xf6, 0xf9, 0xfc, 0x101, 0x107)
 */
bool CFirehose::sendConfigure(SFirehoseConfig *cfg) {
    if (!cfg) {
        qCritical() << "Invalid configuration."; // FirehoseProtocol.cpp:196
        return false;
    }
    if (!m_port) {
        return false;
    }

    if (m_rxAvailable != 0) {
        const size_t drained = readBufferedData(m_workBuffer.data(),
                                                m_workBuffer.size() - 1,
                                                FirehoseReadRawBytes);
        if (drained != 0) {
            qDebug() << "Unprocessed data:\n"
                     << edl::formatPacketHexDump(m_workBuffer.data(), drained).c_str(); // FirehoseProtocol.cpp:203
        }
    }

    char xmlCmd[512] = {};
    const int xmlLen = std::snprintf(
        xmlCmd,
        sizeof(xmlCmd),
        "<?xml version=\"1.0\"  encoding=\"UTF-8\" ?><data><configure MemoryName=\"%s\" ZLPAwareHost=\"%i\" SkipStorageInit=\"%i\" SkipWrite=\"%i\" MaxPayloadSizeToTargetInBytes=\"%i\" AckRawDataEveryNumPackets=\"%i\"/></data>",
        cfg->memoryName,
        static_cast<int>(cfg->zlpAwareHost),
        static_cast<int>(cfg->skipStorageInit),
        static_cast<int>(cfg->skipWrite),
        static_cast<int>(m_activeMaxPayloadSize),
        static_cast<int>(cfg->ackRawDataEveryNumPackets));
    if (xmlLen < 0 || static_cast<size_t>(xmlLen) >= sizeof(xmlCmd)) {
        qCritical() << "Error: internal."; // FirehoseProtocol.cpp:222
        return false;
    }

    qDebug() << "Writing xml:\n" << xmlCmd; // FirehoseProtocol.cpp:225
    if (m_port->write(xmlCmd, static_cast<size_t>(xmlLen)) != static_cast<size_t>(xmlLen)) {
        qCritical() << "Failed to send xml."; // FirehoseProtocol.cpp:228
        return false;
    }

    for (uint64_t retry = 1; retry < 6; ++retry) {
        const int32_t status = readXmlStatusResponse(cfg, FirehoseReadXmlBlocking);
        if (status == FirehoseStatusAck) {
            if (m_rxAvailable != 0) {
                const size_t drained = readBufferedData(
                    m_workBuffer.data(),
                    std::min<size_t>(m_workBuffer.size() - 1, static_cast<size_t>(m_activeMaxPayloadSize)),
                    FirehoseReadRawBytes);
                if (drained != 0) {
                    qDebug() << "Unprocessed data:\n"
                             << edl::formatPacketHexDump(m_workBuffer.data(), drained).c_str(); // FirehoseProtocol.cpp:263
                }
            }
            return true;
        }

        if (status == FirehoseStatusNak) {
            /* Device returned `<response value="NAK" MaxPayloadSizeToTargetInBytes="..." MemoryName="..."/>`;
             * `readXmlStatusResponse` already updated `m_activeMaxPayloadSize` and `cfg->memoryName` — retry configure! */
            return sendConfigure(cfg);
        }

        if (retry == 3) {
            qDebug() << "Writing xml:\n" << xmlCmd; // FirehoseProtocol.cpp:246
            if (m_port->write(xmlCmd, static_cast<size_t>(xmlLen)) != static_cast<size_t>(xmlLen)) {
                qCritical() << "Failed to send xml."; // FirehoseProtocol.cpp:249
            }
        }

        qInfo() << "Firehose connect failed. Retry: " << retry; // FirehoseProtocol.cpp:252
        if (!m_skipSleepForTesting) {
            /* `retry * 0x4E2` == `retry * 1250` ms */
            std::this_thread::sleep_for(std::chrono::milliseconds(retry * 1250ULL));
        }
    }

    qCritical() << "Max retry reached."; // FirehoseProtocol.cpp:257
    return false;
}

/* [VA: 0x1400f73f0 | MOBILeditForensic.exe.c:83981 | FUN_1400f73f0]
 * Reconstructed: firehose::CFirehose::readBufferedData
 * Original unit: FirehoseProtocol.cpp (QMessageLogger lines 299, 0x12d, 0x150)
 *
 * Three operating modes matching `param_4`:
 *   - `modeFlags & 1` (`FirehoseReadXmlBlocking`): scans `m_rxBuffer` + up to 3 serial reads
 *     byte-by-byte until `</data>` (7 bytes) is matched.
 *   - `modeFlags & 2` (`FirehoseReadXmlIfPresent`): refills `m_rxBuffer` once if empty;
 *     if buffer starts with `<?xml`, locates `</data>`, copies the XML packet out, and
 *     leaves any trailing raw sector bytes intact in `m_rxBuffer`! If buffer does not
 *     start with `<?xml`, returns `0` without consuming the raw sector bytes!
 *   - `modeFlags == 0` (`FirehoseReadRawBytes`): drains `m_rxAvailable` bytes from `m_rxBuffer`
 *     first (`"Using N bytes from mbuffer."`), then reads remainder directly from `m_port`.
 */
size_t CFirehose::readBufferedData(uint8_t *dst, size_t maxLen, uint32_t modeFlags) {
    if (!m_port || !dst || maxLen == 0) {
        return 0;
    }

    if ((modeFlags & FirehoseReadXmlBlocking) != 0) {
        size_t totalCopied = 0;
        for (int attempt = 0; attempt < 3; ++attempt) {
            while (m_rxAvailable != 0 && totalCopied < maxLen) {
                const uint8_t b = m_rxBuffer[m_rxReadOffset++];
                --m_rxAvailable;
                dst[totalCopied++] = b;
                if (maxLen > 6 && totalCopied >= 7 &&
                    std::memcmp(dst + totalCopied - 7, "</data>", 7) == 0) {
                    return totalCopied;
                }
            }

            std::fill(m_rxBuffer.begin(), m_rxBuffer.end(), 0);
            m_rxReadOffset = 0;
            m_rxAvailable = m_port->read(m_rxBuffer.data(), m_rxBuffer.size());
            qDebug() << "Packet read:\n"
                     << edl::formatPacketHexDump(m_rxBuffer.data(), m_rxAvailable).c_str(); // FirehoseProtocol.cpp:299

            if (m_rxAvailable == 0) {
                qCritical() << "No data read."; // FirehoseProtocol.cpp:301
            }
        }
        return totalCopied;
    }

    if ((modeFlags & FirehoseReadXmlIfPresent) != 0) {
        if (m_rxAvailable == 0) {
            std::fill(m_rxBuffer.begin(), m_rxBuffer.end(), 0);
            m_rxReadOffset = 0;
            m_rxAvailable = m_port->read(m_rxBuffer.data(), m_rxBuffer.size());
        }
        if (m_rxAvailable >= 5 &&
            std::memcmp(m_rxBuffer.data() + m_rxReadOffset, "<?xml", 5) == 0) {
            const uint8_t *base = m_rxBuffer.data() + m_rxReadOffset;
            for (size_t pos = 0; pos + 7 <= m_rxAvailable; ++pos) {
                if (std::memcmp(base + pos, "</data>", 7) == 0) {
                    const size_t xmlPacketLen = pos + 7;
                    const size_t toCopy = std::min<size_t>(xmlPacketLen, maxLen);
                    std::memcpy(dst, base, toCopy);
                    m_rxReadOffset += xmlPacketLen;
                    m_rxAvailable  -= xmlPacketLen;
                    return toCopy;
                }
            }
        }
        return 0;
    }

    /* Mode 0: Raw byte read — drain `m_rxBuffer` first, then read remaining directly from serial */
    size_t fromBuf = 0;
    if (m_rxAvailable != 0) {
        qInfo() << "Using " << m_rxAvailable << " bytes from mbuffer."; // FirehoseProtocol.cpp:336
        if (maxLen <= m_rxAvailable) {
            std::memcpy(dst, m_rxBuffer.data() + m_rxReadOffset, maxLen);
            m_rxReadOffset += maxLen;
            m_rxAvailable  -= maxLen;
            return maxLen;
        }
        fromBuf = m_rxAvailable;
        std::memcpy(dst, m_rxBuffer.data() + m_rxReadOffset, fromBuf);
        dst    += fromBuf;
        maxLen -= fromBuf;
    }

    m_rxReadOffset = 0;
    m_rxAvailable  = 0;
    const size_t fromSerial = m_port->read(dst, maxLen);
    return fromBuf + fromSerial;
}

/* [VA: 0x1400f7960 | MOBILeditForensic.exe.c:84197 | FUN_1400f7960]
 * Reconstructed: firehose::CFirehose::readXmlStatusResponse
 *                (EVIDENCE: structs.h §7 alias FirehoseProtocol_configureAndRead)
 * Original unit: FirehoseProtocol.cpp (QMessageLogger lines 0x174, 0x17f, 0x191, 0x19d, 0x1b4, 0x1b7, 0x1b9)
 */
int32_t CFirehose::readXmlStatusResponse(SFirehoseConfig *cfg, uint32_t readModeFlags) {
    /* Loop consuming `<log value="..."/>` frames until a `<response value="ACK/NAK"/>` or timeout arrives */
    for (int iter = 0; iter < 64; ++iter) {
        const size_t bytesRead = readBufferedData(m_workBuffer.data(),
                                                  m_workBuffer.size() - 1,
                                                  readModeFlags);
        if (bytesRead == 0) {
            return ((readModeFlags & FirehoseReadXmlIfPresent) != 0)
                       ? FirehoseStatusRawStream /* 2 */
                       : FirehoseStatusError;    /* -1 */
        }

        qDebug() << "Status read:\n"
                 << edl::formatPacketHexDump(m_workBuffer.data(), bytesRead).c_str(); // FirehoseProtocol.cpp:372

        if (bytesRead < 5 || std::memcmp(m_workBuffer.data(), "<?xml", 5) != 0) {
            qCritical() << "Expected xml data."; // FirehoseProtocol.cpp:383
            continue;
        }

        m_workBuffer[bytesRead] = 0;
        edl::xml::CXmlDocument doc;
        if (!doc.parseNonThrowing(reinterpret_cast<const char *>(m_workBuffer.data()), bytesRead)) {
            qCritical() << "Expected xml data."; // FirehoseProtocol.cpp:383
            continue;
        }

        /* Traverse all `<data>` root nodes and their children (`<response .../>`, `<log .../>`) */
        for (const auto &rootPtr : doc.children()) {
            if (!rootPtr || rootPtr->type() != edl::xml::CXmlNode::NodeElement ||
                rootPtr->name() != "data") {
                continue;
            }

            for (const auto &childPtr : rootPtr->children()) {
                if (!childPtr || childPtr->type() != edl::xml::CXmlNode::NodeElement) {
                    continue;
                }

                if (childPtr->name() == "response") {
                    const auto *valAttr = childPtr->firstAttribute("value");
                    if (!valAttr) {
                        continue;
                    }
                    if (valAttr->value == "ACK") {
                        return FirehoseStatusAck; /* 0 */
                    }
                    if (valAttr->value == "NAK") {
                        qInfo() << "Target returned NAK"; // FirehoseProtocol.cpp:401
                        if (!cfg) {
                            return FirehoseStatusNak; /* 1 */
                        }

                        /* Inspect NAK attributes: `MemoryName`, `TargetName`, `MaxPayloadSizeToTargetInBytes` */
                        for (const auto &attr : childPtr->attributes()) {
                            if (attr.name == "MemoryName") {
                                std::memset(cfg->memoryName, 0, sizeof(cfg->memoryName));
                                std::memcpy(cfg->memoryName,
                                            attr.value.data(),
                                            std::min<size_t>(attr.value.size(), sizeof(cfg->memoryName) - 1));
                            } else if (attr.name == "TargetName") {
                                std::memset(cfg->targetName, 0, sizeof(cfg->targetName));
                                std::memcpy(cfg->targetName,
                                            attr.value.data(),
                                            std::min<size_t>(attr.value.size(), sizeof(cfg->targetName) - 1));
                            } else if (attr.name == "MaxPayloadSizeToTargetInBytes") {
                                errno = 0;
                                char *endPtr = nullptr;
                                const long long parsed = std::strtoll(attr.value.c_str(), &endPtr, 10);
                                if (endPtr == attr.value.c_str() || errno == ERANGE || parsed <= 0) {
                                    qCritical() << "Error: internal."; // FirehoseProtocol.cpp:413
                                    return FirehoseStatusError;
                                }
                                /* Only accept smaller MaxPayloadSizeToTargetInBytes (`if (m_activeMaxPayloadSize <= parsed) return -1;`) */
                                if (static_cast<long long>(m_activeMaxPayloadSize) <= parsed) {
                                    return FirehoseStatusError;
                                }
                                m_activeMaxPayloadSize             = static_cast<int32_t>(parsed);
                                cfg->maxPayloadSizeToTargetInBytes = static_cast<int32_t>(parsed);
                            }
                        }
                        return FirehoseStatusNak; /* 1 */
                    }
                } else if (childPtr->name() == "log") {
                    const auto *valAttr = childPtr->firstAttribute("value");
                    if (valAttr) {
                        qInfo() << valAttr->value.c_str(); // FirehoseProtocol.cpp:436
                        /* Xiaomi EDL authentication prompt check (`FUN_1400f7960` line 9778) */
                        if (valAttr->value.find("Only nop and sig tag can be") != std::string::npos) {
                            if (sendXiaomiAuthCode()) {
                                qDebug() << "Success: xiaomi_authcode was written.\n"; // FirehoseProtocol.cpp:439
                            } else {
                                qDebug() << "Error: xiaomi_authcode failed.\n"; // FirehoseProtocol.cpp:441
                            }
                        }
                    }
                }
            }
        }

        if (!m_skipSleepForTesting) {
            /* 5,000,000 ns == 5ms (`local_res20 + 5000000`) */
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
    }

    return FirehoseStatusError;
}

/* [VA: 0x1400f84d0 | MOBILeditForensic.exe.c:84669 | FUN_1400f84d0]
 * Reconstructed: firehose::CFirehose::sendXiaomiAuthCode
 * Original unit: FirehoseProtocol.cpp (QMessageLogger lines 0x1e2, 0x1e8)
 *
 * Preserves the exact 256-byte (64 * uint32_t LE) Xiaomi RSA-2048 signature blob embedded in
 * `MOBILeditForensic.exe` for bypassing `"Only nop and sig tag can be recevied before authentication."`
 */
bool CFirehose::sendXiaomiAuthCode() {
    if (!m_port) {
        return false;
    }

    static constexpr char kSigXml[] =
        "<?xml version=\"1.0\" encoding=\"UTF-8\" ?><data><sig TargetName=\"sig\" size_in_bytes=\"256\" verbose=\"1\"/></data>";
    static constexpr size_t kSigXmlLen = sizeof(kSigXml) - 1; /* 0x6C == 108 bytes */

    /* Exact 64 little-endian 32-bit words (`local_178..local_7c`, 0x100 = 256 bytes) from `FUN_1400f84d0` */
    static constexpr uint32_t kXiaomiAuthSigWords[64] = {
        0x8e3a6e93U, 0x07ad3c57U, 0x4b6467c1U, 0x35782161U,
        0xfdd45ad8U, 0x0a847ddbU, 0x4325722bU, 0x3aa1cd2fU,
        0xfa2c197cU, 0x65d19e97U, 0x0b97e617U, 0x6cdf071bU,
        0x81ec6f51U, 0xcf8f96f6U, 0xc3dbfd7fU, 0xc262a197U,
        0x765d3ecaU, 0x76a14a12U, 0x64211b9fU, 0x93769bb3U,
        0x75c64c0bU, 0x39f3f719U, 0xf4777687U, 0x8225afe8U,
        0xbfbc8286U, 0x573a594eU, 0x3205e3e7U, 0xe0539269U,
        0x9d5dccb1U, 0xf24a550dU, 0x6fd546bdU, 0x29e5d618U,
        0xcaa0a40bU, 0x9f1f43c2U, 0xa3c1c419U, 0xff64769dU,
        0xe1a948abU, 0x8693551aU, 0xb8359881U, 0x5e67f54dU,
        0xdb5fd270U, 0xb0e72351U, 0x1021fe40U, 0xd7e60a8fU,
        0xf267d2d9U, 0xd01ac6c9U, 0x9384c654U, 0xf7334ddcU,
        0xd4f20c4dU, 0x30d4dcaaU, 0x7cb62d15U, 0xad81a122U,
        0x6361776dU, 0xdacb707fU, 0x11dc4c88U, 0x83037233U,
        0x84e69077U, 0x76a8a55cU, 0xc2b93079U, 0x2771da6fU,
        0x34ca6425U, 0x2f353d76U, 0xb72ae45fU, 0xa538fb38U
    };
    static_assert(sizeof(kXiaomiAuthSigWords) == 0x100, "Xiaomi auth signature must be 256 bytes");

    qDebug() << "Writing xml:\n" << kSigXml; // FirehoseProtocol.cpp:482
    const size_t xmlWritten = m_port->write(kSigXml, kSigXmlLen);

    if (!m_skipSleepForTesting) {
        /* `0x98968 * 8` ns == 5,000,000 ns == 5 ms */
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }

    if (xmlWritten != kSigXmlLen) {
        return false;
    }

    qDebug() << "Writing xiaomi_authcode\n"; // FirehoseProtocol.cpp:488
    return m_port->write(kXiaomiAuthSigWords, sizeof(kXiaomiAuthSigWords)) == sizeof(kXiaomiAuthSigWords);
}

} // namespace firehose
