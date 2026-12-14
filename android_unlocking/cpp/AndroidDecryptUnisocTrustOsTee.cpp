/*
 * AndroidDecryptUnisocTrustOsTee.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\AndroidDecryptUnisocTrustOsTee.cpp
 * Nguồn tái tạo: ../src/05_tee_mtk_unisoc_soter_t6_trustos.c — toàn bộ unit
 *   Unisoc (src 4233–5984): 23 hàm mang marker VA..FUN +
 *   2 FID helper (4395 `FID_conflict__vector<>`, 4611 `deallocate` — hàm
 *   thư viện MSVC Ghidra gộp nhiều tên; ghi chú, KHÔNG tính marker).
 *   Nửa đầu (10 hàm 66b00@4233 … 670a0@4638) + nửa sau (13 hàm 67860@4963 …
 *   68d70@5966).
 * Subsystem: Unisoc/Spreadtrum TrustOS TEE — helper CUnisocTrustOsKeymaster
 *   (vector 4×Entry30 template), CAndroidDecryptUnisocTrustOsHwkey
 *   (SDerivationParams + versioned_v2 KDF "UNISOC TRUST OS" /
 *   "DERIVE VERSIONED" / "KeymasterMaster") + CAndroidDecryptUnisocTrustOsTee
 *   (initialize vbmeta ROT, getGatekeeperHmacKey từ partition "teecfg" với tag
 *   "hwkey_derive_versioned_v2" → "derive_versioned_v2" →
 *   "com.android.trusty.gadekeeper hmac key" — typo "gadekeeper" NGUYÊN BẢN,
 *   getAesKeyMaterial, getRsaKeyMaterial).
 * Style: xem STYLE_GUIDE.md. Trung thành control flow + hằng số + literal;
 *   idiom Ghidra (LOCK/UNLOCK refcount, block-header free, temp string free,
 *   QMessageLogger pair) fold theo §5 (releaseCtrlBlock/freeVectorBlock/
 *   freeMsvcStringHeapBlock/clearString/copyStringWords/qWarning).
 *
 * Mã QtMsgType trong literal QMessageLogger: 2 = qWarning, 3 = qCritical.
 * Literal file trong mọi QMessageLogger:
 *   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptUnisocTrustOsTee.cpp"
 *   ⇒ mọi hàm có logger thuộc unit này (STYLE_GUIDE §4.1).
 * Các dòng QMessageLogger trong unit này (số dòng trong cpp gốc — giữ literal):
 *   - 0x51 = 81  (QtMsgType 3 = qCritical): "Unisoc TrustOs root_of_trust is empty" (fn 468700)
 *   - 0x5e = 94  (QtMsgType 2 = qWarning):  "Failed getting Unisoc TrustOs AES key material" (fn 4685f0)
 *   - 0x6b = 107 (QtMsgType 2 = qWarning):  "Failed getting Unisoc TrustOs RSA key material" (fn 468680)
 *   - 0x76 = 118 (QtMsgType 2 = qWarning):  "Failed reading teecfg partition" (fn 4670a0)
 *   - 0x80 = 128 (QtMsgType 2 = qWarning):  "Gatekeeper master key is ambiguous" (fn 4670a0)
 *   - 0x92 = 146 (QtMsgType 2 = qWarning):  "Invalid Unisoc TrustOs password_handle_t size: " (fn 4682a0)
 *   - 0x98 = 152 (QtMsgType 2 = qWarning):  "Failed deriving gatekeeper master key" (fn 4682a0)
 *   - 0xbd = 189 (QtMsgType 2 = qWarning):  "Versioned key derivation failed" (fn 468080)
 *
 * Bang chứng đơn vị Unisoc (§4.3 — phần lớn hàm không có literal riêng):
 *   - Ghidra vftable symbol @4270 (trong thân fn 466b00):
 *       qunlocking::_anon_FE28CFA2::CUnisocTrustOsKeymaster::vftable
 *   - Literal Unisoc @4707/4911 (QMessageLogger trong fn 4670a0).
 *   - Caller: 466b00 @5757 ∈ Unisoc fn 68700; 4670a0 @5438 ∈ Unisoc fn 682a0;
 *     466f50 @5125/5190/5292 ∈ fn 67860/68080 (nửa sau Unisoc).
 *
 * Bang chứng layout: ../include/android_unlocking_structs.h:73
 *   (ANDROID_TEE_UNISOC_TRUSTOS = 8 — "teecfg + versioned_v2") +
 *   cpp/include/qunlocking/android_decrypt_tee.h (vft slot map [0]..[6];
 *   Unisoc sizeof 0x50 B) + AndroidDecrypt.h:108-115 (ctor +
 *   m_trustosReserved[3] +0x28..+0x38).
 *
 * Ghidra: `*(int*)(ba + 4)` / `*(int*)(ba->d + 4)` = QArrayData.size → viết
 *   `.size()` / `.isEmpty()`; QByteArray/QList/QString stand-in xem
 *   crypto_engine.h (không biên dịch — reconstruction source-level).
 */

#include "qunlocking/android_decrypt_tee.h"
#include "qunlocking/crypto_engine.h"

#include <stdint.h>
#include <string.h>

/* ============================================================================
 * Struct dùng chung — copy nguyên bản từ AndroidDecryptFuchsiaTee.cpp
 * (cùng họ vector MSVC x64; ext FUN_140457ad0/FUN_140458fb0 làm việc trên
 *  VectorHeader/Entry30).
 * ============================================================================ */
namespace qunlocking {

/* VectorHeader — header vector MSVC x64 (FuchsiaTee.cpp:164-168). */
struct VectorHeader {
    char *begin;    /* +0x00 */
    char *end;      /* +0x08 */
    char *capEnd;   /* +0x10 */
};

/* Entry30 (0x30) — phần tử vector (FuchsiaTee.cpp:183-189). */
struct Entry30 {
    int32_t       code;     /* +0x00 */
    int32_t       pad04;    /* +0x04 */
    MsvcStdString  text;    /* +0x08 */
    char          flag;     /* +0x28 */
    char          pad29[7]; /* +0x29..+0x2F */
};                           /* sizeof = 0x30 */

} // namespace qunlocking

/* ---- ext khai báo (hàm ngoài tập carved — MSVC CRT / Qt5 / STL) ---- */

void _invalid_parameter_noinfo_noreturn(void); /* ext: MSVC noreturn assert */
void *FUN_140e361a4(size_t size);              /* ext: operator new */
void  thunk_FUN_140e3676c(void *block);       /* ext: operator delete */
void  FUN_140417db0(void);                    /* ext: MSVC bad_cast throw (noreturn) — TrustedCoreTee.cpp:43 */

int __std_type_info_compare(const void *a, const void *b);
                                              /* ext: MSVC type_info compare — TrustedCoreTee.cpp:47 */

namespace std { void _Xlength_error(const char *what); } /* ext: MSVC STL — FuchsiaTee.cpp:74 */

/* ext: seed builder — TeegrisTee.cpp:44 / KinibiTee.cpp:45 / FuchsiaTee.cpp:66.
 * fn 4670a0 gọi @4690: (param_1[1] = blobPlatform, scratch, &seedTag "teecfg",
 * param_4) — đọc partition "teecfg" vào scratch MsvcString. */
void *FUN_14041b2b0(void *blobPlatformA, void *scratch, void *seedTagStr,
                    void *arg4);

/* ext: vector30AssignFromRange — FUN_140457ad0 (reconstruct tại
 * AndroidDecryptFuchsiaTee.cpp:474). fn 466b00 gọi @4325 với 4 template. */
void FUN_140457ad0(qunlocking::VectorHeader *vec, const qunlocking::Entry30 *src, uint64_t count);

/* ext: clearVector30 — FUN_140458fb0 (FuchsiaTee.cpp:1566). fn 466e50 gọi
 * @4456 (dtor CUnisocTrustOsKeymaster, vector tại self+0x20). */
void FUN_140458fb0(qunlocking::VectorHeader *vec);

/* ext: Entry30 element destructor — FUN_1403ea740 (AndroidDecrypt.cpp:1532). */
void FUN_1403ea740(void *elem);

/* ext: EH cleanup helper — FuchsiaTee.cpp:43-45. */
void _eh_vector_destructor_iterator_(void *first, size_t elemSize, size_t count,
                                     void (*dtor)(void *));

/* ext: copyRangeToNewVector — FUN_140466a10 (reconstruct tại
 * AndroidDecryptTrustedCoreTee.cpp:1206 — unit 03, ext đối với file này).
 * fn 4670a0 gọi @4783: (vecOut = local_50, srcRange = &local_78). */
undefined8 *FUN_140466a10(undefined8 *vecOut, const undefined8 *srcRange);

/* ext: find/index helper — FUN_1400f8e60 (chưa khai báo ở cpp nào; call-site
 * 4756: (data, size, 0, needleData, needleSize) → index; -1 = không thấy).
 * INFERRED: chữ ký theo call-site. */
longlong FUN_1400f8e60(const void *data, longlong size, longlong unused,
                      const void *needle, longlong needleSize);

/* ext: QByteArray::toStdString — precedent TrustedCoreTee.cpp:68 /
 * SoterTee.cpp:86-89 (Ghidra member-call trên struct opaque ⇒ helper). */
MsvcStdString *QByteArray_toStdString(QByteArray *ba, MsvcStdString *out);

/* ext: QByteArray::toHex — Ghidra render static trên struct opaque
 * (precedent TeegrisTee.cpp:86-91; CryptoEngine.cpp:212 dùng member style). */
QByteArray *QByteArray_toHexStatic(QByteArray *ba);

/* ext: QCryptographicHash (Qt5, provided by qt_ghidra_compat.h) */

/* ext: MSVC length/overflow guards & STL/string/crypto helpers (nửa sau Unisoc-b) */
void  FUN_1404571c0(void);                    /* ext: MSVC length guard (noreturn) — SoterTee.cpp:54 */
void  FUN_1404590b0(void);                    /* ext: throwVectorTooLong30 (noreturn) — FuchsiaTee.cpp:1537 */
void  FUN_140458c00(void *vec, uint64_t count);/* ext: allocEntry30Buffer — FuchsiaTee.cpp:1253 */
undefined8 *FUN_140466620(longlong *vec, undefined8 *insertPoint, undefined8 *movedElem);
                                              /* ext: vecGrowMoveElem0x60 — TrustedCoreTee.cpp:1008 */
void  FUN_140293c50(void *dst, const void *src);
                                              /* ext: MsvcStdString copy-assign (full) — FuchsiaTee.cpp:36 */
void *FUN_1400ff800(MsvcStdString *out, const void *data, size_t len);
                                              /* ext: MsvcStdString ctor (data,len) — TrustedCoreTee.cpp:53 */
void  FUN_14030e920(MsvcStdString *dst, const MsvcStdString *src);
                                              /* ext: MsvcStdString copy-assign — TrustedCoreTee.cpp:60 */
longlong *FUN_140295800(longlong *dst, const void *src, size_t n);
                                              /* ext: MsvcStdString assign (data,n) — TrustedCoreTee.cpp:56 */
void  FUN_140388140(MsvcStdString *out, uint64_t ctxNoise, MsvcStdString *salt8,
                    MsvcStdString *key17);    /* ext: derive(salt8, key17) — FuchsiaTee.cpp:59 */
bool  FUN_14048a240(longlong unused, char keymasterVer);
                                              /* ext: isKeymasterVersion3Or4 ((byte)(v - 3U) < 2) — file 06:13747 */
uint32_t FUN_140416ba0(void *platformB);      /* ext: platformForTeeType — AndroidDecryptPlatform.cpp */
QByteArray *FUN_140415bc0(QByteArray *out, int platform, void *vbmeta);
                                              /* ext: getRot — AndroidDecryptPlatform.cpp */
QByteArray *FUN_140415510(void *platformB, QByteArray *out, const void *paramsQList);
                                              /* ext: derivePlatformKey (structs.h §7 alias AndroidDecryptPlatform_derivePlatformKey) */
const void *EVP_sha256(void);                 /* ext: OpenSSL SHA-256 */
QByteArray *FUN_1405e09b0(QByteArray *out, const void *evpMd, const QByteArray *ikm,
                          const QByteArray *salt, const QByteArray *info, int outLen);
                                              /* ext: HKDF/KDF helper (OpenSSL EVP_sha256) — call-site @5397 & file 06:12514 */

/* ext: Qt5 logger + QDataStream (provided by qt_ghidra_compat.h) */

/* ext: RTTI TypeDescriptor cho std::any<SDerivationParams> (Ghidra symbol @5099/@5164/@5266:
 * qunlocking::CAndroidDecryptUnisocTrustOsHwkey::SDerivationParams::RTTI_Type_Descriptor,
 * địa chỉ 0x14357ec10 ⇒ ti+8 == 0x14357ec18 = kUnisocTargetTypeInfo trong fn 466fe0). */
extern const void *const
    CAndroidDecryptUnisocTrustOsHwkey_SDerivationParams_RTTI_Type_Descriptor;

/* ext: .rdata constants — Ghidra label (INFERRED: block/string tĩnh). */
extern const char DAT_141cf39b8;   /* @5257 — salt/tag static cho KeymasterMaster (468080) */
extern const char DAT_141cf39c8;   /* @4828 — salt/tag static cho gatekeeper (468080) */
extern const char DAT_00000010;    /* @4771 / @5073 / @5823 */
extern const char DAT_00000020;    /* @4772 / @5074 / @5825 */

/* ext: std::_Ref_count_obj2<>::vftable — Ghidra symbol @4439 (fn 466e20);
 * cùng symbol với PhysicalCracker.cpp:221-223. */
extern const void *const std__Ref_count_obj2_vftable;

/* ---- type_info target cho cast-like fn 466fe0 (Ghidra literal @4593) —
 * cùng hằng với kTrustedCoreTargetTypeInfo (TrustedCoreTee.cpp:112). ---- */
static const void *const kUnisocTargetTypeInfo =
    reinterpret_cast<const void *>(0x14357ec18);

namespace qunlocking {

/* ============================================================================
 * Helper nội bộ (fold idiom theo STYLE_GUIDE §5 — precedent FuchsiaTee.cpp
 * 203-245/714-744 + AndroidDecryptPlatform.cpp:45-53).
 * ============================================================================ */
namespace {

/* ext idiom: giải phóng buffer vector cấp phát theo kiểu aligned-new của
 * MSVC (Ghidra: capBytes > 0xFFF ⇒ raw pointer tại begin-8, sanity gap
 * ≤ 0x1F → _invalid_parameter_noinfo_noreturn; ngược lại delete thẳng begin)
 * — copy FuchsiaTee.cpp:205-219. */
void freeVectorBlock(void *begin, uint64_t capBytes)
{
    void *raw = begin;
    if (0xFFF < capBytes) {
        raw = *reinterpret_cast<void **>(reinterpret_cast<char *>(begin) - 8);
        const uint64_t gap = reinterpret_cast<uintptr_t>(begin) - 8 -
                             reinterpret_cast<uintptr_t>(raw);
        if (0x1F < gap)
            _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(raw);
}

/* ext idiom: giải phóng block heap của MsvcString — capacity > 0xF ⇒ nếu
 * capacity+1 > 0xFFF thì free header word tại data-8 (kèm sanity check
 * 0x1F), ngược lại free thẳng data — copy FuchsiaTee.cpp:221-243. */
void freeMsvcStringHeapBlock(MsvcStdString *str)
{
    if (str->capacity > 0xF && str->u.heap_ptr != nullptr) {
        char *data = str->u.heap_ptr;
        if (0xFFF < str->capacity + 1) {
            void **headerSlot = reinterpret_cast<void **>(data - 8);
            void *headerWord = *headerSlot;
            const uint64_t gap = static_cast<uint64_t>(
                reinterpret_cast<uintptr_t>(data) - 8 -
                reinterpret_cast<uintptr_t>(headerWord));
            if (gap > 0x1F) _invalid_parameter_noinfo_noreturn();
            thunk_FUN_140e3676c(headerWord);
        }
        else {
            thunk_FUN_140e3676c(data);
        }
    }
}

/* MSVC init-string rỗng: heap_ptr=0, size=0, cap=0xF, inline_buf[0]=0 —
 * dùng cho param_2 (out MsvcString) ở 2 nhánh early-return của fn 4670a0
 * (Ghidra 4713-4717/4917-4921) — copy SoterTee.cpp:229-236. */
void initEmptyMsvcString(MsvcStdString *s)
{
    s->u.heap_ptr = nullptr;
    s->size = 0;
    s->capacity = 0xF;
    s->u.inline_buf[0] = '\0';
}

/* MSVC detach idiom: cap > 0xF ⇒ heap ptr, ngược lại inline buf — dùng cho
 * needle/data trong fn 4670a0 (Ghidra 4736-4739/4748-4751/4752-4755) —
 * copy SoterTee.cpp:238-243. */
char *stringData(MsvcStdString *s)
{
    return (s->capacity > 0xF) ? s->u.heap_ptr : s->u.inline_buf;
}

/* MSVC clear-string: size=0, cap=0xF, byte0=0 → empty SSO — copy
 * FuchsiaTee.cpp:724-730. */
void clearString(MsvcStdString *s)
{
    s->size = 0;
    s->capacity = 0xF;
    reinterpret_cast<char *>(s)[0] = 0;
}

/* Copy 4 word MsvcString (union×2 + size + capacity) — bước đầu move-idiom
 * trong ctor (source clear param ngay sau khi copy word) — copy
 * FuchsiaTee.cpp:732-742. */
void copyStringWords(MsvcStdString *dst, const MsvcStdString *src)
{
    uint64_t *dw = reinterpret_cast<uint64_t *>(dst);
    const uint64_t *sw = reinterpret_cast<const uint64_t *>(src);
    dw[0] = sw[0];
    dw[1] = sw[1];
    dw[2] = sw[2];
    dw[3] = sw[3];
}

/* ext: MSVC interlocked decrement — Ghidra: LOCK()/UNLOCK() quanh
 * *(int*)(ctrl+offset). Trả về giá trị CŨ (Ghidra so sánh old == 1) —
 * copy AndroidDecryptPlatform.cpp:45-53 (QAtomicInt _Uses/_Weak). */
int atomicDecAndTestOld(void *ctrl, int offset)
{
    int *slot = reinterpret_cast<int *>(reinterpret_cast<char *>(ctrl) + offset);
    const int oldValue = *slot;
    *slot = oldValue - 1;
    return oldValue;
}

/* ext idiom: nhả control block cặp shared_ptr — Ghidra: _Uses-- (ctrl+0x08);
 * old == 1 ⇒ ctrl vft[0] (destroy object); _Weak-- (ctrl+0xC); old == 1 ⇒
 * ctrl vft[1] (dispose control block). Fold từ releaseEngineRef
 * (AndroidDecryptPlatform.cpp:175-190) + EngineControlBlockVtbl
 * (crypto_engine.h:152-157). */
void releaseCtrlBlock(void *ctrl)
{
    if (ctrl != nullptr) {
        const int oldUses = atomicDecAndTestOld(ctrl, 0x08);   /* _Uses-- */
        if (oldUses == 1) {
            const EngineControlBlockVtbl *vt =
                *reinterpret_cast<EngineControlBlockVtbl *const *>(ctrl);
            vt->destroyObject(ctrl);                            /* vft[0] */
            const int oldWeak = atomicDecAndTestOld(ctrl, 0x0C); /* _Weak-- */
            if (oldWeak == 1)
                vt->disposeBlock(ctrl);                         /* vft[1] */
        }
    }
}

} // namespace

/* ============================================================================
 * CUnisocTrustOsKeymaster — helper keymaster Unisoc TrustOS.
 * Bang chứng: Ghidra vftable symbol @4270 (trong ctor fn 466b00):
 *   qunlocking::_anon_FE28CFA2::CUnisocTrustOsKeymaster::vftable
 * Layout INFERRED từ fn 466b00 (ctor) + 466e50 (deleting dtor):
 *   +0x00 vftable
 *   +0x08 byte flag08 = 1              (Ghidra 4269)
 *   +0x10 void*  engineObject          (Ghidra 4273: move từ param_2[0])
 *   +0x18 void*  engineCtrl            (Ghidra 4274: move từ param_2[1];
 *                                       dtor 466e50 release @4457)
 *   +0x20 VectorHeader vec30           (vector<Entry30> — Ghidra 4277-4279
 *                                       zero + 4325 FUN_140457ad0 4 template;
 *                                       dtor clear qua FUN_140458fb0 @4456)
 * ============================================================================ */
extern const void *const CUnisocTrustOsKeymaster_vftable;

struct CUnisocTrustOsKeymaster {
    const void **vftable;      /* +0x00 */
    uint8_t      flag08;       /* +0x08: Ghidra ghi byte = 1 (4269) */
    char         pad09[7];     /* +0x09..+0x0F */
    void        *engineObject; /* +0x10 — EngineRef.object */
    void        *engineCtrl;   /* +0x18 — EngineRef.controlBlock */
    VectorHeader vec30;        /* +0x20 */
};

/* ============================================================================
 * CAndroidDecryptUnisocTrustOsHwkey — hardware key deriver cho Unisoc TrustOS.
 * EVIDENCE: Ghidra RTTI symbol @5099/@5164/@5266 (trong fn 467a30):
 *   qunlocking::CAndroidDecryptUnisocTrustOsHwkey::SDerivationParams::RTTI_Type_Descriptor
 * Layout INFERRED từ fn 468700 (make_shared alloc 0x28 B = _Ref_count_obj2
 *   header 0x10 B + object 0x18 B tại ctrl+0x10) và các hàm 467860/468080/468a80/468b00:
 *   +0x00 int32 keySizeHint        (0 = thử cả 0x10 và 0x20; ≠ 0 = cố định)
 *   +0x04 int32 deriveVersionHint  (0 = thử cả v1 và v2; 1 hoặc 2 = cố định)
 *   +0x08 CAndroidDecryptPlatform *platform  (copy từ tee+0x18 @5686)
 *   +0x10 void *platformCtrl                 (copy từ tee+0x20 kèm _Uses++ @5677-5687)
 * ============================================================================ */
struct CAndroidDecryptUnisocTrustOsHwkey {
    struct SDerivationParams {
        int32_t keySize;        /* +0x00: 0x10 hoặc 0x20 */
        int32_t deriveVersion;  /* +0x04: 0 (legacy/raw), 1 (versioned v1), 2 (versioned v2) */
    };
    int32_t                  m_keySizeHint;       /* +0x00 (init 0 @5685) */
    int32_t                  m_deriveVersionHint; /* +0x04 (init 0 @5685) */
    CAndroidDecryptPlatform *m_platform;          /* +0x08 */
    void                    *m_platformCtrl;      /* +0x10 */
};

/* Tham số getGatekeeperHmacKey — Ghidra param_2 của FUN_1404682a0 (longlong*):
 * cùng layout TrustedCoreGkHmacParams / FuchsiaPasswordHandle:
 *   +0x00 data (password_handle_t), +0x08 size (phải = 0x3a),
 *   +0x10 MsvcStdString OUT gatekeeper master key (move-assign từ deriveGatekeeperKey),
 *   +0x30 MsvcStdString OUT derived handle header (FUN_140388140(salt8, key17)),
 *   +0x70 MsvcStdString/buffer OUT hmac sig material (min(0x20, size-0x19) B tại data+0x19),
 *   +0x90 uint32_t flags = 0. */
struct UnisocGkHmacParams {
    const uint8_t *data;              /* +0x00 — param_2[0] */
    uint64_t       size;              /* +0x08 — param_2[1] (0x3a) */
    MsvcStdString  masterKey;         /* +0x10 — param_2 + 2..5 */
    MsvcStdString  derivedHeader;     /* +0x30 — param_2 + 6..9 */
    char           pad50[0x20];       /* +0x50..+0x6F */
    MsvcStdString  hmacMaterial;      /* +0x70 — param_2 + 0xe..0x11 */
    uint32_t       flags;             /* +0x90 — *(uint32_t*)(param_2 + 0x12) */
};

/* ============================================================================
 * CAndroidDecryptUnisocTrustOsTee — ANDROID_TEE_UNISOC_TRUSTOS = 8
 * (android_unlocking_structs.h:73 — "teecfg + versioned_v2"); sizeof 0x50 B
 * (alloc مع _Ref_count_obj2 = 0x10 + object 0x40 B; AndroidDecrypt.h:108-115:
 * base ctor + vftable; zero +0x28..+0x38).
 * Layout object 0x40 B (INFERRED từ fn 4670a0 / 4682a0 / 4685f0 / 468680 / 468700):
 *   +0x00 vftable (CAndroidDecryptTeeVtbl — slots [0]..[6], android_decrypt_tee.h)
 *   +0x08 void *m_blobPlatform      (pair #1 object — đọc partition "teecfg"/"vbmeta" qua FUN_14041b2b0)
 *   +0x10 void *m_blobPlatformCtrl  (pair #1 control block)
 *   +0x18 CAndroidDecryptPlatform *m_platform (pair #2 object)
 *   +0x20 void *m_platformCtrl      (pair #2 control block)
 *   +0x28 CAndroidDecryptUnisocTrustOsHwkey *m_hwkey (+0x28 = m_trustosReserved[0])
 *   +0x30 void *m_hwkeyCtrl         (shared_ptr control block _Ref_count_obj2, +0x30 = m_trustosReserved[1])
 *   +0x38 CUnisocTrustOsKeymaster *m_keymaster (unique_ptr, +0x38 = m_trustosReserved[2])
 * ============================================================================ */
class CAndroidDecryptUnisocTrustOsTee : public CAndroidDecryptTee {
public:
    static const CAndroidDecryptTeeVtbl vftable; /* EVIDENCE: Ghidra symbol */
    CAndroidDecryptUnisocTrustOsTee(EngineRef refA, EngineRef refB);

    /* vft [1] +0x08 — FUN_140468700 */
    static undefined8 initializeTee(longlong self, undefined8 param2,
                                    undefined8 param3, undefined8 param4);
    /* vft [3] +0x18 — FUN_1404682a0 */
    static ulonglong getGatekeeperHmacKeyTee(undefined8 *self, longlong *gkParams,
                                             undefined8 param3, undefined8 param4);
    /* vft [4] +0x20 — FUN_1404685f0 */
    static ulonglong getAesKeyMaterialTee(longlong self, uint32_t *params);
    /* vft [5] +0x28 — FUN_140468680 */
    static ulonglong getRsaKeyMaterialTee(longlong self, uint32_t *params);

    uint64_t m_trustosReserved[3];   /* +0x28 m_hwkey, +0x30 m_hwkeyCtrl, +0x38 m_keymaster */
};

/* ---- Forward declarations nội bộ (Unisoc-b helpers gọi bởi fn 4670a0 @4759/@4827/@4868
 *      và gọi chéo giữa 467a30/468080/468bc0) ---- */
QByteArray *deriveHwkeyRaw(longlong hwkey, QByteArray *out, longlong tagPtr,
                           longlong keySize, int paramsPtrLow);      /* FUN_140467860 */
QByteArray *deriveHwkeyVersioned(longlong hwkey, QByteArray *out, const char *contextStr,
                                 int contextLen, const char *salt16, int param6,
                                 int param7, int outSize, longlong paramsPtr); /* FUN_140468080 */
undefined8 *buildVersionedDerivationCandidates(int *hwkeyHints,
                                               void *vecOut);        /* FUN_140468b00 */
QByteArray *buildVersionedDerivationInput(undefined8 hwkeyUnused, QByteArray *out,
                                          const char *contextStr, int contextLen,
                                          const char *salt16, int param6, int param7,
                                          longlong paramsPtr);       /* FUN_140468bc0 */

/* ---- 10 hàm nửa đầu (fn 1–5) ---- */

/* ============================================================================
 * [VA: 0x140466b00 | MOBILeditForensic.exe.c:730765 | FUN_140466b00]
 * Reconstructed: CUnisocTrustOsKeymaster_ctor — INFERRED: ctor helper
 *                keymaster Unisoc TrustOS (tên lớp từ vftable symbol @4270:
 *                qunlocking::_anon_FE28CFA2::CUnisocTrustOsKeymaster::vftable).
 * Original unit: AndroidDecryptUnisocTrustOsTee.cpp (§4.2: không có logger)
 * Ghidra: 4269-4279 — byte@+0x08 = 1; vftable; noise double-zero +0x10/+0x18
 *   rồi MOVE pair param_2 (EngineRef {object, controlBlock}) → self+0x10/+0x18,
 *   zero nguồn; vec30 zero +0x20..+0x37.
 *   4280-4286 — copy 4 word param_3 (MsvcString) → template entry0.text rồi
 *   clear param_3 (move-idiom).
 *   4287-4324 — dựng template 4×Entry30 trên block stack local_f8 (stride
 *   0x30), render theo FuchsiaTee.cpp:790-801:
 *     entry0 = {code 0, text = move(param_3), flag 1}
 *     entry1 = {code 0, text = heap(0x110): 0x108 byte 0xFF + NUL@0x108,
 *               size 0x108, cap 0x10f, flag 1}
 *     entry2 = {code 0, text = heap(0x80): 0x70 byte 0xFF + NUL@0x70,
 *               size 0x70, cap 0x7f, flag 1}
 *     entry3 = {code 2, text = "" (empty SSO), flag 0}
 *   4325 — FUN_140457ad0(self+0x20, tmpl, 4); 4326 — dọn 4 template
 *   (_eh_vector_destructor_iterator_ + FUN_1403ea740).
 *   Tail 4327-4359 — DEAD tại runtime: release ctrl param_2[1] (đã zero
 *   @4276), free heap param_3 (cap đã reset 0xF @4284), reset param_3 lần 2
 *   (no-op). Giữ verbatim + chú thích.
 * ============================================================================ */
CUnisocTrustOsKeymaster *CUnisocTrustOsKeymaster_ctor(CUnisocTrustOsKeymaster *self,
                                                     EngineRef *refPair,
                                                     MsvcStdString *arg3)
{
    self->flag08 = 1;                             /* Ghidra 4269 */
    self->vftable = reinterpret_cast<const void **>(
        const_cast<void *>(CUnisocTrustOsKeymaster_vftable)); /* Ghidra 4270 */

    /* Ghidra 4271-4276: noise double-zero rồi move pair param_2 →
     * self+0x10/+0x18 (EngineRef), zero nguồn. */
    self->engineObject = nullptr;                /* 4271 */
    self->engineCtrl = nullptr;                  /* 4272 */
    self->engineObject = refPair->object;        /* 4273 */
    self->engineCtrl = refPair->controlBlock;    /* 4274 */
    refPair->object = nullptr;                   /* 4275 */
    refPair->controlBlock = nullptr;              /* 4276 */

    /* Ghidra 4277-4279: vec30 = {0,0,0}. */
    self->vec30.begin = self->vec30.end = self->vec30.capEnd = nullptr;

    /* ---- template 4×Entry30 (Ghidra block local_f8..local_40) ---- */
    Entry30 tmpl[4];
    memset(tmpl, 0, sizeof tmpl);

    /* entry0 (4280-4288): text = move(param_3) — copy 4 word rồi clear. */
    copyStringWords(&tmpl[0].text, arg3);         /* 4280-4283 */
    clearString(arg3);                            /* 4284-4286 */
    tmpl[0].code = 0;                             /* 4287 — local_f8[0] = 0 */
    tmpl[0].flag = 1;                             /* 4288 — local_d0 = 1 */

    /* entry1 (4289-4297): heap 0x110 — 0x108 byte 0xFF + NUL tại 0x108. */
    char *blob = static_cast<char *>(FUN_140e361a4(0x110));  /* 4289 */
    memset(blob, -1, 0x108);                      /* 4290 */
    blob[0x108] = '\0';                          /* 4291 */
    tmpl[1].code = 0;                             /* 4292 — local_c8 = 0 */
    /* 4293 — uStack_b8 = 0: word1 union (inline_buf[8..15]) không dùng,
     * memset phía trên đã zero. */
    tmpl[1].text.size = 0x108;                    /* 4294 — local_b0 */
    tmpl[1].text.capacity = 0x10F;                /* 4295 — uStack_a8 = alloc−1 */
    tmpl[1].flag = 1;                             /* 4296 — local_a0 = 1 */
    tmpl[1].text.u.heap_ptr = blob;               /* 4297 — local_c0 = pvVar6 */

    /* entry2 (4298-4318): heap 0x80 — 14 qword 0xFF (0x70 byte) + NUL@0x70. */
    char *mask = static_cast<char *>(FUN_140e361a4(0x80));   /* 4298 */
    memset(mask, -1, 0x70);                       /* 4299-4312 */
    mask[0x70] = '\0';                           /* 4313 */
    tmpl[2].code = 0;                             /* 4314 — local_98 = 0 */
    tmpl[2].text.size = 0x70;                     /* 4316 — local_80 */
    tmpl[2].text.capacity = 0x7F;                 /* 4317 — uStack_78 = alloc−1 */
    tmpl[2].flag = 1;                             /* 4318 — local_70 = 1 */
    tmpl[2].text.u.heap_ptr = mask;               /* 4298 — local_90 */

    /* entry3 (4319-4324): {code 2, text = "" empty SSO, flag 0}. */
    tmpl[3].code = 2;                             /* 4319 — local_68 = 2 */
    tmpl[3].text.capacity = 0xF;                  /* 4323 — uStack_48 = 0xf */
    /* 4320-4322/4324 — word/size/flag = 0: memset phía trên đã zero. */

    FUN_140457ad0(&self->vec30, tmpl, 4);         /* 4325 */
    _eh_vector_destructor_iterator_(tmpl, 0x30, 4, FUN_1403ea740);  /* 4326 */

    /* ---- Ghidra 4327-4359: tail DEAD tại runtime (giữ verbatim) ----
     * 4327-4345 — plVar4 = param_2[1] đã zero @4276 ⇒ release no-op.
     * 4346-4356 — 0xF < param_3[3] false (cap reset 0xF @4284) ⇒ free no-op.
     * 4357-4359 — reset param_3 lần 2 (no-op). */
    releaseCtrlBlock(refPair->controlBlock);      /* 4327-4345 */
    freeMsvcStringHeapBlock(arg3);                /* 4346-4356 */
    clearString(arg3);                            /* 4357-4359 */
    return self;                                   /* 4360 */
}

/* ============================================================================
 * [VA: 0x140466d70 | MOBILeditForensic.exe.c:730896 | FUN_140466d70]
 * Reconstructed: releaseCtrlAt08 — INFERRED: giải phóng control block tại
 *                slot +0x08 của một EngineRef-shaped pair
 *                ({object@+0x00, controlBlock@+0x08} — crypto_engine.h:147-150).
 *                Không thấy caller trong tập carved — giữ nguyên thân hàm.
 * Original unit: AndroidDecryptUnisocTrustOsTee.cpp (§4.2: không có logger)
 * Ghidra: 4373-4392 — plVar4 = *(longlong **)(param_1 + 8); idiom
 *   _Uses--/destroy object/dispose block = releaseCtrlBlock (fold).
 * ============================================================================ */
void releaseCtrlAt08(longlong owner)
{
    /* Ghidra 4373: ctrl slot tại +0x08 — EngineRef shape */
    releaseCtrlBlock(*reinterpret_cast<void **>(owner + 0x08));
}

/* ============================================================================
 * [VA: 0x140466e20 | MOBILeditForensic.exe.c:730970 | FUN_140466e20]
 * Reconstructed: refCountObjDeletingDtorThunk — copy PhysicalCracker.cpp
 *                435-441 (cùng symbol std::_Ref_count_obj2<>::vftable):
 *                reset vft về _Ref_count_obj2::vftable rồi operator delete
 *                nếu flag bit0. Không thấy caller trong tập carved.
 * Original unit: AndroidDecryptUnisocTrustOsTee.cpp (§4.2: thunk không logger)
 * Ghidra: 4436-4444.
 * ============================================================================ */
inline void *refCountObjDeletingDtorThunk(void *block, uint64_t flags)
{
    *reinterpret_cast<const void **>(block) = std__Ref_count_obj2_vftable;
    if ((flags & 1) != 0)
        thunk_FUN_140e3676c(block);                /* ext: operator delete */
    return block;
}

/* ============================================================================
 * [VA: 0x140466e50 | MOBILeditForensic.exe.c:730982 | FUN_140466e50]
 * Reconstructed: CUnisocTrustOsKeymaster_dtor — deleting-dtor thunk family
 *   (flag bit0 ⇒ operator delete): clear vector Entry30 tại self+0x20 rồi
 *   release control block tại self+0x18 (engineCtrl).
 * Original unit: AndroidDecryptUnisocTrustOsTee.cpp (§4.2: không có logger)
 * Ghidra: 4456 — FUN_140458fb0(self+0x20) (clearVector30 ext);
 *   4457-4475 — release ctrl self+0x18 (idiom atomic _Uses/_Weak);
 *   4476-4478 — if ((param_2 & 1) != 0) operator delete(self);
 *   4479 — return self.
 * ============================================================================ */
void *CUnisocTrustOsKeymaster_dtor(void *self, uint32_t flags)
{
    FUN_140458fb0(reinterpret_cast<VectorHeader *>(
        reinterpret_cast<char *>(self) + 0x20));    /* Ghidra 4456 */

    /* Ghidra 4457-4475: plVar4 = *(longlong **)(self+0x18) — releaseCtrlBlock */
    releaseCtrlBlock(*reinterpret_cast<void **>(
        reinterpret_cast<char *>(self) + 0x18));

    if ((flags & 1) != 0)
        thunk_FUN_140e3676c(self);                 /* Ghidra 4476-4478 */
    return self;                                   /* Ghidra 4479 */
}

/* ============================================================================
 * [VA: 0x140466ee0 | MOBILeditForensic.exe.c:731019 | FUN_140466ee0]
 * Reconstructed: releaseStreamObject — INFERRED: gọi vft slot [2] (+0x10)
 *   với flag 1 (deleting-dtor thunk family — cùng idiom
 *   callVftSlot2DeletingThunk PhysicalCracker.cpp:478-489). Không thấy
 *   caller trong tập carved.
 * Original unit: AndroidDecryptUnisocTrustOsTee.cpp (§4.2: thunk không logger)
 * Ghidra: 4483-4493 — nếu param_1 != 0 thì (**(code**)(*param_1 + 0x10))
 *   (param_1, 1); giữ 2 WARNING comments (jumptable 0x140466eed).
 * ============================================================================ */
void releaseStreamObject(void *self)
{
    if (self == nullptr)
        return;

    // WARNING: Could not recover jumptable at 0x000140466eed. Too many branches
    // WARNING: Treating indirect jump as call
    void *vft = *reinterpret_cast<void **>(self);
    void (**slot2)(void *, int) = reinterpret_cast<void (**)(void *, int)>(
        reinterpret_cast<char *>(vft) + 0x10);
    (*slot2)(self, 1);
}

/* ---- fn 6–10 ---- */

/* ============================================================================
 * [VA: 0x140466f00 | MOBILeditForensic.exe.c:731033 | FUN_140466f00]
 * Reconstructed: releaseCtrlAt20 — INFERRED: giải phóng control block tại
 *                slot +0x20 của owner có 2 cặp EngineRef
 *                ({obj@+0x18, ctrl@+0x20} = pair #2 — CAndroidDecryptOperations
 *                m_keystoreRef, AndroidDecrypt.h:124-131). Không thấy caller
 *                trong tập carved — giữ nguyên thân hàm.
 * Original unit: AndroidDecryptUnisocTrustOsTee.cpp (§4.2: không có logger)
 * Ghidra: 4505-4524 — plVar4 = *(longlong **)(param_1 + 0x20); idiom
 *   _Uses--/destroy object/dispose block = releaseCtrlBlock (fold).
 * ============================================================================ */
void releaseCtrlAt20(longlong owner)
{
    /* Ghidra 4505: ctrl slot tại +0x20 — owner pair #2 */
    releaseCtrlBlock(*reinterpret_cast<void **>(owner + 0x20));
}

/* ============================================================================
 * [VA: 0x140466f50 | MOBILeditForensic.exe.c:731066 | FUN_140466f50]
 * Reconstructed: variant40MoveAssign — INFERRED: move-assign sub-object
 *   0x40 B (8 word, word i = +0x08*i) — twin variant60MoveAssign cho
 *   OwnedVariant60 0x60 B (FuchsiaTee.cpp:1154-1206); cùng idiom tag&3:
 *   tag1 = steal (move w5/w6, reset tag nguồn), tag2 = dst[6] = src[6] rồi
 *   vcall slot[2](+0x10) NO-arg của object tại src[6] (moveClone — kết quả
 *   bỏ), tag0/3 = POD copy w0..w6. Không destroy dst/src (khác twin).
 * Original unit: AndroidDecryptUnisocTrustOsTee.cpp (§4.2: không có logger)
 * Ghidra: 4528-4564. Callers: @5125/5190/5292 ∈ fn 67860/68080 (Unisoc-b:
 *   FUN_140466f50(puVar8 + 4, &local_98)); unit 03: 03_tee_huawei_kirin
 *   _trustedcore.c:1195/1264 (qua TrustedCoreTee moveElemRange0x60 @1146 —
 *   ext decl TrustedCoreTee.cpp:107-109 "copy/move sub-object 0x40 B").
 * ============================================================================ */
void variant40MoveAssign(undefined8 *dst, undefined8 *src)
{
    /* Ghidra 4536-4537: dst[7] = src[7] — copy tag word trước. */
    const undefined8 tag = src[7];
    dst[7] = tag;

    /* Ghidra 4538-4551: dispatch theo tag & 3. */
    const uint t = static_cast<uint>(tag) & 3;
    if (t == 1) {
        /* Ghidra 4540-4544: steal — move w6/w5, reset tag nguồn = 0. */
        dst[6] = src[6];                            /* Ghidra 4541 */
        dst[5] = src[5];                            /* Ghidra 4542 */
        src[7] = 0;                                 /* Ghidra 4543 */
        return;                                     /* Ghidra 4544 */
    }
    if (t == 2) {
        /* Ghidra 4546-4550: dst[6] = src[6]; vcall (**(code**)(src[6] +
         * 0x10))() — slot [2] của object tại src[6], NO arg (kết quả bỏ). */
        const undefined8 manager = src[6];           /* Ghidra 4547 */
        dst[6] = manager;                            /* Ghidra 4548 */
        void (**slot2)(void) = reinterpret_cast<void (**)(void)>(
            reinterpret_cast<char *>(manager) + 0x10);
        (*slot2)();                                   /* Ghidra 4549 */
        return;                                      /* Ghidra 4550 */
    }
    /* Ghidra 4553-4562: tag 0/3 — POD copy w0..w6, theo đúng thứ tự Ghidra
     * (đọc w1/w3/w5 vào uVar3 rồi ghi; w0 trước). */
    const undefined8 w1 = src[1];                    /* Ghidra 4553 */
    dst[0] = src[0];                                /* Ghidra 4554 */
    dst[1] = w1;                                     /* Ghidra 4555 */
    const undefined8 w3 = src[3];                    /* Ghidra 4556 */
    dst[2] = src[2];                                /* Ghidra 4557 */
    dst[3] = w3;                                     /* Ghidra 4558 */
    const undefined8 w5 = src[5];                    /* Ghidra 4559 */
    dst[4] = src[4];                                /* Ghidra 4560 */
    dst[5] = w5;                                     /* Ghidra 4561 */
    dst[6] = src[6];                                /* Ghidra 4562 */
}

/* ============================================================================
 * [VA: 0x140466fc0 | MOBILeditForensic.exe.c:731106 | FUN_140466fc0]
 * Reconstructed: throwVectorTooLong — INFERRED: thunk
 *   std::_Xlength_error("vector too long") cho vector phần tử 8 B
 *   (copyRangeToNewVector FUN_140466a10 max_size guard — noreturn).
 * Original unit: AndroidDecryptUnisocTrustOsTee.cpp (§4.2: thunk không logger)
 * Ghidra: 4567-4572 — noreturn std::_Xlength_error("vector too long");
 *   caller: copyRangeToNewVector FUN_140466a10 (unit 03 — TrustedCoreTee.cpp
 *   :1220; ext decl TrustedCoreTee.cpp:44 "MSVC overflow throw (noreturn) -
 *   46a10"). Twin: throwVectorTooLong60/18/30 (FuchsiaTee.cpp:1511/1524/1537).
 * ============================================================================ */
void throwVectorTooLong(void)
{
    std::_Xlength_error("vector too long");          /* noreturn */
}

/* ============================================================================
 * [VA: 0x140466fe0 | MOBILeditForensic.exe.c:731115 | FUN_140466fe0]
 * Reconstructed: castSplitDwordThrowToTarget — INFERRED: dynamic_cast-like
 *   (type_info tại *(param_2 + 0x58) & ~3, target 0x14357ec18 =
 *   kUnisocTargetTypeInfo — cùng hằng kTrustedCoreTargetTypeInfo,
 *   TrustedCoreTee.cpp:112) + split qword thành 2 int32 vào outPair chỉ khi
 *   slot tương ứng đang 0; mismatch/null ⇒ FUN_140417db0 (bad_cast,
 *   noreturn). Style: castThrowToTarget TrustedCoreTee.cpp:1159-1171.
 * Original unit: AndroidDecryptUnisocTrustOsTee.cpp (§4.2: không có logger)
 * Ghidra: 4575-4609 — param_1/param_2 scalar longlong (offset byte: +0x10
 *   out int[2], +0x20 value slot, +0x58 type_info slot). Không thấy caller
 *   trong tập carved.
 * ============================================================================ */
void castSplitDwordThrowToTarget(longlong param1, longlong param2)
{
    /* Ghidra 4584: piVar1 = *(int **)(param_1 + 0x10) — out int[2]. */
    int *outPair = *reinterpret_cast<int **>(param1 + 0x10);

    /* Ghidra 4585-4586: puVar5 = param_2 + 0x20; null ⇒ LAB_14046703e
     * (bad_cast). Geometry Ghidra — giữ verbatim. */
    undefined8 *slot = reinterpret_cast<undefined8 *>(param2 + 0x20);
    if (slot == nullptr)
        FUN_140417db0();                           /* bad_cast (noreturn) */

    /* Ghidra 4587-4595: ti = *(param_2 + 0x58) & ~3; ti == 0 hoặc
     * __std_type_info_compare(ti + 8, 0x14357ec18) != 0 ⇒ puVar5 = 0
     * (LAB_140467015) rồi rơi xuống bad_cast phía dưới. */
    const uintptr_t ti = *reinterpret_cast<ulonglong *>(param2 + 0x58) &
                         static_cast<uintptr_t>(0xfffffffffffffffc);
    if (ti == 0 ||
        __std_type_info_compare(reinterpret_cast<const void *>(ti + 8),
                                kUnisocTargetTypeInfo) != 0) {
        slot = nullptr;                             /* Ghidra 4590 */
    }

    if (slot != nullptr) {                          /* Ghidra 4596 */
        const undefined8 value = *slot;             /* Ghidra 4597 */
        if (*outPair == 0)                           /* Ghidra 4598 */
            *outPair = static_cast<int>(value);     /* 4599 — low dword */
        if (outPair[1] == 0)                         /* Ghidra 4601 */
            outPair[1] = static_cast<int>(value >> 0x20);
                                                  /* 4602 — high dword */
        return;                                    /* Ghidra 4604 */
    }

    // WARNING: Subroutine does not return
    FUN_140417db0();                                /* Ghidra 4606-4608 */
}

/* ============================================================================
 * [VA: 0x1404670a0 | MOBILeditForensic.exe.c:731181 | FUN_1404670a0]
 * Reconstructed: deriveGatekeeperKey — INFERRED: derive gatekeeper master key
 *   từ partition "teecfg": seed builder FUN_14041b2b0 đọc partition vào
 *   scratch; hash tag "hwkey_derive_versioned_v2" → toHex → toStdString (S2);
 *   tìm marker "derive_versioned_v2" (memchr 'd' + memcmp 0x13) rồi
 *   indexOf(S2) trong scratch; found ⇒ FUN_140468b00(versionPtr, &seedTag),
 *   not-found ⇒ copyRangeToNewVector từ range static/version word; span
 *   ((end−begin) & ~7) == 8 ⇒ phái sinh key (FUN_140468080 có salt /
 *   FUN_140467860) → toStdString(param_2); span khác ⇒ qWarning 128.
 *   param_1 self-ish: +0x08 blobPlatform (chunk-1 ext decl @88), +0x28
 *   versionPtr int* (= m_trustosReserved[0] theo AndroidDecrypt.h:114);
 *   param_3 UNUSED; param_4 → FUN_14041b2b0 arg4. Caller: fn 682a0 @5438
 *   (Unisoc-b).
 * Original unit: AndroidDecryptUnisocTrustOsTee.cpp (§4.2: 2 logger pair —
 *   dòng 118 (0x76) "Failed reading teecfg partition" + 128 (0x80) "Gatekeeper
 *   master key is ambiguous"; stream-release vcall fold vào qWarning — RAII).
 * Ghidra: 4639-4961. Ghi chú:
 *   - Slot Ghidra reused: local_res8 = param_1 @4689 → logger stream sret
 *     @4706/4910 (fold qWarning) → @4827/4868 local_res8[5] = param_1[5] =
 *     versionPtr arg0, &local_res8 = QByteArray temp-out (ghi đè); local_e8 =
 *     QByteArray hash-out @4729 → word range @4771/4780; local_res20 = temp
 *     QByteArray @4733 → word range @4777; local_98 = seedTag → outStruct
 *     FUN_140468b00 @4759.
 *   - Typo "gadekeeper" NGUYÊN BẢN trong "com.android.trusty.gadekeeper hmac
 *     key" (@4826/4828); 0x141cf38d0 = literal thô (@4868).
 *   - LAB_1404671f9 @4958 (thunk_FUN_140e3676c(pppppppuVar14); return
 *     param_2) — fold freeMsvcStringHeapBlock(&scratch) + return tại cả 3 exit
 *     (size==0 @4718-4724, size==8 @4856-4865/4896-4905, ambiguous
 *     @4946-4952); check gap @4954 (0x1f < lVar8 − 8U) nằm trong helper.
 *   - Block @4797-4806 / @4807-4819 DEAD tại runtime (move @4788-4796 đã
 *     zero nguồn) — giữ verbatim + chú thích.
 * ============================================================================ */
MsvcStdString *deriveGatekeeperKey(undefined8 *param1, MsvcStdString *param2,
                                   undefined8 param3, undefined8 param4)
{
    /* Ghidra 4689: local_res8 = param_1 (self-ish) — slot bị ghi đè nhiều lần:
     * logger stream sret @4706/4910 (fold qWarning), QByteArray temp-out
     * @4827/4868; local_res8[5] = param_1[5] = versionPtr. */
    undefined8 *localRes8 = param1;

    /* Ghidra 4684-4688: seedTag = MsvcString SSO "teecfg" tại &local_98 —
     * word0 = 0x676663656574 ("teecfg" LE: 74 65 65 63 66 67 + 2 byte cao 0),
     * word1 (uStack_90) = 0, size (local_88) = 6, cap (uStack_80) = 0xF.
     * local_58 = 0 @4684 = noise/partial-init slot (kề local_50 — không đọc). */
    MsvcStdString seedTag;                            /* Ghidra local_98 */
    *reinterpret_cast<uint64_t *>(seedTag.u.inline_buf + 8) = 0; /* Ghidra 4685 */
    seedTag.size = 6;                                  /* Ghidra 4686 */
    seedTag.capacity = 0xF;                           /* Ghidra 4687 */
    *reinterpret_cast<uint64_t *>(seedTag.u.inline_buf) =
        0x676663656574ULL;                            /* Ghidra 4688 */

    /* Ghidra 4690: seed builder — đọc partition "teecfg" vào scratch
     * (param_1[1] = blobPlatform; param_4 = arg4). */
    MsvcStdString scratch;                             /* Ghidra local_b8 */
    FUN_14041b2b0(reinterpret_cast<void *>(param1[1]), &scratch,
                  &seedTag, reinterpret_cast<void *>(param4));

    /* Ghidra 4691-4703: destroy seedTag temp — freeMsvcStringHeapBlock
     * (cap > 0xF ⇒ header word tại data−8 + sanity gap 0x1F) + clearString
     * (size=0, cap=0xF, byte0=0; Ghidra: local_98 &= ~0xFF @4703). */
    freeMsvcStringHeapBlock(&seedTag);
    clearString(&seedTag);

    if (scratch.size == 0) {                          /* Ghidra 4704 */
        /* QMessageLogger — AndroidDecryptUnisocTrustOsTee.cpp:118 (0x76), QtMsgType 2 */
        qWarning() << "Failed reading teecfg partition";
                                              /* Ghidra 4705-4709 */
        /* Ghidra 4710-4712: stream-release vcall (**(code**)*local_res8)
         * (local_res8, 1) — RAII thay thế (fold vào qWarning). */

        /* Ghidra 4713-4717: initEmptyMsvcString(param_2). */
        initEmptyMsvcString(param2);

        /* Ghidra 4718-4724 + 4954-4957 + LAB_1404671f9 @4958-4960: free
         * scratch — cap < 0x10 (SSO) ⇒ return luôn; ngược lại resolve block
         * (cap+1 > 0xFFF ⇒ header word tại data−8, sanity gap 0x1F) rồi free
         * tại LAB — fold freeMsvcStringHeapBlock + return. */
        freeMsvcStringHeapBlock(&scratch);
        return param2;
    }

    /* ---- else @4726: hash pipeline + search + derive ---- */
    {
        /* Ghidra 4727: lVar8 = -1 — strlen counter của key literal @4822. */
        longlong keyLen = -1;

        /* Ghidra 4728: QByteArray temp = literal tag. */
        QByteArray tag(reinterpret_cast<const char *>("hwkey_derive_versioned_v2"), -1);

        /* Ghidra 4729: hash → local_e8 — algo không recover (Ghidra cast
         * (Algorithm)local_res18); sret = hashOut. */
        QByteArray hashOut;                            /* Ghidra local_e8 */
        QByteArray *pQVar10 = QCryptographicHash::hash(&hashOut, &tag, 0);

        /* Ghidra 4731: toHex → hex string. */
        pQVar10 = QByteArray_toHexStatic(pQVar10);

        /* Ghidra 4732: toStdString → S2 — sret = S2 (local_d8..local_c0;
         * khác @4830/4870: sret = param_2). */
        MsvcStdString s2;                              /* Ghidra local_d8 */
        QByteArray_toStdString(pQVar10, &s2);

        /* Ghidra 4733-4735: ~QByteArray(local_res20, local_e8, local_res18)
         * — RAII thay thế. */

        /* ---- search loop @4736-4768 ---- */
        bool bVar3 = false;                            /* Ghidra 4761/4786 */
        bool bVar4 = false;                            /* Ghidra 4760/4785 */
        bool bVar5 = false;                            /* Ghidra 4758/4769 */
        undefined8 *ppvVar13 = nullptr;                /* Ghidra 4759/4784 */
        char *data = stringData(&scratch);       /* Ghidra 4736-4739: data =
                                                 * stringData(scratch) */
        if (0x12 < scratch.size) {                      /* Ghidra 4740 */
            for (char *pvVar11 = static_cast<char *>(memchr(data, 'd', scratch.size - 0x12));
                 pvVar11 != nullptr;
                 pvVar11 = static_cast<char *>(memchr(pvVar11 + 1, 'd',
                                                      data + (scratch.size - 0x12) - (pvVar11 + 1)))) {
                                                            /* Ghidra 4741-4743 */
                if (memcmp(pvVar11, "derive_versioned_v2", 0x13) == 0) {
                                                        /* Ghidra 4745-4746 */
                    /* Ghidra 4747: check pv − data != -1 — verbatim (quirk). */
                    if (reinterpret_cast<longlong>(pvVar11) -
                            reinterpret_cast<longlong>(data) != -1) {
                        /* Ghidra 4748-4751: needle = stringData(S2). */
                        char *needle = stringData(&s2);
                        /* Ghidra 4752-4755: re-read data = stringData(scratch). */
                        char *data2 = stringData(&scratch);
                        /* Ghidra 4756: indexOf — -1 = không thấy. */
                        const longlong idx = FUN_1400f8e60(
                            data2, static_cast<longlong>(scratch.size), 0,
                            needle, static_cast<longlong>(s2.size));
                        if (idx != -1) {                  /* Ghidra 4757 */
                            bVar5 = true;                 /* Ghidra 4758 */
                            /* Ghidra 4759: &local_98 = seedTag slot (reuse
                             * sau destroy @4701-4703) → FUN_140468b00. */
                            ppvVar13 = buildVersionedDerivationCandidates(
                                reinterpret_cast<int *>(param1[5]), &seedTag);
                            bVar4 = true;                  /* Ghidra 4760 */
                            bVar3 = false;                 /* Ghidra 4761 */
                            goto moveRange;                /* Ghidra 4762 → 4788 */
                        }
                    }
                    break;                                /* Ghidra 4765 */
                }
            }
        }

        /* ---- not-found @4769-4786: dựng srcRange 2 word ----
         * Geometry Ghidra (slot overlap — decompiler artifact):
         *   local_e8/pcStack_e0 = cặp word nguồn;
         *   local_78/pcStack_70 = {begin, end} của srcRange;
         *   local_res20 @ +0x20, stack0x28 @ +0x28 (INFERRED). */
        bVar5 = false;                                  /* Ghidra 4769 */
        void *slotE8;                                   /* Ghidra local_e8 */
        char *slotE0;                                   /* Ghidra pcStack_e0 */
        void *slotRes20;                                /* Ghidra local_res20 */
        char stack0x28;                                 /* Ghidra stack0x00000028 */
        struct { void *begin; char *end; void *capEnd; } range;
                                        /* Ghidra local_78/pcStack_70/local_68 */
        if (*reinterpret_cast<int *>(param1[5]) == 0) {  /* Ghidra 4770 */
            /* Ghidra 4771-4772: nguồn = cặp static {&DAT_00000010,
             * &DAT_00000020} tại slot local_e8/pcStack_e0. */
            slotE8 = reinterpret_cast<void *>(
                const_cast<char *>(&DAT_00000010));    /* Ghidra 4771 */
            slotE0 = const_cast<char *>(&DAT_00000020);/* Ghidra 4772 */
            /* Ghidra 4773-4774: range = {&local_e8, &local_d8} — 2 slot kề
             * nhau (range 0x10 = 2 word static ptrs). */
            range.begin = &slotE8;                       /* Ghidra 4773 */
            range.end = reinterpret_cast<char *>(&s2);  /* Ghidra 4774 */
        }
        else {
            /* Ghidra 4777: local_res20 = *versionPtr (word tại param_1[5]). */
            slotRes20 = reinterpret_cast<void *>(
                *reinterpret_cast<uint64_t *>(param1[5]));
            /* Ghidra 4778-4779: range = {&local_res20, &stack0x28} — size 8
             * (1 word; local_res20 @ +0x20, stack0x28 @ +0x28 — INFERRED). */
            range.begin = &slotRes20;                    /* Ghidra 4778 */
            range.end = &stack0x28;                      /* Ghidra 4779 */
            /* Ghidra 4780-4781: local_e8/pcStack_e0 = chính 2 con trỏ đó. */
            slotE8 = range.begin;                        /* Ghidra 4780 */
            slotE0 = range.end;                          /* Ghidra 4781 */
        }
        /* Ghidra 4783-4786: copyRangeToNewVector — vecOut = local_50. */
        undefined8 vectorOut[3];                       /* Ghidra local_50/local_40 */
        FUN_140466a10(vectorOut, reinterpret_cast<const undefined8 *>(&range));
        ppvVar13 = vectorOut;                            /* Ghidra 4784 */
        bVar4 = false;                                   /* Ghidra 4785 */
        bVar3 = true;                                   /* Ghidra 4786 */

moveRange:    /* Ghidra 4787: LAB_1404673e8 */
        /* Ghidra 4788-4796: move 3 word {begin, end, capEnd} từ vector kết
         * quả → range slot (zero nguồn); local_78/pcStack_70/local_68 =
         * range.begin/end/capEnd. */
        range.capEnd = reinterpret_cast<void *>(ppvVar13[2]); /* Ghidra 4788 */
        ppvVar13[2] = 0;                                /* Ghidra 4789 */
        range.end = reinterpret_cast<char *>(ppvVar13[1]);  /* Ghidra 4790 */
        ppvVar13[1] = 0;                                /* Ghidra 4791 */
        range.begin = reinterpret_cast<void *>(ppvVar13[0]); /* Ghidra 4792 */
        ppvVar13[0] = 0;                                /* Ghidra 4793 */

        /* Ghidra 4797-4806: DEAD tại runtime — bVar3 = true chỉ ở not-found
         * path nhưng vectorOut[0] đã bị move @4793 zero; found path
         * bVar3 = false. Giữ verbatim (freeVectorBlock idiom — capBytes =
         * ((capEnd − begin) >> 3) * 8; block này không zero sau free). */
        if (bVar3 && vectorOut[0] != 0) {                /* Ghidra 4797 */
            freeVectorBlock(reinterpret_cast<void *>(vectorOut[0]),
                ((static_cast<uint64_t>(vectorOut[2]) -
                  static_cast<uint64_t>(vectorOut[0])) >> 3) * 8);
                                                      /* Ghidra 4799-4805 */
        }
        /* Ghidra 4807-4819: DEAD tại runtime — found path: FUN_140468b00 trả
         * con trỏ vào slot &local_98 (seedTag); move @4788-4796 đã zero word0
         * nguồn ⇒ local_98 == 0; not-found path bVar4 = false. Giữ verbatim
         * + zero lại 3 word sau free (khác block1). */
        if (bVar4 && seedTag.u.heap_ptr != nullptr) {  /* Ghidra 4807: local_98 */
            freeVectorBlock(seedTag.u.heap_ptr,
                ((static_cast<uint64_t>(seedTag.size) -
                  reinterpret_cast<uint64_t>(seedTag.u.heap_ptr)) >> 3) * 8);
                                                      /* Ghidra 4809-4815 */
            seedTag.u.heap_ptr = nullptr;               /* Ghidra 4816 */
            *reinterpret_cast<uint64_t *>(seedTag.u.inline_buf + 8) = 0;
                                                      /* Ghidra 4817: uStack_90 */
            seedTag.size = 0;                           /* Ghidra 4818: local_88 */
        }

        /* Ghidra 4820: ((end − begin) & ~7) == 8 — range đúng 1 phần tử 8 B. */
        const uint64_t spanBytes =
            (reinterpret_cast<uint64_t>(range.end) -
             reinterpret_cast<uint64_t>(range.begin)) & 0xfffffffffffffff8ULL;
        if (spanBytes == 8) {                            /* Ghidra 4820 */
            if (bVar5) {                                /* Ghidra 4821 */
                /* Ghidra 4822-4826: do/while strlen key literal (lVar18 =
                 * length; lVar18/lVar6 = lVar8+1 — noise decompiler). */
                do {
                    keyLen = keyLen + 1;                  /* Ghidra 4823-4825 */
                } while ("com.android.trusty.gadekeeper hmac key"[keyLen] != '\0');
                                                          /* Ghidra 4826 —
                                                           * typo NGUYÊN BẢN */
                /* Ghidra 4827-4829: FUN_140468080(versionPtr, out, key,
                 * keyLen, salt, 0, 0, 0x20, keyData) — out = &local_res8
                 * (slot reuse @4689; local_res8[5] = param_1[5] = versionPtr). */
                QByteArray baOut;                        /* Ghidra &local_res8 */
                QByteArray *pQVar10b = deriveHwkeyVersioned(
                    static_cast<longlong>(localRes8[5]), /* Ghidra 4827 */
                    &baOut,
                    "com.android.trusty.gadekeeper hmac key", /* Ghidra 4828 */
                    static_cast<int>(keyLen),             /* Ghidra: (int)lVar18 */
                    &DAT_141cf39c8,                        /* Ghidra 4828 */
                    0, 0, 0x20,                            /* Ghidra 4829 */
                    reinterpret_cast<longlong>(range.begin)); /* Ghidra: (longlong)ppppppuVar2 */
                /* Ghidra 4830: toStdString → param_2 (đường dẫn phái sinh
                 * thành công — sret = param_2, khác @4732). */
                QByteArray_toStdString(pQVar10b, param2);
                /* Ghidra 4831: ~QByteArray(&local_res8 = baOut) — RAII. */
                /* Ghidra 4832-4841: free begin — null-guard + freeVectorBlock
                 * idiom (capBytes = ((end − begin) >> 3) * 8). */
                if (range.begin != nullptr)              /* Ghidra 4832 */
                    freeVectorBlock(range.begin,
                        ((reinterpret_cast<uint64_t>(range.end) -
                          reinterpret_cast<uint64_t>(range.begin)) >> 3) * 8);
                /* Ghidra 4842-4852: free heap block S2 (cap > 0xF ⇒ word0 =
                 * heap_ptr; CONCAT71(uStack_d7, local_d8) = word0) — fold
                 * freeMsvcStringHeapBlock. */
                freeMsvcStringHeapBlock(&s2);
                /* Ghidra 4853-4855: clear S2 — fold clearString. */
                clearString(&s2);
                /* Ghidra 4856-4865 + 4907 (goto LAB) + LAB_1404671f9
                 * @4958-4960: free scratch + return — fold. */
                freeMsvcStringHeapBlock(&scratch);
                return param2;
            }
            /* ---- !bVar5 @4867-4906 ---- */
            /* Ghidra 4868-4869: FUN_140467860(versionPtr, out, 0x141cf38d0,
             * 0x20, (int)begin) — 0x141cf38d0 = literal thô. */
            QByteArray baOut2;                           /* Ghidra &local_res8 */
            QByteArray *pQVar10c = deriveHwkeyRaw(
                static_cast<longlong>(localRes8[5]),     /* Ghidra 4868 */
                &baOut2,
                0x141cf38d0,                              /* Ghidra 4868 */
                0x20,
                static_cast<int>(reinterpret_cast<uintptr_t>(range.begin)));
                                                          /* Ghidra: (int)ppppppuVar2 */
            /* Ghidra 4870: toStdString → param_2 (sret = param_2). */
            QByteArray_toStdString(pQVar10c, param2);
            /* Ghidra 4871: ~QByteArray(&local_res8 = baOut2) — RAII. */
            /* Ghidra 4872-4881: free begin — null-guard + freeVectorBlock
             * idiom (capBytes = ((end − begin) >> 3) * 8). */
            if (range.begin != nullptr)                  /* Ghidra 4872 */
                freeVectorBlock(range.begin,
                    ((reinterpret_cast<uint64_t>(range.end) -
                      reinterpret_cast<uint64_t>(range.begin)) >> 3) * 8);
            /* Ghidra 4882-4892: free heap block S2 — fold
             * freeMsvcStringHeapBlock. */
            freeMsvcStringHeapBlock(&s2);
            /* Ghidra 4893-4895: clear S2 — fold clearString. */
            clearString(&s2);
            /* Ghidra 4896-4905 + 4907 (goto LAB) + LAB_1404671f9
             * @4958-4960: free scratch + return — fold. */
            freeMsvcStringHeapBlock(&scratch);
            return param2;
        }
        /* ---- size != 8 @4909-4953: ambiguous ---- */
        /* QMessageLogger — AndroidDecryptUnisocTrustOsTee.cpp:128 (0x80), QtMsgType 2 */
        qWarning() << "Gatekeeper master key is ambiguous";
                                              /* Ghidra 4909-4913 */
        /* Ghidra 4914-4916: stream-release vcall (**(code**)*local_res8)
         * (local_res8, 1) — RAII thay thế (fold vào qWarning). */
        /* Ghidra 4917-4921: initEmptyMsvcString(param_2). */
        initEmptyMsvcString(param2);
        /* Ghidra 4922-4931: free begin — null-guard + freeVectorBlock idiom
         * (capBytes = ((end − begin) >> 3) * 8). */
        if (range.begin != nullptr)
            freeVectorBlock(range.begin,
                ((reinterpret_cast<uint64_t>(range.end) -
                  reinterpret_cast<uint64_t>(range.begin)) >> 3) * 8);
        /* Ghidra 4932-4942: free heap block S2 — fold freeMsvcStringHeapBlock. */
        freeMsvcStringHeapBlock(&s2);
        /* Ghidra 4943-4945: clear S2 — fold clearString. */
        clearString(&s2);
        /* Ghidra 4946-4952 + 4954-4957 + LAB_1404671f9 @4958-4960: free
         * scratch (cap < 0x10 ⇒ SSO) + return — fold. */
        freeMsvcStringHeapBlock(&scratch);
        return param2;
    }                                                 /* Ghidra 4953: else */
}

/* ---- 13 hàm nửa sau Unisoc-b (fn 11–23: 67860@4963 … 68d70@5966) ---- */

/* ============================================================================
 * [VA: 0x140467860 | MOBILeditForensic.exe.c:731507 | FUN_140467860]
 * Reconstructed: deriveHwkeyRaw — INFERRED: gọi CAndroidDecryptPlatform::derivePlatformKey
 *   (FUN_140415510, algoId = 6 cho Unisoc theo structs.h §1A) với QList<QByteArray>
 *   gồm 2 phần tử: [fromRawData(tagPtr, keySize), fromRawData(paramsPtr, 4/len)].
 *   Nếu tagPtr == 0 hoặc keySize == 0 ⇒ trả QByteArray() rỗng.
 *   EVIDENCE: FUN_140415510 = AndroidDecryptPlatform_derivePlatformKey (structs.h §7).
 * Original unit: AndroidDecryptUnisocTrustOsTee.cpp (§4.2: không có logger,
 *   caller @4868/@5090/@5154/@5381 đều thuộc unit này).
 * Ghidra: 4964-5025 — QArrayData::allocate(8,8,2,0) + copy 2 QByteArray +
 *   refcount decrement/deallocate loop được fold thành QList<QByteArray> theo
 *   STYLE_GUIDE §5; Ghidra render fromRawData((char*)slot, (int)ptr) do mất
 *   arg length trong register R8 — giữ chú thích nguyên bản.
 * ============================================================================ */
QByteArray *deriveHwkeyRaw(longlong hwkey, QByteArray *out, longlong tagPtr,
                           longlong keySize, int paramsPtrLow)
{
    if (tagPtr == 0 || keySize == 0) {                /* Ghidra 4981 */
        *out = QByteArray();                          /* Ghidra 4982 */
        return out;                                   /* Ghidra 4983 */
    }

    /* Ghidra 4985-4986: fromRawData trên tagPtr (size = keySize) và paramsPtr
     * (size = 4 byte keySize field của SDerivationParams — Ghidra mất R8). */
    QByteArray tagView = QByteArray::fromRawData(
        reinterpret_cast<const char *>(static_cast<uintptr_t>(tagPtr)),
        static_cast<int>(keySize));                   /* Ghidra 4985 */
    QByteArray paramView = QByteArray::fromRawData(
        reinterpret_cast<const char *>(static_cast<uintptr_t>(paramsPtrLow)),
        static_cast<int>(sizeof(int32_t)));           /* Ghidra 4986 — INFERRED len=4 */

    /* Ghidra 4987: puVar2 = *(undefined8 **)(param_1 + 8) = hwkey->m_platform. */
    void *platform = *reinterpret_cast<void **>(hwkey + 0x08);

    /* Ghidra 4988-5021: dựng QList<QByteArray>{tagView, paramView}, gọi
     * FUN_140415510(platform, out, &list), rồi giải phóng QArrayData — fold §5. */
    QList<QByteArray> params;
    params.append(tagView);                           /* Ghidra 4988/4998 */
    params.append(paramView);                         /* Ghidra 4989/4998 */
    FUN_140415510(platform, out, &params);            /* Ghidra 5003 */
    return out;                                       /* Ghidra 5024 */
}

/* ============================================================================
 * [VA: 0x140467a30 | MOBILeditForensic.exe.c:731572 | FUN_140467a30]
 * Reconstructed: buildKeymasterCandidateKeys — INFERRED: method vtbl của
 *   CUnisocTrustOsKeymaster (self+0x10 = m_hwkey = engineObject từ ctor 466b00)
 *   sinh vector<Entry60> các cặp {derivedKeyStr, std::any<SDerivationParams>}
 *   để thử giải mã keymaster blob (`param_3`):
 *     1) Xây danh sách legacy keySize (nếu hwkey->keySizeHint == 0 ⇒ {0x10, 0x20},
 *        ngược lại 1 phần tử *hwkeyHints — cùng logic FUN_140468a80); với mỗi
 *        mục gọi deriveHwkeyRaw(tag 0x141cf3918, len 0x10) và (tag 0x141cf3918,
 *        len 0x20), push Entry60 kèm SDerivationParams RTTI vào `outVec`.
 *     2) Nếu FUN_14048a240(self, *blobInfo) true (keymaster blob version 3 hoặc 4):
 *        xây danh sách versioned SDerivationParams ({keySize 0x10/0x20, ver 1/2}
 *        — cùng logic FUN_140468b00), với mỗi mục gọi deriveHwkeyVersioned(
 *        "KeymasterMaster", 0x20, &DAT_141cf39b8, *(int*)(blobInfo+0x6c), 0,
 *        0x20, candidate), push Entry60 vào `outVec`.
 *   EVIDENCE: Ghidra RTTI symbol @5099/@5164/@5266:
 *     qunlocking::CAndroidDecryptUnisocTrustOsHwkey::SDerivationParams::RTTI_Type_Descriptor.
 * Original unit: AndroidDecryptUnisocTrustOsTee.cpp (§4.2: RTTI symbol + gọi
 *   467860/468080/466f50 nội bộ).
 * Ghidra: 5028-5334.
 * ============================================================================ */
longlong *buildKeymasterCandidateKeys(longlong self, longlong *outVec,
                                      const char *blobInfo)
{
    /* Helper lambda/inline cho khối push_back Entry60 + cleanup temp std::any &
     * MsvcStdString lặp lại y hệt 3 lần (@5092-5152, @5157-5217, @5259-5319). */
    auto pushCandidateEntry60 = [](longlong *vec, MsvcStdString *keyStr,
                                   undefined8 derivationParamQword) {
        /* Dựng OwnedVariant60 (0x40 B = 8 qword) cho std::any<SDerivationParams>
         * (small-object inline storage: w0 = *puVar11, w1..w6 = 0, w7 = RTTI ptr;
         * low 2 bits của RTTI ptr == 0 ⇒ POD/SBO representation). */
        undefined8 anyBuf[8];                         /* Ghidra local_98..pTStack_60 */
        anyBuf[0] = derivationParamQword;             /* Ghidra 5098/5163/5265: local_98 = *puVar11 */
        anyBuf[1] = 0;                                /* uStack_90 */
        anyBuf[2] = 0;                                /* local_88 */
        anyBuf[3] = 0;                                /* uStack_80 */
        anyBuf[4] = 0;                                /* local_78 */
        anyBuf[5] = 0;                                /* puStack_70 */
        anyBuf[6] = 0;                                /* local_68 */
        anyBuf[7] = reinterpret_cast<undefined8>(
            CAndroidDecryptUnisocTrustOsHwkey_SDerivationParams_RTTI_Type_Descriptor);

        /* Ghidra 5101-5127: vector<Entry60>::emplace_back(move(keyStr), move(anyBuf)) */
        undefined8 *endPtr = reinterpret_cast<undefined8 *>(vec[1]);
        if (endPtr == reinterpret_cast<undefined8 *>(vec[2])) {
            struct TempEntry60 {
                MsvcStdString key;
                undefined8    anyWords[8];
            } tempElem;
            copyStringWords(&tempElem.key, keyStr);
            memcpy(tempElem.anyWords, anyBuf, sizeof(anyBuf));
            FUN_140466620(vec, endPtr, reinterpret_cast<undefined8 *>(&tempElem));
            /* Copy ngược trạng thái moved từ tempElem về keyStr/anyBuf để
             * đoạn dọn dẹp phía dưới giữ đúng ngữ nghĩa Ghidra. */
            copyStringWords(keyStr, &tempElem.key);
            memcpy(anyBuf, tempElem.anyWords, sizeof(anyBuf));
        }
        else {
            endPtr[0] = 0; endPtr[1] = 0; endPtr[2] = 0; endPtr[3] = 0;
            copyStringWords(reinterpret_cast<MsvcStdString *>(endPtr), keyStr);
            clearString(keyStr);                      /* Ghidra 5114-5116 */
            for (int i = 4; i <= 0xB; ++i)
                endPtr[i] = 0;                        /* Ghidra 5117-5124 */
            variant40MoveAssign(endPtr + 4, anyBuf);  /* Ghidra 5125: FUN_140466f50 */
            vec[1] = vec[1] + 0x60;                   /* Ghidra 5126 */
        }

        /* Ghidra 5128-5138: std::any::_Tidy() trên anyBuf (tag & 3 == 1 hoặc 2) */
        const uint tagBits = static_cast<uint>(anyBuf[7]) & 3U;
        if (tagBits == 1) {
            void (*destroyFn)(void *) = *reinterpret_cast<void (**)(void *)>(anyBuf[6]);
            destroyFn(reinterpret_cast<void *>(anyBuf[5]));
        }
        else if (tagBits == 2) {
            void (*destroyFn)(void *) = *reinterpret_cast<void (**)(void *)>(anyBuf[6]);
            destroyFn(anyBuf);
        }
        anyBuf[7] = 0;

        /* Ghidra 5139-5152: ~MsvcStdString(keyStr) */
        freeMsvcStringHeapBlock(keyStr);
        clearString(keyStr);
    };

    outVec[0] = 0;                                    /* Ghidra 5069 */
    outVec[1] = 0;                                    /* Ghidra 5070 */
    outVec[2] = 0;                                    /* Ghidra 5071 */

    /* ---- Bước 1 @5072-5226: legacy raw key candidates (0x10 & 0x20 B) ---- */
    const longlong hwkeyAddr = *reinterpret_cast<longlong *>(self + 0x10);
    int *hwkeyHints = reinterpret_cast<int *>(hwkeyAddr);

    undefined8 legacySeeds[2];                        /* Ghidra local_d8 / uStack_d0 */
    undefined8 singleSeed;                            /* Ghidra local_res20 */
    undefined8 *srcRange[2];                          /* Ghidra local_e8 / puStack_e0 */
    if (*hwkeyHints == 0) {                           /* Ghidra 5072 */
        legacySeeds[0] = reinterpret_cast<undefined8>(&DAT_00000010);
        legacySeeds[1] = reinterpret_cast<undefined8>(&DAT_00000020);
        srcRange[0] = &legacySeeds[0];                /* Ghidra 5075 */
        srcRange[1] = &legacySeeds[2];                /* Ghidra 5076: &local_c8 = +0x10 B */
    }
    else {
        singleSeed = *reinterpret_cast<undefined8 *>(hwkeyHints); /* Ghidra 5079 */
        srcRange[0] = &singleSeed;                    /* Ghidra 5080/5082 */
        srcRange[1] = &singleSeed + 1;                /* Ghidra 5081/5083: +8 B */
    }

    undefined8 *candVec[3] = { nullptr, nullptr, nullptr }; /* Ghidra local_58/50/48 */
    FUN_140466a10(reinterpret_cast<undefined8 *>(candVec),
                  reinterpret_cast<const undefined8 *>(srcRange)); /* Ghidra 5086 */

    for (undefined8 *it = candVec[0]; it != candVec[1]; ++it) {    /* Ghidra 5089 */
        /* Ghidra 5090-5153: derive 0x10-byte raw key với tag 0x141cf3918 */
        QByteArray raw16;
        QByteArray *pRaw16 = deriveHwkeyRaw(
            *reinterpret_cast<longlong *>(self + 0x10), &raw16, 0x141cf3918, 0x10,
            static_cast<int>(reinterpret_cast<uintptr_t>(it)));
        MsvcStdString str16;
        QByteArray_toStdString(pRaw16, &str16);
        pushCandidateEntry60(outVec, &str16, *it);

        /* Ghidra 5154-5219: derive 0x20-byte raw key với tag 0x141cf3918 */
        QByteArray raw32;
        QByteArray *pRaw32 = deriveHwkeyRaw(
            *reinterpret_cast<longlong *>(self + 0x10), &raw32, 0x141cf3918, 0x20,
            static_cast<int>(reinterpret_cast<uintptr_t>(it)));
        MsvcStdString str32;
        QByteArray_toStdString(pRaw32, &str32);
        pushCandidateEntry60(outVec, &str32, *it);
    }

    if (candVec[0] != nullptr) {                      /* Ghidra 5220-5226 */
        freeVectorBlock(candVec[0],
            ((reinterpret_cast<uint64_t>(candVec[2]) -
              reinterpret_cast<uint64_t>(candVec[0])) >> 3) * 8);
    }

    /* ---- Bước 2 @5227-5333: versioned_v1/v2 "KeymasterMaster" candidates ---- */
    if (!FUN_14048a240(self, *blobInfo)) {            /* Ghidra 5227-5229 */
        return outVec;
    }

    hwkeyHints = *reinterpret_cast<int **>(self + 0x10); /* Ghidra 5231 */
    int keySize = hwkeyHints[0];                      /* Ghidra 5232 */
    uint64_t verSeeds[4];                             /* Ghidra local_d8..local_bc */
    if (keySize == 0) {                               /* Ghidra 5233-5244 */
        keySize = 0x10;
        verSeeds[0] = (static_cast<uint64_t>(1) << 32) | static_cast<uint32_t>(keySize);
        verSeeds[1] = (static_cast<uint64_t>(2) << 32) | static_cast<uint32_t>(keySize);
        verSeeds[2] = (static_cast<uint64_t>(1) << 32) | 0x20ULL;
        verSeeds[3] = (static_cast<uint64_t>(2) << 32) | 0x20ULL;
        srcRange[0] = &verSeeds[0];
        srcRange[1] = &verSeeds[4];                   /* &local_b8 = 4 qword */
    }
    else if (hwkeyHints[1] == 0) {                    /* Ghidra 5246-5248 */
        verSeeds[0] = (static_cast<uint64_t>(1) << 32) | static_cast<uint32_t>(keySize);
        verSeeds[1] = (static_cast<uint64_t>(2) << 32) | static_cast<uint32_t>(keySize);
        srcRange[0] = &verSeeds[0];
        srcRange[1] = &verSeeds[2];                   /* &local_c8 = 2 qword */
    }
    else {                                            /* Ghidra 5250-5252 */
        singleSeed = *reinterpret_cast<undefined8 *>(hwkeyHints);
        srcRange[0] = &singleSeed;
        srcRange[1] = &singleSeed + 1;                /* 1 qword */
    }

    candVec[0] = candVec[1] = candVec[2] = nullptr;
    FUN_140466a10(reinterpret_cast<undefined8 *>(candVec),
                  reinterpret_cast<const undefined8 *>(srcRange)); /* Ghidra 5254 */

    const int blobParam6c =
        *reinterpret_cast<const int *>(blobInfo + 0x6c); /* Ghidra 5257 */
    for (undefined8 *it = candVec[0]; it != candVec[1]; ++it) {    /* Ghidra 5255 */
        QByteArray verKey;
        QByteArray *pVerKey = deriveHwkeyVersioned(
            *reinterpret_cast<longlong *>(self + 0x10), &verKey,
            "KeymasterMaster", 0x20, &DAT_141cf39b8, blobParam6c, 0, 0x20,
            reinterpret_cast<longlong>(it));          /* Ghidra 5256-5257 */
        MsvcStdString verStr;
        QByteArray_toStdString(pVerKey, &verStr);     /* Ghidra 5258 */
        pushCandidateEntry60(outVec, &verStr, *it);   /* Ghidra 5259-5319 */
    }

    if (candVec[0] != nullptr) {                      /* Ghidra 5322-5332 */
        freeVectorBlock(candVec[0],
            (reinterpret_cast<uint64_t>(candVec[2]) -
             reinterpret_cast<uint64_t>(candVec[0])) & 0xfffffffffffffff8ULL);
    }
    return outVec;                                    /* Ghidra 5333 */
}

/* ============================================================================
 * [VA: 0x140468080 | MOBILeditForensic.exe.c:731882 | FUN_140468080]
 * Reconstructed: deriveHwkeyVersioned — INFERRED: Unisoc TrustOS versioned_v1/v2
 *   key derivation (`hwkey_derive_versioned_v2`):
 *     1) Chọn hwkey tag tĩnh theo `params->deriveVersion` (*(int*)(paramsPtr+4)):
 *        1 ⇒ 0x141cf3938, 2 ⇒ 0x141cf3958, khác ⇒ rỗng (inline FUN_140468d70).
 *     2) Dựng info buffer ("UNISOC TRUST OS" + param7 + param6 + "DERIVE VERSIONED"
 *        + ...) qua FUN_140468bc0 (`buildVersionedDerivationInput`).
 *     3) Chọn KDF salt tĩnh theo `deriveVersion`:
 *        1 ⇒ 0x141cf3978, 2 ⇒ 0x141cf3998, khác ⇒ rỗng (inline FUN_140468d10).
 *     4) Derive IKM từ SoC crypto engine qua `deriveHwkeyRaw` (FUN_140467860).
 *     5) Nếu bất kỳ thành phần nào rỗng ⇒ qWarning line 189 (0xbd)
 *        "Versioned key derivation failed" + trả QByteArray rỗng; ngược lại gọi
 *        HKDF-SHA256 `FUN_1405e09b0(out, EVP_sha256(), ikm, kdfSaltCopy, info, outSize)`.
 * Original unit: AndroidDecryptUnisocTrustOsTee.cpp (§4.1: QMessageLogger line
 *   189 = 0xbd, QtMsgType 2).
 * Ghidra: 5337-5404. Lưu ý: Ghidra hiển thị hằng RDX 32-bit `0x41cf3938`..`0x41cf3998`
 *   (truncated từ VA `.rdata` `0x141cf3938`..`0x141cf3998`) và mất độ dài R8
 *   trong `QByteArray::fromRawData` — giữ nguyên hằng số + chú thích.
 * ============================================================================ */
QByteArray *deriveHwkeyVersioned(longlong hwkey, QByteArray *out,
                                 const char *contextStr, int contextLen,
                                 const char *salt16, int param6, int param7,
                                 int outSize, longlong paramsPtr)
{
    const int deriveVer = *reinterpret_cast<const int *>(paramsPtr + 4);

    /* Ghidra 5354-5365: chọn hwkey tag (inline FUN_140468d70). */
    QByteArray hwTag;
    if (deriveVer == 1) {
        hwTag = QByteArray::fromRawData(
            reinterpret_cast<const char *>(0x141cf3938ULL), 0x20 /* INFERRED */);
                                                      /* Ghidra 5355-5357: 0x41cf3938 */
    }
    else if (deriveVer == 2) {
        hwTag = QByteArray::fromRawData(
            reinterpret_cast<const char *>(0x141cf3958ULL), 0x20 /* INFERRED */);
                                                      /* Ghidra 5360-5362: 0x41cf3958 */
    }
    else {
        hwTag = QByteArray();                         /* Ghidra 5364 */
    }

    /* Ghidra 5366: dựng KDF info block qua FUN_140468bc0. */
    QByteArray infoBuf;                               /* Ghidra local_30 */
    buildVersionedDerivationInput(static_cast<undefined8>(hwkey), &infoBuf,
                                  contextStr, contextLen, salt16, param6, param7,
                                  paramsPtr);

    /* Ghidra 5367-5377: chọn KDF salt (inline FUN_140468d10). */
    QByteArray kdfSalt;                               /* Ghidra local_40 */
    if (deriveVer == 1) {
        kdfSalt = QByteArray::fromRawData(
            reinterpret_cast<const char *>(0x141cf3978ULL), 0x20 /* INFERRED */);
                                                      /* Ghidra 5368/5377: 0x41cf3978 */
    }
    else if (deriveVer == 2) {
        kdfSalt = QByteArray::fromRawData(
            reinterpret_cast<const char *>(0x141cf3998ULL), 0x20 /* INFERRED */);
                                                      /* Ghidra 5375/5377: 0x41cf3998 */
    }
    else {
        kdfSalt = QByteArray();                       /* Ghidra 5372 */
    }

    /* Ghidra 5379-5381: derive IKM từ hwTag.data() và hwTag.size(). */
    const int hwTagLen = hwTag.size();                /* Ghidra 5379 */
    const char *hwTagData = hwTag.data();             /* Ghidra 5380 */
    QByteArray ikm;                                   /* Ghidra local_38 */
    deriveHwkeyRaw(hwkey, &ikm, reinterpret_cast<longlong>(hwTagData),
                   static_cast<longlong>(hwTagLen),
                   static_cast<int>(paramsPtr));      /* Ghidra 5381 */

    /* Ghidra 5382-5398: kiểm tra 4 buffer đều khác rỗng rồi gọi HKDF-SHA256. */
    if (hwTag.isEmpty() || infoBuf.isEmpty() ||
        kdfSalt.isEmpty() || ikm.isEmpty()) {         /* Ghidra 5382-5383 */
        /* QMessageLogger — AndroidDecryptUnisocTrustOsTee.cpp:189 (0xbd), QtMsgType 2 */
        qWarning() << "Versioned key derivation failed";
                                                      /* Ghidra 5384-5391 */
        *out = QByteArray();                          /* Ghidra 5392 */
    }
    else {
        QByteArray kdfSaltCopy(kdfSalt);              /* Ghidra 5395 */
        const void *md = EVP_sha256();                /* Ghidra 5396 */
        FUN_1405e09b0(out, md, &ikm, &kdfSaltCopy, &infoBuf, outSize);
                                                      /* Ghidra 5397 */
    }
    /* Ghidra 5399-5402: ~QByteArray(ikm, kdfSalt, infoBuf, hwTag) — RAII. */
    return out;                                       /* Ghidra 5403 */
}

/* ============================================================================
 * [VA: 0x1404682a0 | MOBILeditForensic.exe.c:731953 | FUN_1404682a0]
 * Reconstructed: CAndroidDecryptUnisocTrustOsTee::getGatekeeperHmacKeyTee
 *   (vtbl slot [3] +0x18 `getGatekeeperHmacKey` — INFERRED từ signature + layout
 *   `password_handle_t` 0x3a B đối xứng TrustedCore/Soter/T6/Fuchsia).
 * Original unit: AndroidDecryptUnisocTrustOsTee.cpp (§4.1: QMessageLogger lines
 *   146 = 0x92 và 152 = 0x98, QtMsgType 2).
 * Ghidra: 5407-5566:
 *   - `gkParams[1]` (size) != 0x3a ⇒ qWarning line 146
 *     "Invalid Unisoc TrustOs password_handle_t size: " << size, return false (0).
 *   - Gọi `deriveGatekeeperKey` (FUN_1404670a0); nếu `gkKey.size == 0` ⇒
 *     qWarning line 152 "Failed deriving gatekeeper master key", return false (0).
 *   - Cắt `key17 = string(data, min(size, 0x11))` và `salt8 = string(data+0x11,
 *     min(size-0x11, 8))` (kèm guard `size < 0x11` ⇒ FUN_1404571c0), gọi
 *     `FUN_140388140(&derived, noise, &salt8, &key17)` rồi copy-assign vào
 *     `gkParams + 6` (+0x30).
 *   - Move-assign `gkKey` vào `gkParams + 2` (+0x10).
 *   - Copy signature `min(size-0x19, 0x20)` byte tại `data + 0x19` vào
 *     `gkParams + 0xe` (+0x70) qua `FUN_140295800`, đặt `flags` (+0x90) = 0,
 *     return true (1).
 * ============================================================================ */
ulonglong CAndroidDecryptUnisocTrustOsTee::getGatekeeperHmacKeyTee(
    undefined8 *self, longlong *gkParams, undefined8 param3, undefined8 param4)
{
    MsvcStdString *outMasterKey =
        reinterpret_cast<MsvcStdString *>(gkParams + 2); /* +0x10, Ghidra 5436 */
    const uint64_t handleSize = static_cast<uint64_t>(gkParams[1]);

    if (handleSize != 0x3a) {                         /* Ghidra 5437 / 5551 */
        /* QMessageLogger — AndroidDecryptUnisocTrustOsTee.cpp:146 (0x92), QtMsgType 2 */
        qWarning() << "Invalid Unisoc TrustOs password_handle_t size: "
                   << gkParams[1];                    /* Ghidra 5552-5562 */
        return 0;                                     /* Ghidra 5563: high-bytes & ~0xFF */
    }

    MsvcStdString gkKey;                              /* Ghidra local_88..uStack_70 */
    deriveGatekeeperKey(self, &gkKey, param3, param4);/* Ghidra 5438: FUN_1404670a0 */

    ulonglong result = 0;
    if (gkKey.size == 0) {                            /* Ghidra 5439 */
        /* QMessageLogger — AndroidDecryptUnisocTrustOsTee.cpp:152 (0x98), QtMsgType 2 */
        qWarning() << "Failed deriving gatekeeper master key";
                                                      /* Ghidra 5440-5448 */
        result = 0;                                   /* Ghidra 5449 */
    }
    else {
        const uint8_t *handleData =
            reinterpret_cast<const uint8_t *>(gkParams[0]);

        /* Ghidra 5452-5460: key17 = MsvcStdString(handleData, min(size, 0x11)) */
        size_t len17 = 0x11;
        if (static_cast<uint64_t>(gkParams[1]) < 0x11)
            len17 = static_cast<size_t>(gkParams[1]);
        MsvcStdString key17;                          /* Ghidra local_48..uStack_30 */
        memset(&key17, 0, sizeof(key17));
        FUN_1400ff800(&key17, handleData, len17);     /* Ghidra 5460 */

        if (static_cast<uint64_t>(gkParams[1]) < 0x11) { /* Ghidra 5461 */
            // WARNING: Subroutine does not return
            FUN_1404571c0();                          /* Ghidra 5463 */
        }

        /* Ghidra 5465-5474: salt8 = MsvcStdString(handleData + 0x11, min(size-0x11, 8)) */
        const uint64_t remAfter17 = static_cast<uint64_t>(gkParams[1]) - 0x11;
        size_t len8 = (remAfter17 < 8) ? static_cast<size_t>(remAfter17) : 8;
        MsvcStdString salt8;                          /* Ghidra local_68..uStack_50 */
        memset(&salt8, 0, sizeof(salt8));
        FUN_1400ff800(&salt8, handleData + 0x11, len8); /* Ghidra 5474 */

        /* Ghidra 5475-5476: derive(salt8, key17) → copy-assign vào gkParams+0x30 */
        MsvcStdString derivedHdr;                     /* Ghidra local_28..local_10 */
        FUN_140388140(&derivedHdr, 0 /* local_res10 noise */, &salt8, &key17);
        FUN_14030e920(reinterpret_cast<MsvcStdString *>(gkParams + 6), &derivedHdr);

        /* Ghidra 5477-5503: free heap blocks derivedHdr, salt8, key17 */
        freeMsvcStringHeapBlock(&derivedHdr);
        freeMsvcStringHeapBlock(&salt8);
        freeMsvcStringHeapBlock(&key17);

        /* Ghidra 5504-5525: move-assign gkKey → outMasterKey (gkParams + 2) */
        if (outMasterKey != &gkKey) {
            freeMsvcStringHeapBlock(outMasterKey);
            outMasterKey->capacity = 0xF;             /* Ghidra 5517 */
            copyStringWords(outMasterKey, &gkKey);    /* Ghidra 5518-5521 */
            clearString(&gkKey);                      /* Ghidra 5522-5524 */
        }

        /* Ghidra 5526-5537: copy hmac signature (handleData + 0x19, min(rem, 0x20)) */
        if (static_cast<uint64_t>(gkParams[1]) < 0x19) {
            // WARNING: Subroutine does not return
            FUN_1404571c0();                          /* Ghidra 5528 */
        }
        const uint64_t remAfter19 = static_cast<uint64_t>(gkParams[1]) - 0x19;
        size_t sigLen = (remAfter19 < 0x20) ? static_cast<size_t>(remAfter19) : 0x20;
        FUN_140295800(gkParams + 0xe, handleData + 0x19, sigLen); /* Ghidra 5535 */
        *reinterpret_cast<uint32_t *>(gkParams + 0x12) = 0;       /* Ghidra 5536: +0x90 */
        result = 1;                                   /* Ghidra 5537 */
    }

    /* Ghidra 5539-5549: free gkKey nếu còn giữ heap (no-op sau move thành công) */
    freeMsvcStringHeapBlock(&gkKey);
    return result;                                    /* Ghidra 5565 */
}

/* ============================================================================
 * [VA: 0x1404685f0 | MOBILeditForensic.exe.c:732116 | FUN_1404685f0]
 * Reconstructed: CAndroidDecryptUnisocTrustOsTee::getAesKeyMaterialTee
 *   (vtbl slot [4] +0x20 `getAesKeyMaterial` — INFERRED: đối xứng y hệt
 *   `getFuchsiaAesKeyMaterial` FUN_140459790 tại FuchsiaTee.cpp:1859, khác mỗi
 *   offset `m_keymaster` ở `self + 0x38` thay vì `+0x28`).
 * Original unit: AndroidDecryptUnisocTrustOsTee.cpp (§4.1: QMessageLogger line
 *   94 = 0x5e, QtMsgType 2).
 * Ghidra: 5569-5602 — copy 16 B đầu `params[0..3]` vào `view`, gọi
 *   `m_keymaster->vftable[2]` (+0x10) với `(m_keymaster, &view, *(u64*)(params+0x60),
 *   params+0x1a)`; trả 0 ⇒ qWarning "Failed getting Unisoc TrustOs AES key material".
 * ============================================================================ */
ulonglong CAndroidDecryptUnisocTrustOsTee::getAesKeyMaterialTee(
    longlong self, uint32_t *params)
{
    uint32_t view[4];                                 /* Ghidra local_18..uStack_c */
    view[0] = params[0];                              /* Ghidra 5582 */
    view[1] = params[1];                              /* Ghidra 5583 */
    view[2] = params[2];                              /* Ghidra 5584 */
    view[3] = params[3];                              /* Ghidra 5585 */

    CUnisocTrustOsKeymaster *keymaster =
        *reinterpret_cast<CUnisocTrustOsKeymaster **>(self + 0x38);
    char (*unwrapAes)(CUnisocTrustOsKeymaster *, uint32_t *, uint64_t, uint32_t *) =
        reinterpret_cast<char (*)(CUnisocTrustOsKeymaster *, uint32_t *,
                                  uint64_t, uint32_t *)>(keymaster->vftable[2]);
                                                      /* slot [2] = +0x10, Ghidra 5586 */
    const char ok = unwrapAes(
        keymaster, view,
        *reinterpret_cast<uint64_t *>(params + 0x18), /* params + 0x60 B */
        params + 0x1a);                               /* params + 0x68 B */
    if (ok == '\0') {                                 /* Ghidra 5589 */
        /* QMessageLogger — AndroidDecryptUnisocTrustOsTee.cpp:94 (0x5e), QtMsgType 2 */
        qWarning() << "Failed getting Unisoc TrustOs AES key material";
                                                      /* Ghidra 5590-5599 */
        return 0;
    }
    return 1;                                         /* Ghidra 5601: CONCAT71(..., 1) */
}

/* ============================================================================
 * [VA: 0x140468680 | MOBILeditForensic.exe.c:732153 | FUN_140468680]
 * Reconstructed: CAndroidDecryptUnisocTrustOsTee::getRsaKeyMaterialTee
 *   (vtbl slot [5] +0x28 `getRsaKeyMaterial` — INFERRED: đối xứng y hệt
 *   `getFuchsiaRsaKeyMaterial` FUN_140459820 tại FuchsiaTee.cpp:1889).
 * Original unit: AndroidDecryptUnisocTrustOsTee.cpp (§4.1: QMessageLogger line
 *   107 = 0x6b, QtMsgType 2).
 * Ghidra: 5605-5637 — copy 16 B `params[0..3]` vào `view`, gọi
 *   `m_keymaster->vftable[3]` (+0x18) với `(m_keymaster, &view, params + 6)`;
 *   trả 0 ⇒ qWarning "Failed getting Unisoc TrustOs RSA key material".
 * ============================================================================ */
ulonglong CAndroidDecryptUnisocTrustOsTee::getRsaKeyMaterialTee(
    longlong self, uint32_t *params)
{
    uint32_t view[4];                                 /* Ghidra local_18..uStack_c */
    view[0] = params[0];                              /* Ghidra 5618 */
    view[1] = params[1];                              /* Ghidra 5619 */
    view[2] = params[2];                              /* Ghidra 5620 */
    view[3] = params[3];                              /* Ghidra 5621 */

    CUnisocTrustOsKeymaster *keymaster =
        *reinterpret_cast<CUnisocTrustOsKeymaster **>(self + 0x38);
    char (*unwrapRsa)(CUnisocTrustOsKeymaster *, uint32_t *, uint32_t *) =
        reinterpret_cast<char (*)(CUnisocTrustOsKeymaster *, uint32_t *,
                                  uint32_t *)>(keymaster->vftable[3]);
                                                      /* slot [3] = +0x18, Ghidra 5622 */
    if (unwrapRsa(keymaster, view, params + 6) == '\0') { /* Ghidra 5624 */
        /* QMessageLogger — AndroidDecryptUnisocTrustOsTee.cpp:107 (0x6b), QtMsgType 2 */
        qWarning() << "Failed getting Unisoc TrustOs RSA key material";
                                                      /* Ghidra 5625-5634 */
        return 0;
    }
    return 1;                                         /* Ghidra 5636: CONCAT71(..., 1) */
}

/* ============================================================================
 * [VA: 0x140468700 | MOBILeditForensic.exe.c:732189 | FUN_140468700]
 * Reconstructed: CAndroidDecryptUnisocTrustOsTee::initializeTee
 *   (vtbl slot [1] +0x08 `initialize` — INFERRED từ khởi tạo `m_hwkey` +
 *   đọc "vbmeta" Root-of-Trust + tạo `CUnisocTrustOsKeymaster` tại `self+0x38`):
 *     1) `std::make_shared<CAndroidDecryptUnisocTrustOsHwkey>(m_platformRef)`:
 *        alloc control block `_Ref_count_obj2` 0x28 B (`_Uses = 1`, `_Weak = 1`,
 *        in-place `CAndroidDecryptUnisocTrustOsHwkey` tại `ctrl + 0x10` với
 *        `hints = 0`, copy `self+0x18/+0x20` kèm `_Uses++`), gán vào
 *        `self+0x28/+0x30` và release control block cũ.
 *     2) Đọc partition `"vbmeta"` (SSO `0x6174656d6276` LE, len 6) qua
 *        `FUN_14041b2b0`, lấy `platformId = FUN_140416ba0(m_platform)`, tính
 *        Root-of-Trust `rot = FUN_140415bc0(&rot, platformId, vbmeta)`.
 *     3) Nếu `rot.isEmpty()` ⇒ qCritical line 81 (0x51, QtMsgType 3)
 *        `"Unisoc TrustOs root_of_trust is empty"` (KHÔNG return sớm — vẫn tiếp tục).
 *     4) Chuyển `rot` sang `std::string`, cấp phát `0x38` B cho
 *        `CUnisocTrustOsKeymaster`, gọi `CUnisocTrustOsKeymaster_ctor` (FUN_140466b00)
 *        với bản copy `shared_ptr(m_hwkey)` + `move(rotStr)`, thay thế pointer
 *        tại `self + 0x38` (gọi deleting dtor vft[0] trên instance cũ nếu có),
 *        trả `true` (1).
 *   EVIDENCE: Ghidra symbol `std::_Ref_count_obj2<>::vftable` @5676 + gọi
 *     `FUN_140466b00` (`CUnisocTrustOsKeymaster_ctor`) @5757.
 * Original unit: AndroidDecryptUnisocTrustOsTee.cpp (§4.1: QMessageLogger line
 *   81 = 0x51, QtMsgType 3).
 * Ghidra: 5640-5776.
 * ============================================================================ */
undefined8 CAndroidDecryptUnisocTrustOsTee::initializeTee(
    longlong self, undefined8 param2, undefined8 param3, undefined8 param4)
{
    (void)param2;
    (void)param3;

    /* ---- Bước 1 @5668-5710: make_shared<CAndroidDecryptUnisocTrustOsHwkey> ---- */
    void **newCtrl = static_cast<void **>(FUN_140e361a4(0x28)); /* Ghidra 5669 */
    void **ctrlPtr = nullptr;
    if (newCtrl != nullptr) {                         /* Ghidra 5671 */
        newCtrl[0] = nullptr;                         /* Ghidra 5672 */
        newCtrl[1] = nullptr;                         /* Ghidra 5673 */
        *reinterpret_cast<uint32_t *>(reinterpret_cast<char *>(newCtrl) + 0x08) = 1; /* _Uses = 1 */
        *reinterpret_cast<uint32_t *>(reinterpret_cast<char *>(newCtrl) + 0x0C) = 1; /* _Weak = 1 */
        newCtrl[0] = const_cast<void *>(std__Ref_count_obj2_vftable); /* Ghidra 5676 */

        void *platCtrl = *reinterpret_cast<void **>(self + 0x20);
        if (platCtrl != nullptr) {                    /* Ghidra 5677-5682: QAtomicInt _Uses++ */
            int *usesSlot = reinterpret_cast<int *>(
                reinterpret_cast<char *>(platCtrl) + 0x08);
            *usesSlot = *usesSlot + 1;
        }
        newCtrl[2] = nullptr;                         /* +0x10: keySizeHint=0, deriveVersionHint=0 */
        newCtrl[3] = *reinterpret_cast<void **>(self + 0x18); /* +0x18: m_platform */
        newCtrl[4] = *reinterpret_cast<void **>(self + 0x20); /* +0x20: m_platformCtrl */
        ctrlPtr = newCtrl;
    }

    *reinterpret_cast<void ***>(self + 0x28) = ctrlPtr + 2; /* Ghidra 5690: m_hwkey */
    void *oldHwkeyCtrl = *reinterpret_cast<void **>(self + 0x30);
    *reinterpret_cast<void ***>(self + 0x30) = ctrlPtr;     /* Ghidra 5692: m_hwkeyCtrl */
    releaseCtrlBlock(oldHwkeyCtrl);                         /* Ghidra 5693-5710 */

    /* ---- Bước 2 @5711-5728: đọc partition "vbmeta" & trích xuất ROT ---- */
    MsvcStdString vbmetaTag;                          /* Ghidra local_88..uStack_70 */
    *reinterpret_cast<uint64_t *>(vbmetaTag.u.inline_buf + 8) = 0; /* Ghidra 5712 */
    vbmetaTag.size = 6;                               /* Ghidra 5713 */
    vbmetaTag.capacity = 0xF;                         /* Ghidra 5714 */
    *reinterpret_cast<uint64_t *>(vbmetaTag.u.inline_buf) =
        0x6174656d6276ULL;                            /* Ghidra 5715: "vbmeta" LE */

    MsvcStdString vbmetaScratch;                      /* Ghidra local_48..local_30 */
    void *vbmetaBlob = FUN_14041b2b0(
        *reinterpret_cast<void **>(self + 0x08), &vbmetaScratch, &vbmetaTag,
        reinterpret_cast<void *>(param4));            /* Ghidra 5716 */
    const uint32_t platformId =
        FUN_140416ba0(*reinterpret_cast<void **>(self + 0x18)); /* Ghidra 5717 */
    QByteArray rot;                                   /* Ghidra local_res8 */
    FUN_140415bc0(&rot, static_cast<int>(platformId), vbmetaBlob); /* Ghidra 5718 */
    freeMsvcStringHeapBlock(&vbmetaTag);              /* Ghidra 5719-5728 */

    /* ---- Bước 3 @5729-5738: cảnh báo nếu root_of_trust rỗng ---- */
    if (rot.isEmpty()) {                              /* Ghidra 5729 */
        /* QMessageLogger — AndroidDecryptUnisocTrustOsTee.cpp:81 (0x51), QtMsgType 3 */
        qCritical() << "Unisoc TrustOs root_of_trust is empty";
                                                      /* Ghidra 5730-5737 */
    }

    /* ---- Bước 4 @5739-5775: dựng CUnisocTrustOsKeymaster(hwkeyRef, move(rotStr)) ---- */
    MsvcStdString rotStr;
    QByteArray_toStdString(&rot, &rotStr);            /* Ghidra 5739 */

    CUnisocTrustOsKeymaster *newKm = nullptr;
    CUnisocTrustOsKeymaster *kmMem =
        static_cast<CUnisocTrustOsKeymaster *>(FUN_140e361a4(0x38)); /* Ghidra 5740 */
    if (kmMem != nullptr) {                           /* Ghidra 5741 */
        MsvcStdString movedRot;                       /* Ghidra local_68..lStack_50 */
        copyStringWords(&movedRot, &rotStr);          /* Ghidra 5742-5745 */
        clearString(&rotStr);                         /* Ghidra 5746-5748 */

        void *hwCtrl = *reinterpret_cast<void **>(self + 0x30);
        if (hwCtrl != nullptr) {                      /* Ghidra 5749-5754: QAtomicInt _Uses++ */
            int *usesSlot = reinterpret_cast<int *>(
                reinterpret_cast<char *>(hwCtrl) + 0x08);
            *usesSlot = *usesSlot + 1;
        }
        EngineRef hwRef;                              /* Ghidra local_88/uStack_80 */
        hwRef.object = *reinterpret_cast<CPhysicalCryptoEngine **>(self + 0x28);
        hwRef.controlBlock = hwCtrl;
        newKm = CUnisocTrustOsKeymaster_ctor(kmMem, &hwRef, &movedRot); /* Ghidra 5757 */
    }

    /* Ghidra 5759-5763: unique_ptr<CUnisocTrustOsKeymaster>::reset(newKm) */
    CUnisocTrustOsKeymaster *oldKm =
        *reinterpret_cast<CUnisocTrustOsKeymaster **>(self + 0x38);
    *reinterpret_cast<CUnisocTrustOsKeymaster **>(self + 0x38) = newKm;
    if (oldKm != nullptr) {
        void (*deletingDtor)(CUnisocTrustOsKeymaster *, int) =
            reinterpret_cast<void (*)(CUnisocTrustOsKeymaster *, int)>(
                oldKm->vftable[0]);
        deletingDtor(oldKm, 1);                       /* Ghidra 5762 */
    }

    freeMsvcStringHeapBlock(&rotStr);
    freeMsvcStringHeapBlock(&vbmetaScratch);          /* Ghidra 5764-5773 */
    /* Ghidra 5774: ~QByteArray(&rot) — RAII. */
    return 1;                                         /* Ghidra 5775: CONCAT71(..., 1) */
}

/* ============================================================================
 * [VA: 0x1404689a0 | MOBILeditForensic.exe.c:732329 | FUN_1404689a0]
 * Reconstructed: cloneKeymasterTemplateVector30 — INFERRED: method vtbl của
 *   `CUnisocTrustOsKeymaster` copy-construct `vector<Entry30>` tại `self + 0x20`
 *   (`vec30` gồm 4 template Entry30 khởi tạo trong `CUnisocTrustOsKeymaster_ctor`
 *   FUN_140466b00) sang `outVec`:
 *     - `count = (end - begin) / 0x30`; nếu `count > 0x555555555555555` ⇒
 *       `FUN_1404590b0()` (`throwVectorTooLong30`, noreturn).
 *     - Cấp phát buffer qua `FUN_140458c00(outVec, count)` (`allocEntry30Buffer`),
 *       copy từng phần tử `{code@+0x00, text@+0x08 (FUN_140293c50), flag@+0x28}`.
 * Original unit: AndroidDecryptUnisocTrustOsTee.cpp (§4.2: method của
 *   `CUnisocTrustOsKeymaster`, thao tác `self + 0x20..+0x28`).
 * Ghidra: 5779-5808.
 * ============================================================================ */
ulonglong *cloneKeymasterTemplateVector30(longlong self, ulonglong *outVec)
{
    outVec[0] = 0;                                    /* Ghidra 5787 */
    outVec[1] = 0;                                    /* Ghidra 5788 */
    outVec[2] = 0;                                    /* Ghidra 5789 */

    const char *srcBegin = *reinterpret_cast<const char *const *>(self + 0x20);
    const char *srcEnd   = *reinterpret_cast<const char *const *>(self + 0x28);
    const uint64_t count = static_cast<uint64_t>(srcEnd - srcBegin) / 0x30ULL;

    if (count != 0) {                                 /* Ghidra 5791 */
        if (0x555555555555555ULL < count) {           /* Ghidra 5792 */
            // WARNING: Subroutine does not return
            FUN_1404590b0();                          /* Ghidra 5794 */
        }
        FUN_140458c00(outVec, count);                 /* Ghidra 5796: allocEntry30Buffer */

        Entry30 *dst = reinterpret_cast<Entry30 *>(outVec[0]);
        const Entry30 *end = reinterpret_cast<const Entry30 *>(srcEnd);
        for (const Entry30 *src = reinterpret_cast<const Entry30 *>(srcBegin);
             src != end; ++src, ++dst) {              /* Ghidra 5799: stride 0xc dwords = 0x30 B */
            dst->code = src->code;                    /* Ghidra 5800 */
            FUN_140293c50(&dst->text, &src->text);    /* Ghidra 5801 */
            dst->flag = src->flag;                    /* Ghidra 5802 */
        }
        outVec[1] = reinterpret_cast<ulonglong>(dst); /* Ghidra 5805 */
    }
    return outVec;                                    /* Ghidra 5807 */
}

/* ============================================================================
 * [VA: 0x140468a80 | MOBILeditForensic.exe.c:732362 | FUN_140468a80]
 * Reconstructed: buildLegacyDerivationCandidates — INFERRED: helper của
 *   `CAndroidDecryptUnisocTrustOsHwkey` sinh `vector<SDerivationParams>` (8 B/mục)
 *   cho chế độ legacy (deriveVersion = 0):
 *     - Nếu `hwkeyHints[0] == 0` (chưa biết keySize) ⇒ 2 phần tử `{0x10, 0}` và
 *       `{0x20, 0}` (`&DAT_00000010`, `&DAT_00000020`).
 *     - Ngược lại ⇒ 1 phần tử `*(uint64_t*)hwkeyHints`.
 *   Logic này được MSVC inline trực tiếp vào `deriveGatekeeperKey` (@4770-4783)
 *   và `buildKeymasterCandidateKeys` (@5072-5086).
 * Original unit: AndroidDecryptUnisocTrustOsTee.cpp (§4.2: VA-adjacent + twin
 *   của `FUN_140468b00`).
 * Ghidra: 5811-5836.
 * ============================================================================ */
undefined8 *buildLegacyDerivationCandidates(int *hwkeyHints, undefined8 *vecOut)
{
    undefined8 seeds[2];                              /* Ghidra local_28 / ppuStack_20 */
    undefined8 singleSeed;                            /* Ghidra local_res18 */
    undefined8 *srcRange[2];                          /* Ghidra local_18 / ppuStack_10 */

    if (*hwkeyHints == 0) {                           /* Ghidra 5821 */
        seeds[0] = reinterpret_cast<undefined8>(&DAT_00000010); /* {0x10, 0} */
        seeds[1] = reinterpret_cast<undefined8>(&DAT_00000020); /* {0x20, 0} */
        srcRange[0] = &seeds[0];                      /* Ghidra 5822 */
        srcRange[1] = &seeds[2];                      /* Ghidra 5824: &local_18 = +0x10 B */
    }
    else {
        singleSeed = *reinterpret_cast<undefined8 *>(hwkeyHints); /* Ghidra 5828 */
        srcRange[0] = &singleSeed;                    /* Ghidra 5829/5831 */
        srcRange[1] = &singleSeed + 1;                /* Ghidra 5830/5832: &local_res20 = +8 B */
    }
    FUN_140466a10(vecOut, reinterpret_cast<const undefined8 *>(srcRange)); /* Ghidra 5834 */
    return vecOut;                                    /* Ghidra 5835 */
}

/* ============================================================================
 * [VA: 0x140468b00 | MOBILeditForensic.exe.c:732391 | FUN_140468b00]
 * Reconstructed: buildVersionedDerivationCandidates — INFERRED: helper của
 *   `CAndroidDecryptUnisocTrustOsHwkey` sinh `vector<SDerivationParams>` (8 B/mục,
 *   `{int32 keySize, int32 deriveVersion}`) cho chế độ `versioned_v1/v2`:
 *     - `keySizeHint == 0`: 4 tổ hợp `{0x10, 1}, {0x10, 2}, {0x20, 1}, {0x20, 2}`.
 *     - `keySizeHint != 0 && deriveVersionHint == 0`: 2 tổ hợp `{keySize, 1}, {keySize, 2}`.
 *     - Cả hai đã chốt (`deriveVersionHint != 0`): 1 phần tử `*(uint64_t*)hwkeyHints`.
 * Original unit: AndroidDecryptUnisocTrustOsTee.cpp (§4.2: caller `deriveGatekeeperKey`
 *   @4759 + inlined trong `buildKeymasterCandidateKeys` @5231-5254).
 * Ghidra: 5839-5880.
 * ============================================================================ */
undefined8 *buildVersionedDerivationCandidates(int *hwkeyHints, void *vecOut)
{
    int keySize = hwkeyHints[0];                      /* Ghidra 5854 */
    uint64_t seeds[4];                                /* Ghidra local_38..local_1c */
    uint64_t singleSeed;                              /* Ghidra local_res18 */
    uint64_t *srcRange[2];                            /* Ghidra local_18 / ppuStack_10 */

    if (keySize == 0) {                               /* Ghidra 5855-5862 */
        keySize = 0x10;
        seeds[0] = (static_cast<uint64_t>(1) << 32) | static_cast<uint32_t>(keySize);
        seeds[1] = (static_cast<uint64_t>(2) << 32) | static_cast<uint32_t>(keySize);
        seeds[2] = (static_cast<uint64_t>(1) << 32) | 0x20ULL;
        seeds[3] = (static_cast<uint64_t>(2) << 32) | 0x20ULL;
        srcRange[0] = &seeds[0];                      /* Ghidra 5874 */
        srcRange[1] = &seeds[4];                      /* Ghidra 5856: &local_18 = +0x20 B */
    }
    else if (hwkeyHints[1] != 0) {                    /* Ghidra 5864-5870 */
        singleSeed = *reinterpret_cast<uint64_t *>(hwkeyHints);
        srcRange[0] = &singleSeed;
        srcRange[1] = &singleSeed + 1;                /* &local_res20 = +8 B */
    }
    else {                                            /* Ghidra 5872-5876 */
        seeds[0] = (static_cast<uint64_t>(1) << 32) | static_cast<uint32_t>(keySize);
        seeds[1] = (static_cast<uint64_t>(2) << 32) | static_cast<uint32_t>(keySize);
        srcRange[0] = &seeds[0];
        srcRange[1] = &seeds[2];                      /* &local_28 = +0x10 B */
    }

    undefined8 *outPtr = static_cast<undefined8 *>(vecOut);
    FUN_140466a10(outPtr, reinterpret_cast<const undefined8 *>(srcRange)); /* Ghidra 5878 */
    return outPtr;                                    /* Ghidra 5879 */
}

/* ============================================================================
 * [VA: 0x140468bc0 | MOBILeditForensic.exe.c:732436 | FUN_140468bc0]
 * Reconstructed: buildVersionedDerivationInput — INFERRED: đóng gói KDF info
 *   structure của Unisoc TrustOS (`hwkey_derive_versioned_v1/v2`) bằng
 *   `QDataStream` Little-Endian (WriteOnly = 2, LittleEndian = 1):
 *     - 16 B magic `"UNISOC TRUST OS\0"` (`writeRawData(..., 0x10)`)
 *     - 4 B LE `int32 param7` (0)
 *     - 4 B LE `int32 param6` (`0` cho Gatekeeper; `*(int*)(blobInfo+0x6c)` cho Keymaster)
 *     - 16 B ASCII `"DERIVE VERSIONED"` (không gồm NUL — strlen loop `lVar2 == 16`)
 *     - Nếu `params->deriveVersion == 1` (*(int*)(paramsPtr+4) == 1): ghi thêm
 *       1 byte `'\0'` (khác biệt format giữa versioned v1 và versioned v2!)
 *     - 16 B `salt16` (`writeRawData(param_5, 0x10)`)
 *     - 28 B (`0x1c`) zero padding (`local_50[0..0x1b] = 0`)
 *     - `contextLen` B `contextStr` (`"com.android.trusty.gadekeeper hmac key"`
 *       hoặc `"KeymasterMaster"`).
 * Original unit: AndroidDecryptUnisocTrustOsTee.cpp (§4.2: literal
 *   `"UNISOC TRUST OS"` + caller duy nhất `deriveHwkeyVersioned` @5366).
 * Ghidra: 5883-5944.
 * ============================================================================ */
QByteArray *buildVersionedDerivationInput(undefined8 hwkeyUnused, QByteArray *out,
                                          const char *contextStr, int contextLen,
                                          const char *salt16, int param6,
                                          int param7, longlong paramsPtr)
{
    (void)hwkeyUnused;
    *out = QByteArray();                              /* Ghidra 5895 */
    QDataStream stream(out, 2);                       /* Ghidra 5896: QIODevice::WriteOnly */
    stream.setByteOrder(1);                           /* Ghidra 5897: QDataStream::LittleEndian */

    char zeroPad[0x1c];                               /* Ghidra 5898-5925: local_50[0..0x1b] */
    memset(zeroPad, 0, sizeof(zeroPad));

    stream.writeRawData("UNISOC TRUST OS", 0x10);     /* Ghidra 5926: 15 chars + NUL */
    stream << param7 << param6;                       /* Ghidra 5927-5928 */

    /* Ghidra 5929-5935: strlen("DERIVE VERSIONED") == 16 */
    longlong labelLen = -1;
    do {
        labelLen = labelLen + 1;
    } while ("DERIVE VERSIONED"[labelLen] != '\0');
    stream.writeRawData("DERIVE VERSIONED", static_cast<int>(labelLen));

    if (*reinterpret_cast<const int *>(paramsPtr + 4) == 1) { /* Ghidra 5936 */
        stream << '\0';                               /* Ghidra 5937: v1 extra NUL byte */
    }

    stream.writeRawData(salt16, 0x10);                /* Ghidra 5939 */
    stream.writeRawData(zeroPad, 0x1c);               /* Ghidra 5940 */
    stream.writeRawData(contextStr, contextLen);      /* Ghidra 5941 */
    /* Ghidra 5942: ~QDataStream(local_30) — RAII. */
    return out;                                       /* Ghidra 5943 */
}

/* ============================================================================
 * [VA: 0x140468d10 | MOBILeditForensic.exe.c:732501 | FUN_140468d10]
 * Reconstructed: selectVersionedKdfSalt — INFERRED: trả `QByteArray` trỏ tới
 *   hằng KDF salt tĩnh trong `.rdata` theo `params->deriveVersion`
 *   (`*(int*)(paramsPtr + 4)`):
 *     - `1` ⇒ `0x141cf3978` (Ghidra hiển thị 32-bit `0x41cf3978`)
 *     - `2` ⇒ `0x141cf3998` (Ghidra hiển thị 32-bit `0x41cf3998`)
 *     - khác ⇒ `QByteArray()` rỗng.
 *   Hàm này được MSVC inline tại `deriveHwkeyVersioned` (@5367-5377).
 * Original unit: AndroidDecryptUnisocTrustOsTee.cpp (§4.2: VA-adjacent + inlined
 *   trong `FUN_140468080`).
 * Ghidra: 5947-5964.
 * ============================================================================ */
QByteArray *selectVersionedKdfSalt(undefined8 hwkeyUnused, QByteArray *out,
                                   longlong paramsPtr)
{
    (void)hwkeyUnused;
    const int deriveVer = *reinterpret_cast<const int *>(paramsPtr + 4);
    const char *rawAddr = nullptr;
    if (deriveVer == 1) {                             /* Ghidra 5952 */
        rawAddr = reinterpret_cast<const char *>(0x141cf3978ULL); /* Ghidra: 0x41cf3978 */
    }
    else {
        if (deriveVer != 2) {                         /* Ghidra 5956 */
            *out = QByteArray();                      /* Ghidra 5957 */
            return out;                               /* Ghidra 5958 */
        }
        rawAddr = reinterpret_cast<const char *>(0x141cf3998ULL); /* Ghidra: 0x41cf3998 */
    }
    *out = QByteArray::fromRawData(rawAddr, 0x20 /* INFERRED */); /* Ghidra 5962 */
    return out;                                       /* Ghidra 5963 */
}

/* ============================================================================
 * [VA: 0x140468d70 | MOBILeditForensic.exe.c:732522 | FUN_140468d70]
 * Reconstructed: selectVersionedHwkeyTag — INFERRED: trả `QByteArray` trỏ tới
 *   hằng hwkey seed/tag tĩnh trong `.rdata` theo `params->deriveVersion`
 *   (`*(int*)(paramsPtr + 4)`):
 *     - `1` ⇒ `0x141cf3938` (Ghidra hiển thị 32-bit `0x41cf3938`)
 *     - `2` ⇒ `0x141cf3958` (Ghidra hiển thị 32-bit `0x41cf3958`)
 *     - khác ⇒ `QByteArray()` rỗng.
 *   Hàm này được MSVC inline tại `deriveHwkeyVersioned` (@5354-5365).
 * Original unit: AndroidDecryptUnisocTrustOsTee.cpp (§4.2: VA-adjacent + inlined
 *   trong `FUN_140468080`).
 * Ghidra: 5967-5984.
 * ============================================================================ */
QByteArray *selectVersionedHwkeyTag(undefined8 hwkeyUnused, QByteArray *out,
                                    longlong paramsPtr)
{
    (void)hwkeyUnused;
    const int deriveVer = *reinterpret_cast<const int *>(paramsPtr + 4);
    const char *rawAddr = nullptr;
    if (deriveVer == 1) {                             /* Ghidra 5972 */
        rawAddr = reinterpret_cast<const char *>(0x141cf3938ULL); /* Ghidra: 0x41cf3938 */
    }
    else {
        if (deriveVer != 2) {                         /* Ghidra 5976 */
            *out = QByteArray();                      /* Ghidra 5977 */
            return out;                               /* Ghidra 5978 */
        }
        rawAddr = reinterpret_cast<const char *>(0x141cf3958ULL); /* Ghidra: 0x41cf3958 */
    }
    *out = QByteArray::fromRawData(rawAddr, 0x20 /* INFERRED */); /* Ghidra 5982 */
    return out;                                       /* Ghidra 5983 */
}

} // namespace qunlocking
