/*
 * SpreadtrumSource.cpp
 * Reconstructed C++17 implementation of `qunlocking::CSpreadtrumSource`.
 *
 * Original unit:
 *   `c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\SpreadtrumSource.cpp`
 *   Source carve: `src/14_soc_mtk_unisoc_exynos_and_packages.c` (lines 13695..17560)
 *
 * Complete VA Coverage Ledger (`0x1403b72e0..0x1403b7890` & `0x1403c33b0..0x1403c7610` — 84 carved VAs):
 *   - Folded Qt5 moc / QList / QMap / `std::vector` / `std::shared_ptr` boilerplate:
 *       0x1403b72e0..0x1403b7890 (`CSpreadtrumSource` moc & signal thunks),
 *       0x1403c33b0..0x1403c3480, 0x1403c6a70..0x1403c7610 (container detach, free & unwind thunks)
 *   - Reconstructed Domain Functions & Exact Log Messages:
 *       0x1403c3490 (`initializePlugin` — `"SPD"`, `"Cannot get Spreadtrum package"`,
 *                    `"cz.compelson.spreadtrumInterface/1.0"`, `"Cannot load plugin: "`)
 *       0x1403c4120 (`loadFdlConfigFromUnlockingId` — `"fdl1"`, `"fdl2"`, `"fdl1Address"`, `"fdl2Address"`,
 *                    `"Cannot init spreadtrum source"`)
 *       0x1403c4850 (`connectBootloader` — `"SPD bootloader mode"`, `"Connecting..."`, `"COM%1"`)
 *       0x1403c5210 (`createCryptoEngine` — `CSpreadtrumCryptoEngine`)
 *       0x1403c5560 (`extractPhysicalPartitions` — `"Cannot create path for: "`, `"Creating physical..."`,
 *                    `"Extracting %1..."`, `"Failed to get physical"`, `"data.%1"`, `"%1.%2"`).
 */
#include "qunlocking/soc_sources.h"

#include <cstdlib>
#include <filesystem>
#include <fstream>

namespace qunlocking {

namespace {

std::string toStdUtf8(const QString &s) {
    QByteArray b = s.toUtf8();
    return b.isEmpty() ? std::string() : std::string(b.constData(), static_cast<size_t>(b.size()));
}

uint32_t parseHexOrDecU32(const QJsonValue &v) {
    QString s = v.toString();
    if (!s.isEmpty()) {
        std::string txt = toStdUtf8(s);
        int base = (txt.size() > 2 && txt[0] == '0' && (txt[1] == 'x' || txt[1] == 'X')) ? 16 : 10;
        const char *p = (base == 16) ? (txt.c_str() + 2) : txt.c_str();
        return static_cast<uint32_t>(std::strtoul(p, nullptr, base));
    }
    return static_cast<uint32_t>(v.toInt(0));
}

} // namespace

CSpreadtrumSource::CSpreadtrumSource(
    std::shared_ptr<CUnlockingPackageDb> packageDb,
    std::shared_ptr<ISpreadtrumDevicePlugin> plugin)
    : m_packageDb(std::move(packageDb)),
      m_plugin(std::move(plugin)) {}

CSpreadtrumSource::~CSpreadtrumSource() {
    disconnectBootloader();
}

void CSpreadtrumSource::setPackageDb(std::shared_ptr<CUnlockingPackageDb> packageDb) {
    m_packageDb = std::move(packageDb);
}

void CSpreadtrumSource::setPlugin(std::shared_ptr<ISpreadtrumDevicePlugin> plugin) {
    m_plugin = std::move(plugin);
}

/* [VA: 0x1403c3490 | MOBILeditForensic.exe.c:608520 | FUN_1403c3490] */
bool CSpreadtrumSource::initializePlugin() {
    const IPackageRepository *repo = nullptr;
    if (m_packageDb && m_packageDb->repository()) {
        repo = m_packageDb->repository().get();
        if (!repo->hasPackage(QString("SPD"))) {
            m_lastError = QString("Cannot get Spreadtrum package");
            qWarning() << "Cannot get Spreadtrum package";
            return false;
        }
    }
    if (!m_plugin) {
        m_plugin = loadDynamicSocPlugin<ISpreadtrumDevicePlugin>(QString("SPD"), repo);
    }
    if (!m_plugin) {
        m_lastError = QString("Cannot load plugin: %1")
                          .arg(QString(ISpreadtrumDevicePlugin::kInterfaceIid));
        qWarning() << "Cannot load plugin: " << ISpreadtrumDevicePlugin::kInterfaceIid;
        return false;
    }
    return true;
}

/* [VA: 0x1403c4120 | MOBILeditForensic.exe.c:608890 | FUN_1403c4120] */
bool CSpreadtrumSource::loadFdlConfigFromUnlockingId(int32_t unlockingDataId,
                                                     SSpreadtrumFdlConfig *outConfig) {
    if (!outConfig || !m_packageDb) {
        qWarning() << "Cannot init spreadtrum source";
        return false;
    }
    if (!m_packageDb->isOpen() && !m_packageDb->openDatabase()) {
        qWarning() << "Cannot init spreadtrum source";
        return false;
    }

    QJsonObject jsonObj;
    std::map<std::string, QByteArray> payloads;
    if (!m_packageDb->loadJsonAndPayloadsMap(unlockingDataId, &jsonObj, &payloads)) {
        qWarning() << "Cannot init spreadtrum source";
        return false;
    }

    auto itFdl1 = payloads.find("fdl1");
    auto itFdl2 = payloads.find("fdl2");
    if (itFdl1 == payloads.end() || itFdl2 == payloads.end()) {
        qWarning() << "Cannot init spreadtrum source";
        return false;
    }

    outConfig->fdl1Data    = itFdl1->second;
    outConfig->fdl2Data    = itFdl2->second;
    outConfig->fdl1Address = parseHexOrDecU32(jsonObj.value("fdl1Address"));
    outConfig->fdl2Address = parseHexOrDecU32(jsonObj.value("fdl2Address"));

    /* Also support nested `"payloads"` per-item `"address"` fields */
    QJsonArray arr = jsonObj.value("payloads").toArray();
    for (int i = 0; i < arr.size(); ++i) {
        QJsonObject item = arr.at(i).toObject();
        QString t = item.value("type").toString();
        if (t == "fdl1" && item.contains("address")) {
            outConfig->fdl1Address = parseHexOrDecU32(item.value("address"));
        } else if (t == "fdl2" && item.contains("address")) {
            outConfig->fdl2Address = parseHexOrDecU32(item.value("address"));
        }
    }
    return true;
}

/* [VA: 0x1403c4850 | MOBILeditForensic.exe.c:609180 | FUN_1403c4850] */
bool CSpreadtrumSource::connectBootloader(int comPortNumber,
                                          const SSpreadtrumFdlConfig &fdlConfig,
                                          const SSocDumpProgressCallback &cb) {
    if (!initializePlugin()) {
        return false;
    }
    if (cb.onStatusText) {
        cb.onStatusText(QString("Connecting..."));
    }
    qInfo() << "SPD bootloader mode " << QString("COM%1").arg(static_cast<int64_t>(comPortNumber));

    if (!m_plugin->connectBootloader(comPortNumber,
                                     fdlConfig.fdl1Data,
                                     fdlConfig.fdl1Address,
                                     fdlConfig.fdl2Data,
                                     fdlConfig.fdl2Address)) {
        m_lastError = QString("Cannot init spreadtrum source");
        qWarning() << "Cannot init spreadtrum source";
        m_connected = false;
        return false;
    }

    m_comPort = comPortNumber;
    m_connected = true;
    return true;
}

void CSpreadtrumSource::disconnectBootloader() {
    if (m_plugin && m_connected) {
        m_plugin->disconnectBootloader();
    }
    m_connected = false;
}

QString CSpreadtrumSource::portName() const {
    return (m_comPort >= 0) ? QString("COM%1").arg(static_cast<int64_t>(m_comPort)) : QString();
}

/* [VA: 0x1403c5210 | MOBILeditForensic.exe.c:609510 | FUN_1403c5210] */
std::shared_ptr<CSpreadtrumCryptoEngine> CSpreadtrumSource::createCryptoEngine() {
    if (!m_plugin || !m_connected) {
        return nullptr;
    }
    return std::make_shared<CSpreadtrumCryptoEngine>(m_plugin);
}

/* [VA: 0x1403c5560 | MOBILeditForensic.exe.c:609640 | FUN_1403c5560] */
SExtractedPhysicalImage CSpreadtrumSource::extractPhysicalPartitions(
    const QString &outputDir,
    const std::vector<std::string> &targetPartitions,
    const SSocDumpProgressCallback &cb) {
    SExtractedPhysicalImage result;
    result.filePath = outputDir;

    if (!m_plugin || !m_connected) {
        m_lastError = QString("Failed to get physical");
        qWarning() << "Failed to get physical";
        return result;
    }

    std::filesystem::path baseDir = std::filesystem::u8path(toStdUtf8(outputDir));
    std::error_code ec;
    std::filesystem::create_directories(baseDir, ec);
    if (ec && !std::filesystem::exists(baseDir)) {
        m_lastError = QString("Cannot create path for: %1").arg(outputDir);
        qWarning() << "Cannot create path for: " << outputDir;
        return result;
    }

    if (cb.onStatusText) {
        cb.onStatusText(QString("Creating physical..."));
    }

    std::vector<SSpreadtrumPartitionInfo> allParts = m_plugin->listPartitions();
    std::vector<SSpreadtrumPartitionInfo> selected;
    if (targetPartitions.empty()) {
        selected = allParts;
    } else {
        for (const auto &want : targetPartitions) {
            for (const auto &avail : allParts) {
                if (avail.name == want) {
                    selected.push_back(avail);
                    break;
                }
            }
        }
    }

    uint64_t totalExpected = 0;
    for (const auto &p : selected) {
        totalExpected += p.size;
    }

    uint64_t totalWritten = 0;
    size_t partIdx = 0;
    for (const auto &part : selected) {
        if (cb.isCanceled && cb.isCanceled()) {
            m_lastError = QString("Failed to get physical");
            return result;
        }

        QString partNameQ = QString::fromUtf8(part.name.c_str(), static_cast<int>(part.name.size()));
        if (cb.onStatusText) {
            cb.onStatusText(QString("Extracting %1...").arg(partNameQ));
        }

        QString outFileName = QString("%1.%2")
                                  .arg(QString("data.%1").arg(static_cast<uint64_t>(partIdx)))
                                  .arg(partNameQ);
        std::filesystem::path partPath = baseDir / toStdUtf8(outFileName);
        std::ofstream ofs(partPath, std::ios::binary | std::ios::trunc);
        if (!ofs.is_open()) {
            m_lastError = QString("Cannot create path for: %1").arg(outFileName);
            qWarning() << "Cannot create path for: " << outFileName;
            return result;
        }

        bool ok = m_plugin->readPartition(
            part.name,
            part.size,
            [&](const uint8_t *chunk, size_t len) -> bool {
                if (cb.isCanceled && cb.isCanceled()) {
                    return false;
                }
                if (chunk && len > 0) {
                    ofs.write(reinterpret_cast<const char *>(chunk),
                              static_cast<std::streamsize>(len));
                    if (!ofs.good()) {
                        return false;
                    }
                    totalWritten += len;
                    if (cb.onProgressBytes) {
                        cb.onProgressBytes(totalWritten, totalExpected);
                    }
                }
                return true;
            });
        ofs.close();

        if (!ok) {
            m_lastError = QString("Failed to get physical");
            qWarning() << "Failed to get physical";
            return result;
        }

        std::string u8PartPath = partPath.u8string();
        result.partitionFiles[part.name] =
            QString::fromUtf8(u8PartPath.c_str(), static_cast<int>(u8PartPath.size()));
        ++partIdx;
    }

    auto engine = createCryptoEngine();
    if (engine) {
        QByteArray jsonOut;
        engine->toJson(&jsonOut);
        result.cryptoEngineJson = std::move(jsonOut);
    }

    result.totalBytes = totalWritten;
    result.success = true;
    return result;
}

} // namespace qunlocking
