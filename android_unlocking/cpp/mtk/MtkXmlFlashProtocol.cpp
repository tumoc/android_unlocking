/*
 * mtk/MtkXmlFlashProtocol.cpp
 * Strictly Read-Only MediaTek DA v6 (XMLFlash) protocol implementation.
 */
#include "qunlocking/mtk/mtk_xmlflash.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace qunlocking {
namespace mtk {

namespace {

uint32_t rdLe32(const uint8_t *p) {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

void wrLe32(uint8_t *p, uint32_t v) {
    p[0] = static_cast<uint8_t>(v & 0xFFU);
    p[1] = static_cast<uint8_t>((v >> 8) & 0xFFU);
    p[2] = static_cast<uint8_t>((v >> 16) & 0xFFU);
    p[3] = static_cast<uint8_t>((v >> 24) & 0xFFU);
}

uint64_t parseHexOrDec(const std::string &s) {
    if (s.empty()) return 0;
    return std::strtoull(s.c_str(), nullptr, 0);
}

std::vector<uint8_t> hexDecode(const std::string &hex) {
    std::vector<uint8_t> out;
    auto hexVal = [](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        return -1;
    };
    int hi = -1;
    for (char c : hex) {
        const int v = hexVal(c);
        if (v < 0) continue;
        if (hi < 0) {
            hi = v;
        } else {
            out.push_back(static_cast<uint8_t>((hi << 4) | v));
            hi = -1;
        }
    }
    return out;
}

} // namespace

std::string CMtkXmlFlashSession::extractXmlField(const std::string &xml, const std::string &tagName) {
    const std::string openTag = "<" + tagName + ">";
    const std::string closeTag = "</" + tagName + ">";
    const size_t start = xml.find(openTag);
    if (start == std::string::npos) return std::string();
    const size_t valStart = start + openTag.size();
    const size_t end = xml.find(closeTag, valStart);
    if (end == std::string::npos) return std::string();
    return xml.substr(valStart, end - valStart);
}

bool CMtkXmlFlashSession::xsendRaw(const uint8_t *data, size_t len, uint32_t dataType) {
    uint8_t hdr[12];
    wrLe32(hdr + 0, kMagic);
    wrLe32(hdr + 4, dataType);
    wrLe32(hdr + 8, static_cast<uint32_t>(len));
    if (!m_transport.write(hdr, sizeof(hdr))) return false;
    if (len > 0 && data) {
        return m_transport.write(data, len);
    }
    return true;
}

bool CMtkXmlFlashSession::xsendText(const std::string &text, uint32_t dataType) {
    std::vector<uint8_t> buf(text.begin(), text.end());
    if (buf.empty() || buf.back() != 0) {
        buf.push_back(0);
    }
    return xsendRaw(buf.data(), buf.size(), dataType);
}

bool CMtkXmlFlashSession::readExactChunked(uint8_t *outBuf, size_t length, uint32_t timeoutMs) {
    size_t gotTotal = 0;
    while (gotTotal < length) {
        const size_t step = (std::min)(length - gotTotal, kWinSafeBulkUrbSize);
        if (!m_transport.readExact(outBuf + gotTotal, step, timeoutMs)) {
            return false;
        }
        gotTotal += step;
    }
    return true;
}

bool CMtkXmlFlashSession::xreadHeader(uint32_t &outDataType, uint32_t &outLength, uint32_t timeoutMs) {
    for (int guard = 0; guard < 64; ++guard) {
        uint8_t hdr[12] = {};
        if (!m_transport.readExact(hdr, sizeof(hdr), timeoutMs)) {
            m_lastError = "XMLFlash header short read";
            return false;
        }
        const uint32_t magic = rdLe32(hdr + 0);
        const uint32_t dtype = rdLe32(hdr + 4);
        const uint32_t len = rdLe32(hdr + 8);
        if (magic != kMagic) {
            m_lastError = "XMLFlash invalid header magic";
            return false;
        }
        if (dtype == kDataTypeMsg) {
            /* Drain log message payload (skip 4-byte priority + message body) */
            if (len > 0 && len <= 65536U) {
                std::vector<uint8_t> drain(len);
                m_transport.readExact(drain.data(), drain.size(), timeoutMs);
            }
            continue;
        }
        outDataType = dtype;
        outLength = len;
        return true;
    }
    m_lastError = "XMLFlash exceeded message drain limit";
    return false;
}

std::string CMtkXmlFlashSession::getResponseText(uint32_t timeoutMs) {
    uint32_t dtype = 0, len = 0;
    if (!xreadHeader(dtype, len, timeoutMs) || dtype != kDataTypeFlow || len == 0 || len > 1024U * 1024U) {
        return std::string();
    }
    std::vector<uint8_t> buf(len);
    if (!readExactChunked(buf.data(), len, timeoutMs)) {
        return std::string();
    }
    while (!buf.empty() && buf.back() == 0) {
        buf.pop_back();
    }
    return std::string(reinterpret_cast<const char *>(buf.data()), buf.size());
}

bool CMtkXmlFlashSession::ack() {
    return xsendText("OK");
}

bool CMtkXmlFlashSession::ackHexValue(uint64_t val) {
    char buf[64];
    std::snprintf(buf, sizeof(buf), "OK@0x%llx", static_cast<unsigned long long>(val));
    return xsendText(buf);
}

bool CMtkXmlFlashSession::waitForStart(uint32_t timeoutMs) {
    const std::string startXml = getResponseText(timeoutMs);
    if (startXml.find("CMD:START") == std::string::npos) {
        m_lastError = "XMLFlash did not receive initial CMD:START: " + startXml;
        return false;
    }
    return true;
}

bool CMtkXmlFlashSession::setupRuntimeEnvironment() {
    const std::string xml =
        "<?xml version=\"1.0\" encoding=\"utf-8\"?><da><version>1.1</version>"
        "<command>CMD:SET-RUNTIME-PARAMETER</command>"
        "<arg><checksum_level>NONE</checksum_level><battery_exist>AUTO-DETECT</battery_exist>"
        "<da_log_level>INFO</da_log_level><log_channel>UART</log_channel><system_os>LINUX</system_os></arg>"
        "<adv><initialize_dram>YES</initialize_dram></adv></da>";
    if (!xsendText(xml)) return false;
    const std::string r1 = getResponseText();
    if (r1 != "OK") {
        m_lastError = "SET-RUNTIME-PARAMETER failed: " + r1;
        return false;
    }
    const std::string endXml = getResponseText();
    if (endXml.find("CMD:END") != std::string::npos) {
        ack();
        getResponseText(); /* CMD:START */
    }
    return true;
}

bool CMtkXmlFlashSession::setupHwInit() {
    const std::string capXml =
        "<?xml version=\"1.0\" encoding=\"utf-8\"?><da><version>1.0</version>"
        "<command>CMD:HOST-SUPPORTED-COMMANDS</command>"
        "<arg><host_capability>CMD:DOWNLOAD-FILE^1@CMD:FILE-SYS-OPERATION^1@"
        "CMD:PROGRESS-REPORT^1@CMD:UPLOAD-FILE^1@</host_capability></arg></da>";
    if (!xsendText(capXml)) return false;
    const std::string r1 = getResponseText();
    if (r1 == "OK") {
        const std::string e1 = getResponseText();
        if (e1.find("CMD:END") != std::string::npos) {
            ack();
            getResponseText(); /* CMD:START */
        }
    } else if (r1 == "ERR!UNSUPPORTED") {
        const std::string e1 = getResponseText();
        if (e1.find("CMD:END") != std::string::npos) {
            ack();
            getResponseText();
        }
    } else {
        m_lastError = "HOST-SUPPORTED-COMMANDS rejected: " + r1;
        return false;
    }

    const std::string initXml =
        "<?xml version=\"1.0\" encoding=\"utf-8\"?><da><version>1.0</version>"
        "<command>CMD:NOTIFY-INIT-HW</command></da>";
    if (!xsendText(initXml)) return false;
    const std::string r2 = getResponseText();
    if (r2 != "OK") {
        m_lastError = "NOTIFY-INIT-HW rejected: " + r2;
        return false;
    }
    const std::string e2 = getResponseText();
    if (e2.find("CMD:END") != std::string::npos) {
        ack();
        getResponseText(); /* CMD:START */
    }
    return true;
}

bool CMtkXmlFlashSession::setupHostInfo(const std::string &hostInfo) {
    const std::string info = hostInfo.empty() ? "20260101T000000" : hostInfo;
    const std::string xml =
        "<?xml version=\"1.0\" encoding=\"utf-8\"?><da><version>1.0</version>"
        "<command>CMD:SET-HOST-INFO</command><arg><info>" + info + "</info></arg></da>";
    if (!xsendText(xml)) return false;
    const std::string r1 = getResponseText();
    if (r1 == "ERR!UNSUPPORTED") {
        const std::string e1 = getResponseText();
        if (e1.find("CMD:END") != std::string::npos) {
            ack();
            getResponseText();
        }
        return true;
    }
    if (r1 != "OK") {
        m_lastError = "SET-HOST-INFO rejected: " + r1;
        return false;
    }
    const std::string e1 = getResponseText();
    if (e1.find("CMD:END") != std::string::npos) {
        ack();
        getResponseText(); /* CMD:START */
    }
    return true;
}

bool CMtkXmlFlashSession::bootToStage2(uint64_t addr, const std::vector<uint8_t> &da2Data) {
    if (da2Data.empty()) {
        m_lastError = "XMLFlash bootToStage2 empty DA2 payload";
        return false;
    }
    char xmlBuf[512];
    std::snprintf(xmlBuf, sizeof(xmlBuf),
                  "<?xml version=\"1.0\" encoding=\"utf-8\"?><da><version>1.0</version>"
                  "<command>CMD:BOOT-TO</command><arg>"
                  "<at_address>0x%llx</at_address>"
                  "<jmp_address>0x%llx</jmp_address>"
                  "<source_file>MEM://0x7fe83c09a04c:0x%zx</source_file></arg></da>",
                  static_cast<unsigned long long>(addr),
                  static_cast<unsigned long long>(addr),
                  da2Data.size());
    if (!xsendText(xmlBuf)) return false;
    const std::string r1 = getResponseText();
    if (r1 != "OK") {
        m_lastError = "CMD:BOOT-TO rejected: " + r1;
        return false;
    }
    const std::string dwnReq = getResponseText();
    if (dwnReq.find("CMD:DOWNLOAD-FILE") == std::string::npos) {
        m_lastError = "CMD:BOOT-TO expected CMD:DOWNLOAD-FILE";
        return false;
    }
    const uint32_t pktLen = static_cast<uint32_t>(parseHexOrDec(extractXmlField(dwnReq, "packet_length")));
    if (!ack()) return false;
    return uploadXmlData(da2Data.data(), da2Data.size(), pktLen > 0 ? pktLen : 0x1000U, false);
}

bool CMtkXmlFlashSession::canHigherUsbSpeed(std::string *outResp) {
    const std::string xml =
        "<?xml version=\"1.0\" encoding=\"utf-8\"?><da><version>1.0</version>"
        "<command>CMD:CAN-HIGHER-USB-SPEED</command>"
        "<arg><target_file>MEM://0x7fe8463ed240:0x40</target_file></arg></da>";
    if (!xsendText(xml)) return false;
    const std::string r1 = getResponseText();
    if (r1 != "OK") {
        if (r1 == "ERR!UNSUPPORTED") {
            const std::string e1 = getResponseText();
            if (e1.find("CMD:END") != std::string::npos) {
                ack();
                getResponseText();
            }
        }
        return false;
    }
    std::string payload;
    if (!downloadXmlPayload(payload)) return false;
    if (outResp) *outResp = payload;
    return true;
}

bool CMtkXmlFlashSession::shutdown(bool disconnect, const std::string &bootMode) {
    if (!bootMode.empty()) {
        const std::string bmXml =
            "<?xml version=\"1.0\" encoding=\"utf-8\"?><da><version>1.0</version>"
            "<command>CMD:SET-BOOT-MODE</command><arg><mode>" + bootMode +
            "</mode><connect_type>USB</connect_type><mobile_log>ON</mobile_log><adb>ON</adb></arg></da>";
        if (xsendText(bmXml) && getResponseText() == "OK") {
            const std::string e1 = getResponseText();
            if (e1.find("CMD:END") != std::string::npos) {
                ack();
                getResponseText();
            }
        }
    }
    const std::string action = disconnect ? "DISCONNECT" : "IMMEDIATE";
    const std::string xml =
        "<?xml version=\"1.0\" encoding=\"utf-8\"?><da><version>1.0</version>"
        "<command>CMD:REBOOT</command><arg><action>" + action + "</action></arg></da>";
    if (!xsendText(xml)) return false;
    const std::string r1 = getResponseText();
    if (r1 != "OK") {
        m_lastError = "CMD:REBOOT rejected: " + r1;
        return false;
    }
    const std::string endXml = getResponseText();
    if (endXml.find("CMD:END") != std::string::npos) {
        ack();
        getResponseText();
    }
    return true;
}

bool CMtkXmlFlashSession::queryHwInfo(SMtkStorageInfo &outStorage) {
    const std::string xml =
        "<?xml version=\"1.0\" encoding=\"utf-8\"?><da><version>1.0</version>"
        "<command>CMD:GET-HW-INFO</command>"
        "<arg><target_file>MEM://0x8000000:0x100000</target_file></arg></da>";
    if (!xsendText(xml)) return false;
    const std::string r1 = getResponseText();
    if (r1 != "OK") {
        m_lastError = "GET-HW-INFO rejected: " + r1;
        return false;
    }

    std::string hwXml;
    if (!downloadXmlPayload(hwXml) || hwXml.empty()) {
        return false;
    }

    const std::string emmcBlock = extractXmlField(hwXml, "block_size");
    std::string ufsUser = extractXmlField(hwXml, "lua2_size");
    if (ufsUser.empty()) {
        ufsUser = extractXmlField(hwXml, "lu2_size");
    }
    if (!ufsUser.empty() && parseHexOrDec(ufsUser) > 0) {
        outStorage.type = EMtkStorageType::Ufs;
        outStorage.userSize = parseHexOrDec(ufsUser);
        outStorage.blockSize = static_cast<uint32_t>(parseHexOrDec(emmcBlock));
        if (outStorage.blockSize == 0) outStorage.blockSize = 4096;
        return true;
    }

    const std::string userSize = extractXmlField(hwXml, "user_size");
    if (!userSize.empty() && parseHexOrDec(userSize) > 0) {
        outStorage.type = EMtkStorageType::Emmc;
        outStorage.userSize = parseHexOrDec(userSize);
        outStorage.blockSize = static_cast<uint32_t>(parseHexOrDec(emmcBlock));
        if (outStorage.blockSize == 0) outStorage.blockSize = 512;
        outStorage.rpmbSize = parseHexOrDec(extractXmlField(hwXml, "rpmb_size"));
        return true;
    }
    return false;
}

bool CMtkXmlFlashSession::readFlash(uint64_t byteAddr,
                                    uint64_t byteLength,
                                    const MtkReadChunkFn &onChunk,
                                    const std::string &partitionRegion) {
    if (byteLength == 0) return true;
    if (!onChunk) return false;

    char xmlBuf[512];
    std::snprintf(xmlBuf, sizeof(xmlBuf),
                  "<?xml version=\"1.0\" encoding=\"utf-8\"?><da><version>1.0</version>"
                  "<command>CMD:READ-FLASH</command><arg>"
                  "<partition>%s</partition>"
                  "<offset>0x%llx</offset>"
                  "<length>0x%llx</length>"
                  "<target_file>ROM_0</target_file></arg></da>",
                  partitionRegion.c_str(),
                  static_cast<unsigned long long>(byteAddr),
                  static_cast<unsigned long long>(byteLength));

    if (!xsendText(xmlBuf)) return false;
    const std::string r1 = getResponseText();
    if (r1 != "OK") {
        m_lastError = "CMD:READ-FLASH rejected: " + r1;
        return false;
    }

    const std::string uploadReq = getResponseText();
    if (uploadReq.find("CMD:UPLOAD-FILE") == std::string::npos) {
        m_lastError = "CMD:READ-FLASH expected CMD:UPLOAD-FILE";
        return false;
    }
    if (!ack()) return false;

    /* Peek first packet: real DA v6 sends "OK@0x<len>" -> ack -> "OK" -> ack -> data chunks
     * (matches xml_lib.py:download_raw); simplified mock streams raw data chunks directly. */
    uint32_t dtype = 0, pktLen = 0;
    if (!xreadHeader(dtype, pktLen, 5000) || dtype != kDataTypeFlow || pktLen == 0) {
        m_lastError = "XMLFlash data chunk header failed";
        return false;
    }
    std::vector<uint8_t> firstPkt(pktLen);
    if (!readExactChunked(firstPkt.data(), pktLen, 5000)) {
        m_lastError = "XMLFlash data chunk body short read";
        return false;
    }

    bool perChunkOkAck = false;
    uint64_t remaining = byteLength;

    if (pktLen >= 4 && pktLen <= 32 &&
        std::memcmp(firstPkt.data(), "OK@", 3) == 0) {
        perChunkOkAck = true;
        if (!ack()) return false;
        const std::string ok2 = getResponseText(5000);
        if (ok2.find("OK") == std::string::npos) {
            m_lastError = "XMLFlash READ-FLASH start OK missing: " + ok2;
            return false;
        }
        if (!ack()) return false;
    } else {
        if (!onChunk(firstPkt.data(), firstPkt.size())) {
            m_lastError = "XMLFlash read callback aborted";
            return false;
        }
        if (!ack()) {
            m_lastError = "XMLFlash chunk ACK failed";
            return false;
        }
        remaining = (firstPkt.size() <= remaining) ? (remaining - firstPkt.size()) : 0;
    }

    while (remaining > 0) {
        if (!xreadHeader(dtype, pktLen, 5000) || dtype != kDataTypeFlow || pktLen == 0) {
            m_lastError = "XMLFlash data chunk header failed";
            return false;
        }
        std::vector<uint8_t> chunk(pktLen);
        if (!readExactChunked(chunk.data(), pktLen, 5000)) {
            m_lastError = "XMLFlash data chunk body short read";
            return false;
        }
        if (!onChunk(chunk.data(), chunk.size())) {
            m_lastError = "XMLFlash read callback aborted";
            return false;
        }
        if (!ack()) {
            m_lastError = "XMLFlash chunk ACK failed";
            return false;
        }
        if (perChunkOkAck) {
            const std::string stepResp = getResponseText(5000);
            if (stepResp.find("OK") == std::string::npos) {
                m_lastError = "XMLFlash chunk step status error: " + stepResp;
                return false;
            }
            if (!ack()) return false;
        }
        remaining = (chunk.size() <= remaining) ? (remaining - chunk.size()) : 0;
    }

    const std::string endXml = getResponseText();
    if (endXml.find("CMD:END") != std::string::npos) {
        ack();
        getResponseText(); /* CMD:START */
    }
    return true;
}

bool CMtkXmlFlashSession::readFlashToBuffer(uint64_t byteAddr,
                                            uint64_t byteLength,
                                            std::vector<uint8_t> &outBuf,
                                            const std::string &partitionRegion) {
    outBuf.clear();
    outBuf.reserve(static_cast<size_t>(byteLength));
    return readFlash(
        byteAddr,
        byteLength,
        [&](const uint8_t *data, size_t len) {
            outBuf.insert(outBuf.end(), data, data + len);
            return true;
        },
        partitionRegion);
}

bool CMtkXmlFlashSession::readFlashToFile(uint64_t byteAddr,
                                          uint64_t byteLength,
                                          const std::string &outPath,
                                          const std::string &partitionRegion) {
    std::filesystem::path p = std::filesystem::u8path(outPath);
    std::error_code ec;
    if (p.has_parent_path()) {
        std::filesystem::create_directories(p.parent_path(), ec);
    }
    std::ofstream ofs(p, std::ios::binary | std::ios::trunc);
    if (!ofs.is_open()) {
        m_lastError = "Failed to open output file: " + outPath;
        return false;
    }
    return readFlash(
        byteAddr,
        byteLength,
        [&](const uint8_t *data, size_t len) {
            ofs.write(reinterpret_cast<const char *>(data), static_cast<std::streamsize>(len));
            return ofs.good();
        },
        partitionRegion);
}

bool CMtkXmlFlashSession::readGptPartitions(std::vector<SMtkGptPartition> &outParts,
                                            uint32_t sectorSize,
                                            const std::string &partitionRegion) {
    const uint64_t gptBytes = (std::max)(static_cast<uint64_t>(sectorSize) * 34ULL, 0x10000ULL);
    std::vector<uint8_t> gptBuf;
    if (!readFlashToBuffer(0, gptBytes, gptBuf, partitionRegion)) {
        return false;
    }
    return parseGptBuffer(gptBuf.data(), gptBuf.size(), sectorSize, outParts);
}

bool CMtkXmlFlashSession::downloadXmlPayload(std::string &outPayload) {
    outPayload.clear();
    const std::string uploadReq = getResponseText();
    if (uploadReq.find("CMD:UPLOAD-FILE") == std::string::npos) {
        m_lastError = "XMLFlash expected CMD:UPLOAD-FILE";
        return false;
    }
    if (!ack()) return false;

    const std::string firstResp = getResponseText();
    if (firstResp.empty()) return false;

    if (firstResp.rfind("OK@", 0) == 0) {
        const uint64_t totalLen = parseHexOrDec(firstResp.substr(3));
        if (!ack()) return false;
        const std::string ok2 = getResponseText();
        if (ok2.find("OK") == std::string::npos) return false;
        if (!ack()) return false;

        std::vector<uint8_t> acc;
        acc.reserve(static_cast<size_t>(totalLen));
        uint64_t rem = totalLen;
        while (rem > 0) {
            uint32_t dtype = 0, pktLen = 0;
            if (!xreadHeader(dtype, pktLen, 5000) || dtype != kDataTypeFlow || pktLen == 0) {
                return false;
            }
            std::vector<uint8_t> chunk(pktLen);
            if (!readExactChunked(chunk.data(), pktLen, 5000)) return false;
            acc.insert(acc.end(), chunk.begin(), chunk.end());
            rem = (chunk.size() <= rem) ? (rem - chunk.size()) : 0;
        }
        if (!ack()) return false;
        while (!acc.empty() && acc.back() == 0) acc.pop_back();
        outPayload.assign(reinterpret_cast<const char *>(acc.data()), acc.size());
    } else {
        outPayload = firstResp;
        ack();
    }

    const std::string endXml = getResponseText();
    if (endXml.find("CMD:END") != std::string::npos) {
        ack();
        getResponseText(); /* CMD:START */
    }
    return true;
}

bool CMtkXmlFlashSession::uploadXmlData(const uint8_t *data, size_t len,
                                        uint32_t packetLength, bool raw) {
    if (!ackHexValue(static_cast<uint64_t>(len))) return false;
    if (getResponseText() != "OK") {
        m_lastError = "XMLFlash upload length ACK rejected";
        return false;
    }
    const size_t stepMax = (packetLength > 0) ? static_cast<size_t>(packetLength) : 0x100000U;
    size_t pos = 0;
    while (pos < len) {
        if (!ackHexValue(0)) return false;
        const std::string r0 = getResponseText();
        if (r0.find("OK") == std::string::npos) {
            m_lastError = "XMLFlash upload chunk ACK0 rejected: " + r0;
            return false;
        }
        const size_t step = (std::min)(stepMax, len - pos);
        if (!xsendRaw(data + pos, step)) return false;
        const std::string r1 = getResponseText(5000);
        if (r1.find("OK") == std::string::npos) {
            m_lastError = "XMLFlash upload chunk rejected: " + r1;
            return false;
        }
        pos += step;
    }
    if (raw) {
        if (!ack()) return false;
    }
    const std::string endXml = getResponseText(5000);
    ack();
    if (endXml.find("CMD:END") != std::string::npos &&
        extractXmlField(endXml, "result") == "OK") {
        const std::string startXml = getResponseText();
        return startXml.find("CMD:START") != std::string::npos || startXml.empty();
    }
    m_lastError = "XMLFlash upload did not complete with CMD:END OK";
    return false;
}

bool CMtkXmlFlashSession::checkSlaEnabled(bool &outEnabled) {
    outEnabled = false;
    const std::string xml =
        "<?xml version=\"1.0\" encoding=\"utf-8\"?><da><version>1.0</version>"
        "<command>CMD:GET-SYS-PROPERTY</command>"
        "<arg><key>DA.SLA</key><target_file>MEM://0x8000000:0x200000</target_file></arg></da>";
    if (!xsendText(xml)) return false;
    const std::string r1 = getResponseText();
    if (r1 == "ERR!UNSUPPORTED") {
        const std::string endXml = getResponseText();
        if (endXml.find("CMD:END") != std::string::npos) {
            ack();
            getResponseText(); /* CMD:START */
        }
        outEnabled = false;
        return true;
    }
    if (r1 != "OK") {
        m_lastError = "GET-SYS-PROPERTY(DA.SLA) rejected: " + r1;
        return false;
    }
    std::string payload;
    if (!downloadXmlPayload(payload)) return false;
    const size_t itemPos = payload.find("item key=");
    if (itemPos != std::string::npos) {
        const size_t gt = payload.find('>', itemPos);
        const size_t lt = (gt != std::string::npos) ? payload.find('<', gt + 1) : std::string::npos;
        if (gt != std::string::npos && lt != std::string::npos) {
            const std::string val = payload.substr(gt + 1, lt - (gt + 1));
            outEnabled = (val != "DISABLED");
            return true;
        }
    }
    return false;
}

bool CMtkXmlFlashSession::queryDevFwInfo(SMtkXmlDevInfo &outInfo) {
    outInfo = SMtkXmlDevInfo{};
    const std::string xml =
        "<?xml version=\"1.0\" encoding=\"utf-8\"?><da><version>1.0</version>"
        "<command>CMD:SECURITY-GET-DEV-FW-INFO</command>"
        "<arg><target_file>MEM://0x8000000:0x100000</target_file></arg></da>";
    if (!xsendText(xml)) return false;
    const std::string r1 = getResponseText();
    if (r1 != "OK") {
        m_lastError = "SECURITY-GET-DEV-FW-INFO rejected: " + r1;
        return false;
    }
    std::string payload;
    if (!downloadXmlPayload(payload)) return false;

    const std::string rndHex = extractXmlField(payload, "rnd");
    const std::string hridHex = extractXmlField(payload, "hrid");
    const std::string socidHex = extractXmlField(payload, "socid");
    if (!rndHex.empty()) outInfo.rnd = hexDecode(rndHex);
    if (!hridHex.empty()) outInfo.hrid = hexDecode(hridHex);
    if (!socidHex.empty()) outInfo.socid = hexDecode(socidHex);
    return !outInfo.rnd.empty() || !outInfo.hrid.empty() || !outInfo.socid.empty();
}

bool CMtkXmlFlashSession::handleDaSla(const MtkDaSlaSignFn &signer) {
    std::vector<uint8_t> signature;
    if (signer) {
        SMtkXmlDevInfo devInfo;
        if (!queryDevFwInfo(devInfo) || devInfo.rnd.empty()) {
            m_lastError = "XMLFlash DA SLA failed to obtain <rnd> challenge";
            return false;
        }
        if (!signer(devInfo.rnd, signature) || signature.empty()) {
            m_lastError = "XMLFlash DA SLA RSA-OAEP-SHA256 signer failed";
            return false;
        }
    } else {
        signature.assign(0x100U, 0x00U);
    }

    char xmlBuf[384];
    std::snprintf(xmlBuf, sizeof(xmlBuf),
                  "<?xml version=\"1.0\" encoding=\"utf-8\"?><da><version>1.0</version>"
                  "<command>CMD:SECURITY-SET-FLASH-POLICY</command>"
                  "<arg><source_file>MEM://0x8000000:0x%zx</source_file></arg></da>",
                  signature.size());
    if (!xsendText(xmlBuf)) return false;
    const std::string r1 = getResponseText();
    if (r1 != "OK") {
        m_lastError = "SECURITY-SET-FLASH-POLICY rejected: " + r1;
        return false;
    }
    const std::string dwnReq = getResponseText();
    if (dwnReq.find("CMD:DOWNLOAD-FILE") == std::string::npos) {
        m_lastError = "SECURITY-SET-FLASH-POLICY expected CMD:DOWNLOAD-FILE";
        return false;
    }
    const std::string pktStr = extractXmlField(dwnReq, "packet_length");
    const uint32_t pktLen = static_cast<uint32_t>(parseHexOrDec(pktStr));
    if (!ack()) return false;
    return uploadXmlData(signature.data(), signature.size(), pktLen > 0 ? pktLen : 0x1000U, false);
}

bool CMtkXmlFlashSession::handleAllInOneSignature(const std::string& filename,
                                                  const std::vector<uint8_t>& data,
                                                  uint32_t hostOffset,uint32_t packetLength) {
    char xml[1024];
    if(filename.empty()) std::snprintf(xml,sizeof(xml),"<?xml version=\"1.0\" encoding=\"utf-8\"?><da><version>1.0</version><command>CMD:SECURITY-SET-ALLINONE-SIGNATURE</command><arg><source_file>MEM://0x%x:0x%zx</source_file></arg></da>",hostOffset,data.size());
    else std::snprintf(xml,sizeof(xml),"<?xml version=\"1.0\" encoding=\"utf-8\"?><da><version>1.0</version><command>CMD:SECURITY-SET-ALLINONE-SIGNATURE</command><arg><source_file>%s</source_file></arg></da>",filename.c_str());
    if(!xsendText(xml))return false;
    const auto r=getResponseText(); if(r!="OK"){m_lastError="SECURITY-SET-ALLINONE-SIGNATURE rejected: "+r;return false;}
    const auto req=getResponseText();if(req.find("CMD:DOWNLOAD-FILE")==std::string::npos){m_lastError="SECURITY-SET-ALLINONE-SIGNATURE expected CMD:DOWNLOAD-FILE";return false;}
    const auto packet=extractXmlField(req,"packet_length");const uint32_t pkt=packet.empty()?packetLength:static_cast<uint32_t>(parseHexOrDec(packet));
    if(!ack())return false;return uploadXmlData(data.data(),data.size(),pkt?pkt:packetLength,false);
}

bool CMtkXmlFlashSession::heapbaitStage3(const std::string& filename,const std::vector<uint8_t>&overflow,
                                         const std::vector<uint8_t>&trigger,uint32_t advertisedLength){
    char xml[6000];std::snprintf(xml,sizeof(xml),"<?xml version=\"1.0\" encoding=\"utf-8\"?><da><version>1.0</version><command>CMD:SECURITY-SET-ALLINONE-SIGNATURE</command><arg><source_file>%s</source_file></arg></da>",filename.c_str());
    if(!xsendText(xml)||getResponseText()!="OK")return false;
    if(!ackHexValue(advertisedLength)||getResponseText()!="OK")return false;
    if(!ackHexValue(0)||!xsendRaw(overflow.data(),overflow.size()))return false;
    const auto sent=getResponseText();if(sent.find("OK")==std::string::npos)return false;
    if(!xsendRaw(trigger.data(),trigger.size()))return false;
    const auto result=getResponseText(5000);if(result!="ERR")return false;
    const auto end=getResponseText(5000);if(end.find("CMD:END")==std::string::npos)return false;
    if(!ack())return false;const auto start=getResponseText(5000);if(start.find("CMD:START")==std::string::npos)return false;
    return ack();
}

bool CMtkXmlFlashSession::verifyWriteAllowed(const char *opName, const SMtkWriteAuthorization &auth) {
    if (m_strictReadOnly || !auth.allowFlashMutation || auth.auditReason.empty()) {
        m_lastError = std::string("Strict Read-Only guard blocked ") + opName +
                      ": flash mutation is disabled";
        std::fprintf(stderr, "[STRICT-READ-ONLY] Blocked XMLFlash %s (strict=%d, optIn=%d, reason='%s')\n",
                     opName,
                     m_strictReadOnly ? 1 : 0,
                     auth.allowFlashMutation ? 1 : 0,
                     auth.auditReason.c_str());
        return false;
    }
    return true;
}

bool CMtkXmlFlashSession::writeFlash(uint64_t byteAddr,
                                     const uint8_t *data,
                                     size_t byteLength,
                                     const SMtkWriteAuthorization &auth,
                                     const std::string &partitionRegion) {
    if (!verifyWriteAllowed("writeFlash", auth)) {
        return false;
    }
    if (byteLength == 0) return true;
    if (!data) {
        m_lastError = "XMLFlash writeFlash null buffer";
        return false;
    }

    const size_t alignedLen = ((byteLength + 511U) / 512U) * 512U;
    std::vector<uint8_t> padded(alignedLen, 0);
    std::memcpy(padded.data(), data, byteLength);

    char xmlBuf[512];
    std::snprintf(xmlBuf, sizeof(xmlBuf),
                  "<?xml version=\"1.0\" encoding=\"utf-8\"?><da><version>1.0</version>"
                  "<command>CMD:WRITE-FLASH</command><arg>"
                  "<partition>%s</partition>"
                  "<offset>0x%llx</offset>"
                  "<source_file>MEM://0x8000000:0x%zx</source_file></arg></da>",
                  partitionRegion.c_str(),
                  static_cast<unsigned long long>(byteAddr),
                  alignedLen);
    if (!xsendText(xmlBuf)) return false;
    const std::string r1 = getResponseText();
    if (r1 != "OK") {
        m_lastError = "CMD:WRITE-FLASH rejected: " + r1;
        return false;
    }

    const std::string fsOp = getResponseText();
    if (fsOp.find("CMD:FILE-SYS-OPERATION") == std::string::npos ||
        extractXmlField(fsOp, "key") != "FILE-SIZE") {
        m_lastError = "CMD:WRITE-FLASH expected FILE-SYS-OPERATION(FILE-SIZE)";
        return false;
    }
    if (!ack()) return false;
    if (!ackHexValue(static_cast<uint64_t>(alignedLen))) return false;

    const std::string dwnReq = getResponseText();
    if (dwnReq.find("CMD:DOWNLOAD-FILE") == std::string::npos) {
        m_lastError = "CMD:WRITE-FLASH expected CMD:DOWNLOAD-FILE";
        return false;
    }
    const uint32_t pktLen = static_cast<uint32_t>(parseHexOrDec(extractXmlField(dwnReq, "packet_length")));
    if (!ack()) return false;
    return uploadXmlData(padded.data(), padded.size(), pktLen > 0 ? pktLen : 0x100000U, true);
}

bool CMtkXmlFlashSession::writeFlashFromFile(uint64_t byteAddr,
                                             uint64_t maxLength,
                                             const std::string &inPath,
                                             const SMtkWriteAuthorization &auth,
                                             uint64_t fileOffset,
                                             const std::string &partitionRegion) {
    if (!verifyWriteAllowed("writeFlashFromFile", auth)) {
        return false;
    }
    std::ifstream ifs(std::filesystem::u8path(inPath), std::ios::binary);
    if (!ifs.is_open()) {
        m_lastError = "XMLFlash writeFlashFromFile cannot open: " + inPath;
        return false;
    }
    ifs.seekg(0, std::ios::end);
    const std::streamoff totalSize = ifs.tellg();
    if (totalSize < 0 || fileOffset >= static_cast<uint64_t>(totalSize)) {
        m_lastError = "XMLFlash writeFlashFromFile invalid file offset";
        return false;
    }
    const uint64_t avail = static_cast<uint64_t>(totalSize) - fileOffset;
    const uint64_t toWrite = (maxLength > 0) ? (std::min)(avail, maxLength) : avail;
    ifs.seekg(static_cast<std::streamoff>(fileOffset), std::ios::beg);
    std::vector<uint8_t> buf(static_cast<size_t>(toWrite));
    if (toWrite > 0 && !ifs.read(reinterpret_cast<char *>(buf.data()), static_cast<std::streamsize>(toWrite))) {
        m_lastError = "XMLFlash writeFlashFromFile read error";
        return false;
    }
    return writeFlash(byteAddr, buf.data(), buf.size(), auth, partitionRegion);
}

bool CMtkXmlFlashSession::formatFlash(uint64_t byteAddr,
                                      uint64_t byteLength,
                                      const SMtkWriteAuthorization &auth,
                                      const std::string &partitionRegion) {
    if (!verifyWriteAllowed("formatFlash", auth)) {
        return false;
    }
    char xmlBuf[512];
    std::snprintf(xmlBuf, sizeof(xmlBuf),
                  "<?xml version=\"1.0\" encoding=\"utf-8\"?><da><version>1.0</version>"
                  "<command>CMD:ERASE-FLASH</command><arg>"
                  "<partition>%s</partition>"
                  "<offset>0x%llx</offset>"
                  "<length>0x%llx</length></arg></da>",
                  partitionRegion.c_str(),
                  static_cast<unsigned long long>(byteAddr),
                  static_cast<unsigned long long>(byteLength));
    if (!xsendText(xmlBuf)) return false;
    const std::string r1 = getResponseText(5000);
    if (r1 != "OK") {
        m_lastError = "CMD:ERASE-FLASH rejected: " + r1;
        return false;
    }
    const std::string endXml = getResponseText(5000);
    if (endXml.find("CMD:END") != std::string::npos) {
        const std::string res = extractXmlField(endXml, "result");
        ack();
        getResponseText(); /* CMD:START */
        return res.empty() || res == "OK";
    }
    return endXml == "OK";
}

} // namespace mtk
} // namespace qunlocking
