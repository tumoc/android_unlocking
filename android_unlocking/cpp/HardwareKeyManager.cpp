/*
 * HardwareKeyManager.cpp
 * Reconstructed C++17 implementation for CHardwareKeyManager and live
 * MediaTek / Spreadtrum device crypto engine adapters.
 *
 * Original unit:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\HardwareKeyManager.cpp
 * Carved source:
 *   ../src/13_soc_hardware_key_manager_and_kirin.c (lines 11..1061,
 *   0x1403b7930..0x1403b8a90)
 *
 * VA Ledger (100% accounted):
 *   - 0x1403b7930 (FUN_1403b7930): CHardwareKeyManager::extractDeviceKeys
 *   - 0x1403b7ea0 (FUN_1403b7ea0): CHardwareKeyManager::probeSpreadtrumKeys
 *   - 0x1403b7f80 (FUN_1403b7f80): CHardwareKeyManager::probeKirinKeys
 *   - 0x1403b8190 (FUN_1403b8190): CHardwareKeyManager::probeMtkKeys
 *   - 0x1403b8360 (FUN_1403b8360): CHardwareKeyManager::resolveKeysJsonPath
 *   - 0x1403b8590 (FUN_1403b8590): CHardwareKeyManager::hasRequiredCryptoKeys
 *   - 0x1403b8640 (FUN_1403b8640): CHardwareKeyManager::isCryptoEngineInitialized
 *   - 0x1403b86c0 (FUN_1403b86c0): CHardwareKeyManager::saveKeysJson (thunk)
 *   - 0x1403b86d0 (FUN_1403b86d0): CHardwareKeyManager::saveKeysJson
 *   - 0x1403b8900 (FUN_1403b8900): CHardwareKeyManager::loadKeysJson
 */

#include "qunlocking/hardware_key_manager.h"
#include "../include/android_unlocking_structs.h"

#include <cstdio>
#include <cstring>
#include <fstream>
#include <stdexcept>
#include <vector>

namespace qunlocking {

namespace {

/* Unpacks QList<QByteArray> or Qt5 QListData* into typed QList<QByteArray> */
QList<QByteArray> unpackParamsToTypedQList(const void *paramsQList) {
    QList<QByteArray> out;
    if (!paramsQList) {
        return out;
    }

    const auto *vecWords = static_cast<const uintptr_t *>(paramsQList);
    if (vecWords[0] != 0 && vecWords[1] >= vecWords[0] && vecWords[2] >= vecWords[1]) {
        const uintptr_t byteDiff = vecWords[1] - vecWords[0];
        if ((byteDiff % sizeof(QByteArray)) == 0) {
            const size_t count = byteDiff / sizeof(QByteArray);
            if (count >= 1 && count <= 16) {
                const auto *elems = reinterpret_cast<const QByteArray *>(vecWords[0]);
                for (size_t i = 0; i < count; ++i) {
                    out.append(elems[i]);
                }
                return out;
            }
        }
    }

    const void *rawD = *static_cast<void *const *>(paramsQList);
    if (rawD != nullptr) {
        const auto *bytes = static_cast<const char *>(rawD);
        const int countAt04 = *reinterpret_cast<const int *>(bytes + 0x04);
        const ptrdiff_t offsetAt10 = *reinterpret_cast<const ptrdiff_t *>(bytes + 0x10);
        if (countAt04 > 0 && countAt04 <= 16 && offsetAt10 >= 0 && offsetAt10 <= 0x100) {
            const auto *elems = reinterpret_cast<const QByteArray *>(bytes + offsetAt10);
            for (int i = 0; i < countAt04; ++i) {
                out.append(elems[i]);
            }
            return out;
        }

        const int countAt20 = *reinterpret_cast<const int *>(bytes + 0x20);
        if (countAt20 > 0 && countAt20 <= 16) {
            const auto *elems = *reinterpret_cast<QByteArray *const *>(bytes + 0x80);
            if (elems != nullptr) {
                for (int i = 0; i < countAt20; ++i) {
                    out.append(elems[i]);
                }
            }
        }
    }
    return out;
}

std::string extractParentDirectory(const std::string &filePath) {
    const size_t lastSlash = filePath.find_last_of("/\\");
    if (lastSlash == std::string::npos) {
        return ".";
    }
    if (lastSlash == 0) {
        return filePath.substr(0, 1);
    }
    return filePath.substr(0, lastSlash);
}

} // namespace

/* ============================================================================
 * CMtkLiveCryptoEngine & CSpreadtrumLiveCryptoEngine Adapters
 * ============================================================================ */

CMtkLiveCryptoEngine::CMtkLiveCryptoEngine(
    std::shared_ptr<IDeviceExtractionSource> source)
    : CDeviceCryptoEngine()
    , m_source(std::move(source))
    , m_currentTeeType(ANDROID_TEE_TRUSTEDCORE_2) {
}

void CMtkLiveCryptoEngine::setCurrentTeeType(int teeType) {
    m_currentTeeType = teeType;
    m_json.insert(QString::fromLatin1("type"), QJsonValue(teeType));
}

void CMtkLiveCryptoEngine::extractRpmb() {
    if (!m_source) {
        return;
    }
    const QByteArray rpmbBytes = m_source->mtkReadRpmb();
    if (!rpmbBytes.isEmpty()) {
        m_json.insert(QString::fromLatin1("rpmb"),
                      QJsonValue(QString::fromUtf8(rpmbBytes.toHex())));
    }
}

QByteArray *CMtkLiveCryptoEngine::deriveFromDevice(QByteArray *out,
                                                   uint32_t algoId,
                                                   const void *paramsQList) {
    if (!out) {
        return nullptr;
    }
    if (!m_source) {
        *out = QByteArray();
        return out;
    }
    *out = m_source->mtkDeriveKey(algoId, unpackParamsToTypedQList(paramsQList));
    return out;
}

CSpreadtrumLiveCryptoEngine::CSpreadtrumLiveCryptoEngine(
    std::shared_ptr<IDeviceExtractionSource> source)
    : CDeviceCryptoEngine()
    , m_source(std::move(source)) {
}

QByteArray *CSpreadtrumLiveCryptoEngine::deriveFromDevice(QByteArray *out,
                                                          uint32_t algoId,
                                                          const void *paramsQList) {
    if (!out) {
        return nullptr;
    }
    if (algoId != UNISOC_CRYPTO_ENGINE_KEY_TYPE) {
        qWarning() << "Unsupported key type: " << static_cast<int>(algoId);
        *out = QByteArray();
        return out;
    }
    if (!m_source) {
        qWarning() << "No device for key derivation";
        *out = QByteArray();
        return out;
    }
    *out = m_source->spreadtrumDeriveKey(algoId, unpackParamsToTypedQList(paramsQList));
    return out;
}

/* ============================================================================
 * CHardwareKeyManager Implementation
 * ============================================================================ */

CHardwareKeyManager::CHardwareKeyManager(const std::vector<QString> &imageFilePaths,
                                         DecryptProbeCallback probeCallback)
    : m_imageFilePaths(imageFilePaths)
    , m_encryptionState(0)
    , m_cryptoEngine(nullptr)
    , m_probeCallback(std::move(probeCallback)) {
}

void CHardwareKeyManager::setImageFilePaths(const std::vector<QString> &paths) {
    m_imageFilePaths = paths;
}

bool CHardwareKeyManager::invokeDecryptProbe(
    const std::shared_ptr<CPhysicalCryptoEngine> &engine) {
    m_cryptoEngine = engine;
    if (!m_probeCallback) {
        return false;
    }
    return m_probeCallback(engine);
}

/* [VA: 0x1403b7930 | MOBILeditForensic.exe.c:599188 | FUN_1403b7930]
 * Reconstructed: qunlocking::CHardwareKeyManager::extractDeviceKeys
 *   (EVIDENCE: structs.h §7 alias HardwareKeyManager_extractDeviceKeys)
 * Original unit: HardwareKeyManager.cpp (QMessageLogger line 0x22 = 34)
 *
 * Dispatches live hardware key extraction across the 3 supported SoC device families:
 *   1. MediaTek (`CMtkSource`)          -> `CMtkLiveCryptoEngine` + `probeMtkKeys`
 *   2. Spreadtrum (`CSpreadtrumSource`) -> `CSpreadtrumLiveCryptoEngine` + `probeSpreadtrumKeys`
 *   3. Kirin (`CDeviceSource`)          -> `CKirinLiveCryptoEngine` + `probeKirinKeys`
 *   4. Anything else                    -> `qWarning() << "Keys extraction is not supported";`
 */
bool CHardwareKeyManager::extractDeviceKeys(
    const std::shared_ptr<IDeviceExtractionSource> &source) {
    if (!source) {
        /* HardwareKeyManager.cpp:34 (0x22) */
        qWarning() << "Keys extraction is not supported";
        return false;
    }

    switch (source->sourceKind()) {
    case EDeviceSourceKind::MediaTekBrom: {
        auto mtkEngine = std::make_shared<CMtkLiveCryptoEngine>(source);
        return probeMtkKeys(mtkEngine);
    }
    case EDeviceSourceKind::UnisocSpreadtrum: {
        auto spdEngine = std::make_shared<CSpreadtrumLiveCryptoEngine>(source);
        return probeSpreadtrumKeys(spdEngine);
    }
    case EDeviceSourceKind::KirinFastboot: {
        auto kirinEngine = std::make_shared<CKirinLiveCryptoEngine>(
            source->fastbootTransport());
        return probeKirinKeys(kirinEngine);
    }
    default:
        /* HardwareKeyManager.cpp:34 (0x22) */
        qWarning() << "Keys extraction is not supported";
        return false;
    }
}

/* [VA: 0x1403b7ea0 | MOBILeditForensic.exe.c:599535 | FUN_1403b7ea0]
 * Reconstructed: qunlocking::CHardwareKeyManager::probeSpreadtrumKeys
 * Original unit: HardwareKeyManager.cpp
 */
bool CHardwareKeyManager::probeSpreadtrumKeys(
    const std::shared_ptr<CSpreadtrumLiveCryptoEngine> &engine) {
    if (!engine) {
        return false;
    }
    return invokeDecryptProbe(engine);
}

/* [VA: 0x1403b7f80 | MOBILeditForensic.exe.c:599598 | FUN_1403b7f80]
 * Reconstructed: qunlocking::CHardwareKeyManager::probeKirinKeys
 * Original unit: HardwareKeyManager.cpp
 *
 * Exact 6-step Kirin FBE2 / UFS inline-crypto probing state machine (`iVar11 = 0..5`):
 *   - Attempt 0: default engine (TrustedCore v1 / FDE / FBE v1)
 *   - If fail & i==0 -> setFbe2Flag(true), i=1 (Attempt 1: FBE2 CA master key mode)
 *   - If fail & i==1 -> setFbe2Flag(false), setUfsKeysAlgorithm(0), extractUfsMasterAndSlotKeys(0), i=2
 *                       (Attempt 2: UFS slot table 0, AES-ECB unwrap)
 *   - If fail & i==2 -> setUfsKeysAlgorithm(1), i=3
 *                       (Attempt 3: UFS slot table 0, AES-CBC unwrap)
 *   - If fail & i==3 -> setUfsKeysAlgorithm(0), extractUfsMasterAndSlotKeys(1), i=4
 *                       (Attempt 4: UFS slot table 1, AES-ECB unwrap)
 *   - If fail & i==4 -> setUfsKeysAlgorithm(1), i=5
 *                       (Attempt 5: UFS slot table 1, AES-CBC unwrap)
 *   - If fail & i==5 -> i=6 > 5 -> return false.
 */
bool CHardwareKeyManager::probeKirinKeys(
    const std::shared_ptr<CKirinLiveCryptoEngine> &engine) {
    if (!engine) {
        return false;
    }

    int step = 0;
    for (;;) {
        if (invokeDecryptProbe(engine)) {
            return true;
        }

        if (step == 0) {
            engine->setFbe2Flag(true);
            step = 1;
            continue;
        }
        if (step == 1) {
            engine->setFbe2Flag(false);
            engine->setUfsKeysAlgorithm(0);
            engine->extractUfsMasterAndSlotKeys(0);
            step = 2;
            continue;
        }
        if (step == 2) {
            engine->setUfsKeysAlgorithm(1);
        } else if (step == 3) {
            engine->setUfsKeysAlgorithm(0);
            engine->extractUfsMasterAndSlotKeys(1);
            step = 4;
            continue;
        } else if (step == 4) {
            engine->setUfsKeysAlgorithm(1);
        }

        ++step;
        if (step > 5) {
            return false;
        }
    }
}

/* [VA: 0x1403b8190 | MOBILeditForensic.exe.c:599749 | FUN_1403b8190]
 * Reconstructed: qunlocking::CHardwareKeyManager::probeMtkKeys
 * Original unit: HardwareKeyManager.cpp
 *
 * Extracts raw RPMB partition first, then iterates through the exact 7 MediaTek
 * TEE types packed in `local_48..local_30`: `{6, 2, 3, 4, 5, 7, 9}`.
 */
bool CHardwareKeyManager::probeMtkKeys(
    const std::shared_ptr<CMtkLiveCryptoEngine> &engine) {
    if (!engine) {
        return false;
    }

    engine->extractRpmb();

    static constexpr int kMtkTeeProbeOrder[7] = {
        ANDROID_TEE_NONE_6,           /* 6 */
        ANDROID_TEE_TRUSTEDCORE_2,    /* 2 */
        ANDROID_TEE_SOTER,            /* 3 */
        ANDROID_TEE_TRUSTKERNEL_T6,   /* 4 */
        ANDROID_TEE_TRUSTONIC_KINIBI, /* 5 */
        ANDROID_TEE_FUCHSIA_OPTEE,    /* 7 */
        ANDROID_TEE_SAMSUNG_TEEGRIS   /* 9 */
    };

    for (int teeType : kMtkTeeProbeOrder) {
        engine->setCurrentTeeType(teeType);
        if (invokeDecryptProbe(engine)) {
            return true;
        }
    }

    return false;
}

/* [VA: 0x1403b8360 | MOBILeditForensic.exe.c:599887 | FUN_1403b8360]
 * Reconstructed: qunlocking::CHardwareKeyManager::resolveKeysJsonPath
 * Original unit: HardwareKeyManager.cpp
 */
QString CHardwareKeyManager::resolveKeysJsonPath() const {
    if (m_imageFilePaths.empty() || m_imageFilePaths.front().isEmpty()) {
        throw std::runtime_error("Cannot get path to keys.json");
    }

    const std::string firstPath = m_imageFilePaths.front().toUtf8().constData();
    std::string dir = extractParentDirectory(firstPath);
    if (!dir.empty() && dir.back() != '/' && dir.back() != '\\') {
        dir.push_back('/');
    }
    dir += "keys.json";
    return QString::fromUtf8(dir.c_str(), static_cast<int>(dir.size()));
}

/* [VA: 0x1403b8590 | MOBILeditForensic.exe.c:599970 | FUN_1403b8590]
 * Reconstructed: qunlocking::CHardwareKeyManager::hasRequiredCryptoKeys
 * Original unit: HardwareKeyManager.cpp
 */
bool CHardwareKeyManager::hasRequiredCryptoKeys() const {
    if (m_encryptionState == 1) {
        return true;
    }
    if (!m_cryptoEngine) {
        return false;
    }
    return m_cryptoEngine->hasEngineData();
}

/* [VA: 0x1403b8640 | MOBILeditForensic.exe.c:600022 | FUN_1403b8640]
 * Reconstructed: qunlocking::CHardwareKeyManager::isCryptoEngineInitialized
 * Original unit: HardwareKeyManager.cpp
 */
bool CHardwareKeyManager::isCryptoEngineInitialized() const {
    if (!m_cryptoEngine) {
        return false;
    }
    return m_cryptoEngine->isInitialized();
}

/* [VA: 0x1403b86c0 | MOBILeditForensic.exe.c:600059 | FUN_1403b86c0]
 * [VA: 0x1403b86d0 | MOBILeditForensic.exe.c:600068 | FUN_1403b86d0]
 * Reconstructed: qunlocking::CHardwareKeyManager::saveKeysJson
 *   (EVIDENCE: structs.h §7 alias HardwareKeyManager_saveKeysJson)
 * Original unit: HardwareKeyManager.cpp (QMessageLogger lines 0x2a = 42, 0x31 = 49)
 *
 * Checks that `m_cryptoEngine` is a live `CDeviceCryptoEngine` with
 * `isCompatibleEngine() == true` (otherwise logs `"Incompatible crypto engine"`),
 * serializes `m_cryptoEngine->toJson(&jsonBytes)`, and writes to `keys.json`
 * (logging `"Cannot save crypto engine keys"` on failure).
 */
bool CHardwareKeyManager::saveKeysJson() const {
    auto *deviceEngine = dynamic_cast<CDeviceCryptoEngine *>(m_cryptoEngine.get());
    if (!deviceEngine || !deviceEngine->isCompatibleEngine()) {
        /* HardwareKeyManager.cpp:42 (0x2a) */
        qWarning() << "Incompatible crypto engine";
        return false;
    }

    const QString targetPath = resolveKeysJsonPath();
    const QByteArray utf8Path = targetPath.toUtf8();

    std::ofstream outFile(utf8Path.constData(),
                          std::ios::out | std::ios::binary | std::ios::trunc);
    bool writeFailed = true;
    if (outFile.is_open()) {
        QByteArray jsonBytes;
        m_cryptoEngine->toJson(&jsonBytes);
        outFile.write(jsonBytes.constData(),
                      static_cast<std::streamsize>(jsonBytes.size()));
        if (outFile.good()) {
            writeFailed = false;
        }
    }

    if (writeFailed) {
        /* HardwareKeyManager.cpp:49 (0x31) */
        qWarning() << "Cannot save crypto engine keys";
        return false;
    }

    return true;
}

/* [VA: 0x1403b8900 | MOBILeditForensic.exe.c:600188 | FUN_1403b8900]
 * Reconstructed: qunlocking::CHardwareKeyManager::loadKeysJson
 * Original unit: HardwareKeyManager.cpp
 *
 * Reads `keys.json` from `resolveKeysJsonPath()` (defaulting to empty QByteArray
 * if the file does not exist yet), constructs an offline `CPhysicalCryptoEngine`
 * via `FUN_1403e7ad0`, and installs it into `m_cryptoEngine`.
 */
bool CHardwareKeyManager::loadKeysJson() {
    const QString targetPath = resolveKeysJsonPath();
    const QByteArray utf8Path = targetPath.toUtf8();

    QByteArray rawJson;
    std::ifstream inFile(utf8Path.constData(), std::ios::in | std::ios::binary);
    const bool fileOpened = inFile.is_open();
    if (fileOpened) {
        inFile.seekg(0, std::ios::end);
        const std::streamoff fileSize = inFile.tellg();
        if (fileSize > 0) {
            inFile.seekg(0, std::ios::beg);
            rawJson.resize(static_cast<int>(fileSize));
            inFile.read(rawJson.data(), static_cast<std::streamsize>(fileSize));
        }
    }

    m_cryptoEngine = CDeviceCryptoEngine::createPhysicalFromJsonBytes(rawJson);
    return fileOpened;
}

} // namespace qunlocking
