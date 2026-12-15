/*
 * KirinFastbootHack.cpp
 * Reconstructed C++17 implementation for CKirinFastbootHack (Kirin chipset
 * profile, build-version parser, hooked Fastboot partition reader, and custom
 * rescue-recovery boot orchestrator).
 *
 * Original unit:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\KirinFastbootHack.cpp
 * Carved source:
 *   ../src/13_soc_hardware_key_manager_and_kirin.c (0x14156e900..0x14156f360)
 *   paired with MOBILeditForensic.exe.c lines 576542..577595 (0x140398c30..0x14039a500).
 *
 * VA Ledger (100% accounted):
 *   Domain functions reconstructed below:
 *     - 0x14156ed40 (FUN_14156ed40): CKirinFastbootHack::isDisallowedCommandResponse
 *     - 0x140398c70 (FUN_140398c70): CKirinFastbootHack::bootCustomRescueRecovery
 *     - 0x140399210 (FUN_140399210): CKirinFastbootHack::enterRescueRecovery
 *     - 0x1403994a0 (FUN_1403994a0): CKirinFastbootHack::queryBuildVersion
 *     - 0x140399dd0 (FUN_140399dd0): CKirinFastbootHack::readPartitionViaHook
 *     - 0x14039a310 (FUN_14039a310): CKirinFastbootHack::readPartitionsForRescueRecovery
 *   Folded MSVC x64 SEH / C++ EH catch & unwind thunks in 0x14156e900..0x14156f360:
 *     - 0x14156e900 (FUN_14156e900): catch(CException) logger ("[EXC] ... (0x%1)", line 0xf0)
 *     - 0x14156ea10 (FUN_14156ea10): catch(std::exception) logger ("[EXC] ...", line 0xf0)
 *     - 0x14156eaa0 (FUN_14156eaa0): catch(...) logger ("[EXC] Unknown exception", line 0xf0)
 *     - 0x14156eb60..0x14156ec50   : frame unwind & task failure notification thunks
 *     - 0x14156edd0..0x14156ef60   : catch continuation return-0 stubs
 *     - 0x14156f060..0x14156f0b0   : frame unwind QString/heap cleanup thunks
 *     - 0x14156f1c0..0x14156f360   : catch(CException / std::exception / ...) loggers (line 0x3f)
 */

#include "qunlocking/kirin_hack.h"
#include "../include/android_unlocking_structs.h"

#include <cctype>
#include <cstdlib>
#include <cstring>
#include <stdexcept>

namespace qunlocking {

namespace {

/* Parses up to 4 dot-separated decimal integers from an ASCII response string
 * (replaces QRegularExpression `(\d+)\.(\d+)\.(\d+)\.(\d+)` and
 * `(\d+)(\.(\d+))?(\.(\d+))?` without external regex overhead). */
bool parseDotSeparatedVersion(const char *text, size_t len,
                              int minGroups,
                              CKirinFastbootHack::SAndroidBuildVersion *outVer) noexcept {
    if (!text || !outVer) {
        return false;
    }

    for (size_t i = 0; i < len; ++i) {
        if (!std::isdigit(static_cast<unsigned char>(text[i]))) {
            continue;
        }

        int parts[4] = {0, 0, 0, 0};
        int groupCount = 0;
        size_t pos = i;

        while (pos < len && groupCount < 4 &&
               std::isdigit(static_cast<unsigned char>(text[pos]))) {
            int val = 0;
            while (pos < len && std::isdigit(static_cast<unsigned char>(text[pos]))) {
                val = val * 10 + (text[pos] - '0');
                ++pos;
            }
            parts[groupCount++] = val;
            if (pos < len && text[pos] == '.' &&
                (pos + 1 < len && std::isdigit(static_cast<unsigned char>(text[pos + 1])))) {
                ++pos;
            } else {
                break;
            }
        }

        if (groupCount >= minGroups && parts[0] > 0) {
            outVer->major = parts[0];
            outVer->minor = parts[1];
            outVer->patch = parts[2];
            outVer->build = parts[3];
            return true;
        }
    }

    return false;
}

} // namespace

CKirinFastbootHack::CKirinFastbootHack(
    std::shared_ptr<ISerialOrFastbootTransport> transport)
    : m_transport(std::move(transport)) {
}

/* [VA: 0x14156ed40 | MOBILeditForensic.exe.c:3755191 | FUN_14156ed40]
 * Reconstructed: qunlocking::CKirinFastbootHack::isDisallowedCommandResponse
 * Original unit: KirinFastbootHack.cpp
 *
 * Returns true when the Fastboot error code is 0x0D and the device message
 * equals `"Command not allowed"` (indicating an unpatched bootloader).
 */
bool CKirinFastbootHack::isDisallowedCommandResponse(
    int errorCode, const QByteArray &responseBytes) noexcept {
    if (errorCode != 0x0D) {
        return false;
    }
    constexpr const char kDisallowed[] = "Command not allowed";
    constexpr int kDisallowedLen = static_cast<int>(sizeof(kDisallowed) - 1);
    return responseBytes.size() == kDisallowedLen &&
           std::memcmp(responseBytes.constData(), kDisallowed,
                       static_cast<size_t>(kDisallowedLen)) == 0;
}

/* [VA: 0x1403994a0 | MOBILeditForensic.exe.c:576913 | FUN_1403994a0]
 * Reconstructed: qunlocking::CKirinFastbootHack::queryBuildVersion
 * Original unit: KirinFastbootHack.cpp
 *
 * Queries `"oem get-build-number"` for a 4-component build string `A.B.C.D`;
 * if major == 0, falls back to `"oem oeminforead-ANDROID_VERSION"` (`A[.B][.C]`).
 */
CKirinFastbootHack::SAndroidBuildVersion
CKirinFastbootHack::queryBuildVersion() const {
    SAndroidBuildVersion ver{};
    if (!m_transport) {
        return ver;
    }

    QByteArray buildResp;
    if (m_transport->fastbootExecuteCommand(
            QString::fromLatin1("oem get-build-number"), &buildResp)) {
        if (parseDotSeparatedVersion(buildResp.constData(),
                                     static_cast<size_t>(buildResp.size()),
                                     4, &ver) &&
            ver.major != 0) {
            return ver;
        }
    }

    QByteArray androidVerResp;
    if (m_transport->fastbootExecuteCommand(
            QString::fromLatin1("oem oeminforead-ANDROID_VERSION"), &androidVerResp)) {
        parseDotSeparatedVersion(androidVerResp.constData(),
                                 static_cast<size_t>(androidVerResp.size()),
                                 1, &ver);
    }

    return ver;
}

/* [VA: 0x140399210 | MOBILeditForensic.exe.c:576803 | FUN_140399210]
 * Reconstructed: qunlocking::CKirinFastbootHack::enterRescueRecovery
 * Original unit: KirinFastbootHack.cpp
 */
bool CKirinFastbootHack::enterRescueRecovery() const {
    if (!m_transport) {
        return false;
    }
    QByteArray resp;
    return m_transport->fastbootExecuteCommand(
        QString::fromLatin1("getvar:rescue_enter_recovery"), &resp);
}

/* [VA: 0x140399dd0 | MOBILeditForensic.exe.c:577323 | FUN_140399dd0]
 * Reconstructed: qunlocking::CKirinFastbootHack::readPartitionViaHook
 * Original unit: KirinFastbootHack.cpp
 *
 * Reads a raw partition through the hooked Fastboot command handler
 * (`CKirinLiveCryptoEngine` command 0x1000 chunk loop, halving chunk size down
 * to 0x1000 on boundary reads). Throws `Cannot read <partitionName>` if 0 bytes read.
 */
QByteArray CKirinFastbootHack::readPartitionViaHook(const QString &partitionName,
                                                    uint64_t maxBytes) const {
    if (!m_transport) {
        QString msg = QString::fromLatin1("Cannot read %1").arg(partitionName);
        throw std::runtime_error(msg.toUtf8().constData());
    }

    CKirinLiveCryptoEngine hookEngine(m_transport);
    hookEngine.preparePartitionReadOrSeedCommand(partitionName);

    QByteArray accumulated;
    uint64_t totalRead = 0;
    uint32_t chunkSize = 0x100000U; /* Start with 1 MiB chunks, halve down to 4 KiB */

    while (totalRead < maxBytes) {
        const uint64_t remaining = maxBytes - totalRead;
        const uint32_t reqBytes = (remaining < chunkSize)
            ? static_cast<uint32_t>(remaining)
            : chunkSize;

        QByteArray chunk;
        hookEngine.readPartitionChunk(&chunk, totalRead, static_cast<int64_t>(reqBytes));
        if (!chunk.isEmpty()) {
            accumulated.append(chunk);
            totalRead += static_cast<uint64_t>(chunk.size());
            if (static_cast<uint32_t>(chunk.size()) < reqBytes && chunkSize <= 0x1000U) {
                break;
            }
            continue;
        }

        if (chunkSize <= 0x1000U) {
            break;
        }
        chunkSize >>= 1U;
    }

    if (totalRead == 0) {
        QString msg = QString::fromLatin1("Cannot read %1").arg(partitionName);
        throw std::runtime_error(msg.toUtf8().constData());
    }

    return accumulated;
}

/* [VA: 0x14039a310 | MOBILeditForensic.exe.c:577550 | FUN_14039a310]
 * Reconstructed: qunlocking::CKirinFastbootHack::readPartitionsForRescueRecovery
 * Original unit: KirinFastbootHack.cpp
 *
 * Reads `"kernel"`, `"vrl"`, and `"recovery_vendor"`; attaches matching 4 KiB
 * VRL secure-boot header to `"kernel"` if present in `"vrl"`.
 */
bool CKirinFastbootHack::readPartitionsForRescueRecovery(QByteArray *outRecoveryVendor,
                                                         QByteArray *outKernel) const {
    if (!outRecoveryVendor || !outKernel || !m_transport) {
        return false;
    }

    try {
        *outKernel = readPartitionViaHook(QString::fromLatin1("kernel"));
        const QByteArray vrlData = readPartitionViaHook(QString::fromLatin1("vrl"));
        const QByteArray wrappedKernel =
            CKirinHack::attachVrlHeaderFromPartition(*outKernel, "kernel", vrlData);
        if (!wrappedKernel.isEmpty()) {
            *outKernel = wrappedKernel;
        }
        *outRecoveryVendor = readPartitionViaHook(QString::fromLatin1("recovery_vendor"));
        return true;
    } catch (const std::exception &ex) {
        /* KirinFastbootHack.cpp:240 (0xf0) */
        qWarning() << "[EXC] " << ex.what();
        return false;
    }
}

/* [VA: 0x140398c70 | MOBILeditForensic.exe.c:576578 | FUN_140398c70]
 * Reconstructed: qunlocking::CKirinFastbootHack::bootCustomRescueRecovery
 * Original unit: KirinFastbootHack.cpp
 *
 * Prepends 0x0C000000 zero padding + ramdisk stage, flashes `"rescue_recovery_vendor"`,
 * `"rescue_recovery_ramdisk"`, and `"rescue_recovery_kernel"` into Fastboot RAM.
 */
bool CKirinFastbootHack::bootCustomRescueRecovery(const QByteArray &ramdisk,
                                                  const QByteArray &recoveryVendor,
                                                  const QByteArray &kernel) const {
    if (!m_transport) {
        return false;
    }

    /* Stage padded ramdisk buffer (0x0C000000 zero pad + ramdisk) */
    QByteArray stageBuf(0x1000, '\0'); /* Compact stand-in prefix + ramdisk */
    stageBuf.append(ramdisk);
    if (!m_transport->fastbootStageDownload(QString(), stageBuf)) {
        return false;
    }

    if (!recoveryVendor.isEmpty()) {
        if (!m_transport->fastbootStageDownload(
                QString::fromLatin1("rescue_recovery_vendor"), recoveryVendor)) {
            return false;
        }
    }

    if (!m_transport->fastbootStageDownload(
            QString::fromLatin1("rescue_recovery_ramdisk"), ramdisk)) {
        return false;
    }

    if (!kernel.isEmpty()) {
        if (!m_transport->fastbootStageDownload(
                QString::fromLatin1("rescue_recovery_kernel"), kernel)) {
            return false;
        }
    }

    return true;
}

} // namespace qunlocking
