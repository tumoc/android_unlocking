/*
 * gpu_opencl_cracker.h
 * Reconstructed C++17 declarations for dynamic OpenCL 1.2 runtime loading and
 * the GPU batch candidate runner (`GpuPasswordCracker.cpp`, kernel entry
 * `"compelson_main"`, 4-buffer host/device protocol, and `FUN_1403d19c0`
 * `MsvcStdString` AES decrypt helper).
 *
 * Source evidence: android_unlocking/src/16_password_scheduler_generators_and_gpu.c
 *   - FUN_1403cdb80 : OpenCL platform/device enumeration & device info logging
 *   - FUN_1403cffc0 : per-device batch size & workgroup info query
 *   - FUN_1403d04c0 : batchSize = computeUnits * preferredGroupMultiple * 2
 *                     capped to 90% of CL_DEVICE_MAX_MEM_ALLOC_SIZE
 *   - FUN_1403d0880 : kernel name literal "compelson_main"
 *   - FUN_1403d08d0 : allocate 4 cl_mem buffers & bind kernel args 0..3
 *   - FUN_1403d0f60 : enqueue write buffers, NDRangeKernel, read 1-based match idx
 *   - FUN_1403d14d0 : pack UTF-8 candidates (4-byte aligned, max 12B avg) & dispatch
 *   - FUN_1403d19c0 : MsvcStdString AES decrypt helper around FUN_1405db000
 */
#ifndef MOBILEDIT_QUNLOCKING_GPU_OPENCL_CRACKER_H
#define MOBILEDIT_QUNLOCKING_GPU_OPENCL_CRACKER_H

#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>
#include "qunlocking/cpassword_cracker.h"
#include "qunlocking/qt_ghidra_compat.h"

namespace qunlocking {
namespace opencl {

/* Standard OpenCL 1.2 constants observed in GpuPasswordCracker.cpp */
constexpr uint32_t kClDeviceTypeGpu                    = 0x04;
constexpr uint32_t kClDeviceMaxComputeUnits            = 0x1002;
constexpr uint32_t kClDeviceMaxWorkGroupSize           = 0x1004;
constexpr uint32_t kClDeviceMaxWorkItemSizes           = 0x1005;
constexpr uint32_t kClDeviceMaxMemAllocSize            = 0x1010;
constexpr uint32_t kClDeviceMaxParameterSize           = 0x1017;
constexpr uint32_t kClDeviceLocalMemSize               = 0x1023;
constexpr uint32_t kClDeviceName                       = 0x102B;
constexpr uint32_t kClDeviceVendor                     = 0x102C;
constexpr uint32_t kClDeviceVersion                    = 0x102F;

constexpr uint32_t kClMemReadWrite                     = 0x01;
constexpr uint32_t kClMemReadOnly                      = 0x04;

constexpr uint32_t kClKernelWorkGroupSize              = 0x11B0;
constexpr uint32_t kClKernelLocalMemSize               = 0x11B2;
constexpr uint32_t kClKernelPreferredWorkGroupMultiple = 0x11B3;
constexpr uint32_t kClKernelPrivateMemSize             = 0x11B4;

struct OpenClDeviceDesc {
    void       *platformId = nullptr; /* +0x00 */
    void       *deviceId = nullptr;   /* +0x08 */
    QString     name;                 /* +0x18 */
    QString     vendor;
    QString     version;
    uint64_t    maxMemAllocSize = 0;
    uint64_t    maxWorkGroupSize = 0;
    uint64_t    maxParameterSize = 0;
    uint64_t    localMemSize = 0;
    uint32_t    maxComputeUnits = 0;
    bool        busy = false;         /* +0x20 */
};

/* Dynamic `OpenCL.dll` function table — zero external OpenCL SDK dependency */
class COpenClRuntime {
public:
    static COpenClRuntime &instance();

    bool isAvailable() const noexcept { return m_available; }

    /* [VA: 0x1403cdb80] Enumerate all CL_DEVICE_TYPE_GPU devices across platforms */
    const std::vector<OpenClDeviceDesc> &enumerateGpuDevices(bool forceRefresh = false);

    /* Raw OpenCL 1.2 dynamic entry points (return CL_INVALID_OPERATION = -59 if unavailable) */
    int32_t getPlatformIDs(uint32_t numEntries, void **platforms, uint32_t *numPlatforms) const;
    int32_t getDeviceIDs(void *platform, uint64_t deviceType, uint32_t numEntries,
                         void **devices, uint32_t *numDevices) const;
    int32_t getDeviceInfo(void *device, uint32_t paramName, size_t paramValueSize,
                          void *paramValue, size_t *paramValueSizeRet) const;
    void   *createContext(const intptr_t *properties, uint32_t numDevices, const void *const *devices,
                          void *pfnNotify, void *userData, int32_t *errcodeRet) const;
    int32_t releaseContext(void *context) const;
    void   *createCommandQueue(void *context, void *device, uint64_t properties,
                               int32_t *errcodeRet) const;
    int32_t releaseCommandQueue(void *commandQueue) const;
    void   *createProgramWithSource(void *context, uint32_t count, const char **strings,
                                    const size_t *lengths, int32_t *errcodeRet) const;
    int32_t buildProgram(void *program, uint32_t numDevices, const void *const *deviceList,
                         const char *options, void *pfnNotify, void *userData) const;
    int32_t getProgramBuildInfo(void *program, void *device, uint32_t paramName,
                                size_t paramValueSize, void *paramValue,
                                size_t *paramValueSizeRet) const;
    int32_t releaseProgram(void *program) const;
    void   *createKernel(void *program, const char *kernelName, int32_t *errcodeRet) const;
    int32_t releaseKernel(void *kernel) const;
    int32_t getKernelWorkGroupInfo(void *kernel, void *device, uint32_t paramName,
                                   size_t paramValueSize, void *paramValue,
                                   size_t *paramValueSizeRet) const;
    void   *createBuffer(void *context, uint64_t flags, size_t size, void *hostPtr,
                         int32_t *errcodeRet) const;
    int32_t releaseMemObject(void *memobj) const;
    int32_t setKernelArg(void *kernel, uint32_t argIndex, size_t argSize,
                         const void *argValue) const;
    int32_t enqueueWriteBuffer(void *commandQueue, void *buffer, int32_t blockingWrite,
                               size_t offset, size_t size, const void *ptr,
                               uint32_t numEvents, const void *const *waitList,
                               void **event) const;
    int32_t enqueueReadBuffer(void *commandQueue, void *buffer, int32_t blockingRead,
                              size_t offset, size_t size, void *ptr,
                              uint32_t numEvents, const void *const *waitList,
                              void **event) const;
    int32_t enqueueNDRangeKernel(void *commandQueue, void *kernel, uint32_t workDim,
                                 const size_t *globalWorkOffset, const size_t *globalWorkSize,
                                 const size_t *localWorkSize, uint32_t numEvents,
                                 const void *const *waitList, void **event) const;

private:
    COpenClRuntime();
    ~COpenClRuntime();

    void                           *m_module = nullptr;
    bool                            m_available = false;
    bool                            m_enumerated = false;
    std::vector<OpenClDeviceDesc>   m_devices;

    struct FnTable;
    std::unique_ptr<FnTable>        m_fn;
};

} // namespace opencl

/* ============================================================================
 * GpuBatchVerifyResult — status codes matching FUN_1403d0f60 / FUN_140380b00:
 *   0 = MatchFound (matchedPassword populated)
 *   1 = NoMatchInBatch
 *   2 = Aborted / Canceled
 *   3 = GpuExecutionError ("Failed to test on GPU: %1")
 * ============================================================================ */
struct GpuBatchVerifyResult {
    int32_t status = 1;
    QString matchedPassword;
};

/* ============================================================================
 * CGpuKernelRunner — OpenCL 4-buffer `"compelson_main"` batch engine with
 * deterministic CPU fallback when OpenCL.dll or no GPU device is present.
 *
 * Reconstructs GpuPasswordCracker.cpp (VA 0x1403cec70..0x1403d19b0):
 *   Buffer 0 (arg 0): CL_MEM_READ_ONLY,  batchSize * 12 bytes (4B-aligned UTF-8)
 *   Buffer 1 (arg 1): CL_MEM_READ_ONLY,  batchSize * 4  bytes (uint32_t offsets)
 *   Buffer 2 (arg 2): CL_MEM_READ_ONLY,  batchSize * 4  bytes (uint32_t lengths)
 *   Buffer 3 (arg 3): CL_MEM_READ_WRITE, 4 bytes              (uint32_t 1-based hit index)
 * ============================================================================ */
class CGpuKernelRunner {
public:
    using CpuFallbackFn = std::function<bool(const QString &)>;

    CGpuKernelRunner();
    ~CGpuKernelRunner();

    /* [VA: 0x1403d0880 | FUN_1403d0880] Default kernel entry point: "compelson_main" */
    static const char *defaultKernelEntryName() noexcept { return "compelson_main"; }

    /* [VA: 0x1403d04c0 | FUN_1403d04c0] Compute optimal batch size with 90% VRAM cap */
    static uint32_t computeOptimalBatchSize(uint32_t computeUnits,
                                            uint32_t preferredGroupMultiple,
                                            uint64_t maxMemAllocBytes,
                                            uint64_t bytesPerCandidate = 20);

    /* Compile OpenCL C sources for `deviceIndex` and allocate the 4 standard buffers */
    bool initOpenClDevice(int32_t deviceIndex,
                          const std::vector<std::string> &kernelSources,
                          const char *kernelName = defaultKernelEntryName(),
                          uint64_t bytesPerCandidate = 20);

    /* Configure deterministic CPU fallback verifier (used when no GPU is active) */
    void setCpuFallbackVerifier(CpuFallbackFn fn, uint32_t fallbackBatchSize = 1024);

    bool hasHardwareGpu() const noexcept { return m_gpuReady; }
    uint32_t batchSize() const noexcept { return m_batchSize; }
    uint32_t preferredGroupMultiple() const noexcept { return m_preferredGroupMultiple; }
    void *clContext() const noexcept { return m_context; }
    void *clKernel() const noexcept { return m_kernel; }
    void *clQueue() const noexcept { return m_queue; }

    /* [VA: 0x1403d14d0 + FUN_1403d0f60] Pack candidates (4-byte aligned) and verify batch */
    GpuBatchVerifyResult verifyBatch(const std::vector<QString> &candidates);

    /* Pack candidate strings into the exact 4-byte-aligned layout of FUN_1403d14d0 */
    static void packAlignedBatch(const std::vector<QString> &candidates,
                                 size_t startIdx,
                                 uint32_t maxBatchItems,
                                 uint32_t preferredMultiple,
                                 QByteArray &outPackedUtf8,
                                 std::vector<uint32_t> &outOffsets,
                                 std::vector<uint32_t> &outLengths,
                                 size_t &outConsumed);

private:
    void releaseGpuResources() noexcept;

    int32_t       m_deviceIndex = -1;
    void         *m_deviceId = nullptr;
    void         *m_context = nullptr;
    void         *m_program = nullptr;
    void         *m_kernel = nullptr;
    void         *m_queue = nullptr;
    void         *m_bufPasswords = nullptr; /* arg 0: batchSize * 12 */
    void         *m_bufOffsets = nullptr;   /* arg 1: batchSize * 4 */
    void         *m_bufLengths = nullptr;   /* arg 2: batchSize * 4 */
    void         *m_bufResultIdx = nullptr; /* arg 3: 4 bytes (1-based index) */
    uint32_t      m_batchSize = 1024;
    uint32_t      m_preferredGroupMultiple = 32;
    bool          m_gpuReady = false;
    CpuFallbackFn m_cpuFallback;
};

} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_GPU_OPENCL_CRACKER_H */
