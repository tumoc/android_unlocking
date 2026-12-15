/*
 * unlocking_package.h
 * Reconstructed C++17 declarations for `qunlocking::CUnlockingPackageDb`
 * (SQLite-backed unlocking package database manager over `<winsqlite/winsqlite3.h>`)
 * and package filesystem / Kirin action / instruction payload structures.
 *
 * Original unit:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\UnlockingPackage.cpp
 *   (VA range: 0x1403883b0..0x140395800)
 *
 * Note: `qunlocking::CUnlockingPackage` QObject moc surface is already declared
 * in `smart_switch_backup_cracker.h`; `CUnlockingPackageDb` provides the full
 * SQLite database & JSON payload engine without any ODR class conflict.
 */
#ifndef MOBILEDIT_QUNLOCKING_UNLOCKING_PACKAGE_H
#define MOBILEDIT_QUNLOCKING_UNLOCKING_PACKAGE_H

#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#include <winsqlite/winsqlite3.h>

#include "qunlocking/qt_ghidra_compat.h"
#include "qunlocking/crypto_engine.h"

namespace qunlocking {

/* ============================================================================
 * IPackageRepository
 * Abstract package file provider corresponding to MOBILedit's package manager
 * (`DAT_143664900`, `"UNL"`, `"EXN"`, `"MTK"`, `"SPD"`, `"ADG"`).
 * Allows reading `"unlocking.db"` and sub-package payloads from either an
 * in-memory test repository or a host filesystem directory.
 * ============================================================================ */
class IPackageRepository {
public:
    virtual ~IPackageRepository() = default;

    /* Check whether package code (e.g. "UNL", "EXN", "MTK", "SPD", "ADG")
     * with optional minimum version string is installed and valid. */
    virtual bool hasPackage(const QString &packageCode,
                            const QString &version = QString()) const = 0;

    /* Check whether relative file exists inside the given package. */
    virtual bool hasPackageFile(const QString &packageCode,
                                const QString &version,
                                const QString &relativePath) const = 0;

    /* Read raw bytes of a file inside the given package. */
    virtual QByteArray readPackageFile(const QString &packageCode,
                                       const QString &version,
                                       const QString &relativePath) const = 0;

    /* Enumerate all relative file paths (forward-slash normalized) in a package. */
    virtual std::vector<QString> listPackageFiles(
        const QString &packageCode,
        const QString &version = QString()) const = 0;

    /* Optional host filesystem root path for dynamic DLL plugin lookup. */
    virtual QString hostRootPath() const { return QString(); }
};

/* ============================================================================
 * CHostDirPackageRepository
 * Concrete filesystem-backed `IPackageRepository` rooted at a host directory
 * `<repoRoot>` with sub-packages `<repoRoot>/<PKG>/...` or
 * `<repoRoot>/<PKG>/<version>/...` (`UNL`, `MTK`, `EDL`, `KIRIN`, `SPD`, `EXN`, `ADG`).
 * ============================================================================ */
class CHostDirPackageRepository final : public IPackageRepository {
public:
    explicit CHostDirPackageRepository(const QString &rootDirectory);
    ~CHostDirPackageRepository() override = default;

    QString hostRootPath() const override { return m_rootDir; }

    bool hasPackage(const QString &packageCode,
                    const QString &version = QString()) const override;

    bool hasPackageFile(const QString &packageCode,
                        const QString &version,
                        const QString &relativePath) const override;

    QByteArray readPackageFile(const QString &packageCode,
                               const QString &version,
                               const QString &relativePath) const override;

    std::vector<QString> listPackageFiles(
        const QString &packageCode,
        const QString &version = QString()) const override;

    /* Write or overwrite a payload file inside `<repoRoot>/<packageCode>/[version/]<relativePath>` */
    bool writePackageFile(const QString &packageCode,
                          const QString &version,
                          const QString &relativePath,
                          const QByteArray &data) const;

private:
    QString m_rootDir;
};

/* ============================================================================
 * Dynamic SoC Plugin DLL Loader (`LoadLibraryW` + `plugin_abi.h`)
 * Searches `<repoRoot>/<packageCode>/plugins/*.dll`, `<repoRoot>/plugins/*.dll`,
 * `<exeDir>/plugins/*.dll`, and `<exeDir>/*.dll` for a DLL exporting `expectedIid`.
 * ============================================================================ */
std::shared_ptr<void> loadDynamicSocPluginByIid(
    const char *expectedIid,
    const QString &packageCode = QString(),
    const IPackageRepository *repository = nullptr,
    QString *outLoadedDllPath = nullptr);

template <typename TPlugin>
inline std::shared_ptr<TPlugin> loadDynamicSocPlugin(
    const QString &packageCode = QString(),
    const IPackageRepository *repository = nullptr,
    QString *outLoadedDllPath = nullptr) {
    std::shared_ptr<void> raw = loadDynamicSocPluginByIid(
        TPlugin::kInterfaceIid, packageCode, repository, outLoadedDllPath);
    if (!raw) {
        return nullptr;
    }
    return std::shared_ptr<TPlugin>(raw, static_cast<TPlugin *>(raw.get()));
}

/* ============================================================================
 * Domain value structs returned by CUnlockingPackageDb queries
 * ============================================================================ */

/* Chipset / Phone row returned by `queryChipsetsByMethods` / `queryPhonesByMethods`
 * (`FUN_140392eb0`, `FUN_14038a2d0`, `FUN_140392870`) */
struct SModelOrChipsetRecord {
    QString vendorOrManufacturer; /* col 0: vendor / manufacturer */
    QString nameOrModel;          /* col 1: name / model */
    int32_t id = 0;               /* col 2: chipsetId / phoneId */
    QString modelVariant;         /* col 3: modelVariant (phones query) */
};

/* Manufacturer / model / variant triple (`FUN_14038bb00`) */
struct SPhoneIdentity {
    QString manufacturer;
    QString model;
    QString modelVariant;
    bool    valid = false;
};

/* Unlocking method + raw JSON data row (`FUN_14038d320`) */
struct SModelUnlockingRecord {
    QString    unlockingMethod;
    QByteArray jsonData;
};

/* Localized HTML instruction step + embedded images (`FUN_14038dbc0`) */
struct SInstructionStep {
    QString                        htmlText;
    std::map<std::string, QByteArray> images; /* src key -> raw image bytes */
};

/* Kirin / bootloader action step (`FUN_1403935d0`) */
enum class EKirinActionStepType : int32_t {
    Invalid = 0,
    Image   = 1, /* "image":   name, address, data (payload bytes) */
    Patch   = 2, /* "patch":   address, data (fromHex) */
    Invoke  = 3, /* "invoke":  address */
    Read    = 4  /* "read":    name, address, modifier */
};

struct SKirinActionStep {
    EKirinActionStepType type     = EKirinActionStepType::Invalid;
    uint64_t             address  = 0;
    QByteArray           data;
    QString              modifier;
    QString              name;
};

struct SKirinUnlockingActions {
    bool                          valid                  = false;
    bool                          switchToDeviceFastboot = false;
    QByteArray                    recoveryPayload;
    std::vector<SKirinActionStep> steps;
};

/* Boot/recovery image bundle (`FUN_1403905f0`, `FUN_140390a80`, `FUN_140391510`) */
struct SUnlockingPayloadEntry {
    QString    type;
    QString    path;
    QString    name;
    QByteArray data;
};

/* ============================================================================
 * CUnlockingPackageDb
 * Reconstructed SQLite & JSON payload manager for `unlocking.db`.
 *
 * Original layout offsets (`UnlockingPackage.cpp`, `0x1403883b0..0x140395340`):
 *   +0x28  QString   m_dbPath       (virtual/temp filesystem path to `unlocking.db`)
 *   +0x30  QByteArray m_cachedBlob  (cached DB bytes)
 *   +0x48  sqlite3  *m_db           (winsqlite3 handle)
 * ============================================================================ */
class CUnlockingPackageDb {
public:
    CUnlockingPackageDb();
    explicit CUnlockingPackageDb(std::shared_ptr<IPackageRepository> repository);
    ~CUnlockingPackageDb();

    CUnlockingPackageDb(const CUnlockingPackageDb &) = delete;
    CUnlockingPackageDb &operator=(const CUnlockingPackageDb &) = delete;

    void setRepository(std::shared_ptr<IPackageRepository> repository);
    std::shared_ptr<IPackageRepository> repository() const noexcept { return m_repo; }

    /* ---- Database lifecycle (`FUN_14038f4e0`, `FUN_140395100`) ---- */
    bool openDatabase();
    bool openDatabaseFromFile(const QString &sqliteFilePath);
    bool openDatabaseReadWrite(const QString &sqliteFilePath);
    bool openDatabaseFromBytes(const QByteArray &sqliteBytes);
    void closeDatabase();
    bool isOpen() const noexcept { return m_db != nullptr; }
    sqlite3 *sqliteHandle() const noexcept { return m_db; }

    /* ---- Package DB Schema & Authoring Helpers (`pack-repo`) ---- */
    static bool initializeSchema(sqlite3 *db);
    static bool createEmptyDatabaseFile(const QString &sqliteFilePath);

    bool insertChipset(int32_t chipsetId, const QString &vendor, const QString &name);
    bool insertPhone(int32_t phoneId, const QString &manufacturer,
                     const QString &model, const QString &modelVariant);
    bool insertUnlockingDataJson(int32_t unlockingDataId, const QByteArray &jsonBytes);
    bool insertInstructionsDataJson(int32_t instructionsDataId, const QByteArray &jsonBytes);
    bool insertUnlockingRecord(int32_t phoneId, int32_t chipsetId,
                               const QString &unlockingMethod,
                               const QString &criteria,
                               int32_t unlockingsDataId,
                               int32_t instructionsDataId = -1);
    bool insertEdlProgrammer(const QString &path,
                             const QString &rootSha1,
                             const QString &rootSha256,
                             const QString &rootSha384,
                             uint32_t hwIdMsm,
                             int32_t hwIdOem,
                             int32_t hwIdModel,
                             uint32_t swIdVersion);
    bool insertMtkChipConfig(uint16_t hwCode, const QByteArray &configBlob);
    bool insertMtkDownloadAgent(uint16_t daCode,
                                uint16_t hwSubCode,
                                uint16_t hwVer,
                                uint16_t swVer,
                                const QByteArray &daBlob);

    /* ---- Package & payload verification (`FUN_140389670`, `FUN_140389cf0`, `FUN_14038faa0`) ---- */
    static bool splitPackageSubPath(const QString &fullPath,
                                    QString *outPkgCode,
                                    QString *outPkgVersion,
                                    QString *outRelativePath);

    bool ensurePayloadAvailable(
        const QString &payloadPath,
        const std::function<bool(const QString &title, const QString &msg)> &promptMissingCb = nullptr) const;

    bool verifyJsonPayloads(
        const QByteArray &jsonBytes,
        const std::function<bool(const QString &title, const QString &msg)> &promptMissingCb = nullptr) const;

    bool verifyUnlockingDataIdPayloads(
        int32_t unlockingDataId,
        const std::function<bool(const QString &title, const QString &msg)> &promptMissingCb = nullptr);

    QByteArray readPayloadBytes(const QString &payloadPath) const;

    bool loadPayloadsMapFromJson(const QByteArray &jsonBytes,
                                 std::map<std::string, QByteArray> *outPayloadsByType) const;

    /* ---- Criteria & UnlockingDataId SQL queries (`FUN_14038af80`, `FUN_14038ceb0`) ---- */
    std::vector<QString> queryCriteriaForChipset(int32_t chipsetId, const QString &methodCode);
    std::vector<QString> queryCriteriaForPhone(int32_t phoneId, const QString &methodCode);
    std::vector<QString> queryGenericCriteria(const QString &methodCode);

    std::vector<int32_t> queryUnlockingDataIdsForChipset(
        int32_t chipsetId, const QString &methodCode, const std::vector<QString> &criteriaList = {});
    std::vector<int32_t> queryUnlockingDataIdsForPhone(
        int32_t phoneId, const QString &methodCode, const std::vector<QString> &criteriaList = {});
    std::vector<int32_t> queryGenericUnlockingDataIds(
        const QString &methodCode, const std::vector<QString> &criteriaList = {});

    /* ---- Supported methods, models & chipsets (`FUN_140393200`, `FUN_140392eb0`) ---- */
    std::vector<QString> queryChipsetMethods(int32_t chipsetId,
                                             const std::vector<QString> &allowedMethods);
    std::vector<QString> queryPhoneMethods(int32_t phoneId,
                                           const std::vector<QString> &allowedMethods);

    std::vector<SModelOrChipsetRecord> queryChipsetsByMethods(
        const std::vector<QString> &methodCodes);
    std::vector<SModelOrChipsetRecord> queryPhonesByMethods(
        const std::vector<QString> &methodCodes);

    std::vector<std::pair<QString, QString>> queryModelsForUnlockingDataId(int32_t unlockingDataId);
    std::vector<int32_t> queryPhoneIdsByManufacturerAndModel(const QString &manufacturer,
                                                             const QString &model);

    SPhoneIdentity queryManufacturerAndModel(int32_t phoneId);
    int32_t queryPhoneIdByCodeName(const QString &codeName);
    int32_t queryPhoneIdByVariant(const QString &variant, bool exactMatch);

    /* ---- Qualcomm EDL programmer lookup (`FUN_14038b270`) ---- */
    std::vector<QString> queryEdlProgrammers(const QString &rootPkHashHex,
                                             uint32_t hwIdMsm,
                                             int32_t hwIdOem,
                                             int32_t hwIdModel,
                                             uint32_t swIdVersion);

    /* ---- MediaTek chip config & Download Agent lookup (`FUN_14038c510`, `FUN_14038c7c0`) ---- */
    QByteArray queryMtkChipConfig(uint16_t hwCode);
    QByteArray queryMtkDownloadAgent(uint16_t daCode,
                                     uint16_t hwSubCode,
                                     uint16_t hwVer,
                                     uint16_t swVer);

    /* ---- Unlocking JSON & localized instructions (`FUN_14038d320`, `FUN_140395340`, `FUN_14038dbc0`) ---- */
    std::vector<SModelUnlockingRecord> queryUnlockingsForPhoneId(int32_t phoneId);
    QByteArray queryUnlockingDataJson(int32_t unlockingDataId);

    std::vector<SInstructionStep> queryInstructionsByPhoneAndChipset(
        int32_t phoneId, int32_t chipsetId, const QString &methodCode,
        const QString &languageCode = QString("en"));
    std::vector<SInstructionStep> queryInstructionsById(
        int32_t instructionsDataId,
        const QString &languageCode = QString("en"));

    /* ---- JSON metadata & payload bundle helpers (`FUN_14038c950..0x1403935d0`) ---- */
    bool getUnlockingNameAndDescription(int32_t unlockingDataId,
                                        QString *outName,
                                        QString *outDescription);
    bool isPossibleReboot(int32_t unlockingDataId);
    bool isPossibleBoot(int32_t unlockingDataId);
    QByteArray loadPrimaryPathPayload(int32_t unlockingDataId);

    bool loadExynosRamdisksAndObex(
        std::map<std::string, QByteArray> *outFiles,
        const std::function<bool(const QString &title, const QString &msg)> &promptMissingCb = nullptr) const;

    bool loadTwrpPayload(int32_t unlockingDataId,
                         bool *outPossibleBoot,
                         QByteArray *outTwrpImage);
    bool loadSerPayloads(int32_t unlockingDataId,
                         QByteArray *outSerImage,
                         QByteArray *outStockSerImage);
    QByteArray loadStockSerPayload(int32_t unlockingDataId);
    QByteArray loadStockRecoveryPayload(int32_t unlockingDataId);
    bool loadNamedPathPayload(int32_t unlockingDataId,
                              QString *outName,
                              QByteArray *outData);
    bool loadJsonAndPayloadsMap(int32_t unlockingDataId,
                                QJsonObject *outJson,
                                std::map<std::string, QByteArray> *outPayloads);

    SKirinUnlockingActions loadKirinActionsById(int32_t unlockingDataId);
    SKirinUnlockingActions parseKirinActionsJson(const QByteArray &jsonBytes) const;

    /* Helper converting method enum ID (1..25) to short DB string code (`FUN_1403bd550` / `UnlockingMethod`) */
    static QString methodCodeFromEnum(int32_t methodEnum);

private:
    std::vector<QString> queryCriteriaInternal(const QString &methodCode,
                                               const QString &whereClause);
    std::vector<int32_t> queryUnlockingDataIdsInternal(
        const QString &methodCode,
        const QString &whereClause,
        const std::vector<QString> &criteriaList);
    std::vector<QString> querySupportedMethodsInternal(
        const QString &idColumnName,
        int32_t idValue,
        const std::vector<QString> &allowedMethods);
    std::vector<SModelOrChipsetRecord> queryModelsOrChipsetsInternal(
        const QString &sqlTemplate,
        const std::vector<QString> &methodCodes,
        bool hasVariantColumn);
    QByteArray queryMtkBlobInternal(const QString &sqlQuery);
    std::vector<SInstructionStep> parseInstructionsJson(
        const QByteArray &jsonBytes,
        const QString &languageCode) const;

    std::shared_ptr<IPackageRepository> m_repo;
    QString                             m_dbPath;
    bool                                m_ownsTempFile = false;
    QByteArray                          m_cachedDbBytes;
    sqlite3                            *m_db = nullptr;
};

} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_UNLOCKING_PACKAGE_H */
