/*
 * mtk/MtkLegacyDaProtocol.cpp
 * Strictly Read-Only MediaTek Legacy DA protocol implementation in C++17.
 */
#include "qunlocking/mtk/mtk_legacy_da.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>

namespace qunlocking {
namespace mtk {

namespace {

uint16_t rdBe16(const uint8_t *p) {
    return (static_cast<uint16_t>(p[0]) << 8) | static_cast<uint16_t>(p[1]);
}

uint32_t rdBe32(const uint8_t *p) {
    return (static_cast<uint32_t>(p[0]) << 24) |
           (static_cast<uint32_t>(p[1]) << 16) |
           (static_cast<uint32_t>(p[2]) << 8) |
           static_cast<uint32_t>(p[3]);
}

void wrBe16(uint8_t *p, uint16_t v) {
    p[0] = static_cast<uint8_t>((v >> 8) & 0xFFU);
    p[1] = static_cast<uint8_t>(v & 0xFFU);
}

void wrBe32(uint8_t *p, uint32_t v) {
    p[0] = static_cast<uint8_t>((v >> 24) & 0xFFU);
    p[1] = static_cast<uint8_t>((v >> 16) & 0xFFU);
    p[2] = static_cast<uint8_t>((v >> 8) & 0xFFU);
    p[3] = static_cast<uint8_t>(v & 0xFFU);
}

void wrBe64(uint8_t *p, uint64_t v) {
    wrBe32(p + 0, static_cast<uint32_t>((v >> 32) & 0xFFFFFFFFULL));
    wrBe32(p + 4, static_cast<uint32_t>(v & 0xFFFFFFFFULL));
}

uint16_t legacyCrcWord(const uint8_t *data, size_t len) {
    uint32_t sum = 0;
    for (size_t i = 0; i < len; ++i) {
        sum += data[i];
    }
    return static_cast<uint16_t>(sum & 0xFFFFU);
}

} // namespace

bool CMtkLegacyDaSession::readExactChunked(uint8_t *outBuf, size_t length, uint32_t timeoutMs) {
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

bool CMtkLegacyDaSession::syncAndSetupStage2(uint8_t bromVer, uint8_t blVer, uint16_t hwCode) {
    uint8_t syncByte = 0;
    if (!m_transport.readExact(&syncByte, 1, 2000) || syncByte != 0xC0U) {
        m_lastError = "Legacy DA sync byte 0xC0 not received";
        return false;
    }

    /* Send standard Legacy DA Stage 2 configuration block */
    std::vector<uint8_t> cfg;
    cfg.push_back(bromVer);
    cfg.push_back(blVer);
    uint8_t u16[2], u32[4];
    wrBe16(u16, 0x0008U); /* m_nor_chip */
    cfg.insert(cfg.end(), u16, u16 + 2);
    cfg.push_back(0x00U);  /* m_nor_chip_select */
    wrBe32(u32, 0x7007FFFFU); /* m_nand_acccon */
    cfg.insert(cfg.end(), u32, u32 + 4);
    cfg.push_back(0x01U);  /* bmtflag */
    wrBe32(u32, 0x00000000U); /* bmtpartsize */
    cfg.insert(cfg.end(), u32, u32 + 4);
    cfg.push_back(0x01U);  /* force_charge = On */
    cfg.push_back((hwCode == 0x6583U) ? 0x00U : 0x01U); /* resetkeys */
    cfg.push_back(0x02U);  /* EXT_26M */
    cfg.push_back(0x00U);  /* msdc_boot_ch */

    if (!m_transport.write(cfg.data(), cfg.size())) {
        m_lastError = "Failed to send Legacy DA stage 2 config";
        return false;
    }

    uint8_t errBuf[4] = {};
    if (!m_transport.readExact(errBuf, 4, 3000)) {
        m_lastError = "Legacy DA stage 2 config response timeout";
        return false;
    }
    const uint32_t errCode = rdBe32(errBuf);
    if (errCode != 0) {
        m_lastError = "Legacy DA stage 2 error: " + std::to_string(errCode);
        return false;
    }
    return true;
}

bool CMtkLegacyDaSession::checkUsbStatus(uint8_t *outSpeed) {
    const uint8_t cmd = kCmdUsbCheckStatus; /* 0x72 */
    if (!m_transport.write(&cmd, 1)) return false;
    uint8_t ack = 0;
    if (!m_transport.readExact(&ack, 1, 1000) || ack != kRspAck) {
        return false;
    }
    uint8_t speed = 0;
    if (!m_transport.readExact(&speed, 1, 1000)) {
        return false;
    }
    if (outSpeed) *outSpeed = speed;
    return true;
}

bool CMtkLegacyDaSession::sdmmcSwitchPartition(uint8_t partType) {
    uint8_t cmd = kCmdSdmmcSwitchPart;
    if (!m_transport.write(&cmd, 1)) return false;
    uint8_t ack = 0;
    if (!m_transport.readExact(&ack, 1, 1000) || ack != kRspAck) {
        m_lastError = "Legacy DA SDMMC_SWITCH_PART NACK";
        return false;
    }
    if (!m_transport.write(&partType, 1)) return false;
    uint8_t st = 0;
    return m_transport.readExact(&st, 1, 1000);
}

bool CMtkLegacyDaSession::finish(uint32_t bootMode) {
    const uint8_t cmd = kCmdFinish; /* 0xD9 */
    if (!m_transport.write(&cmd, 1)) return false;
    uint8_t ack1 = 0;
    if (!m_transport.readExact(&ack1, 1, 2000) || ack1 != kRspAck) {
        m_lastError = "Legacy DA FINISH_CMD NACK";
        return false;
    }
    uint8_t valBuf[4];
    wrBe32(valBuf, bootMode);
    if (!m_transport.write(valBuf, sizeof(valBuf))) return false;
    uint8_t ack2 = 0;
    if (!m_transport.readExact(&ack2, 1, 2000) || ack2 != kRspAck) {
        m_lastError = "Legacy DA FINISH_CMD completion NACK";
        return false;
    }
    return true;
}

bool CMtkLegacyDaSession::readFlash(uint64_t byteAddr,
                                    uint64_t byteLength,
                                    const MtkReadChunkFn &onChunk,
                                    uint8_t partType) {
    if (byteLength == 0) return true;
    if (!onChunk) return false;

    if (partType != 0U) {
        sdmmcSwitchPartition(partType);
    }

    static constexpr uint32_t kPacketSize = 0x100000U; /* 1 MB */
    uint8_t req[23] = {};
    req[0] = kCmdRead; /* 0xD6 */
    req[1] = 0x0CU;    /* Host: Linux/Standard */
    req[2] = 0x02U;    /* Storage: EMMC */
    wrBe64(req + 3, byteAddr);
    wrBe64(req + 11, byteLength);
    wrBe32(req + 19, kPacketSize);

    if (!m_transport.write(req, sizeof(req))) {
        m_lastError = "Legacy DA READ_CMD write failed";
        return false;
    }
    uint8_t ack = 0;
    if (!m_transport.readExact(&ack, 1, 2000) || ack != kRspAck) {
        uint8_t nack = kRspNack;
        m_transport.write(&nack, 1);
        m_lastError = "Legacy DA READ_CMD rejected";
        return false;
    }

    uint64_t remaining = byteLength;
    while (remaining > 0) {
        const size_t step = static_cast<size_t>((std::min)(remaining, static_cast<uint64_t>(kPacketSize)));
        std::vector<uint8_t> chunk(step);
        if (!readExactChunked(chunk.data(), step, 5000)) {
            m_lastError = "Legacy DA data chunk short read";
            return false;
        }
        uint8_t csBuf[2] = {};
        if (!m_transport.readExact(csBuf, 2, 2000)) {
            m_lastError = "Legacy DA checksum short read";
            return false;
        }
        const uint16_t devCs = rdBe16(csBuf);
        const uint16_t calcCs = legacyCrcWord(chunk.data(), chunk.size());
        (void)devCs;
        (void)calcCs;

        if (!onChunk(chunk.data(), chunk.size())) {
            m_lastError = "Legacy DA read consumer aborted";
            return false;
        }

        uint8_t ackByte = kRspAck;
        if (!m_transport.write(&ackByte, 1)) {
            m_lastError = "Legacy DA ACK write failed";
            return false;
        }
        remaining -= step;
    }
    return true;
}

bool CMtkLegacyDaSession::readFlashToBuffer(uint64_t byteAddr,
                                            uint64_t byteLength,
                                            std::vector<uint8_t> &outBuf,
                                            uint8_t partType) {
    outBuf.clear();
    outBuf.reserve(static_cast<size_t>(byteLength));
    return readFlash(
        byteAddr,
        byteLength,
        [&](const uint8_t *data, size_t len) {
            outBuf.insert(outBuf.end(), data, data + len);
            return true;
        },
        partType);
}

bool CMtkLegacyDaSession::readFlashToFile(uint64_t byteAddr,
                                          uint64_t byteLength,
                                          const std::string &outPath,
                                          uint8_t partType) {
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
        partType);
}

bool CMtkLegacyDaSession::readGptPartitions(std::vector<SMtkGptPartition> &outParts,
                                            uint32_t sectorSize,
                                            uint8_t partType) {
    const uint64_t gptBytes = (std::max)(static_cast<uint64_t>(sectorSize) * 34ULL, 0x10000ULL);
    std::vector<uint8_t> gptBuf;
    if (!readFlashToBuffer(0, gptBytes, gptBuf, partType)) {
        return false;
    }
    return parseGptBuffer(gptBuf.data(), gptBuf.size(), sectorSize, outParts);
}

bool CMtkLegacyDaSession::verifyWriteAllowed(const char *opName, const SMtkWriteAuthorization &auth) {
    if (m_strictReadOnly || !auth.allowFlashMutation || auth.auditReason.empty()) {
        m_lastError = std::string("Strict Read-Only guard blocked ") + opName +
                      ": flash mutation is disabled";
        std::fprintf(stderr, "[STRICT-READ-ONLY] Blocked Legacy DA %s (strict=%d, optIn=%d, reason='%s')\n",
                     opName,
                     m_strictReadOnly ? 1 : 0,
                     auth.allowFlashMutation ? 1 : 0,
                     auth.auditReason.c_str());
        return false;
    }
    return true;
}

bool CMtkLegacyDaSession::writeFlash(uint64_t byteAddr,
                                     const uint8_t *data,
                                     size_t byteLength,
                                     const SMtkWriteAuthorization &auth,
                                     uint8_t partType,
                                     uint8_t storageType) {
    if (!verifyWriteAllowed("writeFlash", auth)) {
        return false;
    }
    if (byteLength == 0) return true;
    if (!data) {
        m_lastError = "Legacy DA writeFlash null buffer";
        return false;
    }

    const size_t alignedLen = ((byteLength + 511U) / 512U) * 512U;
    static constexpr uint32_t kPacketSize = 0x100000U; /* 1 MB */

    uint8_t hdr[23] = {};
    hdr[0] = kCmdSdmmcWriteData; /* 0x62 */
    hdr[1] = storageType;        /* 0x02 = EMMC */
    hdr[2] = partType;
    wrBe64(hdr + 3, byteAddr);
    wrBe64(hdr + 11, static_cast<uint64_t>(alignedLen));
    wrBe32(hdr + 19, kPacketSize);

    if (!m_transport.write(hdr, sizeof(hdr))) {
        m_lastError = "Legacy DA SDMMC_WRITE_DATA header write failed";
        return false;
    }
    uint8_t ack = 0;
    if (!m_transport.readExact(&ack, 1, 2000) || ack != kRspAck) {
        m_lastError = "Legacy DA SDMMC_WRITE_DATA header NACK";
        return false;
    }

    size_t offset = 0;
    while (offset < alignedLen) {
        const uint8_t ackByte = kRspAck;
        if (!m_transport.write(&ackByte, 1)) {
            m_lastError = "Legacy DA write chunk ACK failed";
            return false;
        }
        const size_t step = (std::min)(static_cast<size_t>(kPacketSize), alignedLen - offset);
        std::vector<uint8_t> chunk(step, 0);
        if (offset < byteLength) {
            const size_t copyLen = (std::min)(step, byteLength - offset);
            std::memcpy(chunk.data(), data + offset, copyLen);
        }
        if (!m_transport.write(chunk.data(), chunk.size())) {
            m_lastError = "Legacy DA write chunk payload failed";
            return false;
        }
        uint8_t csBuf[2];
        wrBe16(csBuf, legacyCrcWord(chunk.data(), chunk.size()));
        if (!m_transport.write(csBuf, sizeof(csBuf))) {
            m_lastError = "Legacy DA write chunk checksum failed";
            return false;
        }
        uint8_t cont = 0;
        if (!m_transport.readExact(&cont, 1, 5000) || cont != kRspContChar) {
            m_lastError = "Legacy DA write chunk CONT_CHAR (0x69) not received";
            return false;
        }
        offset += step;
    }
    return true;
}

bool CMtkLegacyDaSession::writeFlashFromFile(uint64_t byteAddr,
                                             uint64_t maxLength,
                                             const std::string &inPath,
                                             const SMtkWriteAuthorization &auth,
                                             uint64_t fileOffset,
                                             uint8_t partType,
                                             uint8_t storageType) {
    if (!verifyWriteAllowed("writeFlashFromFile", auth)) {
        return false;
    }
    std::ifstream ifs(std::filesystem::u8path(inPath), std::ios::binary);
    if (!ifs.is_open()) {
        m_lastError = "Legacy DA writeFlashFromFile cannot open: " + inPath;
        return false;
    }
    ifs.seekg(0, std::ios::end);
    const std::streamoff totalSize = ifs.tellg();
    if (totalSize < 0 || fileOffset >= static_cast<uint64_t>(totalSize)) {
        m_lastError = "Legacy DA writeFlashFromFile invalid file offset";
        return false;
    }
    const uint64_t avail = static_cast<uint64_t>(totalSize) - fileOffset;
    const uint64_t toWrite = (maxLength > 0) ? (std::min)(avail, maxLength) : avail;
    ifs.seekg(static_cast<std::streamoff>(fileOffset), std::ios::beg);
    std::vector<uint8_t> buf(static_cast<size_t>(toWrite));
    if (toWrite > 0 && !ifs.read(reinterpret_cast<char *>(buf.data()), static_cast<std::streamsize>(toWrite))) {
        m_lastError = "Legacy DA writeFlashFromFile read error";
        return false;
    }
    return writeFlash(byteAddr, buf.data(), buf.size(), auth, partType, storageType);
}

bool CMtkLegacyDaSession::formatFlash(uint64_t byteAddr,
                                      uint64_t byteLength,
                                      const SMtkWriteAuthorization &auth,
                                      uint8_t partType,
                                      uint8_t storageType) {
    if (!verifyWriteAllowed("formatFlash", auth)) {
        return false;
    }
    if (partType != 0U) {
        if (!sdmmcSwitchPartition(partType)) {
            return false;
        }
    }
    uint8_t req[21] = {};
    req[0] = kCmdFormat;  /* 0xD4 */
    req[1] = storageType; /* 0x02 = EMMC */
    req[2] = 0x00U;       /* Nutil erase */
    req[3] = 0x00U;       /* Validation false */
    req[4] = 0x00U;       /* NUTL_ADDR_LOGICAL */
    wrBe64(req + 5, byteAddr);
    wrBe64(req + 13, byteLength);

    if (!m_transport.write(req, sizeof(req))) {
        m_lastError = "Legacy DA FORMAT_CMD write failed";
        return false;
    }

    uint8_t progress = 0;
    while (progress != 100U) {
        uint8_t ack1 = 0, ack2 = 0;
        if (!m_transport.readExact(&ack1, 1, 5000) || ack1 != kRspAck ||
            !m_transport.readExact(&ack2, 1, 5000) || ack2 != kRspAck) {
            m_lastError = "Legacy DA FORMAT_CMD ACK failed";
            return false;
        }
        uint8_t progInit[4] = {};
        if (!m_transport.readExact(progInit, 4, 5000) ||
            !m_transport.readExact(&progress, 1, 5000)) {
            m_lastError = "Legacy DA FORMAT_CMD progress short read";
            return false;
        }
        const uint8_t ackByte = kRspAck;
        if (!m_transport.write(&ackByte, 1)) {
            m_lastError = "Legacy DA FORMAT_CMD progress ACK write failed";
            return false;
        }
        if (progress == 0x64U) {
            uint8_t end1 = 0, end2 = 0;
            if (!m_transport.readExact(&end1, 1, 5000) || end1 != kRspAck ||
                !m_transport.readExact(&end2, 1, 5000) || end2 != kRspAck) {
                m_lastError = "Legacy DA FORMAT_CMD completion ACK failed";
                return false;
            }
            return true;
        }
    }
    return false;
}

} // namespace mtk
} // namespace qunlocking
