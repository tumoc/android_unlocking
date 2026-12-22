/*
 * soc_sources.h
 * Reconstructed C++17 declarations for the 4 SoC physical/bootloader acquisition
 * sources in Cluster 14:
 *   - `qunlocking::CMtkSource`        (`MTKSource.cpp`, `0x1403b2ff0..0x1403b72d0`, `0x140406690..0x140406e20`)
 *   - `qunlocking::CSpreadtrumSource` (`SpreadtrumSource.cpp`, `0x1403b72e0..0x1403b7890`, `0x1403c33b0..0x1403c7610`)
 *   - `qunlocking::CExynosSource`     (`ExynosSource.cpp`, `0x140395890..0x140397b80`)
 *   - `qunlocking::CEdlSource`        (`EdlSource.cpp`, `0x1403c7740..0x1403c9780`)
 */
#ifndef MOBILEDIT_QUNLOCKING_SOC_SOURCES_H
#define MOBILEDIT_QUNLOCKING_SOC_SOURCES_H

#include <atomic>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#include "qunlocking/qt_ghidra_compat.h"
#include "qunlocking/unlocking_package.h"
#include "qunlocking/soc_crypto_engines.h"
#include "qunlocking/edl/edl_api.h"

namespace qunlocking {

/* Progress & cancellation observer shared across SoC dump sources */
struct SSocDumpProgressCallback {
    std::function<void(const QString &phaseText)>        onStatusText;
    std::function<void(uint64_t done, uint64_t total)>   onProgressBytes;
    std::function<bool()>                                isCanceled;
};

/* Output descriptor produced by physical image extraction */
struct SExtractedPhysicalImage {
    QString                                filePath;
    uint64_t                               totalBytes = 0;
    QByteArray                             cryptoEngineJson;
    std::map<std::string, QString>         partitionFiles;
    bool                                   success = false;
};

/* ============================================================================
 * CMtkSource (`MTKSource.cpp`)
 * Coordinates MediaTek BROM/DA exploit plugin (`"cz.compelson.mtkBromExploitInterface/1.0"`),
 * `"MTK"` package payloads, `CMtkCryptoEngine` hardware key & RPMB extraction,
 * and raw physical/partition dump streaming.
 * ============================================================================ */
enum class EMtkConnectionStatus : int32_t {
    Disconnected = 0,
    Connecting   = 1,
    Connected    = 2,
    Timeout      = 3,
    Canceled     = 4,
    Failed       = 5
};

class CMtkSource {
public:
    CMtkSource(std::shared_ptr<CUnlockingPackageDb> packageDb = nullptr,
               std::shared_ptr<IMtkDevicePlugin> plugin = nullptr);
    virtual ~CMtkSource();

    void setPackageDb(std::shared_ptr<CUnlockingPackageDb> packageDb);
    void setPlugin(std::shared_ptr<IMtkDevicePlugin> plugin);

    /* Ensure `"MTK"` package & BROM plugin are loaded (`FUN_1403b3110` / `FUN_1403b3660`) */
    bool initializePlugin();

    /* Port hotplug notifications (`FUN_1403b5da0`: `"Port connected: "`, `"Port disconnected: "`) */
    void onPortNotification(int notificationType, const QString &portName);

    /* Connect diagnostic/DA transport (`FUN_1403b43d0`, `FUN_1403b5110`) */
    bool connectDevice(const QString &portName,
                       uint32_t timeoutMs = 120000,
                       const SSocDumpProgressCallback &cb = {});

    void disconnectDevice();
    bool isConnected() const noexcept { return m_status == EMtkConnectionStatus::Connected; }
    EMtkConnectionStatus status() const noexcept { return m_status; }

    /* Create `CMtkCryptoEngine`, extract RPMB (`"rpmb"`), and set detected TEE type (`FUN_1403b4a10`) */
    std::shared_ptr<CMtkCryptoEngine> createCryptoEngine(bool extractRpmbNow = true);

    /* Stream physical dump or selected partitions (`FUN_1403b4c50`, `FUN_1403b6e20`) */
    SExtractedPhysicalImage extractPhysicalDump(
        const QString &outputFilePath,
        const SSocDumpProgressCallback &cb = {});

    QString lastError() const { return m_lastError; }

private:
    std::shared_ptr<CUnlockingPackageDb> m_packageDb;
    std::shared_ptr<IMtkDevicePlugin>    m_plugin;
    std::shared_ptr<IMtkDataProvider>    m_dataProvider;
    EMtkConnectionStatus                 m_status = EMtkConnectionStatus::Disconnected;
    QString                              m_connectedPort;
    QString                              m_lastError;
};

/* ============================================================================
 * CSpreadtrumSource (`SpreadtrumSource.cpp`)
 * Coordinates Unisoc / Spreadtrum `"SPD"` bootloader mode (`"COM%1"`),
 * `"cz.compelson.spreadtrumInterface/1.0"` FDL1/FDL2 upload, `CSpreadtrumCryptoEngine`
 * TrustOS key derivation, and multi-partition physical extraction (`"data.%1"`, `"%1.%2"`).
 * ============================================================================ */
struct SSpreadtrumFdlConfig {
    QByteArray fdl1Data;
    uint32_t   fdl1Address = 0;
    QByteArray fdl2Data;
    uint32_t   fdl2Address = 0;
};

class CSpreadtrumSource {
public:
    CSpreadtrumSource(std::shared_ptr<CUnlockingPackageDb> packageDb = nullptr,
                      std::shared_ptr<ISpreadtrumDevicePlugin> plugin = nullptr);
    virtual ~CSpreadtrumSource();

    void setPackageDb(std::shared_ptr<CUnlockingPackageDb> packageDb);
    void setPlugin(std::shared_ptr<ISpreadtrumDevicePlugin> plugin);

    /* Load `"SPD"` package & `"cz.compelson.spreadtrumInterface/1.0"` (`FUN_1403c3490`) */
    bool initializePlugin();

    /* Parse FDL1 / FDL2 payloads & addresses from unlocking JSON (`FUN_1403c4120`) */
    bool loadFdlConfigFromUnlockingId(int32_t unlockingDataId,
                                      SSpreadtrumFdlConfig *outConfig);

    /* Connect to `"SPD bootloader mode"` on `COM%1` (`FUN_1403c4850`) */
    bool connectBootloader(int comPortNumber,
                           const SSpreadtrumFdlConfig &fdlConfig,
                           const SSocDumpProgressCallback &cb = {});

    void disconnectBootloader();
    bool isConnected() const noexcept { return m_connected; }
    QString portName() const;

    /* Create `CSpreadtrumCryptoEngine` (`FUN_1403c5210`) */
    std::shared_ptr<CSpreadtrumCryptoEngine> createCryptoEngine();

    /* Extract partitions / physical dump to `outputDir` (`FUN_1403c5560`) */
    SExtractedPhysicalImage extractPhysicalPartitions(
        const QString &outputDir,
        const std::vector<std::string> &targetPartitions = {},
        const SSocDumpProgressCallback &cb = {});

    QString lastError() const { return m_lastError; }

private:
    std::shared_ptr<CUnlockingPackageDb>     m_packageDb;
    std::shared_ptr<ISpreadtrumDevicePlugin> m_plugin;
    int                                      m_comPort = -1;
    bool                                     m_connected = false;
    QString                                  m_lastError;
};

/* ============================================================================
 * CExynosSource (`ExynosSource.cpp`)
 * Coordinates Samsung Exynos Odin / EUB recovery & ramdisk upload (`"EXN"` package,
 * `"cz.compelson.exynosInterface/1.0"`), `getprop.txt` verification
 * (`"[compelson.manufacturer]: [exynos]"`, `"[compelson.adbd]: [ready]"`).
 * ============================================================================ */
class CExynosSource {
public:
    CExynosSource(std::shared_ptr<CUnlockingPackageDb> packageDb = nullptr,
                  std::shared_ptr<IExynosDevicePlugin> plugin = nullptr);
    virtual ~CExynosSource();

    void setPackageDb(std::shared_ptr<CUnlockingPackageDb> packageDb);
    void setPlugin(std::shared_ptr<IExynosDevicePlugin> plugin);

    /* Load `"EXN"` package & `"cz.compelson.exynosInterface/1.0"` (`FUN_1403959b0`) */
    bool initializePlugin();

    /* Connect Odin device on `COM%1` (`FUN_140396230`) */
    bool connectOdinDevice(int comPortNumber, int32_t unlockingDataId);
    void disconnectOdinDevice();
    bool isOdinConnected() const noexcept { return m_odinConnected; }

    /* Validate `getprop.txt` contents from booted custom recovery (`FUN_140396d40`):
     * checks `"[compelson.manufacturer]: [exynos]"` and `"[compelson.adbd]: [ready]"`. */
    static bool verifyExynosRecoveryGetprop(const QByteArray &getpropTxt);

    QString lastError() const { return m_lastError; }

private:
    std::shared_ptr<CUnlockingPackageDb> m_packageDb;
    std::shared_ptr<IExynosDevicePlugin> m_plugin;
    bool                                 m_odinConnected = false;
    QString                              m_connectedPort;
    QString                              m_lastError;
};

/* ============================================================================
 * CEdlSource (`EdlSource.cpp`)
 * Coordinates Qualcomm Sahara / Firehose / Streaming DLOAD (`edl_lib_*` API):
 *   1. Connects in Sahara Command Mode (`EdlResultNoProgrammerSaharaReady == 6`)
 *   2. Reads HWID, Serial, OEM_PK_HASH, MSM_ID, OEM_ID, MODEL_ID, SBL version
 *   3. Queries `CUnlockingPackageDb::queryEdlProgrammers` for matching Firehose ELF/MBN
 *   4. Uploads programmer from memory (`edl_lib_upload_programmer_memory`)
 *   5. Streams full physical dump (`edl_lib_download_dump_async`) with progress & cancel
 * ============================================================================ */
struct SEdlSaharaDeviceInfo {
    uint64_t hwid       = 0;
    uint32_t serial     = 0;
    uint32_t msmId      = 0;
    uint16_t oemId      = 0;
    uint16_t modelId    = 0;
    uint32_t sblVersion = 0;
    QString  oemPkHashHex;
};

class CEdlSource {
public:
    explicit CEdlSource(std::shared_ptr<CUnlockingPackageDb> packageDb = nullptr);
    virtual ~CEdlSource();

    void setPackageDb(std::shared_ptr<CUnlockingPackageDb> packageDb);

    /* Connect to Qualcomm EDL port, read Sahara identity, and auto-select/upload
     * Firehose programmer (`FUN_1403c7ca0`). */
    bool connectAndLoadProgrammer(uint16_t portIndex,
                                  const QByteArray &explicitProgrammer = QByteArray());

    /* Disconnect & optionally reset EDL device (`FUN_1403c8760`) */
    void disconnectEdl(bool resetDevice = false);

    bool isConnected() const noexcept { return m_session != nullptr; }
    const SEdlSaharaDeviceInfo &deviceInfo() const noexcept { return m_devInfo; }
    QString loadedProgrammerPath() const { return m_loadedProgrammerPath; }

    /* Download full physical dump asynchronously with progress & cancellation (`FUN_1403c8a40`) */
    SExtractedPhysicalImage downloadPhysicalDump(
        const QString &outputFilePath,
        const SSocDumpProgressCallback &cb = {});

    QString lastError() const { return m_lastError; }

private:
    bool readSaharaIdentity();

    std::shared_ptr<CUnlockingPackageDb> m_packageDb;
    EdlSessionHandle                     m_session = nullptr;
    uint16_t                             m_portIndex = 0;
    SEdlSaharaDeviceInfo                 m_devInfo;
    QString                              m_loadedProgrammerPath;
    QString                              m_lastError;
};

} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_SOC_SOURCES_H */
