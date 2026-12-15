/*
 * DictionaryGenerator.cpp
 * Reconstructed C++17 implementations of the four concrete candidate generators
 * in `qunlocking`:
 *   1. CDictionaryGenerator    (VA 0x140408740..0x140408c90)
 *   2. CGestureGenerator       (VA 0x140408ca0..0x1404095d0, DAT_143665f78 @ 0x140077590)
 *   3. CPinGenerator           (VA 0x140409700..0x140409960)
 *   4. CSmartPasswordGenerator (VA 0x14040ac50..0x14040e220, leet map @ 0x1400776b0)
 *
 * Original TU: c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\DictionaryGenerator.cpp
 *              (+ CPinGenerator, CGestureGenerator, CSmartPasswordGenerator)
 * Carved source: android_unlocking/src/16_password_scheduler_generators_and_gpu.c
 */
#include "qunlocking/password_generators.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <fstream>
#include <set>
#include <sstream>
#include <unordered_set>

namespace qunlocking {

namespace {

inline std::string qstrToStd(const QString &s) {
    const QByteArray u8 = s.toUtf8();
    if (u8.size() <= 0 || u8.constData() == nullptr) {
        return std::string();
    }
    return std::string(u8.constData(), static_cast<size_t>(u8.size()));
}

inline QString stdToQstr(const std::string &s) {
    return QString::fromUtf8(s.c_str(), static_cast<int>(s.size()));
}

inline bool isRelativePath(const std::string &p) {
    if (p.empty()) return true;
    if (p[0] == '/' || p[0] == '\\') return false;
    if (p.size() >= 2 && std::isalpha(static_cast<unsigned char>(p[0])) && p[1] == ':') {
        return false;
    }
    return true;
}

/* [VA: 0x140077590 | MOBILeditForensic.exe.c:30726 | DAT_143665f78]
 * Exact 16 (dRow, dCol) ray-stepping vectors for Android 3x3 gesture enumeration:
 * high32 = dRow, low32 = dCol in the original 64-bit QPoint table. */
struct GridDelta {
    int32_t dRow;
    int32_t dCol;
};

constexpr GridDelta kGestureDirectionVectors[16] = {
    {-1, -1}, /* 0xffffffffffffffff */
    {-1,  0}, /* 0xffffffff00000000 */
    {-1, +1}, /* 0xffffffff00000001 */
    { 0, -1}, /* 0x00000000ffffffff */
    { 0, +1}, /* 0x0000000000000001 */
    {+1, -1}, /* 0x00000001ffffffff */
    {+1,  0}, /* 0x0000000100000000 */
    {+1, +1}, /* 0x0000000100000001 */
    {+1, +2}, /* 0x0000000100000002 */
    {+2, +1}, /* 0x0000000200000001 */
    {+2, -1}, /* 0x00000002ffffffff */
    {+1, -2}, /* 0x00000001fffffffe */
    {-1, -2}, /* 0xfffffffffffffffe */
    {-2, -1}, /* 0xfffffffeffffffff */
    {-2, +1}, /* 0xfffffffe00000001 */
    {-1, +2}, /* 0xffffffff00000002 */
};

/* [VA: 0x1400776b0 | MOBILeditForensic.exe.c:30763]
 * Exact leet character replacement map used by CSmartPasswordGenerator::mangleWords. */
std::vector<std::string> leetReplacementsForChar(char ch) {
    switch (static_cast<char>(std::tolower(static_cast<unsigned char>(ch)))) {
    case 'a': return {"4", "@"};
    case 'b': return {"8", "\xC3\x9F"};           /* '8', U+00DF 'ß' */
    case 'e': return {"3", "\xE2\x82\xAC", "\xC2\xA3"}; /* '3', U+20AC '€', U+00A3 '£' */
    case 'i': return {"1", "!"};
    case 'l': return {"1", "!"};
    case 'o': return {"0"};
    case 's': return {"5", "$"};
    case 't': return {"7"};
    case 'z': return {"2"};
    default:  return {};
    }
}

std::string applyCaseMode(const std::string &word, int32_t mode) {
    if (word.empty()) return word;
    std::string out = word;
    switch (mode) {
    case CSmartPasswordGenerator::LowerCase:
        for (char &c : out) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        break;
    case CSmartPasswordGenerator::UpperCase:
        for (char &c : out) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        break;
    case CSmartPasswordGenerator::CamelCase:
        out[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(out[0])));
        for (size_t i = 1; i < out.size(); ++i) {
            out[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(out[i])));
        }
        break;
    case CSmartPasswordGenerator::CaseAsIs:
    default:
        break;
    }
    return out;
}

bool tryParseIsoOrDotDate(const std::string &tok, int &year, int &month, int &day) {
    int a = 0, b = 0, c = 0;
    char sep1 = 0, sep2 = 0;
    if (std::sscanf(tok.c_str(), "%d%c%d%c%d", &a, &sep1, &b, &sep2, &c) == 5 &&
        (sep1 == '-' || sep1 == '.' || sep1 == '/') && sep1 == sep2) {
        if (a >= 1900 && a <= 2100 && b >= 1 && b <= 12 && c >= 1 && c <= 31) {
            year = a;
            month = b;
            day = c;
            return true;
        }
        if (c >= 1900 && c <= 2100 && b >= 1 && b <= 12 && a >= 1 && a <= 31) {
            day = a;
            month = b;
            year = c;
            return true;
        }
    }
    return false;
}

} // namespace

/* ============================================================================
 * 1. CDictionaryGenerator (VA 0x140408740..0x140408c90)
 * ============================================================================ */

/* [VA: 0x140408740 | MOBILeditForensic.exe.c:660268 | FUN_140408740] */
CDictionaryGenerator::CDictionaryGenerator(const QString &path, const QString &baseDir)
    : m_path(path), m_baseDir(baseDir), m_cursor(-1), m_preloaded(false) {
    QJsonObject cfg;
    cfg.insert("type", QJsonValue("dictionary"));
    cfg.insert("path", QJsonValue(path));
    m_config = cfg;
}

CDictionaryGenerator::CDictionaryGenerator(const QString &label,
                                           const std::vector<QString> &lines)
    : m_path(label), m_entries(lines), m_cursor(-1), m_preloaded(true) {
    QJsonObject cfg;
    cfg.insert("type", QJsonValue("dictionary"));
    cfg.insert("path", QJsonValue(label));
    cfg.insert("count", QJsonValue(static_cast<int>(m_entries.size())));
    m_config = cfg;
}

/* [VA: 0x1404087c0 | MOBILeditForensic.exe.c:660282 | FUN_1404087c0] */
CDictionaryGenerator::~CDictionaryGenerator() = default;

std::vector<QString> CDictionaryGenerator::parseDictionaryText(const std::string &utf8Text) {
    std::vector<QString> out;
    std::istringstream iss(utf8Text);
    std::string line;
    bool seenFirstEntry = false;
    bool firstLine = true;

    while (std::getline(iss, line)) {
        if (firstLine && line.size() >= 3 &&
            static_cast<uint8_t>(line[0]) == 0xEF &&
            static_cast<uint8_t>(line[1]) == 0xBB &&
            static_cast<uint8_t>(line[2]) == 0xBF) {
            line.erase(0, 3);
        }
        firstLine = false;
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        /* FUN_1404089e0: skip empty lines; before first real entry, skip "//" header comments */
        if (line.empty()) {
            continue;
        }
        if (!seenFirstEntry && line.size() >= 2 && line[0] == '/' && line[1] == '/') {
            continue;
        }
        seenFirstEntry = true;
        out.push_back(stdToQstr(line));
    }
    return out;
}

/* [VA: 0x1404089e0 | MOBILeditForensic.exe.c:660372 | FUN_1404089e0] */
bool CDictionaryGenerator::init() {
    m_cursor = -1;
    if (m_preloaded) {
        return !m_entries.empty();
    }

    m_entries.clear();
    std::string resolvedPath = qstrToStd(m_path);
    const std::string base = qstrToStd(m_baseDir);
    if (isRelativePath(resolvedPath) && !base.empty()) {
        if (base.back() == '/' || base.back() == '\\') {
            resolvedPath = base + resolvedPath;
        } else {
            resolvedPath = base + "/" + resolvedPath;
        }
    }

    std::ifstream ifs(resolvedPath, std::ios::binary);
    if (!ifs.is_open()) {
        return false;
    }
    std::ostringstream oss;
    oss << ifs.rdbuf();
    m_entries = parseDictionaryText(oss.str());
    return !m_entries.empty();
}

/* [VA: 0x140408870 | MOBILeditForensic.exe.c:660310 | FUN_140408870] */
int64_t CDictionaryGenerator::count() const {
    return static_cast<int64_t>(m_entries.size());
}

/* [VA: 0x140408890 | MOBILeditForensic.exe.c:660321 | FUN_140408890] */
QString CDictionaryGenerator::next() {
    const int32_t nextIdx = m_cursor + 1;
    m_cursor = nextIdx;
    if (nextIdx >= 0 && static_cast<size_t>(nextIdx) < m_entries.size()) {
        return m_entries[static_cast<size_t>(nextIdx)];
    }
    qWarning() << "Dictionary out of range";
    return QString();
}

/* [VA: 0x140408c90 | MOBILeditForensic.exe.c:660478 | FUN_140408c90] */
void CDictionaryGenerator::reset() {
    m_cursor = -1;
}

/* ============================================================================
 * 2. CPinGenerator (VA 0x140409700..0x140409960)
 * ============================================================================ */

/* [VA: 0x140409700 | MOBILeditForensic.exe.c:660965 | FUN_140409700] */
CPinGenerator::CPinGenerator(int32_t size, const QString &pattern)
    : m_size(size > 0 ? size : 0),
      m_wildcardCount(0),
      m_totalCount(0),
      m_counter(0),
      m_pattern(pattern) {
    std::string patStd = qstrToStd(pattern);
    if (static_cast<int32_t>(patStd.size()) != m_size) {
        patStd.assign(static_cast<size_t>(m_size), '?');
    }

    m_totalCount = (m_size > 0) ? 1 : 0;
    m_mask.reserve(static_cast<size_t>(m_size));
    for (int32_t i = 0; i < m_size; ++i) {
        const char ch = patStd[static_cast<size_t>(i)];
        if (ch == '?') {
            m_mask.push_back(-1);
            m_totalCount *= 10;
            ++m_wildcardCount;
        } else {
            m_mask.push_back(static_cast<int32_t>(static_cast<uint8_t>(ch)));
        }
    }

    QJsonObject cfg;
    cfg.insert("type", QJsonValue("pin"));
    cfg.insert("size", QJsonValue(m_size));
    if (!pattern.isEmpty()) {
        cfg.insert("pattern", QJsonValue(pattern));
    }
    m_config = cfg;
}

/* [VA: 0x1404098b0 | MOBILeditForensic.exe.c:661045 | FUN_1404098b0] */
CPinGenerator::~CPinGenerator() = default;

bool CPinGenerator::init() {
    m_counter = 0;
    return m_size > 0 && m_totalCount > 0;
}

/* [VA: 0x140409950 | MOBILeditForensic.exe.c:661075 | FUN_140409950] */
int64_t CPinGenerator::count() const {
    return m_totalCount;
}

/* [VA: 0x140409960 | MOBILeditForensic.exe.c:661083 | FUN_140409960] */
QString CPinGenerator::next() {
    if (m_counter >= m_totalCount || m_size <= 0) {
        return QString();
    }
    int64_t cur = m_counter++;
    std::string out(static_cast<size_t>(m_size), '0');
    for (int32_t i = static_cast<int32_t>(m_mask.size()) - 1; i >= 0; --i) {
        const int32_t slot = m_mask[static_cast<size_t>(i)];
        if (slot < 0) {
            out[static_cast<size_t>(i)] = static_cast<char>('0' + (cur % 10));
            cur /= 10;
        } else {
            out[static_cast<size_t>(i)] = static_cast<char>(slot);
        }
    }
    return stdToQstr(out);
}

void CPinGenerator::reset() {
    m_counter = 0;
}

/* ============================================================================
 * 3. CGestureGenerator (VA 0x140408ca0..0x1404095d0)
 * ============================================================================ */

/* [VA: 0x140408ca0 | MOBILeditForensic.exe.c:660486 | FUN_140408ca0] */
CGestureGenerator::CGestureGenerator(int32_t minSize, int32_t maxSize, int32_t gridSize)
    : m_gridSize(gridSize > 0 ? gridSize : 3),
      m_minSize(minSize > 0 ? minSize : 1),
      m_maxSize(maxSize >= minSize ? maxSize : minSize),
      m_totalCount(0),
      m_lenIdx(m_minSize - 1),
      m_itemIdx(0) {
    QJsonObject cfg;
    cfg.insert("type", QJsonValue("gesture"));
    cfg.insert("minSize", QJsonValue(m_minSize));
    cfg.insert("maxSize", QJsonValue(m_maxSize));
    m_config = cfg;
}

/* [VA: 0x140408d60 | MOBILeditForensic.exe.c:660516 | FUN_140408d60] */
CGestureGenerator::~CGestureGenerator() = default;

/* [VA: 0x140408f70 | MOBILeditForensic.exe.c:660625 | FUN_140408f70]
 * Recursive ray-stepping DFS: steps along each of the 16 direction vectors;
 * if an intermediate cell along the ray is already in `current`, continues
 * stepping along the same ray until hitting an unvisited cell or grid edge. */
void CGestureGenerator::extendDfs(int32_t row, int32_t col, const std::string &current) {
    if (static_cast<int32_t>(current.size()) >= m_maxSize) {
        return;
    }
    for (const GridDelta &vec : kGestureDirectionVectors) {
        int32_t r = row;
        int32_t c = col;
        char targetChar = 0;
        bool validMove = false;
        for (;;) {
            r += vec.dRow;
            c += vec.dCol;
            if (r < 0 || c < 0 || r >= m_gridSize || c >= m_gridSize) {
                validMove = false;
                break;
            }
            targetChar = static_cast<char>(m_gridSize * r + '1' + c);
            if (current.find(targetChar) == std::string::npos) {
                validMove = true;
                break;
            }
            /* Already visited intermediate cell -> ray-step over it! */
        }
        if (validMove) {
            std::string nextPattern = current;
            nextPattern.push_back(targetChar);
            const size_t bucketIdx = nextPattern.size() - 1;
            m_byLength[bucketIdx].push_back(nextPattern);
            extendDfs(r, c, nextPattern);
        }
    }
}

/* [VA: 0x140409270 | MOBILeditForensic.exe.c:660752 | FUN_140409270] */
bool CGestureGenerator::init() {
    m_byLength.clear();
    m_totalCount = 0;
    if (m_maxSize <= 0 || m_minSize <= 0 || m_minSize > m_maxSize || m_gridSize <= 0) {
        return false;
    }

    const int32_t maxCells = m_gridSize * m_gridSize;
    const int32_t effectiveMax = std::min(m_maxSize, maxCells);
    if (m_minSize > effectiveMax) {
        return false;
    }
    m_maxSize = effectiveMax;
    m_byLength.resize(static_cast<size_t>(m_maxSize));

    for (int32_t r = 0; r < m_gridSize; ++r) {
        for (int32_t c = 0; c < m_gridSize; ++c) {
            const char startCell = static_cast<char>(m_gridSize * r + '1' + c);
            const std::string seed(1u, startCell);
            m_byLength[0].push_back(seed);
            extendDfs(r, c, seed);
        }
    }

    for (int32_t len = m_minSize; len <= m_maxSize; ++len) {
        m_totalCount += static_cast<int64_t>(m_byLength[static_cast<size_t>(len - 1)].size());
    }
    reset();
    return m_totalCount > 0;
}

/* [VA: 0x140409120 | MOBILeditForensic.exe.c:660690 | FUN_140409120] */
int64_t CGestureGenerator::count() const {
    return m_totalCount;
}

/* [VA: 0x140409130 | MOBILeditForensic.exe.c:660698 | FUN_140409130] */
QString CGestureGenerator::next() {
    while (m_lenIdx >= 0 && static_cast<size_t>(m_lenIdx) < m_byLength.size()) {
        const auto &bucket = m_byLength[static_cast<size_t>(m_lenIdx)];
        if (m_itemIdx < bucket.size()) {
            return stdToQstr(bucket[m_itemIdx++]);
        }
        ++m_lenIdx;
        m_itemIdx = 0;
    }
    return QString();
}

void CGestureGenerator::reset() {
    m_lenIdx = m_minSize - 1;
    m_itemIdx = 0;
}

/* ============================================================================
 * 4. CSmartPasswordGenerator (VA 0x14040ac50..0x14040e220)
 * ============================================================================ */

/* [VA: 0x14040ac50 | MOBILeditForensic.exe.c:661844 | FUN_14040ac50] */
CSmartPasswordGenerator::CSmartPasswordGenerator(const QString &dataOrPath,
                                                 const std::vector<int32_t> &caseModes,
                                                 int32_t minSize,
                                                 int32_t maxSize,
                                                 bool isFile,
                                                 bool mangleWords,
                                                 bool mangleNumbers)
    : m_inlineData(isFile ? QString() : dataOrPath),
      m_filePath(isFile ? dataOrPath : QString()),
      m_caseModes(caseModes),
      m_minSize(minSize > 0 ? minSize : 1),
      m_maxSize(maxSize >= minSize && maxSize > 0 ? maxSize : 64),
      m_isFile(isFile),
      m_mangleWords(mangleWords),
      m_mangleNumbers(mangleNumbers),
      m_cursor(0) {
    if (m_caseModes.empty()) {
        m_caseModes.push_back(CaseAsIs);
    }
    QJsonObject cfg;
    cfg.insert("type", QJsonValue("smart"));
    cfg.insert("data", QJsonValue(dataOrPath));
    cfg.insert("isFile", QJsonValue(isFile));
    cfg.insert("minSize", QJsonValue(m_minSize));
    cfg.insert("maxSize", QJsonValue(m_maxSize));
    cfg.insert("mangleWords", QJsonValue(mangleWords));
    cfg.insert("mangleNumbers", QJsonValue(mangleNumbers));
    m_config = cfg;
}

/* [VA: 0x14040ae50 | MOBILeditForensic.exe.c:661970 | FUN_14040ae50] */
CSmartPasswordGenerator::~CSmartPasswordGenerator() = default;

/* [VA: 0x14040dae0 | MOBILeditForensic.exe.c:663995 | FUN_14040dae0]
 * Exact 12 QDate::toString formats emitted in FUN_14040dae0:
 *   ddMMyyyy, dMyyyy, ddMMyy, dMyy, yyyyMMdd, yyyyMd, yyMMdd, yyMd, ddMM, dM, yyyy, yy */
std::vector<std::string> CSmartPasswordGenerator::expandDateFormats(int year, int month, int day) {
    std::vector<std::string> out;
    const int yy = year % 100;
    char buf[32];

    auto pushFmt = [&](const char *fmt, auto... args) {
        std::snprintf(buf, sizeof(buf), fmt, args...);
        out.emplace_back(buf);
    };

    pushFmt("%02d%02d%04d", day, month, year); /* ddMMyyyy */
    pushFmt("%d%d%04d",     day, month, year); /* dMyyyy   */
    pushFmt("%02d%02d%02d", day, month, yy);   /* ddMMyy   */
    pushFmt("%d%d%02d",     day, month, yy);   /* dMyy     */
    pushFmt("%04d%02d%02d", year, month, day); /* yyyyMMdd */
    pushFmt("%04d%d%d",     year, month, day); /* yyyyMd   */
    pushFmt("%02d%02d%02d", yy, month, day);   /* yyMMdd   */
    pushFmt("%02d%d%d",     yy, month, day);   /* yyMd     */
    pushFmt("%02d%02d",     day, month);       /* ddMM     */
    pushFmt("%d%d",         day, month);       /* dM       */
    pushFmt("%04d",         year);             /* yyyy     */
    pushFmt("%02d",         yy);               /* yy       */
    return out;
}

bool CSmartPasswordGenerator::init() {
    m_candidates.clear();
    m_cursor = 0;

    std::string rawInput;
    if (m_isFile) {
        std::ifstream ifs(qstrToStd(m_filePath), std::ios::binary);
        if (!ifs.is_open()) {
            return false;
        }
        std::ostringstream oss;
        oss << ifs.rdbuf();
        rawInput = oss.str();
    } else {
        rawInput = qstrToStd(m_inlineData);
    }

    std::vector<std::string> words;
    std::vector<std::string> numbers;
    {
        std::string token;
        auto flushToken = [&]() {
            if (token.empty()) return;
            int y = 0, m = 0, d = 0;
            if (tryParseIsoOrDotDate(token, y, m, d)) {
                for (const auto &df : expandDateFormats(y, m, d)) {
                    numbers.push_back(df);
                }
            } else {
                const bool allDigits = std::all_of(token.begin(), token.end(), [](unsigned char c) {
                    return std::isdigit(c) != 0;
                });
                if (allDigits) {
                    numbers.push_back(token);
                } else {
                    words.push_back(token);
                }
            }
            token.clear();
        };

        for (char ch : rawInput) {
            if (std::isspace(static_cast<unsigned char>(ch)) || ch == ',' || ch == ';' || ch == '|') {
                flushToken();
            } else {
                token.push_back(ch);
            }
        }
        flushToken();
    }

    /* [VA: 0x14040d700 | FUN_14040d700] Append default numeric suffixes when mangleNumbers is on */
    if (m_mangleNumbers) {
        static const char *const kDefaultSuffixes[7] = {
            "1", "12", "123", "1234", "111", "11", "69"
        };
        for (const char *sfx : kDefaultSuffixes) {
            numbers.emplace_back(sfx);
        }
    }

    std::unordered_set<std::string> seen;
    auto emitCandidate = [&](const std::string &cand) {
        const int32_t len = static_cast<int32_t>(cand.size());
        if (len >= m_minSize && len <= m_maxSize) {
            if (seen.insert(cand).second) {
                m_candidates.push_back(cand);
            }
        }
    };

    std::vector<std::string> expandedWords;
    for (const std::string &w : words) {
        for (int32_t mode : m_caseModes) {
            const std::string cased = applyCaseMode(w, mode);
            expandedWords.push_back(cased);
            if (m_mangleWords) {
                for (size_t i = 0; i < cased.size(); ++i) {
                    const auto repls = leetReplacementsForChar(cased[i]);
                    for (const std::string &rep : repls) {
                        std::string mangled = cased.substr(0, i) + rep + cased.substr(i + 1);
                        expandedWords.push_back(std::move(mangled));
                    }
                }
            }
        }
    }

    for (const std::string &w : expandedWords) {
        emitCandidate(w);
    }
    for (const std::string &n : numbers) {
        emitCandidate(n);
    }
    for (const std::string &w : expandedWords) {
        for (const std::string &n : numbers) {
            emitCandidate(w + n);
            emitCandidate(n + w);
        }
    }
    /* Two-word combinations up to maxSize */
    if (expandedWords.size() <= 64) {
        for (size_t i = 0; i < expandedWords.size(); ++i) {
            for (size_t j = 0; j < expandedWords.size(); ++j) {
                if (i == j) continue;
                emitCandidate(expandedWords[i] + expandedWords[j]);
            }
        }
    }

    return !m_candidates.empty();
}

int64_t CSmartPasswordGenerator::count() const {
    return static_cast<int64_t>(m_candidates.size());
}

QString CSmartPasswordGenerator::next() {
    if (m_cursor < m_candidates.size()) {
        return stdToQstr(m_candidates[m_cursor++]);
    }
    return QString();
}

void CSmartPasswordGenerator::reset() {
    m_cursor = 0;
}

} // namespace qunlocking
