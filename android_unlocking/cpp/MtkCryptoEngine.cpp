/*
 * MtkCryptoEngine.cpp
 * Reconstructed C++17 implementation of `qunlocking::CMtkCryptoEngine`.
 *
 * Original unit:
 *   `c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\MTKSource.cpp` / `MtkCryptoEngine.cpp`
 *   Source carve: `src/14_soc_mtk_unisoc_exynos_and_packages.c` (lines 20130..20340)
 *
 * Complete VA Coverage Ledger (`0x140406e40..0x1404070f0` — 6 carved functions):
 *   - 0x140406e40 (`FUN_140406e40`): `CMtkCryptoEngine::CMtkCryptoEngine`
 *   - 0x140406ea0 (`FUN_140406ea0`): `CMtkCryptoEngine::~CMtkCryptoEngine` (scalar deleting dtor)
 *   - 0x140406ee0 (`FUN_140406ee0`): `CMtkCryptoEngine::deriveHardwareKey`
 *   - 0x140406f80 (`FUN_140406f80`): `CMtkCryptoEngine::extractRpmb`
 *   - 0x1404070a0 (`FUN_1404070a0`): `CMtkCryptoEngine::setDefaultTeeType`
 *   - 0x1404070f0 (`FUN_1404070f0`): `CMtkCryptoEngine::getDefaultTeeType`
 */
#include "qunlocking/soc_crypto_engines.h"

namespace qunlocking {

namespace {

class CMtkRpmbCollectorCallback final : public IMtkReadCallback {
public:
    explicit CMtkRpmbCollectorCallback(QByteArray *target) : m_target(target) {}

    bool onDataChunk(const uint8_t *data, size_t size) override {
        if (m_target && data && size > 0) {
            m_target->append(reinterpret_cast<const char *>(data), static_cast<int>(size));
        }
        return true;
    }

private:
    QByteArray *m_target = nullptr;
};

std::vector<QByteArray> unpackQListByteArrayParams(const void *paramsQList) {
    std::vector<QByteArray> result;
    if (!paramsQList) {
        return result;
    }

    /* Case A: pointer to `QList<QByteArray>` from `crypto_engine.h` or raw `QArrayData *`
     * Check magic `pad0C == 'QARY'` (0x51415259) on dereferenced `QArrayData *` vs `QList<QByteArray>`. */
    const auto *asQList = static_cast<const QList<QByteArray> *>(paramsQList);
    const void *firstWord = *reinterpret_cast<const void *const *>(paramsQList);
    if (firstWord != nullptr) {
        const auto *arrHdr = static_cast<const QArrayData *>(firstWord);
        if (arrHdr->pad0C == 0x51415259U || arrHdr == QArrayData::sharedNull()) {
            const int count = arrHdr->size;
            const auto *items = reinterpret_cast<const QByteArray *>(
                reinterpret_cast<const char *>(arrHdr) + arrHdr->offset);
            for (int i = 0; i < count; ++i) {
                result.push_back(items[i]);
            }
            return result;
        }
    }

    const int n = asQList->size();
    for (int i = 0; i < n; ++i) {
        result.push_back((*asQList)[i]);
    }
    return result;
}

QString buildCacheKeyFromVec(const QJsonObject &jsonObj,
                             uint32_t algoId,
                             const std::vector<QByteArray> &params) {
    QString out;
    const int version = jsonObj.value("version").toInt(0);
    if (version > 0) {
        QByteArray algoBytes(reinterpret_cast<const char *>(&algoId), 4);
        out.append(QString::fromUtf8(algoBytes.toHex()));
    }
    for (const QByteArray &p : params) {
        out.append(QString::fromUtf8(p.toHex()));
    }
    return out;
}

void cacheDerivedKeyInJson(QJsonObject *jsonObj,
                           uint32_t algoId,
                           const std::vector<QByteArray> &params,
                           const QByteArray &derivedKey) {
    if (!jsonObj || derivedKey.isEmpty()) {
        return;
    }

    QString cacheKey = buildCacheKeyFromVec(*jsonObj, algoId, params);
    if (cacheKey.isEmpty()) {
        return;
    }

    QJsonObject ceMap = jsonObj->value("crypto_engine").toObject();
    QByteArray hexVal = derivedKey.toHex();
    ceMap.insert(cacheKey, QJsonValue(QString::fromUtf8(hexVal)));
    jsonObj->insert("crypto_engine", QJsonValue(ceMap));
}

} // namespace

/* [VA: 0x140406e40 | MOBILeditForensic.exe.c:660069 | FUN_140406e40] */
CMtkCryptoEngine::CMtkCryptoEngine(std::shared_ptr<IMtkDevicePlugin> device)
    : m_device(std::move(device)),
      m_defaultTeeType(ANDROID_TEE_TRUSTEDCORE_2) /* 2 */ {
    setIsInitialized(false);
    m_json.insert("version", QJsonValue(1));
}

/* [VA: 0x140406ea0 | MOBILeditForensic.exe.c:660092 | FUN_140406ea0] */
CMtkCryptoEngine::~CMtkCryptoEngine() = default;

uint32_t CMtkCryptoEngine::mapMtkKeyAlgo(uint32_t algoId) noexcept {
    switch (algoId) {
    case 0:  return 2U;
    case 2:  return 1U;
    case 3:  return 3U;
    case 4:  return 4U;
    case 5:  return 5U;
    default: return 0U;
    }
}

/* [VA: 0x140406ee0 | MOBILeditForensic.exe.c:660110 | FUN_140406ee0] */
QByteArray *CMtkCryptoEngine::deriveHardwareKey(QByteArray *out,
                                                uint32_t algoId,
                                                const void *paramsQList) {
    if (!out) {
        return nullptr;
    }
    *out = QByteArray();

    std::vector<QByteArray> params = unpackQListByteArrayParams(paramsQList);
    *out = deriveHardwareKeyVec(algoId, params);
    return out;
}

QByteArray CMtkCryptoEngine::deriveHardwareKeyVec(
    uint32_t algoId,
    const std::vector<QByteArray> &params) {
    if (!m_device) {
        qWarning() << "Device is not available";
        return QByteArray();
    }

    const uint32_t mappedType = mapMtkKeyAlgo(algoId);
    if (mappedType == 0U) {
        qWarning() << "Unsupported key type: " << algoId;
        return QByteArray();
    }

    QByteArray derived = m_device->deriveKey(mappedType, params);
    if (!derived.isEmpty()) {
        cacheDerivedKeyInJson(&m_json, algoId, params, derived);
    }
    return derived;
}

/* [VA: 0x140406f80 | MOBILeditForensic.exe.c:660149 | FUN_140406f80] */
bool CMtkCryptoEngine::extractRpmb() {
    if (!m_device) {
        return false;
    }

    QByteArray rawRpmb;
    CMtkRpmbCollectorCallback collector(&rawRpmb);
    /* Region type 1 = eMMC/UFS RPMB partition in MTK BROM/DA plugin */
    if (!m_device->readRegion(1U, &collector) || rawRpmb.isEmpty()) {
        return false;
    }

    QByteArray rpmbHex = rawRpmb.toHex();
    m_json.insert("rpmb", QJsonValue(QString::fromUtf8(rpmbHex)));
    return true;
}

/* [VA: 0x1404070a0 | MOBILeditForensic.exe.c:660208 | FUN_1404070a0] */
void CMtkCryptoEngine::setDefaultTeeType(int teeType) {
    m_defaultTeeType = static_cast<int32_t>(teeType);
    /* Refresh cached `"type"` key in `m_json` so subsequent `getTeeType()` reflects the new default */
    m_json.insert("type", QJsonValue(m_defaultTeeType));
}

/* [VA: 0x1404070f0 | MOBILeditForensic.exe.c:660224 | FUN_1404070f0] */
int CMtkCryptoEngine::getDefaultTeeType() const {
    return static_cast<int>(m_defaultTeeType);
}

} // namespace qunlocking
