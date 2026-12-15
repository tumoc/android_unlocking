/*
 * password_scheduler.h
 * Reconstructed C++17 declarations for `qunlocking::CPasswordScheduler` and
 * `qunlocking.cpp` resource initialization.
 *
 * Source evidence: android_unlocking/src/16_password_scheduler_generators_and_gpu.c
 *   - FUN_14037f5a0 : CPasswordScheduler::~CPasswordScheduler
 *   - FUN_1403808f0 / FUN_140382b10 : CPU worker thread loops
 *   - FUN_140380b00 : GPU batch worker loop ("No passwords available",
 *                     "Failed to test on GPU: %1")
 *   - FUN_140381040 : CPasswordScheduler::run orchestrator ("Failed to init %1 for %2")
 *   - FUN_140383560 / FUN_1403835c0 : thread-safe single candidate dequeue
 *   - FUN_1403838a0 : thread-safe batch candidate dequeue
 *   - FUN_140383e30 : result reporting ("%1 was successfully decrypted. Password: %2",
 *                     "Decryption of %1 was canceled", "Password cannot be decrypted")
 *   - FUN_14040e3a0 / FUN_14040e3e0 : qunlocking resource register/unregister
 */
#ifndef MOBILEDIT_QUNLOCKING_PASSWORD_SCHEDULER_H
#define MOBILEDIT_QUNLOCKING_PASSWORD_SCHEDULER_H

#include <atomic>
#include <cstdint>
#include <functional>
#include <memory>
#include <mutex>
#include <unordered_set>
#include <vector>
#include "qunlocking/cpassword_cracker.h"
#include "qunlocking/gpu_opencl_cracker.h"
#include "qunlocking/password_generators.h"

namespace qunlocking {

/* Scheduler outcome codes aligned with FUN_140380b00 / FUN_140383e30 */
enum class SchedulerStatus : int32_t {
    PasswordFound = 0,
    Exhausted     = 1,
    Canceled      = 2,
    Error         = 3,
};

struct SchedulerProgressInfo {
    int64_t testedCount = 0;
    int64_t totalCount = 0;
    int32_t estimatedRemainingSeconds = 0;
    QString currentCandidate;
    QString activeGeneratorLabel;
};

struct SchedulerRunResult {
    SchedulerStatus status = SchedulerStatus::Exhausted;
    QString         foundPassword;
    int64_t         testedCandidates = 0;
    int64_t         totalCandidates = 0;
    QString         message;
};

/* ============================================================================
 * CPasswordScheduler — multi-generator CPU + GPU verification coordinator
 * ============================================================================ */
class CPasswordScheduler {
public:
    using CandidateVerifierFn = std::function<bool(const QString &)>;
    using ProgressCallbackFn  = std::function<void(const SchedulerProgressInfo &)>;

    CPasswordScheduler();
    virtual ~CPasswordScheduler();

    /* Configure target label (used in status messages from FUN_140381040 / FUN_140383e30) */
    void setTargetName(const QString &targetName);
    const QString &targetName() const noexcept { return m_targetName; }

    /* Manage candidate generators (ordered pipeline: PIN -> Gesture -> Dictionary -> Smart) */
    void clearGenerators();
    void addGenerator(std::shared_ptr<CPasswordGenerator> generator);
    bool addGeneratorsFromJson(const QJsonArray &jsonGenerators);
    const std::vector<std::shared_ptr<CPasswordGenerator>> &generators() const noexcept {
        return m_generators;
    }

    /* Candidate exclusion list (Ghidra: param_1 + 0x10 QStringList_contains) */
    void addExcludedPasswords(const std::vector<QString> &alreadyTested);
    void clearExcludedPasswords();

    /* Thread pool sizing (0 = std::thread::hardware_concurrency(), matching QThread::idealThreadCount) */
    void setCpuThreadCount(uint32_t threads) noexcept { m_requestedThreads = threads; }
    uint32_t cpuThreadCount() const noexcept { return m_requestedThreads; }

    /* Optional GPU runner attachment */
    void setGpuRunner(std::shared_ptr<CGpuKernelRunner> gpuRunner) { m_gpuRunner = std::move(gpuRunner); }

    /* Optional progress observer */
    void setProgressCallback(ProgressCallbackFn cb) { m_progressCb = std::move(cb); }

    /* Cooperative cancellation (sets state = Canceled, matching FUN_140382cd0) */
    void cancel() noexcept;
    bool isCanceled() const noexcept { return m_canceled.load(std::memory_order_acquire); }

    /* Initialize all configured generators and compute total candidate space (FUN_140381040) */
    bool prepareGenerators(QString *outError = nullptr);

    /* [VA: 0x140383560 | FUN_140383560] Thread-safe dequeue of a single non-excluded candidate */
    QString nextCandidate();

    /* [VA: 0x1403838a0 | FUN_1403838a0] Thread-safe dequeue of up to `batchSize` candidates */
    std::vector<QString> nextBatch(int32_t batchSize);

    /* [VA: 0x140381040 | FUN_140381040] Execute full verification schedule using CPU threads (+ GPU runner) */
    SchedulerRunResult run(const CandidateVerifierFn &verifier);

    /* Convenience overload driving a CPhysicalCracker instance */
    SchedulerRunResult runPhysicalCracker(class CPhysicalCracker *cracker);

    int64_t totalCandidates() const noexcept { return m_totalCandidates; }
    int64_t testedCandidates() const noexcept { return m_testedCandidates.load(std::memory_order_relaxed); }

private:
    QString dequeueLocked();

    QString                                           m_targetName;
    std::vector<std::shared_ptr<CPasswordGenerator>>  m_generators;
    std::unordered_set<std::string>                   m_excludedUtf8;
    std::shared_ptr<CGpuKernelRunner>                 m_gpuRunner;
    ProgressCallbackFn                                m_progressCb;

    mutable std::mutex                                m_mutex;
    size_t                                            m_activeGenIdx = 0;
    int64_t                                           m_currentGenEmitted = 0;
    int64_t                                           m_currentGenLimit = 0;
    int64_t                                           m_totalCandidates = 0;
    std::atomic<int64_t>                              m_testedCandidates{0};
    std::atomic<bool>                                 m_found{false};
    std::atomic<bool>                                 m_canceled{false};
    QString                                           m_foundPassword;
    uint32_t                                          m_requestedThreads = 0;
    bool                                              m_prepared = false;
};

/* [VA: 0x14040e3e0 / 0x14040e3a0 | qunlocking.cpp] Resource lifecycle hooks */
int initQunlockingResources() noexcept;
int cleanupQunlockingResources() noexcept;
bool areQunlockingResourcesInitialized() noexcept;

} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_PASSWORD_SCHEDULER_H */
