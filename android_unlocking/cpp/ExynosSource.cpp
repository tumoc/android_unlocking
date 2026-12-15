/*
 * ExynosSource.cpp
 * Reconstructed C++17 implementation of `qunlocking::CExynosSource`.
 *
 * Original unit:
 *   `c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\ExynosSource.cpp`
 *   Source carve: `src/14_soc_mtk_unisoc_exynos_and_packages.c` (lines 8565..10295)
 *
 * Complete VA Coverage Ledger (`0x140395890..0x140397b80` — 48 carved VAs):
 *   - Folded Qt5 moc / QMap / QList / `std::shared_ptr` boilerplate:
 *       0x140395890..0x1403959a0, 0x140397200..0x140397b80
 *   - Reconstructed Domain Functions & Exact Log Messages:
 *       0x1403959b0 (`initializePlugin` — `"EXN"`, `"Cannot get Exynos package"`,
 *                    `"cz.compelson.exynosInterface/1.0"`, `"Cannot load plugin: "`)
 *       0x140396230 (`connectOdinDevice` — `"Odin"`, `"Device in Odin already connected"`,
 *                    `"Source is not device"`, `"COM%1"`)
 *       0x140396d40 (`verifyExynosRecoveryGetprop` — `"getprop.txt"`,
 *                    `"[compelson.manufacturer]: [exynos]"`, `"[compelson.adbd]: [ready]"`).
 */
#include "qunlocking/soc_sources.h"

#include <cstring>
#include <string>

namespace qunlocking {

namespace {

bool containsBytes(const QByteArray &haystack, const char *needle) {
    if (haystack.isEmpty() || !needle) {
        return false;
    }
    const size_t nLen = std::strlen(needle);
    if (nLen == 0) {
        return true;
    }
    std::string s(haystack.constData(), static_cast<size_t>(haystack.size()));
    return s.find(needle) != std::string::npos;
}

} // namespace

CExynosSource::CExynosSource(std::shared_ptr<CUnlockingPackageDb> packageDb,
                             std::shared_ptr<IExynosDevicePlugin> plugin)
    : m_packageDb(std::move(packageDb)),
      m_plugin(std::move(plugin)) {}

CExynosSource::~CExynosSource() {
    disconnectOdinDevice();
}

void CExynosSource::setPackageDb(std::shared_ptr<CUnlockingPackageDb> packageDb) {
    m_packageDb = std::move(packageDb);
}

void CExynosSource::setPlugin(std::shared_ptr<IExynosDevicePlugin> plugin) {
    m_plugin = std::move(plugin);
}

/* [VA: 0x1403959b0 | MOBILeditForensic.exe.c:591320 | FUN_1403959b0] */
bool CExynosSource::initializePlugin() {
    const IPackageRepository *repo = nullptr;
    if (m_packageDb && m_packageDb->repository()) {
        repo = m_packageDb->repository().get();
        if (!repo->hasPackage(QString("EXN"))) {
            m_lastError = QString("Cannot get Exynos package");
            qWarning() << "Cannot get Exynos package";
            return false;
        }
    }
    if (!m_plugin) {
        m_plugin = loadDynamicSocPlugin<IExynosDevicePlugin>(QString("EXN"), repo);
    }
    if (!m_plugin) {
        m_lastError = QString("Cannot load plugin: %1")
                          .arg(QString(IExynosDevicePlugin::kInterfaceIid));
        qWarning() << "Cannot load plugin: " << IExynosDevicePlugin::kInterfaceIid;
        return false;
    }
    return true;
}

/* [VA: 0x140396230 | MOBILeditForensic.exe.c:591645 | FUN_140396230] */
bool CExynosSource::connectOdinDevice(int comPortNumber, int32_t unlockingDataId) {
    if (m_odinConnected) {
        m_lastError = QString("Device in Odin already connected");
        qWarning() << "Device in Odin already connected";
        return false;
    }
    if (comPortNumber < 0) {
        m_lastError = QString("Source is not device");
        qWarning() << "Source is not device";
        return false;
    }
    if (!initializePlugin()) {
        return false;
    }

    QString portStr = QString("COM%1").arg(static_cast<int64_t>(comPortNumber));
    if (!m_plugin->connectOdin(portStr)) {
        m_lastError = QString("Cannot connect Odin on %1").arg(portStr);
        return false;
    }

    if (m_packageDb && unlockingDataId >= 0) {
        if (!m_packageDb->isOpen()) {
            m_packageDb->openDatabase();
        }
        QByteArray primaryPayload = m_packageDb->loadPrimaryPathPayload(unlockingDataId);
        std::map<std::string, QByteArray> ramdisksAndObex;
        m_packageDb->loadExynosRamdisksAndObex(&ramdisksAndObex);

        if (!m_plugin->uploadRecoveryAndRamdisk(primaryPayload, ramdisksAndObex)) {
            m_plugin->disconnectOdin();
            m_lastError = QString("Failed uploading Exynos recovery/ramdisk");
            return false;
        }
    }

    m_connectedPort = portStr;
    m_odinConnected = true;
    return true;
}

void CExynosSource::disconnectOdinDevice() {
    if (m_plugin && m_odinConnected) {
        m_plugin->disconnectOdin();
    }
    m_odinConnected = false;
    m_connectedPort = QString();
}

/* [VA: 0x140396d40 | MOBILeditForensic.exe.c:592010 | FUN_140396d40] */
bool CExynosSource::verifyExynosRecoveryGetprop(const QByteArray &getpropTxt) {
    return containsBytes(getpropTxt, "[compelson.manufacturer]: [exynos]") &&
           containsBytes(getpropTxt, "[compelson.adbd]: [ready]");
}

} // namespace qunlocking
