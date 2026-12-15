/*
 * password_generators.h
 * Reconstructed C++17 declarations for Android forensic candidate generators:
 *   - CPasswordGenerator        (VA 0x1403c12e0..0x1403c2ff0, PasswordGenerator.cpp)
 *   - CDictionaryGenerator      (VA 0x140408740..0x140408c90, DictionaryGenerator.cpp)
 *   - CGestureGenerator         (VA 0x140408ca0..0x1404095d0, CGestureGenerator.cpp)
 *   - CPinGenerator             (VA 0x140409700..0x140409960, CPinGenerator.cpp)
 *   - CSmartPasswordGenerator   (VA 0x14040ac50..0x14040e220, CSmartPasswordGenerator.cpp)
 *
 * Source evidence: android_unlocking/src/16_password_scheduler_generators_and_gpu.c
 */
#ifndef MOBILEDIT_QUNLOCKING_PASSWORD_GENERATORS_H
#define MOBILEDIT_QUNLOCKING_PASSWORD_GENERATORS_H

#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include "qunlocking/qt_ghidra_compat.h"

namespace qunlocking {

/* ============================================================================
 * CPasswordGenerator — abstract base for candidate sequence enumerators
 * Layout (Ghidra FUN_140408740 / FUN_140408ca0 / FUN_140409700 / FUN_14040ac50):
 *   +0x00  const void *vftable
 *   +0x08  QJsonObject m_config (0x10 B -> sizeof base == 0x18)
 *
 * Vftable slots observed in FUN_140381040 / FUN_1403835c0:
 *   [0] +0x00  ~CPasswordGenerator()
 *   [1] +0x08  bool init()
 *   [2] +0x10  int64_t count() const
 *   [3] +0x18  QString next()
 * ============================================================================ */
class CPasswordGenerator {
public:
    CPasswordGenerator() noexcept = default;
    explicit CPasswordGenerator(const QJsonObject &cfg) noexcept : m_config(cfg) {}
    virtual ~CPasswordGenerator();

    /* [vft +0x08] Initialize internal state/files before enumeration */
    virtual bool init() = 0;

    /* [vft +0x10] Total candidate count in this generator */
    virtual int64_t count() const = 0;

    /* [vft +0x18] Advance cursor and return next candidate (empty QString if exhausted) */
    virtual QString next() = 0;

    /* Reset enumeration cursor to the beginning */
    virtual void reset() = 0;

    const QJsonObject &config() const noexcept { return m_config; }
    void setConfig(const QJsonObject &cfg) noexcept { m_config = cfg; }

    /* [VA: 0x1403c21e0 | FUN_1403c21e0] Long human-readable description */
    QString describeLong() const;

    /* [VA: 0x1403c2a10 | FUN_1403c2a10] Short summary label */
    QString describeShort() const;

    /* [VA: 0x1403c12e0 | FUN_1403c12e0] Factory parsing JSON generator array */
    static std::vector<std::shared_ptr<CPasswordGenerator>>
    createFromJsonArray(const QJsonArray &arr);

    /* [VA: 0x1403c2200 | FUN_1403c2200] Long description from JSON config object */
    static QString describeConfigLong(const QJsonObject &cfg);

    /* [VA: 0x1403c2a30 | FUN_1403c2a30] Short description from JSON config object */
    static QString describeConfigShort(const QJsonObject &cfg);

protected:
    QJsonObject m_config; /* +0x08..+0x17 */
};

/* ============================================================================
 * CDictionaryGenerator — line-based dictionary candidate enumerator (0x30 B)
 * [VA: 0x140408740..0x140408c90 | DictionaryGenerator.cpp]
 *   +0x18  QString m_path
 *   +0x20  entries list
 *   +0x28  int32_t m_index (initialized to -1)
 * ============================================================================ */
class CDictionaryGenerator : public CPasswordGenerator {
public:
    explicit CDictionaryGenerator(const QString &path,
                                  const QString &baseDir = QString());
    /* In-memory convenience constructor for testing & embedded wordlists */
    CDictionaryGenerator(const QString &label,
                         const std::vector<QString> &lines);
    ~CDictionaryGenerator() override;

    bool init() override;
    int64_t count() const override;
    QString next() override;
    void reset() override;

    const QString &path() const noexcept { return m_path; }
    const std::vector<QString> &entries() const noexcept { return m_entries; }

    /* Parse raw UTF-8 dictionary text using exact FUN_1404089e0 rules:
     * skip leading "//" header comment lines before first entry, skip empty lines. */
    static std::vector<QString> parseDictionaryText(const std::string &utf8Text);

private:
    QString              m_path;
    QString              m_baseDir;
    std::vector<QString> m_entries;
    int32_t              m_cursor = -1;
    bool                 m_preloaded = false;
};

/* ============================================================================
 * CPinGenerator — fixed-length masked numeric PIN enumerator (0x48 B)
 * [VA: 0x140409700..0x140409960 | CPinGenerator]
 *   +0x18  int32_t m_size
 *   +0x1C  int32_t m_wildcardCount
 *   +0x20  int64_t m_totalCount (10 ^ wildcardCount)
 *   +0x28  int32_t m_counter
 *   +0x30  std::vector<int32_t> m_mask (-1 for '?', literal Latin-1 char otherwise)
 * ============================================================================ */
class CPinGenerator : public CPasswordGenerator {
public:
    CPinGenerator(int32_t size, const QString &pattern = QString());
    ~CPinGenerator() override;

    bool init() override;
    int64_t count() const override;
    QString next() override;
    void reset() override;

    int32_t pinSize() const noexcept { return m_size; }
    int32_t wildcardCount() const noexcept { return m_wildcardCount; }
    const QString &pattern() const noexcept { return m_pattern; }

private:
    int32_t              m_size = 0;
    int32_t              m_wildcardCount = 0;
    int64_t              m_totalCount = 0;
    int64_t              m_counter = 0;
    QString              m_pattern;
    std::vector<int32_t> m_mask;
};

/* ============================================================================
 * CGestureGenerator — Android 3x3 lock-screen pattern DFS enumerator (0x40 B)
 * [VA: 0x140408ca0..0x1404095d0, DAT_143665f78 @ FUN_140077590]
 *   +0x18  int32_t m_gridSize (= 3, cells '1'..'9' via row * gridSize + '1' + col)
 *   +0x1C  int32_t m_minSize
 *   +0x20  int32_t m_maxSize
 *   +0x28  int64_t m_totalCount
 *   +0x30  per-length vector of generated pattern strings
 *   +0x38  int32_t m_lenIdx (initialized to m_minSize - 1)
 *   +0x3C  int32_t m_itemIdx
 * ============================================================================ */
class CGestureGenerator : public CPasswordGenerator {
public:
    CGestureGenerator(int32_t minSize, int32_t maxSize, int32_t gridSize = 3);
    ~CGestureGenerator() override;

    bool init() override;
    int64_t count() const override;
    QString next() override;
    void reset() override;

    int32_t gridSize() const noexcept { return m_gridSize; }
    int32_t minSize() const noexcept { return m_minSize; }
    int32_t maxSize() const noexcept { return m_maxSize; }

private:
    void extendDfs(int32_t row, int32_t col, const std::string &current);

    int32_t                               m_gridSize = 3;
    int32_t                               m_minSize = 4;
    int32_t                               m_maxSize = 9;
    int64_t                               m_totalCount = 0;
    std::vector<std::vector<std::string>> m_byLength;
    int32_t                               m_lenIdx = 0;
    size_t                                m_itemIdx = 0;
};

/* ============================================================================
 * CSmartPasswordGenerator — personal-info / date / leet candidate generator (0x78 B)
 * [VA: 0x14040ac50..0x14040e220, leet table @ FUN_1400776b0]
 * Case modes (FUN_1403c12e0):
 *   0 = caseSensitive (as-is)
 *   1 = lowerCase
 *   2 = camelCase (TitleCase)
 *   3 = upperCase
 * ============================================================================ */
class CSmartPasswordGenerator : public CPasswordGenerator {
public:
    enum CaseMode : int32_t {
        CaseAsIs  = 0,
        LowerCase = 1,
        CamelCase = 2,
        UpperCase = 3,
    };

    CSmartPasswordGenerator(const QString &dataOrPath,
                            const std::vector<int32_t> &caseModes,
                            int32_t minSize,
                            int32_t maxSize,
                            bool isFile,
                            bool mangleWords,
                            bool mangleNumbers);
    ~CSmartPasswordGenerator() override;

    bool init() override;
    int64_t count() const override;
    QString next() override;
    void reset() override;

    /* [VA: 0x14040dae0] Expand YYYY-MM-DD date into the 12 MOBILedit date strings */
    static std::vector<std::string> expandDateFormats(int year, int month, int day);

private:
    QString                  m_inlineData;
    QString                  m_filePath;
    std::vector<int32_t>     m_caseModes;
    int32_t                  m_minSize = 1;
    int32_t                  m_maxSize = 32;
    bool                     m_isFile = false;
    bool                     m_mangleWords = false;
    bool                     m_mangleNumbers = false;
    std::vector<std::string> m_candidates;
    size_t                   m_cursor = 0;
};

} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_PASSWORD_GENERATORS_H */
