/*
 * EdlSource.cpp
 * Reconstructed C++17 implementation of `qunlocking::CEdlSource`.
 *
 * Original unit:
 *   `c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\EdlSource.cpp`
 *   Source carve: `src/14_soc_mtk_unisoc_exynos_and_packages.c` (lines 17565..19655)
 *
 * Complete VA Coverage Ledger (`0x1403c7740..0x1403c9780` — 36 carved VAs):
 *   - Folded Qt5 moc / QList / `std::shared_ptr` boilerplate:
 *       0x1403c7740..0x1403c7c90, 0x1403c9300..0x1403c9780
 *   - Reconstructed Domain Functions & Exact Log Messages:
 *       0x1403c7ca0 (`connectAndLoadProgrammer` / `readSaharaIdentity` —
 *                    `"failed to get HWID: "`, `"failed to get serial: "`,
 *                    `"failed to get OEM_PK_HASH: "`, `"failed to get MSM_ID: "`,
 *                    `"failed to get OEM_ID: "`, `"failed to get MODEL_ID: "`,
 *                    `"failed to get SBL version: "`, `"first connection failed: "`,
 *                    `"Loaded programmer: "`, `"could not connect to edl device: "`)
 *       0x1403c8760 (`disconnectEdl` — `"could not reset the edl device: "`,
 *                    `"could not connection to the edl device: "`)
 *       0x1403c8a40 (`downloadPhysicalDump` — `"Creating physical..."`,
 *                    `"could not get dump info from edl: "`, `"could not get dump size from edl: "`,
 *                    `"could not start download of edl: "`, `"could not get progress: "`,
 *                    `"could not get download status: "`, `"download abort failed: "`,
 *                    `"edl was canceled"`, `"edl finished with status: "`,
 *                    `"could not release token: "`).
 */
#include "qunlocking/soc_sources.h"

#include <chrono>
#include <filesystem>
#include <string>
#include <thread>

namespace qunlocking {

namespace {

std::wstring qstrToWide(const QString &s) {
    QByteArray utf8 = s.toUtf8();
    if (utf8.isEmpty()) {
        return std::wstring();
    }
    std::filesystem::path p = std::filesystem::u8path(
        std::string(utf8.constData(), static_cast<size_t>(utf8.size())));
    return p.wstring();
}

} // namespace

CEdlSource::CEdlSource(std::shared_ptr<CUnlockingPackageDb> packageDb)
    : m_packageDb(std::move(packageDb)) {}

CEdlSource::~CEdlSource() {
    disconnectEdl(false);
}

void CEdlSource::setPackageDb(std::shared_ptr<CUnlockingPackageDb> packageDb) {
    m_packageDb = std::move(packageDb);
}

bool CEdlSource::readSaharaIdentity() {
    if (!m_session) {
        return false;
    }

    uint16_t rc = edl_lib_get_hwid(m_session, &m_devInfo.hwid);
    if (rc != edl::EdlResultOk) {
        qWarning() << "failed to get HWID: " << rc;
    }

    rc = edl_lib_get_serial(m_session, &m_devInfo.serial);
    if (rc != edl::EdlResultOk) {
        qWarning() << "failed to get serial: " << rc;
    }

    uint8_t pkHashBuf[96] = {};
    uint64_t pkHashLen = sizeof(pkHashBuf);
    rc = edl_lib_get_oem_pk_hash(m_session, pkHashBuf, &pkHashLen);
    if (rc != edl::EdlResultOk) {
        qWarning() << "failed to get OEM_PK_HASH: " << rc;
    } else if (pkHashLen > 0) {
        QByteArray rawPk(reinterpret_cast<const char *>(pkHashBuf),
                         static_cast<int>(pkHashLen));
        m_devInfo.oemPkHashHex = QString::fromUtf8(rawPk.toHex());
    }

    rc = edl_lib_get_msm_id(m_session, &m_devInfo.msmId);
    if (rc != edl::EdlResultOk) {
        qWarning() << "failed to get MSM_ID: " << rc;
    }

    rc = edl_lib_get_oem_id(m_session, &m_devInfo.oemId);
    if (rc != edl::EdlResultOk) {
        qWarning() << "failed to get OEM_ID: " << rc;
    }

    rc = edl_lib_get_model_id(m_session, &m_devInfo.modelId);
    if (rc != edl::EdlResultOk) {
        qWarning() << "failed to get MODEL_ID: " << rc;
    }

    rc = edl_lib_get_sbl_version(m_session, &m_devInfo.sblVersion);
    if (rc != edl::EdlResultOk) {
        qWarning() << "failed to get SBL version: " << rc;
    }
    return true;
}

/* [VA: 0x1403c7ca0 | MOBILeditForensic.exe.c:610680 | FUN_1403c7ca0] */
bool CEdlSource::connectAndLoadProgrammer(uint16_t portIndex,
                                          const QByteArray &explicitProgrammer) {
    disconnectEdl(false);
    m_portIndex = portIndex;

    /* First connection without programmer enters Sahara Command Mode (code 6) or direct active mode (code 0) */
    uint16_t rc = edl_lib_connect(portIndex, nullptr, &m_session);
    if (rc == edl::EdlResultOk) {
        return true;
    }
    if (rc != edl::EdlResultNoProgrammerSaharaReady || m_session == nullptr) {
        m_lastError = QString("first connection failed: %1").arg(static_cast<uint64_t>(rc));
        qWarning() << "first connection failed: " << rc;
        disconnectEdl(false);
        return false;
    }

    readSaharaIdentity();

    if (!explicitProgrammer.isEmpty()) {
        rc = edl_lib_upload_programmer_memory(
            m_session,
            explicitProgrammer.constData(),
            static_cast<uint32_t>(explicitProgrammer.size()));
        if (rc == edl::EdlResultOk) {
            m_loadedProgrammerPath = QString("<memory>");
            qInfo() << "Loaded programmer: " << m_loadedProgrammerPath;
            return true;
        }
        m_lastError = QString("could not connect to edl device: %1").arg(static_cast<uint64_t>(rc));
        qWarning() << "could not connect to edl device: " << rc;
        disconnectEdl(false);
        return false;
    }

    if (!m_packageDb || (!m_packageDb->isOpen() && !m_packageDb->openDatabase())) {
        m_lastError = QString("could not connect to edl device: database closed");
        qWarning() << "could not connect to edl device: database closed";
        disconnectEdl(false);
        return false;
    }

    std::vector<QString> candidateProgrammers = m_packageDb->queryEdlProgrammers(
        m_devInfo.oemPkHashHex,
        m_devInfo.msmId,
        static_cast<int32_t>(m_devInfo.oemId),
        static_cast<int32_t>(m_devInfo.modelId),
        m_devInfo.sblVersion);

    for (const QString &progPath : candidateProgrammers) {
        QByteArray progBytes = m_packageDb->readPayloadBytes(progPath);
        if (progBytes.isEmpty()) {
            continue;
        }
        rc = edl_lib_upload_programmer_memory(
            m_session,
            progBytes.constData(),
            static_cast<uint32_t>(progBytes.size()));
        if (rc == edl::EdlResultOk) {
            m_loadedProgrammerPath = progPath;
            qInfo() << "Loaded programmer: " << progPath;
            return true;
        }
    }

    m_lastError = QString("could not connect to edl device: no matching programmer");
    qWarning() << "could not connect to edl device: " << rc;
    disconnectEdl(false);
    return false;
}

/* [VA: 0x1403c8760 | MOBILeditForensic.exe.c:611020 | FUN_1403c8760] */
void CEdlSource::disconnectEdl(bool resetDevice) {
    if (!m_session) {
        return;
    }
    if (resetDevice) {
        uint16_t rc = edl_lib_reset_device(m_session);
        if (rc != edl::EdlResultOk) {
            qWarning() << "could not reset the edl device: " << rc;
        }
    }
    uint16_t discRc = edl_lib_disconnect(m_session);
    if (discRc != edl::EdlResultOk) {
        qWarning() << "could not connection to the edl device: " << discRc;
    }
    m_session = nullptr;
}

/* [VA: 0x1403c8a40 | MOBILeditForensic.exe.c:611150 | FUN_1403c8a40] */
SExtractedPhysicalImage CEdlSource::downloadPhysicalDump(
    const QString &outputFilePath,
    const SSocDumpProgressCallback &cb) {
    SExtractedPhysicalImage result;
    result.filePath = outputFilePath;

    if (!m_session) {
        m_lastError = QString("could not connection to the edl device: 4");
        qWarning() << "could not connection to the edl device: " << 4;
        return result;
    }

    if (cb.onStatusText) {
        cb.onStatusText(QString("Creating physical..."));
    }

    uint16_t rc = edl_lib_read_dump_info(m_session);
    if (rc != edl::EdlResultOk) {
        m_lastError = QString("could not get dump info from edl: %1").arg(static_cast<uint64_t>(rc));
        qWarning() << "could not get dump info from edl: " << rc;
        return result;
    }

    int64_t dumpSize = 0;
    rc = edl_lib_get_dump_size(m_session, &dumpSize);
    if (rc != edl::EdlResultOk || dumpSize <= 0) {
        m_lastError = QString("could not get dump size from edl: %1").arg(static_cast<uint64_t>(rc));
        qWarning() << "could not get dump size from edl: " << rc;
        return result;
    }

    std::wstring wideOut = qstrToWide(outputFilePath);
    EdlTaskHandle task = nullptr;
    rc = edl_lib_download_dump_async(m_session, wideOut.c_str(), &task);
    if (rc != edl::EdlResultOk || task == nullptr) {
        m_lastError = QString("could not start download of edl: %1").arg(static_cast<uint64_t>(rc));
        qWarning() << "could not start download of edl: " << rc;
        return result;
    }

    uint16_t finalStatus = edl::EdlTaskFailed;
    uint64_t bytesDone = 0;
    while (true) {
        if (cb.isCanceled && cb.isCanceled()) {
            uint16_t abortRc = edl_lib_abort_task(task);
            if (abortRc != edl::EdlResultOk) {
                qWarning() << "download abort failed: " << abortRc;
            }
            m_lastError = QString("edl was canceled");
            qInfo() << "edl was canceled";
            finalStatus = edl::EdlTaskAborted;
            break;
        }

        uint16_t progRc = edl_lib_get_task_progress(task, &bytesDone);
        if (progRc != edl::EdlResultOk) {
            qWarning() << "could not get progress: " << progRc;
        } else if (cb.onProgressBytes) {
            cb.onProgressBytes(bytesDone, static_cast<uint64_t>(dumpSize));
        }

        uint16_t curStatus = edl::EdlTaskRunning;
        uint16_t statRc = edl_lib_get_task_status(task, &curStatus);
        if (statRc != edl::EdlResultOk) {
            qWarning() << "could not get download status: " << statRc;
            finalStatus = edl::EdlTaskFailed;
            break;
        }

        if (curStatus != edl::EdlTaskRunning) {
            finalStatus = curStatus;
            break;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    uint16_t relRc = edl_lib_release_task(task);
    if (relRc != edl::EdlResultOk) {
        qWarning() << "could not release token: " << relRc;
    }

    if (finalStatus != edl::EdlTaskSucceeded) {
        qWarning() << "edl finished with status: " << finalStatus;
        if (m_lastError.isEmpty()) {
            m_lastError = QString("edl finished with status: %1").arg(static_cast<uint64_t>(finalStatus));
        }
        return result;
    }

    result.totalBytes = static_cast<uint64_t>(dumpSize);
    result.success = true;
    return result;
}

} // namespace qunlocking
