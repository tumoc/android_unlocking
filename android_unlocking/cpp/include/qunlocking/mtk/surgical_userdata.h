/*
 * include/qunlocking/mtk/surgical_userdata.h
 * C++17 port of `surgical_userdata.py` — Read-Only Surgical Forensic Extractor
 * for Android `userdata` (Ext4 & F2FS).
 *
 * Creates an NTFS Sparse `userdata.img` whose logical size matches the exact
 * device partition size while reading ONLY the filesystem metadata and 4-tier
 * FBE / Lockscreen trees via an abstract `SurgicalBlockReadFn` callback:
 *   - `/unencrypted`
 *   - `/misc` (`vold`, `keystore`, `gatekeeper`, `installd`, `apexdata`)
 *   - `/misc_de`
 *   - `/system` (`locksettings.db*`, `gatekeeper.*`, `users`, `device_policies*`, ...)
 *   - `/system_de`
 *   - `/vendor_de`
 *
 * Supports instantaneous NTFS Sparse resume via `FSCTL_QUERY_ALLOCATED_RANGES`.
 */
#ifndef MOBILEDIT_QUNLOCKING_MTK_SURGICAL_USERDATA_H
#define MOBILEDIT_QUNLOCKING_MTK_SURGICAL_USERDATA_H

#include "qunlocking/mtk/mtk_xflash.h"

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace qunlocking {
namespace mtk {

/* Callback reading `byteLen` bytes starting at partition-relative `relOffset`. */
using SurgicalBlockReadFn = std::function<bool(uint64_t relOffset, uint64_t byteLen, std::vector<uint8_t> &outData)>;
using SurgicalLogFn       = std::function<void(const std::string &msg)>;
using SurgicalKickWdtFn   = std::function<void()>;

struct SSurgicalExtractStats {
    std::string filesystemType;      /* "ext4" or "f2fs" */
    bool        ntfsSparse = false;
    uint64_t    logicalSize = 0;
    uint64_t    totalReadBytes = 0;
    uint64_t    readCalls = 0;
    uint64_t    resumedWindows = 0;
    uint64_t    reusedDiskWindows = 0;
    uint32_t    capturedDirs = 0;
    uint32_t    capturedFiles = 0;
    double      elapsedSeconds = 0.0;
    std::string errorMessage;
};

/*
 * Create or resume NTFS Sparse `outFilename` of `partSize` bytes and populate
 * ONLY Ext4/F2FS metadata and FBE/lockscreen trees via `readFn`.
 */
bool dumpSurgicalUserdataFromReader(
    uint64_t partSize,
    const std::string &outFilename,
    const SurgicalBlockReadFn &readFn,
    SSurgicalExtractStats *outStats = nullptr,
    const SurgicalLogFn &infoFn = nullptr,
    const SurgicalKickWdtFn &kickWdtFn = nullptr);

/*
 * Offline helper: extract a surgical NTFS Sparse image from a raw `userdata.img`
 * file on disk (useful for shrinking full dumps and deterministic testing).
 */
bool dumpSurgicalUserdataFromFile(
    const std::string &inImagePath,
    const std::string &outSparsePath,
    SSurgicalExtractStats *outStats = nullptr,
    const SurgicalLogFn &infoFn = nullptr);

/*
 * Live native MediaTek XFlash DA helper: extract `userdata` surgically over
 * an active read-only `CMtkXflashSession`.
 */
bool dumpSurgicalUserdataMtk(
    CMtkXflashSession &session,
    const SMtkGptPartition &part,
    const std::string &outSparsePath,
    SSurgicalExtractStats *outStats = nullptr,
    const SurgicalLogFn &infoFn = nullptr,
    uint32_t storageType = 1U,
    uint32_t partType = 8U);

} // namespace mtk
} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_MTK_SURGICAL_USERDATA_H */
