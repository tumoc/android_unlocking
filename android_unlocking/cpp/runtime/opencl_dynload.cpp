/*
 * opencl_dynload.cpp
 * Zero-SDK dynamic Win32 loader (`LoadLibraryW(L"OpenCL.dll")`) for OpenCL 1.2
 * entry points used by `GpuPasswordCracker.cpp` (`VA 0x1403cdb80..0x1403d14d0`).
 *
 * When `OpenCL.dll` is absent or reports 0 GPU platforms/devices, all calls
 * degrade cleanly and `CGpuKernelRunner` / `CPasswordScheduler` automatically
 * execute on the multi-threaded CPU verification engine.
 */
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include "qunlocking/gpu_opencl_cracker.h"

#include <cstring>
#include <mutex>

namespace qunlocking {
namespace opencl {

namespace {
constexpr int32_t kClSuccess          = 0;
constexpr int32_t kClInvalidOperation = -59;
} // namespace

struct COpenClRuntime::FnTable {
    using PFN_clGetPlatformIDs = int32_t(WINAPI *)(uint32_t, void **, uint32_t *);
    using PFN_clGetDeviceIDs = int32_t(WINAPI *)(void *, uint64_t, uint32_t, void **, uint32_t *);
    using PFN_clGetDeviceInfo = int32_t(WINAPI *)(void *, uint32_t, size_t, void *, size_t *);
    using PFN_clCreateContext = void *(WINAPI *)(const intptr_t *, uint32_t, const void *const *,
                                                 void *, void *, int32_t *);
    using PFN_clReleaseContext = int32_t(WINAPI *)(void *);
    using PFN_clCreateCommandQueue = void *(WINAPI *)(void *, void *, uint64_t, int32_t *);
    using PFN_clReleaseCommandQueue = int32_t(WINAPI *)(void *);
    using PFN_clCreateProgramWithSource = void *(WINAPI *)(void *, uint32_t, const char **,
                                                           const size_t *, int32_t *);
    using PFN_clBuildProgram = int32_t(WINAPI *)(void *, uint32_t, const void *const *,
                                                 const char *, void *, void *);
    using PFN_clGetProgramBuildInfo = int32_t(WINAPI *)(void *, void *, uint32_t,
                                                        size_t, void *, size_t *);
    using PFN_clReleaseProgram = int32_t(WINAPI *)(void *);
    using PFN_clCreateKernel = void *(WINAPI *)(void *, const char *, int32_t *);
    using PFN_clReleaseKernel = int32_t(WINAPI *)(void *);
    using PFN_clGetKernelWorkGroupInfo = int32_t(WINAPI *)(void *, void *, uint32_t,
                                                           size_t, void *, size_t *);
    using PFN_clCreateBuffer = void *(WINAPI *)(void *, uint64_t, size_t, void *, int32_t *);
    using PFN_clReleaseMemObject = int32_t(WINAPI *)(void *);
    using PFN_clSetKernelArg = int32_t(WINAPI *)(void *, uint32_t, size_t, const void *);
    using PFN_clEnqueueWriteBuffer = int32_t(WINAPI *)(void *, void *, int32_t, size_t, size_t,
                                                       const void *, uint32_t, const void *const *,
                                                       void **);
    using PFN_clEnqueueReadBuffer = int32_t(WINAPI *)(void *, void *, int32_t, size_t, size_t,
                                                      void *, uint32_t, const void *const *,
                                                      void **);
    using PFN_clEnqueueNDRangeKernel = int32_t(WINAPI *)(void *, void *, uint32_t,
                                                         const size_t *, const size_t *,
                                                         const size_t *, uint32_t,
                                                         const void *const *, void **);

    PFN_clGetPlatformIDs           pGetPlatformIDs = nullptr;
    PFN_clGetDeviceIDs             pGetDeviceIDs = nullptr;
    PFN_clGetDeviceInfo            pGetDeviceInfo = nullptr;
    PFN_clCreateContext            pCreateContext = nullptr;
    PFN_clReleaseContext           pReleaseContext = nullptr;
    PFN_clCreateCommandQueue       pCreateCommandQueue = nullptr;
    PFN_clReleaseCommandQueue      pReleaseCommandQueue = nullptr;
    PFN_clCreateProgramWithSource  pCreateProgramWithSource = nullptr;
    PFN_clBuildProgram             pBuildProgram = nullptr;
    PFN_clGetProgramBuildInfo      pGetProgramBuildInfo = nullptr;
    PFN_clReleaseProgram           pReleaseProgram = nullptr;
    PFN_clCreateKernel             pCreateKernel = nullptr;
    PFN_clReleaseKernel            pReleaseKernel = nullptr;
    PFN_clGetKernelWorkGroupInfo   pGetKernelWorkGroupInfo = nullptr;
    PFN_clCreateBuffer             pCreateBuffer = nullptr;
    PFN_clReleaseMemObject         pReleaseMemObject = nullptr;
    PFN_clSetKernelArg             pSetKernelArg = nullptr;
    PFN_clEnqueueWriteBuffer       pEnqueueWriteBuffer = nullptr;
    PFN_clEnqueueReadBuffer        pEnqueueReadBuffer = nullptr;
    PFN_clEnqueueNDRangeKernel     pEnqueueNDRangeKernel = nullptr;
};

COpenClRuntime &COpenClRuntime::instance() {
    static COpenClRuntime s_inst;
    return s_inst;
}

COpenClRuntime::COpenClRuntime() : m_fn(std::make_unique<FnTable>()) {
    HMODULE mod = ::LoadLibraryW(L"OpenCL.dll");
    if (!mod) {
        return;
    }
    m_module = static_cast<void *>(mod);

    auto loadSym = [mod](const char *name) -> FARPROC {
        return ::GetProcAddress(mod, name);
    };

    m_fn->pGetPlatformIDs = reinterpret_cast<FnTable::PFN_clGetPlatformIDs>(loadSym("clGetPlatformIDs"));
    m_fn->pGetDeviceIDs = reinterpret_cast<FnTable::PFN_clGetDeviceIDs>(loadSym("clGetDeviceIDs"));
    m_fn->pGetDeviceInfo = reinterpret_cast<FnTable::PFN_clGetDeviceInfo>(loadSym("clGetDeviceInfo"));
    m_fn->pCreateContext = reinterpret_cast<FnTable::PFN_clCreateContext>(loadSym("clCreateContext"));
    m_fn->pReleaseContext = reinterpret_cast<FnTable::PFN_clReleaseContext>(loadSym("clReleaseContext"));
    m_fn->pCreateCommandQueue = reinterpret_cast<FnTable::PFN_clCreateCommandQueue>(loadSym("clCreateCommandQueue"));
    m_fn->pReleaseCommandQueue = reinterpret_cast<FnTable::PFN_clReleaseCommandQueue>(loadSym("clReleaseCommandQueue"));
    m_fn->pCreateProgramWithSource = reinterpret_cast<FnTable::PFN_clCreateProgramWithSource>(loadSym("clCreateProgramWithSource"));
    m_fn->pBuildProgram = reinterpret_cast<FnTable::PFN_clBuildProgram>(loadSym("clBuildProgram"));
    m_fn->pGetProgramBuildInfo = reinterpret_cast<FnTable::PFN_clGetProgramBuildInfo>(loadSym("clGetProgramBuildInfo"));
    m_fn->pReleaseProgram = reinterpret_cast<FnTable::PFN_clReleaseProgram>(loadSym("clReleaseProgram"));
    m_fn->pCreateKernel = reinterpret_cast<FnTable::PFN_clCreateKernel>(loadSym("clCreateKernel"));
    m_fn->pReleaseKernel = reinterpret_cast<FnTable::PFN_clReleaseKernel>(loadSym("clReleaseKernel"));
    m_fn->pGetKernelWorkGroupInfo = reinterpret_cast<FnTable::PFN_clGetKernelWorkGroupInfo>(loadSym("clGetKernelWorkGroupInfo"));
    m_fn->pCreateBuffer = reinterpret_cast<FnTable::PFN_clCreateBuffer>(loadSym("clCreateBuffer"));
    m_fn->pReleaseMemObject = reinterpret_cast<FnTable::PFN_clReleaseMemObject>(loadSym("clReleaseMemObject"));
    m_fn->pSetKernelArg = reinterpret_cast<FnTable::PFN_clSetKernelArg>(loadSym("clSetKernelArg"));
    m_fn->pEnqueueWriteBuffer = reinterpret_cast<FnTable::PFN_clEnqueueWriteBuffer>(loadSym("clEnqueueWriteBuffer"));
    m_fn->pEnqueueReadBuffer = reinterpret_cast<FnTable::PFN_clEnqueueReadBuffer>(loadSym("clEnqueueReadBuffer"));
    m_fn->pEnqueueNDRangeKernel = reinterpret_cast<FnTable::PFN_clEnqueueNDRangeKernel>(loadSym("clEnqueueNDRangeKernel"));

    m_available = (m_fn->pGetPlatformIDs && m_fn->pGetDeviceIDs && m_fn->pGetDeviceInfo &&
                   m_fn->pCreateContext && m_fn->pCreateCommandQueue &&
                   m_fn->pCreateProgramWithSource && m_fn->pBuildProgram &&
                   m_fn->pCreateKernel && m_fn->pCreateBuffer && m_fn->pSetKernelArg &&
                   m_fn->pEnqueueWriteBuffer && m_fn->pEnqueueReadBuffer &&
                   m_fn->pEnqueueNDRangeKernel);
}

COpenClRuntime::~COpenClRuntime() {
    if (m_module) {
        ::FreeLibrary(static_cast<HMODULE>(m_module));
        m_module = nullptr;
    }
}

/* [VA: 0x1403cdb80 | MOBILeditForensic.exe.c:617240 | FUN_1403cdb80]
 * Enumerate all OpenCL GPU devices and log exact hardware parameters. */
const std::vector<OpenClDeviceDesc> &COpenClRuntime::enumerateGpuDevices(bool forceRefresh) {
    static std::mutex s_enumMtx;
    std::lock_guard<std::mutex> lock(s_enumMtx);

    if (m_enumerated && !forceRefresh) {
        return m_devices;
    }
    m_devices.clear();
    m_enumerated = true;

    if (!m_available) {
        return m_devices;
    }

    uint32_t numPlatforms = 0;
    if (getPlatformIDs(0, nullptr, &numPlatforms) != kClSuccess || numPlatforms == 0) {
        return m_devices;
    }
    std::vector<void *> platforms(numPlatforms, nullptr);
    if (getPlatformIDs(numPlatforms, platforms.data(), nullptr) != kClSuccess) {
        return m_devices;
    }

    auto readStrInfo = [this](void *dev, uint32_t param) -> QString {
        size_t sz = 0;
        if (getDeviceInfo(dev, param, 0, nullptr, &sz) != kClSuccess || sz == 0) {
            return QString();
        }
        std::string buf(sz, '\0');
        if (getDeviceInfo(dev, param, sz, &buf[0], nullptr) != kClSuccess) {
            return QString();
        }
        while (!buf.empty() && (buf.back() == '\0' || buf.back() == ' ')) {
            buf.pop_back();
        }
        return QString::fromUtf8(buf.c_str(), static_cast<int>(buf.size()));
    };

    for (void *plat : platforms) {
        uint32_t numDevs = 0;
        if (getDeviceIDs(plat, kClDeviceTypeGpu, 0, nullptr, &numDevs) != kClSuccess || numDevs == 0) {
            continue;
        }
        std::vector<void *> devs(numDevs, nullptr);
        if (getDeviceIDs(plat, kClDeviceTypeGpu, numDevs, devs.data(), nullptr) != kClSuccess) {
            continue;
        }
        for (void *dev : devs) {
            OpenClDeviceDesc desc;
            desc.platformId = plat;
            desc.deviceId = dev;
            desc.name = readStrInfo(dev, kClDeviceName);
            desc.vendor = readStrInfo(dev, kClDeviceVendor);
            desc.version = readStrInfo(dev, kClDeviceVersion);
            getDeviceInfo(dev, kClDeviceMaxMemAllocSize, sizeof(desc.maxMemAllocSize),
                          &desc.maxMemAllocSize, nullptr);
            getDeviceInfo(dev, kClDeviceMaxComputeUnits, sizeof(desc.maxComputeUnits),
                          &desc.maxComputeUnits, nullptr);
            getDeviceInfo(dev, kClDeviceMaxWorkGroupSize, sizeof(desc.maxWorkGroupSize),
                          &desc.maxWorkGroupSize, nullptr);
            getDeviceInfo(dev, kClDeviceMaxParameterSize, sizeof(desc.maxParameterSize),
                          &desc.maxParameterSize, nullptr);
            getDeviceInfo(dev, kClDeviceLocalMemSize, sizeof(desc.localMemSize),
                          &desc.localMemSize, nullptr);

            qDebug() << "GPU device vendor: " << desc.vendor;
            qDebug() << "GPU device name: " << desc.name;
            qDebug() << "GPU device version: " << desc.version;
            qDebug() << "GPU max memory: " << desc.maxMemAllocSize;
            qDebug() << "GPU max compute units: " << desc.maxComputeUnits;
            qDebug() << "GPU max work group size: " << desc.maxWorkGroupSize;
            qDebug() << "GPU max parameter size: " << desc.maxParameterSize;
            qDebug() << "GPU local memory size: " << desc.localMemSize;

            m_devices.push_back(std::move(desc));
        }
    }
    return m_devices;
}

int32_t COpenClRuntime::getPlatformIDs(uint32_t n, void **p, uint32_t *out) const {
    return (m_available && m_fn->pGetPlatformIDs) ? m_fn->pGetPlatformIDs(n, p, out) : kClInvalidOperation;
}
int32_t COpenClRuntime::getDeviceIDs(void *pl, uint64_t t, uint32_t n, void **d, uint32_t *out) const {
    return (m_available && m_fn->pGetDeviceIDs) ? m_fn->pGetDeviceIDs(pl, t, n, d, out) : kClInvalidOperation;
}
int32_t COpenClRuntime::getDeviceInfo(void *d, uint32_t p, size_t sz, void *v, size_t *ret) const {
    return (m_available && m_fn->pGetDeviceInfo) ? m_fn->pGetDeviceInfo(d, p, sz, v, ret) : kClInvalidOperation;
}
void *COpenClRuntime::createContext(const intptr_t *pr, uint32_t n, const void *const *d,
                                    void *cb, void *ud, int32_t *err) const {
    if (!m_available || !m_fn->pCreateContext) {
        if (err) *err = kClInvalidOperation;
        return nullptr;
    }
    return m_fn->pCreateContext(pr, n, d, cb, ud, err);
}
int32_t COpenClRuntime::releaseContext(void *c) const {
    return (m_available && m_fn->pReleaseContext && c) ? m_fn->pReleaseContext(c) : kClInvalidOperation;
}
void *COpenClRuntime::createCommandQueue(void *c, void *d, uint64_t p, int32_t *err) const {
    if (!m_available || !m_fn->pCreateCommandQueue) {
        if (err) *err = kClInvalidOperation;
        return nullptr;
    }
    return m_fn->pCreateCommandQueue(c, d, p, err);
}
int32_t COpenClRuntime::releaseCommandQueue(void *q) const {
    return (m_available && m_fn->pReleaseCommandQueue && q) ? m_fn->pReleaseCommandQueue(q) : kClInvalidOperation;
}
void *COpenClRuntime::createProgramWithSource(void *c, uint32_t cnt, const char **s,
                                              const size_t *l, int32_t *err) const {
    if (!m_available || !m_fn->pCreateProgramWithSource) {
        if (err) *err = kClInvalidOperation;
        return nullptr;
    }
    return m_fn->pCreateProgramWithSource(c, cnt, s, l, err);
}
int32_t COpenClRuntime::buildProgram(void *pr, uint32_t n, const void *const *d,
                                     const char *o, void *cb, void *ud) const {
    return (m_available && m_fn->pBuildProgram) ? m_fn->pBuildProgram(pr, n, d, o, cb, ud) : kClInvalidOperation;
}
int32_t COpenClRuntime::getProgramBuildInfo(void *pr, void *d, uint32_t p, size_t sz,
                                            void *v, size_t *ret) const {
    return (m_available && m_fn->pGetProgramBuildInfo) ? m_fn->pGetProgramBuildInfo(pr, d, p, sz, v, ret) : kClInvalidOperation;
}
int32_t COpenClRuntime::releaseProgram(void *pr) const {
    return (m_available && m_fn->pReleaseProgram && pr) ? m_fn->pReleaseProgram(pr) : kClInvalidOperation;
}
void *COpenClRuntime::createKernel(void *pr, const char *name, int32_t *err) const {
    if (!m_available || !m_fn->pCreateKernel) {
        if (err) *err = kClInvalidOperation;
        return nullptr;
    }
    return m_fn->pCreateKernel(pr, name, err);
}
int32_t COpenClRuntime::releaseKernel(void *k) const {
    return (m_available && m_fn->pReleaseKernel && k) ? m_fn->pReleaseKernel(k) : kClInvalidOperation;
}
int32_t COpenClRuntime::getKernelWorkGroupInfo(void *k, void *d, uint32_t p, size_t sz,
                                               void *v, size_t *ret) const {
    return (m_available && m_fn->pGetKernelWorkGroupInfo) ? m_fn->pGetKernelWorkGroupInfo(k, d, p, sz, v, ret) : kClInvalidOperation;
}
void *COpenClRuntime::createBuffer(void *c, uint64_t f, size_t sz, void *hp, int32_t *err) const {
    if (!m_available || !m_fn->pCreateBuffer) {
        if (err) *err = kClInvalidOperation;
        return nullptr;
    }
    return m_fn->pCreateBuffer(c, f, sz, hp, err);
}
int32_t COpenClRuntime::releaseMemObject(void *m) const {
    return (m_available && m_fn->pReleaseMemObject && m) ? m_fn->pReleaseMemObject(m) : kClInvalidOperation;
}
int32_t COpenClRuntime::setKernelArg(void *k, uint32_t i, size_t sz, const void *v) const {
    return (m_available && m_fn->pSetKernelArg) ? m_fn->pSetKernelArg(k, i, sz, v) : kClInvalidOperation;
}
int32_t COpenClRuntime::enqueueWriteBuffer(void *q, void *b, int32_t blk, size_t off, size_t sz,
                                           const void *ptr, uint32_t ne, const void *const *wl,
                                           void **ev) const {
    return (m_available && m_fn->pEnqueueWriteBuffer)
               ? m_fn->pEnqueueWriteBuffer(q, b, blk, off, sz, ptr, ne, wl, ev)
               : kClInvalidOperation;
}
int32_t COpenClRuntime::enqueueReadBuffer(void *q, void *b, int32_t blk, size_t off, size_t sz,
                                          void *ptr, uint32_t ne, const void *const *wl,
                                          void **ev) const {
    return (m_available && m_fn->pEnqueueReadBuffer)
               ? m_fn->pEnqueueReadBuffer(q, b, blk, off, sz, ptr, ne, wl, ev)
               : kClInvalidOperation;
}
int32_t COpenClRuntime::enqueueNDRangeKernel(void *q, void *k, uint32_t wd, const size_t *gwo,
                                             const size_t *gws, const size_t *lws, uint32_t ne,
                                             const void *const *wl, void **ev) const {
    return (m_available && m_fn->pEnqueueNDRangeKernel)
               ? m_fn->pEnqueueNDRangeKernel(q, k, wd, gwo, gws, lws, ne, wl, ev)
               : kClInvalidOperation;
}

} // namespace opencl
} // namespace qunlocking
