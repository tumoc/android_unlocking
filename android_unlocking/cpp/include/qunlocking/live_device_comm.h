/*
 * live_device_comm.h
 * Reconstructed C++17 declarations for Cluster 15:
 *   1. `qunlocking::ILiveAgentTransport` & `CAndroidDeviceBinaryCommunication`
 *      (`AndroidDeviceBinaryCommunication.cpp`, `0x14040e410..0x140413410`)
 *   2. `qunlocking::CAppDataExtractorEngine`, `CAppDataExtractorEngineCve_2024_0044`,
 *      `CAppDataExtractorEngineCve_2024_31317`, `CAppDataExtractorEngineCve_2024_31317_Android12AndNewer`,
 *      and `CAppDataExtractor` (`AppDataExtractor.cpp`, `0x1403bb400..0x1403c1260`)
 *   3. `qunlocking::CHostReeFilesystemBridge`, `CKeystoreLoaderBase`,
 *      `CKeystoreDirLoader`, and `CKeystoreDbLoader`
 *      (`AndroidDecryptReeLoaders.cpp`, `0x140419f10..0x1404362f0`)
 */
#ifndef MOBILEDIT_QUNLOCKING_LIVE_DEVICE_COMM_H
#define MOBILEDIT_QUNLOCKING_LIVE_DEVICE_COMM_H

#include <cstdint>
#include <filesystem>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include <winsqlite/winsqlite3.h>

#include "qunlocking/qt_ghidra_compat.h"
#include "qunlocking/unlocking_package.h"

namespace qunlocking {

/* ============================================================================
 * ILiveAgentTransport
 * Clean transport abstraction over ADB shell / file push / file pull / localhost
 * TCP port-forward channels used by both `CAndroidDeviceBinaryCommunication`
 * and `CAppDataExtractorEngine`.
 * ============================================================================ */
struct SLiveDirEntry {
    QString  name;
    bool     isDirectory = false;
    uint64_t size        = 0;
};

class ILiveAgentTransport {
public:
    virtual ~ILiveAgentTransport() = default;

    /* Device properties & capabilities (used by `FUN_1403bedb0` & `FUN_1403be790`) */
    virtual bool isLiveAndroidDevice() const { return true; }
    virtual int  androidMajorVersion() const = 0;   /* e.g. 9..14 */
    virtual int  androidApiLevel() const = 0;       /* e.g. 28..34 */
    virtual bool isUsbDebuggingAuthorized() const { return true; }
    virtual bool isDeveloperModeSupported() const { return true; }

    /* Execute ADB shell command (`0x22` sync / `0x23` detached daemon) */
    virtual bool executeShellCommand(const QString &command,
                                     QByteArray *outStdout = nullptr,
                                     bool detached = false) = 0;

    /* Interactive shell stdin write (`0xa00000d`: used by Zygote / `run-as victim` injection) */
    virtual bool writeInteractiveShellInput(const QByteArray &rawCommands) = 0;

    /* Start app activity (`0x16`: `am start` for package) */
    virtual bool startPackageActivity(const QString &packageName) = 0;

    /* Install APK from memory with custom `pm install` flags (`FUN_140bd9760` for CVE-2024-0044) */
    virtual bool installApkWithFlags(const QByteArray &apkBytes,
                                     const QString &installFlags) = 0;

    /* Reboot device and wait for reconnect (`0x19`, `FUN_1403bf710`) */
    virtual bool rebootAndWaitReconnect(uint32_t timeoutMs = 60000) {
        (void)timeoutMs;
        return false;
    }

    /* List directory entries on live device (`FUN_140bbbdf0`) */
    virtual std::vector<SLiveDirEntry> listDirectory(const QString &remoteDirPath) = 0;

    /* Read / push file on live device (`getprop.txt`, `locksettings.db*`, `/data/local/tmp/...`) */
    virtual bool readRemoteFile(const QString &remotePath, QByteArray *outBytes) = 0;
    virtual bool pushRemoteFile(const QString &remotePath,
                                const QByteArray &data,
                                uint32_t unixMode = 0755) = 0;

    /* Agent discovery JSON (`0xa00000b` port=0 -> array of `{"command": ..., "pid": ..., "port": ...}`) */
    virtual QByteArray queryListeningAgentJson() = 0;

    /* Agent TCP / forwarded socket JSON line I/O (`0xa00000b` on `port`) */
    virtual bool writeSocketPort(uint16_t port, const QByteArray &payload) = 0;
    virtual QByteArray readSocketPort(uint16_t port, uint32_t timeoutMs = 100) = 0;
};

/* ============================================================================
 * 1. CAndroidDeviceBinaryCommunication (`AndroidDeviceBinaryCommunication.cpp`)
 * Deploys `android_decrypt_main.so` (mode 0) or `android_decrypt_mainKeystore.so` (mode 1)
 * from `"UNL"` package into `/tmp` or `/data/local/tmp/compelson_data`, verifies
 * `"protocol_version" == 4`, and speaks the newline-delimited JSON RPC protocol.
 * ============================================================================ */
enum class EBinaryAgentMode : int32_t {
    PasswordDecrypt = 0, /* "decrypt"  -> android_decrypt_main.so */
    KeystoreDecrypt = 1  /* "keystore" -> android_decrypt_mainKeystore.so */
};

enum class EPasswordOptionType : int32_t {
    Device = 1, /* {"type": "device"} */
    User   = 3  /* {"type": "user", "uid": <int>} */
};

struct SPasswordOption {
    EPasswordOptionType type = EPasswordOptionType::Device;
    QString             uidString;
};

struct SAgentPasswordInfo {
    int32_t              batchSize        = 1;
    bool                 hasBatchSize     = true;
    std::vector<QString> passwordTypes;
};

enum class ECheckPasswordStatus : int32_t {
    Accepted = 0, /* "accepted" -> matchedPassword populated */
    Rejected = 1, /* "rejected" */
    Failed   = 2, /* canceled or error ("reason") */
    Timeout  = 3  /* "timeout" >= 60000 ms or -1 ("Timeout reached" / "Next attempt in %1") */
};

struct SCheckPasswordResult {
    ECheckPasswordStatus status = ECheckPasswordStatus::Failed;
    QString              matchedPassword;
};

struct SAgentKeymasterParam {
    uint32_t   tag   = 0;
    uint64_t   intVal = 0; /* JSON key "f" */
    QByteArray blob;       /* JSON key "blob" (hex-encoded) */
};

struct SLocksettingsSqliteBundle {
    QByteArray mainDb;    /* locksettings.db */
    QByteArray shmDb;     /* locksettings.db-shm */
    QByteArray walDb;     /* locksettings.db-wal */
    QByteArray journalDb; /* locksettings.db-journal */
    bool       found = false;
};

struct SLiveLocksettingsCredentials {
    int32_t passwordQualityOrType = 0; /* locksettings.password_type */
    int32_t passwordHistoryLength = 0; /* locksettings value #2 */
    bool    loaded                = false;
};

class CAndroidDeviceBinaryCommunication {
public:
    static constexpr int kExpectedProtocolVersion = 4;

    /* [VA: 0x14040e410 | MOBILeditForensic.exe.c:664465 | FUN_14040e410] */
    CAndroidDeviceBinaryCommunication(
        std::shared_ptr<ILiveAgentTransport> transport,
        EBinaryAgentMode mode = EBinaryAgentMode::PasswordDecrypt,
        std::shared_ptr<IPackageRepository> packageRepo = nullptr);

    /* [VA: 0x14040e620 | MOBILeditForensic.exe.c:664601 | FUN_14040e620] */
    virtual ~CAndroidDeviceBinaryCommunication();

    /* [VA: 0x1404101f0 | MOBILeditForensic.exe.c:665506 | FUN_1404101f0] */
    bool ensureBinaryStarted(const std::function<bool()> &isCanceled = nullptr);

    /* [VA: 0x14040fae0 | MOBILeditForensic.exe.c:665249 | FUN_14040fae0] */
    SAgentPasswordInfo queryPasswordInfo(
        const SPasswordOption &option,
        const std::function<bool()> &isCanceled = nullptr);

    /* [VA: 0x14040f200 | MOBILeditForensic.exe.c:664971 | FUN_14040f200] */
    SCheckPasswordResult checkPasswords(
        const SPasswordOption &option,
        const std::vector<QString> &candidates,
        const std::function<bool()> &isCanceled = nullptr,
        QString *outTimeoutMessage = nullptr);

    /* [VA: 0x140410a60 | MOBILeditForensic.exe.c:665831 | FUN_140410a60] */
    bool unlockWithOption(
        const SPasswordOption &option,
        const std::function<bool()> &isCanceled = nullptr);

    /* [VA: 0x14040f3f0 | MOBILeditForensic.exe.c:665047 | FUN_14040f3f0] */
    bool decryptKeystoreBlob(
        const QString &keyNamespace,
        const QString &keyAlias,
        const std::vector<SAgentKeymasterParam> &inParams,
        const QByteArray &encryptedData,
        QByteArray *outDecryptedData,
        const std::function<bool()> &isCanceled = nullptr);

    /* [VA: 0x140411ae0 | MOBILeditForensic.exe.c:666589 | FUN_140411ae0] */
    static SLocksettingsSqliteBundle pullLocksettingsBundle(
        ILiveAgentTransport *transport);

    /* [VA: 0x140412dc0 | MOBILeditForensic.exe.c:667620 | FUN_140412dc0] */
    static bool queryLocksettingsAndroidDetails(
        ILiveAgentTransport *transport,
        uint32_t userId,
        SLiveLocksettingsCredentials *outCreds);

    uint16_t agentPort() const noexcept { return m_port; }
    bool isRunning() const noexcept { return m_isRunning; }
    const QString &remoteWorkDir() const noexcept { return m_remoteDir; }

private:
    /* [VA: 0x14040e830 | MOBILeditForensic.exe.c:664702 | FUN_14040e830] */
    static void insertPasswordOptionJson(QJsonObject *targetObj,
                                         const SPasswordOption &option);

    /* [VA: 0x14040ea30 | MOBILeditForensic.exe.c:664756 | FUN_14040ea30] */
    SCheckPasswordResult checkPasswordsArrayRecursive(
        const SPasswordOption &option,
        const QJsonArray &passwordsArray,
        const std::function<bool()> &isCanceled,
        QString *outTimeoutMessage);

    /* [VA: 0x140410c80 | MOBILeditForensic.exe.c:665895 | FUN_140410c80] */
    bool deployAgentBinaries();

    /* [VA: 0x140410490 | MOBILeditForensic.exe.c:665605 | FUN_140410490] */
    bool launchAndDiscoverPort();

    /* [VA: 0x1404116c0 | MOBILeditForensic.exe.c:666234 | FUN_1404116c0] */
    void sendJsonCommand(const QJsonObject &obj);

    /* [VA: 0x14040ff30 | MOBILeditForensic.exe.c:665390 | FUN_14040ff30] */
    QJsonObject receiveJsonResponse(uint32_t timeoutMs,
                                    const std::function<bool()> &isCanceled);

    std::shared_ptr<ILiveAgentTransport> m_transport;   /* +0x08..+0x17 */
    EBinaryAgentMode                     m_mode;        /* +0x18 */
    bool                                 m_isRunning;   /* +0x1C */
    uint16_t                             m_port;        /* +0x1E */
    QString                              m_remoteDir;   /* +0x20 */
    std::shared_ptr<IPackageRepository>  m_packageRepo;
};

/* ============================================================================
 * 2. Live CVE App Data Extractor (`AppDataExtractor.cpp`, `0x1403bb400..0x1403c1260`)
 *   - `SAppExtractorDeviceContext`: package->uid map (`pm list packages -U --user 0`),
 *     uid->username map (`id -un %1`), `netcat --help` availability, Android version/API.
 *   - `CAppDataExtractorEngine`: abstract base (`unlockingStatus` / `unlockingData`
 *     handshakes in `/data/data/com.compelson.mefconnector` or `127.0.0.1:5005..5007` netcat).
 *   - `CAppDataExtractorEngineCve_2024_31317` (Android 9..11) &
 *     `CAppDataExtractorEngineCve_2024_31317_Android12AndNewer` (Android 12+):
 *     Zygote `hidden_api_blacklist_exemptions` `--runtime-args --setuid --setgid --seinfo --invoke-with`.
 *   - `CAppDataExtractorEngineCve_2024_0044` (Android 12..13 fallback):
 *     `pm install -i "@null\nvictim %1 1 /data/user/0 :targetSdkVersion=28 none 0 0 1 @null"`
 *     with `DowngradeTest_v1.apk` (`"ADG"` package, `"com.compelson.downgradetest"`).
 * ============================================================================ */
struct SAppExtractorDeviceContext {
    std::shared_ptr<ILiveAgentTransport> transport;
    int32_t                              androidVersion = 0; /* +0x10 (e.g. 9..14) */
    int32_t                              apiLevel       = 0; /* +0x1C (e.g. 28..34) */
    std::map<std::string, int32_t>       packageToUid;       /* +0x20 */
    std::map<int32_t, QString>           uidToUserName;      /* +0x28 */
    bool                                 hasNetcat      = false; /* +0x30 */

    /* [VA: 0x1403be790 | MOBILeditForensic.exe.c:604842 | FUN_1403be790] */
    void populateFromDevice(std::shared_ptr<ILiveAgentTransport> devTransport);

    int32_t lookupUid(const QString &packageName) const;
    QString lookupUserName(int32_t uid) const;
};

class CAppDataExtractorEngine {
public:
    static constexpr const char *kConnectorPackage = "com.compelson.mefconnector";
    static constexpr const char *kConnectorDataDir = "/data/data/com.compelson.mefconnector";
    static constexpr const char *kStatusFileName   = "unlockingStatus";
    static constexpr const char *kDataFileName     = "unlockingData";

    explicit CAppDataExtractorEngine(std::shared_ptr<SAppExtractorDeviceContext> ctx);
    virtual ~CAppDataExtractorEngine() = default;

    /* vft+0x08: test & initialize exploit engine */
    virtual bool initialize(std::shared_ptr<IPackageRepository> packageRepo = nullptr) = 0;

    /* vft+0x10: execute shell command as target package UID */
    virtual bool runCommandAsPackage(const QString &packageName,
                                     const QString &shellCommand) = 0;

    /* vft+0x18: cleanup after extraction / before reboot */
    virtual void cleanupBeforeReboot() {}

    /* vft+0x20: whether periodic reboot is required (`FUN_1403bf060` / `FUN_1403bf070`) */
    virtual bool needsRebootCleanup() const { return false; }

    /* vft+0x28: reset post-reboot counters */
    virtual void onDeviceRebooted() {}

    /* vft+0x30: whether to stream via `netcat -s 127.0.0.1 -p %2 -l` (`FUN_1403c0af0` / `FUN_1403c0b00`) */
    virtual bool prefersNetcatForPackage(const QString &packageName) const = 0;

    /* vft+0x38: whether package UID is supported by this exploit (`FUN_1403c09d0` / `FUN_1403c0a60`) */
    virtual bool isPackageSupported(const QString &packageName) const = 0;

    /* [VA: 0x1403bf260 | MOBILeditForensic.exe.c:605440 | FUN_1403bf260] */
    bool readConnectorFile(const QString &remotePath, QByteArray *outBytes) const;

    /* [VA: 0x1403bf490 | MOBILeditForensic.exe.c:605558 | FUN_1403bf490] */
    bool readNetcatStream(uint16_t port, QByteArray *outBytes, int timeoutMs) const;

    /* [VA: 0x1403c0b90 | MOBILeditForensic.exe.c:606900 | FUN_1403c0b90] */
    bool waitForUnlockingStatus(const std::vector<QByteArray> &expectedPrefixes,
                                int timeoutMs) const;

    std::shared_ptr<SAppExtractorDeviceContext> context() const noexcept { return m_ctx; }

protected:
    std::shared_ptr<SAppExtractorDeviceContext> m_ctx;
};

/* CVE-2024-31317 Zygote command-injection base (Android 9..11) */
class CAppDataExtractorEngineCve_2024_31317 : public CAppDataExtractorEngine {
public:
    explicit CAppDataExtractorEngineCve_2024_31317(
        std::shared_ptr<SAppExtractorDeviceContext> ctx);
    ~CAppDataExtractorEngineCve_2024_31317() override = default;

    /* [VA: 0x1403bdef0 | MOBILeditForensic.exe.c:604434 | FUN_1403bdef0] */
    bool initialize(std::shared_ptr<IPackageRepository> packageRepo = nullptr) override;

    /* [VA: 0x1403c07a0 | MOBILeditForensic.exe.c:606667 | FUN_1403c07a0] */
    bool runCommandAsPackage(const QString &packageName,
                             const QString &shellCommand) override;

    /* [VA: 0x1403bc1e0 | MOBILeditForensic.exe.c:603269 | FUN_1403bc1e0] */
    void cleanupBeforeReboot() override;

    /* [VA: 0x1403bf070 | MOBILeditForensic.exe.c:605325 | FUN_1403bf070] */
    bool needsRebootCleanup() const override { return m_commandCount > 0x50; }

    void onDeviceRebooted() override { m_commandCount = 0; }

    /* [VA: 0x1403c0b00 | MOBILeditForensic.exe.c:606857 | FUN_1403c0b00] */
    bool prefersNetcatForPackage(const QString &packageName) const override;

    /* [VA: 0x1403c0a60 | MOBILeditForensic.exe.c:606806 | FUN_1403c0a60] */
    bool isPackageSupported(const QString &packageName) const override;

    /* [VA: 0x1403bd8f0 | MOBILeditForensic.exe.c:604167 | FUN_1403bd8f0] */
    QString resolveSeInfoForPackage(const QString &packageName) const;

    /* [VA: 0x1403bd710 | MOBILeditForensic.exe.c:604080 | FUN_1403bd710] */
    QString buildZygoteRuntimePayload(const QString &packageName,
                                      const QString &shellCommand) const;

    /* vft+0x40 (`FUN_1403bd550` on Android < 12) */
    virtual QString wrapHiddenApiExemptionPayload(const QString &zygoteArgs) const;

    int32_t commandCount() const noexcept { return m_commandCount; }

protected:
    QString m_savedExemptions; /* +0x18 */
    int32_t m_commandCount = 0; /* +0x20 */
};

/* CVE-2024-31317 Android 12+ (`0xdac` newlines + padding to 8192-byte buffer boundary) */
class CAppDataExtractorEngineCve_2024_31317_Android12AndNewer
    : public CAppDataExtractorEngineCve_2024_31317 {
public:
    using CAppDataExtractorEngineCve_2024_31317::CAppDataExtractorEngineCve_2024_31317;

    /* [VA: 0x1403bd5b0 | MOBILeditForensic.exe.c:604037 | FUN_1403bd5b0] */
    QString wrapHiddenApiExemptionPayload(const QString &zygoteArgs) const override;
};

/* CVE-2024-0044 `pm install -i` newline UID injection (Android 12 & 13) */
class CAppDataExtractorEngineCve_2024_0044 : public CAppDataExtractorEngine {
public:
    static constexpr const char *kDowngradePkgName = "com.compelson.downgradetest";
    static constexpr const char *kDowngradeApkFile = "DowngradeTest_v1.apk";

    explicit CAppDataExtractorEngineCve_2024_0044(
        std::shared_ptr<SAppExtractorDeviceContext> ctx);
    ~CAppDataExtractorEngineCve_2024_0044() override = default;

    /* [VA: 0x1403bdcf0 | MOBILeditForensic.exe.c:604345 | FUN_1403bdcf0] */
    bool initialize(std::shared_ptr<IPackageRepository> packageRepo = nullptr) override;

    /* [VA: 0x1403c0460 | MOBILeditForensic.exe.c:606521 | FUN_1403c0460] */
    bool runCommandAsPackage(const QString &packageName,
                             const QString &shellCommand) override;

    /* [VA: 0x1403c0af0 | MOBILeditForensic.exe.c:606849 | FUN_1403c0af0] */
    bool prefersNetcatForPackage(const QString &packageName) const override;

    /* [VA: 0x1403c09d0 | MOBILeditForensic.exe.c:606763 | FUN_1403c09d0] */
    bool isPackageSupported(const QString &packageName) const override;

private:
    QByteArray m_downgradeApkBytes; /* +0x18 */
};

/* High-level CVE App Data Extractor orchestrator (`FUN_1403be340`, `FUN_1403bc8d0`) */
class CAppDataExtractor {
public:
    CAppDataExtractor(std::shared_ptr<ILiveAgentTransport> transport,
                      std::shared_ptr<IPackageRepository> packageRepo = nullptr);
    ~CAppDataExtractor() = default;

    /* [VA: 0x1403bedb0 | MOBILeditForensic.exe.c:605149 | FUN_1403bedb0] */
    static bool isDeviceEligibleForCveExtraction(const ILiveAgentTransport *transport);

    /* [VA: 0x1403bf080 | MOBILeditForensic.exe.c:605333 | FUN_1403bf080] */
    static bool hasUncleanZygoteExemption(ILiveAgentTransport *transport);

    /* [VA: 0x1403c0250 | MOBILeditForensic.exe.c:606400 | FUN_1403c0250] */
    static void clearGlobalHiddenApiExemptions(ILiveAgentTransport *transport);

    /* [VA: 0x1403be340 | MOBILeditForensic.exe.c:604583 | FUN_1403be340] */
    bool selectAndInitializeEngine();

    /* [VA: 0x1403bc8d0 | MOBILeditForensic.exe.c:603597 | FUN_1403bc8d0] */
    bool extractPackageTarData(const QString &packageName,
                               QByteArray *outTarBytes);

    void setScreenLockPasswordForReboot(const QString &password) { m_lockPassword = password; }
    CAppDataExtractorEngine *engine() const noexcept { return m_engine.get(); }

private:
    /* [VA: 0x1403bf710 | MOBILeditForensic.exe.c:605660 | FUN_1403bf710] */
    void maybeRebootAndUnlockIfNeeded(bool forceReboot);

    std::shared_ptr<ILiveAgentTransport>        m_transport;
    std::shared_ptr<IPackageRepository>         m_packageRepo;
    std::shared_ptr<SAppExtractorDeviceContext> m_ctx;
    std::unique_ptr<CAppDataExtractorEngine>    m_engine;
    QString                                     m_lockPassword;
};

/* ============================================================================
 * 3. Host REE Filesystem Bridge & Keystore Loaders (`AndroidDecryptReeLoaders.cpp`)
 *    Reconstructs `0x140419f10..0x1404362f0` using standard C++17 `<filesystem>`
 *    and `<winsqlite/winsqlite3.h>` without touching `AndroidDecryptRee.cpp`:
 *      - `CHostReeFilesystemBridge`: directory listing (`FUN_14041a3c0`),
 *        `mounts` table parsing (`FUN_14041a850`), file lookup (`FUN_14041af70`),
 *        FDE crypto footer resolution (`FUN_14041b2b0` / `FUN_14041bb10`).
 *      - `CKeystoreLoaderBase` (`androidDecrypt::support::CKeystore::CKeystoreLoader`),
 *        `CKeystoreDirLoader` (legacy `user_0` / `user_<uid>` `.chr` & key blobs),
 *        `CKeystoreDbLoader` (Keystore2 `persistent.sqlite` + `keyparameter` SQL).
 * ============================================================================ */
class CPhysicalImageSource;

struct SHostMountEntry {
    std::string blockDevice; /* col 0 before '\t' */
    std::string mountPoint;  /* col 1 after '\t' ("/" normalized to "") */
};

class CHostReeFilesystemBridge {
public:
    CHostReeFilesystemBridge() = default;
    explicit CHostReeFilesystemBridge(const std::filesystem::path &rootDirectory);
    ~CHostReeFilesystemBridge() = default;

    void setRootDirectory(const std::filesystem::path &rootDirectory);
    const std::filesystem::path &rootDirectory() const noexcept { return m_rootDir; }

    /* Attach mounted physical partition images (e.g. `"/data"` -> userdata `CPhysicalImageSource*`,
     * `"/metadata"` -> metadata `CPhysicalImageSource*`, with optional GPT `partitionName` when
     * multiple partitions live inside a single `physical.img`) so REE/FBE/Keystore loaders read
     * directly from mounted Ext4 / F2FS images without unpacking to disk! */
    void attachPhysicalMount(const std::string &mountPrefix,
                             CPhysicalImageSource *imageSource,
                             const std::string &partitionName = std::string());
    void clearPhysicalMounts();

    /* Global / thread-active REE filesystem bridge consulted by cross-TU `FUN_14041a*` / `FUN_14041b*` */
    static void setActiveBridge(CHostReeFilesystemBridge *bridge) noexcept;
    static CHostReeFilesystemBridge *activeBridge() noexcept;

    /* Register in-memory virtual file (for unit tests or virtual `"mounts"` / partition blobs) */
    void setVirtualFile(const std::string &virtualPath, const std::string &contents);

    /* [VA: 0x14041a3c0 | MOBILeditForensic.exe.c:673667 | FUN_14041a3c0]
     * List sub-entries (files and directories) under `relativeDirPath`. */
    std::vector<std::string> listDirectoryEntries(const std::string &relativeDirPath) const;

    /* [VA: 0x14041af70 | MOBILeditForensic.exe.c:674275 | FUN_14041af70]
     * Read raw file bytes; throws `std::runtime_error("File does not exist")` or returns false. */
    bool readFileBytes(const std::string &relativeFilePath,
                       std::string *outContents) const;
    std::string readFileOrThrow(const std::string &relativeFilePath) const;

    /* [VA: 0x14041a850 | MOBILeditForensic.exe.c:673903 | FUN_14041a850]
     * Parse `"mounts"` file (`"<device>\t<mountpoint>\n"`), normalizing `"/"` to `""`.
     * Logs `qWarning() << "Failed listing mountpoints"` when empty. */
    std::vector<SHostMountEntry> readMountPoints() const;

    /* [VA: 0x14041b2b0 | MOBILeditForensic.exe.c:674435 | FUN_14041b2b0]
     * Resolve FDE crypto footer partition path from `mounts` matching:
     *   1. `<partPrefix> (` (priority 1)
     *   2. `<partPrefix>_a (` (priority 2, A/B slot)
     *   3. `<partPrefix>` prefix fallback (priority 3)
     * and read its raw footer bytes via `readCryptoFooterBytes` (`FUN_14041bb10`). */
    std::string loadFdeCryptoFooterForPartition(const std::string &partitionPrefix) const;

    /* [VA: 0x14041bb10 | MOBILeditForensic.exe.c:674868 | FUN_14041bb10] */
    std::string readCryptoFooterBytes(const std::string &footerPath) const;

private:
    struct SPhysicalMountBinding {
        CPhysicalImageSource *source = nullptr;
        std::string           partitionName;
    };
    std::filesystem::path                           m_rootDir;
    std::map<std::string, std::string>              m_virtualFiles;
    std::map<std::string, SPhysicalMountBinding>    m_physicalMounts;
};

/* Keystore entry & KeyMaster parameter structures loaded by `CKeystoreDirLoader` / `CKeystoreDbLoader` */
struct SReeKeymasterParam {
    uint32_t    tag      = 0;
    uint64_t    intValue = 0;
    std::string blobValue;
};

struct SReeKeystoreBlobComponent {
    uint32_t                        subcomponentType = 0; /* 0=KEY, 1=USRCERT, 2=CACERT */
    std::string                     blob;
    bool                            encrypted        = false;
    std::string                     kmUuid;
    std::vector<SReeKeymasterParam> parameters;

    /* [VA: 0x140431960 / 0x140431ad0 / 0x140431c40 | FUN_140431960] */
    uint32_t findUintParam(uint32_t tag, uint32_t defaultVal = 0xFFFFFFFFU) const noexcept;
};

struct SReeKeystoreCompositeKey {
    uint32_t    domain = 0;
    int64_t     ns     = 0;
    std::string alias;

    bool operator<(const SReeKeystoreCompositeKey &other) const noexcept {
        if (domain != other.domain) return domain < other.domain;
        if (ns != other.ns) return ns < other.ns;
        return alias < other.alias;
    }
};

using ReeKeystoreCacheMap =
    std::map<SReeKeystoreCompositeKey, std::vector<SReeKeystoreBlobComponent>>;

/* [VA: 0x140435f80 | MOBILeditForensic.exe.c:693507 | FUN_140435f80]
 * Base class `androidDecrypt::support::CKeystore::CKeystoreLoader` */
class CKeystoreLoaderBase {
public:
    CKeystoreLoaderBase(std::shared_ptr<CHostReeFilesystemBridge> fs,
                        ReeKeystoreCacheMap *cacheMap,
                        std::string keystoreDir);
    virtual ~CKeystoreLoaderBase() = default;

    /* vft[1] +0x08: initialize loader */
    virtual bool initialize() = 0;

    /* vft[2] +0x10: load entries for `(domain, ns, alias)` into `*m_cacheMap` */
    virtual bool loadEntry(const SReeKeystoreCompositeKey &key) = 0;

    const std::string &keystoreDir() const noexcept { return m_keystoreDir; }

protected:
    std::shared_ptr<CHostReeFilesystemBridge> m_fs;
    ReeKeystoreCacheMap                      *m_cacheMap = nullptr;
    std::string                               m_keystoreDir;
};

/* [VA: 0x140432ed0 / 0x140435e40 | MOBILeditForensic.exe.c:691777 | FUN_140435e40]
 * `androidDecrypt::support::CKeystoreDirLoader` — Android 6..11 file-backed keystore
 * (`user_0`, `user_<uid>`, `<uid>_USRPKEY_<alias>`, `.<uid>_chr_USRPKEY_<alias>`). */
class CKeystoreDirLoader : public CKeystoreLoaderBase {
public:
    CKeystoreDirLoader(std::shared_ptr<CHostReeFilesystemBridge> fs,
                       ReeKeystoreCacheMap *cacheMap,
                       std::string keystoreDir);
    ~CKeystoreDirLoader() override = default;

    bool initialize() override;
    bool loadEntry(const SReeKeystoreCompositeKey &key) override;

    /* [VA: 0x140432840 / 0x140432a50 | FUN_140432840] */
    static bool matchesUserDirForNamespace(const std::string &dirName,
                                           const std::string &nsDecimal);

    /* AOSP legacy filename alias encoder (`FUN_140441ca0` mirror) */
    static std::string encodeLegacyAlias(const std::string &rawAlias);

    const std::vector<std::string> &userDirectories() const noexcept { return m_userDirs; }

private:
    static void parseLegacyChrCharacteristics(const std::string &chrBytes,
                                              std::vector<SReeKeymasterParam> *outParams);

    std::vector<std::string> m_userDirs; /* +0x40..+0x57 */
};

/* [VA: 0x140432e20 / 0x140435c20 | MOBILeditForensic.exe.c:693323 | FUN_140435c20]
 * `androidDecrypt::support::CKeystoreDbLoader` — Android 12+ Keystore2 SQLite
 * (`persistent.sqlite` -> `keyentry`, `blobentry`, `blobmetadata`, `keyparameter`). */
class CKeystoreDbLoader : public CKeystoreLoaderBase {
public:
    CKeystoreDbLoader(std::shared_ptr<CHostReeFilesystemBridge> fs,
                      ReeKeystoreCacheMap *cacheMap,
                      std::string keystoreDir);
    ~CKeystoreDbLoader() override;

    bool initialize() override;
    bool loadEntry(const SReeKeystoreCompositeKey &key) override;

    /* [VA: 0x140432700 | MOBILeditForensic.exe.c:691463 | FUN_140432700] */
    bool loadKeyParametersForEntryId(int64_t keyEntryId,
                                     std::vector<SReeKeymasterParam> *outParams);

private:
    void closeSqlite();

    sqlite3              *m_db = nullptr;
    std::filesystem::path m_tempSqliteFile;
    bool                  m_ownsTempFile = false;
};

} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_LIVE_DEVICE_COMM_H */
