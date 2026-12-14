/*
 * CryptoEngine.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\CryptoEngine.cpp
 * Nguồn tái tạo: ../src/01_crypto_engine_and_platform.c (13/28 hàm; 15 hàm còn lại
 *   thuộc AndroidDecryptPlatform.cpp — xem tệp đó).
 * Subsystem: CPhysicalCryptoEngine JSON Hardware Oracle (Kirin subclass).
 * Style: xem STYLE_GUIDE.md. Trung thành hành vi + layout; idiom MSVC/Qt được
 *   viết lại dạng C++ (RAII) nhưng giữ nguyên control flow, hằng số và literal.
 *
 * Bằng chứng layout: ../include/android_unlocking_structs.h §1A + §7 (aliases).
 */

#include "qunlocking/crypto_engine.h"

/* ext khai báo cho FUN_1403e7960 (UFS unwrap — chưa carve trong tập REA) */
void FUN_1403e7960(QByteArray *out, unsigned useMasterKey,
                   const MsvcStdString *ufsKeys, const MsvcStdString *ufsMasterKey,
                   const uint8_t iv[16], unsigned tail);

namespace qunlocking {

/* ============================================================================
 * [VA: 0x1403de2d0 | MOBILeditForensic.exe.c:628041 | FUN_1403de2d0]
 * Reconstructed: qunlocking::CKirinCryptoEngine::CKirinCryptoEngine (ctor)
 * Original unit: CryptoEngine.cpp (Ghidra gán vftable = qunlocking::CKirinCryptoEngine::vftable)
 * Evidence: android_unlocking_structs.h ("CKirinCryptoEngine ctor")
 *
 * Ghidra thân hàm:
 *   +0x00 vftable = CKirinCryptoEngine::vftable
 *   +0x20/+0x28 = 0; nếu ctrl (param_2[1]) != 0 → LOCK(); *(int*)(ctrl+8) += 1; UNLOCK()
 *                (atomic tăng _Uses của shared_ptr source)
 *   +0x20 = param_2[0]; +0x28 = param_2[1]        (copy con trỏ shared_ptr)
 *   +0x30 = QByteArray::QByteArray(...)            (default-construct, rỗng)
 *   Cuối hàm: giải phóng chính param_2 (shared_ptr tham trị):
 *     --_Uses; nếu còn 1 → ctrl->vft[0]() (destroy object);
 *     --_Weak (ctrl+0xC); nếu còn 1 → ctrl->vft[1]() (dispose control block).
 * ============================================================================ */
CKirinCryptoEngine::CKirinCryptoEngine(std::shared_ptr<CPhysicalCryptoEngine> engine)
    : m_wrappedEngine(nullptr)
{
    /* vftable (+0x00) do compiler gán — Ghidra: qunlocking::CKirinCryptoEngine::vftable */
    m_wrappedEngine = engine;   /* copy-ctor shared_ptr: atomic _Uses++ tại ctrl+0x08 */
    /* m_scratchBuffer (+0x30): QByteArray() mặc định — rỗng.
     * INFERRED: bộ đệm dữ liệu phái sinh Kirin, nội dung gán ở nơi khác. */
}   /* dtor của tham trị `engine` = khối giải phóng cuối hàm trong Ghidra */

QByteArray &CKirinCryptoEngine::kirinScratchBuffer()
{
    return m_scratchBuffer;   /* +0x30 */
}

/* ============================================================================
 * [VA: 0x1403e7d20 | MOBILeditForensic.exe.c:634630 | FUN_1403e7d20]
 * Reconstructed: qunlocking::CPhysicalCryptoEngine::deriveFromJsonMap
 *   = vft slot [0] +0x00 deriveHardwareKey  (EVIDENCE: structs.h §7 alias
 *     CPhysicalCryptoEngine_deriveFromJsonMap)
 * Original unit: CryptoEngine.cpp
 *
 * Ghidra: json.value("crypto_engine").toObject() → FUN_1403e8590 dựng cache-key
 *   → value(cacheKey).toString().toUtf8() → QByteArray::fromHex → trả param_2 (out).
 * ============================================================================ */
QByteArray *CPhysicalCryptoEngine::deriveHardwareKey(QByteArray *out,
                                                     uint32_t algoId,
                                                     const void *paramsQList)
{
    QJsonObject engineMap = m_json.value("crypto_engine").toObject();

    QString cacheKey;
    buildAlgoCacheKey(&cacheKey, algoId, paramsQList);      /* FUN_1403e8590 */

    QString hexValue = engineMap.value(cacheKey).toString();
    *out = QByteArray::fromHex(hexValue.toUtf8());
    return out;
}

/* ============================================================================
 * [VA: 0x1403e7e60 | MOBILeditForensic.exe.c:634666 | FUN_1403e7e60]
 * Reconstructed: qunlocking::CPhysicalCryptoEngine::getExtraDataRpmbOrUfs
 *   (EVIDENCE: structs.h §7 alias CPhysicalCryptoEngine_getExtraDataRpmbOrUfs)
 * Original unit: CryptoEngine.cpp  (QMessageLogger line 106 & 121 — xem qWarning)
 *
 * JSON schema (structs.h §1A):
 *   teeType 1 (Kirin):            request 0 → "ufs_keys"+"ufs_master_key"
 *                                              +"ufs_keys_algorithm" unwrap;
 *                                 request 1 → "fbe2_ca_mk" (bool)
 *   teeType {2,3,4,7} (MTK/MTKv2/TEEGRIS/OPTEE?): request 0 → "rpmb"
 *   khác → QVariant() mặc định.
 * ============================================================================ */
QVariant *CPhysicalCryptoEngine::getExtraData(QVariant *out, int request) const
{
    const int teeType = const_cast<CPhysicalCryptoEngine *>(this)->getTeeType();   /* Ghidra duplicte phần chèn "type" mặc định */

    if (teeType == 1) {
        /* ---- Kirin (SOC_PLATFORM_HISILICON_KIRIN) ---- */
        if (request == 0) {
            /* ufs_keys / ufs_master_key: hex string -> std::string */
            MsvcStdString ufsKeys =
                QByteArray::fromHex(m_json.value("ufs_keys").toString().toUtf8())
                    .toStdString();
            MsvcStdString ufsMasterKey =
                QByteArray::fromHex(m_json.value("ufs_master_key").toString().toUtf8())
                    .toStdString();

            if (ufsKeys.size != 0 && ufsMasterKey.size != 0) {
                const int unwrapAlgo =
                    m_json.value("ufs_keys_algorithm").toInt(0);   /* 0 | 1 */

                /* structs.h §1A: IV 0x123456789abcdef0... — byte LE của
                 * local_f8 = 0xf0debc9a78563412 và uStack_f0 = 0xcda9876543210201. */
                static const uint8_t kUnwrapIv[16] = {
                    0x12, 0x34, 0x56, 0x78, 0x9a, 0xbc, 0xde, 0xf0,
                    0x01, 0x02, 0x21, 0x43, 0x65, 0x87, 0xa9, 0xcd
                };

                /* ext: FUN_1403e7960 — UFS inline-unwrap AES-GCM/CBC
                 * (out QByteArray, dùng master-key flag, 2 chuỗi nguồn, IV, 0). */
                QByteArray unwrapped;
                FUN_1403e7960(&unwrapped,
                             unwrapAlgo == 1 ? 1u : 0u,
                             &ufsKeys, &ufsMasterKey, kUnwrapIv, 0);

                if (!unwrapped.isEmpty()) {   /* Ghidra: *(int*)(data+4) != 0 */
                    *out = QVariant(unwrapped);
                    return out;
                }
                /* rỗng → rơi xuống QVariant() mặc định (LAB_1403e84b9) */
            }
        }
        else if (request == 1) {
            *out = QVariant(m_json.value("fbe2_ca_mk").toBool(false));
            return out;
        }
        else {
            /* QMessageLogger — CryptoEngine.cpp:106 (QtMsgType 2 = qWarning) */
            qWarning() << "Unsupported extra data: " << request;
        }
    }
    else if (teeType == 2 || teeType == 3 || teeType == 4 || teeType == 7) {
        /* ---- MediaTek/TEEGRIS/OPTEE-family: raw RPMB partition image ---- */
        if (request == 0) {
            *out = QVariant(
                QByteArray::fromHex(m_json.value("rpmb").toString().toUtf8()));
            return out;
        }
        /* QMessageLogger — CryptoEngine.cpp:121 (QtMsgType 2 = qWarning) */
        qWarning() << "Unsupported extra data: " << request;
    }

    *out = QVariant();   /* LAB_1403e84b9 — QVariant mặc định */
    return out;
}

/* ============================================================================
 * [VA: 0x1403e84e0 | MOBILeditForensic.exe.c:634879 | FUN_1403e84e0]
 * Reconstructed: qunlocking::CPhysicalCryptoEngine::getKeysJsonArray
 * Original unit: CryptoEngine.cpp
 * Ghidra: json.value("keys") → QJsonValue::toArray(). structs.h §1A: "keys": [...]
 *   = aux key array.
 * ============================================================================ */
const QJsonValue *CPhysicalCryptoEngine::readKeysJsonArray() const
{
    static const QJsonArray keysArray =
        m_json.value("keys").toArray();   /* Ghidra: QJsonValue::toArray(this) */
    return reinterpret_cast<const QJsonValue *>(&keysArray);
}

/* ============================================================================
 * [VA: 0x1403e8560 | MOBILeditForensic.exe.c:634897 | FUN_1403e8560]
 * Reconstructed: qunlocking::CPhysicalCryptoEngine::hasEngineData
 * Ghidra: return !QJsonObject::isEmpty(json @ +0x08).
 * ============================================================================ */
bool CPhysicalCryptoEngine::hasEngineData() const
{
    return !m_json.isEmpty();
}

/* ============================================================================
 * [VA: 0x1403e8580 | MOBILeditForensic.exe.c:634908 | FUN_1403e8580]
 * UNKNOWN: trả 0 — thunk/default value, không thấy lời gọi trong 11 tệp carved.
 * ============================================================================ */
static int cryptoEngineStubZero(void)
{
    return 0;
}

/* ============================================================================
 * [VA: 0x1403e8590 | MOBILeditForensic.exe.c:634916 | FUN_1403e8590]
 * Reconstructed: qunlocking::CPhysicalCryptoEngine::buildAlgoCacheKey
 * Original unit: CryptoEngine.cpp
 * structs.h §1A: "version": 1 — Prepends 4-byte LE hex of algo_id.
 *
 * Ghidra:
 *   out = QString() mặc định
 *   version = json.value("version").toInt(0)
 *   if version > 0: out->append(QByteArray((char*)&algoId, 4).toHex())
 *   lặp list: out->append(element.toHex())   (element = QByteArray 8 byte)
 * INFERRED/UNKNOWN: layout QListData trong Ghidra (count tại d+0x20, base tại
 *   d+0x80) không khớp QListData Qt5 chuẩn — giữ nguyên đọc thô + comment.
 * ============================================================================ */
QString *CPhysicalCryptoEngine::buildAlgoCacheKey(QString *out,
                                                  uint32_t algoId,
                                                  const void *paramsQList) const
{
    /* Ghidra: QString::QString(param_2) — out default-construct tại caller slot */
    const int version = m_json.value("version").toInt(0);
    if (version > 0) {
        /* 4-byte LE hex của algo_id (structs.h: "Prepends 4-byte LE hex of algo_id") */
        QByteArray algoBytes(reinterpret_cast<const char *>(&algoId), 4);
        out->append(QString::fromUtf8(algoBytes.toHex()));
    }

    /* Lặp qua QList<QByteArray> params:
     * Ghidra: lVar1 = *param_4; count = *(int*)(lVar1+4)?? base = *(lVar1+0x10)??
     *   bước 8 byte/element → element là QByteArray.
     * UNKNOWN: offset chính xác trong QListData (Ghidra: +0x20 count, +0x80 base). */
    const QListData *listData =
        *static_cast<QListData *const *>(paramsQList);
    if (listData != nullptr) {
        const char *base =
            reinterpret_cast<const char *>(listData);
        const int count = *reinterpret_cast<const int *>(base + 0x20);
        const QByteArray *elements =
            *reinterpret_cast<QByteArray *const *>(base + 0x80);
        for (int i = 0; i < count; ++i) {
            out->append(QString::fromUtf8(elements[i].toHex()));
        }
    }
    return out;
}

/* ============================================================================
 * [VA: 0x1403e86c0 | MOBILeditForensic.exe.c:634960 | FUN_1403e86c0]
 * Reconstructed: qunlocking::CPhysicalCryptoEngine::isInitialized
 * ============================================================================ */
bool CPhysicalCryptoEngine::isInitialized() const
{
    return m_isInitialized != 0;   /* +0x18 */
}

/* ============================================================================
 * [VA: 0x1403e86d0 | MOBILeditForensic.exe.c:634968 | FUN_1403e86d0]
 * Reconstructed: qunlocking::CPhysicalCryptoEngine::setIsInitialized
 * ============================================================================ */
void CPhysicalCryptoEngine::setIsInitialized(bool value)
{
    m_isInitialized = value ? 1 : 0;   /* +0x18 */
}

/* ============================================================================
 * [VA: 0x1403e86e0 | MOBILeditForensic.exe.c:634977 | FUN_1403e86e0]
 * Reconstructed: qunlocking::CPhysicalCryptoEngine::toJson
 * Ghidra: QJsonDocument(doc, json@+0x08); doc.toJson() → param_2 (out).
 * ============================================================================ */
QByteArray *CPhysicalCryptoEngine::toJson(QByteArray *out) const
{
    QJsonDocument doc(m_json);
    *out = doc.toJson();   /* Qt5 mặc định QJsonDocument::Compact */
    return out;
}

/* ============================================================================
 * [VA: 0x1403e8720 | MOBILeditForensic.exe.c:634993 | FUN_1403e8720]
 * Reconstructed: qunlocking::CPhysicalCryptoEngine::getTeeType
 *   (EVIDENCE: structs.h §7 alias CPhysicalCryptoEngine_getTeeType;
 *    FUN_1403e8720 "Maps directly to EAndroidTeeType")
 * Original unit: CryptoEngine.cpp
 * ============================================================================ */
int CPhysicalCryptoEngine::getTeeType()
{
    if (!m_json.contains("type")) {
        /* Thiếu "type" → chèn mặc định từ vft[2] getDefaultTeeType() */
        m_json.insert("type", QJsonValue(getDefaultTeeType()));
    }
    return m_json.value("type").toInt(0);
}

/* ============================================================================
 * [VA: 0x1403e8830 | MOBILeditForensic.exe.c:635024 | FUN_1403e8830]
 * UNKNOWN: trả 0 — thunk tương tự FUN_1403e8580.
 * ============================================================================ */
static unsigned long long cryptoEngineStubZero8(void)
{
    return 0;
}

/* ============================================================================
 * [VA: 0x1403e8840 | MOBILeditForensic.exe.c:635032 | FUN_1403e8840]
 * Reconstructed: qunlocking::CPhysicalCryptoEngine::clearMsvcStdString
 * Ghidra: if capacity(+0x18) > 0xF → освободить heap block qua header -8;
 *   size(+0x10) = 0; capacity = 0xF; inline_buf[0] = '\0'.
 *   = std::string::clear() trên layout MsvcStdString (common_ghidra_types.h).
 * ============================================================================ */
void CPhysicalCryptoEngine::clearMsvcStdString(MsvcStdString *str)
{
    if (str->u.heap_ptr != nullptr && str->capacity > 0xF) {
        /* ext: operator delete(heap_ptr) — Ghidra kiểm tra block header tại -8 */
    }
    str->size = 0;
    str->capacity = 0xF;
    str->u.inline_buf[0] = '\0';
}

} // namespace qunlocking
