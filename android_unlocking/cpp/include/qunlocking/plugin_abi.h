/*
 * include/qunlocking/plugin_abi.h
 * Standalone Windows DLL C-ABI contract for SoC acquisition plugins:
 *   - MediaTek BROM / DA (`"cz.compelson.mtkBromExploitInterface/1.0"` -> `IMtkDevicePlugin`)
 *   - Unisoc / Spreadtrum FDL (`"cz.compelson.spreadtrumInterface/1.0"` -> `ISpreadtrumDevicePlugin`)
 *   - Samsung Exynos Odin / EUB (`"cz.compelson.exynosInterface/1.0"` -> `IExynosDevicePlugin`)
 *
 * Allows dynamic loading via Win32 `LoadLibraryW` + `GetProcAddress` from either
 * `<packageRepo>/<PKG>/plugins/*.dll` or `<exeDir>/plugins/*.dll` without requiring Qt5 SDK.
 */
#ifndef MOBILEDIT_QUNLOCKING_PLUGIN_ABI_H
#define MOBILEDIT_QUNLOCKING_PLUGIN_ABI_H

#include <cstdint>

#if defined(_WIN32)
#  define QUNLOCKING_PLUGIN_EXPORT __declspec(dllexport)
#else
#  define QUNLOCKING_PLUGIN_EXPORT __attribute__((visibility("default")))
#endif

/* C-ABI entrypoint symbol names exported by every `qunlocking_*.dll` plugin */
#define QUNLOCKING_PLUGIN_ABI_VERSION 1U

#define QUNLOCKING_SYM_PLUGIN_ABI_VER "qunlocking_plugin_abi_version"
#define QUNLOCKING_SYM_PLUGIN_IID     "qunlocking_plugin_iid"
#define QUNLOCKING_SYM_CREATE_PLUGIN  "qunlocking_create_plugin"
#define QUNLOCKING_SYM_DESTROY_PLUGIN "qunlocking_destroy_plugin"

extern "C" {

using QUnlockingPluginAbiVersionFn = uint32_t (__cdecl *)(void);
using QUnlockingPluginIidFn        = const char *(__cdecl *)(void);
using QUnlockingCreatePluginFn     = void *(__cdecl *)(void);
using QUnlockingDestroyPluginFn    = void (__cdecl *)(void *instance);

} /* extern "C" */

#endif /* MOBILEDIT_QUNLOCKING_PLUGIN_ABI_H */
