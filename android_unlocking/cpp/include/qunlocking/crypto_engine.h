/*
 * crypto_engine.h
 * Reconstructed C++ class declarations for the CPhysicalCryptoEngine JSON hardware
 * oracle, the Kirin crypto-engine subclass, and the 3-platform SoC bridge.
 * Derived via REA (rea-agents@6.7.0 + Ghidra 12.1.4) from MOBILeditForensic.exe
 * (v9.8.0.34378) — see ../include/android_unlocking_structs.h §1A/§1B for the
 * evidence-backed layout (vftable slots, JSON schema, offsets).
 *
 * Original units: qme\src\qunlocking\CryptoEngine.cpp,
 *                 qme\src\qunlocking\AndroidDecryptPlatform.cpp
 */
#ifndef MOBILEDIT_QUNLOCKING_CRYPTO_ENGINE_H
#define MOBILEDIT_QUNLOCKING_CRYPTO_ENGINE_H

#include <stdint.h>
#include <memory>
#include <vector>
#include "../../include/android_unlocking_structs.h"
#include "qunlocking/qt_ghidra_compat.h"

/* ext stand-in: minimal QList<T> — Ghidra renders QList as QArrayData* +
 * inline elements; the real Qt5 QList replaces this when compiling with the
 * original toolchain (STYLE_GUIDE.md §5: fold QArrayData allocate/free
 * loops into QList/std::vector). Remove when compiling against real Qt5. */
template <class T>
class QList {
public:
    QList() = default;
    void append(const T &item) { m_items.push_back(item); }
    int size() const { return static_cast<int>(m_items.size()); }
    bool isEmpty() const { return m_items.empty(); }
    T &operator[](int i) { return m_items[static_cast<size_t>(i)]; }
    const T &operator[](int i) const { return m_items[static_cast<size_t>(i)]; }
private:
    std::vector<T> m_items;
};

namespace qunlocking {

/* ============================================================================
 * CPhysicalCryptoEngine — JSON hardware-oracle base class
 * Evidence: android_unlocking_structs.h §1A (CPhysicalCryptoEngine / Vtbl)
 * vftable slots (CPhysicalCryptoEngineVtbl):
 *   [0] +0x00  deriveHardwareKey(self, out_qbytearray, algo_id, params_qlist)
 *             = FUN_1403e7d20 (CPhysicalCryptoEngine_deriveFromJsonMap)
 *   [1] +0x08  dtor(self, flags)
 *   [2] +0x10  getDefaultTeeType(self)  -> EAndroidTeeType (FUN_1403e8720 đọc "type")
 * Memory layout:
 *   +0x00  const CPhysicalCryptoEngineVtbl *vftable
 *   +0x08  QJsonObject json            (qjson_obj_d — "crypto_engine"/"rpmb"/"ufs_keys")
 *   +0x10  QJsonObject json2           (qjson_obj_o — object thứ 2 nếu có)
 *   +0x18  uint8_t     m_isInitialized (FUN_1403e86c0 / FUN_1403e86d0)
 * ============================================================================ */
class CPhysicalCryptoEngine {
public:
    virtual ~CPhysicalCryptoEngine();                    /* vft [1] +0x08 dtor(self, flags) */

    /* vft [0] +0x00 — FUN_1403e7d20, alias CPhysicalCryptoEngine_deriveFromJsonMap.
     * Tra từ điển JSON "crypto_engine": key = hex(version_prefix + algo_id LE +
     * params) -> value hex -> QByteArray::fromHex. out trả về qua con trỏ.
     * paramsQList: &QList<QByteArray> (slot đầu = QListData* d; Ghidra: *param_4). */
    virtual QByteArray *deriveHardwareKey(QByteArray *out, uint32_t algoId,
                                          const void *paramsQList) = 0;

    /* vft [2] +0x10 — đọc json["type"] (defaultValue = 0); nếu thiếu "type" thì
     * insert QJsonValue(getDefaultTeeType()) rồi đọc lại. FUN_1403e8720 /
     * FUN_1403e8720-equivalents trong FUN_1403e7e60. */
    virtual int getDefaultTeeType() const = 0;

    /* FUN_1403e8720 — alias CPhysicalCryptoEngine_getTeeType (KHÔNG phải vft[2]:
     * hàm này gọi vft[2] khi json thiếu "type", chèn QJsonValue(default) vào json,
     * rồi trả value("type").toInt(0). Ghidra duplicte thân hàm trong FUN_1403e7e60. */
    int getTeeType();

    /* FUN_1403e7e60 — alias CPhysicalCryptoEngine_getExtraDataRpmbOrUfs.
     * request theo platform: {0: rpmb | ufs_keys, 1: fbe2_ca_mk} (xem §1A JSON schema). */
    QVariant *getExtraData(QVariant *out, int request) const;

    /* FUN_1403e84e0 — đọc json["keys"] -> QJsonArray (aux key array). */
    const QJsonValue *readKeysJsonArray() const;

    /* FUN_1403e8560 — !json.isEmpty(): engine map có nội dung hay không. */
    bool hasEngineData() const;

    /* FUN_1403e8590 — dựng cache-key: hex(version) ++ concat(hex(key_blob_i)).
     * paramsQList: &QList<QByteArray> như ở deriveHardwareKey. */
    QString *buildAlgoCacheKey(QString *out, uint32_t algoId,
                              const void *paramsQList) const;

    /* FUN_1403e86c0 / FUN_1403e86d0 — getter/setter m_isInitialized (+0x18). */
    bool isInitialized() const;
    void setIsInitialized(bool value);

    /* FUN_1403e86e0 — QJsonDocument(m_json).toJson(). */
    QByteArray *toJson(QByteArray *out) const;

    /* FUN_1403e8840 — std::string::clear() trên MsvcStdString layout (+0x00 data,
     * +0x10 size, +0x18 capacity=0xF khi inline). */
    static void clearMsvcStdString(MsvcStdString *str);

protected:
    /* +0x00: implicit __vfptr (CPhysicalCryptoEngineVtbl) */
    QJsonObject m_json;          /* +0x08..+0x17: 16B {qjson_obj_d, qjson_obj_o} */
    uint8_t     m_isInitialized; /* +0x18 (+ 7B tail pad -> sizeof = 0x20) */
};

/* ============================================================================
 * CKirinCryptoEngine — subclass Kirin (TEE type 1)
 * Evidence: FUN_1403de2d0 (ctor): vftable = qunlocking::CKirinCryptoEngine::vftable;
 *   +0x20/+0x28 = std::shared_ptr<CPhysicalCryptoEngine> (object, ref control block —
 *   atomic incr *(ctrl+8) = _Uses khi copy; release cuối hàm: vft[0]=destroy, vft[1]=dispose)
 *   +0x30 = QByteArray mặc định rỗng
 * Layout base CPhysicalCryptoEngine = 0x20 byte (kể cả padding tới +0x20).
 * ============================================================================ */
class CKirinCryptoEngine : public CPhysicalCryptoEngine {
public:
    explicit CKirinCryptoEngine(std::shared_ptr<CPhysicalCryptoEngine> engine);
    /* INFERRED: +0x30 QByteArray — bộ đệm dữ liệu phái sinh (default rỗng). */
    QByteArray &kirinScratchBuffer();

private:
    std::shared_ptr<CPhysicalCryptoEngine> m_wrappedEngine; /* +0x20 */
    QByteArray                              m_scratchBuffer; /* +0x30 */
};

/* ============================================================================
 * CAndroidDecryptPlatform — cầu nối 3 nền tảng SoC (Kirin / MediaTek / Unisoc)
 * Evidence: android_unlocking_structs.h §1A (CAndroidDecryptPlatform):
 *   +0x00 engine_ptr (std::shared_ptr<CPhysicalCryptoEngine>)
 *   +0x08 ref_control_block
 * FUN_1404154c0 = move-assign cua cap 2 word; FUN_1404154f0 = giai phong
  * descriptor oem-pubkey da parse (khi owned-flag != 0).
 * ============================================================================ */
/* Cặp 2 word {object, controlBlock} — std::shared_ptr<CPhysicalCryptoEngine>
 * dạng Ghidra (undefined8[2]). Các helper MTK tĩnh nhận cặp theo giá trị và
 * nhả ở cuối hàm (_Uses--; destroy object / dispose control block khi ref cuối). */
struct EngineRef {
    CPhysicalCryptoEngine *object;        /* +0x00 */
    void                  *controlBlock;  /* +0x08 */
};

/* Vtable của control block (Ghidra: ctrl vft[0] = destroy object,
 * ctrl vft[1] = dispose control block; _Weak counter tại ctrl+0x0C). */
struct EngineControlBlockVtbl {
    void (*destroyObject)(void *ctrl);    /* [0] +0x00 */
    void (*disposeBlock)(void *ctrl);     /* [1] +0x08 */
};

/* Descriptor oem-pubkey đã parse + owned-flag (Ghidra: local_70 = &local_60,
 * local_68 = 1; FUN_1404154f0 free descriptor khi flag != 0).
 * ref->descriptor trỏ vào SLOT chứa con trỏ descriptor (Ghidra local_70 =
 * &local_60); descriptor = {uint32 bitCount@+0x00, pad@+0x04,
 * char* dataPtr@+0x08} (uint* arithmetic: *(local_60+2) = +0x08). */
struct ParsedKeyBits {
    const void *descriptor;   /* +0x00 — slot pointer (xem comment trên) */
    uint8_t     owned;        /* +0x08 — 1 ⇒ phải free */
};

class CAndroidDecryptPlatform {
public:
    /* FUN_1404154c0 — move-assign cặp 2 word: zero đích, copy cả 2 word,
     * zero nguồn (không atomic _Uses++ — word move thuần). */
    CAndroidDecryptPlatform &operator=(CAndroidDecryptPlatform &&other);

    CPhysicalCryptoEngine *engine() const { return m_engineObject; }  /* +0x00 */
    void *refControlBlock() const { return m_refControlBlock; }        /* +0x08 */

    /* Copy cặp vào temp kèm atomic _Uses++ khi ctrl != 0
     * (Ghidra: if (param_1[1]) { LOCK(); ++*(int*)(ctrl+8); UNLOCK(); }). */
    EngineRef takeEngineRef() const;

    /* Nhả temp pair: _Uses--; nếu 1→1: ctrl vft[0] (destroy object);
     * _Weak (ctrl+0xC)--; nếu 1→1: ctrl vft[1] (dispose block). */
    static void releaseEngineRef(EngineRef *ref);

    /* FUN_1404154f0 — free descriptor khi owned-flag != 0. */
    static void releaseParsedKeyBits(ParsedKeyBits *ref);

    /* FUN_140415510 — alias AndroidDecryptPlatform_derivePlatformKey.
     * Map teeType->platform (FUN_140416ba0) rồi gọi engine vft[0]:
     *   Kirin/MTK -> algoId 0; Unisoc -> algoId 6; khác -> qCritical + rỗng.
     * paramsQList: &QList<QByteArray> (slot đầu = QListData* d). */
    QByteArray *derivePlatformKey(QByteArray *out, const void *paramsQList);

    /* FUN_140415a30 — dispatcher theo platform (0 generic / 1 Kirin / 2 MTK / 3 Unisoc). */
    QVariant *getPlatformData(QVariant *out, int request);

    /* FUN_1404155e0 — Kirin: request 7 -> fbe2_ca_mk (extra-req 1),
     * request 8 -> ufs_keys (extra-req 0, toByteArray). line 234. */
    QVariant *getKirinPlatformData(QVariant *out, int request);

    /* FUN_1404156c0 — alias AndroidDecryptPlatform_getMediatekData.
     * request 0..5,9,10 = BROM/SEJ keys; 6 = rpmb; 7 = false. line 263. */
    QVariant *getMediatekPlatformData(QVariant *out, int request);

    /* FUN_140416030 — Unisoc: qWarning "Unhandled Unisoc platform data request" (line 270). */
    QVariant *getUnisocPlatformData(QVariant *out);

    /* FUN_140415bc0 — Root-of-Trust: MTK (ROT bitstring + ASN.1 parse + hash) /
     * Unisoc (magic "DHTB" tại data[0], trim [0x40, size-0x200], hash pubkey).
     * vbmeta: MsvcStdString-like blob (data word0, size +0x10, capacity +0x18). */
    QByteArray *getRot(QByteArray *out, int platform, MsvcStdString *vbmeta);

    static void markEngineInitialized(CPhysicalCryptoEngine *engine); /* FUN_140416b90 */

    /* FUN_140416ba0 — teeType -> EAndroidSoCPlatform:
     * 1->1 (Kirin); 2,3,4,5,7,9->2 (MediaTek); 8->3 (Unisoc); khác->0.
     * getTeeType() có thể chèn "type" vào json nên engine không const. */
    static int platformForTeeType(CPhysicalCryptoEngine *engine);

    /* FUN_1404160a0 — MTK key derivation: salt "RPMB KEY"/"SASI" + byte-offset theo
     * variant; gọi engine vft[0] với danh sách QByteArray; out += kết quả.
     * engine: cặp word nhận-by-value, nhả ở cuối hàm (releaseEngineRef). */
    static QByteArray *deriveMtkKeys(QByteArray *out, EngineRef engine, int variant);

    /* FUN_1404165a0 — MTK BROM/SEJ: vcall algo 4 + algo 5, kiểm tra size>=0x148 và
     * res5.size()==4, seed = 8 byte tại res4.data+0x140, encode base32 variant. */
    static QByteArray *getMtkBromSejKey(QByteArray *out, EngineRef engine);

    /* FUN_140416800 — base32-encoder riêng (alphabet "ABCDEFGHIJKLMNOPQRSTUVWSYZ456789",
     * lưu ý W/S đảo so với RFC4648 — giữ nguyên tính trung thành). */
    static QByteArray *encodeBase32Variant(QByteArray *out, uint64_t seed, uint32_t shift);

    /* FUN_140416a80 — đọc oem pubkey từ vbmeta (FUN_14047c3e0 parse); line 16/25. */
    static QByteArray *readOemPubkeyFromVbmeta(QByteArray *out, const void *vbmeta);

    /* FUN_140416c20 — xoá 2 std::string trong mỗi phần tử 64-byte của range. */
    static void clearMtkKeyStringPairs(MsvcStdString *first, MsvcStdString *last);

    /* shared_ptr<CPhysicalCryptoEngine> dạng 2 word thô để các mẫu
     * word-move / atomic _Uses++ của FUN_1404154c0 khả kiểm chứng. */
    CPhysicalCryptoEngine *m_engineObject;    /* +0x00 */
    void                  *m_refControlBlock; /* +0x08 */
};

} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_CRYPTO_ENGINE_H */
