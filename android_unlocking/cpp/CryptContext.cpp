/*
 * CryptContext.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\CryptContext.cpp
 * Nguồn tái tạo: ../src/09_fscrypt_8variants_contexts.c (2069 dòng) — 49 body:
 *   44 hàm có marker block "[VA: ... | MOBILeditForensic.exe.c:LINE | FUN_...]"
 *   + 4 hàm REA RECONSTRUCTED banner (FUN_140492de0 / FUN_140493770 /
 *   FUN_1404939d0 / FUN_1404948c0) + 1 hàm REA RECOVERED FROM BULK-EXPORT
 *   TIMEOUT (FUN_140494340).
 *   [Ghi chú: README dòng 09 ghi "44 functions" — 44 = số marker block;
 *    cộng 5 banner REA ⇒ 49 body. Discrepancy ghi chú theo STYLE_GUIDE §3:
 *    mỗi marker block xuất hiện đúng một lần trong output.]
 * Subsystem: 8 biến thể Linux fscrypt inode & filename contexts
 *   (Ext4 / F2FS / Samsung Ext4+F2FS / Huawei FBE2 / v2 HKDF-SHA512 / CTS).
 * Style: xem STYLE_GUIDE.md. Trung thành control flow + hằng số + literal +
 *   offset layout. Tệp KHÔNG biên dịch ("reconstruction source-level") ⇒ giữ
 *   rendering Ghidra: QByteArray::append/data/clear, QArrayData::allocate/
 *   sharedNull/deallocate + qBadAlloc, QByteRef::operator=, LOCK()/UNLOCK()
 *   refcount; logger pair → qWarning() << ... NGUYÊN VĂN (§5).
 *
 * Mã QtMsgType trong các literal QMessageLogger: 2 = qWarning, 3 = qCritical.
 * Literal file trong mọi QMessageLogger:
 *   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\CryptContext.cpp"
 *   ⇒ mọi hàm có logger thuộc unit này (STYLE_GUIDE §4.1).
 * Bằng chứng layout: ../include/android_unlocking_structs.h §4
 *   (EFscryptContextVariant, SHuaweiFscryptContextFields,
 *    HUAWEI_UFS_KEY_TABLE_BYTES = 0x780) + §7 (5 aliases:
 *   CryptContext_createFromXattrType = FUN_140492de0,
 *   CCryptContext_decryptFilenameCts = FUN_140493770,
 *   CCryptContextHuawei_unwrapAndSelectUfsSlot = FUN_1404939d0,
 *   CCryptContextV1Samsung_deriveInodeKey = FUN_140494340,
 *   CCryptContextV2_deriveHkdfSha512 = FUN_1404948c0) +
 *   cpp/include/qunlocking/CryptContext.h (class hierarchy + vft slot map).
 */

#include "qunlocking/CryptContext.h"

#include <stdint.h>
#include <string.h>

/* ---- ext khai báo (hàm ngoài tập carved — MSVC CRT / Qt5 / OpenSSL) ---- */

void _invalid_parameter_noinfo_noreturn(void); /* ext: MSVC noreturn assert */
void *FUN_140e361a4(size_t size);              /* ext: operator new — 140e361a4 */
void  thunk_FUN_140e3676c(void *block);        /* ext: operator delete — 140e3676c */
void  thunk_FUN_140e3676c(void *block, uint64_t size); /* ext: sized operator delete */
void  qBadAlloc(void);                         /* ext: Qt5 QArrayData bad-alloc (noreturn) */

typedef void (*code)(void);

/* ext: Ghidra placeholder basic_string — .exe.c:4361-4364 (`typedef struct
 * basic_string<char,...> basic_string<...>;` + `struct basic_string<...>
 * { // PlaceHolder Structure };` rỗng ⇒ sizeof = 1): `basic_string<>
 * local_38 [8]` của Ghidra = 8 byte slot đầu union u của MsvcString; phần
 * còn lại của string là các local kế tiếp trong khai báo (local_30 +
 * uStack_2f = 8 byte u còn lại; local_20 = size; uStack_18 = capacity) —
 * giữ verbatim rendering. */
template <class T = char>
struct basic_string { };

/* ext: base scalar-deleting dtor body dùng chung — free m_masterKey@+0x08
 * (u@+0x08, size@+0x18, cap@+0x20) + reset SSO-empty {0, 0, 0xF}.
 * Definition .exe.c:762995 (ngay trước marker carved set 763020). */
void FUN_140491fd0(longlong self);

/* ext: copy 32 byte — FUN_140293c50 (precedent FuchsiaTee.cpp:31; call-site
 * 09 .c:373/387/395/403 — copy nguyên word block MsvcStdString
 * {u(16B), size(8B), capacity(8B)} = 32 B). */
void FUN_140293c50(void *dst, const void *src);

/* ext: MsvcStdString ctor từ (data,len) — FUN_1400ff800 (SoterTee.cpp:84). */
void *FUN_1400ff800(MsvcStdString *out, const void *data, size_t len);

/* ext: copy n byte → dst (trả dst) — FUN_140295800 (SoterTee.cpp:77). */
longlong *FUN_140295800(longlong *dst, const void *src, size_t n);

/* ext: MsvcStdString copy-assign — FUN_14030e920 (SoterTee.cpp:80). */
void FUN_14030e920(MsvcStdString *dst, const MsvcStdString *src);

/* ext: MsvcStdString grow + resize n byte fill ch — FUN_14030e3d0
 * (TrustedCoreTee.cpp:64 — tham số 3 là register noise). */
void FUN_14030e3d0(MsvcStdString *str, uint64_t n, uint64_t reservedNoise,
                  uint64_t n2, char ch);

/* ext: MSVC throw (noreturn) — FUN_140313790 (SoterTee.cpp:55). */
void FUN_140313790(void);

/* ext: decrypt helper 9-arg — FUN_1405db060 (.exe.c:984909; definition render
 * void nhưng call-site dùng return ⇒ INFERRED: trả số byte ghi). */
ulonglong FUN_1405db060(int mode, const void *d1, uint64_t n1, const void *d2,
                       uint64_t n2, void *out, uint64_t outSize,
                       const void *d3, int flag);

/* ext: join 5 {data,size} spans — FUN_1405db0c0 (miui_password_cracker.h:166;
 * .exe.c:984919 definition void, call-site dùng return ⇒ INFERRED: trả out). */
undefined8 *FUN_1405db0c0(int count, const void *d3, uint64_t n3,
                         const void *d4, uint64_t n4, void *outData,
                         uint64_t outSize, const void *d5, uint64_t n5,
                         const void *d6, uint64_t n6, const void *d7,
                         uint64_t n7);

/* ext: decrypt helper mode 4 (nối 3 buffer vào buf) — FUN_1405db950
 * (SoterTee.cpp:72). */
uint64_t FUN_1405db950(int mode, const char *d1, uint64_t n1, const char *d2,
                      uint64_t n2, char *buf, uint64_t bufSize,
                      const char *d3, int flag);

/* ext: HKDF helper — FUN_1405e0b10 (.exe.c:990358): (out, md, ikm, info,
 * outLen) → out QByteArray*. */
QByteArray *FUN_1405e0b10(QByteArray *out, undefined8 md, QByteArray *ikm,
                         QByteArray *info, int outLen);

/* ext: HMAC helper — FUN_1405e0d10 (.exe.c:990416): (out, md, key, data) →
 * out QByteArray*. */
QByteArray *FUN_1405e0d10(QByteArray *out, undefined8 md, QByteArray *key,
                         QByteArray *data);

/* ext: FUN_140494f50 (.exe.c:764959) — hash/mix helper (out, data, len) → out.
 * Call-site 09 .c:298. INFERRED: chữ ký. */
ulonglong *FUN_140494f50(ulonglong *out, undefined1 *data, longlong len);

/* ext: FUN_140494bd0 — helper SipHash-2-4 finalization (carved trong unit này,
 * marker 09 .c:1981 / 764869; forward decl cho call-site 09 .c:299 trong
 * FUN_140492550). INFERRED: chữ ký. */
namespace qunlocking {
ulonglong FUN_140494bd0(ulonglong *in);
} // namespace qunlocking

/* ext: OpenSSL — SHA256(data, len, out 32B) → out; EVP_sha512() → const EVP_MD*. */
unsigned char *SHA256(const unsigned char *data, size_t len,
                      unsigned char *out);
const void *EVP_sha512(void);

namespace qunlocking {

/* ext: Ghidra vftable symbols — FUN_140492de0 gán base vft trước rồi ghi đè
 * vftable biến thể (Ghidra render class-qualified
 * filesystem_library::_anon_04AE075A::<Class>::vftable). VA theo structs.h §4
 * (Vft cột); VA của CCryptContextGenericBase<>::vftable = UNKNOWN (không nằm
 * trong dải vftable carved). */
extern const void *const CCryptContextGenericBase_vftable;   /* VA UNKNOWN */
extern const void *const CCryptContextV1_vftable;           /* 0x141cf7590 */
extern const void *const CCryptContextV2_vftable;           /* 0x141cf7630 */
extern const void *const CCryptContextV2_2_vftable;          /* 0x141cf76a0 */
extern const void *const CCryptContextV1_2_vftable;          /* 0x141cf7700 */
extern const void *const CCryptContextV1_3_vftable;          /* 0x141cf7750 */
extern const void *const CCryptContextV1SamsungExt4_vftable; /* 0x141cf77a0 */
extern const void *const CCryptContextV1SamsungF2fs_vftable;/* 0x141cf77f0 */
extern const void *const CCryptContextHuawei_vftable;        /* 0x141cf7890 */

namespace {

/* Ghidra (FUN_140492de0 mọi case: puVar3[1..4] = {0,0,0,0xF} + byte = 0;
 * tương tự FUN_140494340/4610/...): init MsvcStdString rỗng — u = {0,0},
 * size = 0, capacity = 0xF (SSO), inline_buf[0] = 0. */
void initEmptyMsvcString(MsvcStdString *s)
{
    memset(s->u.inline_buf, 0, sizeof(s->u.inline_buf));   /* u word0 + word1 */
    s->size = 0;
    s->capacity = 0xF;
    s->u.inline_buf[0] = '\0';
}

/* Ghidra idiom lặp (09 .c:18-28 / 87-97 / 181-191 / 607-616): free heap block
 * của temp string — capacity > 0xF ⇒ block > 0xFFF dùng header word tại
 * data-8 (kèm sanity gap ≤ 0x1F, không thì _invalid_parameter_noinfo_noreturn);
 * ngược lại free thẳng con trỏ data. */
void freeMsvcStringHeapBlock(MsvcStdString *s)
{
    if (s->capacity > 0xF) {
        char *data = s->u.heap_ptr;
        void *pv = data;
        if (0xFFF < s->capacity + 1) {
            void **headerSlot = reinterpret_cast<void **>(data - 8);
            pv = *headerSlot;
            const uint64_t gap = static_cast<uint64_t>(
                reinterpret_cast<uintptr_t>(data) - 8 -
                reinterpret_cast<uintptr_t>(pv));
            if (gap > 0x1F) {
                // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
            }
        }
        thunk_FUN_140e3676c(pv);
    }
}

/* Ghidra (free idiom + reset size=0 / cap=0xF / byte=0 — 09 .c:29-31,
 * 98-100, 192-194): free block rồi reset về SSO-empty. */
void freeAndResetMsvcString(MsvcStdString *s)
{
    freeMsvcStringHeapBlock(s);
    s->size = 0;
    s->capacity = 0xF;
    s->u.inline_buf[0] = '\0';
}

/* ext: MSVC interlocked decrement — Ghidra: LOCK(); old = *slot;
 * *slot = old - 1; UNLOCK() (QArrayData refcount release FUN_140492900).
 * Trả về giá trị CŨ (Ghidra so sánh old == 1). Precedent PhysicalCracker.cpp:241. */
int atomicDecAndTestOld(void *ctrl, int offset)
{
    int *slot = reinterpret_cast<int *>(reinterpret_cast<char *>(ctrl) + offset);
    const int oldValue = *slot;
    *slot = oldValue - 1;
    return oldValue;
}

} // namespace

/* ============================================================================
 * [VA: 0x140492040 | MOBILeditForensic.exe.c:763020 | FUN_140492040]
 * Reconstructed: qunlocking::scalarDeletingDtorBodyV1x
 *   (INFERRED — shared D1 / complete-object dtor body cho 4 class có
 *   m_extraKey@+0x60: V1_2 / V1_3 / V1SamsungExt4 / V1SamsungF2fs; Ghidra
 *   phát ra MỘT hàm chung được 4 thunk D0 0x140492290/2d0/310/350 gọi)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (18-33): free heap block extraKey@+0x60 (cap@+0x78 > 0xF ⇒
 *   header word tại data-8 khi cap+1 > 0xFFF, sanity 0x1F → noreturn; ngược
 *   lại free thẳng data); reset size@+0x70 = 0, cap@+0x78 = 0xF, byte@+0x60 = 0;
 *   FUN_140491fd0(param_1) — base D1 body (free m_masterKey@+0x08).
 *   KHÔNG free-if-flag — khác các thunk D0.
 * ============================================================================ */
void scalarDeletingDtorBodyV1x(longlong self)
{
    /* Ghidra 18-31: extraKey@+0x60 (size@+0x70, capacity@+0x78) — free
     * block + reset SSO-empty (fold helper freeAndResetMsvcString). */
    freeAndResetMsvcString(reinterpret_cast<MsvcStdString *>(
        reinterpret_cast<char *>(self) + 0x60));
    FUN_140491fd0(self);                            /* base D1 body — 09 .c:32 */
}

/* ============================================================================
 * [VA: 0x1404920b0 | MOBILeditForensic.exe.c:763046 | FUN_1404920b0]
 * Reconstructed: qunlocking::scalarDeletingDtorThunkV1
 *   (INFERRED — vft[0] scalar deleting dtor thunk; 1 trong 6 thunk
 *   byte-identical {0b0/0f0/130/170/250/390} = FUN_140491fd0 + free-if-flag.
 *   Shape này dùng cho class không có member extra ngoài base — V1/V2 (và có
 *   thể base vft); cặp lớp↔VA trong nhóm 6 = UNKNOWN, vftable chưa carve.)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (39-44): FUN_140491fd0((longlong)param_1);
 *   if ((param_2 & 1) != 0) thunk_FUN_140e3676c(param_1); return param_1.
 * ============================================================================ */
void *scalarDeletingDtorThunkV1(void *self, uint flag)
{
    FUN_140491fd0(reinterpret_cast<longlong>(self));     /* 09 .c:40 */
    if ((flag & 1) != 0) {
        thunk_FUN_140e3676c(self);                   /* 09 .c:42 */
    }
    return self;
}

/* ============================================================================
 * [VA: 0x1404920f0 | MOBILeditForensic.exe.c:763058 | FUN_1404920f0]
 * Reconstructed: qunlocking::scalarDeletingDtorThunkV2
 *   (INFERRED — giống scalarDeletingDtorThunkV1; 1 trong 6 thunk
 *   byte-identical, lớp↔VA UNKNOWN — xem ghi chú 0x1404920b0)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (50-55): body giống FUN_1404920b0 (40-44).
 * ============================================================================ */
void *scalarDeletingDtorThunkV2(void *self, uint flag)
{
    FUN_140491fd0(reinterpret_cast<longlong>(self));     /* 09 .c:51 */
    if ((flag & 1) != 0) {
        thunk_FUN_140e3676c(self);                   /* 09 .c:53 */
    }
    return self;
}

/* ============================================================================
 * [VA: 0x140492130 | MOBILeditForensic.exe.c:763070 | FUN_140492130]
 * Reconstructed: qunlocking::scalarDeletingDtorThunkGeneric
 *   (INFERRED — cùng shape 6 thunk identical; ỨNG VIÊN vft[0] của
 *   CCryptContextGenericBase (base chỉ có m_masterKey ⇒ D0 = FUN_140491fd0
 *   + free-if-flag). Cũng có thể là duplicate — UNKNOWN.)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (61-66): body giống FUN_1404920b0 (40-44).
 * ============================================================================ */
void *scalarDeletingDtorThunkGeneric(void *self, uint flag)
{
    FUN_140491fd0(reinterpret_cast<longlong>(self));     /* 09 .c:62 */
    if ((flag & 1) != 0) {
        thunk_FUN_140e3676c(self);                   /* 09 .c:64 */
    }
    return self;
}

/* ============================================================================
 * [VA: 0x140492170 | MOBILeditForensic.exe.c:763082 | FUN_140492170]
 * Reconstructed: qunlocking::scalarDeletingDtorThunk4
 *   (UNKNOWN — thunk thứ 4 của nhóm 6 byte-identical {0b0/0f0/130/170/
 *   250/390}; lớp↔VA không recover được — vftable chưa carve)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (72-77): body giống FUN_1404920b0 (40-44).
 * ============================================================================ */
void *scalarDeletingDtorThunk4(void *self, uint flag)
{
    FUN_140491fd0(reinterpret_cast<longlong>(self));     /* 09 .c:74 */
    if ((flag & 1) != 0) {
        thunk_FUN_140e3676c(self);                   /* 09 .c:76 */
    }
    return self;
}

/* ============================================================================
 * [VA: 0x1404921b0 | MOBILeditForensic.exe.c:763094 | FUN_1404921b0]
 * Reconstructed: qunlocking::scalarDeletingDtorHuawei
 *   (EVIDENCE — free m_ufsSlot@+0xB0: CryptContext.h CCryptContextHuawei
 *   (ufsSlot u@+0xB0, size@+0xC0, cap@+0xC8) khớp structs.h §4
 *   SHuaweiFscryptContextFields + HUAWEI_UFS_KEY_TABLE_BYTES)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (83-105): free heap block ufsSlot@+0xB0 (cap@+200 = 0xC8
 *   > 0xF ⇒ idiom header word; cap+1 = 0xC9 ≤ 0xFFF ⇒ free thẳng data);
 *   reset size@+0xC0 = 0, cap@+0xC8 = 0xF, byte@+0xB0 = 0; FUN_140491fd0;
 *   free-if-flag.
 * ============================================================================ */
void *scalarDeletingDtorHuawei(void *self, uint flag)
{
    /* Ghidra 87-100: ufsSlot@+0xB0 (size@+0xC0, capacity@+0xC8 = 200). */
    freeAndResetMsvcString(reinterpret_cast<MsvcStdString *>(
        reinterpret_cast<char *>(self) + 0xB0));
    FUN_140491fd0(reinterpret_cast<longlong>(self));     /* 09 .c:101 */
    if ((flag & 1) != 0) {
        thunk_FUN_140e3676c(self);                   /* 09 .c:103 */
    }
    return self;
}

/* ============================================================================
 * [VA: 0x140492250 | MOBILeditForensic.exe.c:763123 | FUN_140492250]
 * Reconstructed: qunlocking::scalarDeletingDtorThunk5
 *   (UNKNOWN — thunk thứ 5 của nhóm 6 byte-identical; lớp↔VA không recover)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (111-116): body giống FUN_1404920b0 (40-44).
 * ============================================================================ */
void *scalarDeletingDtorThunk5(void *self, uint flag)
{
    FUN_140491fd0(reinterpret_cast<longlong>(self));     /* 09 .c:112 */
    if ((flag & 1) != 0) {
        thunk_FUN_140e3676c(self);                   /* 09 .c:114 */
    }
    return self;
}

/* ============================================================================
 * [VA: 0x140492290 | MOBILeditForensic.exe.c:763135 | FUN_140492290]
 * Reconstructed: qunlocking::scalarDeletingDtorV1_2
 *   (INFERRED — D0 thunk gọi shared body FUN_140492040 (extraKey@+0x60) +
 *   free-if-flag; 4 thunk cùng shape {290/2d0/310/350} ↔ 4 class có
 *   m_extraKey@+0x60 theo thứ tự VA — khớp thứ tự vft VAs V1_2 < V1_3 <
 *   SamsungExt4 < SamsungF2fs = 0x141cf7700/750/7a0/7f0, structs.h §4)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (122-127): FUN_140492040((longlong)param_1);
 *   if ((param_2 & 1) != 0) thunk_FUN_140e3676c(param_1); return param_1.
 * ============================================================================ */
void *scalarDeletingDtorV1_2(void *self, uint flag)
{
    scalarDeletingDtorBodyV1x(                       /* FUN_140492040 — 09 .c:123 */
        reinterpret_cast<longlong>(self));
    if ((flag & 1) != 0) {
        thunk_FUN_140e3676c(self);                   /* 09 .c:125 */
    }
    return self;
}

/* ============================================================================
 * [VA: 0x1404922d0 | MOBILeditForensic.exe.c:763147 | FUN_1404922d0]
 * Reconstructed: qunlocking::scalarDeletingDtorV1_3
 *   (INFERRED — giống FUN_140492290; lớp theo thứ tự VA — xem 0x140492290)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (133-138): body giống FUN_140492290 (123-127).
 * ============================================================================ */
void *scalarDeletingDtorV1_3(void *self, uint flag)
{
    scalarDeletingDtorBodyV1x(                       /* FUN_140492040 — 09 .c:134 */
        reinterpret_cast<longlong>(self));
    if ((flag & 1) != 0) {
        thunk_FUN_140e3676c(self);                   /* 09 .c:136 */
    }
    return self;
}

/* ============================================================================
 * [VA: 0x140492310 | MOBILeditForensic.exe.c:763159 | FUN_140492310]
 * Reconstructed: qunlocking::scalarDeletingDtorV1SamsungExt4
 *   (INFERRED — giống FUN_140492290; lớp theo thứ tự VA — xem 0x140492290)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (144-149): body giống FUN_140492290 (123-127).
 * ============================================================================ */
void *scalarDeletingDtorV1SamsungExt4(void *self, uint flag)
{
    scalarDeletingDtorBodyV1x(                       /* FUN_140492040 — 09 .c:145 */
        reinterpret_cast<longlong>(self));
    if ((flag & 1) != 0) {
        thunk_FUN_140e3676c(self);                   /* 09 .c:147 */
    }
    return self;
}

/* ============================================================================
 * [VA: 0x140492350 | MOBILeditForensic.exe.c:763171 | FUN_140492350]
 * Reconstructed: qunlocking::scalarDeletingDtorV1SamsungF2fs
 *   (INFERRED — giống FUN_140492290; lớp theo thứ tự VA — xem 0x140492290)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (155-160): body giống FUN_140492290 (123-127).
 * ============================================================================ */
void *scalarDeletingDtorV1SamsungF2fs(void *self, uint flag)
{
    scalarDeletingDtorBodyV1x(                       /* FUN_140492040 — 09 .c:156 */
        reinterpret_cast<longlong>(self));
    if ((flag & 1) != 0) {
        thunk_FUN_140e3676c(self);                   /* 09 .c:158 */
    }
    return self;
}

/* ============================================================================
 * [VA: 0x140492390 | MOBILeditForensic.exe.c:763183 | FUN_140492390]
 * Reconstructed: qunlocking::scalarDeletingDtorThunk6
 *   (UNKNOWN — thunk thứ 6 của nhóm 6 byte-identical; lớp↔VA không recover)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (166-171): body giống FUN_1404920b0 (40-44).
 * ============================================================================ */
void *scalarDeletingDtorThunk6(void *self, uint flag)
{
    FUN_140491fd0(reinterpret_cast<longlong>(self));     /* 09 .c:167 */
    if ((flag & 1) != 0) {
        thunk_FUN_140e3676c(self);                   /* 09 .c:169 */
    }
    return self;
}

/* ============================================================================
 * [VA: 0x1404923d0 | MOBILeditForensic.exe.c:763195 | FUN_1404923d0]
 * Reconstructed: qunlocking::scalarDeletingDtorV2_2
 *   (EVIDENCE — free m_extraKey@+0x70 (size@+0x80, cap@+0x88) +
 *   ~QByteArray m_salt@+0x68: CryptContext.h CCryptContextV2_2 layout
 *   (m_keyIndex@+0x60, m_salt@+0x68, m_extraKey@+0x70))
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (177-200): free heap block string@+0x70 (cap@+0x88 > 0xF
 *   ⇒ idiom header word, free thẳng vì cap+1 ≤ 0xFFF); reset size@+0x80 = 0,
 *   cap@+0x88 = 0xF, byte@+0x70 = 0; QByteArray::~QByteArray(+0x68);
 *   FUN_140491fd0; free-if-flag.
 * ============================================================================ */
void *scalarDeletingDtorV2_2(void *self, uint flag)
{
    /* Ghidra 181-194: m_extraKey@+0x70 (size@+0x80, capacity@+0x88). */
    freeAndResetMsvcString(reinterpret_cast<MsvcStdString *>(
        reinterpret_cast<char *>(self) + 0x70));
    reinterpret_cast<QByteArray *>(                   /* m_salt — 09 .c:195 */
        reinterpret_cast<char *>(self) + 0x68)->~QByteArray();
    FUN_140491fd0(reinterpret_cast<longlong>(self));     /* 09 .c:196 */
    if ((flag & 1) != 0) {
        thunk_FUN_140e3676c(self);                   /* 09 .c:198 */
    }
    return self;
}

/* ============================================================================
 * [VA: 0x140492470 | MOBILeditForensic.exe.c:763225 | FUN_140492470]
 * Reconstructed: qunlocking::makeDescriptorVectorPlain
 *   (INFERRED — vector factory: dựng MsvcStdVectorBytes 1-phần tử
 *   FscryptDescriptorElement (16 B) với field0 = param_4, field4 = 0.
 *   Param_2 (Ghidra undefined8 *) = vector {begin, end, cap_end};
 *   param_3 = register noise (không dùng trong thân hàm).)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (207-220): zero {begin,end,cap_end}; alloc 0x10;
 *   begin = block; cap_end = block+0x10 (puVar1 + 2 — qword arithmetic);
 *   zero 2 qword đầu element (field0..pad12); end = block+0x10;
 *   *(uint32*)block = param_4; return param_2.
 * ============================================================================ */
MsvcStdVectorBytes *makeDescriptorVectorPlain(void *self,
                                             MsvcStdVectorBytes *vectorOut,
                                             undefined8 reserved,
                                             uint32_t field0)
{
    (void)self;   /* Ghidra param_1 — không dùng trong thân hàm */
    vectorOut->begin = nullptr;                /* Ghidra 210: *param_2 = 0 */
    vectorOut->end = nullptr;                  /* Ghidra 211 */
    vectorOut->cap_end = nullptr;               /* Ghidra 212 */
    uint8_t *block = static_cast<uint8_t *>(FUN_140e361a4(0x10));  /* 213 */
    vectorOut->begin = block;                  /* Ghidra 214 */
    vectorOut->cap_end = block + 0x10;          /* Ghidra 215: puVar1 + 2 */
    /* Ghidra 216-217: *puVar1 = 0; puVar1[1] = 0 — zero 2 qword (16 B). */
    *reinterpret_cast<ulonglong *>(block) = 0;
    reinterpret_cast<ulonglong *>(block)[1] = 0;
    vectorOut->end = block + 0x10;             /* Ghidra 218 */
    /* Ghidra 219: *(uint32*)*param_2 = param_4 — element field0. */
    reinterpret_cast<FscryptDescriptorElement *>(block)->field0 = field0;
    return vectorOut;
}

/* ============================================================================
 * [VA: 0x1404924d0 | MOBILeditForensic.exe.c:763246 | FUN_1404924d0]
 * Reconstructed: qunlocking::makeDescriptorVectorHuawei
 *   (EVIDENCE — field4 = ufs_slot_hash@+0xA8 khi ufsSlot.size@+0xC0 ≠ 0:
 *   structs.h §4 SHuaweiFscryptContextFields. INFERRED phần còn lại: cùng
 *   skeleton vector factory 1-phần tử như FUN_140492470.)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (226-242): skeleton giống FUN_140492470 (210-219); thêm
 *   239-241: if (*(longlong*)(self + 0xC0) != 0) → element.field4 =
 *   *(uint32*)(self + 0xA8).
 * ============================================================================ */
MsvcStdVectorBytes *makeDescriptorVectorHuawei(void *self,
                                               MsvcStdVectorBytes *vectorOut,
                                               undefined8 reserved,
                                               uint32_t field0)
{
    const char *bytes = reinterpret_cast<const char *>(self);
    (void)reserved;   /* Ghidra param_3 — không dùng trong thân hàm */
    vectorOut->begin = nullptr;                /* Ghidra 229: *param_2 = 0 */
    vectorOut->end = nullptr;                  /* Ghidra 230 */
    vectorOut->cap_end = nullptr;               /* Ghidra 231 */
    uint8_t *block = static_cast<uint8_t *>(FUN_140e361a4(0x10));  /* 232 */
    vectorOut->begin = block;                  /* Ghidra 233 */
    vectorOut->cap_end = block + 0x10;          /* Ghidra 234: puVar1 + 2 */
    /* Ghidra 235-236: *puVar1 = 0; puVar1[1] = 0 — zero 2 qword (16 B). */
    *reinterpret_cast<ulonglong *>(block) = 0;
    reinterpret_cast<ulonglong *>(block)[1] = 0;
    vectorOut->end = block + 0x10;             /* Ghidra 237 */
    FscryptDescriptorElement *element =
        reinterpret_cast<FscryptDescriptorElement *>(block);
    element->field0 = field0;                   /* Ghidra 238 */
    /* Ghidra 239-241: ufsSlot.size@+0xC0 ≠ 0 ⇒ field4 = ufs_slot_hash@+0xA8. */
    if (*reinterpret_cast<const longlong *>(bytes + 0xC0) != 0) {
        element->field4 =
            *reinterpret_cast<const uint32_t *>(bytes + 0xA8);
    }
    return vectorOut;
}

/* ============================================================================
 * [VA: 0x140492550 | MOBILeditForensic.exe.c:763269 | FUN_140492550]
 * Reconstructed: qunlocking::makeDescriptorVectorKeyedSha256
 *   (INFERRED — vector factory 1-phần tử như FUN_140492470/24d0/26d0, thêm
 *   nhánh theo bit 0x10 của byte@+0x3b (cờ trong payload — byte thứ 4 của
 *   word0@+0x38): off ⇒ skeleton giống FUN_1404926d0 (265-277 ≡ 314-326);
 *   on ⇒ SHA256(extraKey@+0x60) → 4 qword digest XOR 4 chunk ASCII của
 *   "somepseudorandomlygeneratedbytes" → FUN_140494f50 → FUN_140494bd0 →
 *   field0 = (int)crc + param_4. Layout keyIndex@+0x58 / extraKey size@+0x70
 *   / cap@+0x78 ⇒ ứng viên V1_2 hoặc V1SamsungF2fs (cùng layout 0x80 B) —
 *   lớp↔VA UNKNOWN.)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (264-305): branch byte@+0x3b & 0x10; on-branch:
 *   extraKey data ptr (cap@+0x78 > 0xF ⇒ heap), SHA256 → digest 32 B,
 *   alloc 16 B + zero, scratch 6 qword XOR, FUN_140494f50(scratch, &keyIndex,
 *   8), helper CRC, field0 = (int)crc + param_4, vector {block, block+4 int,
 *   block+4 int}.
 * ============================================================================ */
MsvcStdVectorBytes *makeDescriptorVectorKeyedSha256(void *self,
                                                    MsvcStdVectorBytes *vectorOut,
                                                    undefined8 reserved,
                                                    int32_t field0)
{
    const char *bytes = reinterpret_cast<const char *>(self);
    (void)reserved;   /* Ghidra param_3 — không dùng trong thân hàm */

    /* Ghidra 264: bit 0x10 của byte@+0x3b (flags trong payload). */
    if ((static_cast<unsigned char>(bytes[0x3b]) & 0x10) == 0) {
        /* Ghidra 265-277: skeleton 1-phần tử — giống FUN_1404926d0. */
        vectorOut->begin = nullptr;                /* Ghidra 265 */
        vectorOut->end = nullptr;                  /* Ghidra 266 */
        vectorOut->cap_end = nullptr;               /* Ghidra 267 */
        uint8_t *block = static_cast<uint8_t *>(FUN_140e361a4(0x10));  /* 268 */
        vectorOut->begin = block;                  /* Ghidra 269 */
        vectorOut->cap_end = block + 0x10;          /* Ghidra 270: puVar4 + 2 */
        /* Ghidra 271-272: *puVar4 = 0; puVar4[1] = 0 — zero 2 qword (16 B). */
        *reinterpret_cast<ulonglong *>(block) = 0;
        reinterpret_cast<ulonglong *>(block)[1] = 0;
        vectorOut->end = block + 0x10;             /* Ghidra 273 */
        FscryptDescriptorElement *element =
            reinterpret_cast<FscryptDescriptorElement *>(block);
        element->field0 = static_cast<uint32_t>(field0);   /* Ghidra 274 */
        /* Ghidra 275-277: size@+0x70 ≠ 0 ⇒ field4 = keyIndex@+0x58. */
        if (*reinterpret_cast<const longlong *>(bytes + 0x70) != 0) {
            element->field4 =
                *reinterpret_cast<const uint32_t *>(bytes + 0x58);
        }
    } else {
        /* Ghidra 280-283: extraKey@+0x60 — capacity@+0x78 > 0xF ⇒ heap data
         * (load con trỏ tại +0x60), ngược lại inline buffer tại +0x60. */
        const undefined1 *extraKeyData =
            reinterpret_cast<const undefined1 *>(bytes + 0x60);
        if (0xF < *reinterpret_cast<const ulonglong *>(bytes + 0x78)) {
            extraKeyData =
                *reinterpret_cast<undefined1 *const *>(bytes + 0x60);
        }
        /* Ghidra 254-255 + 284: SHA256(extraKey, size@+0x70, &local_70) —
         * digest 32 B tại &local_70 (local_70/local_68 = word 0-1; 2 qword
         * sau Ghidra không đặt tên). */
        ulonglong local_70 = 0;
        ulonglong local_68 = 0;
        ulonglong local_60 = 0;   /* digest word 2 — Ghidra unnamed */
        ulonglong local_58 = 0;   /* digest word 3 — Ghidra unnamed */
        SHA256(extraKeyData, *reinterpret_cast<const ulonglong *>(bytes + 0x70),
               reinterpret_cast<unsigned char *>(&local_70));
        /* Ghidra 285: alloc 16 B block element (Ghidra: int *piVar1). */
        int32_t *piVar1 = reinterpret_cast<int32_t *>(FUN_140e361a4(0x10));
        /* Ghidra 286: local_20 = 0 — slot stack, không đọc lại. */
        ulonglong local_20 = 0;
        (void)local_20;
        /* Ghidra 287-290: zero 4 int (16 B block). */
        piVar1[0] = 0;
        piVar1[1] = 0;
        piVar1[2] = 0;
        piVar1[3] = 0;
        /* Ghidra 291: local_res8 = keyIndex@+0x58 (zero-extend 32→64 bit). */
        ulonglong local_res8 = static_cast<ulonglong>(
            *reinterpret_cast<const uint32_t *>(bytes + 0x58));
        /* Ghidra 292: local_30 = 0. */
        undefined8 local_30 = 0;
        /* Ghidra 293-296: 4 qword = digest word XOR 4 chunk ASCII của
         * "somepseudorandomlygeneratedbytes" ("some pseudo randomly generated
         * bytes" bỏ khoảng trắng):
         *   0x736f6d6570736575 = "somepseu" | 0x646f72616e646f6d = "dorandom"
         *   0x6c7967656e657261 = "lygenera" | 0x7465646279746573 = "tedbytes"
         * digest word 0-1 (local_70/local_68) tái sử dụng cho cặp 3-4. */
        ulonglong local_50 = local_70 ^ 0x736f6d6570736575ULL;
        ulonglong local_48 = local_68 ^ 0x646f72616e646f6dULL;
        ulonglong local_40 = local_70 ^ 0x6c7967656e657261ULL;
        ulonglong local_38 = local_68 ^ 0x7465646279746573ULL;
        /* Ghidra 297: local_28 = &local_30. */
        undefined8 *local_28 = &local_30;
        /* Ghidra 298: FUN_140494f50(&local_50, &local_res8, 8) — mix helper. */
        ulonglong *puVar2 = FUN_140494f50(
            reinterpret_cast<ulonglong *>(&local_50),
            reinterpret_cast<undefined1 *>(&local_res8), 8);
        /* Ghidra 299-300: helper CRC/mix → field0 = (int)crc + param_4. */
        ulonglong uVar3 = FUN_140494bd0(puVar2);
        piVar1[0] = static_cast<int32_t>(uVar3) + field0;
        /* Ghidra 301-303: vector {begin, end, cap_end} — end = cap_end =
         * piVar1 + 4 (int* ⇒ +16 B = 1 element 16 B). */
        vectorOut->begin = reinterpret_cast<uint8_t *>(piVar1);
        vectorOut->end = reinterpret_cast<uint8_t *>(piVar1 + 4);
        vectorOut->cap_end = reinterpret_cast<uint8_t *>(piVar1 + 4);
    }
    return vectorOut;                          /* Ghidra 305 */
}

/* ============================================================================
 * [VA: 0x1404926d0 | MOBILeditForensic.exe.c:763333 | FUN_1404926d0]
 * Reconstructed: qunlocking::makeDescriptorVectorKeyIndex
 *   (INFERRED — vector factory 1-phần tử: field0 = param_4;
 *   field4 = keyIndex@+0x58 khi extraKey.size@+0x70 ≠ 0. Skeleton =
 *   FUN_140492470. Layout +0x58/+0x70/+0x78 ⇒ ứng viên nhóm V1x
 *   (V1_2 / V1_3 / V1SamsungExt4 / V1SamsungF2fs) — lớp↔VA UNKNOWN.
 *   Cũng là nhánh "off" của FUN_140492550 (265-277 ≡ 314-326).)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (314-327).
 * ============================================================================ */
MsvcStdVectorBytes *makeDescriptorVectorKeyIndex(void *self,
                                                 MsvcStdVectorBytes *vectorOut,
                                                 undefined8 reserved,
                                                 uint32_t field0)
{
    const char *bytes = reinterpret_cast<const char *>(self);
    (void)reserved;   /* Ghidra param_3 — không dùng trong thân hàm */
    vectorOut->begin = nullptr;                /* Ghidra 314 */
    vectorOut->end = nullptr;                  /* Ghidra 315 */
    vectorOut->cap_end = nullptr;               /* Ghidra 316 */
    uint8_t *block = static_cast<uint8_t *>(FUN_140e361a4(0x10));  /* 317 */
    vectorOut->begin = block;                  /* Ghidra 318 */
    vectorOut->cap_end = block + 0x10;          /* Ghidra 319: puVar1 + 2 */
    /* Ghidra 320-321: *puVar1 = 0; puVar1[1] = 0 — zero 2 qword (16 B). */
    *reinterpret_cast<ulonglong *>(block) = 0;
    reinterpret_cast<ulonglong *>(block)[1] = 0;
    vectorOut->end = block + 0x10;             /* Ghidra 322 */
    FscryptDescriptorElement *element =
        reinterpret_cast<FscryptDescriptorElement *>(block);
    element->field0 = field0;                   /* Ghidra 323 */
    /* Ghidra 324-326: size@+0x70 ≠ 0 ⇒ field4 = keyIndex@+0x58. */
    if (*reinterpret_cast<const longlong *>(bytes + 0x70) != 0) {
        element->field4 =
            *reinterpret_cast<const uint32_t *>(bytes + 0x58);
    }
    return vectorOut;                          /* Ghidra 327 */
}

/* ============================================================================
 * [VA: 0x140492740 | MOBILeditForensic.exe.c:763356 | FUN_140492740]
 * Reconstructed: qunlocking::makeDescriptorVectorBlockOffset
 *   (EVIDENCE-ish — field0 = (int)((blockParam@+0x80 + offset) >> 9):
 *   +0x80 = m_blockParam (V1_3 / V1SamsungExt4 — 0x88 B, CryptContext.h);
 *   >> 9 = chia 512 ⇒ sector index từ block offset (logical shift 64-bit —
 *   Ghidra: (int)((ulonglong)(*(longlong*)(param_1 + 0x80) + param_3) >> 9)).
 *   INFERRED: skeleton vector + lớp↔VA.)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (336-346).
 * ============================================================================ */
MsvcStdVectorBytes *makeDescriptorVectorBlockOffset(void *self,
                                                    MsvcStdVectorBytes *vectorOut,
                                                    longlong offset)
{
    const char *bytes = reinterpret_cast<const char *>(self);
    vectorOut->begin = nullptr;                /* Ghidra 336 */
    vectorOut->end = nullptr;                  /* Ghidra 337 */
    vectorOut->cap_end = nullptr;               /* Ghidra 338 */
    uint8_t *block = static_cast<uint8_t *>(FUN_140e361a4(0x10));  /* 339 */
    vectorOut->begin = block;                  /* Ghidra 340 */
    vectorOut->cap_end = block + 0x10;          /* Ghidra 341: puVar1 + 2 */
    /* Ghidra 342-343: *puVar1 = 0; puVar1[1] = 0 — zero 2 qword (16 B). */
    *reinterpret_cast<ulonglong *>(block) = 0;
    reinterpret_cast<ulonglong *>(block)[1] = 0;
    vectorOut->end = block + 0x10;             /* Ghidra 344 */
    /* Ghidra 345: field0 = (int)((blockParam@+0x80 + offset) >> 9) —
     * sector index. */
    reinterpret_cast<FscryptDescriptorElement *>(block)->field0 =
        static_cast<int32_t>(
            (static_cast<uint64_t>(
                 *reinterpret_cast<const longlong *>(bytes + 0x80) + offset)
             >> 9));
    return vectorOut;                          /* Ghidra 346 */
}

/* ============================================================================
 * [VA: 0x1404927b0 | MOBILeditForensic.exe.c:763376 | FUN_1404927b0]
 * Reconstructed: qunlocking::makeDescriptorVectorV2_2KeyIndex
 *   (INFERRED — vector factory 1-phần tử: field0 = param_4;
 *   field4 = *(uint32*)(self + 0x60) — ứng với m_keyIndex@+0x60 theo layout
 *   V2_2 (CryptContext.h: m_keyIndex@+0x60 = param_3). Lớp↔VA UNKNOWN.)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (355-366).
 * ============================================================================ */
MsvcStdVectorBytes *makeDescriptorVectorV2_2KeyIndex(void *self,
                                                     MsvcStdVectorBytes *vectorOut,
                                                     undefined8 reserved,
                                                     uint32_t field0)
{
    const char *bytes = reinterpret_cast<const char *>(self);
    (void)reserved;   /* Ghidra param_3 — không dùng trong thân hàm */
    vectorOut->begin = nullptr;                /* Ghidra 355 */
    vectorOut->end = nullptr;                  /* Ghidra 356 */
    vectorOut->cap_end = nullptr;               /* Ghidra 357 */
    uint8_t *block = static_cast<uint8_t *>(FUN_140e361a4(0x10));  /* 358 */
    vectorOut->begin = block;                  /* Ghidra 359 */
    vectorOut->cap_end = block + 0x10;          /* Ghidra 360: puVar1 + 2 */
    /* Ghidra 361-362: *puVar1 = 0; puVar1[1] = 0 — zero 2 qword (16 B). */
    *reinterpret_cast<ulonglong *>(block) = 0;
    reinterpret_cast<ulonglong *>(block)[1] = 0;
    vectorOut->end = block + 0x10;             /* Ghidra 363 */
    FscryptDescriptorElement *element =
        reinterpret_cast<FscryptDescriptorElement *>(block);
    element->field0 = field0;                   /* Ghidra 364 */
    element->field4 =                           /* Ghidra 365 */
        *reinterpret_cast<const uint32_t *>(bytes + 0x60);
    return vectorOut;                          /* Ghidra 366 */
}

/* ============================================================================
 * [VA: 0x140492820 | MOBILeditForensic.exe.c:763397 | FUN_140492820]
 * Reconstructed: qunlocking::copyMasterKeyStringTo
 *   (EVIDENCE — copy 32 B word block m_masterKey@+0x08 → out qua
 *   FUN_140293c50 (CryptContext.h base layout +0x08). Ghidra render
 *   undefined8 * — semantics: MsvcStdString*. INFERRED: vft slot > 8
 *   (vft table chưa carve) hoặc non-virtual helper.)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (373-374).
 * ============================================================================ */
MsvcStdString *copyMasterKeyStringTo(void *self, MsvcStdString *out)
{
    FUN_140293c50(out, reinterpret_cast<const void *>(
        reinterpret_cast<const char *>(self) + 8));    /* 09 .c:373 */
    return out;                                       /* 09 .c:374 */
}

/* ============================================================================
 * [VA: 0x140492840 | MOBILeditForensic.exe.c:763406 | FUN_140492840]
 * Reconstructed: qunlocking::copyUfsSlotOrMasterKeyStringTo
 *   (EVIDENCE — Huawei: ufsSlot@+0xB0 khi size@+0xC0 ≠ 0, ngược lại
 *   masterKey@+0x08. Khớp structs.h §4 SHuaweiFscryptContextFields +
 *   CryptContext.h CCryptContextHuawei. Ghidra render undefined8 *.)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (383-388).
 * ============================================================================ */
MsvcStdString *copyUfsSlotOrMasterKeyStringTo(void *self, MsvcStdString *out)
{
    const char *bytes = reinterpret_cast<const char *>(self);
    const char *src = bytes + 8;                    /* masterKey — 09 .c:383 */
    /* Ghidra 384-386: size@+0xC0 ≠ 0 ⇒ dùng ufsSlot@+0xB0. */
    if (*reinterpret_cast<const longlong *>(bytes + 0xC0) != 0) {
        src = bytes + 0xB0;
    }
    FUN_140293c50(out, src);                         /* 09 .c:387 */
    return out;                                     /* 09 .c:388 */
}

/* ============================================================================
 * [VA: 0x140492870 | MOBILeditForensic.exe.c:763421 | FUN_140492870]
 * Reconstructed: qunlocking::copyExtraKeyV1xStringTo
 *   (INFERRED — copy 32 B từ +0x60: m_extraKey của nhóm V1x (V1_2 / V1_3 /
 *   V1SamsungExt4 / V1SamsungF2fs — CryptContext.h: m_extraKey@+0x60).
 *   INFERRED: vft slot > 8 hoặc non-virtual helper.)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (395-396).
 * ============================================================================ */
MsvcStdString *copyExtraKeyV1xStringTo(void *self, MsvcStdString *out)
{
    FUN_140293c50(out, reinterpret_cast<const void *>(
        reinterpret_cast<const char *>(self) + 0x60));  /* 09 .c:395 */
    return out;                                       /* 09 .c:396 */
}

/* ============================================================================
 * [VA: 0x140492890 | MOBILeditForensic.exe.c:763430 | FUN_140492890]
 * Reconstructed: qunlocking::copyExtraKeyV2_2StringTo
 *   (INFERRED — copy 32 B từ +0x70: m_extraKey của V2_2 (CryptContext.h:
 *   m_extraKey@+0x70). INFERRED: vft slot > 8 hoặc non-virtual helper.)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (403-404).
 * ============================================================================ */
MsvcStdString *copyExtraKeyV2_2StringTo(void *self, MsvcStdString *out)
{
    FUN_140293c50(out, reinterpret_cast<const void *>(
        reinterpret_cast<const char *>(self) + 0x70));  /* 09 .c:403 */
    return out;                                       /* 09 .c:404 */
}

/* ============================================================================
 * [VA: 0x1404928b0 | MOBILeditForensic.exe.c:763439 | FUN_1404928b0]
 * Reconstructed: qunlocking::getEncryptionModeByte0
 *   (INFERRED — trả byte@+0x39 (byte thứ 2 của payload word0@+0x38):
 *   ứng viên vft[1]/[2] encryption mode (CryptContext.h: so sánh 1 = XTS /
 *   4 = CTS / 0x7f mapped — call-site FUN_140492900). 3 getter raw
 *   byte-identical {8b0/8c0/8d0} — lớp↔VA UNKNOWN.)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (411).
 * ============================================================================ */
undefined1 getEncryptionModeByte0(longlong self)
{
    return *reinterpret_cast<const undefined1 *>(
        reinterpret_cast<const char *>(self) + 0x39);  /* 09 .c:411 */
}

/* ============================================================================
 * [VA: 0x1404928c0 | MOBILeditForensic.exe.c:763447 | FUN_1404928c0]
 * Reconstructed: qunlocking::getEncryptionModeByte1
 *   (INFERRED — giống getEncryptionModeByte0; 1 trong 3 getter raw
 *   byte-identical — lớp↔VA UNKNOWN)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (418).
 * ============================================================================ */
undefined1 getEncryptionModeByte1(longlong self)
{
    return *reinterpret_cast<const undefined1 *>(
        reinterpret_cast<const char *>(self) + 0x39);  /* 09 .c:418 */
}

/* ============================================================================
 * [VA: 0x1404928d0 | MOBILeditForensic.exe.c:763455 | FUN_1404928d0]
 * Reconstructed: qunlocking::getEncryptionModeByte2
 *   (INFERRED — giống getEncryptionModeByte0; 1 trong 3 getter raw
 *   byte-identical — lớp↔VA UNKNOWN)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (425).
 * ============================================================================ */
undefined1 getEncryptionModeByte2(longlong self)
{
    return *reinterpret_cast<const undefined1 *>(
        reinterpret_cast<const char *>(self) + 0x39);  /* 09 .c:425 */
}

/* ============================================================================
 * [VA: 0x1404928e0 | MOBILeditForensic.exe.c:763463 | FUN_1404928e0]
 * Reconstructed: qunlocking::getEncryptionModeByteMapped0
 *   (INFERRED — byte@+0x39, map 1 → 0x7f (Ghidra 435-437): ứng viên vft[1]
 *   content mode ("1 = AES-256-XTS, 0x7f = mapped" — CryptContext.h).
 *   2 getter mapped byte-identical {8e0/8f0} — lớp↔VA UNKNOWN.)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (432-438).
 * ============================================================================ */
char getEncryptionModeByteMapped0(longlong self)
{
    /* Ghidra 434: cVar1 = *(char *)(param_1 + 0x39). */
    char cVar1 = *reinterpret_cast<const char *>(
        reinterpret_cast<const char *>(self) + 0x39);
    /* Ghidra 435-437: mode 1 ⇒ 0x7f. */
    if (*reinterpret_cast<const char *>(
            reinterpret_cast<const char *>(self) + 0x39) == '\x01') {
        cVar1 = '\x7f';
    }
    return cVar1;                                    /* 09 .c:438 */
}

/* ============================================================================
 * [VA: 0x1404928f0 | MOBILeditForensic.exe.c:763477 | FUN_1404928f0]
 * Reconstructed: qunlocking::getEncryptionModeByteMapped1
 *   (INFERRED — giống getEncryptionModeByteMapped0; 1 trong 2 getter mapped
 *   byte-identical — lớp↔VA UNKNOWN)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (445-451).
 * ============================================================================ */
char getEncryptionModeByteMapped1(longlong self)
{
    /* Ghidra 447: cVar1 = *(char *)(param_1 + 0x39). */
    char cVar1 = *reinterpret_cast<const char *>(
        reinterpret_cast<const char *>(self) + 0x39);
    /* Ghidra 448-450: mode 1 ⇒ 0x7f. */
    if (*reinterpret_cast<const char *>(
            reinterpret_cast<const char *>(self) + 0x39) == '\x01') {
        cVar1 = '\x7f';
    }
    return cVar1;                                    /* 09 .c:451 */
}

/* ============================================================================
 * [VA: 0x140492900 | MOBILeditForensic.exe.c:763491 | FUN_140492900]
 * Reconstructed: qunlocking::createCryptContextsForRecords
 *   (EVIDENCE — prototype CryptContext.h:170-174 + gọi
 *   cryptContextCreateFromXattrType (FUN_140492de0 — REA banner bên dưới:
 *   "Factory for 8 Linux fscrypt xattr variants") tại 552)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (460-669):
 *   - 486-541: mode table theo context size — 0x1c ⇒ {0,1,2,3,4}
 *     (allocate(4,8,5,0); ghi local_58=0x100000000 / uStack_50=0x300000002 /
 *     CONCAT44(local_48._4_4_,4) + dword@+0x10; size@+4 = 5);
 *     0x20 ⇒ {3,4} (local_60=3 / uStack_5c=4); (size-0x28)&~4 == 0 ⇒ {5,6}
 *     (allocate(4,8,2,0) + CONCAT44); 0x6c ⇒ {7} (allocate(4,8,1,0));
 *     else ⇒ logger 0x149 (329) + QArrayData::sharedNull().
 *     Fold bảng int theo STYLE_GUIDE §5 (QList/vector-style table).
 *   - 544-551: gate (int)param_8 < tableSize*2; variant = table[(int)param_8/2]
 *     nếu (uint)((int)param_8/2) < tableSize, ngược lại 0.
 *   - 552-563: ctx = FUN_140492de0(variant, param_1, param_5, param_6,
 *     param_7); null ⇒ logger 0x174 (372) "Invalid size for crypt context: "
 *     << param_2 + release logger temp (fold RAII) → tail.
 *   - 565-575: vft[1] double-call (== 1 hoặc re-call == 0x7f — GIỮ 2 lời gọi);
 *     vft[2](ctx) == 4 ⇒ m_keySize@+0x34 = tableSize*2; m_outputBuffer@+0x28 =
 *     param_9 (plVar10[5]); m_sectorSize@+0x30 = (param_8 & 1) ? 0x200 : 0x1000.
 *   - 576-621: record loop stride 0x48 — temp MsvcStdString dựng trực tiếp
 *     {data=alloc(0x50), size=0x40, cap=0x4f} (slots local_58/uStack_50/
 *     local_48/local_40); copy 6 qword + 4 dword + byte@+0x40=0;
 *     vft[4](ctx, record, &temp, nameOut); free temp (cap>0xF idiom);
 *     plVar17 = ctx SET TRƯỚC break-check (617); hết vòng ⇒ vft[0](ctx,1) +
 *     plVar17 = plVar16 (0).
 *   - 627-652: mode mismatch ⇒ logger 0x181 (385) / 0x17a (378) + vft re-call
 *     value stream + release logger temp (fold) + vft[0](ctx,1).
 *   - 654-668: release QArrayData refcount (ref!=0: ref==-1 → return;
 *     LOCK/dec/UNLOCK; old!=1 → return) + QArrayData::deallocate(table,4,8)
 *     — fold RAII (bảng int stack không refcount).
 * ============================================================================ */
void *createCryptContextsForRecords(void *recordList, uint16_t contextSize,
                                    void **recordRange, void *nameOut,
                                    uint32_t field5, void *field6,
                                    QByteArray *salt, uint32_t recordCount,
                                    void *outputBuffer)
{
    /* Ghidra 486: uVar18 = (ulonglong)param_2. */
    const ulonglong contextSize64 = static_cast<ulonglong>(contextSize);
    /* Ghidra 487 + 543: plVar16 = 0; plVar17 = plVar16 — giá trị trả mặc định. */
    void *result = nullptr;
    /* Ghidra 488-541: mode table — fold QArrayData backing thành bảng int. */
    int modeTable[5];
    int *table = nullptr;
    int tableSize = 0;

    if (contextSize64 == 0x1c) {
        /* Ghidra 489-500: local_58 = 0x100000000 → element {0,1};
         * uStack_50 = 0x300000002 → element {2,3}; CONCAT44(local_48._4_4_, 4)
         * + dword@+0x10 → element 4. QArrayData::allocate(4,8,5,0) +
         * qBadAlloc nếu null; *(undefined4*)(pQVar9+4) = 5. */
        modeTable[0] = 0;
        modeTable[1] = 1;
        modeTable[2] = 2;
        modeTable[3] = 3;
        modeTable[4] = 4;
        table = modeTable;
        tableSize = 5;
    } else {
        int pairLo = 0;    /* Ghidra local_60 */
        int pairHi = 0;    /* Ghidra uStack_5c */
        if (contextSize64 == 0x20) {
            pairLo = 3;     /* Ghidra 504 */
            pairHi = 4;     /* Ghidra 505 */
        } else {
            if (((contextSize64 - 0x28) & 0xFFFFFFFFFFFFFFFBULL) != 0) {
                if (contextSize64 == 0x6c) {
                    /* Ghidra 510-515: allocate(4,8,1,0) + qBadAlloc;
                     * element 7; size@+4 = 1. */
                    modeTable[0] = 7;
                    table = modeTable;
                    tableSize = 1;
                } else {
                    /* Ghidra 518-528: logger pair + QTextStream
                     * "Unknown crypt context size: " << uVar18; release temp
                     * (CONCAT44(uStack_5c,local_60) — fold RAII);
                     * pQVar9 = QArrayData::sharedNull() — bảng rỗng. */
                    /* QMessageLogger — CryptContext.cpp:329 (QtMsgType 2 = qWarning) */
                    qWarning() << "Unknown crypt context size: " << contextSize64;
                    table = nullptr;
                    tableSize = 0;
                }
                goto tableReady;    /* Ghidra 530: LAB_140492acb */
            }
            pairLo = 5;     /* Ghidra 532 */
            pairHi = 6;     /* Ghidra 533 */
        }
        /* Ghidra 535-540: allocate(4,8,2,0) + qBadAlloc; ghi 2 int qua
         * CONCAT44(uStack_5c, local_60); size@+4 = 2. */
        modeTable[0] = pairLo;
        modeTable[1] = pairHi;
        table = modeTable;
        tableSize = 2;
    }

tableReady:    /* Ghidra LAB_140492acb (542) */
    /* Ghidra 544: gate (int)param_8 < (int)(tableSize * 2). */
    if (static_cast<int32_t>(recordCount) < tableSize * 2) {
        /* Ghidra 545-551: index = (int)param_8 / 2; variant = table[index]
         * nếu (uint)index < tableSize, ngược lại 0. */
        const int32_t index = static_cast<int32_t>(recordCount) / 2;
        uint32_t variant = 0;
        if (static_cast<uint32_t>(index) < static_cast<uint32_t>(tableSize)) {
            variant = static_cast<uint32_t>(table[index]);
        }
        /* Ghidra 552: plVar10 = FUN_140492de0(uVar14, param_1, param_5,
         * param_6, param_7). */
        void *ctx = cryptContextCreateFromXattrType(
            variant, recordList, field5, field6, salt);
        if (ctx == nullptr) {
            /* Ghidra 553-559: logger 0x174 "Invalid size for crypt context: "
             * << param_2. */
            /* QMessageLogger — CryptContext.cpp:372 (QtMsgType 2 = qWarning) */
            qWarning() << "Invalid size for crypt context: " << contextSize;
            /* Ghidra 560-562: plVar10 = CONCAT44(uStack_5c, local_60) (logger
             * temp); temp == 0 → goto LAB_140492b81; ngược lại release temp
             * tại 652 (**(code **)*temp)(temp,1) — fold RAII. */
            goto tableRelease;
        }
        /* Ghidra 565-566: vft[1] double-call — GIỮ NGUYÊN 2 lời gọi:
         * (**(code **)(*plVar10 + 8))(plVar10); nếu != 1 → re-call so 0x7f. */
        char cVar7 = reinterpret_cast<char (**)(void *)>(
            *reinterpret_cast<void **>(ctx))[1](ctx);
        if ((cVar7 == '\x01') ||
            (cVar7 = reinterpret_cast<char (**)(void *)>(
                 *reinterpret_cast<void **>(ctx))[1](ctx),
             cVar7 == '\x7f')) {
            /* Ghidra 567: cVar7 = vft[2](ctx) — getFilenameEncryptionMode. */
            cVar7 = reinterpret_cast<char (**)(void *)>(
                *reinterpret_cast<void **>(ctx))[2](ctx);
            if (cVar7 == '\x04') {
                /* Ghidra 569: m_keySize@+0x34 = tableSize * 2. */
                *reinterpret_cast<int32_t *>(
                    reinterpret_cast<char *>(ctx) + 0x34) = tableSize * 2;
                /* Ghidra 570: plVar10[5] = param_9 — m_outputBuffer@+0x28. */
                *reinterpret_cast<void **>(
                    reinterpret_cast<char *>(ctx) + 0x28) = outputBuffer;
                /* Ghidra 571-575: m_sectorSize@+0x30 = (param_8 & 1) ?
                 * 0x200 : 0x1000 (uVar14). */
                uint32_t sectorSize = 0x1000;
                if ((recordCount & 1) != 0) {
                    sectorSize = 0x200;
                }
                *reinterpret_cast<uint32_t *>(
                    reinterpret_cast<char *>(ctx) + 0x30) = sectorSize;
                /* Ghidra 576-577: lVar11 = *param_3 (begin); lVar2 = param_3[1]
                 * (end). */
                char *begin = *reinterpret_cast<char **>(recordRange);
                char *end = reinterpret_cast<char *>(recordRange[1]);
                if (begin != end) {
                    /* Ghidra 579: puVar12 = lVar11 + 8 — record data ptr. */
                    undefined8 *recordData =
                        reinterpret_cast<undefined8 *>(begin + 8);
                    /* Ghidra 582-588 + 607-616: temp MsvcStdString tại các
                     * slot local_58 (u.word0) / uStack_50 (u.word1) /
                     * local_48 (size) / local_40 (capacity) — &local_58 truyền
                     * cho vft[4]. */
                    MsvcStdString temp;
                    do {
                        /* Ghidra 581: pcVar3 = *(code **)(*plVar10 + 0x20)
                         * — vft[4] decryptRecord (re-load mỗi vòng). */
                        char (*pcVar3)(void *, void *, MsvcStdString *, void *) =
                            reinterpret_cast<char (**)(void *, void *,
                                                       MsvcStdString *,
                                                       void *)>(
                                *reinterpret_cast<void **>(ctx))[4];
                        /* Ghidra 582-585: zero {u.word0, u.word1, size, cap}. */
                        memset(&temp, 0, sizeof(temp));
                        /* Ghidra 586-588: data = alloc(0x50); size = 0x40;
                         * capacity = 0x4f — dựng trực tiếp. */
                        temp.u.heap_ptr =
                            reinterpret_cast<char *>(FUN_140e361a4(0x50));
                        temp.size = 0x40;
                        temp.capacity = 0x4f;
                        /* Ghidra 589-597: copy 6 qword record → temp data
                         * (uVar6 = word tạm — giữ rendering). */
                        undefined8 *dstQ =
                            reinterpret_cast<undefined8 *>(temp.u.heap_ptr);
                        undefined8 uVar6;
                        uVar6 = recordData[1];
                        dstQ[0] = recordData[0];
                        dstQ[1] = uVar6;
                        uVar6 = recordData[3];
                        dstQ[2] = recordData[2];
                        dstQ[3] = uVar6;
                        uVar6 = recordData[5];
                        dstQ[4] = recordData[4];
                        dstQ[5] = uVar6;
                        /* Ghidra 598-600: load 3 dword cuối qua biến tạm. */
                        uint32_t uVar14 = *reinterpret_cast<uint32_t *>(
                            reinterpret_cast<char *>(recordData) + 0x34);
                        uint32_t uVar4 =
                            *reinterpret_cast<uint32_t *>(recordData + 7);
                        uint32_t uVar5 = *reinterpret_cast<uint32_t *>(
                            reinterpret_cast<char *>(recordData) + 0x3c);
                        /* Ghidra 601: dword +0x30 — copy trực tiếp. */
                        *reinterpret_cast<uint32_t *>(
                            reinterpret_cast<char *>(dstQ) + 0x30) =
                            *reinterpret_cast<uint32_t *>(
                                reinterpret_cast<char *>(recordData) + 0x30);
                        /* Ghidra 602-604: dword +0x34/+0x38/+0x3C. */
                        *reinterpret_cast<uint32_t *>(
                            reinterpret_cast<char *>(dstQ) + 0x34) = uVar14;
                        *reinterpret_cast<uint32_t *>(dstQ + 7) = uVar4;
                        *reinterpret_cast<uint32_t *>(
                            reinterpret_cast<char *>(dstQ) + 0x3c) = uVar5;
                        /* Ghidra 605: byte@+0x40 = 0 (NUL — size = 0x40). */
                        reinterpret_cast<undefined1 *>(dstQ)[0x40] = 0;
                        /* Ghidra 606: cVar7 = (*pcVar3)(plVar10, lVar11,
                         * &local_58, param_4) — vft[4](ctx, record, &temp,
                         * nameOut). */
                        cVar7 = (*pcVar3)(ctx, begin, &temp, nameOut);
                        /* Ghidra 607-616: free temp — capacity > 0xF ⇒ idiom
                         * header word tại data-8 khi cap+1 > 0xFFF (sanity
                         * 0x1F → noreturn), ngược lại free thẳng data. */
                        freeMsvcStringHeapBlock(&temp);
                        /* Ghidra 617: plVar17 = ctx — SET TRƯỚC break-check. */
                        result = ctx;
                        /* Ghidra 618: cVar7 != 0 → LAB_140492b81 (return ctx). */
                        if (cVar7 != '\0') {
                            goto tableRelease;
                        }
                        /* Ghidra 619-621: stride 0x48; puVar12 += 9 qword. */
                        begin = begin + 0x48;
                        recordData = recordData + 9;
                    } while (begin != end);
                }
                /* Ghidra 623-624: hết vòng ⇒ vft[0](ctx,1) + plVar17 =
                 * plVar16 (0). */
                reinterpret_cast<void *(**)(void *, uint)>(
                    *reinterpret_cast<void **>(ctx))[0](ctx, 1);
                /* Ghidra 625: goto LAB_140492b81. */
                goto tableRelease;
            }
            /* Ghidra 627-634: logger 0x181 + vft[2](ctx) re-call (633). */
            byte bVar8 = static_cast<byte>(reinterpret_cast<char (**)(void *)>(
                *reinterpret_cast<void **>(ctx))[2](ctx));
            /* QMessageLogger — CryptContext.cpp:385 (QtMsgType 2 = qWarning) */
            qWarning() << "Unsupported encryption mode for filename: "
                      << static_cast<uint32_t>(bVar8);
        } else {
            /* Ghidra 637-644: logger 0x17a + vft[1](ctx) re-call (643). */
            byte bVar8 = static_cast<byte>(reinterpret_cast<char (**)(void *)>(
                *reinterpret_cast<void **>(ctx))[1](ctx));
            /* QMessageLogger — CryptContext.cpp:378 (QtMsgType 2 = qWarning) */
            qWarning() << "Unsupported encryption mode for content: "
                      << static_cast<uint32_t>(bVar8);
        }
        /* Ghidra 646-649: release logger temp (CONCAT44(uStack_5c,local_60);
         * if != 0 → (**(code **)*temp)(temp,1)) — fold RAII. */
        /* Ghidra 650-652: puVar12 = *plVar10; (**(code *)*puVar12)(plVar10,1)
         * — vft[0](ctx, 1). */
        reinterpret_cast<void *(**)(void *, uint)>(
            *reinterpret_cast<void **>(ctx))[0](ctx, 1);
        /* → 654: LAB_140492b81. */
    }

tableRelease:    /* Ghidra LAB_140492b81 (654) */
    /* Ghidra 655-667: release idiom — if (*(int*)pQVar9 != 0) { if (ref == -1)
     * return plVar17; LOCK(); iVar1 = ref; ref = ref - 1; UNLOCK(); if (iVar1
     * != 1) return plVar17; } QArrayData::deallocate(pQVar9, 4, 8).
     * Fold RAII (STYLE_GUIDE §5): bảng int stack không có refcount ⇒ vacuous. */
    return result;    /* plVar17 */
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CryptContext::createFromXattrType (VA: 0x140492de0)
 * Original Unit : CryptContext.cpp
 * Source Line   : MOBILeditForensic.exe.c:763709
 * REA Evidence  : ev_bfe6cdc39e79541f07302c1389282ee4286d4ee7ea2948962166bf519a05a767
 * Role          : Factory for 8 Linux fscrypt xattr variants (v1, Samsung Ext4/F2FS, v2 HKDF-SHA512, Huawei FBE2)
 * Reconstructed: cryptContextCreateFromXattrType — EVIDENCE: prototype
 *   CryptContext.h:176-180 + alias structs.h §7 (CryptContext_createFromXattrType
 *   = FUN_140492de0) + call-site FUN_140492900 09 .c:552. INFERRED: tên C++ +
 *   chữ ký (param_1 = variant; param_2 = record nguồn undefined8*; param_3 =
 *   keyIndex; param_4 = blockParam; param_5 = QByteArray* salt).
 * Ghidra thân hàm (683-919): switch(variant) — mọi case alloc sizeof theo
 *   biến thể {0x58, 0x80, 0x88, 0x88, 0x80, 0x60, 0x90, 0xD0}; alloc null →
 *   return 0 (case 5/6 return TRƯỚC-if 836/866; case 0-4/7 break → return 0
 *   chung 918). Init chung: m_masterKey@+0x08 SSO rỗng {u = {0,0}, size = 0,
 *   cap = 0xF, inline_buf[0] = 0} (692-696/712-716/738-742/765-769/792-796/
 *   818-822/840-844/870-874); m_outputBuffer@+0x28 = 0 (697/717/743/770/797/
 *   823/845/875); m_sectorSize@+0x30 = 0x1000 (698/718/744/771/798/824/846/
 *   876); vft = CCryptContextGenericBase::vftable TRƯỚC payload copy
 *   (699/719/745/772/799/825/847/877) → GHI ĐÈ vftable biến thể sau (705 V1 /
 *   725 V1_2 / 757 V1_3 / 785 SamsungExt4 / 811 SamsungF2fs / 833 V2 /
 *   855 V2_2 / 898 Huawei). Payload copy: case 0 = 3 qword +0x38/+0x40/+0x48
 *   + dword record@+0x18 → +0x50; case 1/4 = như case 0 + keyIndex@+0x58 =
 *   param_3 + extraKey rỗng @+0x60; case 2/3 = payload như case 1 nhưng
 *   keyIndex@+0x58 = 0 + blockParam@+0x80 = param_4; case 5/6 = 5 qword
 *   param_2[0..4] → +0x38..+0x58; case 7 = 13 qword param_2[0..0xC] →
 *   +0x38..+0x98 + dword record@+0x68 → +0xA0 + UFS-slot string rỗng @+0xB0.
 *   Case 6 thêm: keyIndex@+0x60 = param_3 (856) + QByteArray copy-ctor @+0x68
 *   từ param_5 (858). Default (907-916): logger 0x163 (355) "Unknown crypt
 *   context type" + return 0.
 * ======================================================================== */
void *cryptContextCreateFromXattrType(uint32_t variant, void *sourceRecord,
                                     uint32_t keyIndex, void *blockParam,
                                     QByteArray *salt)
{
    /* Ghidra 683-686: puVar3 (ctx) — kết quả; local_18[2] — logger temp slot
     * (chỉ dùng default 909-914); record = param_2 (record nguồn xattr). */
    undefined8 *ctx;                    /* puVar3 */
    undefined8 *local_18[2];            /* Ghidra local_18 */
    undefined8 *record =
        reinterpret_cast<undefined8 *>(sourceRecord);   /* param_2 */

    /* Ghidra 688: switch (param_1). */
    switch (variant) {
    case 0: {
        /* Ghidra 690: alloc 0x58 B — sizeof CCryptContextV1. */
        ctx = reinterpret_cast<undefined8 *>(FUN_140e361a4(0x58));
        if (ctx != nullptr) {           /* Ghidra 691 */
            char *b = reinterpret_cast<char *>(ctx);
            /* Ghidra 692-696: m_masterKey@+0x08 SSO rỗng — fold helper
             * initEmptyMsvcString. */
            initEmptyMsvcString(reinterpret_cast<MsvcStdString *>(b + 0x08));
            /* Ghidra 697: m_outputBuffer@+0x28 = 0. */
            *reinterpret_cast<void **>(b + 0x28) = nullptr;
            /* Ghidra 698: m_sectorSize@+0x30 = 0x1000. */
            *reinterpret_cast<uint32_t *>(b + 0x30) = 0x1000;
            /* Ghidra 699: vft = CCryptContextGenericBase::vftable (base
             * TRƯỚC payload copy). */
            *reinterpret_cast<const void **>(b) =
                CCryptContextGenericBase_vftable;
            /* Ghidra 700-704: payload copy — 3 qword + dword (uVar1 = word
             * tạm giữ rendering). */
            undefined8 uVar1 = record[1];                 /* 700 */
            ctx[7] = record[0];                             /* 701 */
            ctx[8] = uVar1;                                 /* 702 */
            ctx[9] = record[2];                             /* 703 */
            *reinterpret_cast<uint32_t *>(b + 0x50) =      /* 704 */
                *reinterpret_cast<uint32_t *>(
                    reinterpret_cast<char *>(record) + 0x18);
            /* Ghidra 705: GHI ĐÈ vft = CCryptContextV1::vftable. */
            *reinterpret_cast<const void **>(b) = CCryptContextV1_vftable;
            /* Ghidra 706: return puVar3. */
            return ctx;
        }
        break;                    /* Ghidra 708 → 918: return 0. */
    }
    case 1: {
        /* Ghidra 710: alloc 0x80 B — sizeof CCryptContextV1_2. */
        ctx = reinterpret_cast<undefined8 *>(FUN_140e361a4(0x80));
        if (ctx != nullptr) {           /* Ghidra 711 */
            char *b = reinterpret_cast<char *>(ctx);
            initEmptyMsvcString(reinterpret_cast<MsvcStdString *>(b + 0x08));
                                                  /* Ghidra 712-716 */
            *reinterpret_cast<void **>(b + 0x28) = nullptr;   /* 717 */
            *reinterpret_cast<uint32_t *>(b + 0x30) = 0x1000; /* 718 */
            *reinterpret_cast<const void **>(b) =
                CCryptContextGenericBase_vftable;             /* 719 */
            undefined8 uVar1 = record[1];                 /* 720 */
            ctx[7] = record[0];                             /* 721 */
            ctx[8] = uVar1;                                 /* 722 */
            ctx[9] = record[2];                             /* 723 */
            *reinterpret_cast<uint32_t *>(b + 0x50) =      /* 724 */
                *reinterpret_cast<uint32_t *>(
                    reinterpret_cast<char *>(record) + 0x18);
            /* Ghidra 725: GHI ĐÈ vft = CCryptContextV1_2::vftable. */
            *reinterpret_cast<const void **>(b) = CCryptContextV1_2_vftable;
            /* Ghidra 726: m_keyIndex@+0x58 = param_3. */
            *reinterpret_cast<uint32_t *>(b + 0x58) = keyIndex;
            /* Ghidra 727-731: extraKey@+0x60 SSO rỗng. */
            initEmptyMsvcString(reinterpret_cast<MsvcStdString *>(b + 0x60));
            /* Ghidra 732: return puVar3. */
            return ctx;
        }
        break;                    /* Ghidra 734 → 918: return 0. */
    }
    case 2: {
        /* Ghidra 736: alloc 0x88 B — sizeof CCryptContextV1_3. */
        ctx = reinterpret_cast<undefined8 *>(FUN_140e361a4(0x88));
        if (ctx != nullptr) {           /* Ghidra 737 */
            char *b = reinterpret_cast<char *>(ctx);
            initEmptyMsvcString(reinterpret_cast<MsvcStdString *>(b + 0x08));
                                                  /* Ghidra 738-742 */
            *reinterpret_cast<void **>(b + 0x28) = nullptr;   /* 743 */
            *reinterpret_cast<uint32_t *>(b + 0x30) = 0x1000; /* 744 */
            *reinterpret_cast<const void **>(b) =
                CCryptContextGenericBase_vftable;             /* 745 */
            undefined8 uVar1 = record[1];                 /* 746 */
            ctx[7] = record[0];                             /* 747 */
            ctx[8] = uVar1;                                 /* 748 */
            ctx[9] = record[2];                             /* 749 */
            *reinterpret_cast<uint32_t *>(b + 0x50) =      /* 750 */
                *reinterpret_cast<uint32_t *>(
                    reinterpret_cast<char *>(record) + 0x18);
            /* Ghidra 751: m_keyIndex@+0x58 = 0 (khác case 1/4 = param_3). */
            *reinterpret_cast<uint32_t *>(b + 0x58) = 0;
            /* Ghidra 752-756: extraKey@+0x60 SSO rỗng. */
            initEmptyMsvcString(reinterpret_cast<MsvcStdString *>(b + 0x60));
            /* Ghidra 757: GHI ĐÈ vft = CCryptContextV1_3::vftable. */
            *reinterpret_cast<const void **>(b) = CCryptContextV1_3_vftable;
            /* Ghidra 758: m_blockParam@+0x80 = param_4. */
            *reinterpret_cast<void **>(b + 0x80) = blockParam;
            /* Ghidra 759: return puVar3. */
            return ctx;
        }
        break;                    /* Ghidra 761 → 918: return 0. */
    }
    case 3: {
        /* Ghidra 763: alloc 0x88 B — sizeof CCryptContextV1SamsungExt4. */
        ctx = reinterpret_cast<undefined8 *>(FUN_140e361a4(0x88));
        if (ctx != nullptr) {           /* Ghidra 764 */
            char *b = reinterpret_cast<char *>(ctx);
            initEmptyMsvcString(reinterpret_cast<MsvcStdString *>(b + 0x08));
                                                  /* Ghidra 765-769 */
            *reinterpret_cast<void **>(b + 0x28) = nullptr;   /* 770 */
            *reinterpret_cast<uint32_t *>(b + 0x30) = 0x1000; /* 771 */
            *reinterpret_cast<const void **>(b) =
                CCryptContextGenericBase_vftable;             /* 772 */
            undefined8 uVar1 = record[1];                 /* 773 */
            ctx[7] = record[0];                             /* 774 */
            ctx[8] = uVar1;                                 /* 775 */
            ctx[9] = record[2];                             /* 776 */
            *reinterpret_cast<uint32_t *>(b + 0x50) =      /* 777 */
                *reinterpret_cast<uint32_t *>(
                    reinterpret_cast<char *>(record) + 0x18);
            /* Ghidra 778: m_keyIndex@+0x58 = 0 (như case 2). */
            *reinterpret_cast<uint32_t *>(b + 0x58) = 0;
            /* Ghidra 779-783: extraKey@+0x60 SSO rỗng. */
            initEmptyMsvcString(reinterpret_cast<MsvcStdString *>(b + 0x60));
            /* Ghidra 784: m_blockParam@+0x80 = param_4. */
            *reinterpret_cast<void **>(b + 0x80) = blockParam;
            /* Ghidra 785: GHI ĐÈ vft = CCryptContextV1SamsungExt4::vftable
             * (SAU blockParam — khác thứ tự case 2). */
            *reinterpret_cast<const void **>(b) =
                CCryptContextV1SamsungExt4_vftable;
            /* Ghidra 786: return puVar3. */
            return ctx;
        }
        break;                    /* Ghidra 788 → 918: return 0. */
    }
    case 4: {
        /* Ghidra 790: alloc 0x80 B — sizeof CCryptContextV1SamsungF2fs. */
        ctx = reinterpret_cast<undefined8 *>(FUN_140e361a4(0x80));
        if (ctx != nullptr) {           /* Ghidra 791 */
            char *b = reinterpret_cast<char *>(ctx);
            initEmptyMsvcString(reinterpret_cast<MsvcStdString *>(b + 0x08));
                                                  /* Ghidra 792-796 */
            *reinterpret_cast<void **>(b + 0x28) = nullptr;   /* 797 */
            *reinterpret_cast<uint32_t *>(b + 0x30) = 0x1000; /* 798 */
            *reinterpret_cast<const void **>(b) =
                CCryptContextGenericBase_vftable;             /* 799 */
            undefined8 uVar1 = record[1];                 /* 800 */
            ctx[7] = record[0];                             /* 801 */
            ctx[8] = uVar1;                                 /* 802 */
            ctx[9] = record[2];                             /* 803 */
            *reinterpret_cast<uint32_t *>(b + 0x50) =      /* 804 */
                *reinterpret_cast<uint32_t *>(
                    reinterpret_cast<char *>(record) + 0x18);
            /* Ghidra 805: m_keyIndex@+0x58 = param_3 (như case 1). */
            *reinterpret_cast<uint32_t *>(b + 0x58) = keyIndex;
            /* Ghidra 806-810: extraKey@+0x60 SSO rỗng. */
            initEmptyMsvcString(reinterpret_cast<MsvcStdString *>(b + 0x60));
            /* Ghidra 811: GHI ĐÈ vft = CCryptContextV1SamsungF2fs::vftable. */
            *reinterpret_cast<const void **>(b) =
                CCryptContextV1SamsungF2fs_vftable;
            /* Ghidra 812: return puVar3. */
            return ctx;
        }
        break;                    /* Ghidra 814 → 918: return 0. */
    }
    case 5: {
        /* Ghidra 816: alloc 0x60 B — sizeof CCryptContextV2. */
        ctx = reinterpret_cast<undefined8 *>(FUN_140e361a4(0x60));
        if (ctx != nullptr) {           /* Ghidra 817 */
            char *b = reinterpret_cast<char *>(ctx);
            initEmptyMsvcString(reinterpret_cast<MsvcStdString *>(b + 0x08));
                                                  /* Ghidra 818-822 */
            *reinterpret_cast<void **>(b + 0x28) = nullptr;   /* 823 */
            *reinterpret_cast<uint32_t *>(b + 0x30) = 0x1000; /* 824 */
            *reinterpret_cast<const void **>(b) =
                CCryptContextGenericBase_vftable;             /* 825 */
            /* Ghidra 826-832: payload copy 5 qword param_2[0..4] →
             * +0x38..+0x58 (uVar1 = word tạm giữ rendering). */
            undefined8 uVar1 = record[1];                 /* 826 */
            ctx[7] = record[0];                             /* 827 */
            ctx[8] = uVar1;                                 /* 828 */
            uVar1 = record[3];                              /* 829 */
            ctx[9] = record[2];                             /* 830 */
            ctx[10] = uVar1;                                /* 831 */
            ctx[0xb] = record[4];                           /* 832 */
            /* Ghidra 833: GHI ĐÈ vft = CCryptContextV2::vftable. */
            *reinterpret_cast<const void **>(b) = CCryptContextV2_vftable;
            /* Ghidra 834: return puVar3. */
            return ctx;
        }
        return nullptr;             /* Ghidra 836: alloc null → 0 (KHÔNG break). */
    }
    case 6: {
        /* Ghidra 838: alloc 0x90 B — sizeof CCryptContextV2_2. */
        ctx = reinterpret_cast<undefined8 *>(FUN_140e361a4(0x90));
        if (ctx != nullptr) {           /* Ghidra 839 */
            char *b = reinterpret_cast<char *>(ctx);
            initEmptyMsvcString(reinterpret_cast<MsvcStdString *>(b + 0x08));
                                                  /* Ghidra 840-844 */
            *reinterpret_cast<void **>(b + 0x28) = nullptr;   /* 845 */
            *reinterpret_cast<uint32_t *>(b + 0x30) = 0x1000; /* 846 */
            *reinterpret_cast<const void **>(b) =
                CCryptContextGenericBase_vftable;             /* 847 */
            /* Ghidra 848-854: payload copy 5 qword (như case 5). */
            undefined8 uVar1 = record[1];                 /* 848 */
            ctx[7] = record[0];                             /* 849 */
            ctx[8] = uVar1;                                 /* 850 */
            uVar1 = record[3];                              /* 851 */
            ctx[9] = record[2];                             /* 852 */
            ctx[10] = uVar1;                                /* 853 */
            ctx[0xb] = record[4];                           /* 854 */
            /* Ghidra 855: GHI ĐÈ vft = CCryptContextV2_2::vftable. */
            *reinterpret_cast<const void **>(b) = CCryptContextV2_2_vftable;
            /* Ghidra 856: m_keyIndex@+0x60 = param_3. */
            *reinterpret_cast<uint32_t *>(b + 0x60) = keyIndex;
            /* Ghidra 857: local_18[0] = puVar3 — stack slot logger temp;
             * DEAD STORE trong nhánh này (local_18 chỉ dùng default
             * 909-914) — giữ nguyên rendering. */
            local_18[0] = ctx;
            /* Ghidra 858: m_salt@+0x68 = QByteArray copy-ctor từ param_5. */
            QByteArray::QByteArray(reinterpret_cast<QByteArray *>(b + 0x68),
                                   salt);
            /* Ghidra 859-863: extraKey@+0x70 SSO rỗng (u@+0x70, size@+0x80,
             * cap@+0x88 = 0xF). */
            initEmptyMsvcString(reinterpret_cast<MsvcStdString *>(b + 0x70));
            /* Ghidra 864: return puVar3. */
            return ctx;
        }
        return nullptr;             /* Ghidra 866: alloc null → 0 (KHÔNG break). */
    }
    case 7: {
        /* Ghidra 868: alloc 0xD0 B — sizeof CCryptContextHuawei. */
        ctx = reinterpret_cast<undefined8 *>(FUN_140e361a4(0xD0));
        if (ctx != nullptr) {           /* Ghidra 869 */
            char *b = reinterpret_cast<char *>(ctx);
            initEmptyMsvcString(reinterpret_cast<MsvcStdString *>(b + 0x08));
                                                  /* Ghidra 870-874 */
            *reinterpret_cast<void **>(b + 0x28) = nullptr;   /* 875 */
            *reinterpret_cast<uint32_t *>(b + 0x30) = 0x1000; /* 876 */
            *reinterpret_cast<const void **>(b) =
                CCryptContextGenericBase_vftable;             /* 877 */
            /* Ghidra 878-897: payload copy 13 qword param_2[0..0xC] →
             * +0x38..+0x98 + dword record@+0x68 → +0xA0 (uVar1 = word tạm
             * giữ rendering). */
            undefined8 uVar1 = record[1];                 /* 878 */
            ctx[7] = record[0];                             /* 879 */
            ctx[8] = uVar1;                                 /* 880 */
            uVar1 = record[3];                              /* 881 */
            ctx[9] = record[2];                             /* 882 */
            ctx[10] = uVar1;                                /* 883 */
            uVar1 = record[5];                              /* 884 */
            ctx[0xb] = record[4];                            /* 885 */
            ctx[0xc] = uVar1;                                /* 886 */
            uVar1 = record[7];                              /* 887 */
            ctx[0xd] = record[6];                            /* 888 */
            ctx[0xe] = uVar1;                                /* 889 */
            uVar1 = record[9];                              /* 890 */
            ctx[0xf] = record[8];                            /* 891 */
            ctx[0x10] = uVar1;                               /* 892 */
            uVar1 = record[0xb];                             /* 893 */
            ctx[0x11] = record[10];                          /* 894 */
            ctx[0x12] = uVar1;                               /* 895 */
            ctx[0x13] = record[0xc];                           /* 896 */
            *reinterpret_cast<uint32_t *>(b + 0xA0) =      /* 897 */
                *reinterpret_cast<uint32_t *>(
                    reinterpret_cast<char *>(record) + 0x68);
            /* Ghidra 898: GHI ĐÈ vft = CCryptContextHuawei::vftable. */
            *reinterpret_cast<const void **>(b) = CCryptContextHuawei_vftable;
            /* Ghidra 899-903: UFS-slot string @+0xB0 SSO rỗng (u@+0xB0,
             * size@+0xC0, cap@+0xC8 = 0xF) —CryptContext.h m_ufsSlot. */
            initEmptyMsvcString(reinterpret_cast<MsvcStdString *>(b + 0xB0));
            /* Ghidra 904: return puVar3. */
            return ctx;
        }
        break;                    /* Ghidra 906 → 918: return 0. */
    }
    default: {
        /* Ghidra 908-912: logger pair — FUN_1400e1f80() + FUN_140565240
         * (QtMsgType 2) + QTextStream "Unknown crypt context type". */
        /* QMessageLogger — CryptContext.cpp:355 (QtMsgType 2 = qWarning) */
        qWarning() << "Unknown crypt context type";
        /* Ghidra 913-915: release logger temp (local_18[0] != 0 →
         * (**(code **)*temp)(temp,1)) — fold RAII vào qWarning. */
        /* Ghidra 916: return 0. */
        return nullptr;
    }
    }
    /* Ghidra 918: return 0 — alloc null của case 0-4/7 (break). */
    return nullptr;
}

/* ============================================================================
 * [VA: 0x140493330 | MOBILeditForensic.exe.c:763954 | FUN_140493330]
 * Reconstructed: qunlocking::decryptContentXts
 *   (INFERRED — tên từ logger "Content xts private decryption failed"
 *   (0x1dc = 476) / "Content xts decryption failed" (0x1cd = 477) /
 *   "Unsupported encryption mode for content: " (0x1e8 = 488) + vft[6]
 *   getContentNonce + vft[7] getSectorKey + accumulator m_outputBuffer
 *   @param_1[5] (+0x28, CryptContext.h base layout). INFERRED: chữ ký —
 *   param_1 = self; param_2 = src; param_3 = tổng độ dài; param_4 = offset
 *   base; param_5 = sector index (× 8 tại 951); param_6 = out buffer.)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (926-1092):
 *   - 946-947: local_res10 = param_2; nhánh theo (int)param_1[6]
 *     (m_sectorSize@+0x30).
 *   - 0x200 branch (947-1020): vft[6](self, &nonce) TRƯỚC vòng (948);
 *     gate param_3 != 0 (950); local_res8 = param_5 * 8 (951); loop
 *     stride 0x200: vft[7](self, &sectorKey, uVar6 + param_4,
 *     ((iVar9>>31 & 0x1ff) + iVar9) >> 9 + local_res8) (954-956 — artifact
 *     sign giữ verbatim); uVar8 = min(param_3 − uVar6, 0x200) (957-960);
 *     nonce data ptr (961-964 — SSO inline / cap > 0xF heap_ptr ≡
 *     CONCAT71(uStack_5f, local_60)); FUN_1405db060 mode 2 (965-966);
 *     fail ⇒ logger 0x1dc + free sectorKey + uVar6 = 0 + goto
 *     LAB_14049370b (967-987); success ⇒ free sectorKey + advance
 *     (988-1001); hết vòng ⇒ QByteArray::clear + append(param_6,
 *     (int)param_3) vào m_outputBuffer (1003-1006) + uVar6 = 1 (1007).
 *   - Tail nonce (LAB_14049370b, 1008-1019): nonce SSO (cap < 0x10) ⇒
 *     return; ngược lại idiom header (cap+1 > 0xFFF ⇒ *(data−8) + sanity
 *     0x1F) → fall through 1090 free(pvVar7) + return.
 *   - 0x1000 branch (1021-1089): sectorSize ∉ {0x200, 0x1000} ⇒ logger
 *     0x1e8 + vft[1] re-call (1029) + return stream-noise & ~0xFF (1035);
 *     ngược lại one-shot: vft[7] (1037) + vft[6] (1038) + nonce ptr
 *     (1039-1042) + FUN_1405db060 mode 2 (1043-1044); success ⇒ QByteArray
 *     clear+append + uVar6 = 1 (1045-1051); fail ⇒ logger 0x1cd +
 *     uVar6 = 0 (1052-1063); free nonce (1064-1074) + reset nonce
 *     SSO-empty (1075-1077) + free sectorKey idiom (1078-1088) → tail.
 * Slot map: nonce = MsvcStdString thật (local_60/uStack_5f = u, local_50 =
 *   size, local_48 = capacity — idiom cap < 0x10 / cap+1 > 0xFFF canonical);
 *   sectorKey = vùng 24-byte local_78[2] + local_68 — INFERRED {begin, end,
 *   cap_end} (vector-like: free idiom dùng (local_68 − local_78[0]) > 0xfff
 *   ≡ large-block check, precedent AndroidDecrypt.cpp:3290-3300).
 * ============================================================================ */
ulonglong decryptContentXts(longlong *param_1, void *param_2, ulonglong param_3,
                            longlong param_4, int param_5, char *param_6)
{
    /* Ghidra 926-944: local vars. pvVar1/pvVar7 = free-idiom temps;
     * lVar3/puVar4/pQVar5 = logger temps (fold qWarning — không khai báo);
     * bVar2 = vft[1] re-call value; uVar6/uVar8/iVar9/puVar10 = loop;
     * local_res8 = param_5*8 (CŨNG là logger temp slot &local_res8 —
     * CONCAT44(uStackX_c, local_res8) clobber chỉ occur failure path ⇒
     * loop exit); local_res10 = param_2; local_78/local_68 = sectorKey;
     * nonce = MsvcStdString (≡ local_60/uStack_5f/local_50/local_48;
     * &nonce ≡ &local_60; nonce.u.heap_ptr ≡ CONCAT71(uStack_5f,
     * local_60); nonce.size ≡ local_50; nonce.capacity ≡ local_48). */
    void *pvVar1;
    byte bVar2;
    ulonglong uVar6;
    void *pvVar7;
    ulonglong uVar8;
    int iVar9;
    undefined1 *puVar10;
    int local_res8;
    void *local_res10;
    struct { void *local_78[2]; longlong local_68; } sectorKeySlot = {};
    auto &local_78 = sectorKeySlot.local_78;
    auto &local_68 = sectorKeySlot.local_68;
    MsvcStdString nonce;

    local_res10 = param_2;                          /* Ghidra 946 */
    /* Ghidra 947: (int)param_1[6] == 0x200 — m_sectorSize@+0x30. */
    if ((static_cast<int32_t>(param_1[6])) == 0x200) {
        /* Ghidra 948: vft[6](self, &nonce) — content nonce (TRƯỚC loop). */
        reinterpret_cast<void *(**)(void *, MsvcStdString *)>(
            *reinterpret_cast<void **>(param_1))[6](param_1, &nonce);
        iVar9 = 0;                                   /* Ghidra 949 */
        /* Ghidra 950: gate param_3 != 0. */
        if (param_3 != 0) {
            local_res8 = param_5 * 8;                /* Ghidra 951 */
            uVar6 = 0;                               /* Ghidra 952 */
            do {
                /* Ghidra 954-956: vft[7](self, &sectorKey, offset =
                 * uVar6 + param_4, sectorIdx = ((iVar9 >> 31 & 0x1ff) +
                 * iVar9) >> 9 + local_res8 — artifact sign giữ verbatim. */
                reinterpret_cast<void *(**)(void *, void *, ulonglong,
                                            int)>(
                    *reinterpret_cast<void **>(param_1))[7](
                        param_1, local_78, uVar6 + param_4,
                        ((static_cast<int32_t>((iVar9 >> 0x1f & 0x1ffU) +
                                                iVar9)) >> 9) +
                            local_res8);
                /* Ghidra 957-960: uVar8 = min(param_3 − uVar6, 0x200). */
                uVar8 = param_3 - uVar6;
                if (0x200 < uVar8) {
                    uVar8 = 0x200;
                }
                /* Ghidra 961-964: nonce data ptr — SSO ⇒ inline (&nonce);
                 * cap > 0xF ⇒ heap_ptr. */
                puVar10 = reinterpret_cast<undefined1 *>(&nonce);
                if (0xf < nonce.capacity) {
                    puVar10 =
                        reinterpret_cast<undefined1 *>(nonce.u.heap_ptr);
                }
                /* Ghidra 965-966: FUN_1405db060 mode 2 — (src + uVar6,
                 * uVar8, nonce, nonce.size, out + uVar6, uVar8,
                 * sectorKey data@local_78[0], 0). */
                uVar6 = FUN_1405db060(
                    2, reinterpret_cast<void *>(
                           reinterpret_cast<longlong>(local_res10) + uVar6),
                    uVar8, puVar10, nonce.size,
                    reinterpret_cast<void *>(param_6 + uVar6), uVar8,
                    local_78[0], 0);
                /* Ghidra 967: fail — số byte ghi ≠ uVar8. */
                if (uVar8 != uVar6) {
                    /* Ghidra 968-976: logger 0x1dc (476) + release temp
                     * (CONCAT44(uStackX_c, local_res8) — fold RAII). */
                    /* QMessageLogger — CryptContext.cpp:476
                     * (QtMsgType 2 = qWarning) */
                    qWarning() << "Content xts private decryption failed";
                    /* Ghidra 977-984: free sectorKey — gate begin != 0;
                     * (cap_end − begin) > 0xfff ⇒ idiom header *(begin−8) +
                     * sanity gap ≤ 0x1F (982: goto LAB_1404936da → noreturn
                     * 993-995 — fold inline). */
                    if (local_78[0] != nullptr) {
                        pvVar7 = local_78[0];
                        if ((0xfff < static_cast<ulonglong>(
                                 local_68 - (longlong)local_78[0])) &&
                            (pvVar7 = *reinterpret_cast<void **>(
                                 reinterpret_cast<char *>(local_78[0]) - 8),
                             0x1f < static_cast<ulonglong>(
                                 reinterpret_cast<longlong>(local_78[0]) +
                                 (-8 - (longlong)pvVar7)))) {
                            // WARNING: Subroutine does not return
                            _invalid_parameter_noinfo_noreturn();
                        }
                        thunk_FUN_140e3676c(pvVar7);
                    }
                    uVar6 = 0;                       /* Ghidra 985 */
                    goto lab_14049370b;              /* Ghidra 986 */
                }
                /* Ghidra 988-998: success — free sectorKey (idiom như
                 * 977-984; noreturn inline tại 993-995). */
                if (local_78[0] != nullptr) {
                    pvVar7 = local_78[0];
                    if ((0xfff < static_cast<ulonglong>(
                             local_68 - (longlong)local_78[0])) &&
                        (pvVar7 = *reinterpret_cast<void **>(
                             reinterpret_cast<char *>(local_78[0]) - 8),
                         0x1f < static_cast<ulonglong>(
                             reinterpret_cast<longlong>(local_78[0]) +
                             (-8 - (longlong)pvVar7)))) {
                        // WARNING: Subroutine does not return
                        _invalid_parameter_noinfo_noreturn();
                    }
                    thunk_FUN_140e3676c(pvVar7);
                }
                /* Ghidra 999-1001: advance — iVar9 += 0x200;
                 * uVar6 = (ulonglong)iVar9; continue while uVar6 < param_3. */
                iVar9 = iVar9 + 0x200;
                uVar6 = static_cast<ulonglong>(iVar9);
            } while (uVar6 < param_3);
        }
        /* Ghidra 1003-1006: accumulator m_outputBuffer@param_1[5] (+0x28)
         * — clear + append(param_6, (int)param_3). */
        if (param_1[5] != 0) {
            QByteArray::clear(reinterpret_cast<QByteArray *>(param_1[5]));
            QByteArray::append(reinterpret_cast<QByteArray *>(param_1[5]),
                               reinterpret_cast<const char *>(param_6),
                               static_cast<int32_t>(param_3));
        }
        uVar6 = 1;                                  /* Ghidra 1007 */

    lab_14049370b:    /* Ghidra LAB_14049370b (1008) */
        /* Ghidra 1009-1011: nonce SSO (capacity < 0x10) ⇒ return,
         * không free. */
        if (nonce.capacity < 0x10) {
            return uVar6;
        }
        /* Ghidra 1012-1013: pvVar1 = pvVar7 = nonce.u.heap_ptr
         * (CONCAT71(uStack_5f, local_60) = 8 byte đầu của u). */
        pvVar1 = reinterpret_cast<void *>(nonce.u.heap_ptr);
        pvVar7 = pvVar1;
        /* Ghidra 1014-1018: idiom header — capacity+1 > 0xFFF ⇒
         * *(data−8) + sanity gap ≤ 0x1F (không ⇒ noreturn). */
        if ((0xfff < nonce.capacity + 1) &&
            (pvVar7 = *reinterpret_cast<void **>(
                 reinterpret_cast<char *>(pvVar1) - 8),
             0x1f < static_cast<ulonglong>(
                 reinterpret_cast<longlong>(pvVar1) +
                 (-8 - (longlong)pvVar7)))) {
            // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
        }
        /* → fall through 1090: free(pvVar7) + return uVar6. */
    } else {
        /* Ghidra 1022: (int)param_1[6] != 0x1000 — sectorSize ∉
         * {0x200, 0x1000}. */
        if ((static_cast<int32_t>(param_1[6])) != 0x1000) {
            /* Ghidra 1023-1034: logger 0x1e8 (488) + vft[1](self) re-call
             * (1029 — bVar2) + release temp (fold RAII). */
            bVar2 = static_cast<byte>(
                reinterpret_cast<char (**)(void *)>(
                    *reinterpret_cast<void **>(param_1))[1](param_1));
            /* QMessageLogger — CryptContext.cpp:488
             * (QtMsgType 2 = qWarning) */
            qWarning() << "Unsupported encryption mode for content: "
                      << static_cast<uint32_t>(bVar2);
            /* Ghidra 1035: return (ulonglong)pQVar5 & 0xffffffffffffff00 —
             * pQVar5 = release temp (void → 0) ⇒ 0 (precedent
             * AndroidDecryptFuchsiaTee.cpp:1816). */
            return 0;
        }
        /* Ghidra 1037: vft[7](self, &sectorKey, param_4, param_5) —
         * sector key one-shot. */
        reinterpret_cast<void *(**)(void *, void *, longlong, int)>(
            *reinterpret_cast<void **>(param_1))[7](param_1, local_78,
                                                    param_4, param_5);
        /* Ghidra 1038: vft[6](self, &nonce) — content nonce. */
        reinterpret_cast<void *(**)(void *, MsvcStdString *)>(
            *reinterpret_cast<void **>(param_1))[6](param_1, &nonce);
        /* Ghidra 1039-1042: nonce data ptr (idiom như 961-964). */
        puVar10 = reinterpret_cast<undefined1 *>(&nonce);
        if (0xf < nonce.capacity) {
            puVar10 = reinterpret_cast<undefined1 *>(nonce.u.heap_ptr);
        }
        /* Ghidra 1043-1044: FUN_1405db060 mode 2 one-shot. */
        uVar6 = FUN_1405db060(2, param_2, param_3, puVar10, nonce.size,
                              param_6, param_3, local_78[0], 0);
        /* Ghidra 1045-1051: success ⇒ QByteArray clear+append + uVar6 = 1. */
        if (param_3 == uVar6) {
            if (param_1[5] != 0) {
                QByteArray::clear(
                    reinterpret_cast<QByteArray *>(param_1[5]));
                QByteArray::append(
                    reinterpret_cast<QByteArray *>(param_1[5]),
                    reinterpret_cast<const char *>(param_6),
                    static_cast<int32_t>(param_3));
            }
            uVar6 = 1;
        } else {
            /* Ghidra 1052-1062: logger 0x1cd (477) + release temp
             * (fold RAII) + uVar6 = 0. */
            /* QMessageLogger — CryptContext.cpp:477
             * (QtMsgType 2 = qWarning) */
            qWarning() << "Content xts decryption failed";
            uVar6 = 0;
        }
        /* Ghidra 1064-1074: free nonce — cap > 0xF ⇒ idiom header. */
        if (0xf < nonce.capacity) {
            pvVar1 = reinterpret_cast<void *>(nonce.u.heap_ptr);
            pvVar7 = pvVar1;
            if ((0xfff < nonce.capacity + 1) &&
                (pvVar7 = *reinterpret_cast<void **>(
                     reinterpret_cast<char *>(pvVar1) - 8),
                 0x1f < static_cast<ulonglong>(
                     reinterpret_cast<longlong>(pvVar1) +
                     (-8 - (longlong)pvVar7)))) {
                // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(pvVar7);
        }
        /* Ghidra 1075-1077: reset nonce về SSO-empty sau free
         * (local_50 = 0; local_48 = 0xf; local_60 = 0). */
        nonce.size = 0;
        nonce.capacity = 0xF;
        nonce.u.inline_buf[0] = 0;
        /* Ghidra 1078-1079: sectorKey begin null ⇒ return. */
        if (local_78[0] == nullptr) {
            return uVar6;
        }
        /* Ghidra 1081-1088: free sectorKey — idiom header (biến thể re-load
         * local_78[0] trong gap expression — giữ verbatim). */
        pvVar7 = local_78[0];
        if ((0xfff < static_cast<ulonglong>(
                 local_68 - (longlong)local_78[0])) &&
            (pvVar7 = *reinterpret_cast<void **>(
                 reinterpret_cast<char *>(local_78[0]) - 8),
             0x1f < static_cast<ulonglong>(
                 reinterpret_cast<longlong>(local_78[0]) +
                 (-8 - (longlong)*reinterpret_cast<void **>(
                      reinterpret_cast<char *>(local_78[0]) - 8))))) {
            // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
        }
    }
    /* Ghidra 1090-1091: shared tail — free(pvVar7) + return uVar6. */
    thunk_FUN_140e3676c(pvVar7);
    return uVar6;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CCryptContext::decryptFilenameCts (VA: 0x140493770)
 * Original Unit : CryptContext.cpp
 * Source Line   : MOBILeditForensic.exe.c:764128
 * REA Evidence  : ev_04ee3c0c6d0399d45c851d45e1c322a5dc4660854decb45783dcc42cc91fc072
 * Role          : Decrypts Ext4/F2FS encrypted filenames using AES-256-CBC-CTS (Ciphertext Stealing mode 4)
 * Reconstructed: decryptFilenameCts — EVIDENCE: alias structs.h §7
 *   (CCryptContext_decryptFilenameCts = FUN_140493770) + vft slot map
 *   CryptContext.h ([2] getFilenameEncryptionMode == 4 = FSCRYPT_MODE_AES_256_CTS
 *   structs.h; [8] getFilenameCtsNonce) + gate vft[2] == '\x04' (1117).
 *   INFERRED: chữ ký — param_1 = self; param_2 = src; param_3 = len;
 *   param_4 = out buffer.
 * Ghidra thân hàm (1104-1165):
 *   - 1116-1117: cVar1 = vft[2](self) (Ghidra render () — arg noise; vft[2]
 *     (self) khớp 1157); == 4 ⇒ CTS.
 *   - 1118: vft[8](self, &nonce) — filename CTS nonce (local_28[2] +
 *     local_18 = vùng 24-byte {begin, end, cap_end}-like — INFERRED vector
 *     rendering, free idiom cap_end − begin).
 *   - 1119-1122: m_masterKey data ptr — plVar8 = param_1 + 1 (+0x08 = u);
 *     cap@+0x20 (param_1[4]) > 0xF ⇒ heap ptr (*plVar8), ngược lại inline.
 *   - 1123-1124: FUN_1405db060 mode 5 — (src, len, key = masterKey data,
 *     0x20, out = param_4, len, nonce data@local_28[0], 0). Lưu ý: Role
 *     banner ghi "mode 4" (numbering AES-256-CBC-CTS); call-site dùng
 *     mode 5 của FUN_1405db060 — giữ verbatim.
 *   - 1125-1138: success ⇒ uVar3 = 1; fail ⇒ logger 0x1bc (444) "Filename
 *     cts decryption failed" + release temp (fold) + uVar3 = 0.
 *   - 1139-1148: free nonce — gate begin != 0; (local_18 − begin) > 0xfff
 *     ⇒ idiom header *(begin−8) + sanity gap ≤ 0x1F (noreturn).
 *   - 1150-1162: else ⇒ logger 0x1c2 (450) "Unsupported encryption mode for
 *     filename: " << (uint)vft[2](self) re-call (1157) + release (fold) +
 *     uVar3 = stream-noise & ~0xFF ⇒ 0.
 * ======================================================================== */
ulonglong decryptFilenameCts(longlong *param_1, void *param_2, ulonglong param_3,
                             undefined8 *param_4)
{
    /* Ghidra 1104-1114: cVar1/bVar2/uVar3/pvVar7 + slots logger
     * (lVar4/puVar5/pQVar6/local_res8 — fold qWarning, không khai báo);
     * local_28[2] = nonce u slots; local_18 = nonce cap_end-like slot. */
    char cVar1;
    byte bVar2;
    ulonglong uVar3;
    void *pvVar7;
    struct { void *local_28[2]; longlong local_18; } nonceVecSlot = {};
    auto &local_28 = nonceVecSlot.local_28;
    auto &local_18 = nonceVecSlot.local_18;

    /* Ghidra 1116: cVar1 = vft[2](self) — getFilenameEncryptionMode
     * (Ghidra render (): arg noise; vft[2](self) — khớp 1157). */
    cVar1 = reinterpret_cast<char (**)(void *)>(
        *reinterpret_cast<void **>(param_1))[2](param_1);
    /* Ghidra 1117: cVar1 == '\x04' — FSCRYPT_MODE_AES_256_CTS (structs.h). */
    if (cVar1 == '\x04') {
        /* Ghidra 1118: vft[8](self, &nonce) — filename CTS nonce. */
        reinterpret_cast<void *(**)(void *, void *)>(
            *reinterpret_cast<void **>(param_1))[8](param_1, local_28);
        /* Ghidra 1119-1122: m_masterKey data ptr — plVar8 = &u (+0x08);
         * cap@+0x20 > 0xF ⇒ heap ptr, ngược lại inline. */
        longlong *plVar8 = param_1 + 1;
        if (0xf < static_cast<ulonglong>(param_1[4])) {
            plVar8 = reinterpret_cast<longlong *>(*plVar8);
        }
        /* Ghidra 1123-1124: FUN_1405db060 mode 5 — (src, len, masterKey
         * data, 0x20, out = param_4, len, nonce data@local_28[0], 0). */
        uVar3 = FUN_1405db060(5, param_2, param_3, plVar8, 0x20, param_4,
                             param_3, local_28[0], 0);
        /* Ghidra 1125-1127: success ⇒ uVar3 = 1. */
        if (param_3 == uVar3) {
            uVar3 = 1;
        } else {
            /* Ghidra 1128-1137: logger 0x1bc (444) + release temp
             * (fold RAII) + uVar3 = 0. */
            /* QMessageLogger — CryptContext.cpp:444
             * (QtMsgType 2 = qWarning) */
            qWarning() << "Filename cts decryption failed";
            uVar3 = 0;
        }
        /* Ghidra 1139-1148: free nonce — gate begin != 0;
         * (local_18 − begin) > 0xfff ⇒ idiom header *(begin−8) + sanity
         * gap ≤ 0x1F (noreturn). */
        if (local_28[0] != nullptr) {
            pvVar7 = local_28[0];
            if ((0xfff < static_cast<ulonglong>(
                     local_18 - (longlong)local_28[0])) &&
                (pvVar7 = *reinterpret_cast<void **>(
                     reinterpret_cast<char *>(local_28[0]) - 8),
                 0x1f < static_cast<ulonglong>(
                     reinterpret_cast<longlong>(local_28[0]) +
                     (-8 - (longlong)pvVar7)))) {
                // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(pvVar7);
        }
    } else {
        /* Ghidra 1150-1161: logger 0x1c2 (450) + vft[2](self) re-call
         * (1157 — bVar2) + release temp (fold RAII). */
        bVar2 = static_cast<byte>(
            reinterpret_cast<char (**)(void *)>(
                *reinterpret_cast<void **>(param_1))[2](param_1));
        /* QMessageLogger — CryptContext.cpp:450
         * (QtMsgType 2 = qWarning) */
        qWarning() << "Unsupported encryption mode for filename: "
                  << static_cast<uint32_t>(bVar2);
        /* Ghidra 1162: uVar3 = (ulonglong)pQVar6 & 0xffffffffffffff00 —
         * pQVar6 = release temp (void → 0) ⇒ 0 (precedent
         * AndroidDecryptFuchsiaTee.cpp:1816). */
        uVar3 = 0;
    }
    /* Ghidra 1164: return uVar3. */
    return uVar3;
}

/* ============================================================================
 * [VA: 0x140493920 | MOBILeditForensic.exe.c:764196 | FUN_140493920]
 * Reconstructed: qunlocking::tryDeriveInodeKey
 *   (INFERRED — tên từ logger "Inode key derivation failed" (0x19e = 414) +
 *   vft[3] getInodeKeyRecord (1178) so word 0 với param_2 (1179-1180) +
 *   vft[5] deriveKey(self, param_3, param_4) (1181). INFERRED: chữ ký —
 *   param_2 = record so sánh (longlong*); param_3/param_4 = args deriveKey.)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (1171-1195):
 *   - 1178: plVar1 = vft[3](self) (Ghidra render (): arg noise).
 *   - 1179-1180: pQVar5 = *plVar1 (word 0 record — QTextStream* cast
 *     noise); == *param_2 (word 0 record tham số) ⇒ derive.
 *   - 1181-1184: uVar2 = vft[5](self, param_3, param_4); (char)uVar2 != 0
 *     ⇒ return CONCAT71((int7)((ulonglong)uVar2 >> 8), 1) = (uVar2 & ~0xFF)
 *     | 1 — low byte = 1 (true), upper = noise (precedent PhysicalCracker
 *     .cpp:2345 — INFERRED: predicate bool qua low byte).
 *   - 1185-1192: logger 0x19e (414) + release temp (fold RAII → pQVar5 = 0).
 *   - 1194: return (ulonglong)pQVar5 & 0xffffffffffffff00 — record word 0
 *     (path không match) hoặc 0 (release noise).
 * ============================================================================ */
ulonglong tryDeriveInodeKey(longlong *param_1, longlong *param_2,
                            undefined8 param_3, undefined8 param_4)
{
    longlong *plVar1;
    undefined8 uVar2;
    QTextStream *pQVar5;

    /* Ghidra 1178: plVar1 = vft[3](self) — getInodeKeyRecord. */
    plVar1 = reinterpret_cast<longlong *(**)(void *)>(
        *reinterpret_cast<void **>(param_1))[3](param_1);
    /* Ghidra 1179-1180: pQVar5 = *plVar1 (word 0 inode-key record —
     * QTextStream* cast noise); so với *param_2 (word 0 record tham số). */
    pQVar5 = reinterpret_cast<QTextStream *>(*plVar1);
    if (pQVar5 == reinterpret_cast<QTextStream *>(*param_2)) {
        /* Ghidra 1181: uVar2 = vft[5](self, param_3, param_4) — deriveKey. */
        uVar2 = reinterpret_cast<ulonglong (**)(void *, undefined8,
                                                undefined8)>(
            *reinterpret_cast<void **>(param_1))[5](param_1, param_3,
                                                    param_4);
        /* Ghidra 1182-1183: (char)uVar2 != '\0' ⇒ return CONCAT71((int7)
         * ((ulonglong)uVar2 >> 8), 1) = (uVar2 & ~0xFF) | 1 — low byte = 1
         * (true); upper 7 byte = noise (precedent PhysicalCracker.cpp:2345). */
        if (static_cast<char>(uVar2) != '\0') {
            return (uVar2 & 0xFFFFFFFFFFFFFF00ULL) | 0x1;
        }
        /* Ghidra 1185-1192: logger 0x19e (414) + release temp
         * (fold RAII → pQVar5 = 0). */
        /* QMessageLogger — CryptContext.cpp:414 (QtMsgType 2 = qWarning) */
        qWarning() << "Inode key derivation failed";
        pQVar5 = nullptr;    /* Ghidra 1190-1192: release temp (void → 0) */
    }
    /* Ghidra 1194: return (ulonglong)pQVar5 & 0xffffffffffffff00 — record
     * word 0 (không match) hoặc 0 (release noise). */
    return reinterpret_cast<ulonglong>(pQVar5) & 0xFFFFFFFFFFFFFF00ULL;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CCryptContextHuawei::unwrapAndSelectUfsSlot (VA: 0x1404939d0)
 * Original Unit : CryptContext.cpp
 * Source Line   : MOBILeditForensic.exe.c:764227
 * REA Evidence  : ev_56270a89315b005ebcb134da92cb32e5e01905ab3772f16d2adc651c77129145
 * Role          : Huawei FBE2 AES-256-GCM inode key unwrapper + BKDR (* 0x83) polynomial hash selector into 30-slot (0x780 B) UFS table
 * Reconstructed: unwrapAndSelectUfsSlot — banner verbatim 1197-1203.
 *   EVIDENCE: structs.h §4 SHuaweiFscryptContextFields (wrapped_inode_key
 *   [64]@+0x44, gcm_auth_tag[16]@+0x84, gcm_iv[12]@+0x94, ufs_slot_hash@
 *   +0xA8) + HUAWEI_UFS_KEY_TABLE_BYTES 0x780 + base layout CryptContext.h
 *   (m_masterKey@+0x08, keyLen@+0x18, cap@+0x20, ufsSlot string@+0xB0).
 *   INFERRED: chữ ký — param_1 = this (longlong = byte address; struct
 *   Huawei 0xD0 B); param_2 = xattr payload (byte cuối = UFS slot index khi
 *   table ≠ 0x780); param_3 = UFS key table (0x780 B = 30 slot × 0x40 B).
 * Ghidra thân hàm (1204-1555):
 *   - 1254-1275: alloc block 0x60 B (local_88) → string F {data = block,
 *     size = 0x50, cap = 0x5F}; copy 80 byte this+0x44..+0x94 = 10 qword
 *     (Ghidra 1267 `param_1 + 100` = 0x64 decimal — giữ verbatim) =
 *     wrapped_inode_key[64] + gcm_auth_tag[16] + NUL byte 80.
 *   - 1276-1280: string E = FUN_1400ff800(block+64, 0x10) = gcm_auth_tag.
 *   - 1281-1284: string B = gcm_iv[12] (qword@this+0x94 + dword@this+0x9c →
 *     inline buffer; size = 0xC, cap = 0xF SSO).
 *   - 1285-1297: string D = FUN_1400ff800(data F, min(0x40, F.size)) =
 *     wrapped_inode_key[64].
 *   - 1298-1311: string C = FUN_1400ff800(data param_2, min(0x20,
 *     param_2.size)) — INFERRED: AAD material.
 *   - 1312-1331: arg slots (SSO select cap > 0xF): lVar4 = E.size,
 *     puVar3 = D.size, ppppuVar6 = E.data, ppppuVar13 = B.data,
 *     local_68 = B.size, local_58 = C.data, local_60 = C.size,
 *     local_50 = D.data.
 *   - 1332-1349: string A (output) — init SSO rỗng {0,0,0xF,0} + local_res8 =
 *     0xF (scratch); resize theo D.size: == 0 ⇒ rỗng; 0xF < D.size ⇒
 *     FUN_14030e3d0 fill '\0' (Ghidra 1342 &DAT_0000000f = artifact constant
 *     0xF); else memset inline + NUL.
 *   - 1350-1356: FUN_1405db0c0(0, D.data, D.size, C.data, C.size, A.data,
 *     A.size, B.data, B.size, E.data, E.size, 0, 0) — GCM unwrap; return =
 *     size mới (INFERRED — precedent TeegrisTee.cpp:632-640).
 *   - 1357-1380: grow A tới size mới (headroom ⇒ FUN_14030e3d0, reservedNoise
 *     = (byte)local_res8; else memset extension + NUL; ≤ ⇒ size + NUL).
 *   - 1381-1392: FUN_14030e920 copy-assign A → m_masterKey@+0x08 + free heap
 *     A (header idiom *(data−8) + sanity 0x1F).
 *   - 1393-1401: keyLen@+0x18 == 0 ⇒ fail; table rỗng (param_3.size == 0)
 *     ⇒ success không copy.
 *   - 1402-1415: BKDR h = h*0x83 + data[i] (i < keyLen; data = m_masterKey
 *     SSO select cap@+0x20) → ufs_slot_hash@+0xA8 (int).
 *   - 1416-1447: table.size == 0x780 ⇒ offset = (h % 30) * 0x40 (signed
 *     remainder render h + (h/0x1E)*(−0x1E)); guard 0x780 < offset ⇒
 *     FUN_140313790 throw; A = copy 64 B slot; copy-assign → ufsSlot@+0xB0;
 *     free A; success.
 *   - 1448-1487: table ≠ 0x780 ⇒ key-index: idx = byte cuối param_2;
 *     size ≤ idx*0x40 ⇒ logger 0x10c (268) "Invalid key index: " + fail;
 *     else copy min(0x40, size − idx*0x40) tại data + idx*0x40 → ufsSlot
 *     @+0xB0; free A; success. joined_r0x000140493f32 = free-A tail chung
 *     2 nhánh (goto 1485).
 *   - 1491-1554: free + reset C, D, B, E, F (SSO reset {0, 0xF, data &=
 *     ~0xFF}; F = free-only) → return bool (0/1).
 * ======================================================================== */
undefined8 unwrapAndSelectUfsSlot(longlong param_1, undefined8 *param_2,
                                  undefined8 *param_3)
{
    /* Ghidra 1207-1252: local vars (verbatim; `QTextStream *this` fold vào
     * qWarning tại 1458-1459 — precedent logger 355 unit này). */
    undefined8 ***pppuVar1;
    int iVar2;
    undefined8 *puVar3;
    longlong lVar4;
    undefined8 ****ppppuVar5;
    undefined8 ****ppppuVar6;
    ulonglong uVar7;
    void *_Dst;
    longlong *plVar8;
    undefined8 uVar9;
    __uint64 _Var10;
    ulonglong uVar11;
    size_t sVar12;
    undefined8 ****ppppuVar13;
    undefined4 local_res8;
    undefined4 uStackX_c;
    struct { undefined8 ***local_128; undefined8 uStack_120; undefined8 *local_118; ulonglong uStack_110; } slotA = {};
    auto &local_128 = slotA.local_128; auto &uStack_120 = slotA.uStack_120;
    auto &local_118 = slotA.local_118; auto &uStack_110 = slotA.uStack_110;
    struct { undefined8 ***local_108; ulonglong uStack_100; ulonglong local_f8; ulonglong local_f0; } slotB = {};
    auto &local_108 = slotB.local_108; auto &uStack_100 = slotB.uStack_100;
    auto &local_f8  = slotB.local_f8;  auto &local_f0   = slotB.local_f0;
    struct { undefined8 ***local_e8; undefined8 uStack_e0; undefined8 *local_d8; ulonglong local_d0; } slotC = {};
    auto &local_e8  = slotC.local_e8;  auto &uStack_e0  = slotC.uStack_e0;
    auto &local_d8  = slotC.local_d8;  auto &local_d0   = slotC.local_d0;
    struct { undefined8 ***local_c8; undefined8 uStack_c0; undefined8 *local_b8; ulonglong local_b0; } slotD = {};
    auto &local_c8  = slotD.local_c8;  auto &uStack_c0  = slotD.uStack_c0;
    auto &local_b8  = slotD.local_b8;  auto &local_b0   = slotD.local_b0;
    struct { undefined8 ***local_a8; undefined8 uStack_a0; longlong local_98; ulonglong local_90; } slotE = {};
    auto &local_a8  = slotE.local_a8;  auto &uStack_a0  = slotE.uStack_a0;
    auto &local_98  = slotE.local_98;  auto &local_90   = slotE.local_90;
    struct { undefined8 ***local_88; undefined8 uStack_80; ulonglong local_78; ulonglong local_70; } slotF = {};
    auto &local_88  = slotF.local_88;  auto &uStack_80  = slotF.uStack_80;
    auto &local_78  = slotF.local_78;  auto &local_70   = slotF.local_70;
    ulonglong local_68;        /* arg slot: B.size */
    undefined8 *local_60;      /* arg slot: C.size */
    undefined8 ***local_58;    /* arg slot: C.data */
    undefined8 ***local_50;    /* arg slot: D.data */
    ulonglong *local_48;       /* &param_2.size */

    local_res8 = 0;                                 /* Ghidra 1254 */
    local_88 = (undefined8 ***)0x0;                 /* Ghidra 1255 */
    uStack_80 = 0;                                 /* Ghidra 1256 */
    /* Ghidra 1257: alloc block 0x60 B — buffer string F (cap 0x5F + 1 NUL). */
    local_88 = reinterpret_cast<undefined8 ***>(FUN_140e361a4(0x60));
    local_78 = 0x50;                               /* Ghidra 1258: F.size */
    local_70 = 0x5f;                               /* Ghidra 1259: F.cap */
    /* Ghidra 1260-1274: copy 80 byte this+0x44..+0x94 → block[0..80) =
     * wrapped_inode_key[64]@+0x44 + gcm_auth_tag[16]@+0x84. */
    pppuVar1 = *(undefined8 ****)(param_1 + 0x4c);
    *local_88 = (undefined8 **)*(undefined8 ****)(param_1 + 0x44);
    local_88[1] = (undefined8 **)pppuVar1;
    pppuVar1 = *(undefined8 ****)(param_1 + 0x5c);
    local_88[2] = (undefined8 **)*(undefined8 ****)(param_1 + 0x54);
    local_88[3] = (undefined8 **)pppuVar1;
    pppuVar1 = *(undefined8 ****)(param_1 + 0x6c);
    local_88[4] = (undefined8 **)*(undefined8 ****)(param_1 + 100);  /* 100 = 0x64 */
    local_88[5] = (undefined8 **)pppuVar1;
    pppuVar1 = *(undefined8 ****)(param_1 + 0x7c);
    local_88[6] = (undefined8 **)*(undefined8 ****)(param_1 + 0x74);
    local_88[7] = (undefined8 **)pppuVar1;
    pppuVar1 = *(undefined8 ****)(param_1 + 0x8c);
    local_88[8] = (undefined8 **)*(undefined8 ****)(param_1 + 0x84);
    local_88[9] = (undefined8 **)pppuVar1;
    *(undefined1 *)(local_88 + 10) = 0;            /* Ghidra 1275: NUL@80 */
    /* Ghidra 1276-1279: string E init SSO rỗng. */
    local_a8 = (undefined8 ***)0x0;
    uStack_a0 = 0;
    local_98 = 0;
    local_90 = 0;
    /* Ghidra 1280: E = FUN_1400ff800(block+64, 0x10) — 16 byte cuối block
     * = gcm_auth_tag[16]@+0x84. */
    FUN_1400ff800(reinterpret_cast<MsvcStdString *>(&local_a8),
                  local_88 + 8, 0x10);
    local_f8 = 0xc;                                /* Ghidra 1281: B.size */
    local_f0 = 0xf;                                /* Ghidra 1282: B.cap */
    /* Ghidra 1283-1284: B inline buffer = gcm_iv[12] (2 store: qword@+0x94
     * + dword@+0x9c). */
    local_108 = *reinterpret_cast<undefined8 ****>(param_1 + 0x94);
    uStack_100 = (ulonglong)*(uint *)(param_1 + 0x9c);
    /* Ghidra 1285-1288: string D init. */
    local_c8 = (undefined8 ***)0x0;
    uStack_c0 = 0;
    local_b8 = (undefined8 *)0x0;
    local_b0 = 0;
    /* Ghidra 1289-1292: sVar12 = min(0x40, F.size). */
    sVar12 = 0x40;
    if (local_78 < 0x40) {
        sVar12 = local_78;
    }
    /* Ghidra 1293-1296: F data ptr — SSO select. */
    ppppuVar6 = &local_88;
    if (0xf < local_70) {
        ppppuVar6 = (undefined8 ****)local_88;
    }
    /* Ghidra 1297: D = FUN_1400ff800(F.data, sVar12) — 64 byte đầu =
     * wrapped_inode_key[64]. */
    FUN_1400ff800(reinterpret_cast<MsvcStdString *>(&local_c8), ppppuVar6,
                  sVar12);
    /* Ghidra 1298-1301: string C init. */
    local_e8 = (undefined8 ***)0x0;
    uStack_e0 = 0;
    local_d8 = (undefined8 *)0x0;
    local_d0 = 0;
    /* Ghidra 1302: local_48 = &param_2[2] — size slot của param_2. */
    local_48 = reinterpret_cast<ulonglong *>(param_2 + 2);
    /* Ghidra 1303-1306: sVar12 = min(0x20, param_2.size). */
    sVar12 = 0x20;
    if (*local_48 < 0x20) {
        sVar12 = *local_48;
    }
    /* Ghidra 1307-1310: param_2 data ptr — SSO select. */
    puVar3 = param_2;
    if (0xf < (ulonglong)param_2[3]) {
        puVar3 = (undefined8 *)*param_2;
    }
    /* Ghidra 1311: C = FUN_1400ff800(param_2.data, sVar12) — ≤ 32 byte đầu
     * param_2 (INFERRED: AAD material). */
    FUN_1400ff800(reinterpret_cast<MsvcStdString *>(&local_e8), puVar3, sVar12);
    /* Ghidra 1312-1331: chuẩn bị arg slots cho FUN_1405db0c0 — SSO select
     * cap > 0xF từng string (E/B/C/D). */
    lVar4 = local_98;                             /* Ghidra 1312: E.size */
    puVar3 = local_b8;                            /* Ghidra 1313: D.size */
    ppppuVar6 = &local_a8;                        /* Ghidra 1314: E.data */
    if (0xf < local_90) {
        ppppuVar6 = (undefined8 ****)local_a8;
    }
    ppppuVar13 = &local_108;                      /* Ghidra 1318: B.data */
    if (0xf < local_f0) {
        ppppuVar13 = (undefined8 ****)local_108;
    }
    local_68 = local_f8;                          /* Ghidra 1322: B.size */
    local_58 = reinterpret_cast<undefined8 ***>(&local_e8);
                                                 /* Ghidra 1323: C.data */
    if (0xf < local_d0) {
        local_58 = local_e8;
    }
    local_60 = local_d8;                          /* Ghidra 1327: C.size */
    local_50 = reinterpret_cast<undefined8 ***>(&local_c8);
                                                 /* Ghidra 1328: D.data */
    if (0xf < local_b0) {
        local_50 = local_c8;
    }
    /* Ghidra 1332-1336: string A (output) init SSO rỗng {0, 0, 0xF, 0} +
     * local_res8 = 0xF (scratch — reservedNoise tại 1360). */
    uStack_120 = 0;
    local_118 = (undefined8 *)0x0;
    uStack_110 = 0xf;
    local_128 = (undefined8 ***)0x0;
    local_res8 = 0xf;
    /* Ghidra 1337-1349: resize A theo D.size (local_b8). */
    if (local_b8 == (undefined8 *)0x0) {
        local_118 = local_b8;                     /* Ghidra 1338 */
        /* Ghidra 1339: WARNING: Ignoring partial resolution of indirect */
        *reinterpret_cast<undefined1 *>(&local_128) = 0;
        /* Ghidra 1340: local_128._0_1_ = 0 */
    } else if (0xf < reinterpret_cast<ulonglong>(local_b8)) {
        /* Ghidra 1342: &DAT_0000000f < local_b8 — artifact constant 0xF
         * render as data address. 1343: A = resize(D.size, '\0'). */
        FUN_14030e3d0(reinterpret_cast<MsvcStdString *>(&local_128),
                      reinterpret_cast<uint64_t>(local_b8), 0xf,
                      reinterpret_cast<uint64_t>(local_b8), '\0');
    } else {
        /* Ghidra 1345-1349: D.size ≤ 0xF ⇒ memset inline + NUL. */
        local_118 = local_b8;                     /* Ghidra 1346 */
        memset(&local_128, 0,
               reinterpret_cast<size_t>(local_b8));  /* Ghidra 1347 */
        *(undefined1 *)((longlong)&local_128 +
                        (longlong)puVar3) = 0;    /* Ghidra 1348 */
    }
    /* Ghidra 1350-1353: A data ptr — SSO select. */
    ppppuVar5 = &local_128;
    if (0xf < uStack_110) {
        ppppuVar5 = (undefined8 ****)local_128;
    }
    /* Ghidra 1354-1356: FUN_1405db0c0(0, D.data, D.size, C.data, C.size,
     * A.data, A.size, B.data, B.size, E.data, E.size, 0, 0) — GCM unwrap;
     * Ghidra ép (longlong) d5/d6 + size qua integer — cast giữ value.
     * Return = size mới của A (INFERRED — precedent TeegrisTee.cpp:632-640
     * "kết quả trả về dùng làm độ dài"). */
    puVar3 = FUN_1405db0c0(0, local_50, reinterpret_cast<uint64_t>(puVar3),
                           local_58, reinterpret_cast<uint64_t>(local_60),
                           ppppuVar5,
                           reinterpret_cast<uint64_t>(local_118),
                           reinterpret_cast<const void *>(ppppuVar13),
                           local_68,
                           reinterpret_cast<const void *>(ppppuVar6), lVar4,
                           0, 0);
    /* Ghidra 1357-1380: grow A tới size mới (puVar3). */
    if (local_118 < puVar3) {
        /* Ghidra 1358: extension = size_mới − size_cũ. */
        uVar11 = (longlong)puVar3 - (longlong)local_118;
        if (uStack_110 - (longlong)local_118 < uVar11) {
            /* Ghidra 1359-1361: headroom không đủ ⇒ FUN_14030e3d0 grow
             * (reservedNoise = (byte)local_res8 = 0xF — register noise). */
            FUN_14030e3d0(reinterpret_cast<MsvcStdString *>(&local_128), uVar11,
                         (ulonglong)(byte)local_res8, uVar11, '\0');
        } else {
            /* Ghidra 1362-1371: headroom đủ ⇒ memset extension + NUL. */
            ppppuVar6 = &local_128;
            if (0xf < uStack_110) {
                ppppuVar6 = (undefined8 ****)local_128;
            }
            _Dst = (void *)((longlong)ppppuVar6 + (longlong)local_118);
            local_118 = puVar3;
            memset(_Dst, 0, uVar11);
            *(undefined1 *)(uVar11 + (longlong)_Dst) = 0;
        }
    } else {
        /* Ghidra 1373-1380: size mới ≤ cũ ⇒ set size + NUL. */
        ppppuVar6 = &local_128;
        if (0xf < uStack_110) {
            ppppuVar6 = (undefined8 ****)local_128;
        }
        local_118 = puVar3;
        *(undefined1 *)((longlong)ppppuVar6 + (longlong)puVar3) = 0;
    }
    /* Ghidra 1381-1382: copy-assign A → m_masterKey@+0x08 — inode key đã
     * unwrap. */
    plVar8 = reinterpret_cast<longlong *>(param_1 + 8);
    FUN_14030e920(reinterpret_cast<MsvcStdString *>(plVar8),
                  reinterpret_cast<const MsvcStdString *>(&local_128));
    /* Ghidra 1383-1392: free heap A — idiom header *(data−8) + sanity 0x1F. */
    if (0xf < uStack_110) {
        ppppuVar6 = (undefined8 ****)local_128;
        if ((0xfff < uStack_110 + 1) &&
            (ppppuVar6 = (undefined8 ****)local_128[-1],
             0x1f < (ulonglong)((longlong)local_128 +
                               (-8 - (longlong)ppppuVar6)))) {
            // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(ppppuVar6);
    }
    /* Ghidra 1393: keyLen@+0x18 == 0 ⇒ fail. */
    if (*(longlong *)(param_1 + 0x18) == 0) {
    lab_140493f47:    /* Ghidra LAB_140493f47 (1394) */
        uVar9 = 0;                               /* Ghidra 1395 */
        goto lab_140493f49;                      /* Ghidra 1396 */
    }
    /* Ghidra 1398: table rỗng (param_3.size == 0) ⇒ success, không copy. */
    if (param_3[2] == 0) {
    lab_140493f41:    /* Ghidra LAB_140493f41 (1399) */
        uVar9 = 1;                             /* Ghidra 1400 */
    } else {
        /* Ghidra 1403-1405: m_masterKey data ptr — SSO select (cap@+0x20). */
        if (0xf < *(ulonglong *)(param_1 + 0x20)) {
            plVar8 = reinterpret_cast<longlong *>(*plVar8);
        }
        /* Ghidra 1406-1408: uVar7 = i = 0; uVar11 = h = 0; iVar2 = keyLen. */
        uVar7 = 0;
        iVar2 = (int)*(longlong *)(param_1 + 0x18);
        uVar11 = uVar7;
        /* Ghidra 1409-1414: BKDR loop — h = h*0x83 + data[i] (32-bit wrap;
         * structs.h §4 ufs_slot_hash). */
        if (0 < iVar2) {
            do {
                uVar11 = (ulonglong)((int)uVar11 * 0x83 +
                                    (uint)*(byte *)((longlong)plVar8 + uVar7));
                uVar7 = uVar7 + 1;
            } while ((longlong)uVar7 < (longlong)iVar2);
        }
        /* Ghidra 1415: ufs_slot_hash@+0xA8 = (int)h. */
        *(int *)(param_1 + 0xa8) = (int)uVar11;
        /* Ghidra 1416: uVar7 = table.size. */
        uVar7 = param_3[2];
        /* Ghidra 1417: table == 0x780 (30 slot × 0x40 —
         * HUAWEI_UFS_KEY_TABLE_BYTES structs.h) ⇒ BKDR hash select. */
        if (uVar7 == 0x780) {
            /* Ghidra 1418: offset = (h % 30) * 0x40 — signed remainder
             * render h + (h/0x1E)*(−0x1E); cast int/uint verbatim. */
            uVar11 = (ulonglong)(uint)(((int)uVar11 +
                                        (int)(uVar11 / 0x1e) * -0x1e) *
                                       0x40);
            /* Ghidra 1419-1422: A reset {0, 0, 0, 0} (cap = 0 — khác SSO
             * canonical 0xF; giữ verbatim). */
            local_128 = (undefined8 ***)0x0;
            uStack_120 = 0;
            local_118 = (undefined8 *)0x0;
            uStack_110 = 0;
            /* Ghidra 1423-1426: guard offset > table size ⇒ throw. */
            if (0x780 < uVar11) {
                // WARNING: Subroutine does not return
                FUN_140313790();
            }
            /* Ghidra 1427-1430: sVar12 = min(0x40, 0x780 − offset). */
            sVar12 = 0x40;
            if (0x780 - uVar11 < 0x40) {
                sVar12 = 0x780 - uVar11;
            }
            /* Ghidra 1431-1433: table data ptr — SSO select. */
            if (0xf < (ulonglong)param_3[3]) {
                param_3 = reinterpret_cast<undefined8 *>(*param_3);
            }
            /* Ghidra 1434: A = copy 64 B slot[offset]. */
            FUN_1400ff800(reinterpret_cast<MsvcStdString *>(&local_128),
                          (void *)((longlong)param_3 + uVar11), sVar12);
            /* Ghidra 1435: copy-assign A → ufsSlot@+0xB0. */
            FUN_14030e920(reinterpret_cast<MsvcStdString *>(param_1 + 0xb0),
                          reinterpret_cast<const MsvcStdString *>(&local_128));
            /* Ghidra 1436: A SSO (cap < 0x10) ⇒ không free ⇒ success. */
            if (uStack_110 < 0x10) {
                goto lab_140493f41;
            }
            /* Ghidra 1437-1446: free heap A — idiom header; label
             * joined_r0x000140493f32 = tail free-A dùng chung 2 nhánh
             * (goto tại 1485). */
            ppppuVar6 = (undefined8 ****)local_128;
            if (0xfff < uStack_110 + 1) {
                ppppuVar6 = (undefined8 ****)local_128[-1];
                lVar4 = (longlong)local_128 - (longlong)ppppuVar6;
            joined_r0x000140493f32:
                if (0x1f < lVar4 - 8U) {
                    // WARNING: Subroutine does not return
                    _invalid_parameter_noinfo_noreturn();
                }
            }
        } else {
            /* Ghidra 1449-1451: param_2 data ptr — SSO select. */
            if (0xf < (ulonglong)param_2[3]) {
                param_2 = reinterpret_cast<undefined8 *>(*param_2);
            }
            /* Ghidra 1452: idx = byte cuối param_2 (*local_48 − 1). */
            _Var10 = (__uint64)*(char *)((longlong)param_2 + (*local_48 - 1));
            /* Ghidra 1453: table.size ≤ idx*0x40 ⇒ "Invalid key index: ". */
            if (uVar7 <= _Var10 * 0x40) {
                /* Ghidra 1454-1463: logger pair — FUN_1400e1f80() +
                 * FUN_140565240(lVar4, &local_res8, 2,
                 * "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\
                 * qunlocking\\CryptContext.cpp", 0x10c) + QTextStream
                 * "Invalid key index: " << _Var10 (this intermediate) +
                 * release temp CONCAT44(uStackX_c, local_res8)
                 * (puVar3 != 0 → (**(code **)*puVar3)(puVar3,1)) — fold
                 * RAII vào qWarning (precedent logger 355 unit này). */
                /* QMessageLogger — CryptContext.cpp:268
                 * (QtMsgType 2 = qWarning) */
                qWarning() << "Invalid key index: " << _Var10;
                goto lab_140493f47;              /* Ghidra 1464 */
            }
            /* Ghidra 1466-1469: A reset {0, 0, 0, 0}. */
            local_128 = (undefined8 ***)0x0;
            uStack_120 = 0;
            local_118 = (undefined8 *)0x0;
            uStack_110 = 0;
            /* Ghidra 1470-1474: remaining = size − idx*0x40; sVar12 =
             * min(0x40, remaining). */
            uVar7 = uVar7 + _Var10 * -0x40;
            sVar12 = 0x40;
            if (uVar7 < 0x40) {
                sVar12 = uVar7;
            }
            /* Ghidra 1475-1477: table data ptr — SSO select. */
            if (0xf < (ulonglong)param_3[3]) {
                param_3 = reinterpret_cast<undefined8 *>(*param_3);
            }
            /* Ghidra 1478: A = copy min(0x40, remaining) tại data + idx*0x40
             * (param_3 + idx*8 elements = +idx*0x40 byte). */
            FUN_1400ff800(reinterpret_cast<MsvcStdString *>(&local_128),
                          param_3 + _Var10 * 8, sVar12);
            /* Ghidra 1479: copy-assign A → ufsSlot@+0xB0. */
            FUN_14030e920(reinterpret_cast<MsvcStdString *>(param_1 + 0xb0),
                          reinterpret_cast<const MsvcStdString *>(&local_128));
            /* Ghidra 1480: A SSO ⇒ success. */
            if (uStack_110 < 0x10) {
                goto lab_140493f41;
            }
            /* Ghidra 1481-1486: free heap A — goto joined tail (1441). */
            ppppuVar6 = (undefined8 ****)local_128;
            if (0xfff < uStack_110 + 1) {
                ppppuVar6 = (undefined8 ****)local_128[-1];
                lVar4 = (longlong)local_128 - (longlong)ppppuVar6;
                goto joined_r0x000140493f32;
            }
        }
        /* Ghidra 1488-1489: free A (ppppuVar6 = header hoặc data) + success. */
        thunk_FUN_140e3676c(ppppuVar6);
        uVar9 = 1;
    }
    /* Ghidra LAB_140493f49 (1491): cleanup C, D, B, E, F. */
lab_140493f49:
    /* Ghidra 1492-1501: free C — idiom header *(data−8) + sanity 0x1F. */
    if (0xf < local_d0) {
        ppppuVar6 = (undefined8 ****)local_e8;
        if ((0xfff < local_d0 + 1) &&
            (ppppuVar6 = (undefined8 ****)local_e8[-1],
             0x1f < (ulonglong)((longlong)local_e8 +
                               (-8 - (longlong)ppppuVar6)))) {
            // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(ppppuVar6);
    }
    /* Ghidra 1502-1504: C SSO reset {size = 0, cap = 0xF, data &= ~0xFF}. */
    local_d8 = (undefined8 *)0x0;
    local_d0 = 0xf;
    local_e8 = (undefined8 ***)((ulonglong)local_e8 & 0xffffffffffffff00);
    /* Ghidra 1505-1514: free D — idiom. */
    if (0xf < local_b0) {
        ppppuVar6 = (undefined8 ****)local_c8;
        if ((0xfff < local_b0 + 1) &&
            (ppppuVar6 = (undefined8 ****)local_c8[-1],
             0x1f < (ulonglong)((longlong)local_c8 +
                               (-8 - (longlong)ppppuVar6)))) {
            // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(ppppuVar6);
    }
    /* Ghidra 1515-1517: D reset. */
    local_b8 = (undefined8 *)0x0;
    local_b0 = 0xf;
    local_c8 = (undefined8 ***)((ulonglong)local_c8 & 0xffffffffffffff00);
    /* Ghidra 1518-1527: free B — idiom. */
    if (0xf < local_f0) {
        ppppuVar6 = (undefined8 ****)local_108;
        if ((0xfff < local_f0 + 1) &&
            (ppppuVar6 = (undefined8 ****)local_108[-1],
             0x1f < (ulonglong)((longlong)local_108 +
                               (-8 - (longlong)ppppuVar6)))) {
            // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(ppppuVar6);
    }
    /* Ghidra 1528-1530: B reset. */
    local_f8 = 0;
    local_f0 = 0xf;
    local_108 = (undefined8 ***)((ulonglong)local_108 & 0xffffffffffffff00);
    /* Ghidra 1531-1540: free E — idiom. */
    if (0xf < local_90) {
        ppppuVar6 = (undefined8 ****)local_a8;
        if ((0xfff < local_90 + 1) &&
            (ppppuVar6 = (undefined8 ****)local_a8[-1],
             0x1f < (ulonglong)((longlong)local_a8 +
                               (-8 - (longlong)ppppuVar6)))) {
            // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(ppppuVar6);
    }
    /* Ghidra 1541-1543: E reset. */
    local_98 = 0;
    local_90 = 0xf;
    local_a8 = (undefined8 ***)((ulonglong)local_a8 & 0xffffffffffffff00);
    /* Ghidra 1544-1553: free F (block 0x60) — idiom; không reset (return). */
    if (0xf < local_70) {
        ppppuVar6 = (undefined8 ****)local_88;
        if ((0xfff < local_70 + 1) &&
            (ppppuVar6 = (undefined8 ****)local_88[-1],
             0x1f < (ulonglong)((longlong)local_88 +
                               (-8 - (longlong)ppppuVar6)))) {
            // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(ppppuVar6);
    }
    /* Ghidra 1554: return bool (0 = fail, 1 = success). */
    return uVar9;
}

/* ==========================================================================
 * [REA RECOVERED FROM BULK-EXPORT TIMEOUT] CCryptContextV1Samsung::deriveInodeKey (VA: 0x140494340)
 * Original Unit : CryptContext.cpp (Bulk CppExporter timed out at MOBILeditForensic.exe.c:764588; recovered via REA)
 * REA Evidence  : ev_05b437af4feda993c7c6ba910134cea1efe2e8004679d606b816fa83b3fb935c
 * Reconstructed: deriveInodeKeyV1Samsung — banner verbatim 1564-1567 (src
 *   KHÔNG có Role line; banner thay note carve .exe.c:764587-764591 khi
 *   bulk-export timeout — src chỉ còn note timeout FUN_1404940f0 @1559).
 *   EVIDENCE: structs.h §7 alias CCryptContextV1Samsung_deriveInodeKey =
 *   FUN_140494340 (ev_05b437af...) + layout base CryptContext.h (m_masterKey
 *   u@+0x08, size@+0x18, cap@+0x20) + copy idiom FUN_14030e920/FUN_140295800.
 *   INFERRED: tên hàm từ alias (bỏ prefix class CCryptContextV1Samsung_);
 *   chữ ký — param_1 = this (longlong = byte address; struct Samsung: payload
 *   +0x38, m_extraKey@+0x60); param_2 = record/xattr payload (MsvcString
 *   inode-key record — copy vào this+0x60 @1673-1679).
 * Ghidra thân hàm (1569-1711):
 *   - 1594: A = FUN_140293c50(apppuStack_48) — copy 32-byte block MsvcString
 *     {u, size, capacity}; render 1-arg (Ghidra fold arg 2 — ext decl 2-arg).
 *     INFERRED: A = copy param_2 (record).
 *   - 1595-1605: alloc block 0x20 → T = MsvcString heap {u.word0 = data =
 *     block, u.word1 = 0 (unused), size = 0x10, cap = 0x1F}; copy 16 byte
 *     this+0x44..+0x54 (2 store qword — wrapped-key prefix INFERRED, cùng
 *     shape copy 80B của FUN_1404939d0) + NUL byte 16.
 *   - 1606-1613: A data ptr — SSO select (cap@uStack_30 > 0xF ⇒ heap_ptr;
 *     1606 KHÔNG cast — giữ verbatim); string B init SSO rỗng {u = 0,
 *     size = 0, cap = 0xF}.
 *   - 1614-1628: resize B = A.size + 0x10 (chừa chỗ 16-byte key prefix):
 *     == 0 ⇒ `._0_1_` artifact; < 0x10 ⇒ memset inline + NUL tại &uStack_78 +
 *     lStack_38; else FUN_14030e3d0 — arg5 = in_stack_ffffffffffffff48 &
 *     ~0xFF = fill-char noise (in_stack_ffffffffffffff48 = alias A[0] — 8
 *     byte đầu union u của A).
 *   - 1629-1634: FUN_1405db950(0, A.data, A.size, T.data, 0x10, B.data,
 *     B.size, 0, 0) — join A + 16B key prefix → B; return = size mới
 *     (INFERRED — ext comment "decrypt helper nối buffer vào buf").
 *   - 1635-1658: grow B tới size mới (headroom ⇒ FUN_14030e3d0, arg5 =
 *     uVar7 & ~0xFF với uVar7 = 0 ⇒ fill '\0'; else memset extension + NUL;
 *     ≤ ⇒ size + NUL).
 *   - 1659-1672: FUN_14030e920 copy-assign B → m_masterKey@+0x08 + free heap
 *     B (header idiom *(data−8) + sanity 0x1F; artifact cap + 0x28 @1664 giữ
 *     verbatim; thunk 2-arg verbatim — ext decl 1-arg, không precedent 2-arg).
 *   - 1673-1679: copy param_2 (SSO select cap > 0xF) → this+0x60 =
 *     m_extraKey (FUN_140295800: dst = this+0x60, src = param_2 data,
 *     n = param_2.size; puVar3 = &param_2.size).
 *   - 1680: lVar1 = *(longlong *)(this + 0x18) = m_masterKey.size — length
 *     khóa dẫn xuất vừa copy; đọc TRƯỚC free.
 *   - 1681-1709: free heap T + reset T {size = 0, cap = 0xF, data &= ~0xFF
 *     artifact} + free heap A (thunk 2-arg + artifact 0x28 verbatim).
 *   - 1710: return lVar1 != 0 — derived key khác rỗng.
 * ======================================================================== */
bool deriveInodeKeyV1Samsung(longlong param_1, undefined8 *param_2)
{
    longlong lVar1;
    undefined8 uVar2;
    undefined8 *puVar3;
    ulonglong uVar4;
    undefined8 ****ppppuVar5;
    undefined8 ****ppppuVar6;
    ulonglong uVar7;
    void *_Dst;
    ulonglong _Size;
    ulonglong in_stack_ffffffffffffff48;  /* Ghidra: alias A[0] — 8 byte đầu
                                           * union u của string A (fill-char
                                           * noise @1627) */
    undefined8 ***pppuStack_88;           /* B — output string (u.word0) */
    undefined8 uStack_80;                 /* B — u.word1 */
    ulonglong uStack_78;                  /* B.size */
    ulonglong uStack_70;                  /* B.capacity */
    undefined8 *puStack_68;               /* T — u.word0 = data */
    undefined8 uStack_60;                 /* T — u.word1 (unused) */
    undefined8 uStack_58;                 /* T.size */
    ulonglong uStack_50;                  /* T.capacity */
    undefined8 ***apppuStack_48 [2];      /* A — record string (u union) */
    longlong lStack_38;                  /* A.size */
    ulonglong uStack_30;                 /* A.capacity */

    /* Ghidra 1594: A = FUN_140293c50(apppuStack_48) — copy 32-byte block
     * MsvcString; render 1-arg (ext decl 2-arg — Ghidra fold arg 2).
     * INFERRED: A = copy param_2 (record). */
    FUN_140293c50(apppuStack_48, param_2);
    /* Ghidra 1595-1598: T init {u = 0, size = 0, cap = 0}. */
    puStack_68 = (undefined8 *)0x0;
    uStack_60 = 0;
    uStack_58 = 0;
    uStack_50 = 0;
    /* Ghidra 1599-1601: alloc block 0x20 → T = {data = block, size = 0x10,
     * cap = 0x1F}. */
    puVar3 = reinterpret_cast<undefined8 *>(FUN_140e361a4(0x20));
    uStack_58 = 0x10;
    uStack_50 = 0x1f;
    /* Ghidra 1602-1605: copy 16 byte this+0x44..+0x54 (wrapped-key prefix
     * INFERRED) + NUL byte 16. */
    uVar2 = *(undefined8 *)(param_1 + 0x4c);
    *puVar3 = *(undefined8 *)(param_1 + 0x44);
    puVar3[1] = uVar2;
    *(undefined1 *)(puVar3 + 2) = 0;
    /* Ghidra 1606-1609: A data ptr — SSO select (1606 KHÔNG cast — giữ
     * verbatim). */
    ppppuVar6 = apppuStack_48;
    if (0xf < uStack_30) {
        ppppuVar6 = (undefined8 ****)apppuStack_48[0];
    }
    /* Ghidra 1610-1613: string B init SSO rỗng {u = 0, size = 0, cap = 0xF}. */
    uStack_80 = 0;
    uStack_78 = 0;
    uStack_70 = 0xf;
    pppuStack_88 = (undefined8 ***)0x0;
    /* Ghidra 1614-1615: n = A.size + 0x10 (chừa 16 byte key prefix);
     * T.data = block alloc. */
    uVar7 = lStack_38 + 0x10;
    puStack_68 = puVar3;
    /* Ghidra 1616-1628: resize B theo n. */
    if (uVar7 == 0) {
        /* Ghidra 1617: WARNING: Ignoring partial resolution of indirect */
        *reinterpret_cast<undefined1 *>(&pppuStack_88) = 0;
                                        /* Ghidra 1618:
                                         * pppuStack_88._0_1_ = 0 */
        uStack_78 = uVar7;
    } else if (uVar7 < 0x10) {
        /* Ghidra 1621-1624: memset inline + NUL. */
        uStack_78 = uVar7;
        memset(&pppuStack_88, 0, uVar7);
        *(undefined1 *)((longlong)&uStack_78 + lStack_38) = 0;
    } else {
        /* Ghidra 1627: grow-fill; arg5 = in_stack_ffffffffffffff48 &
         * ~0xFF — fill-char noise (alias A[0]; low byte luôn 0). */
        FUN_14030e3d0(reinterpret_cast<MsvcStdString *>(&pppuStack_88),
                      uVar7, 1, uVar7,
                      in_stack_ffffffffffffff48 & 0xffffffffffffff00);
    }
    /* Ghidra 1629-1632: B data ptr — SSO select. */
    ppppuVar5 = &pppuStack_88;
    if (0xf < uStack_70) {
        ppppuVar5 = (undefined8 ****)pppuStack_88;
    }
    /* Ghidra 1633-1634: FUN_1405db950(0, A.data, A.size, T.data, 0x10,
     * B.data, B.size, 0, 0) — join A + 16B key prefix → B; return = size
     * mới. */
    uVar7 = 0;
    uVar4 = FUN_1405db950(0, reinterpret_cast<const char *>(ppppuVar6), lStack_38,
                          reinterpret_cast<const char *>(puVar3), 0x10,
                          reinterpret_cast<char *>(ppppuVar5),
                          uStack_78, nullptr, 0);
    /* Ghidra 1635-1650: grow B tới size mới uVar4 — headroom không đủ ⇒
     * FUN_14030e3d0 (arg5 = uVar7 & ~0xFF với uVar7 = 0 ⇒ fill '\0'). */
    if (uStack_78 < uVar4) {
        _Size = uVar4 - uStack_78;
        if (uStack_70 - uStack_78 < _Size) {
            FUN_14030e3d0(reinterpret_cast<MsvcStdString *>(&pppuStack_88),
                          _Size, 1, _Size, uVar7 & 0xffffffffffffff00);
        } else {
            /* Ghidra 1641-1648: memset extension + NUL. */
            ppppuVar6 = &pppuStack_88;
            if (0xf < uStack_70) {
                ppppuVar6 = (undefined8 ****)pppuStack_88;
            }
            _Dst = (void *)((longlong)ppppuVar6 + uStack_78);
            uStack_78 = uVar4;
            memset(_Dst, 0, _Size);
            *(undefined1 *)((longlong)_Dst + _Size) = 0;
        }
    } else {
        /* Ghidra 1652-1657: size mới ≤ cũ ⇒ set size + NUL. */
        ppppuVar6 = &pppuStack_88;
        if (0xf < uStack_70) {
            ppppuVar6 = (undefined8 ****)pppuStack_88;
        }
        uStack_78 = uVar4;
        *(undefined1 *)((longlong)ppppuVar6 + uVar4) = 0;
    }
    /* Ghidra 1659: copy-assign B → m_masterKey@+0x08. */
    FUN_14030e920(reinterpret_cast<MsvcStdString *>(param_1 + 8),
                  reinterpret_cast<const MsvcStdString *>(&pppuStack_88));
    /* Ghidra 1660-1672: free heap B — idiom header *(data−8) + sanity 0x1F;
     * artifact cap + 0x28 @1664 giữ verbatim; thunk 2-arg verbatim (ext decl
     * 1-arg). */
    if (0xf < uStack_70) {
        uVar7 = uStack_70 + 1;
        ppppuVar6 = (undefined8 ****)pppuStack_88;
        if (0xfff < uVar7) {
            uVar7 = uStack_70 + 0x28;
            ppppuVar6 = (undefined8 ****)pppuStack_88[-1];
            if (0x1f < (ulonglong)((longlong)pppuStack_88 +
                                   (-8 - (longlong)ppppuVar6))) {
                // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
            }
        }
        thunk_FUN_140e3676c(ppppuVar6, uVar7);
    }
    /* Ghidra 1673-1679: copy param_2 (SSO select cap > 0xF) → this+0x60 =
     * m_extraKey (INFERRED — V1Samsung layout CryptContext.h); puVar3 =
     * &param_2.size. */
    if (reinterpret_cast<undefined8 *>(param_1 + 0x60) != param_2) {
        puVar3 = param_2 + 2;
        if (0xf < (ulonglong)param_2[3]) {
            param_2 = reinterpret_cast<undefined8 *>(*param_2);
        }
        FUN_140295800(reinterpret_cast<longlong *>(param_1 + 0x60), param_2,
                      *puVar3);
    }
    /* Ghidra 1680: lVar1 = m_masterKey.size@+0x18 — length khóa dẫn xuất
     * vừa copy (đọc TRƯỚC free). */
    lVar1 = *(longlong *)(param_1 + 0x18);
    /* Ghidra 1681-1693: free heap T — idiom + artifact 0x28 + thunk 2-arg
     * verbatim. */
    if (0xf < uStack_50) {
        uVar7 = uStack_50 + 1;
        puVar3 = puStack_68;
        if (0xfff < uVar7) {
            uVar7 = uStack_50 + 0x28;
            puVar3 = (undefined8 *)puStack_68[-1];
            if (0x1f < (ulonglong)((longlong)puStack_68 +
                                   (-8 - (longlong)puVar3))) {
                // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
            }
        }
        thunk_FUN_140e3676c(puVar3, uVar7);
    }
    /* Ghidra 1694-1696: reset T {size = 0, cap = 0xF} + data &= ~0xFF
     * (artifact reset Ghidra — giữ verbatim). */
    uStack_58 = 0;
    uStack_50 = 0xf;
    puStack_68 = (undefined8 *)((ulonglong)puStack_68 & 0xffffffffffffff00);
    /* Ghidra 1697-1709: free heap A — idiom + artifact 0x28 + thunk 2-arg
     * verbatim. */
    if (0xf < uStack_30) {
        uVar7 = uStack_30 + 1;
        ppppuVar6 = (undefined8 ****)apppuStack_48[0];
        if (0xfff < uVar7) {
            uVar7 = uStack_30 + 0x28;
            ppppuVar6 = (undefined8 ****)apppuStack_48[0][-1];
            if (0x1f < (ulonglong)((longlong)apppuStack_48[0] +
                                   (-8 - (longlong)ppppuVar6))) {
                // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
            }
        }
        thunk_FUN_140e3676c(ppppuVar6, uVar7);
    }
    /* Ghidra 1710: return lVar1 != 0 — derived key khác rỗng. */
    return lVar1 != 0;
}

/* [VA: 0x140494610 | MOBILeditForensic.exe.c:764581] */
/*
Unable to decompile 'FUN_1404940f0'
Cause: Exception while decompiling 1404940f0: process: timeout

*/
/* ============================================================================
 * Reconstructed: qunlocking::deriveMasterKeyHkdf512
 *   (INFERRED — HKDF-SHA512: info = "fscrypt\0\0" (9 B) + 16 B @param_1+0x50
 *   (nonce của CCryptContextV2: payload 5 word @+0x38..+0x5F ⇒ 16B cuối
 *   @+0x50..+0x5F); ikm = QByteArray::fromStdString(local_38) (UNKNOWN:
 *   Ghidra frame alias cho std::string parameter truyền vào vft[5] deriveKey);
 *   EVP_sha512() → FUN_1405e0b10(..., 0x40) → 64 B derived key → toStdString →
 *   FUN_14030e920 copy-assign vào m_masterKey@+0x08; free temp MsvcString
 *   (CONCAT71(uStack_2f, local_30) = heap_ptr khi cap uStack_18 > 0xF) +
 *   QByteArray dtors; return CONCAT71(..., 1) = true.
 *   Ghi chú marker: trong src/09_fscrypt_8variants_contexts.c, marker
 *   0x140494610 (@1557) + timeout note FUN_1404940f0 (@1558-1562) bị chèn
 *   khối RECOVERED FUN_140494340 (@1564-1711) trước thân FUN_140494610
 *   (@1714-1756); FUN_140494340 đã đặt ngay phía trên, marker + timeout note
 *   giữ nguyên văn tại đây.)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (1714-1756).
 * ============================================================================ */
undefined8 deriveMasterKeyHkdf512(longlong param_1)
{
    void *pvVar1;
    QByteArray *pQVar2;
    undefined8 uVar3;
    longlong *plVar4;
    undefined8 extraout_RAX;
    void *pvVar5;
    QByteArray local_res8 [8];
    QByteArray local_res20 [8];
    basic_string<> local_38 [8];
    undefined1 local_30;
    undefined8 uStack_2f = 0; /* Ghidra: undefined7 — high 7 bytes of temp heap_ptr */
    undefined8 local_20;
    ulonglong uStack_18;

    /* Ghidra 1731-1732: info = QByteArray("fscrypt", 9) + 16B nonce@+0x50. */
    new (local_res8) QByteArray("fscrypt", 9);
    QByteArray::append(local_res8, reinterpret_cast<char *>(param_1 + 0x50),
                       0x10);
    /* Ghidra 1733-1737: ikm từ std::string param (alias local_38) →
     * HKDF-SHA512 64 B → toStdString → copy-assign m_masterKey@+0x08. */
    pQVar2 = (QByteArray *)QByteArray::fromStdString(local_38);
    uVar3 = reinterpret_cast<undefined8>(EVP_sha512());
    pQVar2 = FUN_1405e0b10(local_res20, uVar3, pQVar2, local_res8, 0x40);
    plVar4 = reinterpret_cast<longlong *>(QByteArray::toStdString(pQVar2));
    FUN_14030e920(reinterpret_cast<MsvcStdString *>(param_1 + 8),
                  reinterpret_cast<const MsvcStdString *>(plVar4));
    /* Ghidra 1738-1748: free temp MsvcString (uStack_18 = capacity,
     * CONCAT71(uStack_2f, local_30) = heap_ptr). */
    if (0xf < uStack_18) {
        pvVar1 = reinterpret_cast<void *>((static_cast<ulonglong>(uStack_2f) << 8) |
                                          static_cast<ulonglong>(local_30));
        pvVar5 = pvVar1;
        if ((0xfff < uStack_18 + 1) &&
            (pvVar5 = *(void **)((longlong)pvVar1 + -8),
             0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar5)))) {
            // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar5);
    }
    /* Ghidra 1749-1755: reset temp SSO + QByteArray dtors + return low byte 1. */
    local_20 = 0;
    uStack_18 = 0xf;
    local_30 = 0;
    local_res20->~QByteArray();
    reinterpret_cast<QByteArray *>(local_38)->~QByteArray();
    local_res8->~QByteArray();
    return (static_cast<ulonglong>(extraout_RAX) & ~0xFFULL) | 1ULL;
}

/* ============================================================================
 * [VA: 0x140494730 | MOBILeditForensic.exe.c:764640 | FUN_140494730]
 * Reconstructed: qunlocking::deriveKeyFromInodeRecord
 *   (INFERRED — fscrypt v2 key identifier verification + vft[5] deriveKey:
 *   1) HMAC-SHA512(key = empty QByteArray, data = fromStdString(local_38)) →
 *      64 B PRK trong local_res8 (HKDF-Extract với salt rỗng 0 B);
 *   2) HKDF-Expand-SHA512(prk = local_res8, info = QByteArray("fscrypt", 9)
 *      = "fscrypt\0\x01" / context identifier, len = 0x10) → 16 B key_identifier
 *      trong local_48;
 *   3) So sánh 16 B (2 qword: plVar7[0..1] == plVar6[0..1]) với record trả về
 *      bởi vft[3] (+0x18 getInodeKeyRecord);
 *   4) Khớp ⇒ gọi vft[5] (+0x28 deriveKey)(self, toStdString(local_res8),
 *      param_4) rồi giải phóng temp MsvcString (local_28/local_10); không khớp
 *      ⇒ trả 0.
 *   param_2 / param_3 dead trên chữ ký Ghidra (std::string truyền qua stack/
 *   register bị Ghidra alias vào local_38); class attribution CCryptContextV2
 *   vs V2_2 UNKNOWN.)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (1759-1811).
 * ============================================================================ */
undefined1 deriveKeyFromInodeRecord(longlong *param_1, undefined8 param_2,
                                    undefined8 param_3, undefined8 param_4)
{
    code *pcVar1;
    undefined1 uVar2;
    QByteArray *pQVar3;
    QByteArray *pQVar4;
    undefined8 uVar5;
    longlong *plVar6;
    longlong *plVar7;
    void *pvVar8;
    QByteArray local_res8 [8];
    QByteArray local_48 [8];
    QByteArray local_40 [8];
    basic_string<> local_38 [8];
    QByteArray *local_30;
    void *local_28;
    ulonglong local_10;

    (void)param_2;
    (void)param_3;
    /* Ghidra 1778-1783: HKDF-Extract — HMAC-SHA512(empty salt, master_key)
     * → 64 B PRK tại local_res8. */
    local_30 = local_40;
    pQVar3 = new (local_40) QByteArray();
    pQVar4 = (QByteArray *)QByteArray::fromStdString(local_38);
    uVar5 = reinterpret_cast<undefined8>(EVP_sha512());
    FUN_1405e0d10(local_res8, uVar5, pQVar4, pQVar3);
    reinterpret_cast<QByteArray *>(local_38)->~QByteArray();
    /* Ghidra 1784-1787: HKDF-Expand(PRK, "fscrypt\0...", 16) → 16 B identifier
     * tại local_48. */
    pQVar3 = new (reinterpret_cast<QByteArray *>(&local_30)) QByteArray(
        "fscrypt", 9);
    uVar5 = reinterpret_cast<undefined8>(EVP_sha512());
    FUN_1405e0b10(local_48, uVar5, local_res8, pQVar3, 0x10);
    reinterpret_cast<QByteArray *>(&local_30)->~QByteArray();
    /* Ghidra 1788-1790: so sánh 16 B identifier với vft[3](self) record. */
    plVar6 = reinterpret_cast<longlong *>(QByteArray::data(local_48));
    plVar7 = reinterpret_cast<longlong *>(
        (**reinterpret_cast<void *(**)(longlong *)>(*param_1 + 0x18))(param_1));
    if ((*plVar7 == *plVar6) && (plVar7[1] == plVar6[1])) {
        /* Ghidra 1791-1803: khớp ⇒ vft[5](self, toStdString(PRK), param_4)
         * + free temp MsvcString (local_28 = heap_ptr, local_10 = capacity). */
        pcVar1 = *reinterpret_cast<code **>(*param_1 + 0x28);
        uVar5 = reinterpret_cast<undefined8>(QByteArray::toStdString(local_res8));
        uVar2 = reinterpret_cast<undefined1 (*)(longlong *, undefined8,
                                                undefined8)>(pcVar1)(
            param_1, uVar5, param_4);
        if (0xf < local_10) {
            pvVar8 = local_28;
            if ((0xfff < local_10 + 1) &&
                (pvVar8 = *(void **)((longlong)local_28 + -8),
                 0x1f < (ulonglong)((longlong)local_28 +
                                    (-8 - (longlong)pvVar8)))) {
                // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(pvVar8);
        }
    } else {
        /* Ghidra 1805-1807: identifier không khớp ⇒ 0. */
        uVar2 = 0;
    }
    /* Ghidra 1808-1810: QByteArray dtors + return kết quả. */
    local_48->~QByteArray();
    local_res8->~QByteArray();
    return uVar2;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CCryptContextV2::deriveHkdfSha512 (VA: 0x1404948c0)
 * Original Unit : CryptContext.cpp
 * Source Line   : MOBILeditForensic.exe.c:764696
 * REA Evidence  : ev_6ce68baa8c72c960a959c5a4fa62be574d00f7105eba3b2868e85d8ce9d7790d
 * Role          : Linux fscrypt v2 HKDF-SHA512 ("fscrypt\0" + mode_byte + 16B nonce -> 64B XTS key & dirhash key)
 * Reconstructed: deriveHkdfSha512 — banner verbatim 1813-1819.
 *   EVIDENCE: structs.h §7 alias CCryptContextV2_deriveHkdfSha512 =
 *   FUN_1404948c0 (ev_6ce68baa...). Lưu ý layout: thân hàm đọc QByteArray
 *   tại param_1 + 0x68 (m_salt/nonce) và ghi MsvcStdString thứ hai tại
 *   param_1 + 0x70 (m_extraKey / dirhash key) — khớp layout 0x90 B của
 *   CCryptContextV2_2 trong CryptContext.h (vftable V2_2 = 0x141cf76a0).
 * Ghidra thân hàm (1820-1886):
 *   - 1838-1844: info = QByteArray("fscrypt", 10) ("fscrypt\0" + 2 byte
 *     context/mode) + append QByteArray@(param_1 + 0x68); HKDF-SHA512 64 B →
 *     m_masterKey@(param_1 + 0x08).
 *   - 1845-1860: free + reset temp MsvcString + ~QByteArray(local_res20,
 *     local_58).
 *   - 1861-1867: đổi mode byte trong info qua QByteArray::operator[] +
 *     QByteRef::operator=('\x01'); HKDF-SHA512 64 B lần 2 →
 *     m_extraKey@(param_1 + 0x70).
 *   - 1868-1885: free + reset temp MsvcString + ~QByteArray + return low
 *     byte 1 (true).
 * ========================================================================== */
undefined8 deriveHkdfSha512(longlong param_1)
{
    void *pvVar1;
    QByteArray *pQVar2;
    undefined8 uVar3;
    longlong *plVar4;
    QByteRef *refByte;
    undefined8 extraout_RAX;
    void *pvVar5;
    QByteArray local_res8 [8];
    QByteArray local_res20 [8];
    basic_string<> local_58 [16];
    undefined1 local_48;
    undefined8 uStack_47 = 0; /* Ghidra: undefined7 — high 7 bytes of temp heap_ptr */
    undefined8 local_38;
    ulonglong uStack_30;

    /* Ghidra 1838-1839: info = "fscrypt" (10 B) + QByteArray@(param_1+0x68). */
    new (local_res8) QByteArray("fscrypt", 10);
    QByteArray::append(local_res8,
                       reinterpret_cast<QByteArray *>(param_1 + 0x68));
    /* Ghidra 1840-1844: HKDF-SHA512 64 B lần 1 → m_masterKey@(param_1+0x08). */
    pQVar2 = (QByteArray *)QByteArray::fromStdString(local_58);
    uVar3 = reinterpret_cast<undefined8>(EVP_sha512());
    pQVar2 = FUN_1405e0b10(local_res20, uVar3, pQVar2, local_res8, 0x40);
    plVar4 = reinterpret_cast<longlong *>(QByteArray::toStdString(pQVar2));
    FUN_14030e920(reinterpret_cast<MsvcStdString *>(param_1 + 8),
                  reinterpret_cast<const MsvcStdString *>(plVar4));
    /* Ghidra 1845-1860: free temp MsvcString + reset SSO + QByteArray dtors. */
    if (0xf < uStack_30) {
        pvVar1 = reinterpret_cast<void *>((static_cast<ulonglong>(uStack_47) << 8) |
                                          static_cast<ulonglong>(local_48));
        pvVar5 = pvVar1;
        if ((0xfff < uStack_30 + 1) &&
            (pvVar5 = *(void **)((longlong)pvVar1 + -8),
             0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar5)))) {
            // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar5);
    }
    local_38 = 0;
    uStack_30 = 0xf;
    local_48 = 0;
    local_res20->~QByteArray();
    reinterpret_cast<QByteArray *>(local_58)->~QByteArray();
    /* Ghidra 1861-1862: info[...] = '\x01' (Ghidra render `this` cho QByteRef*
     * — đổi tên local thành `refByte` để tránh từ khóa C++ `this`). */
    (void)refByte;
    (*local_res8)[static_cast<int>(reinterpret_cast<intptr_t>(local_58))] = '\x01';
    /* Ghidra 1863-1867: HKDF-SHA512 64 B lần 2 → m_extraKey@(param_1+0x70). */
    pQVar2 = (QByteArray *)QByteArray::fromStdString(local_58);
    uVar3 = reinterpret_cast<undefined8>(EVP_sha512());
    pQVar2 = FUN_1405e0b10(local_res20, uVar3, pQVar2, local_res8, 0x40);
    plVar4 = reinterpret_cast<longlong *>(QByteArray::toStdString(pQVar2));
    FUN_14030e920(reinterpret_cast<MsvcStdString *>(param_1 + 0x70),
                  reinterpret_cast<const MsvcStdString *>(plVar4));
    /* Ghidra 1868-1885: free temp MsvcString + reset SSO + QByteArray dtors. */
    if (0xf < uStack_30) {
        pvVar1 = reinterpret_cast<void *>((static_cast<ulonglong>(uStack_47) << 8) |
                                          static_cast<ulonglong>(local_48));
        pvVar5 = pvVar1;
        if ((0xfff < uStack_30 + 1) &&
            (pvVar5 = *(void **)((longlong)pvVar1 + -8),
             0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar5)))) {
            // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar5);
    }
    local_38 = 0;
    uStack_30 = 0xf;
    local_48 = 0;
    local_res20->~QByteArray();
    reinterpret_cast<QByteArray *>(local_58)->~QByteArray();
    local_res8->~QByteArray();
    return (static_cast<ulonglong>(extraout_RAX) & ~0xFFULL) | 1ULL;
}

/* ============================================================================
 * [VA: 0x140494aa0 | MOBILeditForensic.exe.c:764766 | FUN_140494aa0]
 * Reconstructed: qunlocking::getInodeKeyRecordAt3c_0
 *   (INFERRED — trả địa chỉ `this + 0x3c` (master_key_descriptor / key record
 *   bắt đầu tại offset +0x04 của payload @+0x38, ứng viên vft[3]
 *   getInodeKeyRecord cho các biến thể v1 / Huawei). 3 getter byte-identical
 *   {494aa0/494ab0/494ac0} — lớp↔VA UNKNOWN.)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (1892).
 * ============================================================================ */
longlong getInodeKeyRecordAt3c_0(longlong param_1)
{
    return param_1 + 0x3c;
}

/* ============================================================================
 * [VA: 0x140494ab0 | MOBILeditForensic.exe.c:764774 | FUN_140494ab0]
 * Reconstructed: qunlocking::getInodeKeyRecordAt3c_1
 *   (INFERRED — giống getInodeKeyRecordAt3c_0; 1 trong 3 getter `param_1 + 0x3c`
 *   byte-identical — lớp↔VA UNKNOWN.)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (1899).
 * ============================================================================ */
longlong getInodeKeyRecordAt3c_1(longlong param_1)
{
    return param_1 + 0x3c;
}

/* ============================================================================
 * [VA: 0x140494ac0 | MOBILeditForensic.exe.c:764782 | FUN_140494ac0]
 * Reconstructed: qunlocking::getInodeKeyRecordAt3c_2
 *   (INFERRED — giống getInodeKeyRecordAt3c_0; 1 trong 3 getter `param_1 + 0x3c`
 *   byte-identical — lớp↔VA UNKNOWN.)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (1906).
 * ============================================================================ */
longlong getInodeKeyRecordAt3c_2(longlong param_1)
{
    return param_1 + 0x3c;
}

/* ============================================================================
 * [VA: 0x140494ad0 | MOBILeditForensic.exe.c:764790 | FUN_140494ad0]
 * Reconstructed: qunlocking::getInodeKeyRecordAt40
 *   (INFERRED — trả địa chỉ `this + 0x40` (master_key_identifier 16 B tại
 *   offset +0x08 của payload v2 @+0x38: version(1)+contents_mode(1)+
 *   filenames_mode(1)+flags(1)+reserved[4] = 8 B đầu @+0x38..+0x3F, kế tiếp
 *   master_key_identifier[16] @+0x40..+0x4F, nonce[16] @+0x50..+0x5F); ứng
 *   viên vft[3] getInodeKeyRecord cho CCryptContextV2 / V2_2, khớp phép so
 *   2 qword trong FUN_140494730.)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (1913).
 * ============================================================================ */
longlong getInodeKeyRecordAt40(longlong param_1)
{
    return param_1 + 0x40;
}

/* ============================================================================
 * [VA: 0x140494ae0 | MOBILeditForensic.exe.c:764798 | FUN_140494ae0]
 * Reconstructed: qunlocking::makeZeroNonceVector16
 *   (INFERRED — dựng vector 24-byte {begin, end, cap_end} chứa đúng 16 byte 0
 *   (alloc 0x10, zero 2 qword, end = cap_end = block + 0x10); ứng viên
 *   vft[6] getContentNonce hoặc vft[8] getFilenameCtsNonce (IV = 16 B zero
 *   cho AES-256-CBC-CTS / XTS) trên biến thể không trộn keyIndex.)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (1922-1931).
 * ============================================================================ */
undefined8 *makeZeroNonceVector16(undefined8 param_1, undefined8 *param_2)
{
    undefined8 *puVar1;

    (void)param_1;
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    puVar1 = reinterpret_cast<undefined8 *>(FUN_140e361a4(0x10));
    *param_2 = reinterpret_cast<undefined8>(puVar1);
    param_2[2] = reinterpret_cast<undefined8>(puVar1 + 2);
    *puVar1 = 0;
    puVar1[1] = 0;
    param_2[1] = reinterpret_cast<undefined8>(puVar1 + 2);
    return param_2;
}

/* ============================================================================
 * [VA: 0x140494b30 | MOBILeditForensic.exe.c:764817 | FUN_140494b30]
 * Reconstructed: qunlocking::makeV2_2KeyIndexVector16
 *   (INFERRED — dựng vector 24-byte {begin, end, cap_end} chứa 16 byte zero
 *   rồi gán `*(uint32*)(block + 4) = *(uint32*)(this + 0x60)` (field0 = 0,
 *   field4 = m_keyIndex@+0x60 của CCryptContextV2_2 — CryptContext.h:143);
 *   ứng viên vft[6]/vft[8] nonce/tweak factory của CCryptContextV2_2, đối xứng
 *   với FUN_1404927b0 (sector descriptor có thêm param_4 = field0).)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (1940-1950).
 * ============================================================================ */
longlong *makeV2_2KeyIndexVector16(longlong param_1, longlong *param_2)
{
    undefined8 *puVar1;

    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    puVar1 = reinterpret_cast<undefined8 *>(FUN_140e361a4(0x10));
    *param_2 = (longlong)puVar1;
    param_2[2] = (longlong)(puVar1 + 2);
    *puVar1 = 0;
    puVar1[1] = 0;
    param_2[1] = (longlong)(puVar1 + 2);
    *(undefined4 *)(*param_2 + 4) = *(undefined4 *)(param_1 + 0x60);
    return param_2;
}

/* ============================================================================
 * [VA: 0x140494b90 | MOBILeditForensic.exe.c:764837 | FUN_140494b90]
 * Reconstructed: qunlocking::getFilenameEncryptionModeByte0
 *   (INFERRED — trả byte@+0x3a (byte thứ 3 của payload @+0x38: trong fscrypt
 *   context header, +0x38 = version/format, +0x39 = contents_encryption_mode,
 *   +0x3a = filenames_encryption_mode); ứng viên vft[2]
 *   getFilenameEncryptionMode (4 = FSCRYPT_MODE_AES_256_CTS). 3 getter
 *   byte-identical {494b90/494ba0/494bb0} — lớp↔VA UNKNOWN.)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (1957).
 * ============================================================================ */
undefined1 getFilenameEncryptionModeByte0(longlong param_1)
{
    return *(undefined1 *)(param_1 + 0x3a);
}

/* ============================================================================
 * [VA: 0x140494ba0 | MOBILeditForensic.exe.c:764845 | FUN_140494ba0]
 * Reconstructed: qunlocking::getFilenameEncryptionModeByte1
 *   (INFERRED — giống getFilenameEncryptionModeByte0; 1 trong 3 getter
 *   `*(undefined1 *)(param_1 + 0x3a)` byte-identical — lớp↔VA UNKNOWN.)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (1964).
 * ============================================================================ */
undefined1 getFilenameEncryptionModeByte1(longlong param_1)
{
    return *(undefined1 *)(param_1 + 0x3a);
}

/* ============================================================================
 * [VA: 0x140494bb0 | MOBILeditForensic.exe.c:764853 | FUN_140494bb0]
 * Reconstructed: qunlocking::getFilenameEncryptionModeByte2
 *   (INFERRED — giống getFilenameEncryptionModeByte0; 1 trong 3 getter
 *   `*(undefined1 *)(param_1 + 0x3a)` byte-identical — lớp↔VA UNKNOWN.)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (1971).
 * ============================================================================ */
undefined1 getFilenameEncryptionModeByte2(longlong param_1)
{
    return *(undefined1 *)(param_1 + 0x3a);
}

/* ============================================================================
 * [VA: 0x140494bc0 | MOBILeditForensic.exe.c:764861 | FUN_140494bc0]
 * Reconstructed: qunlocking::getContextKeySize
 *   (EVIDENCE — trả `*(undefined4 *)(param_1 + 0x34)` = `m_keySize` của
 *   CCryptContextGenericBase (CryptContext.h:48, 87-89; được gán tại
 *   FUN_140492900 = modeCount * 2).)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (1978).
 * ============================================================================ */
undefined4 getContextKeySize(longlong param_1)
{
    return *(undefined4 *)(param_1 + 0x34);
}

/* ============================================================================
 * [VA: 0x140494bd0 | MOBILeditForensic.exe.c:764869 | FUN_140494bd0]
 * Reconstructed: qunlocking::FUN_140494bd0 (SipHash-2-4 finalization: tail
 *   byte packing + c-rounds + XOR 0xff + 4 d-rounds → 64-bit tag)
 *   (EVIDENCE — khớp hằng số khởi tạo "somepseudorandomlygeneratedbytes" tại
 *   call-site FUN_140492550 (09 .c:293-299) + các phép quay SipRound chuẩn
 *   13/16/32/17/21/32 và hằng finalization `^ 0xff` (@2031). Khớp chính xác
 *   forward declaration `qunlocking::FUN_140494bd0` ở dòng 128.)
 * Original unit: CryptContext.cpp
 * Ghidra thân hàm (1982-2068).
 * ============================================================================ */
ulonglong FUN_140494bd0(ulonglong *param_1)
{
    ulonglong uVar1;
    ulonglong uVar2;
    char cVar3;
    ulonglong uVar4;
    ulonglong uVar5;
    ulonglong uVar6;
    ulonglong uVar7;
    ulonglong uVar8;

    /* Ghidra 1994-2011: pack remaining tail bytes (0..7) + length byte << 56. */
    cVar3 = ((char)param_1[5] - (char)(uintptr_t)param_1) + -0x20;
    uVar6 = param_1[6] + ((longlong)cVar3 << 0x38);
    switch (cVar3) {
    case '\a':
        uVar6 = uVar6 | (ulonglong)*(byte *)((longlong)param_1 + 0x26) << 0x30;
        /* fall through */
    case '\x06':
        uVar6 = uVar6 | (ulonglong)*(byte *)((longlong)param_1 + 0x25) << 0x28;
        /* fall through */
    case '\x05':
        uVar6 = uVar6 | (ulonglong)*(byte *)((longlong)param_1 + 0x24) << 0x20;
        /* fall through */
    case '\x04':
        uVar6 = uVar6 | (ulonglong)*(byte *)((longlong)param_1 + 0x23) << 0x18;
        /* fall through */
    case '\x03':
        uVar6 = uVar6 | (ulonglong)*(byte *)((longlong)param_1 + 0x22) << 0x10;
        /* fall through */
    case '\x02':
        uVar6 = uVar6 | (ulonglong)*(byte *)((longlong)param_1 + 0x21) << 8;
        /* fall through */
    case '\x01':
        uVar6 = uVar6 | (byte)param_1[4];
        /* fall through */
    default:
        /* Ghidra 2012-2066: SipHash-2-4 compression + finalization (^ 0xff +
         * 4 SipRounds) → write back state v0..v3 + return v0 ^ v1 ^ v2 ^ v3. */
        uVar2 = param_1[1];
        uVar7 = uVar6 ^ param_1[3];
        uVar4 = *param_1 + uVar2;
        uVar8 = (uVar2 >> 0x33 | uVar2 << 0xd) ^ uVar4;
        uVar1 = (uVar7 >> 0x30 | uVar7 << 0x10) ^ (param_1[2] + uVar7);
        uVar2 = uVar8 + param_1[2] + uVar7;
        uVar4 = uVar1 + (uVar4 >> 0x20 | uVar4 << 0x20);
        uVar5 = uVar4 ^ (uVar1 >> 0x2b | uVar1 << 0x15);
        uVar7 = uVar2 ^ (uVar8 >> 0x2f | uVar8 << 0x11);
        uVar1 = (uVar2 >> 0x20 | uVar2 << 0x20) + uVar5;
        uVar4 = uVar7 + uVar4;
        uVar8 = uVar4 ^ (uVar7 >> 0x33 | uVar7 << 0xd);
        uVar7 = uVar1 ^ (uVar5 >> 0x30 | uVar5 << 0x10);
        uVar2 = uVar7 + (uVar4 >> 0x20 | uVar4 << 0x20);
        uVar1 = uVar1 + uVar8;
        uVar7 = uVar2 ^ (uVar7 >> 0x2b | uVar7 << 0x15);
        uVar4 = uVar1 ^ (uVar8 >> 0x2f | uVar8 << 0x11);
        uVar6 = uVar4 + (uVar2 ^ uVar6);
        uVar5 = uVar6 ^ (uVar4 >> 0x33 | uVar4 << 0xd);
        uVar4 = ((uVar1 >> 0x20 | uVar1 << 0x20) ^ 0xff) + uVar7;
        uVar2 = uVar4 + uVar5;
        uVar4 = uVar4 ^ (uVar7 >> 0x30 | uVar7 << 0x10);
        uVar6 = (uVar6 >> 0x20 | uVar6 << 0x20) + uVar4;
        uVar4 = uVar6 ^ (uVar4 >> 0x2b | uVar4 << 0x15);
        uVar1 = (uVar2 >> 0x20 | uVar2 << 0x20) + uVar4;
        uVar2 = uVar2 ^ (uVar5 >> 0x2f | uVar5 << 0x11);
        uVar6 = uVar2 + uVar6;
        uVar5 = uVar6 ^ (uVar2 >> 0x33 | uVar2 << 0xd);
        uVar2 = uVar1 + uVar5;
        uVar1 = uVar1 ^ (uVar4 >> 0x30 | uVar4 << 0x10);
        uVar4 = uVar1 + (uVar6 >> 0x20 | uVar6 << 0x20);
        uVar7 = uVar4 ^ (uVar1 >> 0x2b | uVar1 << 0x15);
        uVar1 = uVar2 ^ (uVar5 >> 0x2f | uVar5 << 0x11);
        uVar6 = (uVar2 >> 0x20 | uVar2 << 0x20) + uVar7;
        uVar4 = uVar1 + uVar4;
        uVar5 = uVar4 ^ (uVar1 >> 0x33 | uVar1 << 0xd);
        uVar2 = uVar6 + uVar5;
        uVar6 = uVar6 ^ (uVar7 >> 0x30 | uVar7 << 0x10);
        uVar4 = uVar6 + (uVar4 >> 0x20 | uVar4 << 0x20);
        uVar1 = uVar4 ^ (uVar6 >> 0x2b | uVar6 << 0x15);
        uVar6 = uVar2 ^ (uVar5 >> 0x2f | uVar5 << 0x11);
        uVar4 = uVar6 + uVar4;
        uVar2 = (uVar2 >> 0x20 | uVar2 << 0x20) + uVar1;
        uVar7 = uVar4 ^ (uVar6 >> 0x33 | uVar6 << 0xd);
        uVar1 = uVar2 ^ (uVar1 >> 0x30 | uVar1 << 0x10);
        uVar6 = uVar1 + (uVar4 >> 0x20 | uVar4 << 0x20);
        *param_1 = uVar6;
        uVar2 = uVar2 + uVar7;
        uVar1 = uVar6 ^ (uVar1 >> 0x2b | uVar1 << 0x15);
        param_1[3] = uVar1;
        uVar4 = uVar2 ^ (uVar7 >> 0x2f | uVar7 << 0x11);
        param_1[1] = uVar4;
        uVar2 = uVar2 >> 0x20 | uVar2 << 0x20;
        param_1[2] = uVar2;
        return uVar4 ^ uVar1 ^ uVar6 ^ uVar2;
    }
}

} // namespace qunlocking

