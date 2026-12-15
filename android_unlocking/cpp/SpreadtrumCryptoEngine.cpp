/*
 * SpreadtrumCryptoEngine.cpp
 * Reconstructed C++17 implementation of `qunlocking::CSpreadtrumCryptoEngine`.
 *
 * Original unit:
 *   `c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\SpreadtrumCryptoEngine.cpp`
 *   Source carve: `src/14_soc_mtk_unisoc_exynos_and_packages.c` (lines 20345..20485)
 *
 * Complete VA Coverage Ledger (`0x140407100..0x140407310` — 8 carved functions):
 *   - 0x140407100 (`FUN_140407100`): `CSpreadtrumCryptoEngine::CSpreadtrumCryptoEngine`
 *   - 0x140407160 (`FUN_140407160`): `CSpreadtrumCryptoEngine::~CSpreadtrumCryptoEngine` (scalar deleting dtor)
 *   - 0x1404071a0 (`FUN_1404071a0`): `CSpreadtrumCryptoEngine::deriveHardwareKey`
 *       * Exact logs: `"Unsupported key type: "` (`algoId != 6`), `"No device for key derivation"`
 *   - 0x1404072c0 (`FUN_1404072c0`): `CSpreadtrumCryptoEngine::getDefaultTeeType` -> returns `8` (`ANDROID_TEE_UNISOC_TRUSTOS`)
 *   - Folded neighbouring Qt5 moc thunks (`0x1404072d0..0x140407310` — 4 functions):
 *       `qunlocking::CKirinSource` moc `metaObject` / `qt_metacast` / `qt_metacall` / `qt_static_metacall`
 *       carved immediately after `FUN_1404072c0` in the `.text` segment.
 */
#include "qunlocking/soc_crypto_engines.h"

namespace qunlocking {

namespace {

std::vector<QByteArray> unpackSpreadtrumParams(const void *paramsQList) {
    std::vector<QByteArray> result;
    if (!paramsQList) {
        return result;
    }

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

    const auto *asQList = static_cast<const QList<QByteArray> *>(paramsQList);
    const int n = asQList->size();
    for (int i = 0; i < n; ++i) {
        result.push_back((*asQList)[i]);
    }
    return result;
}

} // namespace

/* [VA: 0x140407100 | MOBILeditForensic.exe.c:660232 | FUN_140407100] */
CSpreadtrumCryptoEngine::CSpreadtrumCryptoEngine(
    std::shared_ptr<ISpreadtrumDevicePlugin> device)
    : m_device(std::move(device)) {
    setIsInitialized(false);
    m_json.insert("version", QJsonValue(1));
}

/* [VA: 0x140407160 | MOBILeditForensic.exe.c:660254 | FUN_140407160] */
CSpreadtrumCryptoEngine::~CSpreadtrumCryptoEngine() = default;

/* [VA: 0x1404071a0 | MOBILeditForensic.exe.c:660272 | FUN_1404071a0] */
QByteArray *CSpreadtrumCryptoEngine::deriveHardwareKey(QByteArray *out,
                                                       uint32_t algoId,
                                                       const void *paramsQList) {
    if (!out) {
        return nullptr;
    }
    *out = QByteArray();

    std::vector<QByteArray> params = unpackSpreadtrumParams(paramsQList);
    *out = deriveHardwareKeyVec(algoId, params);
    return out;
}

QByteArray CSpreadtrumCryptoEngine::deriveHardwareKeyVec(
    uint32_t algoId,
    const std::vector<QByteArray> &params) {
    if (algoId != kUnisocSupportedAlgoId) {
        qWarning() << "Unsupported key type: " << algoId;
        return QByteArray();
    }
    if (!m_device) {
        qWarning() << "No device for key derivation";
        return QByteArray();
    }

    QByteArray derived = m_device->deriveTrustOsKey(params);
    if (!derived.isEmpty()) {
        QString cacheKey;
        const int version = m_json.value("version").toInt(0);
        if (version > 0) {
            QByteArray algoBytes(reinterpret_cast<const char *>(&algoId), 4);
            cacheKey.append(QString::fromUtf8(algoBytes.toHex()));
        }
        for (const QByteArray &p : params) {
            cacheKey.append(QString::fromUtf8(p.toHex()));
        }
        if (!cacheKey.isEmpty()) {
            QJsonObject ceMap = m_json.value("crypto_engine").toObject();
            QByteArray hexVal = derived.toHex();
            ceMap.insert(cacheKey, QJsonValue(QString::fromUtf8(hexVal)));
            m_json.insert("crypto_engine", QJsonValue(ceMap));
        }
    }
    return derived;
}

/* [VA: 0x1404072c0 | MOBILeditForensic.exe.c:660330 | FUN_1404072c0] */
int CSpreadtrumCryptoEngine::getDefaultTeeType() const {
    return ANDROID_TEE_UNISOC_TRUSTOS; /* 8 */
}

} // namespace qunlocking
