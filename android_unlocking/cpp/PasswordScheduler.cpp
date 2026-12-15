/*
 * PasswordScheduler.cpp
 * Reconstructed C++17 implementation of `qunlocking::CPasswordScheduler`.
 *
 * Original TU: c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\PasswordScheduler.cpp
 * Carved source: android_unlocking/src/16_password_scheduler_generators_and_gpu.c
 * VA range: 0x14037f5a0..0x140384430
 */
#include "qunlocking/password_scheduler.h"
#include "qunlocking/PhysicalCracker.h"

#include <algorithm>
#include <chrono>
#include <thread>

namespace qunlocking {

namespace {

inline std::string qstrToStd(const QString &s) {
    const QByteArray u8 = s.toUtf8();
    if (u8.size() <= 0 || u8.constData() == nullptr) {
        return std::string();
    }
    return std::string(u8.constData(), static_cast<size_t>(u8.size()));
}

} // namespace

CPasswordScheduler::CPasswordScheduler()
    : m_targetName(QString::fromUtf8("Android Device")) {}

/* [VA: 0x14037f5a0 | MOBILeditForensic.exe.c:557489 | FUN_14037f5a0] */
CPasswordScheduler::~CPasswordScheduler() = default;

void CPasswordScheduler::setTargetName(const QString &targetName) {
    m_targetName = targetName;
}

void CPasswordScheduler::clearGenerators() {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_generators.clear();
    m_activeGenIdx = 0;
    m_currentGenEmitted = 0;
    m_currentGenLimit = 0;
    m_totalCandidates = 0;
    m_prepared = false;
}

void CPasswordScheduler::addGenerator(std::shared_ptr<CPasswordGenerator> generator) {
    if (!generator) return;
    std::lock_guard<std::mutex> lock(m_mutex);
    m_generators.push_back(std::move(generator));
    m_prepared = false;
}

bool CPasswordScheduler::addGeneratorsFromJson(const QJsonArray &jsonGenerators) {
    auto list = CPasswordGenerator::createFromJsonArray(jsonGenerators);
    if (list.empty()) {
        return false;
    }
    std::lock_guard<std::mutex> lock(m_mutex);
    for (auto &g : list) {
        m_generators.push_back(std::move(g));
    }
    m_prepared = false;
    return true;
}

void CPasswordScheduler::addExcludedPasswords(const std::vector<QString> &alreadyTested) {
    std::lock_guard<std::mutex> lock(m_mutex);
    for (const QString &s : alreadyTested) {
        m_excludedUtf8.insert(qstrToStd(s));
    }
}

void CPasswordScheduler::clearExcludedPasswords() {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_excludedUtf8.clear();
}

void CPasswordScheduler::cancel() noexcept {
    m_canceled.store(true, std::memory_order_release);
}

/* [VA: 0x140381040 | MOBILeditForensic.exe.c:559103 | FUN_140381040 (generator init loop)] */
bool CPasswordScheduler::prepareGenerators(QString *outError) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_totalCandidates = 0;
    m_activeGenIdx = 0;
    m_currentGenEmitted = 0;
    m_currentGenLimit = 0;
    m_testedCandidates.store(0, std::memory_order_relaxed);
    m_found.store(false, std::memory_order_relaxed);
    m_canceled.store(false, std::memory_order_relaxed);
    m_foundPassword = QString();

    bool allOk = true;
    for (const auto &gen : m_generators) {
        if (!gen) continue;
        if (!gen->init()) {
            allOk = false;
            const QString errMsg = QString::fromUtf8("Failed to init %1 for %2")
                                       .arg(gen->describeShort())
                                       .arg(m_targetName);
            qWarning() << errMsg;
            if (outError && outError->isEmpty()) {
                *outError = errMsg;
            }
        }
        m_totalCandidates += gen->count();
    }

    while (m_activeGenIdx < m_generators.size()) {
        const auto &g = m_generators[m_activeGenIdx];
        if (g && g->count() > 0) {
            m_currentGenLimit = g->count();
            m_currentGenEmitted = 0;
            break;
        }
        ++m_activeGenIdx;
    }

    m_prepared = true;
    return allOk && m_totalCandidates > 0;
}

/* [VA: 0x1403835c0 | MOBILeditForensic.exe.c:560746 | FUN_1403835c0] */
QString CPasswordScheduler::dequeueLocked() {
    while (m_activeGenIdx < m_generators.size()) {
        if (m_found.load(std::memory_order_acquire) ||
            m_canceled.load(std::memory_order_acquire)) {
            return QString();
        }
        auto &gen = m_generators[m_activeGenIdx];
        if (!gen || m_currentGenEmitted >= m_currentGenLimit) {
            ++m_activeGenIdx;
            m_currentGenEmitted = 0;
            m_currentGenLimit = (m_activeGenIdx < m_generators.size() && m_generators[m_activeGenIdx])
                                    ? m_generators[m_activeGenIdx]->count()
                                    : 0;
            continue;
        }

        ++m_currentGenEmitted;
        m_testedCandidates.fetch_add(1, std::memory_order_relaxed);
        QString cand = gen->next();
        if (cand.isEmpty()) {
            continue;
        }
        if (!m_excludedUtf8.empty() &&
            m_excludedUtf8.find(qstrToStd(cand)) != m_excludedUtf8.end()) {
            continue;
        }
        return cand;
    }
    return QString();
}

/* [VA: 0x140383560 | MOBILeditForensic.exe.c:560729 | FUN_140383560] */
QString CPasswordScheduler::nextCandidate() {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (!m_prepared) {
        /* Unlock & prepare lazily if caller invokes nextCandidate() directly */
    }
    return dequeueLocked();
}

/* [VA: 0x1403838a0 | MOBILeditForensic.exe.c:560833 | FUN_1403838a0] */
std::vector<QString> CPasswordScheduler::nextBatch(int32_t batchSize) {
    std::vector<QString> batch;
    if (batchSize <= 0) {
        return batch;
    }
    std::lock_guard<std::mutex> lock(m_mutex);
    batch.reserve(static_cast<size_t>(std::min<int32_t>(batchSize, 4096)));
    for (int32_t i = 0; i < batchSize; ++i) {
        QString cand = dequeueLocked();
        if (cand.isEmpty()) {
            break;
        }
        batch.push_back(std::move(cand));
    }
    return batch;
}

/* [VA: 0x140381040 + 0x140380b00 + 0x140383e30 | FUN_140381040] */
SchedulerRunResult CPasswordScheduler::run(const CandidateVerifierFn &verifier) {
    SchedulerRunResult result;
    if (!verifier && !m_gpuRunner) {
        result.status = SchedulerStatus::Error;
        result.message = QString::fromUtf8("Servant is required");
        qWarning() << "Servant is required";
        return result;
    }

    QString prepErr;
    prepareGenerators(&prepErr);
    result.totalCandidates = m_totalCandidates;
    if (m_totalCandidates <= 0) {
        qWarning() << "No passwords available";
        result.status = SchedulerStatus::Exhausted;
        result.message = prepErr.isEmpty()
                             ? QString::fromUtf8("Password not found for %1").arg(m_targetName)
                             : prepErr;
        return result;
    }

    const auto startTime = std::chrono::steady_clock::now();
    std::atomic<int64_t> lastProgressMs{0};

    auto maybeReportProgress = [&](const QString &sampleCandidate) {
        if (!m_progressCb) return;
        const auto nowMs = std::chrono::duration_cast<std::chrono::milliseconds>(
                               std::chrono::steady_clock::now() - startTime)
                               .count();
        int64_t prev = lastProgressMs.load(std::memory_order_relaxed);
        if (nowMs - prev >= 100 &&
            lastProgressMs.compare_exchange_weak(prev, nowMs, std::memory_order_relaxed)) {
            const int64_t tested = m_testedCandidates.load(std::memory_order_relaxed);
            SchedulerProgressInfo info;
            info.testedCount = tested;
            info.totalCount = m_totalCandidates;
            info.currentCandidate = sampleCandidate;
            if (tested > 0 && nowMs > 0 && m_totalCandidates > tested) {
                const double secPerItem = (static_cast<double>(nowMs) / 1000.0) /
                                          static_cast<double>(tested);
                info.estimatedRemainingSeconds = static_cast<int32_t>(
                    static_cast<double>(m_totalCandidates - tested) * secPerItem);
            }
            m_progressCb(info);
        }
    };

    /* 1. Optional GPU batch worker thread (FUN_140380b00) */
    std::thread gpuThread;
    std::atomic<bool> gpuError{false};
    if (m_gpuRunner) {
        if (!m_gpuRunner->hasHardwareGpu() && verifier) {
            m_gpuRunner->setCpuFallbackVerifier(verifier);
        }
        gpuThread = std::thread([&]() {
            const int32_t bsz = static_cast<int32_t>(
                std::max<uint32_t>(1u, m_gpuRunner->batchSize()));
            for (;;) {
                if (m_found.load(std::memory_order_acquire) ||
                    m_canceled.load(std::memory_order_acquire)) {
                    break;
                }
                auto batch = nextBatch(bsz);
                if (batch.empty()) {
                    break;
                }
                maybeReportProgress(batch.front());
                const GpuBatchVerifyResult gpuRes = m_gpuRunner->verifyBatch(batch);
                if (gpuRes.status == 0) {
                    std::lock_guard<std::mutex> lock(m_mutex);
                    if (!m_found.exchange(true, std::memory_order_acq_rel)) {
                        m_foundPassword = gpuRes.matchedPassword;
                    }
                    break;
                }
                if (gpuRes.status == 3) {
                    gpuError.store(true, std::memory_order_release);
                    break;
                }
            }
        });
    }

    /* 2. Multi-threaded CPU worker pool (FUN_1403808f0 / FUN_140382b10) */
    uint32_t workerCount = m_requestedThreads;
    if (workerCount == 0) {
        const unsigned hw = std::thread::hardware_concurrency();
        workerCount = (hw > 0) ? std::min<uint32_t>(hw, 8u) : 2u;
    }
    /* When GPU runner is handling batches via CPU fallback, avoid redundant contention */
    if (m_gpuRunner && !m_gpuRunner->hasHardwareGpu()) {
        workerCount = (verifier) ? 1u : 0u;
    }
    if (!verifier) {
        workerCount = 0u;
    }

    std::vector<std::thread> cpuWorkers;
    cpuWorkers.reserve(workerCount);
    for (uint32_t t = 0; t < workerCount; ++t) {
        cpuWorkers.emplace_back([&]() {
            for (;;) {
                if (m_found.load(std::memory_order_acquire) ||
                    m_canceled.load(std::memory_order_acquire)) {
                    break;
                }
                auto batch = nextBatch(64);
                if (batch.empty()) {
                    break;
                }
                maybeReportProgress(batch.front());
                for (const QString &cand : batch) {
                    if (m_found.load(std::memory_order_acquire) ||
                        m_canceled.load(std::memory_order_acquire)) {
                        break;
                    }
                    if (verifier(cand)) {
                        std::lock_guard<std::mutex> lock(m_mutex);
                        if (!m_found.exchange(true, std::memory_order_acq_rel)) {
                            m_foundPassword = cand;
                        }
                        break;
                    }
                }
            }
        });
    }

    for (auto &th : cpuWorkers) {
        if (th.joinable()) th.join();
    }
    if (gpuThread.joinable()) {
        gpuThread.join();
    }

    result.testedCandidates = m_testedCandidates.load(std::memory_order_relaxed);
    if (m_found.load(std::memory_order_acquire)) {
        result.status = SchedulerStatus::PasswordFound;
        result.foundPassword = m_foundPassword;
        result.message = QString::fromUtf8("%1 was successfully decrypted. Password: %2")
                             .arg(m_targetName)
                             .arg(m_foundPassword);
    } else if (m_canceled.load(std::memory_order_acquire)) {
        result.status = SchedulerStatus::Canceled;
        result.message = QString::fromUtf8("Decryption of %1 was canceled").arg(m_targetName);
    } else if (gpuError.load(std::memory_order_acquire)) {
        result.status = SchedulerStatus::Error;
        result.message = QString::fromUtf8("Failed to test on GPU: %1").arg(m_targetName);
    } else {
        result.status = SchedulerStatus::Exhausted;
        result.message = QString::fromUtf8("Password not found for %1").arg(m_targetName);
    }
    return result;
}

SchedulerRunResult CPasswordScheduler::runPhysicalCracker(CPhysicalCracker *cracker) {
    if (!cracker) {
        SchedulerRunResult err;
        err.status = SchedulerStatus::Error;
        err.message = QString::fromUtf8("Servant is required");
        return err;
    }
    return run([cracker](const QString &candidate) -> bool {
        QString copy = candidate;
        return cracker->verifyCandidate(&copy, 0, 0) == 0;
    });
}

} // namespace qunlocking
