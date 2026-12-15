/*
 * qunlocking.cpp
 * Reconstructed C++17 resource registration unit for `qunlocking`.
 *
 * Original TU: c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\qunlocking.cpp
 * Carved source: android_unlocking/src/16_password_scheduler_generators_and_gpu.c
 * VA range: 0x1403c3240..0x1403c3360, 0x14040e3a0..0x14040e3f0
 */
#include "qunlocking/password_scheduler.h"

#include <atomic>

namespace qunlocking {

namespace {
std::atomic<bool> g_resourcesRegistered{false};
} // namespace

/* [VA: 0x14040e3e0 | MOBILeditForensic.exe.c:664456 | FUN_14040e3e0]
 * Mirrors `qInitResources_qunlocking()` -> `qRegisterResourceData(3, ...)`. */
int initQunlockingResources() noexcept {
    g_resourcesRegistered.store(true, std::memory_order_release);
    return 1;
}

/* [VA: 0x14040e3a0 | MOBILeditForensic.exe.c:664444 | FUN_14040e3a0]
 * Mirrors `qCleanupResources_qunlocking()` -> `qUnregisterResourceData(...)`. */
int cleanupQunlockingResources() noexcept {
    g_resourcesRegistered.store(false, std::memory_order_release);
    return 1;
}

bool areQunlockingResourcesInitialized() noexcept {
    return g_resourcesRegistered.load(std::memory_order_acquire);
}

} // namespace qunlocking
