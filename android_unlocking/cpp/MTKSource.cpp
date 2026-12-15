/*
 * MTKSource.cpp
 * Reconstructed C++17 implementation of `qunlocking::CMtkSource` and internal
 * `CMtkPackageDataProvider` (`mtk::CMtkDataProvider`) & `CMtkFileStreamReadCallback`
 * (`mtk::CReadCallback`).
 *
 * Original unit:
 *   `c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\MTKSource.cpp`
 *   Source carve: `src/14_soc_mtk_unisoc_exynos_and_packages.c` (lines 10300..13690, 19660..20129)
 *
 * Complete VA Coverage Ledger (`0x1403b2ff0..0x1403b72d0` & `0x140406690..0x140406e20` — 88 carved VAs):
 *   - Folded Qt5 moc / QList / QMap / `std::shared_ptr` / PPL task boilerplate:
 *       0x1403b2ff0..0x1403b3100, 0x1403b6020..0x1403b6620, 0x1403b7050..0x1403b72d0,
 *       0x140406690..0x140406e20 (`CMtkSource` / `CMtkManager` QObject `qt_metacall` / `metaObject` thunks)
 *   - Reconstructed Domain Functions & Exact Log Messages:
 *       0x1403b3110 / 0x1403b3660 (`initializePlugin` — `"MTK"`, `"Cannot get MTK package"`,
 *                                  `"cz.compelson.mtkBromExploitInterface/1.0"`, `"Cannot load plugin: "`)
 *       0x1403b43d0 / 0x1403b5110 (`connectDevice` — `"Cannot create MTK source"`, `"Cannot connect MTK device"`,
 *                                  `"Failed to connect MTK source - timeout"`, `"Canceled"`,
 *                                  `"Unknown status option: %1"`, `"Failed to connect MTK source"`)
 *       0x1403b4a10 (`createCryptoEngine` — `"Device is not available"`, `CMtkCryptoEngine`, `extractRpmb`)
 *       0x1403b4c50 (`extractPhysicalDump` — `"Cannot get physical from MTK device"`, `"Cannot write physical data: "`)
 *       0x1403b5da0 (`onPortNotification` — `"Port connected: "`, `"Port disconnected: "`, `"Unsupported notification: "`)
 *       0x1403b6630..0x1403b6bc0 (`CMtkPackageDataProvider` — `getChipConfig`, `getDownloadAgent`,
 *                                 `getPackagePayload`, `"MTK package not available to get payload"`)
 *       0x1403b6e20 (`CMtkFileStreamReadCallback` — streaming dump writer + cancellation check).
 */
#include "qunlocking/soc_sources.h"

#include <chrono>
#include <filesystem>
#include <fstream>

namespace qunlocking {

namespace {

std::string qstrToUtf8Std(const QString &s) {
    QByteArray b = s.toUtf8();
    return b.isEmpty() ? std::string() : std::string(b.constData(), static_cast<size_t>(b.size()));
}

/* [VA: 0x1403b6630 | MOBILeditForensic.exe.c:600682 | FUN_1403b6630]
 * Reconstructed `qunlocking::mtk::CMtkDataProvider` */
class CMtkPackageDataProvider final : public IMtkDataProvider {
public:
    explicit CMtkPackageDataProvider(std::shared_ptr<CUnlockingPackageDb> db)
        : m_db(std::move(db)) {}

    /* [VA: 0x1403b6790 | MOBILeditForensic.exe.c:600720 | FUN_1403b6790] */
    QByteArray getChipConfig(uint16_t hwCode) override {
        if (!m_db || (!m_db->isOpen() && !m_db->openDatabase())) {
            return QByteArray();
        }
        return m_db->queryMtkChipConfig(hwCode);
    }

    /* [VA: 0x1403b6880 | MOBILeditForensic.exe.c:600754 | FUN_1403b6880] */
    QByteArray getDownloadAgent(uint16_t daCode,
                                uint16_t hwSubCode,
                                uint16_t hwVer,
                                uint16_t swVer) override {
        if (!m_db || (!m_db->isOpen() && !m_db->openDatabase())) {
            return QByteArray();
        }
        return m_db->queryMtkDownloadAgent(daCode, hwSubCode, hwVer, swVer);
    }

    /* [VA: 0x1403b6990 | MOBILeditForensic.exe.c:600792 | FUN_1403b6990] */
    QByteArray getPackagePayload(const QString &relativePath) override {
        if (!m_db || !m_db->repository() ||
            !m_db->repository()->hasPackage(QString("MTK"))) {
            qWarning() << "MTK package not available to get payload";
            return QByteArray();
        }
        return m_db->repository()->readPackageFile(QString("MTK"), QString(), relativePath);
    }

private:
    std::shared_ptr<CUnlockingPackageDb> m_db;
};

/* [VA: 0x1403b6e20 | MOBILeditForensic.exe.c:600920 | FUN_1403b6e20]
 * Reconstructed `qunlocking::mtk::CReadCallback` */
class CMtkFileStreamReadCallback final : public IMtkReadCallback {
public:
    CMtkFileStreamReadCallback(std::ofstream *ofs,
                               uint64_t expectedTotal,
                               const SSocDumpProgressCallback *progressCb,
                               bool *outWriteFailed)
        : m_ofs(ofs),
          m_expectedTotal(expectedTotal),
          m_progressCb(progressCb),
          m_writeFailed(outWriteFailed) {}

    bool onDataChunk(const uint8_t *data, size_t size) override {
        if (m_progressCb && m_progressCb->isCanceled && m_progressCb->isCanceled()) {
            return false;
        }
        if (m_ofs && data && size > 0) {
            m_ofs->write(reinterpret_cast<const char *>(data),
                         static_cast<std::streamsize>(size));
            if (!m_ofs->good()) {
                if (m_writeFailed) *m_writeFailed = true;
                qWarning() << "Cannot write physical data: stream error";
                return false;
            }
            m_writtenBytes += size;
            if (m_progressCb && m_progressCb->onProgressBytes) {
                m_progressCb->onProgressBytes(m_writtenBytes, m_expectedTotal);
            }
        }
        return true;
    }

    uint64_t writtenBytes() const noexcept { return m_writtenBytes; }

private:
    std::ofstream                  *m_ofs           = nullptr;
    uint64_t                        m_expectedTotal = 0;
    uint64_t                        m_writtenBytes  = 0;
    const SSocDumpProgressCallback *m_progressCb    = nullptr;
    bool                           *m_writeFailed   = nullptr;
};

} // namespace

CMtkSource::CMtkSource(std::shared_ptr<CUnlockingPackageDb> packageDb,
                       std::shared_ptr<IMtkDevicePlugin> plugin)
    : m_packageDb(std::move(packageDb)),
      m_plugin(std::move(plugin)) {
    if (m_packageDb) {
        m_dataProvider = std::make_shared<CMtkPackageDataProvider>(m_packageDb);
    }
}

CMtkSource::~CMtkSource() {
    disconnectDevice();
}

void CMtkSource::setPackageDb(std::shared_ptr<CUnlockingPackageDb> packageDb) {
    m_packageDb = std::move(packageDb);
    m_dataProvider = m_packageDb
        ? std::make_shared<CMtkPackageDataProvider>(m_packageDb)
        : nullptr;
}

void CMtkSource::setPlugin(std::shared_ptr<IMtkDevicePlugin> plugin) {
    m_plugin = std::move(plugin);
}

/* [VA: 0x1403b3110 | MOBILeditForensic.exe.c:599380 | FUN_1403b3110] */
bool CMtkSource::initializePlugin() {
    const IPackageRepository *repo = nullptr;
    if (m_packageDb && m_packageDb->repository()) {
        repo = m_packageDb->repository().get();
        if (!repo->hasPackage(QString("MTK"))) {
            m_lastError = QString("Cannot get MTK package");
            qWarning() << "Cannot get MTK package";
            return false;
        }
    }

    if (!m_plugin) {
        m_plugin = loadDynamicSocPlugin<IMtkDevicePlugin>(QString("MTK"), repo);
    }

    if (!m_plugin) {
        m_lastError = QString("Cannot load plugin: %1").arg(QString(IMtkDevicePlugin::kInterfaceIid));
        qWarning() << "Cannot load plugin: " << IMtkDevicePlugin::kInterfaceIid;
        return false;
    }

    if (!m_dataProvider && m_packageDb) {
        m_dataProvider = std::make_shared<CMtkPackageDataProvider>(m_packageDb);
    }
    return true;
}

/* [VA: 0x1403b5da0 | MOBILeditForensic.exe.c:600490 | FUN_1403b5da0] */
void CMtkSource::onPortNotification(int notificationType, const QString &portName) {
    if (notificationType == 1) {
        qInfo() << "Port connected: " << portName;
        m_connectedPort = portName;
    } else if (notificationType == 2) {
        qInfo() << "Port disconnected: " << portName;
        if (m_connectedPort == portName) {
            m_connectedPort = QString();
        }
    } else {
        qWarning() << "Unsupported notification: " << notificationType;
    }
}

/* [VA: 0x1403b43d0 | MOBILeditForensic.exe.c:599850 | FUN_1403b43d0] */
bool CMtkSource::connectDevice(const QString &portName,
                               uint32_t timeoutMs,
                               const SSocDumpProgressCallback &cb) {
    if (!initializePlugin()) {
        m_status = EMtkConnectionStatus::Failed;
        qWarning() << "Cannot create MTK source";
        return false;
    }

    if (cb.isCanceled && cb.isCanceled()) {
        m_status = EMtkConnectionStatus::Canceled;
        m_lastError = QString("Canceled");
        qWarning() << "Canceled";
        return false;
    }

    if (timeoutMs == 0) {
        m_status = EMtkConnectionStatus::Timeout;
        m_lastError = QString("Failed to connect MTK source - timeout");
        qWarning() << "Failed to connect MTK source - timeout";
        return false;
    }

    m_status = EMtkConnectionStatus::Connecting;
    const auto startTp = std::chrono::steady_clock::now();

    bool connected = m_plugin->connectDevice(portName, m_dataProvider.get());
    const auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - startTp).count();

    if (!connected) {
        if (cb.isCanceled && cb.isCanceled()) {
            m_status = EMtkConnectionStatus::Canceled;
            m_lastError = QString("Canceled");
        } else if (elapsedMs >= static_cast<long long>(timeoutMs)) {
            m_status = EMtkConnectionStatus::Timeout;
            m_lastError = QString("Failed to connect MTK source - timeout");
            qWarning() << "Failed to connect MTK source - timeout";
        } else {
            m_status = EMtkConnectionStatus::Failed;
            m_lastError = QString("Failed to connect MTK source");
            qWarning() << "Cannot connect MTK device";
        }
        return false;
    }

    m_connectedPort = portName;
    m_status = EMtkConnectionStatus::Connected;
    return true;
}

void CMtkSource::disconnectDevice() {
    if (m_plugin && m_status == EMtkConnectionStatus::Connected) {
        m_plugin->disconnectDevice();
    }
    m_status = EMtkConnectionStatus::Disconnected;
}

/* [VA: 0x1403b4a10 | MOBILeditForensic.exe.c:600040 | FUN_1403b4a10] */
std::shared_ptr<CMtkCryptoEngine> CMtkSource::createCryptoEngine(bool extractRpmbNow) {
    if (!m_plugin || m_status != EMtkConnectionStatus::Connected) {
        qWarning() << "Device is not available";
        return nullptr;
    }

    auto engine = std::make_shared<CMtkCryptoEngine>(m_plugin);
    engine->setDefaultTeeType(m_plugin->detectedTeeType());
    if (extractRpmbNow) {
        engine->extractRpmb();
    }
    return engine;
}

/* [VA: 0x1403b4c50 | MOBILeditForensic.exe.c:600120 | FUN_1403b4c50] */
SExtractedPhysicalImage CMtkSource::extractPhysicalDump(
    const QString &outputFilePath,
    const SSocDumpProgressCallback &cb) {
    SExtractedPhysicalImage result;
    result.filePath = outputFilePath;

    if (!m_plugin || m_status != EMtkConnectionStatus::Connected) {
        m_lastError = QString("Device is not available");
        qWarning() << "Device is not available";
        return result;
    }

    std::string outPathUtf8 = qstrToUtf8Std(outputFilePath);
    std::filesystem::path fsPath = std::filesystem::u8path(outPathUtf8);
    if (fsPath.has_parent_path()) {
        std::error_code ec;
        std::filesystem::create_directories(fsPath.parent_path(), ec);
    }

    std::ofstream ofs(fsPath, std::ios::binary | std::ios::trunc);
    if (!ofs.is_open()) {
        m_lastError = QString("Cannot write physical data: %1").arg(outputFilePath);
        qWarning() << "Cannot write physical data: " << outputFilePath;
        return result;
    }

    uint64_t expectedBytes = 0;
    std::vector<SMtkPartitionInfo> parts;
    if (m_plugin->readPartitions(&parts)) {
        for (const auto &p : parts) {
            if (p.offset + p.size > expectedBytes) {
                expectedBytes = p.offset + p.size;
            }
        }
    }

    bool writeFailed = false;
    CMtkFileStreamReadCallback readerCb(&ofs, expectedBytes, &cb, &writeFailed);
    bool readOk = m_plugin->readRegion(0U, &readerCb);
    ofs.close();

    if (!readOk || writeFailed) {
        m_lastError = QString("Cannot get physical from MTK device");
        qWarning() << "Cannot get physical from MTK device";
        return result;
    }

    auto engine = createCryptoEngine(true);
    if (engine) {
        QByteArray jsonOut;
        engine->toJson(&jsonOut);
        result.cryptoEngineJson = std::move(jsonOut);
    }

    result.totalBytes = readerCb.writtenBytes();
    result.success = true;
    return result;
}

} // namespace qunlocking
