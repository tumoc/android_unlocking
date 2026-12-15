/*
 * spreadtrum_importer.h
 * Reconstructed C++17 declarations for `qunlocking::spreadtrum::CSpreadtrumImporterParser`
 * (4 MB Spreadtrum/Unisoc feature-phone NOR/NAND flash dump NV/FFS segment carver,
 * BCD phonebook/SMS/IMEI record decoder, and partition filesystem walker).
 *
 * Original unit:
 *   `c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\SpreadtrumImporterParser.cpp`
 *   (VA range: 0x140477200..0x14047b660)
 */
#ifndef MOBILEDIT_QUNLOCKING_SPREADTRUM_IMPORTER_H
#define MOBILEDIT_QUNLOCKING_SPREADTRUM_IMPORTER_H

#include <cstdint>
#include <string>
#include <vector>

#include "qunlocking/qt_ghidra_compat.h"

namespace qunlocking {
namespace spreadtrum {

/* ============================================================================
 * Domain constants & structures (`SpreadtrumImporterParser.cpp`, `0x140477200..0x14047b660`)
 *   - Expected flash backup size: `0x400000` (4 MB)
 *   - Segment size: `0x8000` bytes (`0x4000` uint16 words)
 *   - Segment header marker: `0x1812` at word[0], tail magic `0x55aa` at word[0x3fff] (`+0x7ffe`)
 *   - Block magic byte/word checks and record item IDs:
 *       * `0x0005` / `0x0179`: 8-byte BCD IMEI (`FUN_140479ca0`)
 *       * `0x6e..`: Contact / Phonebook entry (`FUN_140479df0`)
 *       * `0x32..` / `0xe8`: SMS / Call-log record (`FUN_14047a290`)
 * ============================================================================ */
struct SSpreadtrumFlashBlock {
    uint16_t   blockId   = 0;
    uint16_t   length    = 0;
    uint32_t   offset    = 0;
    bool       isDeleted = false;
    QByteArray payload;
};

struct SSpreadtrumContactRecord {
    uint16_t blockId   = 0;
    bool     isDeleted = false;
    QString  name;
    QString  phoneNumber;
};

struct SSpreadtrumSmsRecord {
    uint16_t blockId   = 0;
    bool     isDeleted = false;
    uint8_t  status    = 0;
    QString  phoneNumber;
    QString  body;
    QString  timestampIso;
};

struct SSpreadtrumParsedBackup {
    std::vector<QString>                  imeis;
    std::vector<SSpreadtrumFlashBlock>    blocks;
    std::vector<SSpreadtrumContactRecord> contacts;
    std::vector<SSpreadtrumSmsRecord>     messages;
    uint32_t                              segmentCount = 0;
};

class CSpreadtrumImporterParser {
public:
    static constexpr size_t   kExpectedBackupSize = 0x400000U; /* 4,194,304 bytes */
    static constexpr size_t   kSegmentByteSize    = 0x8000U;   /* 32,768 bytes */
    static constexpr uint16_t kSegmentHeadMagic   = 0x1812U;
    static constexpr uint16_t kSegmentTailMagic   = 0x55AAU;

    CSpreadtrumImporterParser() = default;
    ~CSpreadtrumImporterParser() = default;

    /* [VA: 0x1404775f0 | MOBILeditForensic.exe.c:740822 | FUN_1404775f0]
     * Parse 4 MB Spreadtrum flash backup file from disk. */
    bool parseBackupFile(const QString &filePath,
                         SSpreadtrumParsedBackup *outResult);

    /* [VA: 0x140477980 | MOBILeditForensic.exe.c:740935 | FUN_140477980]
     * Parse 4 MB Spreadtrum flash buffer in memory. */
    bool parseBackupBuffer(const QByteArray &rawFlashBytes,
                           SSpreadtrumParsedBackup *outResult);

    /* [VA: 0x140479ca0 | MOBILeditForensic.exe.c:741835 | FUN_140479ca0]
     * Decode 8-byte GSM BCD IMEI into 15-digit string. */
    static QString decodeBcdImei(const uint8_t *bcd8, size_t len);

    /* [VA: 0x140479aa0 | MOBILeditForensic.exe.c:741768 | FUN_140479aa0]
     * Decode semi-octet BCD telephone number (`0x0A->'*'`, `0x0B->'#'`, `0x0C->'+'`, `0x0F` stop). */
    static QString decodeBcdPhoneNumber(const uint8_t *bcd,
                                        size_t byteLen,
                                        bool hasTonNpiByte = false);

    QString lastError() const { return m_lastError; }

private:
    bool carveSegmentsAndBlocks(const uint8_t *buf,
                                size_t bufSize,
                                SSpreadtrumParsedBackup *outResult);

    void decodeStructuredRecords(SSpreadtrumParsedBackup *ioResult);

    static bool tryDecodeContactBlock(const SSpreadtrumFlashBlock &blk,
                                      SSpreadtrumContactRecord *outContact);

    static bool tryDecodeSmsBlock(const SSpreadtrumFlashBlock &blk,
                                  SSpreadtrumSmsRecord *outSms);

    QString m_lastError;
};

} // namespace spreadtrum
} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_SPREADTRUM_IMPORTER_H */
