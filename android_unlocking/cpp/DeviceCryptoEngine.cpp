/*
 * DeviceCryptoEngine.cpp
 * Reconstructed C++17 implementation for CDeviceCryptoEngine and offline JSON
 * reload constructor (FUN_1403e7a30, FUN_1403e7ad0, FUN_1403e7b80).
 *
 * Original unit:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\CryptoEngine.cpp
 * Carved source:
 *   ../src/13_soc_hardware_key_manager_and_kirin.c (lines 9669..9760)
 *
 * VA Ledger (100% accounted):
 *   - 0x1403e7a30 (FUN_1403e7a30): CDeviceCryptoEngine::CDeviceCryptoEngine
 *   - 0x1403e7ad0 (FUN_1403e7ad0): CDeviceCryptoEngine::createPhysicalFromJsonBytes
 *   - 0x1403e7b80 (FUN_1403e7b80): CDeviceCryptoEngine::deriveAndCache / deriveHardwareKey
 */

#include "qunlocking/device_crypto_engine.h"
#include "../include/android_unlocking_structs.h"

#include <cstring>
#include <vector>

namespace qunlocking {

namespace {

/* Normalizes `paramsQList` (which may be `&QList<QByteArray>` wrapping a 3-pointer
 * `std::vector<QByteArray>`, or a raw Qt5 `QListData**`, or nullptr) into the
 * exact 0x90-byte `{+0x20: int count, +0x80: const QByteArray *elements}` layout
 * read by `CPhysicalCryptoEngine::buildAlgoCacheKey` in `CryptoEngine.cpp`! */
struct NormalizedCryptoListAdapter {
    uint8_t                  rawLayout[0x90]{};
    const void              *layoutPtr = nullptr;
    std::vector<QByteArray>  items;

    explicit NormalizedCryptoListAdapter(const void *paramsQList) {
        if (!paramsQList) {
            layoutPtr = nullptr;
            return;
        }
        const auto *vecWords = static_cast<const uintptr_t *>(paramsQList);
        if (vecWords[0] != 0 && vecWords[1] >= vecWords[0] && vecWords[2] >= vecWords[1]) {
            const uintptr_t byteDiff = vecWords[1] - vecWords[0];
            if ((byteDiff % sizeof(QByteArray)) == 0) {
                const size_t cnt = byteDiff / sizeof(QByteArray);
                if (cnt >= 1 && cnt <= 16) {
                    const auto *elems = reinterpret_cast<const QByteArray *>(vecWords[0]);
                    items.assign(elems, elems + cnt);
                }
            }
        } else {
            const void *rawD = *static_cast<void *const *>(paramsQList);
            if (rawD != nullptr) {
                const auto *bytes = static_cast<const char *>(rawD);
                const int countAt04 = *reinterpret_cast<const int *>(bytes + 0x04);
                const ptrdiff_t offsetAt10 = *reinterpret_cast<const ptrdiff_t *>(bytes + 0x10);
                if (countAt04 > 0 && countAt04 <= 16 && offsetAt10 >= 0 && offsetAt10 <= 0x100) {
                    const auto *elems = reinterpret_cast<const QByteArray *>(bytes + offsetAt10);
                    items.assign(elems, elems + countAt04);
                }
            }
        }

        if (!items.empty()) {
            const int cnt = static_cast<int>(items.size());
            const QByteArray *dataPtr = items.data();
            std::memcpy(rawLayout + 0x20, &cnt, sizeof(cnt));
            std::memcpy(rawLayout + 0x80, &dataPtr, sizeof(dataPtr));
            layoutPtr = rawLayout;
        }
    }

    const void *ptr() const noexcept { return &layoutPtr; }
};

/* Concrete offline CPhysicalCryptoEngine created from `keys.json` bytes by
 * FUN_1403e7ad0 (CHardwareKeyManager::loadKeysJson / FUN_1403b8900). */
class CLoadedPhysicalCryptoEngine final : public CPhysicalCryptoEngine {
public:
    /* [VA: 0x1403e7ad0 | MOBILeditForensic.exe.c:634557 | FUN_1403e7ad0]
     * Reconstructed: qunlocking::CPhysicalCryptoEngine::CPhysicalCryptoEngine(const QByteArray&)
     * Original unit: CryptoEngine.cpp
     */
    explicit CLoadedPhysicalCryptoEngine(const QByteArray &jsonBytes) {
        m_isInitialized = 0;
        QJsonDocument doc = QJsonDocument::fromJson(jsonBytes, nullptr);
        m_json = doc.object();
    }

    ~CLoadedPhysicalCryptoEngine() override = default;

    QByteArray *deriveHardwareKey(QByteArray *out, uint32_t algoId,
                                  const void *paramsQList) override {
        NormalizedCryptoListAdapter norm(paramsQList);
        return CPhysicalCryptoEngine::deriveHardwareKey(out, algoId, norm.ptr());
    }

    int getDefaultTeeType() const override {
        return m_json.value("type").toInt(0);
    }
};

} // namespace

/* [VA: 0x1403e7a30 | MOBILeditForensic.exe.c:634536 | FUN_1403e7a30]
 * Reconstructed: qunlocking::CDeviceCryptoEngine::CDeviceCryptoEngine
 * Original unit: CryptoEngine.cpp
 *
 * Initializes base CPhysicalCryptoEngine (m_json = {}, m_isInitialized = 0)
 * and inserts `"version": 1` so buildAlgoCacheKey() prepends 4-byte LE hex of algoId.
 */
CDeviceCryptoEngine::CDeviceCryptoEngine() {
    m_isInitialized = 0;
    m_json.insert(QString::fromLatin1("version"), QJsonValue(1));
}

/* [VA: 0x1403e7ad0 | MOBILeditForensic.exe.c:634557 | FUN_1403e7ad0]
 * Reconstructed: qunlocking::CDeviceCryptoEngine::createPhysicalFromJsonBytes
 * Original unit: CryptoEngine.cpp
 */
std::shared_ptr<CPhysicalCryptoEngine>
CDeviceCryptoEngine::createPhysicalFromJsonBytes(const QByteArray &jsonBytes) {
    return std::make_shared<CLoadedPhysicalCryptoEngine>(jsonBytes);
}

/* [VA: 0x1403e7b80 | MOBILeditForensic.exe.c:634579 | FUN_1403e7b80]
 * Reconstructed: qunlocking::CDeviceCryptoEngine::deriveAndCache
 *   (vtbl slot [0] +0x00 deriveHardwareKey)
 * Original unit: CryptoEngine.cpp
 *
 * Invokes virtual vft[+0x18] deriveFromDevice(out, algoId, paramsQList).
 * If the derived key is non-empty, inserts `<cacheKey>: <hex(derivedKey)>`
 * into `m_json["crypto_engine"]` and writes the updated map back into `m_json`.
 */
QByteArray *CDeviceCryptoEngine::deriveAndCache(QByteArray *out,
                                                uint32_t algoId,
                                                const void *paramsQList) {
    if (!out) {
        return nullptr;
    }

    deriveFromDevice(out, algoId, paramsQList);

    if (!out->isEmpty()) {
        QJsonObject engineObj = m_json.value("crypto_engine").toObject();

        QString cacheKey;
        NormalizedCryptoListAdapter norm(paramsQList);
        buildAlgoCacheKey(&cacheKey, algoId, norm.ptr());

        QString hexValue = QString::fromUtf8(out->toHex());
        engineObj.insert(cacheKey, QJsonValue(hexValue));
        m_json.insert(QString::fromLatin1("crypto_engine"), QJsonValue(engineObj));
    }

    return out;
}

QByteArray *CDeviceCryptoEngine::deriveHardwareKey(QByteArray *out,
                                                   uint32_t algoId,
                                                   const void *paramsQList) {
    return deriveAndCache(out, algoId, paramsQList);
}

} // namespace qunlocking
