/*
 * UnlockingPackage.cpp
 * Reconstructed C++17 implementation of `qunlocking::CUnlockingPackageDb`.
 *
 * Original unit:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\UnlockingPackage.cpp
 *   Source carve: `src/14_soc_mtk_unisoc_exynos_and_packages.c` (lines 1..8560)
 *
 * Complete VA Coverage Ledger (`0x1403883b0..0x140395800` — 126 carved functions):
 *   - Folded Qt5 / MSVC STL container & RAII helpers:
 *       0x1403883b0..0x140389610 (QMap / QList / QVector / QHash detach, copy, free,
 *                                 node destructors, and unwind thunks -> `std::map` / `std::vector`)
 *       0x140393560..0x140393580 (`qunlocking::CUnlockingPackage` QString member getters/clearers;
 *                                 bridged via `/alternatename` in `ext_alternatenames.inc`)
 *       0x1403945f0..0x1403950e0 (QMap<QString,QByteArray> / QList<SKirinActionStep> RB-tree & vector helpers)
 *       0x140395620..0x140395800 (scalar deleting dtor & container cleanup thunks)
 *   - Reconstructed Domain Functions (100% SQL queries, JSON keys & log messages preserved):
 *       0x14038f4e0 (`openDatabase`), 0x140395100 (`closeDatabase`),
 *       0x140394340 (`splitPackageSubPath`), 0x140389670 (`ensurePayloadAvailable`),
 *       0x140389cf0 (`verifyJsonPayloads`), 0x140389be0 (`verifyUnlockingDataIdPayloads`),
 *       0x14038faa0 (`readPayloadBytes`), 0x14038ca70 (`loadPayloadsMapFromJson`),
 *       0x14038af80 (`queryCriteriaInternal`), 0x140389f20/0x140389fe0 (`queryCriteriaForChipset`),
 *       0x140392120/0x1403921e0 (`queryCriteriaForPhone`), 0x140391c00/0x140391c70 (`queryGenericCriteria`),
 *       0x14038ceb0 (`queryUnlockingDataIdsInternal`), 0x14038a150/0x14038a210 (`queryUnlockingDataIdsForChipset`),
 *       0x1403926f0/0x1403927b0 (`queryUnlockingDataIdsForPhone`), 0x140392020/0x1403920a0 (`queryGenericUnlockingDataIds`),
 *       0x140393200 (`querySupportedMethodsInternal`), 0x14038a090/0x14038a0f0 (`queryChipsetMethods`),
 *       0x140392630/0x140392690 (`queryPhoneMethods`), 0x140392eb0 (`queryModelsOrChipsetsInternal`),
 *       0x14038a2d0/0x14038a370 (`queryChipsetsByMethods`), 0x140392870/0x140392910 (`queryPhonesByMethods`),
 *       0x1403929c0/0x140392e70 (`queryModelsForUnlockingDataId`),
 *       0x140392290/0x1403925b0 (`queryPhoneIdsByManufacturerAndModel`),
 *       0x14038bb00/0x14038be60 (`queryManufacturerAndModel`),
 *       0x14038bea0/0x14038c0b0 (`queryPhoneIdByCodeName`),
 *       0x14038c0d0/0x14038c4e0 (`queryPhoneIdByVariant`),
 *       0x14038b270 (`queryEdlProgrammers`),
 *       0x14038c5c0 (`queryMtkBlobInternal`), 0x14038c510 (`queryMtkChipConfig`),
 *       0x14038c7c0 (`queryMtkDownloadAgent`), 0x14038d320 (`queryUnlockingsForPhoneId`),
 *       0x140395340 (`queryUnlockingDataJson`),
 *       0x14038dbc0/0x14038eef0/0x14038f190/0x14038f250/0x14038f2b0 (`queryInstructions*`),
 *       0x14038c950 (`getUnlockingNameAndDescription`), 0x14038f360 (`isPossibleReboot`),
 *       0x14038f3f0 (`isPossibleBoot`), 0x14038fce0 (`loadPrimaryPathPayload`),
 *       0x14038fe60 (`loadExynosRamdisksAndObex`), 0x1403905f0 (`loadTwrpPayload`),
 *       0x140390a80/0x140390bd0/0x1403916f0 (`loadSerPayloads`),
 *       0x140391a20 (`loadStockSerPayload`), 0x140391b10 (`loadStockRecoveryPayload`),
 *       0x140391510 (`loadNamedPathPayload`), 0x1403917f0 (`loadJsonAndPayloadsMap`),
 *       0x140390d50/0x140391190 (`loadKirinActionsById`), 0x1403935d0 (`parseKirinActionsJson`).
 */
#include "qunlocking/unlocking_package.h"

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>

namespace qunlocking {

namespace {

std::string toStdStr(const QString &s) {
    QByteArray utf8 = s.toUtf8();
    if (utf8.isEmpty()) {
        return std::string();
    }
    return std::string(utf8.constData(), static_cast<size_t>(utf8.size()));
}

QString fromSqliteColumnText(sqlite3_stmt *stmt, int col) {
    const unsigned char *txt = sqlite3_column_text(stmt, col);
    int byteLen = sqlite3_column_bytes(stmt, col);
    if (!txt || byteLen <= 0) {
        return QString();
    }
    return QString::fromUtf8(reinterpret_cast<const char *>(txt), byteLen);
}

QByteArray fromSqliteColumnBlob(sqlite3_stmt *stmt, int col) {
    const void *blob = sqlite3_column_blob(stmt, col);
    int byteLen = sqlite3_column_bytes(stmt, col);
    if (!blob || byteLen <= 0) {
        return QByteArray();
    }
    return QByteArray(static_cast<const char *>(blob), byteLen);
}

std::string joinQuotedList(const std::vector<QString> &items) {
    std::string out;
    for (size_t i = 0; i < items.size(); ++i) {
        if (i > 0) {
            out += ", ";
        }
        out.push_back('\'');
        out += toStdStr(items[i]);
        out.push_back('\'');
    }
    return out;
}

bool startsWithStr(const std::string &s, const char *prefix) {
    size_t n = std::strlen(prefix);
    return s.size() >= n && std::memcmp(s.data(), prefix, n) == 0;
}

uint64_t parseAddressUint64(const std::string &text, bool *outOk = nullptr) {
    if (text.empty()) {
        if (outOk) *outOk = false;
        return 0;
    }
    char *endPtr = nullptr;
    int base = 10;
    const char *start = text.c_str();
    if (text.size() > 2 && text[0] == '0' && (text[1] == 'x' || text[1] == 'X')) {
        base = 16;
        start += 2;
    }
    unsigned long long val = std::strtoull(start, &endPtr, base);
    if (outOk) {
        *outOk = (endPtr != start && *endPtr == '\0');
    }
    return static_cast<uint64_t>(val);
}

} // namespace

/* ============================================================================
 * Construction / Destruction / Lifecycle
 * ============================================================================ */

CUnlockingPackageDb::CUnlockingPackageDb() = default;

CUnlockingPackageDb::CUnlockingPackageDb(std::shared_ptr<IPackageRepository> repository)
    : m_repo(std::move(repository)) {}

CUnlockingPackageDb::~CUnlockingPackageDb() {
    closeDatabase();
}

void CUnlockingPackageDb::setRepository(std::shared_ptr<IPackageRepository> repository) {
    m_repo = std::move(repository);
}

/* [VA: 0x14038f4e0 | MOBILeditForensic.exe.c:588931 | FUN_14038f4e0] */
bool CUnlockingPackageDb::openDatabase() {
    if (m_db != nullptr) {
        return true;
    }
    if (!m_repo || !m_repo->hasPackage(QString("UNL"))) {
        qWarning() << "Cannot load package with unlocking";
        return false;
    }

    QByteArray dbBytes = m_repo->readPackageFile(QString("UNL"), QString(), QString("unlocking.db"));
    if (dbBytes.isEmpty()) {
        qWarning() << "Cannot load db from unlocking package";
        return false;
    }
    return openDatabaseFromBytes(dbBytes);
}

bool CUnlockingPackageDb::openDatabaseFromBytes(const QByteArray &sqliteBytes) {
    closeDatabase();
    if (sqliteBytes.isEmpty()) {
        qWarning() << "Cannot load db from unlocking package";
        return false;
    }

    static std::atomic<uint32_t> s_tempCounter{0};
    std::error_code ec;
    std::filesystem::path tmpDir = std::filesystem::temp_directory_path(ec);
    if (ec) {
        qWarning() << "Cannot add db to virtual filesystem";
        return false;
    }

    uint32_t seq = ++s_tempCounter;
    std::filesystem::path tmpFile =
        tmpDir / ("mef_unlocking_" + std::to_string(seq) + ".db");

    {
        std::ofstream ofs(tmpFile, std::ios::binary | std::ios::trunc);
        if (!ofs.is_open()) {
            qWarning() << "Cannot add db to virtual filesystem";
            return false;
        }
        ofs.write(sqliteBytes.constData(), sqliteBytes.size());
        if (!ofs.good()) {
            qWarning() << "Cannot add db to virtual filesystem";
            return false;
        }
    }

    m_cachedDbBytes = sqliteBytes;
    std::string utf8Path = tmpFile.u8string();
    m_dbPath = QString::fromUtf8(utf8Path.c_str(), static_cast<int>(utf8Path.size()));
    m_ownsTempFile = true;

    sqlite3 *handle = nullptr;
    int rc = sqlite3_open_v2(utf8Path.c_str(), &handle, SQLITE_OPEN_READONLY, nullptr);
    if (rc != SQLITE_OK) {
        if (handle != nullptr) {
            qWarning() << "Cannot open db with unlocking: " << sqlite3_errmsg(handle);
            sqlite3_close_v2(handle);
        } else {
            qWarning() << "Cannot open db with unlocking";
        }
        closeDatabase();
        return false;
    }

    m_db = handle;
    return true;
}

bool CUnlockingPackageDb::openDatabaseFromFile(const QString &sqliteFilePath) {
    closeDatabase();
    std::string utf8Path = toStdStr(sqliteFilePath);
    if (utf8Path.empty()) {
        qWarning() << "Cannot open db with unlocking";
        return false;
    }

    sqlite3 *handle = nullptr;
    int rc = sqlite3_open_v2(utf8Path.c_str(), &handle, SQLITE_OPEN_READONLY, nullptr);
    if (rc != SQLITE_OK) {
        if (handle != nullptr) {
            qWarning() << "Cannot open db with unlocking: " << sqlite3_errmsg(handle);
            sqlite3_close_v2(handle);
        } else {
            qWarning() << "Cannot open db with unlocking";
        }
        return false;
    }

    m_db = handle;
    m_dbPath = sqliteFilePath;
    m_ownsTempFile = false;
    return true;
}

/* [VA: 0x140395100 | MOBILeditForensic.exe.c:591022 | FUN_140395100] */
void CUnlockingPackageDb::closeDatabase() {
    if (m_db != nullptr) {
        int rc = sqlite3_close_v2(m_db);
        if (rc != SQLITE_OK) {
            qWarning() << "Cannot close db with unlocking";
        }
        m_db = nullptr;
    }

    if (m_ownsTempFile && !m_dbPath.isEmpty()) {
        std::string base = toStdStr(m_dbPath);
        std::error_code ec;
        std::filesystem::remove(std::filesystem::u8path(base), ec);
        std::filesystem::remove(std::filesystem::u8path(base + "-journal"), ec);
        std::filesystem::remove(std::filesystem::u8path(base + "-wal"), ec);
        std::filesystem::remove(std::filesystem::u8path(base + "-shm"), ec);
    }

    m_ownsTempFile = false;
    m_dbPath = QString();
    m_cachedDbBytes.clear();
}

/* ============================================================================
 * Package Path Splitting & Payload Loading
 * ============================================================================ */

/* [VA: 0x140394340 | MOBILeditForensic.exe.c:590720 | FUN_140394340] */
bool CUnlockingPackageDb::splitPackageSubPath(const QString &fullPath,
                                              QString *outPkgCode,
                                              QString *outPkgVersion,
                                              QString *outRelativePath) {
    std::string s = toStdStr(fullPath);
    for (char &c : s) {
        if (c == '\\') c = '/';
    }
    while (!s.empty() && s.front() == '/') {
        s.erase(s.begin());
    }

    size_t slash1 = s.find('/');
    if (slash1 == std::string::npos || slash1 == 0) {
        return false;
    }
    size_t slash2 = s.find('/', slash1 + 1);
    if (slash2 == std::string::npos || slash2 == slash1 + 1 || slash2 + 1 >= s.size()) {
        return false;
    }

    std::string pkg = s.substr(0, slash1);
    std::string ver = s.substr(slash1 + 1, slash2 - (slash1 + 1));
    std::string rel = s.substr(slash2 + 1);

    if (outPkgCode) *outPkgCode = QString::fromUtf8(pkg.c_str(), static_cast<int>(pkg.size()));
    if (outPkgVersion) *outPkgVersion = QString::fromUtf8(ver.c_str(), static_cast<int>(ver.size()));
    if (outRelativePath) *outRelativePath = QString::fromUtf8(rel.c_str(), static_cast<int>(rel.size()));
    return true;
}

/* [VA: 0x140389670 | MOBILeditForensic.exe.c:586560 | FUN_140389670] */
bool CUnlockingPackageDb::ensurePayloadAvailable(
    const QString &payloadPath,
    const std::function<bool(const QString &title, const QString &msg)> &promptMissingCb) const {
    if (!m_repo || !m_repo->hasPackage(QString("UNL"))) {
        qWarning() << "Unlocking package not installed";
        return false;
    }

    if (m_repo->hasPackageFile(QString("UNL"), QString(), payloadPath)) {
        return true;
    }

    QString subPkg;
    QString subVer;
    QString relPath;
    if (!splitPackageSubPath(payloadPath, &subPkg, &subVer, &relPath)) {
        qWarning() << "Broken unlocking path";
        return false;
    }

    if (m_repo->hasPackage(subPkg, subVer)) {
        if (m_repo->hasPackageFile(subPkg, subVer, relPath)) {
            return true;
        }
        qWarning() << "Invalid unlocking package loaded";
        return false;
    }

    QString msg = QString("%1 %2 package is required to continue.").arg(subPkg).arg(subVer);
    if (promptMissingCb) {
        if (promptMissingCb(QString("Missing package"), msg)) {
            return m_repo->hasPackageFile(subPkg, subVer, relPath);
        }
    }
    return false;
}

/* [VA: 0x140389cf0 | MOBILeditForensic.exe.c:586789 | FUN_140389cf0] */
bool CUnlockingPackageDb::verifyJsonPayloads(
    const QByteArray &jsonBytes,
    const std::function<bool(const QString &title, const QString &msg)> &promptMissingCb) const {
    if (jsonBytes.isEmpty()) {
        return false;
    }
    QJsonDocument doc = QJsonDocument::fromJson(jsonBytes);
    if (!doc.isObject()) {
        return false;
    }
    QJsonObject root = doc.object();
    QJsonValue payloadsVal = root.value("payloads");
    if (!payloadsVal.isArray()) {
        return true;
    }

    QJsonArray arr = payloadsVal.toArray();
    for (int i = 0; i < arr.size(); ++i) {
        QJsonValue item = arr.at(i);
        if (!item.isObject()) {
            continue;
        }
        QString path = item.toObject().value("path").toString();
        if (!path.isEmpty() && !ensurePayloadAvailable(path, promptMissingCb)) {
            return false;
        }
    }
    return true;
}

/* [VA: 0x140389be0 | MOBILeditForensic.exe.c:586752 | FUN_140389be0] */
bool CUnlockingPackageDb::verifyUnlockingDataIdPayloads(
    int32_t unlockingDataId,
    const std::function<bool(const QString &title, const QString &msg)> &promptMissingCb) {
    QByteArray jsonBytes = queryUnlockingDataJson(unlockingDataId);
    if (jsonBytes.isEmpty()) {
        return false;
    }
    return verifyJsonPayloads(jsonBytes, promptMissingCb);
}

/* [VA: 0x14038faa0 | MOBILeditForensic.exe.c:589112 | FUN_14038faa0] */
QByteArray CUnlockingPackageDb::readPayloadBytes(const QString &payloadPath) const {
    if (!m_repo || payloadPath.isEmpty()) {
        return QByteArray();
    }

    if (m_repo->hasPackage(QString("UNL")) &&
        m_repo->hasPackageFile(QString("UNL"), QString(), payloadPath)) {
        return m_repo->readPackageFile(QString("UNL"), QString(), payloadPath);
    }

    QString subPkg;
    QString subVer;
    QString relPath;
    if (!splitPackageSubPath(payloadPath, &subPkg, &subVer, &relPath)) {
        return QByteArray();
    }

    if (!m_repo->hasPackage(subPkg, subVer)) {
        qWarning() << "Trying to access invalid package " << subPkg << ", " << subVer;
        return QByteArray();
    }
    return m_repo->readPackageFile(subPkg, subVer, relPath);
}

/* [VA: 0x14038ca70 | MOBILeditForensic.exe.c:587846 | FUN_14038ca70] */
bool CUnlockingPackageDb::loadPayloadsMapFromJson(
    const QByteArray &jsonBytes,
    std::map<std::string, QByteArray> *outPayloadsByType) const {
    if (outPayloadsByType) {
        outPayloadsByType->clear();
    }
    QJsonDocument doc = QJsonDocument::fromJson(jsonBytes);
    if (!doc.isObject()) {
        return false;
    }

    QJsonObject root = doc.object();
    QJsonArray payloadsArr = root.value("payloads").toArray();
    for (int i = 0; i < payloadsArr.size(); ++i) {
        QJsonObject entryObj = payloadsArr.at(i).toObject();
        QString typeStr = entryObj.value("type").toString();
        QString pathStr = entryObj.value("path").toString();
        if (typeStr.isEmpty() || pathStr.isEmpty()) {
            qWarning() << "Not all payload data could be loaded from json: " << jsonBytes;
            return false;
        }
        QByteArray data = readPayloadBytes(pathStr);
        if (data.isEmpty()) {
            qWarning() << "Not all payload data could be loaded from json: " << jsonBytes;
            return false;
        }
        if (outPayloadsByType) {
            (*outPayloadsByType)[toStdStr(typeStr)] = data;
        }
    }
    return true;
}

/* ============================================================================
 * SQLite Queries — Criteria, UnlockingDataIds, Methods, Chipsets & Phones
 * ============================================================================ */

/* [VA: 0x14038af80 | MOBILeditForensic.exe.c:587216 | FUN_14038af80] */
std::vector<QString> CUnlockingPackageDb::queryCriteriaInternal(
    const QString &methodCode,
    const QString &whereClause) {
    std::vector<QString> results;
    if (m_db == nullptr) {
        qWarning() << "Database has to be opened to get criteria";
        return results;
    }

    QString sql = QString("SELECT DISTINCT criteria FROM unlockings WHERE unlockingMethod='%1' %2")
                      .arg(methodCode)
                      .arg(whereClause);
    std::string sqlUtf8 = toStdStr(sql);

    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(m_db, sqlUtf8.c_str(), static_cast<int>(sqlUtf8.size()), &stmt, nullptr) != SQLITE_OK) {
        qWarning() << "Cannot prepare statement for criteria: " << sqlite3_errmsg(m_db);
        return results;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        if (sqlite3_column_type(stmt, 0) != SQLITE_NULL) {
            results.push_back(fromSqliteColumnText(stmt, 0));
        }
    }
    sqlite3_finalize(stmt);
    return results;
}

/* [VA: 0x140389f20 | MOBILeditForensic.exe.c:586857 | FUN_140389f20] */
std::vector<QString> CUnlockingPackageDb::queryCriteriaForChipset(
    int32_t chipsetId, const QString &methodCode) {
    return queryCriteriaInternal(methodCode, QString("AND chipsetId=%1").arg(static_cast<int64_t>(chipsetId)));
}

/* [VA: 0x140392120 | MOBILeditForensic.exe.c:590018 | FUN_140392120] */
std::vector<QString> CUnlockingPackageDb::queryCriteriaForPhone(
    int32_t phoneId, const QString &methodCode) {
    return queryCriteriaInternal(methodCode, QString("AND phoneId=%1").arg(static_cast<int64_t>(phoneId)));
}

/* [VA: 0x140391c00 | MOBILeditForensic.exe.c:589872 | FUN_140391c00] */
std::vector<QString> CUnlockingPackageDb::queryGenericCriteria(const QString &methodCode) {
    return queryCriteriaInternal(methodCode, QString("AND phoneId IS NULL AND chipsetId IS NULL"));
}

/* [VA: 0x14038ceb0 | MOBILeditForensic.exe.c:587965 | FUN_14038ceb0] */
std::vector<int32_t> CUnlockingPackageDb::queryUnlockingDataIdsInternal(
    const QString &methodCode,
    const QString &whereClause,
    const std::vector<QString> &criteriaList) {
    std::vector<int32_t> ids;
    if (m_db == nullptr) {
        qWarning() << "Database has to be opened to get unlocking ids";
        return ids;
    }

    std::string criteriaFilter;
    if (!criteriaList.empty()) {
        criteriaFilter = "criteria IN (" + joinQuotedList(criteriaList) + ") OR ";
    }

    QString critQ = QString::fromUtf8(criteriaFilter.c_str(), static_cast<int>(criteriaFilter.size()));
    QString sql = QString(
        "SELECT DISTINCT unlockingsDataId FROM unlockings WHERE unlockingMethod='%1' %2 AND (%3criteria IS NULL) ORDER BY unlockingsDataId")
        .arg(methodCode)
        .arg(whereClause)
        .arg(critQ);
    std::string sqlUtf8 = toStdStr(sql);

    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(m_db, sqlUtf8.c_str(), static_cast<int>(sqlUtf8.size()), &stmt, nullptr) != SQLITE_OK) {
        qWarning() << "Cannot prepare statement for unlocking ids: " << sqlite3_errmsg(m_db);
        return ids;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        if (sqlite3_column_type(stmt, 0) != SQLITE_NULL) {
            ids.push_back(sqlite3_column_int(stmt, 0));
        }
    }
    sqlite3_finalize(stmt);
    return ids;
}

/* [VA: 0x14038a150 | MOBILeditForensic.exe.c:586924 | FUN_14038a150] */
std::vector<int32_t> CUnlockingPackageDb::queryUnlockingDataIdsForChipset(
    int32_t chipsetId,
    const QString &methodCode,
    const std::vector<QString> &criteriaList) {
    return queryUnlockingDataIdsInternal(
        methodCode, QString("AND chipsetId=%1").arg(static_cast<int64_t>(chipsetId)), criteriaList);
}

/* [VA: 0x1403926f0 | MOBILeditForensic.exe.c:590179 | FUN_1403926f0] */
std::vector<int32_t> CUnlockingPackageDb::queryUnlockingDataIdsForPhone(
    int32_t phoneId,
    const QString &methodCode,
    const std::vector<QString> &criteriaList) {
    return queryUnlockingDataIdsInternal(
        methodCode, QString("AND phoneId=%1").arg(static_cast<int64_t>(phoneId)), criteriaList);
}

/* [VA: 0x140392020 | MOBILeditForensic.exe.c:589985 | FUN_140392020] */
std::vector<int32_t> CUnlockingPackageDb::queryGenericUnlockingDataIds(
    const QString &methodCode,
    const std::vector<QString> &criteriaList) {
    return queryUnlockingDataIdsInternal(
        methodCode,
        QString("AND unlockingsDataId IS NOT NULL AND phoneId IS NULL AND chipsetId IS NULL"),
        criteriaList);
}

/* [VA: 0x140393200 | MOBILeditForensic.exe.c:590432 | FUN_140393200] */
std::vector<QString> CUnlockingPackageDb::querySupportedMethodsInternal(
    const QString &idColumnName,
    int32_t idValue,
    const std::vector<QString> &allowedMethods) {
    std::vector<QString> methods;
    if (m_db == nullptr) {
        qWarning() << "Database has to be opened to get model or chipset methods";
        return methods;
    }
    if (allowedMethods.empty()) {
        return methods;
    }

    std::string inList = joinQuotedList(allowedMethods);
    QString inListQ = QString::fromUtf8(inList.c_str(), static_cast<int>(inList.size()));
    QString sql = QString(
        "SELECT DISTINCT unlockingMethod FROM unlockings WHERE %1=%2 AND unlockingMethod IN (%3)")
        .arg(idColumnName)
        .arg(static_cast<int64_t>(idValue))
        .arg(inListQ);
    std::string sqlUtf8 = toStdStr(sql);

    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(m_db, sqlUtf8.c_str(), static_cast<int>(sqlUtf8.size()), &stmt, nullptr) != SQLITE_OK) {
        qWarning() << "Cannot prepare statement for model or chipset methods: " << sqlite3_errmsg(m_db);
        return methods;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        methods.push_back(fromSqliteColumnText(stmt, 0));
    }
    sqlite3_finalize(stmt);
    return methods;
}

/* [VA: 0x14038a090 | MOBILeditForensic.exe.c:586900 | FUN_14038a090] */
std::vector<QString> CUnlockingPackageDb::queryChipsetMethods(
    int32_t chipsetId,
    const std::vector<QString> &allowedMethods) {
    return querySupportedMethodsInternal(QString("chipsetId"), chipsetId, allowedMethods);
}

/* [VA: 0x140392630 | MOBILeditForensic.exe.c:590155 | FUN_140392630] */
std::vector<QString> CUnlockingPackageDb::queryPhoneMethods(
    int32_t phoneId,
    const std::vector<QString> &allowedMethods) {
    return querySupportedMethodsInternal(QString("phoneId"), phoneId, allowedMethods);
}

/* [VA: 0x140392eb0 | MOBILeditForensic.exe.c:590342 | FUN_140392eb0] */
std::vector<SModelOrChipsetRecord> CUnlockingPackageDb::queryModelsOrChipsetsInternal(
    const QString &sqlTemplate,
    const std::vector<QString> &methodCodes,
    bool hasVariantColumn) {
    std::vector<SModelOrChipsetRecord> rows;
    if (m_db == nullptr) {
        qWarning() << "Database has to be opened to get models or chipsets";
        return rows;
    }
    if (methodCodes.empty()) {
        return rows;
    }

    std::string inList = joinQuotedList(methodCodes);
    QString sql = sqlTemplate.arg(QString::fromUtf8(inList.c_str(), static_cast<int>(inList.size())));
    std::string sqlUtf8 = toStdStr(sql);

    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(m_db, sqlUtf8.c_str(), static_cast<int>(sqlUtf8.size()), &stmt, nullptr) != SQLITE_OK) {
        qWarning() << "Cannot prepare statement for models or chipsets: " << sqlite3_errmsg(m_db);
        return rows;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        SModelOrChipsetRecord rec;
        rec.vendorOrManufacturer = fromSqliteColumnText(stmt, 0);
        rec.nameOrModel          = fromSqliteColumnText(stmt, 1);
        rec.id                   = sqlite3_column_int(stmt, 2);
        if (hasVariantColumn && sqlite3_column_count(stmt) > 3) {
            rec.modelVariant = fromSqliteColumnText(stmt, 3);
        }
        rows.push_back(std::move(rec));
    }
    sqlite3_finalize(stmt);
    return rows;
}

/* [VA: 0x14038a2d0 | MOBILeditForensic.exe.c:586971 | FUN_14038a2d0] */
std::vector<SModelOrChipsetRecord> CUnlockingPackageDb::queryChipsetsByMethods(
    const std::vector<QString> &methodCodes) {
    return queryModelsOrChipsetsInternal(
        QString("SELECT DISTINCT vendor, name, chipsets.chipsetId FROM chipsets "
                "JOIN unlockings ON chipsets.chipsetId = unlockings.chipsetId "
                "WHERE unlockingMethod IN (%1) "
                "ORDER BY vendor COLLATE NOCASE, name COLLATE NOCASE"),
        methodCodes,
        false);
}

/* [VA: 0x140392870 | MOBILeditForensic.exe.c:590226 | FUN_140392870] */
std::vector<SModelOrChipsetRecord> CUnlockingPackageDb::queryPhonesByMethods(
    const std::vector<QString> &methodCodes) {
    return queryModelsOrChipsetsInternal(
        QString("SELECT DISTINCT manufacturer, model, phones.phoneId, modelVariant FROM phones "
                "JOIN unlockings ON phones.phoneId = unlockings.phoneId "
                "WHERE unlockingMethod IN (%1) "
                "ORDER BY manufacturer COLLATE NOCASE, model COLLATE NOCASE"),
        methodCodes,
        true);
}

/* [VA: 0x1403929c0 | MOBILeditForensic.exe.c:590256 | FUN_1403929c0] */
std::vector<std::pair<QString, QString>> CUnlockingPackageDb::queryModelsForUnlockingDataId(
    int32_t unlockingDataId) {
    std::vector<std::pair<QString, QString>> models;
    if (m_db == nullptr) {
        qWarning() << "Database has to be opened to get model for unlocking";
        return models;
    }

    QString sql = QString(
        "SELECT DISTINCT manufacturer, model, modelVariant FROM phones "
        "JOIN unlockings ON phones.phoneId=unlockings.phoneId "
        "WHERE unlockings.unlockingsDataId=%1 "
        "ORDER BY manufacturer COLLATE NOCASE, model COLLATE NOCASE, modelVariant COLLATE NOCASE")
        .arg(static_cast<int64_t>(unlockingDataId));
    std::string sqlUtf8 = toStdStr(sql);

    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(m_db, sqlUtf8.c_str(), static_cast<int>(sqlUtf8.size()), &stmt, nullptr) != SQLITE_OK) {
        qWarning() << "Cannot prepare statement to get model for unlocking: " << sqlite3_errmsg(m_db);
        return models;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        QString manufacturer = fromSqliteColumnText(stmt, 0);
        QString model        = fromSqliteColumnText(stmt, 1);
        QString variant      = fromSqliteColumnText(stmt, 2);
        QString displayModel = variant.isEmpty()
            ? model
            : QString("%1 (%2)").arg(model).arg(variant);
        models.emplace_back(std::move(manufacturer), std::move(displayModel));
    }
    sqlite3_finalize(stmt);
    return models;
}

/* [VA: 0x140392290 | MOBILeditForensic.exe.c:590066 | FUN_140392290] */
std::vector<int32_t> CUnlockingPackageDb::queryPhoneIdsByManufacturerAndModel(
    const QString &manufacturer,
    const QString &model) {
    std::vector<int32_t> phoneIds;
    if (m_db == nullptr) {
        qWarning() << "Database has to be opened to get model ids";
        return phoneIds;
    }

    QString sql = QString(
        "SELECT DISTINCT phoneId FROM phones WHERE phones.manufacturer='%1' AND phones.model='%2' ORDER BY phoneId")
        .arg(manufacturer)
        .arg(model);
    std::string sqlUtf8 = toStdStr(sql);

    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(m_db, sqlUtf8.c_str(), static_cast<int>(sqlUtf8.size()), &stmt, nullptr) != SQLITE_OK) {
        qWarning() << "Cannot prepare statement to get model ids: " << sqlite3_errmsg(m_db);
        return phoneIds;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        phoneIds.push_back(sqlite3_column_int(stmt, 0));
    }
    sqlite3_finalize(stmt);
    return phoneIds;
}

/* [VA: 0x14038bb00 | MOBILeditForensic.exe.c:587462 | FUN_14038bb00] */
SPhoneIdentity CUnlockingPackageDb::queryManufacturerAndModel(int32_t phoneId) {
    SPhoneIdentity id;
    if (m_db == nullptr) {
        qWarning() << "Database has to be opened to get manufacturer and model";
        return id;
    }

    QString sql = QString("SELECT manufacturer, model, modelVariant FROM phones WHERE phoneId=%1")
                      .arg(static_cast<int64_t>(phoneId));
    std::string sqlUtf8 = toStdStr(sql);

    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(m_db, sqlUtf8.c_str(), static_cast<int>(sqlUtf8.size()), &stmt, nullptr) != SQLITE_OK) {
        qWarning() << "Cannot prepare statement to get manufacturer and model: " << sqlite3_errmsg(m_db);
        return id;
    }

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        id.manufacturer = fromSqliteColumnText(stmt, 0);
        id.model        = fromSqliteColumnText(stmt, 1);
        id.modelVariant = fromSqliteColumnText(stmt, 2);
        id.valid        = true;
    }
    sqlite3_finalize(stmt);
    return id;
}

/* [VA: 0x14038bea0 | MOBILeditForensic.exe.c:587564 | FUN_14038bea0] */
int32_t CUnlockingPackageDb::queryPhoneIdByCodeName(const QString &codeName) {
    if (m_db == nullptr) {
        qWarning() << "Database has to be opened to get model from code name";
        return -1;
    }

    QString sql = QString("SELECT phoneId FROM phones WHERE modelVariant='%1'").arg(codeName);
    std::string sqlUtf8 = toStdStr(sql);

    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(m_db, sqlUtf8.c_str(), static_cast<int>(sqlUtf8.size()), &stmt, nullptr) != SQLITE_OK) {
        qWarning() << "Cannot prepare statement to get model from code name: " << sqlite3_errmsg(m_db);
        return -1;
    }

    int32_t result = -1;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        result = sqlite3_column_int(stmt, 0);
    }
    sqlite3_finalize(stmt);
    return result;
}

/* [VA: 0x14038c0d0 | MOBILeditForensic.exe.c:587619 | FUN_14038c0d0] */
int32_t CUnlockingPackageDb::queryPhoneIdByVariant(const QString &variant, bool exactMatch) {
    if (m_db == nullptr) {
        qWarning() << "Database has to be opened to get model from variant";
        return -1;
    }

    std::string varUtf8 = toStdStr(variant);
    std::string sqlUtf8 = exactMatch
        ? ("SELECT phoneId FROM phones WHERE modelVariant = '" + varUtf8 + "'")
        : ("SELECT phoneId FROM phones WHERE modelVariant LIKE '%" + varUtf8 + "%'");

    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(m_db, sqlUtf8.c_str(), static_cast<int>(sqlUtf8.size()), &stmt, nullptr) != SQLITE_OK) {
        qWarning() << "Cannot prepare statement to get model from variant: " << sqlite3_errmsg(m_db);
        return -1;
    }

    int32_t foundId = -1;
    int rowCount = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        foundId = sqlite3_column_int(stmt, 0);
        ++rowCount;
    }
    sqlite3_finalize(stmt);
    return (rowCount == 1) ? foundId : -1;
}

/* ============================================================================
 * Qualcomm EDL Programmer & MediaTek Config/DA Queries
 * ============================================================================ */

/* [VA: 0x14038b270 | MOBILeditForensic.exe.c:587291 | FUN_14038b270] */
std::vector<QString> CUnlockingPackageDb::queryEdlProgrammers(
    const QString &rootPkHashHex,
    uint32_t hwIdMsm,
    int32_t hwIdOem,
    int32_t hwIdModel,
    uint32_t swIdVersion) {
    std::vector<QString> paths;
    if (m_db == nullptr) {
        qWarning() << "Database has to be opened to select programmer";
        return paths;
    }

    QString hashColumnSuffix("Sha256");
    const int hexLen = rootPkHashHex.size();
    if (hexLen == 0x28) {
        hashColumnSuffix = QString("Sha1");
    } else if (hexLen == 0x40) {
        hashColumnSuffix = QString("Sha256");
    } else if (hexLen == 0x60) {
        hashColumnSuffix = QString("Sha384");
    } else {
        qWarning() << "Unknown type of root hash: " << rootPkHashHex;
    }

    QString oemClause;
    if (hwIdOem >= 0) {
        oemClause = QString(" AND (edl.hwIdOem=%1 OR edl.hwIdOem=0)").arg(static_cast<int64_t>(hwIdOem));
    }
    QString modelClause;
    if (hwIdModel >= 0) {
        modelClause = QString(" AND (edl.hwIdModel=%1 OR edl.hwIdModel=0)").arg(static_cast<int64_t>(hwIdModel));
    }

    std::string sqlUtf8 =
        "SELECT DISTINCT path FROM edl WHERE edl.root" + toStdStr(hashColumnSuffix) +
        "='" + toStdStr(rootPkHashHex) +
        "' AND (edl.hwIdMsm=" + std::to_string(hwIdMsm) + " OR edl.hwIdMsm=0)" +
        toStdStr(oemClause) + toStdStr(modelClause) +
        " AND edl.swIdVersion>=" + std::to_string(swIdVersion) +
        " ORDER BY edl.hwIdMsm DESC, edl.hwIdOem DESC, edl.hwIdModel DESC";

    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(m_db, sqlUtf8.c_str(), static_cast<int>(sqlUtf8.size()), &stmt, nullptr) != SQLITE_OK) {
        qWarning() << "Cannot prepare statement to select programmer: " << sqlite3_errmsg(m_db);
        return paths;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        QString p = fromSqliteColumnText(stmt, 0);
        if (!p.isEmpty()) {
            paths.push_back(std::move(p));
        }
    }
    sqlite3_finalize(stmt);
    return paths;
}

/* [VA: 0x14038c5c0 | MOBILeditForensic.exe.c:587734 | FUN_14038c5c0] */
QByteArray CUnlockingPackageDb::queryMtkBlobInternal(const QString &sqlQuery) {
    if (m_db == nullptr) {
        qWarning() << "Database has to be opened to get MTK data";
        return QByteArray();
    }

    std::string sqlUtf8 = toStdStr(sqlQuery);
    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(m_db, sqlUtf8.c_str(), static_cast<int>(sqlUtf8.size()), &stmt, nullptr) != SQLITE_OK) {
        qWarning() << "Cannot prepare statement to get MTK data: " << sqlite3_errmsg(m_db);
        return QByteArray();
    }

    QByteArray blob;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        blob = fromSqliteColumnBlob(stmt, 0);
    }
    sqlite3_finalize(stmt);
    return blob;
}

/* [VA: 0x14038c510 | MOBILeditForensic.exe.c:587712 | FUN_14038c510] */
QByteArray CUnlockingPackageDb::queryMtkChipConfig(uint16_t hwCode) {
    return queryMtkBlobInternal(
        QString("SELECT data FROM mtkChipConfig WHERE hwCode=%1").arg(static_cast<uint64_t>(hwCode)));
}

/* [VA: 0x14038c7c0 | MOBILeditForensic.exe.c:587778 | FUN_14038c7c0] */
QByteArray CUnlockingPackageDb::queryMtkDownloadAgent(uint16_t daCode,
                                                      uint16_t hwSubCode,
                                                      uint16_t hwVer,
                                                      uint16_t swVer) {
    std::string sql =
        "SELECT data FROM mtkDownloadAgent WHERE daCode=" + std::to_string(daCode) +
        " ORDER BY CASE WHEN hwVer=" + std::to_string(hwVer) + " THEN 1 ELSE 0 END"
        " + CASE WHEN swVer=" + std::to_string(swVer) + " THEN 1 ELSE 0 END"
        " + CASE WHEN hwSubCode=" + std::to_string(hwSubCode) + " THEN 1 ELSE 0 END DESC";
    return queryMtkBlobInternal(QString::fromUtf8(sql.c_str(), static_cast<int>(sql.size())));
}

/* ============================================================================
 * Unlocking Data JSON, Instructions & Action Bundle Loaders
 * ============================================================================ */

/* [VA: 0x14038d320 | MOBILeditForensic.exe.c:588088 | FUN_14038d320] */
std::vector<SModelUnlockingRecord> CUnlockingPackageDb::queryUnlockingsForPhoneId(int32_t phoneId) {
    std::vector<SModelUnlockingRecord> records;
    if (m_db == nullptr) {
        qWarning() << "Database has to be opened to get unlocking for model";
        return records;
    }

    QString sql = QString(
        "SELECT unlockingMethod, data FROM unlockings "
        "JOIN unlockingsData ON unlockings.unlockingsDataId=unlockingsData.unlockingsDataId "
        "WHERE phoneId=%1")
        .arg(static_cast<int64_t>(phoneId));
    std::string sqlUtf8 = toStdStr(sql);

    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(m_db, sqlUtf8.c_str(), static_cast<int>(sqlUtf8.size()), &stmt, nullptr) != SQLITE_OK) {
        qWarning() << "Cannot prepare statement to get unlocking for model: " << sqlite3_errmsg(m_db);
        return records;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        SModelUnlockingRecord rec;
        rec.unlockingMethod = fromSqliteColumnText(stmt, 0);
        rec.jsonData        = fromSqliteColumnBlob(stmt, 1);
        records.push_back(std::move(rec));
    }
    sqlite3_finalize(stmt);
    return records;
}

/* [VA: 0x140395340 | MOBILeditForensic.exe.c:591096 | FUN_140395340] */
QByteArray CUnlockingPackageDb::queryUnlockingDataJson(int32_t unlockingDataId) {
    if (m_db == nullptr) {
        qWarning() << "Database has to be opened to get unlocking data";
        return QByteArray();
    }

    QString sql = QString("SELECT data FROM unlockingsData WHERE unlockingsDataId=%1")
                      .arg(static_cast<int64_t>(unlockingDataId));
    std::string sqlUtf8 = toStdStr(sql);

    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(m_db, sqlUtf8.c_str(), static_cast<int>(sqlUtf8.size()), &stmt, nullptr) != SQLITE_OK) {
        qWarning() << "Cannot prepare statement to get unlocking data: " << sqlite3_errmsg(m_db);
        return QByteArray();
    }

    QByteArray jsonBytes;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        jsonBytes = fromSqliteColumnBlob(stmt, 0);
    }
    sqlite3_finalize(stmt);
    return jsonBytes;
}

/* [VA: 0x14038dbc0 | MOBILeditForensic.exe.c:588306 | FUN_14038dbc0] */
std::vector<SInstructionStep> CUnlockingPackageDb::parseInstructionsJson(
    const QByteArray &jsonBytes,
    const QString &languageCode) const {
    std::vector<SInstructionStep> steps;
    if (jsonBytes.isEmpty()) {
        return steps;
    }

    QJsonDocument doc = QJsonDocument::fromJson(jsonBytes);
    QJsonArray stepsArr;
    if (doc.isObject()) {
        stepsArr = doc.object().value("steps").toArray();
    }
    if (stepsArr.isEmpty()) {
        /* Fallback when instructions JSON root is a JSON array wrapped via temporary object */
        QByteArray wrapped("{\"arr\":");
        wrapped.append(jsonBytes);
        wrapped.append('}');
        QJsonDocument wdoc = QJsonDocument::fromJson(wrapped);
        stepsArr = wdoc.object().value("arr").toArray();
    }

    std::string lang = toStdStr(languageCode);
    if (lang.empty()) {
        lang = "en";
    }

    for (int i = 0; i < stepsArr.size(); ++i) {
        QJsonObject stepObj = stepsArr.at(i).toObject();
        std::string keyLang = "text_" + lang;
        QString html = stepObj.value(keyLang.c_str()).toString();
        if (html.isEmpty()) {
            html = stepObj.value("text_en").toString();
        }
        if (html.isEmpty()) {
            html = stepObj.value("text").toString();
        }
        if (html.isEmpty()) {
            html = stepObj.value(lang.c_str()).toString();
        }
        if (html.isEmpty()) {
            html = stepObj.value("en").toString();
        }

        SInstructionStep step;
        step.htmlText = html;

        /* Scan `<img ... src="..." />` references and resolve package image payloads */
        std::string htmlStd = toStdStr(html);
        size_t pos = 0;
        while ((pos = htmlStd.find("<img", pos)) != std::string::npos) {
            size_t tagEnd = htmlStd.find('>', pos);
            if (tagEnd == std::string::npos) {
                break;
            }
            std::string tag = htmlStd.substr(pos, tagEnd - pos + 1);
            size_t srcPos = tag.find("src=\"");
            if (srcPos != std::string::npos) {
                srcPos += 5;
                size_t srcEnd = tag.find('"', srcPos);
                if (srcEnd != std::string::npos) {
                    std::string imgSrc = tag.substr(srcPos, srcEnd - srcPos);
                    QByteArray imgBytes = readPayloadBytes(
                        QString::fromUtf8(imgSrc.c_str(), static_cast<int>(imgSrc.size())));
                    if (!imgBytes.isEmpty()) {
                        step.images[imgSrc] = std::move(imgBytes);
                    }
                }
            } else {
                qWarning() << "Unknown image parameter";
            }
            pos = tagEnd + 1;
        }

        steps.push_back(std::move(step));
    }
    return steps;
}

/* [VA: 0x14038eef0 | MOBILeditForensic.exe.c:588795 | FUN_14038eef0] */
std::vector<SInstructionStep> CUnlockingPackageDb::queryInstructionsByPhoneAndChipset(
    int32_t phoneId,
    int32_t chipsetId,
    const QString &methodCode,
    const QString &languageCode) {
    if (m_db == nullptr) {
        qWarning() << "Database has to be opened to get instructions";
        return {};
    }

    std::string phoneClause = (phoneId < 0) ? " IS NULL" : ("=" + std::to_string(phoneId));
    std::string chipClause  = (chipsetId < 0) ? " IS NULL" : ("=" + std::to_string(chipsetId));
    std::string sqlUtf8 =
        "SELECT data FROM unlockings JOIN instructionsData "
        "ON unlockings.instructionsDataId=instructionsData.instructionsDataId "
        "WHERE phoneId" + phoneClause +
        " AND chipsetId" + chipClause +
        " AND unlockingMethod='" + toStdStr(methodCode) + "'";

    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(m_db, sqlUtf8.c_str(), static_cast<int>(sqlUtf8.size()), &stmt, nullptr) != SQLITE_OK) {
        qWarning() << "Cannot prepare statement to get instructions: " << sqlite3_errmsg(m_db);
        return {};
    }

    QByteArray jsonBytes;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        jsonBytes = fromSqliteColumnBlob(stmt, 0);
    }
    sqlite3_finalize(stmt);
    return parseInstructionsJson(jsonBytes, languageCode);
}

/* [VA: 0x14038f190 | MOBILeditForensic.exe.c:588864 | FUN_14038f190] */
std::vector<SInstructionStep> CUnlockingPackageDb::queryInstructionsById(
    int32_t instructionsDataId,
    const QString &languageCode) {
    if (m_db == nullptr) {
        qWarning() << "Database has to be opened to get instructions";
        return {};
    }

    std::string sqlUtf8 =
        "SELECT data FROM instructionsData WHERE instructionsDataId=" +
        std::to_string(instructionsDataId);

    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(m_db, sqlUtf8.c_str(), static_cast<int>(sqlUtf8.size()), &stmt, nullptr) != SQLITE_OK) {
        qWarning() << "Cannot prepare statement to get instructions: " << sqlite3_errmsg(m_db);
        return {};
    }

    QByteArray jsonBytes;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        jsonBytes = fromSqliteColumnBlob(stmt, 0);
    }
    sqlite3_finalize(stmt);
    return parseInstructionsJson(jsonBytes, languageCode);
}

/* [VA: 0x14038c950 | MOBILeditForensic.exe.c:587815 | FUN_14038c950] */
bool CUnlockingPackageDb::getUnlockingNameAndDescription(int32_t unlockingDataId,
                                                         QString *outName,
                                                         QString *outDescription) {
    QByteArray jsonBytes = queryUnlockingDataJson(unlockingDataId);
    if (jsonBytes.isEmpty()) {
        return false;
    }
    QJsonDocument doc = QJsonDocument::fromJson(jsonBytes);
    if (!doc.isObject()) {
        return false;
    }
    QJsonObject obj = doc.object();
    if (outName) *outName = obj.value("name").toString();
    if (outDescription) *outDescription = obj.value("description").toString();
    return true;
}

/* [VA: 0x14038f360 | MOBILeditForensic.exe.c:588898 | FUN_14038f360] */
bool CUnlockingPackageDb::isPossibleReboot(int32_t unlockingDataId) {
    QByteArray jsonBytes = queryUnlockingDataJson(unlockingDataId);
    QJsonDocument doc = QJsonDocument::fromJson(jsonBytes);
    return doc.isObject() && doc.object().value("possibleReboot").toBool(false);
}

/* [VA: 0x14038f3f0 | MOBILeditForensic.exe.c:588914 | FUN_14038f3f0] */
bool CUnlockingPackageDb::isPossibleBoot(int32_t unlockingDataId) {
    QByteArray jsonBytes = queryUnlockingDataJson(unlockingDataId);
    QJsonDocument doc = QJsonDocument::fromJson(jsonBytes);
    return doc.isObject() && doc.object().value("possibleBoot").toBool(false);
}

/* [VA: 0x14038fce0 | MOBILeditForensic.exe.c:589166 | FUN_14038fce0] */
QByteArray CUnlockingPackageDb::loadPrimaryPathPayload(int32_t unlockingDataId) {
    QByteArray jsonBytes = queryUnlockingDataJson(unlockingDataId);
    QJsonDocument doc = QJsonDocument::fromJson(jsonBytes);
    if (!doc.isObject()) {
        return QByteArray();
    }
    QString path = doc.object().value("path").toString();
    if (path.isEmpty()) {
        return QByteArray();
    }
    return readPayloadBytes(path);
}

/* [VA: 0x14038fe60 | MOBILeditForensic.exe.c:589214 | FUN_14038fe60] */
bool CUnlockingPackageDb::loadExynosRamdisksAndObex(
    std::map<std::string, QByteArray> *outFiles,
    const std::function<bool(const QString &title, const QString &msg)> &promptMissingCb) const {
    if (outFiles) {
        outFiles->clear();
    }
    if (!m_repo || !m_repo->hasPackage(QString("UNL"))) {
        return false;
    }
    if (!m_repo->hasPackage(QString("EXN"))) {
        if (!promptMissingCb ||
            !promptMissingCb(QString("Missing package"),
                             QString("Exynos package is required to continue.")) ||
            !m_repo->hasPackage(QString("EXN"))) {
            return false;
        }
    }

    std::vector<QString> exnFiles = m_repo->listPackageFiles(QString("EXN"));
    for (const QString &rel : exnFiles) {
        std::string relStd = toStdStr(rel);
        if (startsWithStr(relStd, "ramdisks/")) {
            QByteArray bytes = m_repo->readPackageFile(QString("EXN"), QString(), rel);
            if (!bytes.isEmpty() && outFiles) {
                (*outFiles)[relStd] = std::move(bytes);
            }
        }
    }

    QByteArray obex32 = m_repo->readPackageFile(
        QString("UNL"), QString(), QString("obexserver/obexserver-pie-arm"));
    QByteArray obex64 = m_repo->readPackageFile(
        QString("UNL"), QString(), QString("obexserver/obexserver-arm-64"));
    if (outFiles) {
        if (!obex32.isEmpty()) (*outFiles)["obexserver32"] = std::move(obex32);
        if (!obex64.isEmpty()) (*outFiles)["obexserver64"] = std::move(obex64);
    }
    return outFiles != nullptr && !outFiles->empty();
}

/* [VA: 0x1403905f0 | MOBILeditForensic.exe.c:589402 | FUN_1403905f0] */
bool CUnlockingPackageDb::loadTwrpPayload(int32_t unlockingDataId,
                                          bool *outPossibleBoot,
                                          QByteArray *outTwrpImage) {
    QJsonObject jsonObj;
    std::map<std::string, QByteArray> payloads;
    if (!loadJsonAndPayloadsMap(unlockingDataId, &jsonObj, &payloads)) {
        return false;
    }
    if (outPossibleBoot) {
        *outPossibleBoot = jsonObj.value("possibleBoot").toBool(false);
    }
    auto it = payloads.find("twrp");
    if (it == payloads.end() || it->second.isEmpty()) {
        qWarning() << "Cannot load data from package: " << unlockingDataId;
        return false;
    }
    if (outTwrpImage) {
        *outTwrpImage = it->second;
    }
    return true;
}

/* [VA: 0x140390a80 | MOBILeditForensic.exe.c:589512 | FUN_140390a80] */
bool CUnlockingPackageDb::loadSerPayloads(int32_t unlockingDataId,
                                          QByteArray *outSerImage,
                                          QByteArray *outStockSerImage) {
    QJsonObject jsonObj;
    std::map<std::string, QByteArray> payloads;
    if (!loadJsonAndPayloadsMap(unlockingDataId, &jsonObj, &payloads)) {
        return false;
    }
    auto itSer = payloads.find("ser");
    if (itSer == payloads.end() || itSer->second.isEmpty()) {
        return false;
    }
    if (outSerImage) {
        *outSerImage = itSer->second;
    }
    if (outStockSerImage) {
        auto itStock = payloads.find("stockSer");
        *outStockSerImage = (itStock != payloads.end()) ? itStock->second : QByteArray();
    }
    return true;
}

/* [VA: 0x140391a20 | MOBILeditForensic.exe.c:589818 | FUN_140391a20] */
QByteArray CUnlockingPackageDb::loadStockSerPayload(int32_t unlockingDataId) {
    QJsonObject jsonObj;
    std::map<std::string, QByteArray> payloads;
    if (!loadJsonAndPayloadsMap(unlockingDataId, &jsonObj, &payloads)) {
        return QByteArray();
    }
    auto it = payloads.find("stockSer");
    return (it != payloads.end()) ? it->second : QByteArray();
}

/* [VA: 0x140391b10 | MOBILeditForensic.exe.c:589845 | FUN_140391b10] */
QByteArray CUnlockingPackageDb::loadStockRecoveryPayload(int32_t unlockingDataId) {
    QJsonObject jsonObj;
    std::map<std::string, QByteArray> payloads;
    if (!loadJsonAndPayloadsMap(unlockingDataId, &jsonObj, &payloads)) {
        return QByteArray();
    }
    auto it = payloads.find("stockRecovery");
    return (it != payloads.end()) ? it->second : QByteArray();
}

/* [VA: 0x140391510 | MOBILeditForensic.exe.c:589704 | FUN_140391510] */
bool CUnlockingPackageDb::loadNamedPathPayload(int32_t unlockingDataId,
                                               QString *outName,
                                               QByteArray *outData) {
    QByteArray jsonBytes = queryUnlockingDataJson(unlockingDataId);
    QJsonDocument doc = QJsonDocument::fromJson(jsonBytes);
    if (!doc.isObject()) {
        return false;
    }
    QJsonObject obj = doc.object();
    QString path = obj.value("path").toString();
    QByteArray payload = readPayloadBytes(path);
    if (payload.isEmpty()) {
        return false;
    }
    if (outName) *outName = obj.value("name").toString();
    if (outData) *outData = std::move(payload);
    return true;
}

/* [VA: 0x1403917f0 | MOBILeditForensic.exe.c:589764 | FUN_1403917f0] */
bool CUnlockingPackageDb::loadJsonAndPayloadsMap(
    int32_t unlockingDataId,
    QJsonObject *outJson,
    std::map<std::string, QByteArray> *outPayloads) {
    QByteArray jsonBytes = queryUnlockingDataJson(unlockingDataId);
    if (jsonBytes.isEmpty()) {
        return false;
    }
    QJsonDocument doc = QJsonDocument::fromJson(jsonBytes);
    if (!doc.isObject()) {
        return false;
    }
    if (outJson) {
        *outJson = doc.object();
    }
    return loadPayloadsMapFromJson(jsonBytes, outPayloads);
}

/* [VA: 0x140390d50 | MOBILeditForensic.exe.c:589588 | FUN_140390d50] */
SKirinUnlockingActions CUnlockingPackageDb::loadKirinActionsById(int32_t unlockingDataId) {
    QByteArray jsonBytes = queryUnlockingDataJson(unlockingDataId);
    if (jsonBytes.isEmpty()) {
        return SKirinUnlockingActions{};
    }
    return parseKirinActionsJson(jsonBytes);
}

/* [VA: 0x1403935d0 | MOBILeditForensic.exe.c:590524 | FUN_1403935d0] */
SKirinUnlockingActions CUnlockingPackageDb::parseKirinActionsJson(
    const QByteArray &jsonBytes) const {
    SKirinUnlockingActions out;
    std::map<std::string, QByteArray> payloads;
    if (!loadPayloadsMapFromJson(jsonBytes, &payloads)) {
        qWarning() << "Broken kirin data";
        return out;
    }

    QJsonDocument doc = QJsonDocument::fromJson(jsonBytes);
    if (!doc.isObject()) {
        qWarning() << "Broken kirin data";
        return out;
    }
    QJsonObject root = doc.object();
    out.switchToDeviceFastboot = root.value("switchToDeviceFastboot").toBool(false);

    auto itRec = payloads.find("recovery");
    if (itRec != payloads.end()) {
        out.recoveryPayload = itRec->second;
    }

    QJsonArray actionsArr = root.value("actions").toArray();
    for (int i = 0; i < actionsArr.size(); ++i) {
        QJsonObject actObj = actionsArr.at(i).toObject();
        std::string actionKind = toStdStr(actObj.value("action").toString());
        std::string addrStr    = toStdStr(actObj.value("address").toString());

        SKirinActionStep step;
        bool addrOk = false;
        step.address = parseAddressUint64(addrStr, &addrOk);
        if (!addrStr.empty() && !addrOk) {
            qWarning() << "Broken kirin data";
            out.valid = false;
            return out;
        }

        if (actionKind == "image") {
            step.type = EKirinActionStepType::Image;
            step.name = actObj.value("name").toString();
            std::string payloadKey = toStdStr(actObj.value("data").toString());
            if (payloadKey.empty()) {
                payloadKey = toStdStr(step.name);
            }
            auto itImg = payloads.find(payloadKey);
            if (itImg == payloads.end()) {
                qWarning() << "Broken kirin data";
                out.valid = false;
                return out;
            }
            step.data = itImg->second;
        } else if (actionKind == "patch") {
            step.type = EKirinActionStepType::Patch;
            QByteArray hexData = actObj.value("data").toString().toLatin1();
            step.data = QByteArray::fromHex(hexData);
        } else if (actionKind == "invoke") {
            step.type = EKirinActionStepType::Invoke;
        } else if (actionKind == "read") {
            step.type     = EKirinActionStepType::Read;
            step.name     = actObj.value("name").toString();
            step.modifier = actObj.value("modifier").toString();
        } else {
            qWarning() << "Broken kirin data";
            out.valid = false;
            return out;
        }

        out.steps.push_back(std::move(step));
    }

    out.valid = true;
    return out;
}

QString CUnlockingPackageDb::methodCodeFromEnum(int32_t methodEnum) {
    switch (methodEnum) {
    case 1:  return QString("edl");
    case 2:  return QString("mtk");
    case 3:  return QString("spd");
    case 4:  return QString("kirin");
    case 5:  return QString("exynos");
    case 19: return QString("twrp");
    case 22: return QString("cve");
    default: return QString::number(methodEnum);
    }
}

} // namespace qunlocking
