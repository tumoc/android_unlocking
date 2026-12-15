/*
 * GpuPasswordCracker.cpp
 * Reconstructed C++17 implementation of the OpenCL GPU batch candidate runner
 * (`CGpuKernelRunner`, kernel entry `"compelson_main"`, 4-buffer host/device
 * protocol, 4-byte aligned candidate packing) and `qunlocking::FUN_1403d19c0`
 * (`MsvcStdString` AES decrypt wrapper around `FUN_1405db000`, invoked by
 * `CAndroidBackupCracker`).
 *
 * Original TU: c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\GpuPasswordCracker.cpp
 * Carved source: android_unlocking/src/16_password_scheduler_generators_and_gpu.c
 * VA range: 0x1403cdb80..0x1403d1f20
 */
#include "qunlocking/gpu_opencl_cracker.h"
#include "qunlocking/android_backup_cracker.h"
#include "runtime/msvc_string_abi.h"

#include <algorithm>
#include <cstring>

extern "C" uint64_t c_FUN_1405db000(int mode, const void *inBuf, uint64_t inLen,
                                    const void *keyData, uint64_t keyLen,
                                    void *outBuf, uint64_t outMaxLen,
                                    const void *ivData, int paddingFlag);

namespace qunlocking {

/* ============================================================================
 * [VA: 0x1403d19c0 | MOBILeditForensic.exe.c:619525 | FUN_1403d19c0]
 * MsvcStdString AES decrypt wrapper around qutils::AES (FUN_1405db000).
 * Signature matches android_backup_cracker.h line 140:
 *   void qunlocking::FUN_1403d19c0(void *out, int flags, const void *blob,
 *                                  const void *key, const void *iv, int reserved)
 * ============================================================================ */
namespace {
struct RawSpanView {
    const void *data;
    uint64_t    size;
};
} // namespace

void FUN_1403d19c0(void *out, int flags, const void *blob, const void *key,
                   const void *iv, int reserved) {
    auto *dst = static_cast<MsvcStdString *>(out);
    if (!dst) {
        return;
    }
    qunlocking_abi::msvcStrInitEmpty(dst);
    const auto *blobSpan = static_cast<const RawSpanView *>(blob);
    const auto *keySpan = static_cast<const RawSpanView *>(key);
    const auto *ivSpan = static_cast<const RawSpanView *>(iv);
    if (!blobSpan || !keySpan || !blobSpan->data || !keySpan->data || blobSpan->size == 0) {
        return;
    }

    const uint8_t padByte = static_cast<uint8_t>(reserved & 0xFF);
    const size_t allocSize = static_cast<size_t>(padByte) * 16u +
                             static_cast<size_t>(blobSpan->size);
    std::vector<uint8_t> work(allocSize > 0 ? allocSize : 16u, 0u);
    const uint64_t written = c_FUN_1405db000(
        flags,
        blobSpan->data,
        blobSpan->size,
        keySpan->data,
        keySpan->size,
        work.data(),
        static_cast<uint64_t>(work.size()),
        (ivSpan && ivSpan->data) ? ivSpan->data : nullptr,
        static_cast<int>(padByte));
    qunlocking_abi::msvcStrConstruct(dst, work.data(), static_cast<size_t>(written));
}

/* ============================================================================
 * [VA: 0x1403d1c30 | MOBILeditForensic.exe.c:619666 | FUN_1403d1c30]
 * Complete destructor body of `qunlocking::CAndroidBackupCracker` (carved in
 * Module 16 immediately preceding `FUN_1403d1f50` in Module 11).
 * ============================================================================ */
void FUN_1403d1c30(void *selfRaw) {
    auto *self = static_cast<CAndroidBackupCracker *>(selfRaw);
    if (!self) return;

    qunlocking_abi::msvcStrTidy(&self->m_blob);

    if (self->m_ivSpanBegin) {
        const size_t cap = static_cast<size_t>(self->m_ivSpanCap - self->m_ivSpanBegin);
        qunlocking_abi::msvcFreeBytes(self->m_ivSpanBegin, cap);
        self->m_ivSpanBegin = self->m_ivSpanEnd = self->m_ivSpanCap = nullptr;
    }
    if (self->m_saltSpanBegin) {
        const size_t cap = static_cast<size_t>(self->m_saltSpanCap - self->m_saltSpanBegin);
        qunlocking_abi::msvcFreeBytes(self->m_saltSpanBegin, cap);
        self->m_saltSpanBegin = self->m_saltSpanEnd = self->m_saltSpanCap = nullptr;
    }
    if (self->m_passwordSpanBegin) {
        const size_t cap = static_cast<size_t>(self->m_passwordSpanCap - self->m_passwordSpanBegin);
        qunlocking_abi::msvcFreeBytes(self->m_passwordSpanBegin, cap);
        self->m_passwordSpanBegin = self->m_passwordSpanEnd = self->m_passwordSpanCap = nullptr;
    }

    if (self->m_backupReaderCtrl) {
        releaseSharedRef(self->m_backupReaderCtrl);
        self->m_backupReaderCtrl = nullptr;
    }
    if (self->m_gpuCtxMapData) {
        int *refPtr = static_cast<int *>(self->m_gpuCtxMapData);
        if (*refPtr == 0 || (*refPtr != -1 && (--(*refPtr)) == 0)) {
            freeGpuContextMap(static_cast<QMapDataBase *>(self->m_gpuCtxMapData));
        }
        self->m_gpuCtxMapData = shared_null_exref;
    }
}

CAndroidBackupCracker::~CAndroidBackupCracker() {
    FUN_1403d1c30(this);
}

/* ============================================================================
 * CGpuKernelRunner (VA 0x1403cec70..0x1403d19b0)
 * ============================================================================ */

CGpuKernelRunner::CGpuKernelRunner() = default;

CGpuKernelRunner::~CGpuKernelRunner() {
    releaseGpuResources();
}

void CGpuKernelRunner::releaseGpuResources() noexcept {
    auto &cl = opencl::COpenClRuntime::instance();
    if (m_bufPasswords) { cl.releaseMemObject(m_bufPasswords); m_bufPasswords = nullptr; }
    if (m_bufOffsets)   { cl.releaseMemObject(m_bufOffsets);   m_bufOffsets = nullptr; }
    if (m_bufLengths)   { cl.releaseMemObject(m_bufLengths);   m_bufLengths = nullptr; }
    if (m_bufResultIdx) { cl.releaseMemObject(m_bufResultIdx); m_bufResultIdx = nullptr; }
    if (m_queue)        { cl.releaseCommandQueue(m_queue);     m_queue = nullptr; }
    if (m_kernel)       { cl.releaseKernel(m_kernel);          m_kernel = nullptr; }
    if (m_program)      { cl.releaseProgram(m_program);        m_program = nullptr; }
    if (m_context)      { cl.releaseContext(m_context);        m_context = nullptr; }
    m_gpuReady = false;
}

/* [VA: 0x1403d04c0 | MOBILeditForensic.exe.c:618661 | FUN_1403d04c0]
 * Exact batch-size formula:
 *   batchSize = computeUnits * preferredGroupMultiple * 2
 *   if (batchSize * bytesPerCandidate > maxMemAllocBytes * 0.9):
 *       batchSize = (((maxMemAllocBytes / 10) * 9) / bytesPerCandidate / preferredGroupMultiple)
 *                   * preferredGroupMultiple */
uint32_t CGpuKernelRunner::computeOptimalBatchSize(uint32_t computeUnits,
                                                   uint32_t preferredGroupMultiple,
                                                   uint64_t maxMemAllocBytes,
                                                   uint64_t bytesPerCandidate) {
    if (computeUnits == 0 || preferredGroupMultiple == 0) {
        return 0;
    }
    uint64_t batch = static_cast<uint64_t>(computeUnits) *
                     static_cast<uint64_t>(preferredGroupMultiple) * 2ULL;
    if (bytesPerCandidate > 0 && maxMemAllocBytes > 0) {
        if (static_cast<double>(maxMemAllocBytes) * 0.9 <
            static_cast<double>(batch * bytesPerCandidate)) {
            const uint64_t budget = (maxMemAllocBytes / 10ULL) * 9ULL;
            const uint64_t groups = (budget / bytesPerCandidate) /
                                    static_cast<uint64_t>(preferredGroupMultiple);
            batch = groups * static_cast<uint64_t>(preferredGroupMultiple);
        }
    }
    return static_cast<uint32_t>(batch);
}

/* [VA: 0x1403cec70 + 0x1403cffc0 + 0x1403d08d0] */
bool CGpuKernelRunner::initOpenClDevice(int32_t deviceIndex,
                                        const std::vector<std::string> &kernelSources,
                                        const char *kernelName,
                                        uint64_t bytesPerCandidate) {
    releaseGpuResources();
    auto &cl = opencl::COpenClRuntime::instance();
    const auto &devices = cl.enumerateGpuDevices();
    if (deviceIndex < 0 || static_cast<size_t>(deviceIndex) >= devices.size()) {
        qWarning() << "No GPU device found";
        return false;
    }
    if (kernelSources.empty()) {
        qWarning() << "Cannot read gpu source: empty";
        return false;
    }

    const auto &dev = devices[static_cast<size_t>(deviceIndex)];
    m_deviceIndex = deviceIndex;
    m_deviceId = dev.deviceId;

    int32_t err = 0;
    const void *devList[1] = {m_deviceId};
    m_context = cl.createContext(nullptr, 1, devList, nullptr, nullptr, &err);
    if (!m_context || err != 0) {
        qWarning() << "openCL fail: " << err;
        releaseGpuResources();
        return false;
    }

    std::vector<const char *> ptrs;
    std::vector<size_t> lens;
    ptrs.reserve(kernelSources.size());
    lens.reserve(kernelSources.size());
    for (const std::string &src : kernelSources) {
        ptrs.push_back(src.data());
        lens.push_back(src.size());
    }

    m_program = cl.createProgramWithSource(
        m_context, static_cast<uint32_t>(ptrs.size()), ptrs.data(), lens.data(), &err);
    if (!m_program || err != 0) {
        qWarning() << "openCL fail: " << err;
        releaseGpuResources();
        return false;
    }

    const int32_t buildStatus = cl.buildProgram(m_program, 1, devList, nullptr, nullptr, nullptr);
    if (buildStatus != 0) {
        qDebug() << "Build error status: " << buildStatus;
        size_t logSz = 0;
        cl.getProgramBuildInfo(m_program, m_deviceId, 0x1183 /* CL_PROGRAM_BUILD_LOG */, 0, nullptr, &logSz);
        if (logSz > 1) {
            std::string logBuf(logSz, '\0');
            cl.getProgramBuildInfo(m_program, m_deviceId, 0x1183, logSz, &logBuf[0], nullptr);
            qDebug() << "Build error: " << logBuf.c_str();
        }
        releaseGpuResources();
        return false;
    }

    const char *entry = (kernelName && kernelName[0] != '\0')
                            ? kernelName
                            : defaultKernelEntryName();
    m_kernel = cl.createKernel(m_program, entry, &err);
    if (!m_kernel || err != 0) {
        qWarning() << "openCL fail: " << err;
        releaseGpuResources();
        return false;
    }

    size_t prefMultiple = 32;
    cl.getKernelWorkGroupInfo(m_kernel, m_deviceId,
                              opencl::kClKernelPreferredWorkGroupMultiple,
                              sizeof(prefMultiple), &prefMultiple, nullptr);
    m_preferredGroupMultiple = (prefMultiple > 0) ? static_cast<uint32_t>(prefMultiple) : 32u;
    m_batchSize = computeOptimalBatchSize(
        dev.maxComputeUnits > 0 ? dev.maxComputeUnits : 1u,
        m_preferredGroupMultiple,
        dev.maxMemAllocSize,
        bytesPerCandidate);
    if (m_batchSize == 0) {
        m_batchSize = m_preferredGroupMultiple * 2u;
    }

    /* [VA: 0x1403d08d0 | FUN_1403d08d0] Create queue + 4 cl_mem buffers and bind args 0..3 */
    m_queue = cl.createCommandQueue(m_context, m_deviceId, 0, &err);
    if (!m_queue || err != 0) {
        qWarning() << "Failed to prepare buffers for gpu(" << deviceIndex << ")";
        releaseGpuResources();
        return false;
    }

    m_bufPasswords = cl.createBuffer(m_context, opencl::kClMemReadOnly,
                                     static_cast<size_t>(m_batchSize) * 12u, nullptr, &err);
    m_bufOffsets = cl.createBuffer(m_context, opencl::kClMemReadOnly,
                                   static_cast<size_t>(m_batchSize) * 4u, nullptr, &err);
    m_bufLengths = cl.createBuffer(m_context, opencl::kClMemReadOnly,
                                   static_cast<size_t>(m_batchSize) * 4u, nullptr, &err);
    m_bufResultIdx = cl.createBuffer(m_context, opencl::kClMemReadWrite, 4u, nullptr, &err);
    if (!m_bufPasswords || !m_bufOffsets || !m_bufLengths || !m_bufResultIdx) {
        qWarning() << "Failed to prepare buffers for gpu(" << deviceIndex << ")";
        releaseGpuResources();
        return false;
    }

    int32_t rc = cl.setKernelArg(m_kernel, 0, sizeof(void *), &m_bufPasswords);
    if (rc == 0) rc = cl.setKernelArg(m_kernel, 1, sizeof(void *), &m_bufOffsets);
    if (rc == 0) rc = cl.setKernelArg(m_kernel, 2, sizeof(void *), &m_bufLengths);
    if (rc == 0) rc = cl.setKernelArg(m_kernel, 3, sizeof(void *), &m_bufResultIdx);
    const uint32_t zeroHit = 0;
    if (rc == 0) rc = cl.enqueueWriteBuffer(m_queue, m_bufResultIdx, 1, 0, 4, &zeroHit, 0, nullptr, nullptr);
    if (rc != 0) {
        qWarning() << "openCL fail: " << rc;
        releaseGpuResources();
        return false;
    }

    qDebug() << "GPU batch size (" << deviceIndex << "): " << m_batchSize;
    qDebug() << "GPU preferred group size (" << deviceIndex << "): " << m_preferredGroupMultiple;
    m_gpuReady = true;
    return true;
}

void CGpuKernelRunner::setCpuFallbackVerifier(CpuFallbackFn fn, uint32_t fallbackBatchSize) {
    m_cpuFallback = std::move(fn);
    if (!m_gpuReady && fallbackBatchSize > 0) {
        m_batchSize = fallbackBatchSize;
    }
}

/* [VA: 0x1403d14d0 | MOBILeditForensic.exe.c:619337 | FUN_1403d14d0]
 * Packs UTF-8 candidates into a contiguous 4-byte-aligned byte buffer capped at
 * `maxBatchItems * 12` bytes, plus parallel uint32 offset & length arrays,
 * padding the tail to a multiple of `preferredMultiple` when space permits. */
void CGpuKernelRunner::packAlignedBatch(const std::vector<QString> &candidates,
                                        size_t startIdx,
                                        uint32_t maxBatchItems,
                                        uint32_t preferredMultiple,
                                        QByteArray &outPackedUtf8,
                                        std::vector<uint32_t> &outOffsets,
                                        std::vector<uint32_t> &outLengths,
                                        size_t &outConsumed) {
    outPackedUtf8.clear();
    outOffsets.clear();
    outLengths.clear();
    outConsumed = 0;

    if (maxBatchItems == 0 || startIdx >= candidates.size()) {
        return;
    }
    const int32_t maxByteBudget = static_cast<int32_t>(maxBatchItems * 12u);

    for (size_t i = startIdx; i < candidates.size(); ++i) {
        if (outOffsets.size() >= maxBatchItems) {
            break;
        }
        const QByteArray u8 = candidates[i].toUtf8();
        const int32_t len = u8.size();
        const int32_t alignedAdd = ((len + 3) / 4) * 4;
        if (!outOffsets.empty() && (outPackedUtf8.size() + len + 4 > maxByteBudget)) {
            break;
        }
        const uint32_t offset = static_cast<uint32_t>(outPackedUtf8.size());
        outOffsets.push_back(offset);
        outLengths.push_back(static_cast<uint32_t>(len));
        if (len > 0) {
            outPackedUtf8.append(u8);
        }
        const int32_t padBytes = alignedAdd - len;
        for (int32_t p = 0; p < padBytes; ++p) {
            outPackedUtf8.append('\0');
        }
        ++outConsumed;
    }

    /* Pad item count to a multiple of preferredMultiple using 4 zero bytes */
    if (preferredMultiple > 1 && !outOffsets.empty()) {
        const size_t rem = outOffsets.size() % static_cast<size_t>(preferredMultiple);
        if (rem != 0) {
            const size_t padCount = static_cast<size_t>(preferredMultiple) - rem;
            if (outOffsets.size() + padCount <= maxBatchItems &&
                outPackedUtf8.size() + 4 <= maxByteBudget) {
                const uint32_t dummyOffset = static_cast<uint32_t>(outPackedUtf8.size());
                for (size_t p = 0; p < padCount; ++p) {
                    outOffsets.push_back(dummyOffset);
                    outLengths.push_back(4u);
                }
                for (int b = 0; b < 4; ++b) {
                    outPackedUtf8.append('\0');
                }
            }
        }
    }
}

/* [VA: 0x1403d0f60 + 0x1403d14d0 | FUN_1403d0f60 / FUN_1403d14d0] */
GpuBatchVerifyResult CGpuKernelRunner::verifyBatch(const std::vector<QString> &candidates) {
    GpuBatchVerifyResult res;
    res.status = 1; /* NoMatchInBatch */
    if (candidates.empty()) {
        return res;
    }

    /* Hardware OpenCL path when initialized */
    if (m_gpuReady) {
        auto &cl = opencl::COpenClRuntime::instance();
        size_t cursor = 0;
        QByteArray packed;
        std::vector<uint32_t> offsets;
        std::vector<uint32_t> lengths;

        while (cursor < candidates.size()) {
            size_t consumed = 0;
            packAlignedBatch(candidates, cursor, m_batchSize, m_preferredGroupMultiple,
                             packed, offsets, lengths, consumed);
            if (consumed == 0 || offsets.empty()) {
                break;
            }

            const uint32_t zeroHit = 0;
            int32_t rc = cl.enqueueWriteBuffer(m_queue, m_bufResultIdx, 1, 0, 4,
                                               &zeroHit, 0, nullptr, nullptr);
            if (rc == 0 && packed.size() > 0) {
                rc = cl.enqueueWriteBuffer(m_queue, m_bufPasswords, 1, 0,
                                           static_cast<size_t>(packed.size()),
                                           packed.constData(), 0, nullptr, nullptr);
            }
            if (rc == 0) {
                rc = cl.enqueueWriteBuffer(m_queue, m_bufOffsets, 1, 0,
                                           offsets.size() * sizeof(uint32_t),
                                           offsets.data(), 0, nullptr, nullptr);
            }
            if (rc == 0) {
                rc = cl.enqueueWriteBuffer(m_queue, m_bufLengths, 1, 0,
                                           lengths.size() * sizeof(uint32_t),
                                           lengths.data(), 0, nullptr, nullptr);
            }
            if (rc != 0) {
                qWarning() << "openCL fail (" << m_deviceIndex << "): " << rc;
                res.status = 3;
                return res;
            }

            const size_t globalWork[3] = {offsets.size(), 1u, 1u};
            const size_t localGroup =
                (m_preferredGroupMultiple > 0 && (offsets.size() % m_preferredGroupMultiple == 0))
                    ? static_cast<size_t>(m_preferredGroupMultiple)
                    : 1u;
            const size_t localWork[3] = {localGroup, 1u, 1u};
            const size_t globalOff[3] = {0u, 0u, 0u};

            rc = cl.enqueueNDRangeKernel(m_queue, m_kernel, 1, globalOff, globalWork,
                                         localWork, 0, nullptr, nullptr);
            if (rc != 0) {
                qWarning() << "openCL fail (" << m_deviceIndex << "): " << rc;
                res.status = 3;
                return res;
            }

            uint32_t hitIdx1Based = 0;
            rc = cl.enqueueReadBuffer(m_queue, m_bufResultIdx, 1, 0, 4,
                                      &hitIdx1Based, 0, nullptr, nullptr);
            if (rc != 0) {
                qWarning() << "openCL fail (" << m_deviceIndex << "): " << rc;
                res.status = 3;
                return res;
            }

            if (hitIdx1Based != 0 && hitIdx1Based <= offsets.size()) {
                const uint32_t hit0 = hitIdx1Based - 1u;
                if (hit0 < consumed) {
                    res.status = 0;
                    res.matchedPassword = candidates[cursor + hit0];
                    return res;
                }
                const QByteArray slice = packed.mid(static_cast<int>(offsets[hit0]),
                                                    static_cast<int>(lengths[hit0]));
                res.status = 0;
                res.matchedPassword = QString::fromUtf8(slice);
                return res;
            }
            cursor += consumed;
        }
        return res;
    }

    /* Deterministic CPU fallback verifier (also exercises 4-byte aligned batch packing) */
    if (m_cpuFallback) {
        size_t cursor = 0;
        QByteArray packed;
        std::vector<uint32_t> offsets;
        std::vector<uint32_t> lengths;
        while (cursor < candidates.size()) {
            size_t consumed = 0;
            packAlignedBatch(candidates, cursor, std::max<uint32_t>(m_batchSize, 16u),
                             m_preferredGroupMultiple, packed, offsets, lengths, consumed);
            if (consumed == 0) {
                break;
            }
            for (size_t i = 0; i < consumed; ++i) {
                const QByteArray slice = packed.mid(static_cast<int>(offsets[i]),
                                                    static_cast<int>(lengths[i]));
                const QString reconstructed = QString::fromUtf8(slice);
                if (m_cpuFallback(reconstructed)) {
                    res.status = 0;
                    res.matchedPassword = reconstructed;
                    return res;
                }
            }
            cursor += consumed;
        }
        return res;
    }

    res.status = 3;
    return res;
}

} // namespace qunlocking
