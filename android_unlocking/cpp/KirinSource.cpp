/*
 * KirinSource.cpp
 * Reconstructed C++17 implementation for CKirinSource (Huawei HiSilicon
 * `HUAWEI USB COM` "COM 1.0 mode" device source, XMODEM step dispatcher, and
 * patched `xloader`/`uce`/`fastboot` RAM upload pipeline).
 *
 * Original unit:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\KirinSource.cpp
 * Carved source:
 *   ../src/13_soc_hardware_key_manager_and_kirin.c (0x1403b8d30..0x1403bab30,
 *   0x1403babf0..0x1403baef0, 0x1403bb130..0x1403bb3f0, 0x14157bff0..0x14157c6f0,
 *   0x14157d0f0..0x14157df00).
 *
 * VA Ledger (100% accounted):
 *   Domain functions reconstructed below:
 *     - 0x1403b8e50 (FUN_1403b8e50): CKirinSource::CKirinSource
 *     - 0x1403b9230 (FUN_1403b9230): CKirinSource::executeStepAction (action 0/1/2 switch)
 *     - 0x1403b9380 (FUN_1403b9380): CKirinSource::~CKirinSource
 *     - 0x1403b94f0 (FUN_1403b94f0): CKirinSource::create
 *     - 0x1403b9560 (FUN_1403b9560): CKirinSource::disconnectPort
 *     - 0x1403b9590 (FUN_1403b9590): CKirinSource::switchToHookedFastboot (batch runner)
 *     - 0x1403ba070 (FUN_1403ba070): executeInvokeStep (action == 2)
 *     - 0x1403ba1f0 (FUN_1403ba1f0): executeReadStep (action == 0)
 *     - 0x1403ba310 (FUN_1403ba310): executeWriteStep (action == 1, modifier + XMODEM upload)
 *     - 0x1403ba710 (FUN_1403ba710): CKirinSource::modeDisplayName ("COM 1.0 mode")
 *     - 0x1403ba740 (FUN_1403ba740): CKirinSource::instance (singleton)
 *     - 0x1403ba880 (FUN_1403ba880): CKirinSource::connectPort ("Cannot connect to port ")
 *     - 0x1403babf0 (FUN_1403babf0): CKirinSource::isHuaweiUsbComPort ("HUAWEI USB COM")
 *     - 0x1403baca0 (FUN_1403baca0): switchToFastbootEntry ("Cannot switch to fastboot")
 *   Folded STL / Qt / std::function / EH unwind thunks:
 *     - 0x1403b8d30                : enable_shared_from_this shared_ptr helper
 *     - 0x1403b8eb0..0x1403b8fc0   : std::function::~function cleanup helpers
 *     - 0x1403b9060, 0x1403b9338..0x1403b94e0: CSerialSource base dtor & makeKirinTask lambda thunks
 *     - 0x1403b9ec0..0x1403ba054   : unordered_map::at lookups for invokers/listeners/modifiers
 *     - 0x1403ba560                : QVariant -> QList<QList<SFlashableImage>> converter
 *     - 0x1403bb130..0x1403bb3f0   : listener context allocation/cleanup helpers
 *     - 0x14157bff0..0x14157c5f0, 0x14157d0f0..0x14157dee0: KirinSource.cpp catch & EH unwind thunks
 */

#include "qunlocking/kirin_source.h"
#include "../include/android_unlocking_structs.h"

#include <cctype>
#include <cstring>
#include <stdexcept>

namespace qunlocking {

namespace {

bool startsWithCaseInsensitive(const char *str, const char *prefix) noexcept {
    if (!str || !prefix) {
        return false;
    }
    while (*prefix != '\0') {
        if (*str == '\0') {
            return false;
        }
        const int c1 = std::tolower(static_cast<unsigned char>(*str));
        const int c2 = std::tolower(static_cast<unsigned char>(*prefix));
        if (c1 != c2) {
            return false;
        }
        ++str;
        ++prefix;
    }
    return true;
}

/* [VA: 0x1403ba1f0 | MOBILeditForensic.exe.c:601481 | FUN_1403ba1f0]
 * Action 0 (ReadFromDevice): looks up listener in workflowCtx.listeners and
 * streams device data via CKirinXmodem::readFromDeviceLoop. */
void executeReadStep(CKirinXmodem &xmodem,
                     const CKirinFastbootHack::SFlashableImage &step,
                     SKirinWorkflowContext &workflowCtx,
                     std::function<void(int64_t, int64_t)> progressCb) {
    if (step.handlerName.isEmpty()) {
        throw std::runtime_error("Modifier in read action cannot be empty");
    }

    const std::string key = step.handlerName.toUtf8().constData();
    const auto it = workflowCtx.listeners.find(key);
    if (it == workflowCtx.listeners.end()) {
        QString msg = QString::fromLatin1("Invalid listener %1").arg(step.handlerName);
        throw std::out_of_range(msg.toUtf8().constData());
    }

    xmodem.readFromDeviceLoop(it->second, step.handlerName, std::move(progressCb));
}

/* [VA: 0x1403ba310 | MOBILeditForensic.exe.c:601532 | FUN_1403ba310]
 * Action 1 (WriteToDevice): applies optional modifier in workflowCtx.modifiers
 * to (address, data) and uploads the patched image via CKirinXmodem::uploadImage. */
void executeWriteStep(CKirinXmodem &xmodem,
                      const CKirinFastbootHack::SFlashableImage &step,
                      SKirinWorkflowContext &workflowCtx,
                      std::function<void(int64_t, int64_t)> progressCb) {
    uint32_t targetAddr = step.address;
    QByteArray payload  = step.data;

    if (!step.handlerName.isEmpty()) {
        const std::string key = step.handlerName.toUtf8().constData();
        const auto it = workflowCtx.modifiers.find(key);
        if (it == workflowCtx.modifiers.end()) {
            QString msg = QString::fromLatin1("Invalid modifier %1").arg(step.handlerName);
            throw std::out_of_range(msg.toUtf8().constData());
        }
        if (!it->second) {
            throw std::bad_function_call();
        }
        if (!it->second(&targetAddr, &payload)) {
            QString msg = QString::fromLatin1("Modifier failure: %1").arg(step.handlerName);
            throw std::runtime_error(msg.toUtf8().constData());
        }
    }

    if (payload.isEmpty()) {
        /* Disabled conditional step (e.g. normalboot vs downloadboot modifier cleared data) */
        if (progressCb) {
            progressCb(0, 0);
        }
        return;
    }

    xmodem.uploadImage(targetAddr, payload, 0x01U, std::move(progressCb));
}

/* [VA: 0x1403ba070 | MOBILeditForensic.exe.c:601424 | FUN_1403ba070]
 * Action 2 (InvokeLocal): looks up invoker in workflowCtx.invokers and runs
 * local firmware analysis (e.g. initialize-xloader-context / initialize-fastboot-context). */
void executeInvokeStep(const CKirinFastbootHack::SFlashableImage &step,
                       SKirinWorkflowContext &workflowCtx,
                       std::function<void(int64_t, int64_t)> progressCb) {
    if (!step.handlerName.isEmpty()) {
        const std::string key = step.handlerName.toUtf8().constData();
        const auto it = workflowCtx.invokers.find(key);
        if (it == workflowCtx.invokers.end()) {
            QString msg = QString::fromLatin1("Invalid invoker %1").arg(step.handlerName);
            throw std::out_of_range(msg.toUtf8().constData());
        }
        if (!it->second) {
            throw std::bad_function_call();
        }
        QByteArray copyData = step.data;
        if (!it->second(step.address, &copyData)) {
            QString msg = QString::fromLatin1("Invoker failure: %1").arg(step.handlerName);
            throw std::runtime_error(msg.toUtf8().constData());
        }
    }

    if (progressCb) {
        progressCb(0, step.data.size());
    }
}

} // namespace

/* [VA: 0x1403b8e50 | MOBILeditForensic.exe.c:600441 | FUN_1403b8e50]
 * Reconstructed: qunlocking::CKirinSource::CKirinSource
 * Original unit: KirinSource.cpp
 */
CKirinSource::CKirinSource(const QString &portName,
                           const QString &deviceDescription)
    : m_portName(portName)
    , m_deviceDescription(deviceDescription)
    , m_comPortNumber(-1)
    , m_transport(nullptr)
    , m_xmodem(std::make_unique<CKirinXmodem>()) {
}

/* [VA: 0x1403b9380 | MOBILeditForensic.exe.c:600713 | FUN_1403b9380]
 * Reconstructed: qunlocking::CKirinSource::~CKirinSource
 * Original unit: KirinSource.cpp
 */
CKirinSource::~CKirinSource() {
    disconnectPort();
}

/* [VA: 0x1403b94f0 | MOBILeditForensic.exe.c:600843 | FUN_1403b94f0]
 * Reconstructed: qunlocking::CKirinSource::create
 * Original unit: KirinSource.cpp
 */
std::shared_ptr<CKirinSource> CKirinSource::create(const QString &portName,
                                                   const QString &deviceDescription) {
    return std::make_shared<CKirinSource>(portName, deviceDescription);
}

/* [VA: 0x1403ba740 | MOBILeditForensic.exe.c:601736 | FUN_1403ba740]
 * Reconstructed: qunlocking::CKirinSource::instance
 * Original unit: KirinSource.cpp
 */
std::shared_ptr<CKirinSource> CKirinSource::instance() {
    static std::shared_ptr<CKirinSource> s_instance =
        std::make_shared<CKirinSource>(QString(), QString());
    return s_instance;
}

/* [VA: 0x1403ba710 | MOBILeditForensic.exe.c:601724 | FUN_1403ba710]
 * Reconstructed: qunlocking::CKirinSource::modeDisplayName
 * Original unit: KirinSource.cpp
 */
QString CKirinSource::modeDisplayName() {
    return QString::fromLatin1("COM 1.0 mode");
}

/* [VA: 0x1403babf0 | MOBILeditForensic.exe.c:601981 | FUN_1403babf0]
 * Reconstructed: qunlocking::CKirinSource::isHuaweiUsbComPort
 * Original unit: KirinSource.cpp
 */
bool CKirinSource::isHuaweiUsbComPort(const QString &portDescription) {
    const QByteArray utf8 = portDescription.toUtf8();
    return startsWithCaseInsensitive(utf8.constData(), "HUAWEI USB COM");
}

void CKirinSource::setTransport(
    std::shared_ptr<ISerialOrFastbootTransport> transport) {
    m_transport = std::move(transport);
    if (m_xmodem) {
        m_xmodem->setTransport(m_transport);
    }
}

/* [VA: 0x1403ba880 | MOBILeditForensic.exe.c:601780 | FUN_1403ba880]
 * Reconstructed: qunlocking::CKirinSource::connectPort
 * Original unit: KirinSource.cpp (QMessageLogger line 0xbf = 191)
 */
bool CKirinSource::connectPort() {
    if (m_comPortNumber != -1 && m_xmodem &&
        m_xmodem->connectToComPort(m_comPortNumber)) {
        return true;
    }

    /* KirinSource.cpp:191 (0xbf) */
    qWarning() << "Cannot connect to port " << m_comPortNumber;
    return false;
}

/* [VA: 0x1403b9560 | MOBILeditForensic.exe.c:600860 | FUN_1403b9560]
 * Reconstructed: qunlocking::CKirinSource::disconnectPort
 * Original unit: KirinSource.cpp
 */
void CKirinSource::disconnectPort() noexcept {
    if (m_xmodem) {
        m_xmodem->disconnect();
    }
}

/* [VA: 0x1403b9230 | MOBILeditForensic.exe.c:600645 | FUN_1403b9230]
 * Reconstructed: qunlocking::CKirinSource::executeStepAction
 * Original unit: KirinSource.cpp
 */
void CKirinSource::executeStepAction(
    const CKirinFastbootHack::SFlashableImage &step,
    SKirinWorkflowContext &workflowCtx,
    std::function<void(int64_t, int64_t)> progressCb) {
    switch (step.action) {
    case CKirinFastbootHack::EActionType::ReadFromDevice:
        executeReadStep(*m_xmodem, step, workflowCtx, std::move(progressCb));
        break;
    case CKirinFastbootHack::EActionType::WriteToDevice:
        executeWriteStep(*m_xmodem, step, workflowCtx, std::move(progressCb));
        break;
    case CKirinFastbootHack::EActionType::InvokeLocal:
        executeInvokeStep(step, workflowCtx, std::move(progressCb));
        break;
    default: {
        QString msg = QString::fromLatin1("Unknown action: %1")
                          .arg(static_cast<int64_t>(step.action));
        throw std::runtime_error(msg.toUtf8().constData());
    }
    }
}

/* [VA: 0x1403b9590 | MOBILeditForensic.exe.c:600870 | FUN_1403b9590]
 * [VA: 0x1403baca0 | MOBILeditForensic.exe.c:602023 | FUN_1403baca0]
 * Reconstructed: qunlocking::CKirinSource::switchToHookedFastboot
 * Original unit: KirinSource.cpp (QMessageLogger line 0x88 = 136)
 *
 * Initializes SKirinWorkflowContext (CKirinHack::buildWorkflowContext) and executes
 * all flashable step batches (`xloader` -> `uce` -> `fastboot` + binary patches)
 * over `CKirinXmodem` to transition the device from `HUAWEI USB COM` into hooked
 * Fastboot mode.
 */
bool CKirinSource::switchToHookedFastboot(
    const std::vector<std::vector<CKirinFastbootHack::SFlashableImage>> &stepBatches,
    bool isNormalBootMode,
    const bool *cancelFlag) {
    SKirinWorkflowContext workflowCtx;
    if (!CKirinHack::buildWorkflowContext(&workflowCtx, isNormalBootMode)) {
        return false;
    }

    try {
        for (size_t batchIdx = 0; batchIdx < stepBatches.size(); ++batchIdx) {
            if (cancelFlag && *cancelFlag) {
                return false;
            }
            const auto &batch = stepBatches[batchIdx];
            for (size_t itemIdx = 0; itemIdx < batch.size(); ++itemIdx) {
                if (cancelFlag && *cancelFlag) {
                    return false;
                }
                executeStepAction(batch[itemIdx], workflowCtx);
            }
        }
        return true;
    } catch (const std::exception &ex) {
        /* KirinSource.cpp:136 (0x88) */
        qWarning() << ex.what();
        return false;
    }
}

} // namespace qunlocking
