/*
 * KirinCryptoEngine.cpp
 * Reconstructed C++17 implementation for CKirinLiveCryptoEngine & Kirin UFS
 * inline-crypto key unwrap helpers.
 *
 * Original unit:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\KirinCryptoEngine.cpp
 *   (plus qutils/AES.cpp UFS unwrap wrapper FUN_1403e7960 / 0x1405dab20..0x1405db060)
 * Carved source:
 *   ../src/13_soc_hardware_key_manager_and_kirin.c (lines 3220..3609, 9647..10214)
 *
 * NOTE: `CKirinCryptoEngine::CKirinCryptoEngine` (FUN_1403de2d0) and
 * `CKirinCryptoEngine::kirinScratchBuffer()` are ALREADY defined in `CryptoEngine.cpp`
 * and are intentionally NOT redefined here.
 *
 * VA Ledger (100% accounted):
 *   - 0x1403de380 (FUN_1403de380): CKirinLiveCryptoEngine::execFastbootHook
 *   - 0x1403de600 (FUN_1403de600): CKirinLiveCryptoEngine::deriveFromDevice
 *   - 0x1403de820 (FUN_1403de820): CKirinLiveCryptoEngine::extractUfsMasterAndSlotKeys
 *   - 0x1403dea40 (FUN_1403dea40): CKirinLiveCryptoEngine::getDefaultTeeType
 *   - 0x1403dea50 (FUN_1403dea50): CKirinLiveCryptoEngine::preparePartitionReadOrSeedCommand
 *   - 0x1403deb90 (FUN_1403deb90): CKirinLiveCryptoEngine::readPartitionChunk
 *   - 0x1403debf0 (FUN_1403debf0): CKirinLiveCryptoEngine::setFbe2Flag
 *   - 0x1403dec60 (FUN_1403dec60): CKirinLiveCryptoEngine::setUfsKeysAlgorithm
 *   - 0x1403decd0 (FUN_1403decd0): CKirinLiveCryptoEngine::isCompatibleEngine
 *   - 0x1403e7960 (FUN_1403e7960): CKirinLiveCryptoEngine::unwrapUfsKeys
 *   - Folded qutils/AES.cpp helpers (already provided in runtime/ext_symbols_runtime.cpp):
 *     0x1405dab20 (FUN_1405dab20), 0x1405db000 (FUN_1405db000),
 *     0x1405db060 (FUN_1405db060), 0x1405db0c0, 0x1405db140.
 */

#include "qunlocking/device_crypto_engine.h"
#include "../include/android_unlocking_structs.h"

#include <cstring>
#include <vector>

extern "C" uint64_t c_FUN_1405db000(int mode,
                                    const void *inBuf, uint64_t inLen,
                                    const void *keyData, uint64_t keyLen,
                                    void *outBuf, uint64_t outMaxLen,
                                    const void *ivData, int paddingFlag);

namespace qunlocking {

namespace {

const char *msvcStringDataPtr(const MsvcStdString *s) noexcept {
    if (!s) {
        return "";
    }
    return (s->capacity > 0x0FU)
        ? static_cast<const char *>(s->u.heap_ptr)
        : s->u.inline_buf;
}

/* Extracts QByteArray seed items from either a typed `const QList<QByteArray>*`
 * or a raw Qt5 `QListData* const*` (Ghidra `*param_4` layout: size at `d+4` or
 * `d+0x20`). Supports both unit-test `QList<QByteArray>` and raw Qt5 QListData! */
std::vector<QByteArray> unpackSeedList(const void *paramsQList) {
    std::vector<QByteArray> items;
    if (!paramsQList) {
        return items;
    }

    /* Case 1: Our stand-in QList<QByteArray> wraps std::vector<QByteArray> (3 pointers:
     * first, last, end where (last - first) % sizeof(QByteArray) == 0 and small count). */
    const auto *vecWords = static_cast<const uintptr_t *>(paramsQList);
    if (vecWords[0] != 0 && vecWords[1] >= vecWords[0] && vecWords[2] >= vecWords[1]) {
        const uintptr_t byteDiff = vecWords[1] - vecWords[0];
        if ((byteDiff % sizeof(QByteArray)) == 0) {
            const size_t count = byteDiff / sizeof(QByteArray);
            if (count >= 1 && count <= 16) {
                const auto *elems = reinterpret_cast<const QByteArray *>(vecWords[0]);
                items.assign(elems, elems + count);
                return items;
            }
        }
    }

    /* Case 2: Qt5 QListData* at *paramsQList (Ghidra: lVar2 = *param_4; count = *(int*)(lVar2 + 4),
     * elements inline at lVar2 + *(int64*)(lVar2 + 0x10)). */
    const void *rawD = *static_cast<void *const *>(paramsQList);
    if (rawD != nullptr) {
        const auto *bytes = static_cast<const char *>(rawD);
        const int countAt04 = *reinterpret_cast<const int *>(bytes + 0x04);
        const ptrdiff_t offsetAt10 = *reinterpret_cast<const ptrdiff_t *>(bytes + 0x10);
        if (countAt04 > 0 && countAt04 <= 16 && offsetAt10 >= 0 && offsetAt10 <= 0x100) {
            const auto *elems = reinterpret_cast<const QByteArray *>(bytes + offsetAt10);
            items.assign(elems, elems + countAt04);
            return items;
        }

        /* Case 3: CryptoEngine.cpp fallback layout (+0x20 count, +0x80 base ptr) */
        const int countAt20 = *reinterpret_cast<const int *>(bytes + 0x20);
        if (countAt20 > 0 && countAt20 <= 16) {
            const auto *elems = *reinterpret_cast<QByteArray *const *>(bytes + 0x80);
            if (elems != nullptr) {
                items.assign(elems, elems + countAt20);
            }
        }
    }
    return items;
}

} // namespace

CKirinLiveCryptoEngine::CKirinLiveCryptoEngine(
    std::shared_ptr<ISerialOrFastbootTransport> transport)
    : CDeviceCryptoEngine()
    , m_transport(std::move(transport))
    , m_requestBuffer() {
}

/* [VA: 0x1403dea40 | MOBILeditForensic.exe.c:628348 | FUN_1403dea40]
 * Reconstructed: qunlocking::CKirinLiveCryptoEngine::getDefaultTeeType
 * Original unit: KirinCryptoEngine.cpp
 */
int CKirinLiveCryptoEngine::getDefaultTeeType() const {
    return ANDROID_TEE_TRUSTEDCORE_1; /* 1 */
}

/* [VA: 0x1403decd0 | MOBILeditForensic.exe.c:628470 | FUN_1403decd0]
 * Reconstructed: qunlocking::CKirinLiveCryptoEngine::isCompatibleEngine
 * Original unit: KirinCryptoEngine.cpp
 */
bool CKirinLiveCryptoEngine::isCompatibleEngine() const {
    return true;
}

/* [VA: 0x1403de380 | MOBILeditForensic.exe.c:628087 | FUN_1403de380]
 * Reconstructed: qunlocking::CKirinLiveCryptoEngine::execFastbootHook
 *   (EVIDENCE: structs.h §7 alias CKirinCryptoEngine_execFastbootHook)
 * Original unit: KirinCryptoEngine.cpp (QMessageLogger line 0x6a = 106)
 *
 * Protocol:
 *   1. Validates m_requestBuffer.size() >= 0x28 (sizeof(SKirinFastbootHookHeader)).
 *   2. Stages m_requestBuffer into Fastboot download buffer (empty partition name).
 *   3. Formats `"getvar:rescue_version%1%2"` with `%1 = 0` and `%2 = header.responseSize`.
 *   4. Executes the Fastboot command and inspects the 16-byte response prefix
 *      `{int64_t status, int64_t returnedLen}`:
 *      - If `status == -1 || returnedLen == 0` (or < 16 bytes), logs:
 *        `qWarning() << "Command failed: " << header.commandId;` and returns empty.
 *      - Otherwise returns `response.mid(0x10)`.
 */
QByteArray *CKirinLiveCryptoEngine::execFastbootHook(QByteArray *out) {
    if (!out) {
        return nullptr;
    }

    if (m_requestBuffer.size() < static_cast<int>(sizeof(SKirinFastbootHookHeader))) {
        *out = QByteArray();
        return out;
    }

    SKirinFastbootHookHeader header{};
    std::memcpy(&header, m_requestBuffer.constData(), sizeof(header));

    if (!m_transport) {
        qWarning() << "Command failed: " << header.commandId;
        *out = QByteArray();
        return out;
    }

    m_transport->fastbootStageDownload(QString(), m_requestBuffer);

    QString hookCmd = QString::fromLatin1("getvar:rescue_version%1%2")
                          .arg(static_cast<int64_t>(0))
                          .arg(header.responseSize);

    QByteArray rawResponse;
    const bool ok = m_transport->fastbootExecuteCommand(hookCmd, &rawResponse);

    int64_t statusWord = -1;
    int64_t lengthWord = 0;
    if (ok && rawResponse.size() >= 0x10) {
        std::memcpy(&statusWord, rawResponse.constData(), sizeof(int64_t));
        std::memcpy(&lengthWord, rawResponse.constData() + 8, sizeof(int64_t));
    }

    if (statusWord == -1 || lengthWord == 0) {
        /* KirinCryptoEngine.cpp:106 (0x6a) */
        qWarning() << "Command failed: " << header.commandId;
        *out = QByteArray();
    } else {
        *out = rawResponse.mid(0x10);
    }

    return out;
}

/* [VA: 0x1403de600 | MOBILeditForensic.exe.c:628183 | FUN_1403de600]
 * Reconstructed: qunlocking::CKirinLiveCryptoEngine::deriveFromDevice
 *   (EVIDENCE: structs.h §7 alias CKirinCryptoEngine_deriveHardwareKey)
 * Original unit: KirinCryptoEngine.cpp (QMessageLogger line 0x86 = 134)
 *
 * Builds the 0x28-byte hook request header + seed bytes for hardware KDF:
 *   - 1 seed param : commandId = KIRIN_FASTBOOT_CMD_DERIVE_KEY (0x1000) or 0x1003,
 *                    responseSize = 0x20, param0 = 1, param1 = 0,
 *                    payloadLength = seed[0].size(), payload = seed[0].
 *   - 2 seed params: commandId = 0x1003 (or 0x1000 when algoId == KIRIN_FASTBOOT_CMD_DERIVE_KEY),
 *                    responseSize = 0x20, param0 = 0, param1 = seed[1].size(),
 *                    payloadLength = seed[0].size() + seed[1].size(),
 *                    payload = seed[1] + seed[0].
 *   - Otherwise logs: `qWarning() << "Missing seed to derive key";` and returns empty.
 */
QByteArray *CKirinLiveCryptoEngine::deriveFromDevice(QByteArray *out,
                                                     uint32_t algoId,
                                                     const void *paramsQList) {
    if (!out) {
        return nullptr;
    }

    const std::vector<QByteArray> seeds = unpackSeedList(paramsQList);
    const uint64_t cmdId = (algoId == KIRIN_FASTBOOT_CMD_DERIVE_KEY)
        ? static_cast<uint64_t>(KIRIN_FASTBOOT_CMD_DERIVE_KEY)
        : 0x1003ULL;

    SKirinFastbootHookHeader req{};
    QByteArray seedPayload;

    if (seeds.size() == 1) {
        req.commandId     = cmdId;
        req.responseSize  = 0x20ULL;
        req.param0        = 1ULL;
        req.param1        = 0ULL;
        req.payloadLength = static_cast<uint64_t>(seeds[0].size());
        seedPayload       = seeds[0];
    } else if (seeds.size() == 2) {
        const int len0 = seeds[0].size();
        const int len1 = seeds[1].size();
        req.commandId     = cmdId;
        req.responseSize  = 0x20ULL;
        req.param0        = 0ULL;
        req.param1        = static_cast<uint64_t>(len1);
        req.payloadLength = static_cast<uint64_t>(len0 + len1);
        seedPayload       = seeds[1];
        seedPayload.append(seeds[0]);
    } else {
        /* KirinCryptoEngine.cpp:134 (0x86) */
        qWarning() << "Missing seed to derive key";
        *out = QByteArray();
        return out;
    }

    QByteArray frame(reinterpret_cast<const char *>(&req),
                     static_cast<int>(sizeof(req)));
    frame.append(seedPayload);
    m_requestBuffer = frame;

    return execFastbootHook(out);
}

QByteArray CKirinLiveCryptoEngine::deriveHardwareKeyTyped(
    uint32_t algoId, const QList<QByteArray> &seedParams) {
    QByteArray result;
    deriveAndCache(&result, algoId, &seedParams);
    return result;
}

/* [VA: 0x1403de820 | MOBILeditForensic.exe.c:628266 | FUN_1403de820]
 * Reconstructed: qunlocking::CKirinLiveCryptoEngine::extractUfsMasterAndSlotKeys
 *   (EVIDENCE: structs.h §7 alias CKirinCryptoEngine_extractUfsKeys)
 * Original unit: KirinCryptoEngine.cpp
 *
 * Step 1: Sends command 0x1001 (`KIRIN_FASTBOOT_CMD_UFS_MASTER`), responseSize 0x30 (48 B),
 *         and stores hex result in `m_json["ufs_master_key"]`.
 * Step 2: Sends command 0x1002 (`KIRIN_FASTBOOT_CMD_UFS_SLOTS`), responseSize 0x780 (1920 B,
 *         30 slots * 64 B), param0 = slotType, and stores hex result in `m_json["ufs_keys"]`.
 */
void CKirinLiveCryptoEngine::extractUfsMasterAndSlotKeys(uint64_t slotType) {
    /* 1. Extract 0x30-byte UFS inline crypto master key (cmd 0x1001) */
    SKirinFastbootHookHeader masterReq{};
    masterReq.commandId     = KIRIN_FASTBOOT_CMD_UFS_MASTER; /* 0x1001 */
    masterReq.responseSize  = 0x30ULL;
    masterReq.param0        = 0ULL;
    masterReq.param1        = 0ULL;
    masterReq.payloadLength = 0ULL;

    m_requestBuffer = QByteArray(reinterpret_cast<const char *>(&masterReq),
                                 static_cast<int>(sizeof(masterReq)));
    QByteArray masterKeyBytes;
    execFastbootHook(&masterKeyBytes);
    m_json.insert(QString::fromLatin1("ufs_master_key"),
                  QJsonValue(QString::fromUtf8(masterKeyBytes.toHex())));

    /* 2. Extract 0x780-byte (30-slot) UFS key table (cmd 0x1002) */
    SKirinFastbootHookHeader slotsReq{};
    slotsReq.commandId     = KIRIN_FASTBOOT_CMD_UFS_SLOTS; /* 0x1002 */
    slotsReq.responseSize  = HUAWEI_UFS_KEY_TABLE_BYTES;   /* 0x780 */
    slotsReq.param0        = slotType;
    slotsReq.param1        = 0ULL;
    slotsReq.payloadLength = 0ULL;

    m_requestBuffer = QByteArray(reinterpret_cast<const char *>(&slotsReq),
                                 static_cast<int>(sizeof(slotsReq)));
    QByteArray slotKeysBytes;
    execFastbootHook(&slotKeysBytes);
    m_json.insert(QString::fromLatin1("ufs_keys"),
                  QJsonValue(QString::fromUtf8(slotKeysBytes.toHex())));
}

/* [VA: 0x1403dea50 | MOBILeditForensic.exe.c:628356 | FUN_1403dea50]
 * Reconstructed: qunlocking::CKirinLiveCryptoEngine::preparePartitionReadOrSeedCommand
 * Original unit: KirinCryptoEngine.cpp
 *
 * Builds a 0x28-byte header with commandId = 0x1000 (KIRIN_FASTBOOT_CMD_DERIVE_KEY /
 * storage read selector), responseSize = 0x10, payloadLength = utf8Name.size() + 1,
 * followed by the null-terminated UTF-8 name.
 */
void CKirinLiveCryptoEngine::preparePartitionReadOrSeedCommand(const QString &name) {
    QByteArray utf8NullTerm = name.toUtf8();
    utf8NullTerm.append('\0');

    SKirinFastbootHookHeader req{};
    req.commandId     = KIRIN_FASTBOOT_CMD_DERIVE_KEY; /* 0x1000 */
    req.responseSize  = 0x10ULL;
    req.param0        = 0ULL;
    req.param1        = 0ULL;
    req.payloadLength = static_cast<uint64_t>(name.size() + 1);

    QByteArray frame(reinterpret_cast<const char *>(&req),
                     static_cast<int>(sizeof(req)));
    frame.append(utf8NullTerm);
    m_requestBuffer = frame;
}

/* [VA: 0x1403deb90 | MOBILeditForensic.exe.c:628421 | FUN_1403deb90]
 * Reconstructed: qunlocking::CKirinLiveCryptoEngine::readPartitionChunk
 * Original unit: KirinCryptoEngine.cpp
 *
 * Updates responseSize (+0x08) = byteCount + 0x10, param0 (+0x10) = byteOffset,
 * param1 (+0x18) = byteCount inside m_requestBuffer, then executes execFastbootHook.
 */
QByteArray *CKirinLiveCryptoEngine::readPartitionChunk(QByteArray *out,
                                                       uint64_t byteOffset,
                                                       int64_t byteCount) {
    if (!out) {
        return nullptr;
    }
    if (m_requestBuffer.size() >= static_cast<int>(sizeof(SKirinFastbootHookHeader))) {
        char *buf = m_requestBuffer.data();
        const int64_t totalResp = byteCount + 0x10;
        std::memcpy(buf + 0x08, &totalResp, sizeof(int64_t));
        std::memcpy(buf + 0x10, &byteOffset, sizeof(uint64_t));
        std::memcpy(buf + 0x18, &byteCount, sizeof(int64_t));
    }
    return execFastbootHook(out);
}

/* [VA: 0x1403debf0 | MOBILeditForensic.exe.c:628436 | FUN_1403debf0]
 * Reconstructed: qunlocking::CKirinLiveCryptoEngine::setFbe2Flag
 * Original unit: KirinCryptoEngine.cpp
 */
void CKirinLiveCryptoEngine::setFbe2Flag(bool enabled) {
    m_json.insert(QString::fromLatin1("fbe2_ca_mk"), QJsonValue(enabled));
}

/* [VA: 0x1403dec60 | MOBILeditForensic.exe.c:628453 | FUN_1403dec60]
 * Reconstructed: qunlocking::CKirinLiveCryptoEngine::setUfsKeysAlgorithm
 * Original unit: KirinCryptoEngine.cpp
 */
void CKirinLiveCryptoEngine::setUfsKeysAlgorithm(int algorithm) {
    m_json.insert(QString::fromLatin1("ufs_keys_algorithm"), QJsonValue(algorithm));
}

/* [VA: 0x1403e7960 | MOBILeditForensic.exe.c:634514 | FUN_1403e7960]
 * Reconstructed: qunlocking::CKirinLiveCryptoEngine::unwrapUfsKeys
 *   (EVIDENCE: structs.h §7 alias KirinUfsKeys_aesEcbOrCbcUnwrap)
 * Original unit: KirinCryptoEngine.cpp / qutils::AES.cpp
 */
QByteArray *CKirinLiveCryptoEngine::unwrapUfsKeys(QByteArray *out,
                                                  int mode,
                                                  const MsvcStdString *ufsKeys,
                                                  const MsvcStdString *ufsMasterKey,
                                                  const uint8_t iv[16],
                                                  uint8_t paddingFlag) {
    if (!out) {
        return nullptr;
    }
    *out = QByteArray();
    if (!ufsKeys || !ufsMasterKey || ufsKeys->size == 0 || ufsMasterKey->size == 0) {
        return out;
    }

    const size_t cap = static_cast<size_t>(ufsKeys->size) +
                       static_cast<size_t>(paddingFlag) * 16U;
    out->resize(static_cast<int>(cap));

    const size_t written = static_cast<size_t>(c_FUN_1405db000(
        mode,
        msvcStringDataPtr(ufsKeys), ufsKeys->size,
        msvcStringDataPtr(ufsMasterKey), ufsMasterKey->size,
        out->data(), cap,
        iv, static_cast<int>(paddingFlag)));
    out->resize(static_cast<int>(written));
    return out;
}

} // namespace qunlocking
