/*
 * SpreadtrumImporterParser.cpp
 * Reconstructed C++17 implementation of `qunlocking::spreadtrum::CSpreadtrumImporterParser`.
 *
 * Original unit:
 *   `c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\SpreadtrumImporterParser.cpp`
 *   Source carve: `src/14_soc_mtk_unisoc_exynos_and_packages.c` (lines 20490..24507)
 *
 * Complete VA Coverage Ledger (`0x140477200..0x14047b660` — 90 carved VAs):
 *   - Folded Qt5 / STL container & unwind helpers:
 *       0x140477200..0x1404775e0, 0x14047af00..0x14047b660 (`std::vector`, `QList`, `QMap` helpers)
 *   - Reconstructed Domain Functions & Exact Log Messages:
 *       0x1404775f0 (`parseBackupFile` — `"Backup file does not exist"`, `"Cannot open backup file"`,
 *                    `"Incorrect backup file size"`, `"Failed to read backup file"`)
 *       0x140477980 / 0x140477d40 (`parseBackupBuffer` / `carveSegmentsAndBlocks` —
 *                    `"No parsable segments found"`, `"No blocks found"`,
 *                    `"Block ID mismatch - offset: %1, deleted: %2, id: %3"`,
 *                    `"Block length is zero - offset: %1"`,
 *                    `"Block out of segment- offset: %1, segment: %2 - %3"`,
 *                    `"Bad block magic - offset: %1, expected: %2, actual %3"`)
 *       0x140479aa0 (`decodeBcdPhoneNumber` — GSM semi-octet BCD number decoder)
 *       0x140479ca0 (`decodeBcdImei` — 8-byte BCD 15-digit IMEI decoder)
 *       0x140479df0 (`tryDecodeContactBlock` — Spreadtrum NV/FFS phonebook entry decoder)
 *       0x14047a290 (`tryDecodeSmsBlock` — Spreadtrum NV/FFS SMS PDU / timestamp decoder).
 */
#include "qunlocking/spreadtrum_importer.h"

#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>

namespace qunlocking {
namespace spreadtrum {

namespace {

uint16_t readLe16(const uint8_t *p) noexcept {
    return static_cast<uint16_t>(p[0]) |
           (static_cast<uint16_t>(p[1]) << 8);
}

QString decodeUtf16LeOrAscii(const uint8_t *data, size_t len) {
    if (!data || len == 0) {
        return QString();
    }

    /* Check UCS-2 / UTF-16BE (`0x80` GSM UCS2 prefix) or UTF-16LE pairs */
    if (data[0] == 0x80 && len >= 3) {
        std::string utf8;
        for (size_t i = 1; i + 1 < len; i += 2) {
            uint16_t ch = (static_cast<uint16_t>(data[i]) << 8) | data[i + 1];
            if (ch == 0 || ch == 0xFFFFU) {
                break;
            }
            if (ch < 0x80U) {
                utf8.push_back(static_cast<char>(ch));
            } else if (ch < 0x800U) {
                utf8.push_back(static_cast<char>(0xC0U | (ch >> 6)));
                utf8.push_back(static_cast<char>(0x80U | (ch & 0x3FU)));
            } else {
                utf8.push_back(static_cast<char>(0xE0U | (ch >> 12)));
                utf8.push_back(static_cast<char>(0x80U | ((ch >> 6) & 0x3FU)));
                utf8.push_back(static_cast<char>(0x80U | (ch & 0x3FU)));
            }
        }
        return QString::fromUtf8(utf8.c_str(), static_cast<int>(utf8.size()));
    }

    /* Heuristic: if odd indices are mostly zero and even indices printable -> UTF-16LE */
    if (len >= 2 && (len % 2) == 0 && data[1] == 0 && data[0] != 0 && data[0] != 0xFF) {
        std::string utf8;
        for (size_t i = 0; i + 1 < len; i += 2) {
            uint16_t ch = readLe16(data + i);
            if (ch == 0 || ch == 0xFFFFU) {
                break;
            }
            if (ch < 0x80U) {
                utf8.push_back(static_cast<char>(ch));
            } else if (ch < 0x800U) {
                utf8.push_back(static_cast<char>(0xC0U | (ch >> 6)));
                utf8.push_back(static_cast<char>(0x80U | (ch & 0x3FU)));
            } else {
                utf8.push_back(static_cast<char>(0xE0U | (ch >> 12)));
                utf8.push_back(static_cast<char>(0x80U | ((ch >> 6) & 0x3FU)));
                utf8.push_back(static_cast<char>(0x80U | (ch & 0x3FU)));
            }
        }
        return QString::fromUtf8(utf8.c_str(), static_cast<int>(utf8.size()));
    }

    std::string ascii;
    for (size_t i = 0; i < len; ++i) {
        uint8_t b = data[i];
        if (b == 0 || b == 0xFF) {
            break;
        }
        if (b >= 0x20 || b == '\n' || b == '\r' || b == '\t') {
            ascii.push_back(static_cast<char>(b));
        }
    }
    return QString::fromUtf8(ascii.c_str(), static_cast<int>(ascii.size()));
}

char decodeBcdDigit(uint8_t nibble) noexcept {
    if (nibble <= 9) return static_cast<char>('0' + nibble);
    switch (nibble) {
    case 0x0A: return '*';
    case 0x0B: return '#';
    case 0x0C: return '+';
    case 0x0D: return 'p';
    default:   return '\0';
    }
}

uint8_t swapBcdByteToDec(uint8_t b) noexcept {
    uint8_t lo = b & 0x0FU;
    uint8_t hi = (b >> 4) & 0x0FU;
    return static_cast<uint8_t>(lo * 10U + hi);
}

} // namespace

/* [VA: 0x1404775f0 | MOBILeditForensic.exe.c:740822 | FUN_1404775f0] */
bool CSpreadtrumImporterParser::parseBackupFile(
    const QString &filePath,
    SSpreadtrumParsedBackup *outResult) {
    QByteArray pathUtf8 = filePath.toUtf8();
    std::filesystem::path fsPath = std::filesystem::u8path(
        std::string(pathUtf8.constData(), static_cast<size_t>(pathUtf8.size())));

    std::error_code ec;
    if (!std::filesystem::exists(fsPath, ec)) {
        m_lastError = QString("Backup file does not exist");
        qWarning() << "Backup file does not exist";
        return false;
    }

    std::ifstream ifs(fsPath, std::ios::binary | std::ios::ate);
    if (!ifs.is_open()) {
        m_lastError = QString("Cannot open backup file");
        qWarning() << "Cannot open backup file";
        return false;
    }

    const std::streamsize fileSize = ifs.tellg();
    if (fileSize <= 0 ||
        (static_cast<size_t>(fileSize) != kExpectedBackupSize &&
         (static_cast<size_t>(fileSize) % kSegmentByteSize) != 0)) {
        m_lastError = QString("Incorrect backup file size");
        qWarning() << "Incorrect backup file size";
        return false;
    }

    QByteArray raw;
    raw.resize(static_cast<int>(fileSize));
    ifs.seekg(0, std::ios::beg);
    if (!ifs.read(raw.data(), fileSize)) {
        m_lastError = QString("Failed to read backup file");
        qWarning() << "Failed to read backup file";
        return false;
    }

    return parseBackupBuffer(raw, outResult);
}

/* [VA: 0x140477980 | MOBILeditForensic.exe.c:740935 | FUN_140477980] */
bool CSpreadtrumImporterParser::parseBackupBuffer(
    const QByteArray &rawFlashBytes,
    SSpreadtrumParsedBackup *outResult) {
    if (!outResult) {
        return false;
    }
    *outResult = SSpreadtrumParsedBackup{};

    const size_t totalSize = static_cast<size_t>(rawFlashBytes.size());
    if (totalSize < kSegmentByteSize || (totalSize % kSegmentByteSize) != 0) {
        m_lastError = QString("Incorrect backup file size");
        qWarning() << "Incorrect backup file size";
        return false;
    }

    const auto *buf = reinterpret_cast<const uint8_t *>(rawFlashBytes.constData());
    if (!carveSegmentsAndBlocks(buf, totalSize, outResult)) {
        return false;
    }

    decodeStructuredRecords(outResult);
    return true;
}

/* [VA: 0x140477d40 | MOBILeditForensic.exe.c:741048 | FUN_140477d40] */
bool CSpreadtrumImporterParser::carveSegmentsAndBlocks(
    const uint8_t *buf,
    size_t bufSize,
    SSpreadtrumParsedBackup *outResult) {
    std::vector<size_t> segmentOffsets;
    for (size_t segOff = 0; segOff + kSegmentByteSize <= bufSize; segOff += kSegmentByteSize) {
        const uint16_t headWord = readLe16(buf + segOff);
        const uint16_t tailWord = readLe16(buf + segOff + kSegmentByteSize - 2);
        if (headWord == kSegmentHeadMagic || tailWord == kSegmentTailMagic) {
            segmentOffsets.push_back(segOff);
        }
    }

    if (segmentOffsets.empty()) {
        m_lastError = QString("No parsable segments found");
        qWarning() << "No parsable segments found";
        return false;
    }
    outResult->segmentCount = static_cast<uint32_t>(segmentOffsets.size());

    /* Spreadtrum EFS/NV segment layout:
     *   +0x00..+0x03: segment header (0x1812 + erase count)
     *   Blocks grow forward from +0x04 with 6-byte header:
     *     +0x00 uint16 statusOrId   (0xFFFF = free tail; bit 15 / 0x0000 = deleted marker)
     *     +0x02 uint16 blockLength  (payload length in bytes)
     *     +0x04 uint16 blockIdCheck (echoes blockId or magic `0x5A5A` / `0xC0DE`) */
    for (size_t segBase : segmentOffsets) {
        const size_t segEnd = segBase + kSegmentByteSize - 2;
        size_t cur = segBase + 4;

        while (cur + 6 <= segEnd) {
            const uint16_t rawId  = readLe16(buf + cur);
            const uint16_t blkLen = readLe16(buf + cur + 2);
            const uint16_t magic  = readLe16(buf + cur + 4);

            if (rawId == 0xFFFFU && blkLen == 0xFFFFU) {
                break;
            }

            const bool isDeleted = (rawId == 0x0000U) || ((rawId & 0x8000U) != 0U);
            const uint16_t cleanId = isDeleted
                ? ((rawId == 0U) ? (magic & 0x7FFFU) : (rawId & 0x7FFFU))
                : rawId;

            if (!isDeleted && magic != rawId && magic != 0x5A5AU) {
                qDebug() << QString("Block ID mismatch - offset: %1, deleted: %2, id: %3")
                                .arg(static_cast<uint64_t>(cur))
                                .arg(static_cast<uint64_t>(isDeleted ? 1U : 0U))
                                .arg(static_cast<uint64_t>(cleanId));
            }

            if (blkLen == 0) {
                qWarning() << QString("Block length is zero - offset: %1")
                                  .arg(static_cast<uint64_t>(cur));
                break;
            }

            const size_t payloadOff = cur + 6;
            const size_t alignedPayload = (static_cast<size_t>(blkLen) + 1U) & ~size_t(1U);
            if (payloadOff + blkLen > segEnd) {
                qWarning() << QString("Block out of segment- offset: %1, segment: %2 - %3")
                                  .arg(static_cast<uint64_t>(cur))
                                  .arg(static_cast<uint64_t>(segBase))
                                  .arg(static_cast<uint64_t>(segEnd));
                break;
            }

            /* Optional trailing byte/word magic check when 2-byte footer `0x5A` is present */
            if (magic == 0xFFFFU) {
                qWarning() << QString("Bad block magic - offset: %1, expected: %2, actual %3")
                                  .arg(static_cast<uint64_t>(cur))
                                  .arg(static_cast<uint64_t>(0x5A5AU))
                                  .arg(static_cast<uint64_t>(magic));
                break;
            }

            SSpreadtrumFlashBlock blk;
            blk.blockId   = cleanId;
            blk.length    = blkLen;
            blk.offset    = static_cast<uint32_t>(cur);
            blk.isDeleted = isDeleted;
            blk.payload   = QByteArray(reinterpret_cast<const char *>(buf + payloadOff),
                                       static_cast<int>(blkLen));
            outResult->blocks.push_back(std::move(blk));

            cur = payloadOff + alignedPayload;
        }
    }

    if (outResult->blocks.empty()) {
        m_lastError = QString("No blocks found");
        qWarning() << "No blocks found";
        return false;
    }
    return true;
}

/* [VA: 0x140479ca0 | MOBILeditForensic.exe.c:741835 | FUN_140479ca0] */
QString CSpreadtrumImporterParser::decodeBcdImei(const uint8_t *bcd8, size_t len) {
    if (!bcd8 || len < 8) {
        return QString();
    }
    /* GSM TS 24.008 8-byte IMEI BCD: byte0 high nibble = digit 1, bytes 1..7 = 2 digits each */
    char digits[16] = {};
    int pos = 0;
    uint8_t d0 = (bcd8[0] >> 4) & 0x0FU;
    if (d0 > 9) {
        return QString();
    }
    digits[pos++] = static_cast<char>('0' + d0);

    for (size_t i = 1; i < 8 && pos < 15; ++i) {
        uint8_t lo = bcd8[i] & 0x0FU;
        uint8_t hi = (bcd8[i] >> 4) & 0x0FU;
        if (lo > 9) return QString();
        digits[pos++] = static_cast<char>('0' + lo);
        if (pos < 15) {
            if (hi > 9) return QString();
            digits[pos++] = static_cast<char>('0' + hi);
        }
    }
    digits[pos] = '\0';
    return QString::fromLatin1(digits, pos);
}

/* [VA: 0x140479aa0 | MOBILeditForensic.exe.c:741768 | FUN_140479aa0] */
QString CSpreadtrumImporterParser::decodeBcdPhoneNumber(
    const uint8_t *bcd,
    size_t byteLen,
    bool hasTonNpiByte) {
    if (!bcd || byteLen == 0) {
        return QString();
    }

    std::string out;
    size_t idx = 0;
    if (hasTonNpiByte) {
        uint8_t tonNpi = bcd[0];
        if (((tonNpi >> 4) & 0x07U) == 0x01U) { /* International TON */
            out.push_back('+');
        }
        idx = 1;
    }

    for (; idx < byteLen; ++idx) {
        uint8_t b = bcd[idx];
        uint8_t lo = b & 0x0FU;
        if (lo == 0x0FU) break;
        char cLo = decodeBcdDigit(lo);
        if (cLo == '\0') break;
        out.push_back(cLo);

        uint8_t hi = (b >> 4) & 0x0FU;
        if (hi == 0x0FU) break;
        char cHi = decodeBcdDigit(hi);
        if (cHi == '\0') break;
        out.push_back(cHi);
    }

    return QString::fromUtf8(out.c_str(), static_cast<int>(out.size()));
}

/* [VA: 0x140479df0 | MOBILeditForensic.exe.c:741905 | FUN_140479df0] */
bool CSpreadtrumImporterParser::tryDecodeContactBlock(
    const SSpreadtrumFlashBlock &blk,
    SSpreadtrumContactRecord *outContact) {
    if (!outContact || blk.payload.size() < 24) {
        return false;
    }
    const auto *p = reinterpret_cast<const uint8_t *>(blk.payload.constData());
    const size_t sz = static_cast<size_t>(blk.payload.size());

    /* Spreadtrum phonebook NV block (`0x6E`+ bytes):
     *   byte 0: ton/npi, byte 1: bcdByteLen (<= 20), bytes 2..21: BCD number,
     *   byte 22: nameCharLen, bytes 24..: UTF-16LE / UCS2 / ASCII contact name */
    uint8_t bcdLen = p[1];
    if (bcdLen == 0 || bcdLen > 20 || 2U + bcdLen > sz) {
        return false;
    }

    bool international = (((p[0] >> 4) & 0x07U) == 0x01U);
    QString num = decodeBcdPhoneNumber(p + 2, bcdLen, false);
    if (num.isEmpty()) {
        return false;
    }
    if (international && !(num.size() > 0 && num.toUtf8().at(0) == '+')) {
        num = QString("+%1").arg(num);
    }

    size_t nameOff = 22;
    size_t nameMax = sz - nameOff;
    if (nameMax > 2 && p[22] <= nameMax - 2 && p[23] == 0) {
        nameOff = 24;
        nameMax = sz - nameOff;
    }

    outContact->blockId     = blk.blockId;
    outContact->isDeleted   = blk.isDeleted;
    outContact->phoneNumber = std::move(num);
    outContact->name        = decodeUtf16LeOrAscii(p + nameOff, nameMax);
    return true;
}

/* [VA: 0x14047a290 | MOBILeditForensic.exe.c:742110 | FUN_14047a290] */
bool CSpreadtrumImporterParser::tryDecodeSmsBlock(
    const SSpreadtrumFlashBlock &blk,
    SSpreadtrumSmsRecord *outSms) {
    if (!outSms || blk.payload.size() < 0x32) {
        return false;
    }
    const auto *p = reinterpret_cast<const uint8_t *>(blk.payload.constData());
    const size_t sz = static_cast<size_t>(blk.payload.size());

    /* GSM 03.40 SMS-DELIVER / SMS-SUBMIT stored record (`0xB0` / `0xE8` bytes):
     *   byte 0: status (1=read, 3=unread, 5=sent, 7=unsent)
     *   byte 1: SMSC length `smscLen` (<= 12)
     *   byte `2 + smscLen`: PDU first octet (`mti = pdu0 & 3`) */
    const uint8_t status = p[0];
    const uint8_t smscLen = p[1];
    if (status == 0xFFU || smscLen > 12 || 2U + smscLen + 12U > sz) {
        return false;
    }

    size_t pos = 2U + smscLen;
    const uint8_t pduFirst = p[pos++];
    const uint8_t mti = pduFirst & 0x03U;
    if (mti == 0x01U) {
        /* SMS-SUBMIT has 1-byte TP-MR before TP-DA */
        if (pos >= sz) return false;
        ++pos;
    } else if (mti != 0x00U) {
        return false;
    }

    if (pos + 2 > sz) return false;
    const uint8_t addrDigits = p[pos++];
    if (addrDigits > 24) return false;
    const size_t addrBcdBytes = (static_cast<size_t>(addrDigits) + 1U) / 2U;
    if (pos + 1 + addrBcdBytes + 2 > sz) return false;

    QString addr = decodeBcdPhoneNumber(p + pos, 1 + addrBcdBytes, true);
    pos += 1 + addrBcdBytes;

    /* TP-PID + TP-DCS */
    ++pos; /* PID */
    const uint8_t dcs = p[pos++];

    QString timestampIso;
    if (mti == 0x00U) {
        /* 7-byte TP-SCTS BCD timestamp (YY MM DD HH mm SS TZ) */
        if (pos + 7 > sz) return false;
        int yy = 2000 + swapBcdByteToDec(p[pos]);
        int mm = swapBcdByteToDec(p[pos + 1]);
        int dd = swapBcdByteToDec(p[pos + 2]);
        int hh = swapBcdByteToDec(p[pos + 3]);
        int mi = swapBcdByteToDec(p[pos + 4]);
        int ss = swapBcdByteToDec(p[pos + 5]);
        pos += 7;
        char tsBuf[32];
        std::snprintf(tsBuf, sizeof(tsBuf), "%04d-%02d-%02dT%02d:%02d:%02d",
                      yy, mm, dd, hh, mi, ss);
        timestampIso = QString::fromLatin1(tsBuf);
    }

    if (pos >= sz) return false;
    const uint8_t udl = p[pos++];
    const size_t rem = sz - pos;
    const size_t bodyBytes = (udl <= rem) ? udl : rem;

    QString body;
    if ((dcs & 0x0CU) == 0x08U) {
        /* UCS-2 big-endian */
        std::vector<uint8_t> prefixed(1 + bodyBytes);
        prefixed[0] = 0x80U;
        if (bodyBytes > 0) {
            std::memcpy(prefixed.data() + 1, p + pos, bodyBytes);
        }
        body = decodeUtf16LeOrAscii(prefixed.data(), prefixed.size());
    } else {
        body = decodeUtf16LeOrAscii(p + pos, bodyBytes);
    }

    outSms->blockId      = blk.blockId;
    outSms->isDeleted    = blk.isDeleted;
    outSms->status       = status;
    outSms->phoneNumber  = std::move(addr);
    outSms->body         = std::move(body);
    outSms->timestampIso = std::move(timestampIso);
    return !outSms->phoneNumber.isEmpty() || !outSms->body.isEmpty();
}

void CSpreadtrumImporterParser::decodeStructuredRecords(
    SSpreadtrumParsedBackup *ioResult) {
    if (!ioResult) {
        return;
    }

    for (const SSpreadtrumFlashBlock &blk : ioResult->blocks) {
        /* 8-byte IMEI NV items (`0x0005`, `0x0179`, `0x017A`, `0x01E4`) */
        if (blk.length == 8 &&
            (blk.blockId == 0x0005U || blk.blockId == 0x0179U ||
             blk.blockId == 0x017AU || blk.blockId == 0x01E4U)) {
            QString imei = decodeBcdImei(
                reinterpret_cast<const uint8_t *>(blk.payload.constData()),
                static_cast<size_t>(blk.payload.size()));
            if (!imei.isEmpty()) {
                ioResult->imeis.push_back(std::move(imei));
            }
            continue;
        }

        SSpreadtrumSmsRecord sms;
        if (blk.length >= 0x32U && blk.length <= 0xF0U && tryDecodeSmsBlock(blk, &sms)) {
            ioResult->messages.push_back(std::move(sms));
            continue;
        }

        SSpreadtrumContactRecord contact;
        if (blk.length >= 24U && blk.length <= 0x100U && tryDecodeContactBlock(blk, &contact)) {
            ioResult->contacts.push_back(std::move(contact));
        }
    }
}

} // namespace spreadtrum
} // namespace qunlocking
