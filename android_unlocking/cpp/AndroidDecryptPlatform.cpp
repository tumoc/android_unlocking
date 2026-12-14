/*
 * AndroidDecryptPlatform.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\AndroidDecryptPlatform.cpp
 * Nguồn tái tạo: ../src/01_crypto_engine_and_platform.c (15/28 hàm; 13 hàm còn
 *   lại thuộc CryptoEngine.cpp — xem tệp đó).
 * Subsystem: cầu nối 3 nền tảng SoC (Kirin / MediaTek / Unisoc) trên
 *   CPhysicalCryptoEngine + trích xuất Root-of-Trust từ vbmeta.
 * Style: xem STYLE_GUIDE.md.
 *
 * Mã QtMsgType trong các literal QMessageLogger: 2 = qWarning, 3 = qCritical.
 * Bằng chứng layout: ../include/android_unlocking_structs.h §1A/§7 +
 *   cpp/include/qunlocking/crypto_engine.h (EngineRef/ParsedKeyBits).
 */

#include "qunlocking/crypto_engine.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* ---- ext: descriptor pubkey đã parse (return của FUN_14047cce0) ----
 * Ghidra đọc: `*local_60 << 2` = độ dài byte (uint32 @+0x00);
 * `*(char**)(local_60+2)` (uint* arithmetic ⇒ +0x08) = con trỏ dữ liệu. */
struct ParsedPubkeyDescriptor {
    uint32_t bitCount;   /* +0x00 */
    uint32_t reserved;   /* +0x04 */
    char    *dataPtr;    /* +0x08 */
};

/* ---- ext khai báo (hàm ngoài tập carved — Qt5 / MSVC CRT) ---- */
ParsedPubkeyDescriptor *FUN_14047cce0(const char *data, long long size); /* parse bitstring */
long long FUN_14047c3e0(const char *data, char *sizeSlot,
                        char **outBits, long long *outLen);
void FUN_140e33af0(const void *begin, const void *end);   /* ext: copy/append — UNKNOWN */
void FUN_1400f48a0(void *vbmeta);              /* ext: dọn vbmeta — UNKNOWN */
void FUN_1403a0000(void *enginePair);          /* ext: nhả cặp engine (FUN_1404165a0) */
void *FUN_140e361a4(size_t size);              /* ext: operator new thunk */
void  FUN_140e3676c(void *block);              /* ext: operator delete thunk */
void  FUN_1400e7ad0(void);                    /* ext: _invalid_parameter_noinfo_noreturn */

namespace qunlocking {

namespace {

/* ext: MSVC interlocked decrement — Ghidra: LOCK()/UNLOCK() quanh
 * *(int*)(ctrl+offset). Trả về giá trị CŨ (Ghidra so sánh old == 1). */
int atomicDecAndTestOld(void *ctrl, int offset)
{
    int *slot = reinterpret_cast<int *>(reinterpret_cast<char *>(ctrl) + offset);
    const int oldValue = *slot;
    *slot = oldValue - 1;
    return oldValue;
}

/* ext: QCryptographicHash::hash wrapper — Ghidra render cả hai lời gọi ROT
 * hash dạng `hash(out, (Algorithm)...)` với slot dữ liệu bị gấp vào tham số
 * Algorithm; digest UNKNOWN. Input = QByteArray key-bits/pubkey. */
QByteArray hashRotDigest(const QByteArray &input)
{
    /* UNKNOWN: thay bằng QCryptographicHash::hash(input, <Algorithm>) */
    return input;
}

/* ext: cấp phát heap cho MsvcStdString — Ghidra: operator new làm tròn block
 * thành (len|0xF)+1 (floor 0x16), lưu con trỏ block thô tại data-8 và căn
 * lại con trỏ trả về với block > 0xFFF ((raw+0x27) & ~0x1F). */
char *allocateMsvcStringBlock(uint64_t len)
{
    uint64_t cap = (len | 0xF) + 1;      /* Ghidra: puVar12 = len|0xF; +1 */
    if (cap < 0x16) cap = 0x16;          /* Ghidra: floor 0x16 */
    char *raw = static_cast<char *>(FUN_140e361a4(static_cast<size_t>(cap)));
    if (raw == nullptr) return nullptr;
    if (cap > 0xFFF) {
        char *aligned = reinterpret_cast<char *>(
            (reinterpret_cast<uintptr_t>(raw) + 0x27) &
            ~static_cast<uintptr_t>(0x1F));
        *reinterpret_cast<void **>(aligned - 8) = raw;  /* block header tại -8 */
        return aligned;
    }
    return raw;
}

/* ext: giải phóng block heap của MsvcStdString — block > 0xFFF dùng header
 * word tại data-8 (kèm sanity check 0x1F → _invalid_parameter_noinfo);
 * block nhỏ free thẳng qua con trỏ (Ghidra FUN_140415bc0 / FUN_140416c20). */
void freeMsvcStringBlock(MsvcStdString *str)
{
    if (str->capacity > 0xF && str->u.heap_ptr != nullptr) {
        char *data = str->u.heap_ptr;
        if (0xFFF < str->capacity + 1) {
            void **headerSlot = reinterpret_cast<void **>(data - 8);
            void *headerWord = *headerSlot;
            const uint64_t gap = static_cast<uint64_t>(
                reinterpret_cast<uintptr_t>(data) - 8 -
                reinterpret_cast<uintptr_t>(headerWord));
            if (gap > 0x1F) FUN_1400e7ad0();   /* ext: sanity check */
            FUN_140e3676c(headerWord);
        }
        else {
            FUN_140e3676c(data);
        }
    }
}

/* ext: xoá một MsvcStdString — Ghidra pattern (thân FUN_140416c20):
 * free block nếu capacity > 0xF; size = 0; capacity = 0xF; NUL inline. */
void clearMsvcStringInPlace(MsvcStdString *str)
{
    freeMsvcStringBlock(str);
    str->size = 0;
    str->capacity = 0xF;
    str->u.inline_buf[0] = '\0';
}

} // namespace

/* ============================================================================
 * [VA: 0x1404154c0 | MOBILeditForensic.exe.c:669760 | FUN_1404154c0]
 * Reconstructed: qunlocking::CAndroidDecryptPlatform::operator= (move)
 * Original unit: AndroidDecryptPlatform.cpp
 * Ghidra: zero cặp đích → copy cả 2 word {object, controlBlock} → zero nguồn.
 *   Word move thuần — KHÔNG atomic _Uses++ (khác takeEngineRef bên dưới).
 * ============================================================================ */
CAndroidDecryptPlatform &CAndroidDecryptPlatform::operator=(CAndroidDecryptPlatform &&other)
{
    m_engineObject = nullptr;
    m_refControlBlock = nullptr;
    m_engineObject = other.m_engineObject;
    m_refControlBlock = other.m_refControlBlock;
    other.m_engineObject = nullptr;
    other.m_refControlBlock = nullptr;
    return *this;
}

/* ============================================================================
 * [VA: 0x1404154f0 | MOBILeditForensic.exe.c:669774 | FUN_1404154f0]
 * Reconstructed: qunlocking::CAndroidDecryptPlatform::releaseParsedKeyBits
 * Original unit: AndroidDecryptPlatform.cpp
 * Ghidra: if (*(char*)(param_1+1) != 0) free(*(void **)*param_1);
 *   *param_1 = &local_60 (slot) ⇒ free descriptor do FUN_14047cce0 trả về.
 * ============================================================================ */
void CAndroidDecryptPlatform::releaseParsedKeyBits(ParsedKeyBits *ref)
{
    if (ref->owned != 0) {
        free(*reinterpret_cast<void *const *>(ref->descriptor));
    }
}

/* ============================================================================
 * (không có VA riêng — helper trích từ mẫu atomic lặp lại trong FUN_1404156c0
 *  case 4/9/10: if (param_1[1]) { LOCK(); ++*(int*)(ctrl+8); UNLOCK(); })
 * Copy cặp 2 word sang temp kèm atomic _Uses++ — các helper MTK tĩnh nhận
 * cặp theo giá trị và nhả ở cuối hàm (releaseEngineRef).
 * ============================================================================ */
EngineRef CAndroidDecryptPlatform::takeEngineRef() const
{
    EngineRef ref;
    ref.object = m_engineObject;
    ref.controlBlock = m_refControlBlock;
    if (m_refControlBlock != nullptr) {
        /* QAtomicInt _Uses++ — Ghidra: LOCK(); ++*(int*)(ctrl+0x08); UNLOCK() */
        int *uses = reinterpret_cast<int *>(
            reinterpret_cast<char *>(m_refControlBlock) + 0x08);
        *uses += 1;
    }
    return ref;
}

/* ============================================================================
 * (không có VA riêng — helper trích từ khối nhả cặp lặp lại ở cuối
 *  FUN_1404160a0 (lines 1252–1270) và FUN_1404165a0 (lines 1347–1365)):
 *  _Uses--; nếu 1→1: ctrl vft[0] (destroy object); _Weak (ctrl+0xC)--;
 *  nếu 1→1: ctrl vft[1] (dispose control block).
 * ============================================================================ */
void CAndroidDecryptPlatform::releaseEngineRef(EngineRef *ref)
{
    void *ctrl = ref->controlBlock;
    if (ctrl != nullptr) {
        const int oldUses = atomicDecAndTestOld(ctrl, 0x08);   /* _Uses-- */
        if (oldUses == 1) {
            EngineControlBlockVtbl *vt =
                *reinterpret_cast<EngineControlBlockVtbl **>(ctrl);
            vt->destroyObject(ctrl);                            /* ctrl vft[0] */
            const int oldWeak = atomicDecAndTestOld(ctrl, 0x0C); /* _Weak-- */
            if (oldWeak == 1)
                vt->disposeBlock(ctrl);                          /* ctrl vft[1] */
        }
    }
}

/* ============================================================================
 * [VA: 0x140415510 | MOBILeditForensic.exe.c:669785 | FUN_140415510]
 * Reconstructed: qunlocking::CAndroidDecryptPlatform::derivePlatformKey
 *   (EVIDENCE: structs.h §7 alias AndroidDecryptPlatform_derivePlatformKey)
 * Original unit: AndroidDecryptPlatform.cpp  (QMessageLogger line 178 = 0xb2)
 * Ghidra: platform = FUN_140416ba0(engine); Kirin/MTK → algoId 0;
 *   Unisoc → algoId 6; khác → qCritical + QByteArray rỗng;
 *   rồi engine vft[0](engine, out, algoId, params).
 * ============================================================================ */
QByteArray *CAndroidDecryptPlatform::derivePlatformKey(QByteArray *out,
                                                      const void *paramsQList)
{
    const int platform = platformForTeeType(m_engineObject);
    uint32_t algoId;

    if (platform == SOC_PLATFORM_HISILICON_KIRIN ||
        platform == SOC_PLATFORM_MEDIATEK) {
        algoId = 0;
    }
    else if (platform == SOC_PLATFORM_UNISOC_SPREADTRUM) {
        algoId = 6;   /* hwkey_derive_versioned_v2 — structs.h §1A */
    }
    else {
        /* QMessageLogger — AndroidDecryptPlatform.cpp:178 (QtMsgType 3) */
        qCritical() << "Invalid platform for key derivation";
        *out = QByteArray();
        return out;
    }

    m_engineObject->deriveHardwareKey(out, algoId, paramsQList);   /* vft[0] */
    return out;
}

/* ============================================================================
 * [VA: 0x1404155e0 | MOBILeditForensic.exe.c:669820 | FUN_1404155e0]
 * Reconstructed: qunlocking::CAndroidDecryptPlatform::getKirinPlatformData
 * Original unit: AndroidDecryptPlatform.cpp  (QMessageLogger line 234 = 0xea)
 * Ghidra: request 7 → engine->getExtraData(out, 1)  (fbe2_ca_mk);
 *   request 8 → tmp = getExtraData(tmp, 0) (ufs_keys) rồi out = QVariant(
 *   tmp.toByteArray()); khác → qWarning + QVariant mặc định.
 * ============================================================================ */
QVariant *CAndroidDecryptPlatform::getKirinPlatformData(QVariant *out, int request)
{
    if (request == 7) {
        m_engineObject->getExtraData(out, 1);   /* fbe2_ca_mk — extra-req 1 */
        return out;
    }
    if (request == 8) {
        /* ufs_keys — extra-req 0, bọc qua QByteArray::toByteArray */
        QVariant raw;
        m_engineObject->getExtraData(&raw, 0);
        *out = QVariant(raw.toByteArray());
        return out;
    }
    /* QMessageLogger — AndroidDecryptPlatform.cpp:234 (QtMsgType 2) */
    qWarning() << "Unhandled Kirin platform data request";
    *out = QVariant();
    return out;
}

/* ============================================================================
 * [VA: 0x1404156c0 | MOBILeditForensic.exe.c:669856 | FUN_1404156c0]
 * Reconstructed: qunlocking::CAndroidDecryptPlatform::getMediatekPlatformData
 *   (EVIDENCE: structs.h §7 alias AndroidDecryptPlatform_getMediatekData)
 * Original unit: AndroidDecryptPlatform.cpp  (QMessageLogger line 263 = 0x107)
 * Ghidra switch(param_3):
 *   0/1/2/3/5 → engine vft[0] với algoId 2/1/1/1/3 + list sharedNull
 *               → out = QVariant(QByteArray result)
 *   4         → takeEngineRef; deriveMtkKeys(variant 2) → QVariant
 *   6         → engine->getExtraData(out, 0)  (rpmb)
 *   7         → out = QVariant(false)
 *   9         → takeEngineRef; getMtkBromSejKey → QVariant
 *   10        → takeEngineRef; deriveMtkKeys(variant 1) → QVariant
 *   default   → qCritical "Unhandled Mediatek platform data request" + QVariant()
 * ============================================================================ */
QVariant *CAndroidDecryptPlatform::getMediatekPlatformData(QVariant *out, int request)
{
    switch (request) {
    case 0: {   /* algo 2 — Ghidra: (*vft[0])(engine, &local_20, 2, &sharedNull) */
        QByteArray result;
        QList<QByteArray> params;   /* Ghidra: QArrayData::sharedNull() */
        m_engineObject->deriveHardwareKey(&result, 2, &params);
        *out = QVariant(result);
        break;
    }
    case 1: {   /* algo 1 */
        QByteArray result;
        QList<QByteArray> params;
        m_engineObject->deriveHardwareKey(&result, 1, &params);
        *out = QVariant(result);
        break;
    }
    case 2: {   /* algo 1 */
        QByteArray result;
        QList<QByteArray> params;
        m_engineObject->deriveHardwareKey(&result, 1, &params);
        *out = QVariant(result);
        break;
    }
    case 3: {   /* algo 1 */
        QByteArray result;
        QList<QByteArray> params;
        m_engineObject->deriveHardwareKey(&result, 1, &params);
        *out = QVariant(result);
        break;
    }
    case 4: {   /* deriveMtkKeys variant 2 — atomic _Uses++ rồi truyền cặp */
        EngineRef ref = takeEngineRef();
        QByteArray result;
        deriveMtkKeys(&result, ref, 2);
        *out = QVariant(result);
        break;
    }
    case 5: {   /* algo 3 */
        QByteArray result;
        QList<QByteArray> params;
        m_engineObject->deriveHardwareKey(&result, 3, &params);
        *out = QVariant(result);
        break;
    }
    case 6:   /* raw RPMB partition image — getExtraData(out, 0) */
        m_engineObject->getExtraData(out, 0);
        break;
    case 7:
        *out = QVariant(false);
        break;
    case 9: {   /* BROM/SEJ key qua algo 4 + algo 5 */
        EngineRef ref = takeEngineRef();
        QByteArray result;
        getMtkBromSejKey(&result, ref);
        *out = QVariant(result);
        break;
    }
    case 10: {  /* deriveMtkKeys variant 1 */
        EngineRef ref = takeEngineRef();
        QByteArray result;
        deriveMtkKeys(&result, ref, 1);
        *out = QVariant(result);
        break;
    }
    default:
        /* QMessageLogger — AndroidDecryptPlatform.cpp:263 (QtMsgType 3) */
        qCritical() << "Unhandled Mediatek platform data request";
        *out = QVariant();
        break;
    }
    return out;
}

/* ============================================================================
 * [VA: 0x140415a30 | MOBILeditForensic.exe.c:669975 | FUN_140415a30]
 * Reconstructed: qunlocking::CAndroidDecryptPlatform::getPlatformData
 * Original unit: AndroidDecryptPlatform.cpp
 *   (QMessageLogger lines 234 = 0xea "Unhandled Kirin..." và 270 = 0x10e
 *    "Unhandled Unisoc platform data request" — INFERRED: cùng dòng nguồn
 *    với FUN_1404155e0 / FUN_140416030; MSVC inline helper vào một call site.)
 * Ghidra: platform = FUN_140416ba0; 0 → QVariant(); 1 → kirin inline
 *   (request 7/8 như FUN_1404155e0); 2 → getMediatekPlatformData;
 *   3 → qCritical Unisoc rồi QVariant().
 * ============================================================================ */
QVariant *CAndroidDecryptPlatform::getPlatformData(QVariant *out, int request)
{
    const int platform = platformForTeeType(m_engineObject);

    if (platform == SOC_PLATFORM_HISILICON_KIRIN) {
        if (request == 7) {
            m_engineObject->getExtraData(out, 1);
            return out;
        }
        if (request == 8) {
            QVariant raw;
            m_engineObject->getExtraData(&raw, 0);
            *out = QVariant(raw.toByteArray());
            return out;
        }
        /* QMessageLogger — AndroidDecryptPlatform.cpp:234 (QtMsgType 2) */
        qWarning() << "Unhandled Kirin platform data request";
        /* → rơi xuống QVariant mặc định (LAB_140415ab1) */
    }
    else if (platform == SOC_PLATFORM_MEDIATEK) {
        return getMediatekPlatformData(out, request);
    }
    else if (platform == SOC_PLATFORM_UNISOC_SPREADTRUM) {
        /* QMessageLogger — AndroidDecryptPlatform.cpp:270 (QtMsgType 3) */
        qCritical() << "Unhandled Unisoc platform data request";
    }
    /* platform 0 (GENERIC_OR_EXYNOS) → thẳng xuống dưới */

    *out = QVariant();
    return out;
}

/* ============================================================================
 * [VA: 0x140415bc0 | MOBILeditForensic.exe.c:670032 | FUN_140415bc0]
 * Reconstructed: qunlocking::CAndroidDecryptPlatform::getRot
 * Original unit: AndroidDecryptPlatform.cpp
 *   (QMessageLogger lines 35/40/57 = 0x23/0x28/0x39 qWarning, 160 = 0xa0 qCritical)
 * Ghidra:
 *   platform 2 (MTK): pubkey = readOemPubkeyFromVbmeta; rỗng → qWarning +
 *     QByteArray(); parsed = FUN_14047cce0; null → qWarning + QByteArray();
 *     ngược lại keyBits(descriptor) → FUN_140e33af0(begin,end) →
 *     hash → out; releaseParsedKeyBits.
 *   platform 3 (Unisoc): nếu size > 0x200 && magic "DHTB" (0x42544844) tại
 *     data[0] → trim copy [data+0x40, data+size-0x200) vào string mới rồi
 *     move-assign ghi đè *vbmeta; pubkey = readOemPubkeyFromVbmeta; rỗng →
 *     qWarning + QByteArray(); ngược lại hash(pubkey) → out.
 *   khác → qCritical "Invalid platform for getting ROT" + QByteArray().
 *   Cuối: FUN_1400f48a0(vbmeta) (ext — UNKNOWN).
 * ============================================================================ */
QByteArray *CAndroidDecryptPlatform::getRot(QByteArray *out, int platform,
                                            MsvcStdString *vbmeta)
{
    if (platform == SOC_PLATFORM_MEDIATEK) {
        /* ---- MediaTek ROT: oem pubkey bitstring → hash ---- */
        QByteArray pubkey;                                  /* local_58 */
        readOemPubkeyFromVbmeta(&pubkey, vbmeta);
        if (pubkey.isEmpty()) {   /* Ghidra: QArrayData size (+0x04) == 0 */
            /* QMessageLogger — AndroidDecryptPlatform.cpp:35 (QtMsgType 2) */
            qWarning() << "Failed getting MTK ROT bitstring, oem pubkey is empty";
            *out = QByteArray();
        }
        else {
            ParsedPubkeyDescriptor *parsed =
                FUN_14047cce0(pubkey.constData(), pubkey.size());
            if (parsed == nullptr) {
                /* QMessageLogger — AndroidDecryptPlatform.cpp:40 (QtMsgType 2) */
                qWarning() << "Failed parsing oem pubkey data";
                *out = QByteArray();
            }
            else {
                ParsedKeyBits ref;
                ref.descriptor = &parsed;   /* Ghidra: local_70 = &local_60 */
                ref.owned = 1;              /* Ghidra: local_68 = 1 */
                QByteArray keyBits(parsed->dataPtr,
                                   static_cast<int>(parsed->bitCount << 2));
                /* ext: FUN_140e33af0(begin, end) — Ghidra gấp range QByteArray
                 * thành 2 con trỏ; mục đích UNKNOWN (copy/append). */
                FUN_140e33af0(keyBits.constData(),
                             keyBits.constData() + keyBits.size());
                /* ext: QCryptographicHash::hash — Ghidra:
                 * hash(param_1, (Algorithm)&local_res20); digest UNKNOWN. */
                *out = hashRotDigest(keyBits);
                releaseParsedKeyBits(&ref);   /* Ghidra: FUN_1404154f0 */
            }
        }
        /* Ghidra: QByteArray::~QByteArray(local_58) — RAII lo việc này */
    }
    else if (platform == SOC_PLATFORM_UNISOC_SPREADTRUM) {
        /* ---- Unisoc ROT: trim vbmeta rồi hash oem pubkey ---- */
        if (vbmeta->size > 0x200) {
            char *data = (vbmeta->capacity > 0xF) ? vbmeta->u.heap_ptr
                                                   : vbmeta->u.inline_buf;
            if (*reinterpret_cast<uint32_t *>(data) == 0x42544844) {  /* "DHTB" */
                /* Trim: copy [data+0x40, data+size-0x200) vào string mới,
                 * move-assign ghi đè *vbmeta (Ghidra: copy 4 word + free
                 * block cũ + reset moved-from). UNKNOWN: guard 2^63-1 của
                 * Ghidra (bỏ qua — defensive). */
                const uint64_t len = vbmeta->size - 0x200;
                MsvcStdString trimmed;
                trimmed.size = len;
                if (len > 0xF) {
                    trimmed.capacity = (len | 0xF) + 1;
                    if (trimmed.capacity < 0x16) trimmed.capacity = 0x16;
                    trimmed.u.heap_ptr = allocateMsvcStringBlock(len);
                }
                else {
                    trimmed.capacity = 0xF;
                }
                char *dst = (trimmed.capacity > 0xF) ? trimmed.u.heap_ptr
                                                      : trimmed.u.inline_buf;
                memcpy(dst, data + 0x40, static_cast<size_t>(len));
                dst[len] = '\0';

                if (vbmeta != &trimmed) {
                    freeMsvcStringBlock(vbmeta);
                    vbmeta->u.heap_ptr = trimmed.u.heap_ptr;
                    vbmeta->size = trimmed.size;
                    vbmeta->capacity = trimmed.capacity;
                    /* Ghidra: moved-from reset — u.heap_ptr &= ~0xFF; epilogue
                     * chỉ free block moved-from nếu capacity > 0xF (ở đây
                     * 0xF → không free). */
                    trimmed.u.heap_ptr = reinterpret_cast<char *>(
                        reinterpret_cast<uintptr_t>(trimmed.u.heap_ptr) &
                        ~static_cast<uintptr_t>(0xFF));
                }
            }
        }
        QByteArray pubkey;                                  /* local_70 */
        readOemPubkeyFromVbmeta(&pubkey, vbmeta);
        if (pubkey.isEmpty()) {
            /* QMessageLogger — AndroidDecryptPlatform.cpp:57 (QtMsgType 2) */
            qWarning() << "Failed getting Unisoc ROT bitstring, oem pubkey is empty";
            *out = QByteArray();
        }
        else {
            /* ext: QCryptographicHash::hash(param_1, pubkey) — digest UNKNOWN */
            *out = hashRotDigest(pubkey);
        }
    }
    else {
        /* QMessageLogger — AndroidDecryptPlatform.cpp:160 (QtMsgType 3) */
        qCritical() << "Invalid platform for getting ROT";
        *out = QByteArray();
    }

    FUN_1400f48a0(vbmeta);   /* ext: dọn vbmeta — Ghidra LAB_140415fee, UNKNOWN */
    return out;
}

/* ============================================================================
 * [VA: 0x140416030 | MOBILeditForensic.exe.c:670235 | FUN_140416030]
 * Reconstructed: qunlocking::CAndroidDecryptPlatform::getUnisocPlatformData
 * Original unit: AndroidDecryptPlatform.cpp  (QMessageLogger line 270 = 0x10e)
 * Ghidra: qCritical "Unhandled Unisoc platform data request" + QVariant().
 * ============================================================================ */
QVariant *CAndroidDecryptPlatform::getUnisocPlatformData(QVariant *out)
{
    /* QMessageLogger — AndroidDecryptPlatform.cpp:270 (QtMsgType 3) */
    qCritical() << "Unhandled Unisoc platform data request";
    *out = QVariant();
    return out;
}

/* ============================================================================
 * [VA: 0x1404160a0 | MOBILeditForensic.exe.c:670257 | FUN_1404160a0]
 * Reconstructed: qunlocking::CAndroidDecryptPlatform::deriveMtkKeys
 * Original unit: AndroidDecryptPlatform.cpp
 * Ghidra:
 *   salt1 = "RPMB KEY", salt2 = "SASI"; mỗi byte += (char)variant
 *     (Ghidra vectorize phần add 4-byte qua CONCAT11/12/13 với điều kiện
 *      len > 0xF — ở đây cả hai salt ≤ 0xF nên chỉ tail loop chạy).
 *   tailByte = -(variant != 0) & 0x80.
 *   Vòng: material = [counterByte] + salt1 + '\0' + salt2 + tailByte;
 *     params = QList 1-phần tử (QArrayData::allocate(8,8,1,0));
 *     engine vft[0](engine, &derived, 0, &params); out += derived.
 *   Số vòng: variant == 0 → 3 (counter 1..3); variant != 0 → 1.
 *   Cuối hàm: nhả cặp engine (param_2[1] block — releaseEngineRef).
 * ============================================================================ */
QByteArray *CAndroidDecryptPlatform::deriveMtkKeys(QByteArray *out,
                                                   EngineRef engine,
                                                   int variant)
{
    *out = QByteArray();   /* Ghidra: QByteArray::QByteArray(param_1) */

    QByteArray salt1("RPMB KEY", 8);   /* Ghidra: QByteArray(local_c8,"RPMB KEY",-1) */
    QByteArray salt2("SASI", 4);
    for (int i = 0; i < salt1.size(); ++i)
        salt1[i] = static_cast<char>(salt1[i] + static_cast<char>(variant));
    for (int i = 0; i < salt2.size(); ++i)
        salt2[i] = static_cast<char>(salt2[i] + static_cast<char>(variant));

    /* Ghidra: local_res20 = -(param_3 != 0) & 0x80 */
    const char tailByte = (variant != 0) ? static_cast<char>(0x80)
                                          : static_cast<char>(0x00);

    /* Ghidra: thoát khi (3 - (variant != 0)) <= counter */
    const int lastCounter = (variant != 0) ? 2 : 3;

    for (uint8_t counter = 1; ; ++counter) {
        /* Ghidra dựng material qua chuỗi bản sao QByteArray
         * local_88 → b0 → b8 → 78 → c0 → a8 (RAII thay). */
        QByteArray material;
        material.append(QByteArray(reinterpret_cast<const char *>(&counter), 1));
        material.append(salt1);
        material.append('\0');
        material.append(salt2);
        material.append(tailByte);

        /* Ghidra: QArrayData::allocate(8,8,1,0) + 1 phần tử copy */
        QList<QByteArray> params;
        params.append(material);

        QByteArray derived;
        engine.object->deriveHardwareKey(&derived, 0, &params);   /* vft[0] */
        out->append(derived);

        if (counter >= lastCounter) break;
    }

    /* Ghidra lines 1252–1270: nhả cặp engine truyền-by-value */
    releaseEngineRef(&engine);
    return out;
}

/* ============================================================================
 * [VA: 0x1404165a0 | MOBILeditForensic.exe.c:670574 | FUN_1404165a0]
 * Reconstructed: qunlocking::CAndroidDecryptPlatform::getMtkBromSejKey
 * Original unit: AndroidDecryptPlatform.cpp
 * Ghidra: res4 = engine vft[0](..., 4, sharedNull); res5 = vft[0](..., 5, ...);
 *   if (res4.size() < 0x148 || res5.size() != 4) → QByteArray rỗng
 *   (QArrayData size slot: ref@+0x00, size@+0x04);
 *   else seed = 8 byte tại res4.data+0x140; shift = int32 trong res5;
 *     decStr = QByteArray::number(shift); ok = decStr.toULong(&ok, 10);
 *     out = ok ? encodeBase32Variant(seed, shift) : QByteArray().
 *   Nhả cặp engine: failure path inline (lines 1347–1365); success path
 *   FUN_1403a0000 (ext thunk — tương đương releaseEngineRef).
 * ============================================================================ */
QByteArray *CAndroidDecryptPlatform::getMtkBromSejKey(QByteArray *out,
                                                     EngineRef engine)
{
    QList<QByteArray> emptyParams;   /* Ghidra: QArrayData::sharedNull() */
    QByteArray res4, res5;
    engine.object->deriveHardwareKey(&res4, 4, &emptyParams);   /* vft[0] algo 4 */
    engine.object->deriveHardwareKey(&res5, 5, &emptyParams);   /* vft[0] algo 5 */

    if (res4.size() < 0x148 || res5.size() != 4) {
        *out = QByteArray();
    }
    else {
        const uint64_t seed =
            *reinterpret_cast<const uint64_t *>(res4.constData() + 0x140);
        const int32_t shiftInt =
            *reinterpret_cast<const int32_t *>(res5.constData());
        const QByteArray decStr = QByteArray::number(shiftInt);
        bool ok = false;
        const uint64_t shiftVal = decStr.toULong(&ok, 10);
        if (!ok) {
            *out = QByteArray();
        }
        else {
            encodeBase32Variant(out, seed, static_cast<uint32_t>(shiftVal));
        }
    }

    /* Ghidra: FUN_1403a0000(param_2) — ext pair-release thunk */
    releaseEngineRef(&engine);
    return out;
}

/* ============================================================================
 * [VA: 0x140416800 | MOBILeditForensic.exe.c:670692 | FUN_140416800]
 * Reconstructed: qunlocking::CAndroidDecryptPlatform::encodeBase32Variant
 * Original unit: AndroidDecryptPlatform.cpp
 * Ghidra:
 *   Chia seed 64-bit thành 4 chunk 16-bit; mỗi chunk rotl16 theo chữ số
 *   thập phân thứ k của `shift` (chuỗi chia 10 cVar2/cVar1 trong Ghidra:
 *   shift%10, (shift/10)%10, (shift/100)%10, (shift/1000)%10).
 *   Mỗi chunk → 4 nhóm 5-bit: (byte)c&0x1F, (byte)c>>3, (c>>8)&0x1F,
 *   ((c>>8)&0xFF)>>3; map qua alphabet; resize(16).
 *   Alphabet giữ nguyên literal gốc "ABCDEFGHIJKLMNOPQRSTUVWSYZ456789"
 *   — W/S đổi chỗ so với RFC4648 ("VWXYZ"); chỉ số nhóm đạt 31 trong khi
 *   literal chỉ 26 ký tự + NUL — bản gốc cũng đọc vượt cuối mảng (giữ quirk).
 *   UNKNOWN: ánh xạ chính xác các stack slot local_70/60/50/40 của Ghidra
 *   và vòng map đọc local_40 ghi local_50 — tái hiện phép toán byte.
 * ============================================================================ */
QByteArray *CAndroidDecryptPlatform::encodeBase32Variant(QByteArray *out,
                                                        uint64_t seed,
                                                        uint32_t shift)
{
    static const char kAlphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWSYZ456789";

    uint16_t chunks[4];
    for (int k = 0; k < 4; ++k) {
        uint32_t divisor = 1;
        for (int j = 0; j < k; ++j) divisor *= 10;
        const uint32_t digit = (shift / divisor) % 10;
        const uint16_t c = static_cast<uint16_t>(seed >> (16 * k));
        /* Ghidra: (c << ((0x10 - digit) & 0x1F)) | (c >> (digit & 0x1F))
         * — đồng nhất khi digit == 0. */
        chunks[k] = static_cast<uint16_t>(
            (c << ((0x10 - digit) & 0x1F)) | (c >> (digit & 0x1F)));
    }

    unsigned char encoded[16] = {0};
    int n = 0;
    for (int k = 0; k < 4; ++k) {
        encoded[n + 0] = static_cast<unsigned char>(chunks[k] & 0x1F);
        encoded[n + 1] = static_cast<unsigned char>((chunks[k] & 0xFF) >> 3);
        encoded[n + 2] = static_cast<unsigned char>((chunks[k] >> 8) & 0x1F);
        encoded[n + 3] =
            static_cast<unsigned char>(((chunks[k] >> 8) & 0xFF) >> 3);
        n += 4;
    }
    /* Ghidra: vòng map alphabet 16 bước (đọc local_40, ghi local_50) */
    for (int i = 0; i < 16; ++i)
        encoded[i] = static_cast<unsigned char>(kAlphabet[encoded[i]]);

    /* Ghidra: QByteArray(param_1, 0x26, '\0') scratch 38 byte + resize(16) */
    *out = QByteArray(reinterpret_cast<const char *>(encoded), 16);
    return out;
}

/* ============================================================================
 * [VA: 0x140416a80 | MOBILeditForensic.exe.c:670764 | FUN_140416a80]
 * Reconstructed: qunlocking::CAndroidDecryptPlatform::readOemPubkeyFromVbmeta
 * Original unit: AndroidDecryptPlatform.cpp
 *   (QMessageLogger lines 16/25 = 0x10/0x19, QtMsgType 2 = qWarning)
 * Ghidra: vbmeta rỗng (slot +0x10 == 0) → qWarning; else data = heap_ptr khi
 *   capacity > 0xF否则 inline_buf; FUN_14047c3e0(data, sizeSlot, &bits, &len);
 *   ok == 0 && bits && len → QByteArray(bits, len); else qWarning + rỗng.
 * ============================================================================ */
QByteArray *CAndroidDecryptPlatform::readOemPubkeyFromVbmeta(QByteArray *out,
                                                            const void *vbmetaRaw)
{
    const MsvcStdString *vbmeta = reinterpret_cast<const MsvcStdString *>(vbmetaRaw);
    if (vbmeta->size == 0) {   /* Ghidra: *(char**)(vbmeta+0x10) == 0 */
        /* QMessageLogger — AndroidDecryptPlatform.cpp:16 (QtMsgType 2) */
        qWarning() << "Failed reading oem pubkey - vbmeta is empty";
    }
    else {
        const char *data = (vbmeta->capacity > 0xF) ? vbmeta->u.heap_ptr
                                                      : vbmeta->u.inline_buf;
        char *bits = nullptr;
        long long bitsLen = 0;
        /* ext: FUN_14047c3e0 — parse pubkey từ vbmeta blob. Ghidra truyền
         * (data, sizeSlot@+0x10, &bits, &bitsLen); ý nghĩa arg2 UNKNOWN
         * (rendered như con trỏ). */
        const long long ok =
            FUN_14047c3e0(data, reinterpret_cast<char *>(vbmeta->size),
                         &bits, &bitsLen);
        if (ok == 0 && bits != nullptr && bitsLen != 0) {
            *out = QByteArray(bits, static_cast<int>(bitsLen));
            return out;
        }
        /* QMessageLogger — AndroidDecryptPlatform.cpp:25 (QtMsgType 2) */
        qWarning() << "Failed reading oem pubkey from vbmeta";
    }
    *out = QByteArray();
    return out;
}

/* ============================================================================
 * [VA: 0x140416b90 | MOBILeditForensic.exe.c:670809 | FUN_140416b90]
 * Reconstructed: qunlocking::CAndroidDecryptPlatform::markEngineInitialized
 * Original unit: AndroidDecryptPlatform.cpp
 * Ghidra: FUN_1403e86d0(*param_1, 1) — setIsInitialized(engine, true).
 * ============================================================================ */
void CAndroidDecryptPlatform::markEngineInitialized(CPhysicalCryptoEngine *engine)
{
    engine->setIsInitialized(true);
}

/* ============================================================================
 * [VA: 0x140416ba0 | MOBILeditForensic.exe.c:670818 | FUN_140416ba0]
 * Reconstructed: qunlocking::CAndroidDecryptPlatform::platformForTeeType
 * Original unit: AndroidDecryptPlatform.cpp
 * Ghidra: teeType = FUN_1403e8720(engine) (getTeeType — có thể chèn "type"
 *   mặc định vào json); switch: 1→Kirin; 2,3,4,5,7,9→MediaTek; 8→Unisoc;
 *   default→0 (GENERIC_OR_EXYNOS).
 * ============================================================================ */
int CAndroidDecryptPlatform::platformForTeeType(CPhysicalCryptoEngine *engine)
{
    const int teeType = engine->getTeeType();   /* FUN_1403e8720 */
    switch (teeType) {
    case 1:
        return SOC_PLATFORM_HISILICON_KIRIN;      /* 1 */
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
    case 9:
        return SOC_PLATFORM_MEDIATEK;             /* 2 */
    case 8:
        return SOC_PLATFORM_UNISOC_SPREADTRUM;    /* 3 */
    default:
        return SOC_PLATFORM_GENERIC_OR_EXYNOS;    /* 0 */
    }
}

/* ============================================================================
 * [VA: 0x140416c20 | MOBILeditForensic.exe.c:670843 | FUN_140416c20]
 * Reconstructed: qunlocking::CAndroidDecryptPlatform::clearMtkKeyStringPairs
 * Original unit: AndroidDecryptPlatform.cpp
 * Ghidra word-walk: puVar4 = first + 7 words = slot capacity của string tại
 *   +0x20; bước nhảy +8 words (64 B); mỗi element = 2 MsvcString liền kề,
 *   xoá second(+0x20) trước rồi first(+0x00); dừng khi word0 element kế
 *   == last. Free block: header word tại data-8 nếu capacity > 0xFFF
 *   (sanity 0x1F → _invalid_parameter_noinfo_noreturn), else free(data).
 * ============================================================================ */
void CAndroidDecryptPlatform::clearMtkKeyStringPairs(MsvcStdString *first,
                                                     MsvcStdString *last)
{
    if (first == last) return;
    MsvcStdString *elem = first;
    do {
        clearMsvcStringInPlace(&elem[1]);   /* +0x20 — thứ tự của Ghidra */
        clearMsvcStringInPlace(&elem[0]);   /* +0x00 */
        elem += 2;
    } while (elem != last);
}

} // namespace qunlocking
