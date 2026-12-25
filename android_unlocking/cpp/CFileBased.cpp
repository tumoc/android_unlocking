/*
 * CFileBased.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   qme\src\qunlocking\CFileBased.cpp   (INFERRED — xem bằng chứng dưới)
 * Nguồn tái tạo: ../src/08_fbe_synthetic_and_keystore_all.c — range 2:
 *   53 hàm mang marker `[VA: ...]` (0x14044ba70..0x1404542c0)
 *   + 3 hàm REA-banner (CFileBased::loadSyntheticPasswordFiles VA 0x140451040,
 *   CFileBased::decryptVoldUserKey VA 0x140452ba0,
 *   CFileBased::unwrapSpblobToFbeKey VA 0x1404548f0)
 *   + 1 FID Helper (lambda std::string::append comdat-folded @src:5686 —
 *   không tính vào 155 marker).
 * Subsystem: Android FBE — synthetic password file (.pwd/.spblob/.secdis/
 *   .weaver), spblob unwrap (AES-GCM + keymaster), vold user key decrypt.
 * Style: xem STYLE_GUIDE.md. Trung thành hành vi + layout bộ nhớ + literal;
 *   idiom MSVC/Qt viết lại dạng C++ (RAII) nhưng giữ nguyên control flow.
 *
 * Bằng chứng namespace/class:
 *   - RTTI string (src:6079): "public:_unsigned___int64___cdecl_
 *     androidDecrypt::support::CFileBased::findSyntheticPasswordHandle
 *     (unsigned_int)const___ptr64::__l6::<lambda_1>::RTTI_Type_Descriptor"
 *     ⇒ class CFileBased thuộc namespace androidDecrypt::support và có
 *     method findSyntheticPasswordHandle(uint32_t) const (chứa lambdas —
 *     FUN_14044c180/c350 = lambda copy, FUN_14044c390 = RTTI descriptor).
 *   - REA banners (src:9807/11094/12413) + structs.h §7 aliases:
 *       CFileBased_loadSyntheticPasswordFiles = FUN_140451040
 *         (ev_e8f52adc7c998acf534a5b7b53c2e170380298e98cd2d69145b40d1c05d1e012)
 *       CFileBased_decryptVoldUserKey        = FUN_140452ba0
 *         (ev_80ff821205058680511289aecf87a1d86aa6681d58c0af5bc1c55ee92479a7cb)
 *       CFileBased_unwrapSpblobToFbeKey      = FUN_1404548f0
 *         (ev_e21a66e5635640dc7b615a8942f774e4cdcbe4047203d1f73e18db99fedfa0ca)
 *   - Range 2 không có QMessageLogger file literal (chỉ range 3 có, @src:13035/
 *     13219 trỏ AndroidKeystore.cpp) ⇒ đơn vị gán theo dải VA + class ngữ
 *     cảnh (§4.2): CFileBased ⇒ CFileBased.cpp.
 *
 * QtMsgType: 0 = qDebug, 1 = qInfo, 2 = qWarning, 3 = qCritical (Qt enum).
 * Logger idiom range 2 (Ghidra): owner = *(void**)p; fn = owner->vft[1];
 *   fn(owner, msgType, FUN_140482120(buf, fmt, arg1, arg2)) — fold thành
 *   logMsg() dưới đây (§5). Message builder FUN_140482120 giữ 2 tham số cuối
 *   kể cả khi fmt không chứa %spec (comment skeleton AndroidKeystore.cpp).
 */

#include "../include/android_unlocking_structs.h"

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <errno.h>
#include "qunlocking/live_device_comm.h"

/* ---- ext khai báo (hàm ngoài tập carved — Qt5 / MSVC CRT / STL) ---- */

/* ext: MSVC CRT */
int *_errno(void);
void _invalid_parameter_noinfo_noreturn(void);   /* ext: MSVC size/length guard */

/* ext: MSVC STL exception throwers (namespace std của toolchain gốc) */
namespace std {
void _Xinvalid_argument(const char *_Msg);
void _Xout_of_range(const char *_Msg);
}

/* ext: operator new/delete (idiom MSVC x64) */
void *FUN_140e361a4(size_t size);              /* ext: operator new */
void thunk_FUN_140e3676c(void *block);         /* ext: operator delete */

/* ext: message-format builder — out ← fmt(arg1..arg5). Ghidra chỉ hiện 2 arg
 * cuối theo fmt; khai báo 5 tham số kèm default để các call ít arg hợp lệ.
 * Skeleton: "Message builder FUN_140482120 giữ 2 tham số cuối kể cả khi fmt
 * không chứa %spec". */
void *FUN_140482120(void *out, const char *fmt, int64_t arg1, int64_t arg2,
                    int64_t arg3 = 0, int64_t arg4 = 0, int64_t arg5 = 0);

/* ext: string copy-assign (c680 @6331 — copy derived key → out) */
void FUN_140293c50(void *dst, const void *src);

/* ext: scrypt KDF (c680 @6292): out holder {flag u8@+0x00, key MsvcString
 * @+0x08, error-string MsvcString @+0x28} ← scrypt(pwd, salt, saltLen,
 * N, r) độ dài outLen. */
void FUN_140486e10(void *out, const void *pwd, const void *salt,
                   uint64_t saltLen, uint32_t N, uint32_t r, uint64_t outLen);

/* ext: MsvcStdString operations (common_ghidra_types.h) */
void *FUN_14030e920(void *dst, const void *src);       /* ext: string copy-assign */
void  FUN_140295800(void *dst, const void *src, size_t n); /* ext: assign n bytes */
void  FUN_1400ff800(void *dst, const char *src, size_t n); /* ext: assign n bytes */
void *FUN_1403137b0(void *dst, const void *src, size_t n); /* ext: append */
void *FUN_1404814b0(void *dst, const char *src, char delim); /* ext: build từ C-string */

/* ext: tree/map helpers — node 0x68 (header 3 ptr @+0x00/+0x08/+0x10,
 * flags u16 @+0x18 với +0x19 = _Isnil; key MsvcString @+0x20) */
long long *FUN_1403e9060(void *dst, void *src, long long end); /* ext: _Tree_clear B */
long long *FUN_1404219c0(void *dst, void *src, long long end); /* ext: _Tree_clear A */
long long *FUN_140420610(void *holder, long long *key, long long *node,
                         long long ctx);       /* ext: tree link/insert helper */

/* ext: element destructor helper (vector cleanup) */
void FUN_1403ea9f0(long long element);

/* ext: std::_Func_impl_no_alloc<>::vftable (Ghidra symbol — precedent
 * std__Ref_count_obj2_vftable trong PhysicalCracker.cpp:223). */
extern const void *const std__Func_impl_no_alloc_vftable;

/* ext: RTTI TypeDescriptor object của lambda_1 (Ghidra backtick symbol rút
 * gọn; tên đầy đủ xem FUN_14044c390 @src:6079-6080). */
extern const uint8_t lambdaRttiTypeDescriptorObj;

/* ext: throw helper (vector alloc — c3e0 @6112) */
void FUN_1400eab20(void);

/* ext: string grow + fill helper (c450 append miss-path @6134).
 * UNKNOWN: tham số 3 (local_res8) là artifact Ghidra — chưa khởi tạo. */
long long *FUN_14030e3d0(long long *str, uint64_t n, uint64_t extra,
                         uint64_t fillN, char fillChar);

/* ext: map key compare helper (c540 @6210) — trả bool packed char. */
char FUN_140439ee0(long long *head, const void *target, const void *keyRef);

/* ext: refcount lock helpers (c920 @6403/6406 — Ghidra symbol LOCK/UNLOCK). */
void LOCK(void);
void UNLOCK(void);

/* ext: c920 @6412 — bool gate (UNKNOWN: ngữ cảnh; param_3 lặp 2 lần theo
 * Ghidra listing — artifact có thể). */
bool FUN_140443c20(const void *a, void *holder, const void *b, uint64_t c);

/* ext: c920 @6549 — build tên key từ chuỗi uid + literal
 * "profile_key_name_decrypt_" (0x19 = 25 byte). UNKNOWN: ý nghĩa tham số 2
 * (= 0) — có thể insert-at-pos hoặc assign. */
void *FUN_140443a30(void *str, uint64_t pos, const char *src, size_t n);

/* ext: c920 @6565 — MsvcString ← [beg, end) (itoa digits → string). */
void FUN_14041c8a0(void *dst, const char *beg, const char *end);

/* ext: c920 @6566 — keystore decrypt call (FUN_140440a10 = R1 marker
 * 0x140440a10, định nghĩa trong AndroidKeystore.cpp). Trả bool packed char.
 * UNKNOWN: ý nghĩa 7 tham số (tag = 2). */
longlong FUN_140440a10(void *ctx, int tag, void *a3, void *name,
                      void *tree, void *ct, void *out);

/* ext: c920 @6536 — throw helper (key data size < 0xc). */
void FUN_140313790(void);

/* ext: tree attribute helpers (c920 @6494/6505/6519 — cùng cluster với
 * FUN_140453a30/140453e30 @tail): f720 = set attr từ string, f570 = set
 * attr int, f340 = set attr string theo tag. UNKNOWN: chi tiết tag. */
void *FUN_14047f720(void *tree, void *str, int tag);
void *FUN_14047f570(void *tree, uint64_t tag, uint64_t value);
void *FUN_14047f340(void *tree, uint64_t tag, const void *str);

/* ---- forward decls: hàm có marker nhưng định nghĩa SAU điểm dùng ---- */

/* FUN_140450970 (marker 0x140450970 @src:9467) — profile key
 * "gatekeeper.profile.key" (0x16 byte): */
void *FUN_140450970(void *holder, void *outStr, uint32_t userId);

/* FUN_140453da0 (marker 0x140453da0 @src:11888) — itoa unsigned: */
void *FUN_140453da0(void *dst, uint32_t v);

/* ---- ext: d430 @6848-7206 ---- */

/* ext: d430 @6927 — build gate holder (7 qword) từ pair {owner, ctrl}. */
void FUN_140435b60(void *holder, const void *inPair);

/* ext: d430 @6939 — gate call (holder, str, len, uid) → packed char. */
longlong FUN_140443680(void *holder, const void *str, size_t len,
                       const void *uid);

/* ext: d430 @6976 / banner 140451040 — path/segment joiner: out ← in1
 * (segment ref) + in2 (extra). UNKNOWN: chi tiết tham số. */
void FUN_140433830(void *out, void *in1, void *in2);

/* ext: d430 @6981/7050 — map lookup: holder.find(key, 0, uid) → entry*
 * hoặc 0. UNKNOWN: key struct ({value qword, tag dword} @0x70/0x78 và
 * 0x100/0x108 — con trỏ truyền = &tag; mirror Ghidra). */
void *FUN_1404432e0(void *holder, void *key, int z, void *uid);

/* ext: d430 @7009 — throw (capacity overflow). */
void FUN_1400e7ad0(void);

/* ext: d430 @7112 — build tree từ subtree của entry:
 * FUN_140420760(&treeSlot, *(entry+0x30 → +8), tree, uid) → root. */
void *FUN_140420760(void *treeSlot, void *val, void *tree, void *uid);

/* ext: d430 @7204 — destroy gate holder. */
void FUN_140436f70(void *holder);

/* ---- ext: 08b (db20..e830) ---- */

/* ext: SQLite DB wrapper (db20 @7269/7282/7332/7360/7380) */
void  FUN_140484800(void *db, const void *ownerPair, const void *pathStr);
longlong FUN_140484c70(void *db);
uint64_t FUN_140484540(void *db, const void *sqlStr, void *callbackFunc, int flags);
void *FUN_140484c90(void *db, void *errStrOut);
void  FUN_140483e80(void *db);

/* ext: SHA-512 hash (deb0 @7426-7427, ede0 @8234): outStr ← sha512(inStr) */
MsvcStdString *FUN_1404873b0(void *outStr, const void *inStr);

/* ext: string concat out ← a[0..aLen) + b[0..bLen) (e0b0 @7671, f190 @8396, f980 @8741...) */
void *FUN_140434dc0(void *out, uint64_t unusedTag, const void *refStr,
                    const void *aData, size_t aLen, const void *bData, size_t bLen);

/* ext: string startsWith(str, prefixStr) (e0b0 @7699) */
uint32_t FUN_140482040(const void *str, const void *prefixStr);

/* ext: string split into std::vector<MsvcStdString> by delimiterStr (e0b0 @7745, ec90 @8090) */
void *FUN_140482230(void *outVec, const void *inStrCopy, const void *delimStr);

/* ext: std::vector<MsvcStdString> destructor/clear (e0b0 @7775, e830 @8059, ec90 @8119...) */
void FUN_14030e8b0(void *strVec);

/* ext: std::vector<int32_t>::_Emplace_reallocate (e830 @8007/8050) */
void FUN_1403cb540(void *vec, void *pos, const void *val);

/* ---- ext: 08b (f0b0..0e50) ---- */

/* ext: VoldEncryptedKeyEntry (0xc0 = 6 MsvcStdString) copy-ctor / vector emplace */
void FUN_1403e9f10(void *dst, const void *src);
void FUN_1403e8e20(void *vec, void *pos, const void *val);

/* ext: SpPasswordData (0x118) destructor */
void FUN_1403eac00(void *spData);

/* ext: MsvcStdString grow + append n bytes */
void *FUN_140305a70(void *str, uint64_t growLen, uint64_t unusedTag,
                    const void *src, size_t n);

/* ext: cursor byte advance helper (0e50 @9773/9777) */
void FUN_140e33af0(void *a, void *b);

/* ---- ext: 08c / 08d ---- */

/* ext: MsvcStdString heap dealloc / dtor helpers (1040 @10402/10537) */
void FUN_1400f47c0(void *strObj, void *heapPtr, uint64_t cap);
void FUN_1400f48a0(void *strObj);

/* ext: tree attribute lookup (2ba0 @11250): trả MsvcStdString* theo tag */
MsvcStdString *FUN_14047ed10(void *tree, void *outStr, uint64_t tag, const void *defaultRef);
extern const void *const PTR_143021428;

/* ext: AES-GCM decrypt (2ba0 @11277, 48f0 @12710):
 * outHolder {flag u8@+0x00, plaintext MsvcStdString@+0x08, err MsvcStdString@+0x28} */
void FUN_1404858f0(void *outHolder, int mode, const void *keyStr,
                   const void *ivStr, const void *ctAndTagStr);

/* ext: SP800-108 KDF counter mode (42c0 @12210): outHolder ← KDF(label, context, secret) */
void FUN_140487420(void *outHolder, const void *labelStr,
                   const void *contextStr, const void *secretStr);


namespace androidDecrypt {
namespace support {

/* ============================================================================
 * class CFileBased — INFERRED: layout chỉ chứng kiến qua tham số các hàm
 * range 2 (param_1 mang logger qua vft[1] của *p). UNKNOWN: layout đầy đủ.
 * EVIDENCE: RTTI @src:6079 (androidDecrypt::support::CFileBased) +
 * structs.h §7 (3 alias). Các hàm dưới render dạng free function theo
 * precedent PhysicalCracker.cpp / AndroidDecryptTrustedCoreTee.cpp.
 * ============================================================================ */
class CFileBased;

namespace {

/* ---- helpers nội bộ (không tính marker) ---- */

/* Ghidra idiom logger range 2: fn = (*(*(void**)owner))[1];
 * fn(owner, msgType, msg). INFERRED: vft[1] = log(void*, int, const char*)
 * (QMessageLogger-style — xem skeleton AndroidKeystore.h m_owner layout). */
typedef void (*LogFn)(void *self, int msgType, const char *msg);
inline void logMsg(void *owner, int msgType, const char *msg)
{
    long long *vft = *reinterpret_cast<long long **>(owner);
    reinterpret_cast<LogFn>(vft[1])(owner, msgType, msg);
}

/* Node tree 0x68 byte — _Isnil tại +0x19 (MsvcStdMapHeader comment). */
inline bool isNilNode(long long *node)
{
    return *(unsigned char *)(reinterpret_cast<char *>(node) + 0x19) != 0;
}

/* Ghidra idiom reset MsvcString → rỗng SSO: {qword0..2 = 0, cap = 0xF,
 * byte0 = 0} (vd c920 @6414-6418/6423-6427/6450-6454/6699-6703). */
inline void resetEmptySso(MsvcStdString *s)
{
    memset(s, 0, sizeof(MsvcStdString) - sizeof(uint64_t)); /* 0x18 byte */
    s->capacity = 0xF;
}

/* MSVC move idiom: ptr &= ~0xFF (xóa low byte sau khi move — vd Ghidra
 * 6469/6611/6629/6683/6723). */
inline void *clearLowByte(void *p)
{
    return reinterpret_cast<void *>(
        reinterpret_cast<uintptr_t>(p) & ~static_cast<uintptr_t>(0xFF));
}

/* Trỏ tới data của MsvcString (SSO ≤ 0xF → inline_buf,否则 heap). */
inline const char *msvcStrData(const MsvcStdString *s)
{
    return (s->capacity > 0xF) ? s->u.heap_ptr : s->u.inline_buf;
}

} // namespace

/* ============================================================================
 * Structs suy từ layout Ghidra (offset byte) — đặt trong namespace
 * androidDecrypt::support (external linkage) để CMake /alternatename có thể
 * nối trực tiếp từ AndroidDecrypt.cpp không bị ?A0x... anonymous mangling.
 * ============================================================================ */

/* Holder {tree-map header @+0x00, MsvcString @+0x10} — dtor @FUN_14044ba70,
 * copy @FUN_14044bbc0?? (không — copy của holder này là FUN_14044bca0).
 * INFERRED: tên + vai trò (temporary của FUN_1404542c0, src:12408). */
struct MapStringHolder {
    void *headNode;        /* +0x00 — MsvcStdMapHeader.head_node */
    uint64_t mapSize;     /* +0x08 — MsvcStdMapHeader.size (UNKNOWN) */
    MsvcStdString str;    /* +0x10 */
};

/* Struct 2 MsvcString — clear @FUN_14044baf0:
 *   str A union @+0x08 (size @+0x18, cap @+0x20),
 *   str B union @+0x28 (size @+0x38, cap @+0x40).
 * UNKNOWN: 8 byte @+0x00 (field đầu tiên — có thể ptr/flag). */
struct TwoStringHolder {
    uint64_t field00;     /* +0x00 — UNKNOWN */
    MsvcStdString strA;   /* +0x08 */
    MsvcStdString strB;   /* +0x28 */
};

/* SP-password output struct (param_3 của CFileBased::loadSyntheticPasswordFiles;
 * layout bằng chứng từ FUN_14044bbc0 copy @src:5652-5673 + các offset ghi
 * trong thân hàm banner). INFERRED: tên field. */
struct SpPasswordData {
    int32_t  uid;               /* +0x00 */
    int32_t  passwordType;      /* +0x04 — map: -1→0, 1→8, 2→6, 3→2, 4→4 */
    uint8_t  hasSynthetic;       /* +0x08 */
    uint8_t  hasWeaver;         /* +0x09 */
    /* +0x0A..0x0F padding */
    MsvcStdString handle;      /* +0x10 */
    int64_t  scryptN;           /* +0x30 */
    int64_t  scryptR;           /* +0x38 */
    int64_t  scryptP;           /* +0x40 */
    MsvcStdString str48;       /* +0x48 — UNKNOWN: role (không ghi bởi
                                * .pwd/.spblob parse trong tập carved) */
    MsvcStdString tail;        /* +0x68 */
    int64_t  spHandle;          /* +0x88 */
    MsvcStdString secdiscardable; /* +0x90 */
    uint8_t  version;           /* +0xb0 */
    MsvcStdString strA;        /* +0xb8 — spblob v2/v3 payload */
    MsvcStdString strB;        /* +0xd8 */
    MsvcStdString strC;        /* +0xf8 */
};                               /* sizeof = 0x118 */

/* Struct copy 3 qword + 1 string (FUN_14044bca0 @src:5675):
 *   {u64 @+0x00, u64 @+0x08, u64 @+0x10, MsvcString @+0x18}. */
struct QwordTripleString {
    uint64_t a;                 /* +0x00 */
    uint64_t b;                 /* +0x08 */
    uint64_t c;                 /* +0x10 */
    MsvcStdString str;          /* +0x18 */
};

/* Out-struct của parseSpHandleValue (Ghidra param_1 của FUN_14044bdd0):
 *   +0x00 uint64_t* out   — nơi ghi sp-handle value
 *   +0x08 void* logOwner — logger qua vft[1] (INFERRED: CFileBased*). */
struct SpHandleOut {
    uint64_t *out;
    void *logOwner;
};

/* Row-map node 0x68: key MsvcString @+0x20, value MsvcString @+0x40,
 * tag byte @+0x60 (== 2 khi value là chuỗi số — UNKNOWN discriminant). */
struct RowMapNode {
    long long link00;          /* +0x00 — child/subtree A */
    long long link08;          /* +0x08 — child/subtree B */
    long long link10;          /* +0x10 — child/subtree C */
    uint16_t  flags18;         /* +0x18 — 0x101 khi init; +0x19 = _Isnil */
    MsvcStdString key;         /* +0x20 */
    MsvcStdString value;       /* +0x40 */
    uint64_t    tag60;         /* +0x60 — byte @+0x60 phải == 2 */
};                             /* sizeof = 0x68 */

/* ---- FID Helper @src:5686 (comdat-folded; không tính 155 marker) ---- */

/* [FID Helper | MOBILeditForensic.exe.c:710309]
 * Library Function - Single Match: std::basic_string<>::append(unsigned
 * __int64,char) '::`2'::<lambda_1>::operator()(char*, const char*, uint64,
 * uint64, char) — Visual Studio 2019 Release. */
namespace {
void appendFillLambda(char *dst, const char *src, uint64_t n, uint64_t fill,
                     char fillChar)
{
    memcpy(dst, src, n);
    memset(dst + n, (int)fillChar, fill);
    (dst + n)[fill] = '\0';
}
} // namespace

/* ============================================================================
 * [VA: 0x14044ba70 | MOBILeditForensic.exe.c:710194 | FUN_14044ba70]
 * Reconstructed: androidDecrypt::support::mapStringHolderDtor
 *                (INFERRED — destructor của MapStringHolder; không alias)
 * Original unit: CFileBased.cpp (range 2 — dải VA, §4.2; không có logger
 *                literal trong thân hàm)
 * Ghidra 5576-5600: free buffer SSO/heap của str @+0x10 → reset size/cap/
 *                flag → clear tree head_node @+0x00 (FUN_1403e9060) →
 *                free head node.
 * ============================================================================ */
void mapStringHolderDtor(MapStringHolder *self)
{
    /* Ghidra 5583-5593: cap > 0xF → heap buffer; MSVC _free debug-block
     * check idiom (0xfff/0x1f guards → _invalid_parameter_noinfo_noreturn)
     * fold thành operator delete. */
    if (self->str.capacity > 0xF)
        thunk_FUN_140e3676c(self->str.u.heap_ptr);

    /* Ghidra 5594-5596: reset về rỗng SSO. */
    self->str.size = 0;
    self->str.capacity = 0xF;
    *(unsigned char *)&self->str.u = 0;

    /* Ghidra 5597-5598: clear tree (root at byte +8 == qword [1]) + free head node. */
    FUN_1403e9060(self, self,
                  reinterpret_cast<long long *>(self->headNode)[1]);
    thunk_FUN_140e3676c(self->headNode);
}

/* ============================================================================
 * [VA: 0x14044baf0 | MOBILeditForensic.exe.c:710221 | FUN_14044baf0]
 * Reconstructed: androidDecrypt::support::clearTwoStrings
 *                (INFERRED — reset 2 MsvcString @+0x08 và @+0x28)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 5602-5636: giải phóng + reset strB trước, rồi strA. Hai label
 *                LAB_14044bb95 chia sẻ _invalid_parameter_noinfo_noreturn
 *                (artifact render — fold vào comment).
 * ============================================================================ */
void clearTwoStrings(TwoStringHolder *self)
{
    /* Ghidra 5609-5619: strB (@+0x28). */
    if (self->strB.capacity > 0xF)
        thunk_FUN_140e3676c(self->strB.u.heap_ptr);
    self->strB.size = 0;
    self->strB.capacity = 0xF;
    *(unsigned char *)&self->strB.u = 0;

    /* Ghidra 5620-5634: strA (@+0x08). */
    if (self->strA.capacity > 0xF)
        thunk_FUN_140e3676c(self->strA.u.heap_ptr);
    self->strA.size = 0;
    self->strA.capacity = 0xF;
    *(unsigned char *)&self->strA.u = 0;
}

/* ============================================================================
 * [VA: 0x14044bba0 | MOBILeditForensic.exe.c:710258 | FUN_14044bba0]
 * Reconstructed: androidDecrypt::support::assignCString
 *                (INFERRED — strlen + assign n bytes)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 5638-5650: do-while strlen → FUN_140295800(dst, src, n).
 * ============================================================================ */
void assignCString(MsvcStdString *dst, const char *src)
{
    size_t n = 0;
    /* Ghidra 5644-5647: strlen thủ công (do-while). */
    while (src[n] != '\0')
        n++;
    FUN_140295800(dst, src, n);   /* ext: assign n bytes */
}

/* ============================================================================
 * [VA: 0x14044bbc0 | MOBILeditForensic.exe.c:710273 | FUN_14044bbc0]
 * Reconstructed: androidDecrypt::support::copySpPasswordData
 *                (INFERRED — field-by-field copy của SpPasswordData 0x118)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Evidence:      offset byte trong FUN_14044bdd0/140451040 (+0x88 spHandle,
 *                +0x90 secdiscardable, +0xb0 version...). Ghidra 5652-5673.
 * ============================================================================ */
SpPasswordData *copySpPasswordData(SpPasswordData *dst,
                                   const SpPasswordData *src)
{
    /* Ghidra 5656-5659: uid / passwordType / hasSynthetic / hasWeaver. */
    dst->uid = src->uid;
    dst->passwordType = src->passwordType;
    dst->hasSynthetic = src->hasSynthetic;
    dst->hasWeaver = src->hasWeaver;

    /* Ghidra 5660: FUN_14030e920 — string copy-assign handle (+0x10). */
    FUN_14030e920(&dst->handle, &src->handle);

    /* Ghidra 5661-5663: scrypt N/R/P (+0x30/+0x38/+0x40). */
    dst->scryptN = src->scryptN;
    dst->scryptR = src->scryptR;
    dst->scryptP = src->scryptP;

    /* Ghidra 5664-5665: str48 (+0x48) / tail (+0x68). */
    FUN_14030e920(&dst->str48, &src->str48);
    FUN_14030e920(&dst->tail, &src->tail);

    /* Ghidra 5666: spHandle i64 (+0x88). */
    dst->spHandle = src->spHandle;

    /* Ghidra 5667: secdiscardable (+0x90). */
    FUN_14030e920(&dst->secdiscardable, &src->secdiscardable);

    /* Ghidra 5668: version byte (+0xb0). */
    dst->version = src->version;

    /* Ghidra 5669-5671: strA (+0xb8) / strB (+0xd8) / strC (+0xf8). */
    FUN_14030e920(&dst->strA, &src->strA);
    FUN_14030e920(&dst->strB, &src->strB);
    FUN_14030e920(&dst->strC, &src->strC);
    return dst;
}

/* ============================================================================
 * [VA: 0x14044bca0 | MOBILeditForensic.exe.c:710297 | FUN_14044bca0]
 * Reconstructed: androidDecrypt::support::copyQwordTripleString
 *                (INFERRED — copy {u64,u64,u64,MsvcString@+0x18})
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 5675-5684: 3 qword + FUN_14030e920 string @+0x18.
 * ============================================================================ */
QwordTripleString *copyQwordTripleString(QwordTripleString *dst,
                                         const QwordTripleString *src)
{
    dst->a = src->a;                    /* Ghidra 5679 */
    dst->b = src->b;                    /* Ghidra 5680 */
    dst->c = src->c;                    /* Ghidra 5681 */
    FUN_14030e920(&dst->str, &src->str); /* Ghidra 5682 */
    return dst;
}

/* ============================================================================
 * [VA: 0x14044bd40 | MOBILeditForensic.exe.c:710333 | FUN_14044bd40]
 * Reconstructed: androidDecrypt::support::stoiHelper
 *                (INFERRED — std::stoi semantics trên MsvcString)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 5709-5733: errno=0 → strtol(base 10) → ERANGE(0x22) →
 *                _Xout_of_range("stoi argument out of range"); begin==end →
 *                _Xinvalid_argument("invalid stoi argument").
 * UNKNOWN: param_1 không dùng trong render (dead). Return = CONCAT31(...,1)
 *          — bit0 = 1, phần trên noise ⇒ render return 1.
 * ============================================================================ */
int32_t stoiHelper(void *unusedParam1, const MsvcStdString *str,
                   int64_t *out)
{
    int *err = _errno();
    const char *data = msvcStrData(str);   /* Ghidra 5718: SSO check @+0x18 */
    char *end;

    *err = 0;                               /* Ghidra 5721 */
    int64_t value = strtol(data, &end, 10); /* Ghidra 5722 */
    if (end != data) {                      /* Ghidra 5723 */
        if (*err != 0x22 /* ERANGE */) {
            *out = value;                   /* Ghidra 5725 */
            return 1;                       /* Ghidra 5726: CONCAT31 noise */
        }
        /* WARNING: Subroutine does not return */
        std::_Xout_of_range("stoi argument out of range");
    }
    /* WARNING: Subroutine does not return */
    std::_Xinvalid_argument("invalid stoi argument");
    return 0;
}

/* ============================================================================
 * [VA: 0x14044bdd0 | MOBILeditForensic.exe.c:710360 | FUN_14044bdd0]
 * Reconstructed: androidDecrypt::support::parseSpHandleValue
 *                (INFERRED — lower_bound("value") trong row-map + stoull)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Evidence:      log "Found sp-handle value: %.16llx" (QtMsgType 0 = qDebug);
 *                throw "invalid map<K, T> key". Ghidra 5735-5869.
 * INFERRED:      map = row của "SELECT value FROM locksettings WHERE
 *                name='sp-handle' and user=..." (FUN_14044db20).
 * ============================================================================ */
void parseSpHandleValue(SpHandleOut *outStruct, void *unusedParam2,
                       MsvcStdMapHeader *map, int64_t logCtx)
{
    /* Ghidra 5763-5767: "value" packed LE (local_58 = 0x65756c6176). */
    static const char kValueKey[] = "value";

    /* Ghidra 5768-5808: tree walk từ head[+0x08] (root). Node 0x68:
     * key MsvcString @+0x20 (data@+0x20, size@+0x30, cap@+0x38), value
     * MsvcString @+0x40, _Isnil byte @+0x19. Nhánh: key < "value" →
     * child @+0x10 (lastGE giữ nguyên); key ≥ "value" → lastGE = cur,
     * child @+0x00. So sánh = memcmp(key, "value", min(klen,5)) + quy tắc
     * klen<5 → less, klen>5 && prefix-equal → greater.
     * INFERRED: lower_bound("value") trên std::map<MsvcString, ...>. */
    long long *head = reinterpret_cast<long long *>(map->head_node);
    long long *cur = reinterpret_cast<long long *>(head[1]);
    long long *lastGE = head;                /* Ghidra: puVar4 */
    while (!isNilNode(cur)) {
        RowMapNode *n = reinterpret_cast<RowMapNode *>(cur);
        const char *kd = msvcStrData(&n->key);
        uint64_t klen = n->key.size;
        uint64_t cmpLen = (klen < 5) ? klen : 5;
        int cmp = memcmp(kd, kValueKey, cmpLen);
        bool less = (cmp < 0) || (cmp == 0 && klen < 5);
        if (!less) {
            lastGE = cur;                    /* Ghidra 5805 (nhánh ≥) */
            cur = reinterpret_cast<long long *>(n->link00);
        } else {
            cur = reinterpret_cast<long long *>(n->link10); /* Ghidra 5802-5806 */
        }
    }

    /* Ghidra 5809 + 5866-5868: không gặp node ≥ → throw. */
    if (isNilNode(lastGE)) {
        /* WARNING: Subroutine does not return */
        std::_Xout_of_range("invalid map<K, T> key");
    }

    /* Ghidra 5810-5834: equality re-check tại lastGE (memcmp "value" vs
     * key, min(klen,5)): process khi cmp > 0, hoặc cmp == 0 && klen ≤ 5;
     * ngược lại → destroy map, return (không ghi). */
    RowMapNode *found = reinterpret_cast<RowMapNode *>(lastGE);
    const char *kd = msvcStrData(&found->key);
    uint64_t klen = found->key.size;
    uint64_t cmpLen = (klen < 5) ? klen : 5;
    int cmp = memcmp(kValueKey, kd, cmpLen);
    bool processValue = (cmp > 0) || (cmp == 0 && klen <= 5);

    if (processValue) {
        /* Ghidra 5836-5839: value @node+0x40; byte tag @node+0x60 phải
         * == 2,否则 value = 0 (bỏ qua). UNKNOWN: discriminant của tag. */
        if (static_cast<uint8_t>(found->tag60) == 2) {
            /* Ghidra 5840-5854: stoull — errno=0, ERANGE(0x22) →
             * _Xout_of_range("stoull argument out of range"); begin==end →
             * _Xinvalid_argument("invalid stoull argument"). */
            const MsvcStdString *val = &found->value;
            const char *vd = msvcStrData(val);
            char *end;
            int *err = _errno();
            *err = 0;
            unsigned long long v = strtoull(vd, &end, 10);
            if (vd == end) {
                /* WARNING: Subroutine does not return */
                std::_Xinvalid_argument("invalid stoull argument");
            }
            if (*err == 0x22 /* ERANGE */) {
                /* WARNING: Subroutine does not return */
                std::_Xout_of_range("stoull argument out of range");
            }

            /* Ghidra 5855: ghi sp-handle. */
            *outStruct->out = (uint64_t)v;

            /* Ghidra 5856-5860: log — QtMsgType 0 = qDebug. */
            MsvcStdString msgSlot = {};
            const char *msg = reinterpret_cast<const char *>(
                FUN_140482120(&msgSlot, "Found sp-handle value: %.16llx",
                              (int64_t)v, logCtx));
            logMsg(*reinterpret_cast<void **>(outStruct->logOwner), 0, msg);
            if (msgSlot.capacity > 0xF)
                thunk_FUN_140e3676c(msgSlot.u.heap_ptr);
        }
    }

    /* Ghidra 5862-5863: destroy map — tree clear (root at byte +8 == qword [1]) + free head node. */
    FUN_1404219c0(map, map,
                 reinterpret_cast<long long *>(map->head_node)[1]);
    thunk_FUN_140e3676c(map->head_node);
}

/* ============================================================================
 * [VA: 0x14044bff0 | MOBILeditForensic.exe.c:710497 | FUN_14044bff0]
 * Reconstructed: androidDecrypt::support::readCountedBytes
 *                (INFERRED — đọc n byte từ cursor vào MsvcString, advance)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 5871-5920: range-check [begin, begin+n] ⊆ [begin, end] → temp
 *                MsvcString ← n byte (FUN_1400ff800) → copy sang dst
 *                (FUN_14030e920) → free temp heap → cursor += n → true;
 *                hụt range → false (return pvVar3 & ~0xFF — bit0 = 0).
 * ============================================================================ */
bool readCountedBytes(MsvcStdVectorBytes *cursor, MsvcStdString *dst,
                     size_t n)
{
    /* Ghidra 5889-5892: n == 0 hoặc begin+n > end → false. */
    if (n == 0)
        return false;
    char *begin = reinterpret_cast<char *>(cursor->begin);
    char *stop = reinterpret_cast<char *>(cursor->end);
    if (begin + n > stop)
        return false;

    /* Ghidra 5893-5903: temp MsvcString ← [begin, begin+n). */
    MsvcStdString tmp;
    tmp.u.heap_ptr = nullptr;
    tmp.size = 0;
    tmp.capacity = 0;
    FUN_1400ff800(&tmp, begin, n);           /* ext: assign n bytes */

    /* Ghidra 5904: copy temp → dst. INFERRED: copy-assign. */
    FUN_14030e920(dst, &tmp);

    /* Ghidra 5905-5914: free temp heap (cap > 0xF). */
    if (tmp.capacity > 0xF)
        thunk_FUN_140e3676c(tmp.u.heap_ptr);

    /* Ghidra 5915: advance cursor. */
    cursor->begin = reinterpret_cast<uint8_t *>(begin + n);
    return true;                              /* Ghidra 5916: CONCAT71(...,1) */
}

/* ============================================================================
 * [VA: 0x14044c0d0 | MOBILeditForensic.exe.c:710549 | FUN_14044c0d0]
 * Reconstructed: androidDecrypt::support::appendStringToBuffer
 *                (INFERRED — append nội dung MsvcString src vào dst)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 5922-5934: SSO check (cap@+0x18) → FUN_1403137b0(dst, data, size).
 * ============================================================================ */
void appendStringToBuffer(MsvcStdString *dst, const MsvcStdString *src)
{
    const char *data = msvcStrData(src);     /* Ghidra 5929-5931 */
    FUN_1403137b0(dst, data, src->size);     /* Ghidra 5932: ext append */
}

/* ============================================================================
 * [VA: 0x14044c0f0 | MOBILeditForensic.exe.c:710564 | FUN_14044c0f0]
 * Reconstructed: androidDecrypt::support::releaseElementIfOwned
 *                (INFERRED — element dtor + conditional operator delete)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 5936-5945: FUN_1403ea9f0(elem) → nếu (flags & 1) → delete elem.
 * ============================================================================ */
long long *releaseElementIfOwned(long long *elem, uint32_t flags)
{
    FUN_1403ea9f0(reinterpret_cast<long long>(elem)); /* ext: element dtor (5940) */
    if ((flags & 1) != 0)                    /* Ghidra 5941: ownership bit */
        thunk_FUN_140e3676c(elem);
    return elem;
}

/* ============================================================================
 * [VA: 0x14044c180 | MOBILeditForensic.exe.c:710576 | FUN_14044c180]
 * Reconstructed: androidDecrypt::support::lambdaCopyNoAlloc
 *                (INFERRED — copy std::_Func_impl_no_alloc<>)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Evidence:      cùng cluster lambda với FUN_14044c350/c390 (RTTI @6079 —
 *                CFileBased::findSyntheticPasswordHandle::__l6::<lambda_1>).
 * Ghidra 5947-5958: dst.vft = _Func_impl_no_alloc<>::vftable; dst[1..2] =
 *                src[+0x08/+0x10] (2 capture qword).
 * ============================================================================ */
void lambdaCopyNoAlloc(void *dstImpl, const void *srcLambda)
{
    const long long *src = reinterpret_cast<const long long *>(srcLambda);
    long long *dst = reinterpret_cast<long long *>(dstImpl);
    dst[0] = reinterpret_cast<long long>(std__Func_impl_no_alloc_vftable);
    dst[1] = src[1];                          /* Ghidra 5955: capture @+0x08 */
    dst[2] = src[2];                          /* Ghidra 5954/5956: @+0x10 */
}

/* ============================================================================
 * [VA: 0x14044c1a0 | MOBILeditForensic.exe.c:710590 | FUN_14044c1a0]
 * Reconstructed: androidDecrypt::support::conditionalDelete
 *                (INFERRED — delete block nếu flag ≠ 0)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 5960-5969.
 * ============================================================================ */
void conditionalDelete(void *block, unsigned char owned)
{
    if (owned != '\0')                        /* Ghidra 5964 */
        thunk_FUN_140e3676c(block);
}

/* ============================================================================
 * [VA: 0x14044c1b0 | MOBILeditForensic.exe.c:710602 | FUN_14044c1b0]
 * Reconstructed: androidDecrypt::support::spHandleLookupLambda
 *                (INFERRED — lambda trong cluster findSyntheticPasswordHandle;
 *                dựng temp map-head rồi gọi parseSpHandleValue)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 5971-6024:
 *   - alloc head 0x68 (FUN_140e361a4); self-link +0x00/+0x08/+0x10;
 *     flags u16 @+0x18 = 0x101 (+0x19 = _Isnil).
 *   - FUN_140420610(&head, srcHead[+0x08], head, ctx) — ext tree link
 *     helper; kết quả → head[+0x08] (root).
 *   - head[+0x00] = leftmost (follow link00), head[+0x10] = rightmost
 *     (follow link10); root nil → self-link cả hai.
 *   - FUN_14044bdd0(param_1+8, *param_2, &head, param_4).
 * UNKNOWN: local_20 = param_3[1] (size) — dead store; param_1 layout
 *          (SpHandleOut nằm tại byte +0x40 của param_1).
 * ============================================================================ */
void spHandleLookupLambda(void *param1, void *param2,
                         MsvcStdMapHeader *param3, int64_t param4)
{
    /* Ghidra 5990-5994: alloc head 0x68 + self-link + flags 0x101. */
    long long *head = reinterpret_cast<long long *>(FUN_140e361a4(0x68));
    head[0] = reinterpret_cast<long long>(head);
    head[1] = reinterpret_cast<long long>(head);
    head[2] = reinterpret_cast<long long>(head);
    *reinterpret_cast<uint16_t *>(head + 3) = 0x101;

    /* Ghidra 5995-5997: root = FUN_140420610(&head, srcRoot, head, ctx). */
    long long *srcHead = reinterpret_cast<long long *>(param3->head_node);
    head[1] = reinterpret_cast<long long>(
        FUN_140420610(&head, reinterpret_cast<long long *>(srcHead[1]), head, param4));
    /* Ghidra 5997: local_20 = param_3[1] — dead store (noise). */

    long long *root = reinterpret_cast<long long *>(head[1]);
    if (!isNilNode(root)) {
        /* Ghidra 5998-6007: head[0] = leftmost — follow link00 tới nil. */
        long long *p = root;
        long long *q = reinterpret_cast<long long *>(root[0]);
        if (!isNilNode(q)) {
            while (!isNilNode(reinterpret_cast<long long *>(q[0]))) { /* Ghidra 6003 */
                p = q;                       /* Ghidra 6004 */
                q = reinterpret_cast<long long *>(q[0]); /* Ghidra 6005 */
            }
            p = q;                           /* Ghidra 6004-6005 iteration cuối */
        }
        head[0] = reinterpret_cast<long long>(p);

        /* Ghidra 6008-6016: head[2] = rightmost — follow link10 tới nil. */
        long long *r = root;
        long long *rs = reinterpret_cast<long long *>(root[2]);
        long long *rlast = root;
        if (!isNilNode(rs)) {
            while (!isNilNode(reinterpret_cast<long long *>(rs[2]))) { /* Ghidra 6012 */
                rlast = rs;                 /* Ghidra 6013 */
                rs = reinterpret_cast<long long *>(rs[2]); /* Ghidra 6014 */
            }
            rlast = rs;
        }
        head[2] = reinterpret_cast<long long>(rlast);
        (void)r;
    } else {
        /* Ghidra 6018-6021: root nil → self-link. */
        head[0] = reinterpret_cast<long long>(head);
        head[2] = reinterpret_cast<long long>(head);
    }

    /* Ghidra 6022: parseSpHandleValue(param_1+0x40, *param_2, &head, ctx). */
    parseSpHandleValue(reinterpret_cast<SpHandleOut *>(
                           reinterpret_cast<char *>(param1) + 0x40),
                       *reinterpret_cast<void **>(param2),
                       reinterpret_cast<MsvcStdMapHeader *>(&head), param4);
}

/* ============================================================================
 * [VA: 0x14044c2b0 | MOBILeditForensic.exe.c:710658 | FUN_14044c2b0]
 * Reconstructed: androidDecrypt::support::stringEquals
 *                (INFERRED — so sánh 2 MsvcString: size khác → false;
 *                size bằng → memcmp; size 0 → true)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 6027-6053: data ptr qua SSO check cap@+0x18 (param[3] > 0xF);
 *                *psVar1 = size của param_2 (+0x10); return pack bool vào
 *                low byte (CONCAT71 noise — high bits giữ size>>8).
 * ============================================================================ */
bool stringEquals(const MsvcStdString *a, const MsvcStdString *b)
{
    /* Ghidra 6036-6043: resolve data pointer cả hai (SSO ≤ 0xF → inline). */
    const char *db = (b->capacity > 0xF) ? b->u.heap_ptr : b->u.inline_buf;
    const char *da = (a->capacity > 0xF) ? a->u.heap_ptr : a->u.inline_buf;
    uint64_t sizeB = b->size;      /* Ghidra: *psVar1 */
    uint64_t sizeA = a->size;

    if (sizeA != sizeB)                       /* Ghidra 6045-6047 */
        return false;
    if (sizeA == 0)                           /* Ghidra 6048-6050 */
        return true;
    return memcmp(da, db, sizeA) == 0;         /* Ghidra 6051-6052 */
}

/* ============================================================================
 * [VA: 0x14044c300 | MOBILeditForensic.exe.c:710688 | FUN_14044c300]
 * Reconstructed: androidDecrypt::support::returnPtrPlus8
 *                (INFERRED — trả con trỏ + 8 byte; có thể là cursor advance
 *                của buffer parse hoặc field accessor. UNKNOWN: ngữ cảnh dùng.)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 6056-6060: return param_1 + 8.
 * ============================================================================ */
char *returnPtrPlus8(char *p)
{
    return p + 8;
}

/* ============================================================================
 * [VA: 0x14044c350 | MOBILeditForensic.exe.c:710696 | FUN_14044c350]
 * Reconstructed: androidDecrypt::support::lambdaCopyNoAllocRet
 *                (INFERRED — copy std::_Func_impl_no_alloc<> có return dst;
 *                cùng cluster lambda với FUN_14044c180 + RTTI @6079)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 6063-6073: dst.vft = _Func_impl_no_alloc<>::vftable; dst[+0x08] ←
 *                src[+0x08]; dst[+0x10] ← src[+0x10]; return dst.
 * ============================================================================ */
void *lambdaCopyNoAllocRet(void *dst, const void *src)
{
    const long long *s = reinterpret_cast<const long long *>(src);
    long long *d = reinterpret_cast<long long *>(dst);
    d[0] = reinterpret_cast<long long>(std__Func_impl_no_alloc_vftable);
    d[1] = s[1];                              /* Ghidra 6070 */
    d[2] = s[2];                              /* Ghidra 6069 + 6071 */
    return dst;
}

/* ============================================================================
 * [VA: 0x14044c390 | MOBILeditForensic.exe.c:710710 | FUN_14044c390]
 * Reconstructed: androidDecrypt::support::lambdaRttiDescriptor
 *                (INFERRED — accessor trả RTTI TypeDescriptor của lambda_1;
 *                EVIDENCE quan trọng nhất của namespace + tên method:
 *                "androidDecrypt::support::CFileBased::findSyntheticPasswordHandle
 *                 (unsigned_int)const::__l6::<lambda_1>::RTTI_Type_Descriptor")
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 6076-6081: return &<TypeDescriptor>.
 * ============================================================================ */
const void *lambdaRttiDescriptor(void)
{
    return &lambdaRttiTypeDescriptorObj;
}

/* ============================================================================
 * [VA: 0x14044c3e0 | MOBILeditForensic.exe.c:710719 | FUN_14044c3e0]
 * Reconstructed: androidDecrypt::support::newKeyEntryArray
 *                (INFERRED — allocator mảng vector phần tử 0xC0 = KeyDirEntry
 *                kiểu FUN_14044f980 (version/secdiscardable/stretching/salt/
 *                encrypted_key/keymaster_key_blob = 0xA0+0x20 = 0xC0);
 *                idiom MSVC vector-alloc: bytes+0x27, align 32, lưu raw
 *                block ptr tại -8)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 6084-6113: count ≥ 0x155555555555556 → FUN_1400eab20 (throw);
 *                bytes = count*0xC0; bytes == 0 → null; bytes < 0x1000 →
 *                operator new thuần; ngược lại: alloc bytes+0x27,
 *                adj = (raw+0x27) & ~0x1F, *(adj-8) = raw; raw == 0 →
 *                _invalid_parameter_noinfo_noreturn.
 * ============================================================================ */
void *newKeyEntryArray(uint64_t count)
{
    if (count < 0x155555555555556ULL) {
        size_t bytes = (size_t)(count * 0xC0);
        if (bytes == 0)
            return nullptr;                          /* Ghidra 6093-6094 */
        if (bytes < 0x1000)
            return FUN_140e361a4(bytes);             /* Ghidra 6096-6098 */
        if (bytes < bytes + 0x27) {                  /* Ghidra 6100: overflow guard */
            char *raw = reinterpret_cast<char *>(FUN_140e361a4(bytes + 0x27));
            if (raw != nullptr) {
                char *adj = reinterpret_cast<char *>(
                    (reinterpret_cast<uintptr_t>(raw) + 0x27) &
                    static_cast<uintptr_t>(~0x1F)); /* Ghidra 6103 */
                *reinterpret_cast<char **>(adj - 8) = raw;  /* Ghidra 6104 */
                return adj;
            }
            /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();   /* Ghidra 6107-6108 */
        }
    }
    FUN_1400eab20();   /* ext: throw — Ghidra 6111-6112 */
    return nullptr;
}

/* ============================================================================
 * [VA: 0x14044c450 | MOBILeditForensic.exe.c:710752 | FUN_14044c450]
 * Reconstructed: androidDecrypt::support::stringAppendFill
 *                (INFERRED — std::string::append(size_type n, char c))
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 6116-6136: fast-path khi n ≤ (capacity - size): size += n;
 *                memset(data+oldSize, c, n); data[oldSize+n] = 0 (NUL);
 *                miss → FUN_14030e3d0(dst, n, artifact, n, c) (grow + fill).
 * ============================================================================ */
MsvcStdString *stringAppendFill(MsvcStdString *dst, uint64_t n, char fillChar)
{
    uint64_t oldSize = dst->size;                    /* Ghidra 6123 */
    if (n <= dst->capacity - oldSize) {               /* Ghidra 6124 */
        char *data;
        if (dst->capacity > 0xF)                      /* Ghidra 6127-6129: SSO */
            data = dst->u.heap_ptr;
        else
            data = dst->u.inline_buf;
        memset(data + oldSize, static_cast<int>(fillChar), n);  /* Ghidra 6130 */
        data[oldSize + n] = '\0';                     /* Ghidra 6131 */
        dst->size = oldSize + n;                      /* Ghidra 6125 */
        return dst;
    }
    /* Ghidra 6134: grow buffer + fill n byte (tham số 3 = artifact Ghidra). */
    return reinterpret_cast<MsvcStdString *>(
        FUN_14030e3d0(reinterpret_cast<long long *>(dst), n, 0,
                      n, fillChar));
}

/* ============================================================================
 * [VA: 0x14044c4e0 | MOBILeditForensic.exe.c:710776 | FUN_14044c4e0]
 * Reconstructed: androidDecrypt::support::fillNBytes
 *                (INFERRED — memset wrapper: fill n byte đầu của block;
 *                n == 0 → no-op. Có thể là vector fill/assign. UNKNOWN:
 *                kiểu phần tửdst.)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 6139-6146.
 * ============================================================================ */
void *fillNBytes(void *dst, size_t n, unsigned char value)
{
    if (n != 0)
        memset(dst, value, n);                        /* Ghidra 6142-6144 */
    return dst;                                       /* Ghidra 6145 */
}

/* ============================================================================
 * [VA: 0x14044c540 | MOBILeditForensic.exe.c:710787 | FUN_14044c540]
 * Reconstructed: androidDecrypt::support::mapFindValue
 *                (INFERRED — std::map<MsvcString, MsvcString>::find:
 *                lower_bound walk + equality re-check; return &value
 *                (@node+0x40) hoặc throw "invalid map<K, T> key")
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Evidence:      throw string @6214; walk memcmp min(klen,tlen) cùng idiom
 *                với parseSpHandleValue (FUN_14044bdd0).
 * Ghidra 6149-6215:
 *   - head = *param_1 (map->head_node); root = head[1]; candidate = head.
 *   - vòng: data key @node+0x20 (SSO check cap @node+0x38), keySize
 *     @node+0x30, target size param_2[2]; memcmp(puVar7, _Buf2, _Size):
 *       cmp < 0 → phải (node+0x10);
 *       cmp > 0 → candidate = node, trái (node+0x00);
 *       cmp == 0: key dài hơn target → candidate + trái; key ngắn hơn →
 *         phải; bằng hẵn → candidate = node + trái (lower_bound semantics —
 *         tiếp tục tìm bản ghi đầu tiên trong nhóm trùng).
 *   - hết node: candidate ≠ nil && FUN_140439ee0(map, target, &key) == 0
 *     → return &candidate->value; else throw.
 * ============================================================================ */
MsvcStdString *mapFindValue(MsvcStdMapHeader *map, const MsvcStdString *target)
{
    RowMapNode *head = reinterpret_cast<RowMapNode *>(map->head_node);
    RowMapNode *cur = reinterpret_cast<RowMapNode *>(head->link08); /* root */
    RowMapNode *candidate = head;               /* Ghidra 6164: puVar9 */

    while (!isNilNode(reinterpret_cast<long long *>(cur))) {  /* Ghidra 6165 */
        const char *kd = msvcStrData(&cur->key);              /* 6170-6178 */
        uint64_t klen = cur->key.size;
        uint64_t tlen = target->size;
        uint64_t cmpLen = (klen < tlen) ? klen : tlen;        /* 6179-6182 */
        int cmp = memcmp(kd, msvcStrData(target), cmpLen);    /* 6183 */
        int dir;                                             /* Ghidra cVar4 */
        if (cmp == 0) {
            if (klen < tlen)      dir = -1;                   /* 6185-6187 */
            else if (tlen < klen) dir = 1;                     /* 6189 → 6199 */
            else                  dir = 0;                     /* fall-through 6190 */
        } else {
            dir = (cmp < 0) ? -1 : 1;                          /* 6195-6200 */
        }
        if (dir == -1) {
            cur = reinterpret_cast<RowMapNode *>(cur->link10);  /* 6204: phải */
        } else {
            candidate = cur;                                    /* 6192 */
            cur = reinterpret_cast<RowMapNode *>(cur->link00);  /* 6191: trái */
        }
        /* Ghidra 6206-6207: puVar8 = puVar7; while nil-byte @child+0x19. */
    }

    /* Ghidra 6209-6211: candidate khác nil && key bằng target → &value. */
    if (!isNilNode(reinterpret_cast<long long *>(candidate)) &&
        FUN_140439ee0(reinterpret_cast<long long *>(map), target,
                      &candidate->key) == 0) {
        return &candidate->value;                              /* puVar9+8 qword */
    }
    /* WARNING: Subroutine does not return */
    std::_Xout_of_range("invalid map<K, T> key");              /* 6213-6214 */
    return nullptr;
}

/* ============================================================================
 * [VA: 0x14044c680 | MOBILeditForensic.exe.c:710857 | FUN_14044c680]
 * Reconstructed: androidDecrypt::support::deriveScryptOrDefaultKey
 *                (INFERRED — pwd rỗng → "default-password" zero-padded tới
 *                0x20 byte (move ra out); pwd ≠ rỗng → scrypt FUN_140486e10
 *                (pwd, salt, saltLen, N, r) ra 0x20 byte key; fail → 2 log
 *                qCritical + out rỗng SSO)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Evidence:      literal "default-password" (6259-6260); "scrypt failure: %s"
 *                (6301); "scrypt pwd %s salt %s N %u, r %u, p %u" (6312);
 *                logger vft[1] type 3 = qCritical.
 * Ghidra 6221-6336: param_1 = holder logger (*p = owner, 6295); param_2 =
 *                out MsvcString; param_3 = pwd MsvcString (size @+0x10);
 *                param_4 = ScryptInput {saltLen u64@0, N u32@8, r u32@0x10,
 *                p u32@0x14 (UNKNOWN — chỉ thấy trong fmt), salt[]@0x18}.
 *                Holder scrypt = TwoStringHolder: flag byte @+0x00 (6294),
 *                key @strA (+0x08), error-msg @strB (+0x28); clear @6333
 *                = clearTwoStrings (FUN_14044baf0).
 * ============================================================================ */
struct ScryptInput {
    int64_t       scryptN;   /* +0x00 */
    int64_t       scryptR;   /* +0x08 */
    int64_t       scryptP;   /* +0x10 */
    MsvcStdString salt;      /* +0x18 */
};

MsvcStdString *deriveScryptOrDefaultKey(void *loggerHolder, MsvcStdString *out,
                                        const MsvcStdString *pwd,
                                        const ScryptInput *params)
{
    if (pwd->size == 0) {
        /* ---- Ghidra 6249-6289: pwd rỗng → "default-password" + pad ---- */
        MsvcStdString tmp;                       /* local_d0..local_b8 */
        memset(&tmp, 0, sizeof(MsvcStdString));   /* Ghidra 6250-6253 */
        size_t n = 0;
        while ("default-password"[n] != '\0')     /* Ghidra 6255-6259: strlen */
            n++;
        FUN_1400ff800(&tmp, "default-password", n);  /* Ghidra 6260 */

        uint64_t oldSize = tmp.size;             /* Ghidra 6261: uVar4 */
        if (oldSize < 0x20) {                     /* Ghidra 6262 */
            uint64_t fill = 0x20 - oldSize;
            if (tmp.capacity - oldSize < fill) {  /* Ghidra 6264 */
                /* ext: grow + fill '\0' (tham số 3 = artifact local_108). */
                FUN_14030e3d0(reinterpret_cast<long long *>(&tmp), fill,
                             0, fill, '\0');      /* Ghidra 6265 */
            } else {
                /* Ghidra 6268-6275: size := 0x20; memset phần dư; NUL cuối. */
                tmp.size = 0x20;                   /* Ghidra 6268: local_c0 */
                char *data = (tmp.capacity > 0xF)
                           ? reinterpret_cast<char *>(tmp.u.heap_ptr)
                           : tmp.u.inline_buf;      /* Ghidra 6269-6272 */
                memset(data + oldSize, 0, (size_t)fill);   /* Ghidra 6273 */
                data[oldSize + (size_t)fill] = '\0';       /* Ghidra 6274 */
            }
        } else {
            /* Ghidra 6277-6284: truncate size về 0x20 + NUL tại [0x20].
             * (Dead path với "default-password" dài 16 — giữ trung thành.) */
            tmp.size = 0x20;                       /* Ghidra 6278 */
            char *data = (tmp.capacity > 0xF)
                       ? reinterpret_cast<char *>(tmp.u.heap_ptr)
                       : tmp.u.inline_buf;          /* Ghidra 6279-6282 */
            data[0x20] = '\0';                      /* Ghidra 6283 */
        }
        /* Ghidra 6285-6288: MOVE 4 qword (heap ptr, inline 8..15, size, cap)
         * → param_2. */
        memcpy(out, &tmp, sizeof(MsvcStdString));
        return out;                                /* Ghidra 6335 */
    }

    /* ---- Ghidra 6290-6334: pwd ≠ rỗng → scrypt ---- */
    TwoStringHolder holder;        /* local_a8: flag@+0x00, key@+0x08, err@+0x28 */
    void *owner = *reinterpret_cast<void **>(loggerHolder);   /* Ghidra 6295 */

    /* ext: scrypt(pwd, salt, saltLen, N, r) → holder, outLen = 0x20. */
    FUN_140486e10(&holder, pwd, &params->salt,
                  static_cast<uint64_t>(params->scryptN),
                  static_cast<uint32_t>(params->scryptR),
                  static_cast<uint32_t>(params->scryptP), 0x20);

    if (holder.field00 == 0) {       /* Ghidra 6294: local_a8[0] == '\0' → fail */
        /* log #1 — qCritical: "scrypt failure: %s" (%s = strB = error msg). */
        MsvcStdString d0Slot;        /* local_d0 — slot message, reused bên dưới */
        memset(&d0Slot, 0, sizeof(MsvcStdString));
        const char *errData = msvcStrData(&holder.strB);   /* Ghidra 6297-6300 */
        const char *msg1 = reinterpret_cast<const char *>(
            FUN_140482120(&d0Slot, "scrypt failure: %s",
                          reinterpret_cast<int64_t>(errData),
                          static_cast<int64_t>(params->scryptN)));
        logMsg(owner, 3, msg1);

        MsvcStdString msgSlot;
        memset(&msgSlot, 0, sizeof(MsvcStdString));
        FUN_1404814b0(&d0Slot, reinterpret_cast<const char *>(&params->salt),
                      '\0');
        const char *saltData = msvcStrData(&d0Slot);
        const char *pwdData = msvcStrData(pwd);
        const char *msg2 = reinterpret_cast<const char *>(
            FUN_140482120(&msgSlot, "scrypt pwd %s salt %s N %u, r %u, p %u",
                          reinterpret_cast<int64_t>(pwdData),
                          reinterpret_cast<int64_t>(saltData),
                          static_cast<uint32_t>(params->scryptN),
                          static_cast<uint32_t>(params->scryptR),
                          static_cast<uint32_t>(params->scryptP)));
        /* Ghidra 6313: (*fn)(owner, 3, plVar6) — arg#3 artifact (phải là msg2). */
        logMsg(owner, 3, msg2);

        /* Ghidra 6314-6323: free heap d0Slot (cap > 0xF; MSVC _free
         * debug-block guard 0xfff/0x1f → fold thành operator delete). */
        if (d0Slot.capacity > 0xF)
            thunk_FUN_140e3676c(d0Slot.u.heap_ptr);

        /* Ghidra 6324-6328: reset out → rỗng SSO (ptr/inline/size = 0,
         * cap = 0xF). */
        memset(out, 0, offsetof(MsvcStdString, capacity));
        out->capacity = 0xF;
    } else {
        /* Ghidra 6331: copy key đã derive (strA) → out. */
        FUN_140293c50(out, &holder.strA);
    }

    /* Ghidra 6333: clearTwoStrings(&holder) = FUN_14044baf0. */
    clearTwoStrings(reinterpret_cast<TwoStringHolder *>(&holder));
    return out;                                            /* Ghidra 6335 */
}

/* ============================================================================
 * [VA: 0x14044c920 | MOBILeditForensic.exe.c:710979 | FUN_14044c920]
 * Reconstructed: androidDecrypt::support::decryptProfileKey
 *                (INFERRED — decrypt "gatekeeper.profile.key" data:
 *                nonce = 12 byte đầu, ct = phần dư; 2 attempt keystore
 *                decrypt FUN_140440a10: (a) tag 2 + alias "103", (b) tag 0
 *                + alias "1000"; attrs tree: "AES/GCM/NoPadding" +
 *                0x300003eb=0x80 + 0x900003e9=nonce)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Evidence:      literals "AES/GCM/NoPadding" (6493), "profile_key_name_
 *                decrypt_" (6549/6636), "Key data in wrong format. Size: %d"
 *                (6447, qDebug 0), "Failed to decrypt profile key" (6697,
 *                qCritical 3); FUN_140450970/FUN_140453da0 = 2 hàm marker
 *                trong cùng file (@9467/@11888).
 * Ghidra 6342-6745: param_1 = holder {*p = logger owner (6695), p[1] =
 *                ctrl refcount (6402-6407: LOCK/inc-int@+8/UNLOCK)};
 *                param_2 = out MsvcString; param_3 = ctx holder (ctx = *p3);
 *                param_4 = userId (u32). Gate FUN_140443c20(p3, gate24, p3,
 *                p4) @6412; keyData = FUN_140450970(p1, &keyData, p4) @6421.
 * Control flow:  giữ label Ghidra LAB_14044ca34/ce4f/cab1 bằng goto.
 * ============================================================================ */
MsvcStdString *decryptProfileKey(void **param1, MsvcStdString *out,
                                 void **param3, uint64_t param4)
{
    /* Ghidra 6401: local_58 = DAT_143526600 ^ &auStackY_1f8 — stack cookie. */
    /* Ghidra 6402-6407: refcount bump (param_1[1] != 0) dưới LOCK/UNLOCK.
     * UNKNOWN: ý nghĩa param_1[1]. */
    if (param1[1] != nullptr) {
        LOCK();
        *reinterpret_cast<int *>(reinterpret_cast<char *>(param1[1]) + 8) += 1;
        UNLOCK();
    }

    /* Ghidra 6408-6411: gate args 24 byte {p1[0], p1[1], param_2} tại
     * local_1b0..local_1a0. Ghidra 6410: plVar7 = param_4 (noise vararg log). */
    struct GateArgs { void *owner; void *ctrl; void *out; } gate;
    gate.owner = param1[0];
    gate.ctrl = param1[1];
    gate.out = out;

    /* Ghidra 6412-6420: gate — fail → out rỗng SSO, return. */
    if (!FUN_140443c20(param3, &gate, param3, param4)) {
        resetEmptySso(out);                           /* Ghidra 6414-6418 */
        return out;                                    /* Ghidra 6419 */
    }

    /* Ghidra 6421: đọc key data (FUN_140450970 — marker 0x140450970). */
    MsvcStdString keyData;                            /* local_150..local_138 */
    memset(&keyData, 0, sizeof(MsvcStdString));
    FUN_140450970(param1, &keyData, (uint32_t)param4);

    void *freeTarget = nullptr;                       /* Ghidra: ppppuVar12 */
    long long guardOff = 0;                           /* Ghidra: lVar8 */

    if (keyData.size == 0) {                          /* Ghidra 6422 */
        resetEmptySso(out);                            /* Ghidra 6423-6427 */
        if (keyData.capacity < 0x10)                   /* Ghidra 6428 */
            return out;
        /* Ghidra 6431-6437: free-guard keyData (fold: target = heap_ptr,
         * cap+1 > 0xfff → *(heap_ptr-8) + check off-8 ≤ 0x1f). */
        freeTarget = keyData.u.heap_ptr;
        if (keyData.capacity + 1 > 0xfff) {
            freeTarget = *reinterpret_cast<void **>(
                reinterpret_cast<char *>(keyData.u.heap_ptr) - 8);
            guardOff = reinterpret_cast<char *>(keyData.u.heap_ptr) -
                       reinterpret_cast<char *>(freeTarget);
            if (0x1f < static_cast<unsigned long long>(guardOff - 8))
                _invalid_parameter_noinfo_noreturn();
        }
        goto lab_cab1;                                 /* Ghidra 6438 */
    }

    /* ---- Ghidra 6440+: size ≠ 0 ---- */
    MsvcStdString outStr;                             /* local_190..local_178 */
    outStr.u.heap_ptr = nullptr;                      /* Ghidra 6440-6443 */
    outStr.size = 0;
    outStr.capacity = 0xF;

    if (keyData.size < 0x1c) {                        /* Ghidra 6444 */
        /* Ghidra 6445-6449: log qDebug(0) "Key data in wrong format.
         * Size: %d" (arg2 = param_4 noise — plVar7). */
        MsvcStdString msgSlot;                        /* local_f0 */
        memset(&msgSlot, 0, sizeof(MsvcStdString));
        const char *msg = reinterpret_cast<const char *>(
            FUN_140482120(&msgSlot, "Key data in wrong format. Size: %d",
                          static_cast<int64_t>(keyData.size),
                          static_cast<int64_t>(param4)));
        logMsg(param1[0], 0, msg);

        resetEmptySso(out);                           /* Ghidra 6450-6454 */

    lab_ca34:                                          /* Ghidra 6455 */
        /* Ghidra 6456-6466: free outStr heap (guard → fold operator delete). */
        if (outStr.capacity > 0xF)
            thunk_FUN_140e3676c(outStr.u.heap_ptr);
        /* Ghidra 6467-6469: reset outStr. */
        outStr.size = 0;
        outStr.capacity = 0xF;
        outStr.u.heap_ptr = static_cast<char *>(clearLowByte(outStr.u.heap_ptr));
        if (keyData.capacity < 0x10)                   /* Ghidra 6470 */
            return out;
        freeTarget = keyData.u.heap_ptr;               /* Ghidra 6473 */
        if (keyData.capacity + 1 < 0x1000)
            goto lab_cab1;                             /* Ghidra 6474 */
        freeTarget = *reinterpret_cast<void **>(
            reinterpret_cast<char *>(keyData.u.heap_ptr) - 8);  /* 6475 */
        guardOff = reinterpret_cast<char *>(keyData.u.heap_ptr) -
                   reinterpret_cast<char *>(freeTarget);         /* 6476 */
        /* Ghidra 6477: } → guard chung 6734-6741 (fall-through). */
    } else {
        /* ---- Ghidra 6478-6733: size ≥ 0x1c ---- */
        /* Ghidra 6479-6485: tree head 0x58 (self-link + flags 0x101). */
        long long *tree = reinterpret_cast<long long *>(FUN_140e361a4(0x58));
        tree[0] = reinterpret_cast<long long>(tree);
        tree[1] = reinterpret_cast<long long>(tree);
        tree[2] = reinterpret_cast<long long>(tree);
        *reinterpret_cast<uint16_t *>(tree + 3) = 0x101;

        /* Ghidra 6486-6494: padStr "AES/GCM/NoPadding" (alloc 0x20, size
         * 0x11, cap 0x1F, strncpy 0x12 byte) → FUN_14047f720(tree, str, 1). */
        MsvcStdString padStr;
        padStr.u.heap_ptr = static_cast<char *>(FUN_140e361a4(0x20)); /* Ghidra 6490 */
        padStr.size = 0x11;                            /* Ghidra 6491 */
        padStr.capacity = 0x1F;                       /* Ghidra 6492 */
        memcpy(padStr.u.heap_ptr, "AES/GCM/NoPadding", 0x12); /* Ghidra 6493 */
        FUN_14047f720(tree, &padStr, 1);               /* Ghidra 6494 */
        /* Ghidra 6495-6503: free padStr heap (guard → fold). */
        thunk_FUN_140e3676c(padStr.u.heap_ptr);

        /* Ghidra 6505: FUN_14047f570(tree, 0x300003eb, 0x80). */
        FUN_14047f570(tree, 0x300003ebULL, 0x80);

        /* Ghidra 6506-6519: nonce = min(0xc, size) byte đầu →
         * FUN_14047f340(tree, 0x900003e9, &nonce). */
        MsvcStdString nonce;
        nonce.u.heap_ptr = nullptr;                    /* Ghidra 6506-6509 */
        nonce.size = 0;
        nonce.capacity = 0;
        uint64_t nn = (keyData.size < 0xc) ? keyData.size : 0xc; /* 6510-6513 */
        FUN_1400ff800(&nonce, msvcStrData(&keyData), (size_t)nn); /* 6518 */
        FUN_14047f340(tree, 0x900003e9ULL, &nonce);    /* Ghidra 6519 */
        /* Ghidra 6520-6529: free nonce heap (guard → fold). */
        if (nonce.capacity > 0xF)
            thunk_FUN_140e3676c(nonce.u.heap_ptr);

        /* Ghidra 6530-6546: ct = bytes [0xc, size); size < 0xc → throw. */
        MsvcStdString ct;
        ct.u.heap_ptr = nullptr;                       /* Ghidra 6530-6533 */
        ct.size = 0;
        ct.capacity = 0;
        if (keyData.size < 0xc)
            FUN_140313790();                           /* Ghidra 6534-6536 */
        uint64_t cn = keyData.size - 0xc;              /* Ghidra 6538-6541 */
        FUN_1400ff800(&ct, msvcStrData(&keyData) + 0xc, (size_t)cn); /* 6546 */

        /* ---- attempt 1 — Ghidra 6547-6605: tag 2, alias "103" ---- */
        void *ctx = *reinterpret_cast<void **>(param3);        /* Ghidra 6547 */
        MsvcStdString uidStr;                              /* local_90..local_78 */
        memset(&uidStr, 0, sizeof(MsvcStdString));
        FUN_140453da0(&uidStr, (uint32_t)param4);          /* Ghidra 6548 */
        MsvcStdString *nameP = reinterpret_cast<MsvcStdString *>(
            FUN_140443a30(&uidStr, 0, "profile_key_name_decrypt_",
                           0x19));                          /* Ghidra 6549 */
        MsvcStdString name1;
        memcpy(&name1, nameP, sizeof(MsvcStdString));      /* Ghidra 6550-6553 */
        nameP->size = 0; nameP->capacity = 0xF;             /* Ghidra 6554-6555 */
        *(unsigned char *)nameP = 0;                        /* Ghidra 6556 */

        /* Ghidra 6557-6565: itoa(0x67 = 103) thủ công (digits ngược) →
         * FUN_14041c8a0 → suffix1 = "103". */
        MsvcStdString suffix1;
        memset(&suffix1, 0, sizeof(MsvcStdString));
        {
            char digits[8];
            char *end = digits + sizeof(digits);
            char *p = end;
            uint32_t v = 0x67;                   /* Ghidra 6558 */
            do {
                p--;
                uint32_t q = v / 10;
                *p = static_cast<char>(v + q * -10 + '0');  /* Ghidra 6562 */
                v = q;
            } while (v != 0);
            FUN_14041c8a0(&suffix1, p, end);    /* Ghidra 6565 */
        }

        /* Ghidra 6566-6567: FUN_140440a10(ctx, 2, &suffix1, &name1, tree,
         * &ct, &outStr). */
        longlong ok1 = FUN_140440a10(ctx, 2, &suffix1, &name1, tree, &ct,
                                     &outStr);

        /* Ghidra 6568-6581: free + reset suffix1 (local_d0 = 0 thuần). */
        if (suffix1.capacity > 0xF)
            thunk_FUN_140e3676c(suffix1.u.heap_ptr);
        suffix1.size = 0; suffix1.capacity = 0xF; suffix1.u.heap_ptr = nullptr;
        /* Ghidra 6582-6594: free + reset name1 (ptr &= ~0xFF). */
        if (name1.capacity > 0xF)
            thunk_FUN_140e3676c(name1.u.heap_ptr);
        name1.size = 0; name1.capacity = 0xF;
        name1.u.heap_ptr = static_cast<char *>(clearLowByte(name1.u.heap_ptr));
        /* Ghidra 6595-6604: free uidStr. */
        if (uidStr.capacity > 0xF)
            thunk_FUN_140e3676c(uidStr.u.heap_ptr);

        if ((static_cast<char>(ok1)) != '\0') {    /* Ghidra 6605 */
            /* Ghidra 6606: LAB_14044ce4f */
        lab_ce4f:
            /* Ghidra 6607-6615: MOVE outStr → param_2 (4 qword; ptr &= ~0xFF). */
            memcpy(out, &outStr, sizeof(MsvcStdString));
            outStr.u.heap_ptr = static_cast<char *>(clearLowByte(outStr.u.heap_ptr));
            outStr.size = 0;
            outStr.capacity = 0xF;
            /* Ghidra 6616-6629: free ct + reset. */
            if (ct.capacity > 0xF)
                thunk_FUN_140e3676c(ct.u.heap_ptr);
            ct.size = 0; ct.capacity = 0xF;
            ct.u.heap_ptr = static_cast<char *>(clearLowByte(ct.u.heap_ptr));
            /* Ghidra 6630-6631: clear tree + free head. */
            FUN_1403e9060(&tree, &tree, *reinterpret_cast<long long *>(
                reinterpret_cast<char *>(tree) + 8));
            thunk_FUN_140e3676c(tree);
            goto lab_ca34;                          /* Ghidra 6632 */
        }

        /* ---- attempt 2 — Ghidra 6634-6694: tag 0, alias "1000" ---- */
        ctx = *reinterpret_cast<void **>(param3);          /* Ghidra 6634 */
        MsvcStdString uidStr2;                             /* local_f0..local_d8 */
        memset(&uidStr2, 0, sizeof(MsvcStdString));
        FUN_140453da0(&uidStr2, (uint32_t)param4);         /* Ghidra 6635 */
        MsvcStdString *nameP2 = reinterpret_cast<MsvcStdString *>(
            FUN_140443a30(&uidStr2, 0, "profile_key_name_decrypt_",
                           0x19));                          /* Ghidra 6636 */
        MsvcStdString name2;
        memcpy(&name2, nameP2, sizeof(MsvcStdString));   /* Ghidra 6637-6640 */
        nameP2->size = 0; nameP2->capacity = 0xF;          /* Ghidra 6641-6642 */
        *(unsigned char *)nameP2 = 0;                       /* Ghidra 6643 */

        /* Ghidra 6644-6652: itoa(1000) thủ công → suffix2 = "1000". */
        MsvcStdString suffix2;                            /* local_b0..local_98 */
        memset(&suffix2, 0, sizeof(MsvcStdString));
        {
            char digits[8];
            char *end = digits + sizeof(digits);
            char *p = end;
            uint32_t v = 1000;                           /* Ghidra 6645 */
            uint32_t q;
            do {
                p--;
                q = v / 10;
                *p = static_cast<char>(v + q * -10 + '0');
                v = q;
            } while (static_cast<int>(q) != 0);          /* Ghidra 6651 */
            FUN_14041c8a0(&suffix2, p, end);             /* Ghidra 6652 */
        }

        /* Ghidra 6653-6656: FUN_140440a10(ctx, 0, &suffix2, &name2, tree,
         * &ct, &outStr). */
        longlong ok2 = FUN_140440a10(ctx, 0, &suffix2, &name2, tree, &ct,
                                     &outStr);

        /* Ghidra 6657-6670: free + reset suffix2. */
        if (suffix2.capacity > 0xF)
            thunk_FUN_140e3676c(suffix2.u.heap_ptr);
        suffix2.size = 0; suffix2.capacity = 0xF; suffix2.u.heap_ptr = nullptr;
        /* Ghidra 6671-6683: free + reset name2. */
        if (name2.capacity > 0xF)
            thunk_FUN_140e3676c(name2.u.heap_ptr);
        name2.size = 0; name2.capacity = 0xF;
        name2.u.heap_ptr = static_cast<char *>(clearLowByte(name2.u.heap_ptr));
        /* Ghidra 6684-6693: free uidStr2. */
        if (uidStr2.capacity > 0xF)
            thunk_FUN_140e3676c(uidStr2.u.heap_ptr);

        if ((static_cast<char>(ok2)) != '\0')     /* Ghidra 6694 */
            goto lab_ce4f;

        /* ---- cả 2 attempt fail — Ghidra 6695-6732 ---- */
        /* Ghidra 6695-6698: log qCritical(3) "Failed to decrypt profile
         * key" — varargs pplVar16/ppcVar17 = &suffix2/&name2 stale (noise;
         * fmt không chứa %spec). Slot local_f0 (reuse uidStr2). */
        MsvcStdString msgSlot;
        memset(&msgSlot, 0, sizeof(MsvcStdString));
        const char *msgF = reinterpret_cast<const char *>(
            FUN_140482120(&msgSlot, "Failed to decrypt profile key",
                          reinterpret_cast<int64_t>(&suffix2),
                          reinterpret_cast<int64_t>(&name2)));
        logMsg(param1[0], 3, msgF);

        resetEmptySso(out);                            /* Ghidra 6699-6703 */

        /* Ghidra 6704-6713: free ct + reset. */
        if (ct.capacity > 0xF)
            thunk_FUN_140e3676c(ct.u.heap_ptr);
        ct.size = 0; ct.capacity = 0xF;
        ct.u.heap_ptr = static_cast<char *>(clearLowByte(ct.u.heap_ptr));

        /* Ghidra 6714-6715: clear tree + free head. */
        FUN_1403e9060(&tree, &tree, *reinterpret_cast<long long *>(
            reinterpret_cast<char *>(tree) + 8));
        thunk_FUN_140e3676c(tree);

        /* Ghidra 6716-6723: free outStr heap + clearLowByte ptr. */
        if (outStr.capacity > 0xF)
            thunk_FUN_140e3676c(outStr.u.heap_ptr);
        outStr.u.heap_ptr = static_cast<char *>(clearLowByte(outStr.u.heap_ptr));

        if (keyData.capacity < 0x10)                   /* Ghidra 6724 */
            return out;
        freeTarget = keyData.u.heap_ptr;               /* Ghidra 6727 */
        if (keyData.capacity + 1 < 0x1000)
            goto lab_cab1;                             /* Ghidra 6730 */
        freeTarget = *reinterpret_cast<void **>(
            reinterpret_cast<char *>(keyData.u.heap_ptr) - 8);  /* 6731 */
        guardOff = reinterpret_cast<char *>(keyData.u.heap_ptr) -
                   reinterpret_cast<char *>(freeTarget);         /* 6732 */
    }

    /* ---- Ghidra 6734-6741: guard chung — reset outStr + check offset. ---- */
    outStr.size = 0;
    outStr.capacity = 0xF;
    if (0x1f < static_cast<unsigned long long>(guardOff - 8)) {
        outStr.size = 0;
        outStr.capacity = 0xF;
        /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
    }

lab_cab1:                                              /* Ghidra 6742 */
    if (freeTarget != nullptr)
        thunk_FUN_140e3676c(freeTarget);              /* Ghidra 6743 */
    return out;                                       /* Ghidra 6744 */
}

/* ============================================================================
 * [VA: 0x14044d250 | MOBILeditForensic.exe.c:711389 | FUN_14044d250]
 * Reconstructed: androidDecrypt::support::endsWithCString
 *                (INFERRED — MsvcString kết thúc bằng C-string suffix:
 *                strlen(suffix) → size < n → false; memcmp đuôi)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 6748-6769: data qua SSO check; do-while strlen @6760-6763;
 *                return false = (dataPtr & ~0xFF) — low byte 0 (noise).
 * ============================================================================ */
bool endsWithCString(const MsvcStdString *s, const char *suffix)
{
    const char *data = msvcStrData(s);              /* Ghidra 6756-6759 */
    uint64_t n = 0;
    while (suffix[n] != '\0')                       /* Ghidra 6760-6763 */
        n++;
    if (s->size < n)                               /* Ghidra 6764-6765 */
        return false;
    return memcmp(data + s->size - n, suffix, n) == 0;  /* Ghidra 6767-6768 */
}

/* ============================================================================
 * [VA: 0x14044d2a0 | MOBILeditForensic.exe.c:711414 | FUN_14044d2a0]
 * Reconstructed: androidDecrypt::support::endsWithView
 *                (INFERRED — view {void* data @+0x00, size_t size @+0x08}
 *                kết thúc bằng C-string. UNKNOWN: struct gốc — không SSO,
 *                không cap; có thể string view/slice của caller.)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 6772-6790: strlen suffix; size < n → return (size & ~0xFF);
 *                memcmp(data + size - n, suffix, n).
 * ============================================================================ */
bool endsWithView(const long long *view, const char *suffix)
{
    uint64_t n = 0;
    while (static_cast<const char *>(suffix)[n] != '\0')  /* Ghidra 6780-6783 */
        n++;
    uint64_t size = static_cast<uint64_t>(view[1]);        /* Ghidra 6784 */
    if (size < n)                                         /* Ghidra 6785-6786 */
        return false;
    const char *data = reinterpret_cast<const char *>(view[0]);
    return memcmp(data + size - n, suffix, n) == 0;        /* Ghidra 6788-6789 */
}

/* ============================================================================
 * [VA: 0x14044d2f0 | MOBILeditForensic.exe.c:711436 | FUN_14044d2f0]
 * Reconstructed: androidDecrypt::support::endsWithViewOf
 *                (INFERRED — view A kết thúc bằng view B; cả hai
 *                {ptr @+0x00, size @+0x08})
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 6793-6806: n = param_2[1]; a.size < n → false (return a & ~0xFF);
 *                memcmp(a.data + a.size - n, b.data, n).
 * ============================================================================ */
bool endsWithViewOf(const long long *a, const long long *b)
{
    uint64_t n = static_cast<uint64_t>(b[1]);        /* Ghidra 6800 */
    uint64_t sizeA = static_cast<uint64_t>(a[1]);
    if (sizeA < n)                                   /* Ghidra 6801-6802 */
        return false;
    const char *da = reinterpret_cast<const char *>(a[0]);
    const char *db = reinterpret_cast<const char *>(b[0]);
    return memcmp(da + sizeA - n, db, n) == 0;       /* Ghidra 6804-6805 */
}

/* ============================================================================
 * [VA: 0x14044d330 | MOBILeditForensic.exe.c:711453 | FUN_14044d330]
 * Reconstructed: androidDecrypt::support::findCStringFrom
 *                (INFERRED — std::string::find(const char* pat, pos):
 *                memchr theo pat[0] từng vị trí + memcmp; npos = -1 khi
 *                miss hoặc pat dài quá cửa sổ [pos, size-n])
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 6809-6846: strlen pat; SSO resolve param_1; cửa sổ = size-n+1;
 *                memchr @6832-6833 (len = size-n+1-pos) rồi memcmp;
 *                miss → 0xffffffffffffffff (6836/6845); match → offset
 *                candidate - data (6843).
 * ============================================================================ */
uint64_t findCStringFrom(MsvcStdString *s, const char *pat, uint64_t pos)
{
    uint64_t n = 0;
    while (pat[n] != '\0')                            /* Ghidra 6819-6822 */
        n++;
    const char *data = msvcStrData(s);                /* Ghidra 6823-6826 */
    uint64_t size = s->size;                          /* *puVar1 = param_1[2] */
    if (n <= size && pos <= size - n) {               /* Ghidra 6827 */
        if (n == 0)                                   /* Ghidra 6828-6830 */
            return pos;
        char c = pat[0];                              /* Ghidra 6831 */
        const char *p = static_cast<const char *>(memchr(
            data + pos, static_cast<unsigned char>(c),
            static_cast<size_t>((size - n + 1) - pos)));  /* Ghidra 6832-6833 */
        for (;;) {
            if (p == nullptr)                         /* Ghidra 6835-6836 */
                return ~0ULL;                         /* npos */
            if (memcmp(p, pat, n) == 0)               /* Ghidra 6838-6839 */
                break;
            p = static_cast<const char *>(memchr(
                p + 1, static_cast<unsigned char>(c),
                static_cast<size_t>((size - n + 1) -
                                    (reinterpret_cast<uint64_t>(p + 1) -
                                     reinterpret_cast<uint64_t>(data)))));
            /* Ghidra 6840-6841 */
        }
        return static_cast<uint64_t>(
            reinterpret_cast<uint64_t>(p) -
            reinterpret_cast<uint64_t>(data));        /* Ghidra 6843 */
    }
    return ~0ULL;                                      /* Ghidra 6845: npos */
}

/* ============================================================================
 * [VA: 0x14044d430 | MOBILeditForensic.exe.c:711494 | FUN_14044d430]
 * Reconstructed: androidDecrypt::support::buildKeystoreEntry
 *                (INFERRED — tạo keystore entry từ "/data/misc/keystore/":
 *                gate path → lookup key1 {1000, 0} rồi key2 {103, 2}
 *                (cùng pair alias với 2 attempt keystore của c920) → build
 *                tree 0x58 từ entry → swap holder 6 qword vào param_2)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Evidence:      literals "/data/misc/keystore/" (6937), "Failed initialing
 *                keystore" (6953, qCritical 3), hằng 1000 (6979) / 0x67=103
 *                (6998) + tag 0/2; FUN_14044ba70 = mapStringHolderDtor
 *                (marker 0x14044ba70 — đã định nghĩa trong file này).
 * Ghidra 6851-7206: param_1 = holder {*p1 owner, p1[1] ctrl}; param_2 =
 *                out holder 6 qword; param_3 = uint64 (extra path-join);
 *                param_4 = uid. holder[3] (local_1c8) = state register
 *                {0, 0x20, 0x22, 0x26, flag 0x6e/0xb0}.
 * Control flow:  giữ label Ghidra LAB_14044d713/d7d1/d8a9/dacd bằng goto.
 * ============================================================================ */
long long *buildKeystoreEntry(void **param1, long long *param2,
                              uint64_t param3, uint *param4)
{
    /* ---- Ghidra stack slots (0x50..0x1e7) — mirror offsets. Struct
     * identity UNKNOWN nơi ghi chú; giữ nguyên thứ tự ghi để mirror. ---- */
    long long holder[7];                    /* Ghidra local_1b0..local_1e7 */
    /* ---- d430 string model (đã quyết định): {cap@+0, size@+8,
     * block@+0x10, ptr@+0x18}; ptr = heap ptr hoặc &inline (SSO inline
     * 16B = ptr + inline8). Callee (FUN_140433830 / FUN_140293c50)
     * nhận &ptr (data base). ---- */
    struct StrHdr {
        uint64_t cap;      /* +0x00 — SSO khi ≤ 0xF */
        uint64_t size;     /* +0x08 */
        uint64_t block;    /* +0x10 — header alloc tại ptr−8 */
        uint64_t ptr;      /* +0x18 */
        char inline8[8];   /* +0x20 — phần SSO inline còn lại */
    };
    StrHdr s1 = {}, s128 = {};              /* s1: Ghidra 0x50..0x77;
                                             * s128: 0x110..0x137 */
    uint64_t key1Value = 0;                  /* Ghidra local_70 @0x70 */
    uint32_t key1Tag = 0;                    /* Ghidra local_78[0] @0x78 */
    uint64_t slot_80 = 0;                   /* Ghidra uStack_80 @0x80 */
    uint64_t slot_88 = 0;                   /* Ghidra local_88 @0x88 */
    uint64_t slot_90 = 0;                   /* Ghidra pplStack_90 @0x90 */
    uint64_t slot_98 = 0;                   /* Ghidra local_98 @0x98 */
    /* ---- Vùng 0xc8..0x107 — contiguity cho swap pplVar15[0..5] @tail.
     * q_c8/q_d0 = buf inline của S (copy @7140); h0..h28 = holder thành
     * công (tree3) cũng là vùng D {cap=h8, size=h10, block=h18, ptr=h20}
     * + key2Value=h28. ---- */
    struct SucRegion {
        uint64_t q_c8;    /* 0xc8 — local_c8[0] */
        uint64_t q_d0;    /* 0xd0 — uStack_d0 */
        uint64_t h0;      /* 0xd8 — local_d8 */
        uint64_t h8;      /* 0xe0 — uStack_e0 (D.cap) */
        uint64_t h10;     /* 0xe8 — local_e8 (D.size) */
        uint64_t h18;     /* 0xf0 — uStack_f0 (D.block) */
        uint64_t h20;     /* 0xf8 — local_f8 (D.ptr) */
        uint64_t h28;     /* 0x100 — local_100 (key2Value) */
    } suc = {};
    uint32_t key2Tag = 0;                    /* Ghidra local_108[0] @0x108 */
    uint64_t slot_130 = 0;                  /* Ghidra uStack_130 @0x130 */
    uint64_t slot_138 = 0;                   /* Ghidra local_138 @0x138 */
    uint64_t slot_140 = 0;                   /* Ghidra pplStack_140 @0x140 */
    void *slot_148 = nullptr;                 /* Ghidra local_148 @0x148 */
    uint64_t slot_150 = 0;                  /* Ghidra uStack_150 @0x150 */
    uint64_t slot_158 = 0;                   /* Ghidra local_158 @0x158 */
    uint64_t slot_160 = 0;                   /* Ghidra pplStack_160 @0x160 */
    void *segData = nullptr;                 /* Ghidra local_168 @0x168 */
    uint64_t slot_170 = 0;                   /* Ghidra local_170 @0x170 */
    uint64_t slot_178 = 0;                   /* Ghidra local_178 @0x178 */
    uint64_t flag = 0;                       /* Ghidra uVar17 */
    struct Holder6 {                         /* fail holder @0xa8..0xd7 */
        long long *h0; long long *h8; long long *h10;
        long long *h18; void *h20; long long *h28;
    } hFail = {};                    /* h10..h28 không ghi trong fail path —
                                     * zero-init (Ghidra: frame rác) */
    long long **hp = nullptr;               /* Ghidra pplVar15 — &hFail.h0
                                             * (fail) hoặc &suc.h0 (suc) */

    holder[3] = 0;                           /* Ghidra 6917: local_1c8 = 0 */
    if (param1[1] != nullptr) {              /* Ghidra 6918-6923: refcount */
        LOCK();
        *reinterpret_cast<int *>(reinterpret_cast<char *>(param1[1]) + 8) += 1;
        UNLOCK();
    }
    holder[2] = reinterpret_cast<long long>(param1[0]); /* local_1c0 (6924) */
    holder[1] = reinterpret_cast<long long>(param1[1]); /* uStack_1b8 (6925) */
    slot_178 = reinterpret_cast<uint64_t>(param2); /* Ghidra 6926: local_178 =
                                                     * param_2 — chết, ghi đè
                                                     * @6970 */
    long long ownerPairInit[2] = {
        reinterpret_cast<long long>(param1[0]),
        reinterpret_cast<long long>(param1[1])
    };
    FUN_140435b60(holder, ownerPairInit);                 /* Ghidra 6927 */

    /* Ghidra 6928-6931: zero 4 qword @0x150..0x16f — path string.
     * Layout = d430 model {cap@+0, size@+8, block@+0x10, ptr@+0x18};
     * callee (FUN_1400ff800 @6938, FUN_140443680 @6939) nhận &ptr
     * (base+0x18) — mirror Ghidra &local_168. */
    MsvcStdString ksPathStr = {};
    ksPathStr.capacity = 0xF;
    const char *kKsDir = "/data/misc/keystore/";
    size_t pathLen = std::strlen(kKsDir);
    FUN_1400ff800(&ksPathStr, kKsDir, pathLen); /* 6938 */
    longlong gate = FUN_140443680(holder, &ksPathStr, pathLen, param4); /* 6939 */
    if (ksPathStr.capacity > 0xF) {
        FUN_1400f48a0(&ksPathStr);
    }

    if (static_cast<char>(gate) == '\0') {   /* Ghidra 6950: gate fail */
        /* Fallback: use CKeystoreDbLoader (persistent.sqlite) / CKeystoreDirLoader (user_0)
         * via active CHostReeFilesystemBridge when Ghidra CKeystoreStore init fails. */
        if (auto *bridge = qunlocking::CHostReeFilesystemBridge::activeBridge()) {
            auto fsPtr = std::shared_ptr<qunlocking::CHostReeFilesystemBridge>(
                bridge, [](qunlocking::CHostReeFilesystemBridge *) {});
            qunlocking::ReeKeystoreCacheMap cacheMap;
            auto tryLoader = [&](qunlocking::CKeystoreLoaderBase &ldr) -> std::string {
                if (!ldr.initialize()) return {};
                char hexShort[64]{}, hexPad[64]{};
                std::snprintf(hexShort, sizeof(hexShort), "synthetic_password_%llx",
                              static_cast<unsigned long long>(param3));
                std::snprintf(hexPad, sizeof(hexPad), "synthetic_password_%016llx",
                              static_cast<unsigned long long>(param3));
                const uint32_t domains[2] = { 0U, 2U };
                const int64_t nss[2] = { 1000LL, 103LL };
                const char *aliases[2] = { hexShort, hexPad };
                for (int i = 0; i < 2; ++i) {
                    for (int j = 0; j < 2; ++j) {
                        qunlocking::SReeKeystoreCompositeKey k{ domains[i], nss[i], aliases[j] };
                        if (ldr.loadEntry(k)) {
                            auto it = cacheMap.find(k);
                            if (it != cacheMap.end()) {
                                for (const auto &comp : it->second) {
                                    if (!comp.blob.empty() &&
                                        (comp.subcomponentType == 0U || comp.subcomponentType == 1U)) {
                                        return comp.blob;
                                    }
                                }
                                for (const auto &comp : it->second) {
                                    if (!comp.blob.empty()) return comp.blob;
                                }
                            }
                        }
                    }
                }
                return {};
            };
            qunlocking::CKeystoreDbLoader dbLdr(fsPtr, &cacheMap, "/data/misc/keystore");
            std::string foundBlob = tryLoader(dbLdr);
            if (foundBlob.empty()) {
                qunlocking::CKeystoreDirLoader dirLdr(fsPtr, &cacheMap, "/data/misc/keystore");
                foundBlob = tryLoader(dirLdr);
            }
            if (!foundBlob.empty()) {
                long long *tree = reinterpret_cast<long long *>(FUN_140e361a4(0x58));
                tree[0] = reinterpret_cast<long long>(tree);
                tree[1] = reinterpret_cast<long long>(tree);
                tree[2] = reinterpret_cast<long long>(tree);
                *reinterpret_cast<uint16_t *>(tree + 3) = 0x101;
                param2[0] = reinterpret_cast<long long>(tree);
                param2[1] = 0;
                auto *outStr = reinterpret_cast<MsvcStdString *>(param2 + 2);
                outStr->size = 0;
                outStr->capacity = 0xF;
                outStr->u.inline_buf[0] = '\0';
                FUN_1400ff800(outStr, foundBlob.data(), foundBlob.size());
                goto lab_dacd;
            }
        }
        /* Ghidra 6951-6954: log qCritical(3) "Failed initialing keystore"
         * — varargs pathLen/param_4 (noise; fmt không chứa %spec). */
        void *fmtSlot = nullptr;         /* Ghidra: &local_168 — reuse ô ptr
                                         * của path string (đã free @6948)
                                         * làm message buffer. */
        const char *m = reinterpret_cast<const char *>(
            FUN_140482120(&fmtSlot, "Failed initialing keystore",
                          static_cast<int64_t>(pathLen),
                          reinterpret_cast<int64_t>(param4)));
        logMsg(param1[0], 3, m);

        /* Ghidra 6955-6967: param_2 = tree rỗng 0x58. */
        param2[0] = 0;                        /* Ghidra 6955 */
        param2[1] = 0;                        /* Ghidra 6956 */
        long long *tree = reinterpret_cast<long long *>(FUN_140e361a4(0x58));
        tree[0] = reinterpret_cast<long long>(tree);    /* Ghidra 6958 */
        tree[1] = reinterpret_cast<long long>(tree);    /* Ghidra 6959 */
        tree[2] = reinterpret_cast<long long>(tree);    /* Ghidra 6960 */
        *reinterpret_cast<uint16_t *>(tree + 3) = 0x101; /* Ghidra 6961 */
        param2[0] = reinterpret_cast<long long>(tree);  /* Ghidra 6962 */
        param2[2] = 0; param2[3] = 0; param2[4] = 0;   /* Ghidra 6963-6965 */
        param2[5] = 0xf;                             /* Ghidra 6966 */
        *reinterpret_cast<unsigned char *>(
            reinterpret_cast<char *>(param2) + 0x10) = 0; /* Ghidra 6967 */
        goto lab_dacd;                            /* Ghidra 6968 */
    }

    /* ---- Ghidra 6970-6976: path join → s128 (string@0x128) ----
     * Seg ref: {&0x178 @0x140, 1 @0x148, 0x17 @0x160, literal
     * 0x141cf1480 @0x168, param_3 @0x170, 0x4000000000000000 @0x178};
     * in2 = &{1} @0x148 (ptr field của string@0x130). UNKNOWN: literal
     * @0x141cf1480 (len 0x17 = 23) — nội dung không rõ. */
    MsvcStdString ksAlias = {};
    ksAlias.capacity = 0xF;
    {
        struct KsFmtView {
            const char *ptr;
            uint64_t    len;
        } ksFmtView = { "synthetic_password_{:x}", 0x17 };
        struct KsFmtArg {
            uint64_t typeTag;
            uint64_t val;
        } ksFmtArg = { 0x4000000000000000ULL, param3 };
        struct KsFmtArgsRef {
            uint64_t        count;
            const KsFmtArg *args;
        } ksFmtArgsRef = { 1, &ksFmtArg };
        FUN_140433830(&ksAlias, &ksFmtView, &ksFmtArgsRef);      /* Ghidra 6976 */
    }

    struct CompositeKeyQuery {
        uint32_t      domain;
        uint32_t      pad04;
        int64_t       ns;
        MsvcStdString alias;
    };
    CompositeKeyQuery qKey1 = { 0, 0, 1000, {} };
    qKey1.alias.capacity = 0xF;
    FUN_140293c50(&qKey1.alias, &ksAlias);
    holder[3] = 0x20;
    void *entry = FUN_1404432e0(holder, &qKey1, 0, param4); /* Ghidra 6981 */
    FUN_1400f48a0(&qKey1.alias);

    if (entry == nullptr) {
        CompositeKeyQuery qKey2 = { 2, 0, 103, {} };
        qKey2.alias.capacity = 0xF;
        FUN_140293c50(&qKey2.alias, &ksAlias);
        entry = FUN_1404432e0(holder, &qKey2, 0, param4); /* Ghidra 7050 */
        FUN_1400f48a0(&qKey2.alias);
    }
    FUN_1400f48a0(&ksAlias);
    if (entry != nullptr)
        goto lab_d8a9;
    if (false) {

    /* Ghidra 6982-6992: free s1 heap (cap = s1.cap @0x50, ptr = s1.ptr
     * @0x68; guard → fold). */
    if (s1.cap > 0xF) {
        void *t = reinterpret_cast<void *>(s1.ptr);
        if (s1.cap + 1 > 0xfff) {
            t = *reinterpret_cast<void **>(
                reinterpret_cast<char *>(s1.ptr) - 8);
            if (0x1f < static_cast<unsigned long long>(
                    reinterpret_cast<char *>(s1.ptr) -
                    reinterpret_cast<char *>(t) - 8))
                _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(t);
    }
    s1.size = 0;                             /* Ghidra 6993: local_58 = 0 */
    s1.cap = 0xf;                           /* Ghidra 6994: uStack_50 = 0xf */
    *reinterpret_cast<unsigned char *>(&s1.ptr) = 0; /* Ghidra 6995: local_68 = 0 */
    }
    entry = nullptr;
    if (true) {
        goto lab_d8f0_miss;
    }
    if (entry == nullptr) {                    /* Ghidra 6996: piVar9 == 0 */
        key2Tag = 2;                            /* Ghidra 6997: local_108[0] */
        suc.h28 = 0x67;                         /* Ghidra 6998: local_100 = 103 */
        suc.h20 = 0;                            /* Ghidra 6999: local_f8 = 0 */
        suc.h18 = 0;                            /* Ghidra 7000: uStack_f0 = 0 */
        suc.h10 = 0;                            /* Ghidra 7001: local_e8 = 0 */
        suc.h8 = 0;                             /* Ghidra 7002: uStack_e0 = 0 */
        undefined8 *puVar14 =                   /* Ghidra 7003-7005: data ptr
                                                 * (SSO = &s128.ptr) */
            reinterpret_cast<undefined8 *>(&s128.ptr);
        if (s128.cap > 0xF)
            puVar14 = reinterpret_cast<undefined8 *>(s128.ptr);
        if (0x7fffffffffffffff < s128.size)     /* Ghidra 7007 */
            FUN_1400e7ad0();                     /* Ghidra 7009: throw */
        if (s128.size < 0x10) {                 /* Ghidra 7011: SSO copy */
            suc.h10 = s128.size;                 /* Ghidra 7012 */
            suc.h8 = 0xf;                        /* Ghidra 7013 */
            suc.h20 = *puVar14;                  /* Ghidra 7014 */
            suc.h18 = puVar14[1];                /* Ghidra 7015 */
        } else {
            uint64_t uVar10 = s128.size | 0xf;   /* Ghidra 7018 */
            undefined1 *puVar1 = nullptr, *puVar11 = nullptr;
            void *pvVar12 = nullptr;
            longlong *lVar8;
            if (uVar10 < 0x8000000000000000) {
                if (uVar10 < 0x16)               /* Ghidra 7020-7021 */
                    uVar10 = 0x16;
                puVar1 = reinterpret_cast<undefined1 *>(uVar10 + 1);
                if (puVar1 != nullptr) {         /* Ghidra 7024 */
                    if (static_cast<size_t>(0xfff) <
                        reinterpret_cast<size_t>(puVar1)) {
                        puVar11 = reinterpret_cast<undefined1 *>(uVar10 + 0x28);
                        if (puVar11 <= puVar1)     /* Ghidra 7027 */
                            FUN_1400eab20();        /* Ghidra 7029: overflow */
                        goto lab_d713;              /* Ghidra 7031 */
                    }
                    pvVar12 = FUN_140e361a4(        /* Ghidra 7033 */
                        static_cast<size_t>(
                            reinterpret_cast<uint64_t>(puVar1)));
                }
            } else {
                puVar11 = reinterpret_cast<undefined1 *>(
                    0x8000000000000027ULL);         /* Ghidra 7037:
                     * &DAT_8000000000000027 — hằng 0x8000000000000027
                     * (= 0x7fffffffffffffff + 0x28) */
                uVar10 = 0x7fffffffffffffff;        /* Ghidra 7038 */
            lab_d713:
                lVar8 = reinterpret_cast<longlong *>(/* Ghidra 7040 */
                    FUN_140e361a4(
                        static_cast<size_t>(
                            reinterpret_cast<uint64_t>(puVar11))));
                if (lVar8 == nullptr)               /* Ghidra 7041 */
                    goto lab_d7d1;
                pvVar12 = reinterpret_cast<void *>(  /* Ghidra 7042 */
                    (reinterpret_cast<uint64_t>(lVar8) + 0x27) &
                    0xffffffffffffffe0ULL);
                *reinterpret_cast<longlong *>(      /* Ghidra 7043 */
                    reinterpret_cast<char *>(pvVar12) - 8) =
                    reinterpret_cast<longlong>(lVar8);
            }
            suc.h10 = s128.size;                    /* Ghidra 7045 */
            suc.h20 = reinterpret_cast<uint64_t>(pvVar12); /* Ghidra 7046 */
            suc.h8 = uVar10;                        /* Ghidra 7047 */
            memcpy(pvVar12, puVar14, s128.size + 1); /* Ghidra 7048 */
        }
        entry = FUN_1404432e0(holder, &key2Tag, 0, param4); /* Ghidra 7050 */
        if (suc.h8 > 0xF) {                         /* Ghidra 7051: free D */
            void *pvVar12;                          /* Ghidra 7052 — tách
                                                    * declaration để goto
                                                    * lab_d7d1 không cắt
                                                    * initialization */
            pvVar12 = reinterpret_cast<void *>(suc.h20);
            if ((0xfff < suc.h8 + 1) &&
                (pvVar12 = *reinterpret_cast<void **>(
                     reinterpret_cast<char *>(suc.h20) - 8),
                 0x1f < static_cast<unsigned long long>(
                     reinterpret_cast<char *>(suc.h20) -
                     reinterpret_cast<char *>(pvVar12) - 8))) {
            lab_d7d1:
                _invalid_parameter_noinfo_noreturn(); /* Ghidra 7058 */
            }
            thunk_FUN_140e3676c(pvVar12);           /* Ghidra 7060 */
        }
        suc.h10 = 0;                              /* Ghidra 7062 */
        suc.h8 = 0xf;                            /* Ghidra 7063 */
        suc.h20 = reinterpret_cast<uint64_t>(     /* Ghidra 7064 */
            clearLowByte(reinterpret_cast<void *>(suc.h20)));
        if (entry != nullptr)                      /* Ghidra 7065 */
            goto lab_d8a9;

    lab_d8f0_miss:
        /* ---- Ghidra 7066-7099: lookup2 miss → fail holder {tree1,
         * param3} + string@0x80/0x130 rỗng; flag 0x6e. ---- */
        slot_140 = 0;                             /* Ghidra 7066 */
        slot_138 = 0;                            /* Ghidra 7067 */
        slot_130 = 0xf;                          /* Ghidra 7068 */
        slot_148 = nullptr;                      /* Ghidra 7069 */
        holder[3] = 0x22;                        /* Ghidra 7070: local_1c8 */
        slot_178 = 0;                            /* Ghidra 7071 */
        slot_170 = 0;                            /* Ghidra 7072 */
        longlong *tree1 = reinterpret_cast<longlong *>(
            FUN_140e361a4(0x58));                  /* Ghidra 7073 */
        slot_178 = reinterpret_cast<uint64_t>(tree1);
        tree1[0] = reinterpret_cast<longlong>(tree1);   /* Ghidra 7074 */
        tree1[1] = reinterpret_cast<longlong>(tree1);   /* Ghidra 7075 */
        tree1[2] = reinterpret_cast<longlong>(tree1);   /* Ghidra 7076 */
        *reinterpret_cast<uint16_t *>(tree1 + 3) = 0x101; /* Ghidra 7077 */
        holder[3] = 0x26;                        /* Ghidra 7078 */
        hFail.h0 = nullptr;                      /* Ghidra 7079: local_a8 = 0 */
        hFail.h8 = nullptr;                      /* Ghidra 7080: uStack_a0 = 0 */
        longlong *tree2 = reinterpret_cast<longlong *>(
            FUN_140e361a4(0x58));                  /* Ghidra 7081 */
        uint64_t uVar6 = reinterpret_cast<uint64_t>(hFail.h8); /* Ghidra 7082 */
        tree2[0] = reinterpret_cast<longlong>(tree2);   /* Ghidra 7083 */
        tree2[1] = reinterpret_cast<longlong>(tree2);   /* Ghidra 7084 */
        tree2[2] = reinterpret_cast<longlong>(tree2);   /* Ghidra 7085 */
        *reinterpret_cast<uint16_t *>(tree2 + 3) = 0x101; /* Ghidra 7086 */
        hFail.h0 = reinterpret_cast<longlong *>(slot_178);  /* Ghidra 7087 */
        hFail.h8 = reinterpret_cast<longlong *>(slot_170);  /* Ghidra 7088 */
        slot_170 = uVar6;                        /* Ghidra 7089 */
        slot_98 = reinterpret_cast<uint64_t>(slot_148); /* Ghidra 7090 */
        slot_90 = slot_140;                      /* Ghidra 7091 */
        slot_88 = 0;                            /* Ghidra 7092 */
        slot_80 = 0xf;                          /* Ghidra 7093 */
        slot_138 = 0;                           /* Ghidra 7094 */
        slot_130 = 0xf;                         /* Ghidra 7095 */
        slot_148 = clearLowByte(slot_148);      /* Ghidra 7096 */
        hp = reinterpret_cast<long long **>(&hFail.h0);   /* Ghidra 7097 */
        flag = 0x6e;                            /* Ghidra 7098: uVar17 */
        slot_178 = reinterpret_cast<uint64_t>(tree2);     /* Ghidra 7099 */
    }
    else {
    lab_d8a9:                                   /* Ghidra 7102 */
        suc.h0 = 0;                             /* Ghidra 7103: local_d8 = 0 */
        suc.q_d0 = 0;                           /* Ghidra 7104: uStack_d0 = 0 */
        segData = reinterpret_cast<void *>(&suc.h0);   /* Ghidra 7105 */
        slot_160 = reinterpret_cast<uint64_t>(&suc.h0); /* Ghidra 7106 */
        longlong *tree3 = reinterpret_cast<longlong *>(
            FUN_140e361a4(0x58));                  /* Ghidra 7107 */
        suc.h0 = reinterpret_cast<uint64_t>(tree3);
        tree3[0] = reinterpret_cast<longlong>(tree3);   /* Ghidra 7108 */
        tree3[1] = reinterpret_cast<longlong>(tree3);   /* Ghidra 7109 */
        tree3[2] = reinterpret_cast<longlong>(tree3);   /* Ghidra 7110 */
        *reinterpret_cast<uint16_t *>(tree3 + 3) = 0x101; /* Ghidra 7111 */
        longlong *P30 = reinterpret_cast<longlong *>(  /* Ghidra piVar9+0xc */
            *reinterpret_cast<longlong *>(
                reinterpret_cast<char *>(entry) + 0x30));
        longlong *built = reinterpret_cast<longlong *>( /* Ghidra 7112-7113 */
            FUN_140420760(&suc.h0,
                          reinterpret_cast<void *>(
                              *reinterpret_cast<longlong *>(
                                  reinterpret_cast<char *>(P30) + 8)),
                          tree3, param4));
        tree3[1] = reinterpret_cast<longlong>(built);   /* Ghidra 7114 */
        suc.q_d0 = *reinterpret_cast<uint64_t *>(   /* Ghidra 7115: piVar9+0xe */
            reinterpret_cast<char *>(entry) + 0x38);
        longlong *plVar13 = reinterpret_cast<longlong *>(tree3[1]); /* 7116 */
        if (*reinterpret_cast<char *>(            /* Ghidra 7117: byte +0x19 */
                reinterpret_cast<char *>(plVar13) + 0x19) == '\0') {
            char cVar2 = *reinterpret_cast<char *>(  /* Ghidra 7118 */
                reinterpret_cast<char *>(*plVar13) + 0x19);
            longlong *plVar7 = reinterpret_cast<longlong *>(*plVar13); /* Ghidra 7119 */
            while (cVar2 == '\0') {               /* Ghidra 7120-7124 */
                cVar2 = *reinterpret_cast<char *>(
                    reinterpret_cast<char *>(*plVar7) + 0x19);
                plVar13 = plVar7;                 /* Ghidra 7122 */
                plVar7 = reinterpret_cast<longlong *>(*plVar7); /* Ghidra 7123 */
            }
            tree3[0] = reinterpret_cast<longlong>(plVar13); /* Ghidra 7125 */
            longlong *lVar8 = *reinterpret_cast<longlong **>(/* Ghidra 7126 */
                reinterpret_cast<char *>(tree3[1]) + 0x10);
            cVar2 = *reinterpret_cast<char *>(    /* Ghidra 7127 */
                reinterpret_cast<char *>(lVar8) + 0x19);
            longlong *lVar5 = reinterpret_cast<longlong *>(tree3[1]); /* 7128 */
            while (cVar2 == '\0') {               /* Ghidra 7129-7133 */
                cVar2 = *reinterpret_cast<char *>(
                    reinterpret_cast<char *>(
                        *reinterpret_cast<longlong *>(
                            reinterpret_cast<char *>(lVar8) + 0x10)) + 0x19);
                lVar5 = lVar8;                     /* Ghidra 7131 */
                lVar8 = *reinterpret_cast<longlong **>( /* Ghidra 7132 */
                    reinterpret_cast<char *>(lVar8) + 0x10);
            }
            tree3[2] = reinterpret_cast<longlong>(lVar5); /* Ghidra 7134 */
        } else {
            tree3[0] = reinterpret_cast<longlong>(tree3); /* Ghidra 7137 */
            tree3[2] = reinterpret_cast<longlong>(tree3); /* Ghidra 7138 */
        }
        FUN_140293c50(&suc,                     /* Ghidra 7140: S copy —
                                                 * clobber q_c8/q_d0 */
                      reinterpret_cast<char *>(entry) + 8);
        hp = reinterpret_cast<long long **>(&suc.h0);   /* Ghidra 7141 */
        flag = 0xb0;                             /* Ghidra 7142: uVar17 */
    }

    /* ---- Ghidra 7144-7205: tail — swap holder 6 qword vào param_2;
     * holder local nhận tree rỗng t3; reset str; cleanup theo flag;
     * destroy gate holder; return param_2. ---- */
    param2[0] = 0;                        /* Ghidra 7144 */
    param2[1] = 0;                        /* Ghidra 7145 */
    holder[3] = static_cast<long long>(flag); /* Ghidra 7146: local_1c8 =
                                               * uVar17 */
    longlong *plVar13;                   /* Ghidra 6866: declared tại top —
                                          * vacuous init để goto lab_dacd
                                          * (@6968) không cắt initialization */
    plVar13 = reinterpret_cast<long long *>(/* Ghidra 7147: t3 */
        FUN_140e361a4(0x58));
    plVar13[0] = reinterpret_cast<long long>(plVar13);    /* Ghidra 7148 */
    plVar13[1] = reinterpret_cast<long long>(plVar13);    /* Ghidra 7149 */
    plVar13[2] = reinterpret_cast<long long>(plVar13);    /* Ghidra 7150 */
    *reinterpret_cast<uint16_t *>(plVar13 + 3) = 0x101;   /* Ghidra 7151 */
    param2[0] = reinterpret_cast<long long>(*hp);  /* Ghidra 7152 */
    *hp = plVar13;                                /* Ghidra 7153 */
    plVar13 = reinterpret_cast<long long *>(param2[1]); /* Ghidra 7154 */
    param2[1] = reinterpret_cast<long long>(hp[1]);      /* Ghidra 7155 */
    hp[1] = plVar13;                                /* Ghidra 7156 */
    plVar13 = reinterpret_cast<long long *>(hp[3]);      /* Ghidra 7157 */
    param2[2] = reinterpret_cast<long long>(hp[2]);      /* Ghidra 7158 */
    param2[3] = reinterpret_cast<long long>(plVar13);    /* Ghidra 7159 */
    plVar13 = reinterpret_cast<long long *>(hp[5]);      /* Ghidra 7160 */
    param2[4] = reinterpret_cast<long long>(hp[4]);      /* Ghidra 7161 */
    param2[5] = reinterpret_cast<long long>(plVar13);    /* Ghidra 7162 */
    hp[4] = nullptr;                                /* Ghidra 7163 */
    hp[5] = reinterpret_cast<long long *>(0xf);     /* Ghidra 7164 */
    *reinterpret_cast<unsigned char *>(
        reinterpret_cast<char *>(hp) + 0x10) = 0;  /* Ghidra 7165: byte tại hp_base+0x10 */
    /* Ghidra 7166-7173: cleanup — dtor mapStringHolder của holder suc
     * (flag 0x10, success path) rồi hFail (flag 8, fail path). */
    if ((flag & 0x10) != 0) {
        flag &= ~0x10ULL;                          /* Ghidra 7167 */
        mapStringHolderDtor(                      /* Ghidra 7168 */
            reinterpret_cast<MapStringHolder *>(&suc.h0));
    }
    if ((flag & 8) != 0) {
        flag &= ~8ULL;                            /* Ghidra 7171 */
        mapStringHolderDtor(                      /* Ghidra 7172 */
            reinterpret_cast<MapStringHolder *>(&hFail.h0));
    }
    /* Ghidra 7174-7178: clear tree tại &local_178 (fail path: local_178 =
     * tree2 @7099) rồi free. local_178[1] = tree2[1] = tree2 (self-link
     * @7084) — cùng idiom với mapStringHolderDtor @src 5597. */
    if ((flag & 4) != 0) {
        flag &= ~4ULL;                           /* Ghidra 7175 */
        FUN_1403e9060(&slot_178, &slot_178,      /* Ghidra 7176 */
                      *reinterpret_cast<long long *>(slot_178 + 8));
        thunk_FUN_140e3676c(                     /* Ghidra 7177 */
            reinterpret_cast<void *>(slot_178));
    }
    /* Ghidra 7179-7188: free string@0x130 nếu cap > 0xF (fail path đã
     * reset 0xf @7095 → không free). */
    if ((flag & 2) != 0 && slot_130 > 0xF) {
        void *pvVar12 = slot_148;                /* Ghidra 7180 */
        if (slot_130 + 1 > 0xfff &&
            (pvVar12 = *reinterpret_cast<void **>(
                 reinterpret_cast<char *>(slot_148) - 8),
             0x1f < static_cast<unsigned long long>(
                 reinterpret_cast<char *>(slot_148) -
                 reinterpret_cast<char *>(pvVar12) - 8)))
            _invalid_parameter_noinfo_noreturn(); /* Ghidra 7185 */
        thunk_FUN_140e3676c(pvVar12);            /* Ghidra 7187 */
    }
    /* Ghidra 7189-7199: free s128 heap. */
    if (s128.cap > 0xF) {
        void *pvVar16 =                         /* Ghidra 7190:
                                                 * CONCAT71(uStack_127,
                                                 * local_128) = qword@0x128 */
            reinterpret_cast<void *>(s128.ptr);
        void *pvVar12 = pvVar16;                /* Ghidra 7191 */
        if (s128.cap + 1 > 0xfff &&
            (pvVar12 = *reinterpret_cast<void **>(
                 reinterpret_cast<char *>(pvVar16) - 8),
             0x1f < static_cast<unsigned long long>(
                 reinterpret_cast<char *>(pvVar16) -
                 reinterpret_cast<char *>(pvVar12) - 8)))
            _invalid_parameter_noinfo_noreturn(); /* Ghidra 7196 */
        thunk_FUN_140e3676c(pvVar12);            /* Ghidra 7198 */
    }
    s128.size = 0;                              /* Ghidra 7200: local_118 */
    s128.cap = 0xf;                             /* Ghidra 7201: local_110 */
    *reinterpret_cast<unsigned char *>(&s128.ptr) = 0; /* Ghidra 7202:
                                                        * local_128 = 0 */

lab_dacd:                                       /* Ghidra 7203 */
    FUN_140436f70(holder);                      /* Ghidra 7204 */
    return param2;                               /* Ghidra 7205 */
}

/* ============================================================================
 * [VA: 0x14044db20 | MOBILeditForensic.exe.c:711855 | FUN_14044db20]
 * Reconstructed: androidDecrypt::support::CFileBased::findSyntheticPasswordHandle
 *                (EVIDENCE: RTTI string @src:6079 —
 *                "androidDecrypt::support::CFileBased::findSyntheticPasswordHandle(unsigned int)const")
 * Original unit: CFileBased.cpp (range 2 — dải VA + RTTI)
 * Evidence:      literals "/data/system/locksettings.db" (7260/7286/7365),
 *                "Failed to open %s" (7286, qCritical 3),
 *                "SELECT value FROM locksettings WHERE name='sp-handle' and user=" (7309),
 *                "Failed to get sp-handle from %s: %s" (7364, qCritical 3);
 *                std::_Func_impl_no_alloc<>::vftable callback (7295).
 * Ghidra 7211-7382: mở SQLite DB locksettings.db → query sp-handle theo
 *                userId (param_2) → trả uint64_t spHandle (0 nếu lỗi).
 * ============================================================================ */
uint64_t findSyntheticPasswordHandle(void **param1, uint32_t userId,
                                     uint64_t unusedParam3, int64_t logCtx)
{
    (void)unusedParam3;
    static const char kLockSettingsDb[] = "/data/system/locksettings.db";

    /* Ghidra 7253-7260: dbPath = "/data/system/locksettings.db" (0x1c = 28B). */
    MsvcStdString dbPath = {};
    dbPath.u.heap_ptr = static_cast<char *>(FUN_140e361a4(0x20));
    dbPath.size = 0x1c;
    dbPath.capacity = 0x1f;
    memcpy(dbPath.u.heap_ptr, kLockSettingsDb, 0x1d);

    /* Ghidra 7261-7269: bump refcount ctrl (param_1[1]+8) + open SQLite DB. */
    if (param1[1] != nullptr) {
        LOCK();
        *reinterpret_cast<int *>(reinterpret_cast<char *>(param1[1]) + 8) += 1;
        UNLOCK();
    }
    void *ownerPair[2] = { param1[0], param1[1] };
    uint64_t dbHandle[3] = {};                    /* Ghidra local_e0[3] */
    FUN_140484800(dbHandle, ownerPair, &dbPath);

    /* Ghidra 7270-7281: free dbPath heap + reset SSO. */
    if (dbPath.capacity > 0xF)
        thunk_FUN_140e3676c(dbPath.u.heap_ptr);
    dbPath.size = 0;
    dbPath.capacity = 0xF;
    dbPath.u.heap_ptr = static_cast<char *>(clearLowByte(dbPath.u.heap_ptr));

    uint64_t result = 0;
    /* Ghidra 7282-7290: kiểm tra DB mở thành công. */
    if (static_cast<char>(FUN_140484c70(dbHandle)) == '\0') {
        MsvcStdString msgSlot = {};
        const char *msg = reinterpret_cast<const char *>(
            FUN_140482120(&msgSlot, "Failed to open %s",
                          reinterpret_cast<int64_t>(kLockSettingsDb), logCtx));
        logMsg(param1[0], 3, msg);
    } else {
        /* Ghidra 7292-7306: std::function callback frame (0x40 byte inline
         * _Func_impl_no_alloc: vftable @+0x00, &spHandle @+0x08, param_1 @+0x10,
         * self-ptr @+0x38; mirror capture SpHandleOut @+0x40). */
        uint64_t spHandle = 0;                    /* Ghidra local_100 */
        struct SpCallbackFunc {
            const void *vft;                      /* local_c8 */
            uint64_t *outPtr;                     /* local_c0 */
            void **ownerHolder;                   /* puStack_b8 */
            uint64_t pad[4];
            void *implPtr;                        /* local_90 */
        } cb = {};
        cb.vft = std__Func_impl_no_alloc_vftable;
        cb.outPtr = &spHandle;
        cb.ownerHolder = param1;
        cb.implPtr = &cb;

        /* Ghidra 7297-7303: unsigned decimal format userId → digits. */
        char numBuf[16];
        char *p = numBuf + sizeof(numBuf);
        uint32_t u = userId;
        char lastQuot = 0;
        do {
            --p;
            lastQuot = static_cast<char>(static_cast<uint64_t>(u) / 10);
            *p = static_cast<char>(u) + lastQuot * -10 + '0';
            u = static_cast<uint32_t>(static_cast<uint64_t>(u) / 10);
        } while (u != 0);

        /* Ghidra 7307-7331: dựng câu SQL bằng prepend vào userStr rồi move sang sqlStr. */
        MsvcStdString userStr = {};               /* Ghidra local_48..local_30 */
        FUN_14041c8a0(&userStr, p, numBuf + sizeof(numBuf));
        MsvcStdString *built = reinterpret_cast<MsvcStdString *>(
            FUN_140443a30(&userStr, 0,
                          "SELECT value FROM locksettings WHERE name='sp-handle' and user=",
                          0x3f));
        MsvcStdString sqlStr = *built;            /* Ghidra 7311-7314: move */
        built->size = 0;
        built->capacity = 0xF;
        built->u.inline_buf[0] = lastQuot;        /* Ghidra 7331: *pcVar12 = cVar9 */

        /* Ghidra 7332: exec SQL query với callback. */
        uint64_t ok = FUN_140484540(dbHandle, &sqlStr, &cb, 0);

        /* Ghidra 7333-7355: free sqlStr + userStr. */
        if (sqlStr.capacity > 0xF)
            thunk_FUN_140e3676c(sqlStr.u.heap_ptr);
        sqlStr.size = 0;
        sqlStr.capacity = 0xF;
        sqlStr.u.heap_ptr = static_cast<char *>(clearLowByte(sqlStr.u.heap_ptr));
        if (userStr.capacity > 0xF)
            thunk_FUN_140e3676c(userStr.u.heap_ptr);

        result = spHandle;                        /* Ghidra 7356 */
        if (static_cast<char>(ok) == '\0') {
            /* Ghidra 7357-7378: query thất bại → đọc DB error + log qCritical(3). */
            MsvcStdString errStr = {};
            MsvcStdString *errPtr = reinterpret_cast<MsvcStdString *>(
                FUN_140484c90(dbHandle, &errStr));
            const char *errData = msvcStrData(errPtr);
            MsvcStdString msgSlot = {};
            const char *msg = reinterpret_cast<const char *>(
                FUN_140482120(&msgSlot, "Failed to get sp-handle from %s: %s",
                              reinterpret_cast<int64_t>(kLockSettingsDb),
                              reinterpret_cast<int64_t>(errData)));
            logMsg(param1[0], 3, msg);
            result = 0;
            if (errStr.capacity > 0xF)
                thunk_FUN_140e3676c(errStr.u.heap_ptr);
        }
    }

    /* Ghidra 7380-7381: close/dtor SQLite DB wrapper. */
    FUN_140483e80(dbHandle);
    return result;
}

/* ============================================================================
 * [VA: 0x14044deb0 | MOBILeditForensic.exe.c:712032 | FUN_14044deb0]
 * Reconstructed: androidDecrypt::support::computeKeyRefHex
 *                (INFERRED — Android FBE raw_ref = hex(truncate_8B(SHA512(SHA512(key)))))
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 7387-7493: copy key → sha512 lần 1 (FUN_1404873b0) → sha512 lần 2
 *                → lấy tối đa 8 byte đầu → hex encode (FUN_1404814b0(..., 1)).
 * ============================================================================ */
MsvcStdString *computeKeyRefHex(void *unusedThis, MsvcStdString *outHex,
                                const MsvcStdString *rawKey)
{
    (void)unusedThis;
    /* Ghidra 7416-7425: copy rawKey data vào local_78. */
    MsvcStdString keyCopy = {};
    FUN_1400ff800(&keyCopy, msvcStrData(rawKey), rawKey->size);

    /* Ghidra 7426-7427: double SHA-512. */
    MsvcStdString hash1 = {};
    MsvcStdString hash2 = {};
    MsvcStdString *h1 = FUN_1404873b0(&hash1, &keyCopy);
    MsvcStdString *h2 = FUN_1404873b0(&hash2, h1);

    /* Ghidra 7428-7440: lấy min(8, h2->size) byte đầu → hex encode (mode '\x01'). */
    MsvcStdString prefix8 = {};
    size_t take = (h2->size < 8) ? h2->size : 8;
    FUN_1400ff800(&prefix8, msvcStrData(h2), take);
    FUN_1404814b0(outHex, reinterpret_cast<const char *>(&prefix8), '\x01');

    /* Ghidra 7441-7491: giải phóng 4 chuỗi tạm theo đúng thứ tự ngược. */
    if (prefix8.capacity > 0xF)
        thunk_FUN_140e3676c(prefix8.u.heap_ptr);
    if (hash2.capacity > 0xF)
        thunk_FUN_140e3676c(hash2.u.heap_ptr);
    if (hash1.capacity > 0xF)
        thunk_FUN_140e3676c(hash1.u.heap_ptr);
    if (keyCopy.capacity > 0xF)
        thunk_FUN_140e3676c(keyCopy.u.heap_ptr);

    return outHex;
}

/* ---- forward decl: FUN_14044ede0 dùng bởi stretchVoldKey (e0b0 @7623) ---- */
MsvcStdString *personalizeSecdiscardableHash(void *unusedThis,
                                             MsvcStdString *outHash,
                                             const MsvcStdString *prefix,
                                             const MsvcStdString *secdiscardable);

/* ============================================================================
 * [VA: 0x14044e0b0 | MOBILeditForensic.exe.c:712144 | FUN_14044e0b0]
 * Reconstructed: androidDecrypt::support::stretchVoldKey
 *                (INFERRED — Android vold KeyUtil::stretchSecret + appId/
 *                secdiscardable personalization "Android secdiscardable SHA512")
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Evidence:      literals "nopassword" (7583), "Android secdiscardable SHA512"
 *                (7620), "scrypt " (0x20747079726373 LE @7698),
 *                "Unknown stretching type: %s" (7716, qCritical 3),
 *                "scrypt failed with params: %s" (7807, qCritical 3),
 *                "Unable to parse scrypt params in stretching: %s" (7832, qCritical 3).
 * Ghidra 7498-7842:
 *   - stretching == "nopassword" (10B) → stretched = "";
 *   - stretching == "none" (4B @DAT_141918f80) → stretched = password;
 *   - stretching bắt đầu bằng "scrypt " (7B) → tách phần sau theo ':' thành
 *     3 số nf:rf:pf (vector 3×0x20 = 0x60 byte) → scrypt(password, salt,
 *     1<<nf, 1<<rf, 1<<pf, outLen=0x40) qua FUN_140486e10;
 *   - nếu secdiscardable (param_6) không rỗng → secHash =
 *     personalizeSecdiscardableHash("Android secdiscardable SHA512", param_6);
 *   - out (param_2) = secHash + stretched.
 * ============================================================================ */
MsvcStdString *stretchVoldKey(void **param1, MsvcStdString *out,
                              const MsvcStdString *password,
                              const MsvcStdString *stretching,
                              const MsvcStdString *salt,
                              const MsvcStdString *secdiscardable)
{
    MsvcStdString stretched = {};                 /* Ghidra local_158..uStack_140 */
    stretched.capacity = 0xF;
    MsvcStdString secHash = {};                   /* Ghidra local_f8..pppppuStack_e0 */
    secHash.capacity = 0xF;

    const char *stretchData = msvcStrData(stretching);
    /* Ghidra 7582-7591: "nopassword" → stretched giữ rỗng. */
    if (stretching->size == 10 && memcmp(stretchData, "nopassword", 10) == 0) {
        goto combine_app_id;
    }
    /* Ghidra 7596-7606: "none" (4B @DAT_141918f80 — cùng literal với f980
     * "defaulting to none" @8856) → stretched = password. */
    if (stretching->size == 4 && memcmp(stretchData, "none", 4) == 0) {
        if (&stretched != password) {
            FUN_140295800(&stretched, msvcStrData(password), password->size);
        }
        goto combine_app_id;
    }

    /* Ghidra 7695-7717: kiểm tra prefix "scrypt " (0x20747079726373 LE, len 7). */
    {
        MsvcStdString scryptPrefix = {};
        memcpy(scryptPrefix.u.inline_buf, "scrypt ", 8);
        scryptPrefix.size = 7;
        scryptPrefix.capacity = 0xF;
        uint32_t hasPrefix = FUN_140482040(stretching, &scryptPrefix);
        if (scryptPrefix.capacity > 0xF)
            thunk_FUN_140e3676c(scryptPrefix.u.heap_ptr);

        if (static_cast<char>(hasPrefix) == '\0') {
            MsvcStdString msgSlot = {};
            const char *msg = reinterpret_cast<const char *>(
                FUN_140482120(&msgSlot, "Unknown stretching type: %s",
                              reinterpret_cast<int64_t>(msvcStrData(stretching)),
                              reinterpret_cast<int64_t>(stretching)));
            logMsg(param1[0], 3, msg);
            resetEmptySso(out);
            return out;
        }
    }

    /* Ghidra 7719-7785: tách substr(7) theo ':' → 3 tham số log2 N, r, p. */
    {
        if (stretching->size < 7)
            FUN_140313790();                      /* Ghidra 7728: _Xout_of_range */

        MsvcStdString paramPart = {};
        FUN_1400ff800(&paramPart, msvcStrData(stretching) + 7, stretching->size - 7);

        MsvcStdString delim = {};
        delim.u.inline_buf[0] = ':';             /* Ghidra 7743: 0x3a */
        delim.size = 1;
        delim.capacity = 0xF;

        MsvcStdString partCopy = {};
        FUN_140293c50(&partCopy, &paramPart);

        struct StrVec {
            MsvcStdString *begin;
            MsvcStdString *end;
            MsvcStdString *cap;
        } tokens = {};
        FUN_140482230(&tokens, &partCopy, &delim);

        if (delim.capacity > 0xF)
            thunk_FUN_140e3676c(delim.u.heap_ptr);

        int64_t nf = 0, rf = 0, pf = 0;
        bool parseErr = true;
        uint8_t dummyTag = 0;
        /* Ghidra 7759-7774: đúng 3 phần tử (3 * 0x20 = 0x60 byte). */
        if (((reinterpret_cast<char *>(tokens.end) -
              reinterpret_cast<char *>(tokens.begin)) & ~0x1FULL) == 0x60) {
            if (static_cast<char>(stoiHelper(&dummyTag, &tokens.begin[0], &nf)) != '\0' &&
                static_cast<char>(stoiHelper(&dummyTag, &tokens.begin[1], &rf)) != '\0' &&
                static_cast<char>(stoiHelper(&dummyTag, &tokens.begin[2], &pf)) != '\0') {
                parseErr = false;
            }
        }

        FUN_14030e8b0(&tokens);                   /* Ghidra 7775 */
        if (paramPart.capacity > 0xF)
            thunk_FUN_140e3676c(paramPart.u.heap_ptr);

        if (parseErr) {
            /* Ghidra 7827-7841 */
            MsvcStdString msgSlot = {};
            const char *msg = reinterpret_cast<const char *>(
                FUN_140482120(&msgSlot,
                              "Unable to parse scrypt params in stretching: %s",
                              reinterpret_cast<int64_t>(msvcStrData(stretching)),
                              reinterpret_cast<int64_t>(stretching)));
            logMsg(param1[0], 3, msg);
            resetEmptySso(out);
            return out;
        }

        /* Ghidra 7787-7825: scrypt KDF với N = 1<<nf, r = 1<<rf, p = 1<<pf,
         * outLen = 0x40 (64B). Ghidra đặt N vào vị trí param#4 của FUN_140486e10. */
        uint64_t scryptN = static_cast<uint64_t>(1 << (static_cast<uint8_t>(nf) & 0x1f));
        uint32_t scryptR = 1U << (static_cast<uint8_t>(rf) & 0x1f);
        uint32_t scryptP = 1U << (static_cast<uint8_t>(pf) & 0x1f);

        TwoStringHolder holder = {};              /* Ghidra local_b8 */
        FUN_140486e10(&holder, password, salt, scryptN, scryptR, scryptP, 0x40);
        if (static_cast<uint8_t>(holder.field00) == 0) {
            /* Ghidra 7793-7815: log lỗi scrypt + params rồi trả chuỗi rỗng. */
            MsvcStdString msgSlot1 = {};
            const char *msg1 = reinterpret_cast<const char *>(
                FUN_140482120(&msgSlot1, "%s",
                              reinterpret_cast<int64_t>(msvcStrData(&holder.strB)),
                              static_cast<int64_t>(scryptN)));
            logMsg(param1[0], 3, msg1);

            MsvcStdString msgSlot2 = {};
            const char *msg2 = reinterpret_cast<const char *>(
                FUN_140482120(&msgSlot2, "scrypt failed with params: %s",
                              reinterpret_cast<int64_t>(msvcStrData(stretching)),
                              static_cast<int64_t>(scryptN)));
            logMsg(param1[0], 3, msg2);

            resetEmptySso(out);
            clearTwoStrings(&holder);
            return out;
        }

        /* Ghidra 7817-7825: move derived key (strA) → stretched. */
        stretched = holder.strA;
        holder.strA.size = 0;
        holder.strA.capacity = 0xF;
        holder.strA.u.inline_buf[0] = '\0';
        clearTwoStrings(&holder);
    }

combine_app_id:
    /* Ghidra 7608-7658: nếu có secdiscardable → SHA512(pad128("Android secdiscardable SHA512") || secdiscardable). */
    if (secdiscardable->size != 0) {
        static const char kSecPrefix[] = "Android secdiscardable SHA512";
        MsvcStdString prefixStr = {};
        size_t pLen = 0;
        while (kSecPrefix[pLen] != '\0')
            pLen++;
        FUN_1400ff800(&prefixStr, kSecPrefix, pLen);

        MsvcStdString tmpHash = {};
        MsvcStdString *res = personalizeSecdiscardableHash(
            param1, &tmpHash, &prefixStr, secdiscardable);
        if (&secHash != res) {
            secHash = *res;
            res->size = 0;
            res->capacity = 0xF;
            res->u.inline_buf[0] = '\0';
        }
        if (tmpHash.capacity > 0xF)
            thunk_FUN_140e3676c(tmpHash.u.heap_ptr);
        if (prefixStr.capacity > 0xF)
            thunk_FUN_140e3676c(prefixStr.u.heap_ptr);
    }

    /* Ghidra 7659-7693: out = secHash + stretched. */
    if (0x7fffffffffffffffULL - secHash.size < stretched.size)
        FUN_1400e7ad0();
    FUN_140434dc0(out, 0, &secHash,
                  msvcStrData(&secHash), secHash.size,
                  msvcStrData(&stretched), stretched.size);

    if (secHash.capacity > 0xF)
        thunk_FUN_140e3676c(secHash.u.heap_ptr);
    if (stretched.capacity > 0xF)
        thunk_FUN_140e3676c(stretched.u.heap_ptr);
    return out;
}

/* ============================================================================
 * [VA: 0x14044e830 | MOBILeditForensic.exe.c:712494 | FUN_14044e830]
 * Reconstructed: androidDecrypt::support::listAndroidUserIds
 *                (INFERRED — liệt kê user IDs trong "/data/system/users":
 *                ưu tiên các tệp "<digits>.xml", nếu rỗng fallback sang các
 *                mục tên toàn chữ số "<digits>")
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Evidence:      literal "/data/system/users" (7906), ".xml" (0x6c6d782e LE
 *                @7928/7940), stoi throws "invalid stoi argument" /
 *                "stoi argument out of range" (7998/8002/8041/8045);
 *                owner->vft[4] (+0x20) = listDirectory(owner, dirPath, outVec).
 * Ghidra 7847-8061: trả std::vector<int32_t> vào param_2 ({begin, end, cap}).
 * ============================================================================ */
struct MsvcStdVectorInt32 {
    int32_t *begin;
    int32_t *end;
    int32_t *cap;
};

MsvcStdVectorInt32 *listAndroidUserIds(void **param1, MsvcStdVectorInt32 *outUsers)
{
    outUsers->begin = nullptr;
    outUsers->end = nullptr;
    outUsers->cap = nullptr;

    /* Ghidra 7896-7916: gọi owner->vft[4] (+0x20) trên "/data/system/users". */
    struct StrVec {
        MsvcStdString *begin;
        MsvcStdString *end;
        MsvcStdString *cap;
    } entries = {};

    MsvcStdString usersDir = {};
    usersDir.u.heap_ptr = static_cast<char *>(FUN_140e361a4(0x20));
    usersDir.size = 0x12;
    usersDir.capacity = 0x1f;
    memcpy(usersDir.u.heap_ptr, "/data/system/users", 0x13);

    void *owner = param1[0];
    typedef char (*ListDirFn)(void *self, const MsvcStdString *dir, void *outVec);
    long long *vft = *reinterpret_cast<long long **>(owner);
    reinterpret_cast<ListDirFn>(vft[4])(owner, &usersDir, &entries);

    if (usersDir.capacity > 0xF)
        thunk_FUN_140e3676c(usersDir.u.heap_ptr);

    /* Ghidra 7919-8016: pass 1 — tìm các file "<digits>.xml" (0x6c6d782e). */
    for (MsvcStdString *it = entries.begin; it != entries.end; ++it) {
        const char *name = msvcStrData(it);
        uint64_t len = it->size;
        bool isUserXml = false;

        if (len >= 4 &&
            *reinterpret_cast<const uint32_t *>(name + (len - 4)) == 0x6c6d782eU) {
            /* Ghidra 7937-7945: tìm vị trí ".xml" đầu tiên bằng memchr('.'). */
            uint64_t xmlPos = ~0ULL;
            const void *pDot = memchr(name, '.', static_cast<size_t>(len - 3));
            while (pDot != nullptr) {
                if (*reinterpret_cast<const uint32_t *>(pDot) == 0x6c6d782eU) {
                    xmlPos = static_cast<uint64_t>(
                        reinterpret_cast<const char *>(pDot) - name);
                    break;
                }
                const char *next = reinterpret_cast<const char *>(pDot) + 1;
                size_t rem = static_cast<size_t>((name + (len - 3)) - next);
                pDot = memchr(next, '.', rem);
            }

            uint64_t stemLen = (xmlPos < len) ? xmlPos : len;
            MsvcStdString stem = {};
            FUN_1400ff800(&stem, name, static_cast<size_t>(stemLen));

            const char *sd = msvcStrData(&stem);
            isUserXml = true;
            for (uint64_t i = 0; i < stem.size; ++i) {
                if (isdigit(static_cast<unsigned char>(sd[i])) == 0) {
                    isUserXml = false;
                    break;
                }
            }
            if (stem.capacity > 0xF)
                thunk_FUN_140e3676c(stem.u.heap_ptr);
        }

        if (isUserXml) {
            /* Ghidra 7989-8013: stoi + push_back vào outUsers. */
            int *err = _errno();
            const char *s = msvcStrData(it);
            char *endPtr = nullptr;
            *err = 0;
            long val = strtol(s, &endPtr, 10);
            if (s == endPtr)
                std::_Xinvalid_argument("invalid stoi argument");
            if (*err == 0x22 /* ERANGE */)
                std::_Xout_of_range("stoi argument out of range");

            int32_t v32 = static_cast<int32_t>(val);
            if (outUsers->end == outUsers->cap) {
                FUN_1403cb540(outUsers, outUsers->end, &v32);
            } else {
                *outUsers->end = v32;
                outUsers->end += 1;
            }
        }
    }

    /* Ghidra 8019-8058: pass 2 — nếu chưa có ".xml", thử thư mục tên toàn chữ số. */
    if (outUsers->begin == outUsers->end) {
        for (MsvcStdString *it = entries.begin; it != entries.end; ++it) {
            const char *s = msvcStrData(it);
            bool allDigits = true;
            for (uint64_t i = 0; i < it->size; ++i) {
                if (isdigit(static_cast<unsigned char>(s[i])) == 0) {
                    allDigits = false;
                    break;
                }
            }
            if (!allDigits)
                continue;

            int *err = _errno();
            char *endPtr = nullptr;
            *err = 0;
            long val = strtol(s, &endPtr, 10);
            if (s == endPtr)
                std::_Xinvalid_argument("invalid stoi argument");
            if (*err == 0x22 /* ERANGE */)
                std::_Xout_of_range("stoi argument out of range");

            int32_t v32 = static_cast<int32_t>(val);
            if (outUsers->end == outUsers->cap) {
                FUN_1403cb540(outUsers, outUsers->end, &v32);
            } else {
                *outUsers->end = v32;
                outUsers->end += 1;
            }
        }
    }

    FUN_14030e8b0(&entries);                      /* Ghidra 8059 */
    return outUsers;
}

/* ============================================================================
 * [VA: 0x14044ec90 | MOBILeditForensic.exe.c:712714 | FUN_14044ec90]
 * Reconstructed: androidDecrypt::support::parseColonScryptTriple
 *                (INFERRED — tách chuỗi "N:r:p" theo ':' thành 3 số nguyên
 *                qua stoiHelper; trả 1 nếu đúng 3 phần tử hợp lệ, 0 nếu sai)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 8066-8121: delim = ":" (0x3a) → FUN_140482230 → kiểm tra byte-span
 *                == 0x60 (3 × MsvcStdString) → 3× stoiHelper (FUN_14044bd40).
 * ============================================================================ */
uint64_t parseColonScryptTriple(const MsvcStdString *inStr,
                                int64_t *outN, int64_t *outR, int64_t *outP)
{
    MsvcStdString delim = {};
    delim.u.inline_buf[0] = ':';                  /* Ghidra 8088: 0x3a */
    delim.size = 1;
    delim.capacity = 0xF;

    MsvcStdString copyStr = {};
    FUN_140293c50(&copyStr, inStr);               /* Ghidra 8089 */

    struct StrVec {
        MsvcStdString *begin;
        MsvcStdString *end;
        MsvcStdString *cap;
    } tokens = {};
    FUN_140482230(&tokens, &copyStr, &delim);     /* Ghidra 8090 */

    if (delim.capacity > 0xF)
        thunk_FUN_140e3676c(delim.u.heap_ptr);

    uint64_t ok = 0;
    uint8_t dummyTag = 0;
    /* Ghidra 8104-8116: 3 phần tử × 0x20B = 0x60B. */
    if (((reinterpret_cast<char *>(tokens.end) -
          reinterpret_cast<char *>(tokens.begin)) & ~0x1FULL) == 0x60) {
        if (static_cast<char>(stoiHelper(&dummyTag, &tokens.begin[0], outN)) != '\0' &&
            static_cast<char>(stoiHelper(&dummyTag, &tokens.begin[1], outR)) != '\0' &&
            static_cast<char>(stoiHelper(&dummyTag, &tokens.begin[2], outP)) != '\0') {
            ok = 1;
        }
    }

    FUN_14030e8b0(&tokens);                       /* Ghidra 8119 */
    return ok;
}

/* ============================================================================
 * [VA: 0x14044ede0 | MOBILeditForensic.exe.c:712775 | FUN_14044ede0]
 * Reconstructed: androidDecrypt::support::personalizeSecdiscardableHash
 *                (INFERRED — zero-pad/truncate prefix tới đúng 0x80 (128) byte,
 *                nối secdiscardable phía sau, rồi băm SHA-512 qua FUN_1404873b0;
 *                tương ứng Android Personalization / secdiscardableHash)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 8126-8260.
 * ============================================================================ */
MsvcStdString *personalizeSecdiscardableHash(void *unusedThis,
                                             MsvcStdString *outHash,
                                             const MsvcStdString *prefix,
                                             const MsvcStdString *secdiscardable)
{
    (void)unusedThis;
    /* Ghidra 8150-8174: copy prefix rồi resize(0x80, '\0'). */
    MsvcStdString padded = {};
    FUN_140293c50(&padded, prefix);
    if (padded.size < 0x80) {
        uint64_t fill = 0x80 - padded.size;
        if (padded.capacity - padded.size < fill) {
            FUN_14030e3d0(reinterpret_cast<long long *>(&padded),
                          fill, 0, fill, '\0');
        } else {
            uint64_t oldSize = padded.size;
            padded.size = 0x80;
            char *dst = (padded.capacity > 0xF)
                      ? padded.u.heap_ptr
                      : padded.u.inline_buf;
            memset(dst + oldSize, 0, static_cast<size_t>(fill));
            dst[oldSize + fill] = '\0';
        }
    } else {
        padded.size = 0x80;
        char *dst = (padded.capacity > 0xF)
                  ? padded.u.heap_ptr
                  : padded.u.inline_buf;
        dst[0x80] = '\0';
    }

    /* Ghidra 8175-8233: combined = padded (0x80B) || secdiscardable. */
    uint64_t pSize = padded.size;
    uint64_t sSize = secdiscardable->size;
    if (0x7fffffffffffffffULL - pSize < sSize)
        FUN_1400e7ad0();

    MsvcStdString combined = {};
    uint64_t total = pSize + sSize;
    uint64_t cap = 0xF;
    char *buf = combined.u.inline_buf;
    if (total > 0xF) {
        cap = total | 0xF;
        if (cap < 0x16)
            cap = 0x16;
        buf = static_cast<char *>(FUN_140e361a4(static_cast<size_t>(cap + 1)));
        combined.u.heap_ptr = buf;
    }
    combined.size = total;
    combined.capacity = cap;
    memcpy(buf, msvcStrData(&padded), static_cast<size_t>(pSize));
    memcpy(buf + pSize, msvcStrData(secdiscardable), static_cast<size_t>(sSize));
    buf[total] = '\0';

    /* Ghidra 8234: outHash ← SHA-512(combined). */
    FUN_1404873b0(outHash, &combined);

    /* Ghidra 8235-8259: free combined + padded. */
    if (combined.capacity > 0xF)
        thunk_FUN_140e3676c(combined.u.heap_ptr);
    if (padded.capacity > 0xF)
        thunk_FUN_140e3676c(padded.u.heap_ptr);

    return outHash;
}

/* ============================================================================
 * VoldEncryptedKeyEntry — 6 × MsvcStdString = 0xc0 (192) byte
 * Layout từ FUN_14044f980 (readVoldKeyDirectory @8730-8955) & FUN_14044f190:
 *   +0x00 (qword +0)  version
 *   +0x20 (qword +4)  secdiscardable
 *   +0x40 (qword +8)  stretching
 *   +0x60 (qword +12) salt
 *   +0x80 (qword +16) encrypted_key
 *   +0xa0 (qword +20) keymaster_key_blob
 * ============================================================================ */
struct VoldEncryptedKeyEntry {
    MsvcStdString version;              /* +0x00 */
    MsvcStdString secdiscardable;       /* +0x20 */
    MsvcStdString stretching;           /* +0x40 */
    MsvcStdString salt;                 /* +0x60 */
    MsvcStdString encryptedKey;         /* +0x80 */
    MsvcStdString keymasterKeyBlob;     /* +0xa0 */
};                                      /* sizeof = 0xc0 */

struct MsvcStdVectorVoldKey {
    VoldEncryptedKeyEntry *begin;
    VoldEncryptedKeyEntry *end;
    VoldEncryptedKeyEntry *cap;
};

/* ---- forward decl: FUN_14044f980 dùng bởi f0f0, f190, ffc0 ---- */
uint64_t readVoldKeyDirectory(void **param1, VoldEncryptedKeyEntry *outKey,
                              const MsvcStdString *dirPath);

/* ============================================================================
 * [VA: 0x14044f0b0 | MOBILeditForensic.exe.c:712915 | FUN_14044f0b0]
 * Reconstructed: androidDecrypt::support::pushBackVoldKeyEntry
 *                (INFERRED — std::vector<VoldEncryptedKeyEntry>::push_back)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 8263-8276: còn chỗ → copy-ctor FUN_1403e9f10 + end += 0xc0;
 *                hết chỗ → _Emplace_reallocate FUN_1403e8e20.
 * ============================================================================ */
void pushBackVoldKeyEntry(MsvcStdVectorVoldKey *vec,
                          const VoldEncryptedKeyEntry *entry)
{
    if (vec->end != vec->cap) {
        FUN_1403e9f10(vec->end, entry);
        vec->end = reinterpret_cast<VoldEncryptedKeyEntry *>(
            reinterpret_cast<char *>(vec->end) + 0xc0);
        return;
    }
    FUN_1403e8e20(vec, vec->end, entry);
}

/* ============================================================================
 * [VA: 0x14044f0f0 | MOBILeditForensic.exe.c:712932 | FUN_14044f0f0]
 * Reconstructed: androidDecrypt::support::initializeGlobalDeKey
 *                (INFERRED — đọc system DE key qua readVoldKeyDirectory)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Evidence:      literals "e4crypt_initialize_global_de" (8291, qInfo 1),
 *                "Failed reading system de key" (8298, qCritical 3).
 * Ghidra 8279-8302.
 * ============================================================================ */
bool initializeGlobalDeKey(void **param1, VoldEncryptedKeyEntry *outKey,
                           const MsvcStdString *dirPath, int64_t logCtx)
{
    MsvcStdString msgSlot1 = {};
    const char *m1 = reinterpret_cast<const char *>(
        FUN_140482120(&msgSlot1, "e4crypt_initialize_global_de",
                      reinterpret_cast<int64_t>(dirPath), logCtx));
    logMsg(param1[0], 1, m1);

    uint64_t r = readVoldKeyDirectory(param1, outKey, dirPath);
    bool ok = static_cast<char>(r) != '\0';
    if (!ok) {
        MsvcStdString msgSlot2 = {};
        const char *m2 = reinterpret_cast<const char *>(
            FUN_140482120(&msgSlot2, "Failed reading system de key",
                          reinterpret_cast<int64_t>(dirPath), logCtx));
        logMsg(param1[0], 3, m2);
    }
    return ok;
}

/* ============================================================================
 * [VA: 0x14044f190 | MOBILeditForensic.exe.c:712959 | FUN_14044f190]
 * Reconstructed: androidDecrypt::support::initUser0DeKeys
 *                (INFERRED — quét thư mục "<base>/de/" cho từng userId toàn chữ số,
 *                đọc VoldEncryptedKeyEntry vào vector outKeys)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Evidence:      literals "e4crypt_init_user0" (8386, qInfo 1),
 *                "Skipping non-de-key %s" (8496, qDebug 0),
 *                "Failed reading de key for user %s" (8568, qCritical 3),
 *                "Found de key for user %s" (8580, qInfo 1),
 *                "Unable to open de key directory: %s" (8641, qCritical 3).
 * Ghidra 8308-8703: nối "/de/" (4B @DAT_141cf1744) vào baseDir → listDir →
 *                lọc tên toàn digit + thư mục con không rỗng → readVoldKeyDirectory.
 * ============================================================================ */
bool initUser0DeKeys(void **param1, MsvcStdVectorVoldKey *outKeys,
                     const MsvcStdString *baseDir, int64_t logCtx)
{
    MsvcStdString msgInit = {};
    const char *mInit = reinterpret_cast<const char *>(
        FUN_140482120(&msgInit, "e4crypt_init_user0",
                      reinterpret_cast<int64_t>(baseDir), logCtx));
    logMsg(param1[0], 1, mInit);

    /* Ghidra 8388-8396: deRoot = baseDir + "/de/" (4B @DAT_141cf1744). */
    if (0x7fffffffffffffffULL - baseDir->size < 4)
        FUN_1400e7ad0();
    const char *baseData = msvcStrData(baseDir);
    MsvcStdString deRoot = {};
    FUN_140434dc0(&deRoot, 0, baseDir, baseData, baseDir->size, "/de/", 4);

    struct StrVec {
        MsvcStdString *begin;
        MsvcStdString *end;
        MsvcStdString *cap;
    } entries = {};

    void *owner = param1[0];
    typedef char (*ListDirFn)(void *self, const MsvcStdString *dir, void *outVec);
    long long *vft = *reinterpret_cast<long long **>(owner);

    bool result = false;
    if (reinterpret_cast<ListDirFn>(vft[4])(owner, &deRoot, &entries) == '\0') {
        /* Ghidra 8635-8645 */
        MsvcStdString msgErr = {};
        const char *mErr = reinterpret_cast<const char *>(
            FUN_140482120(&msgErr, "Unable to open de key directory: %s",
                          reinterpret_cast<int64_t>(msvcStrData(&deRoot)),
                          reinterpret_cast<int64_t>(baseData)));
        logMsg(param1[0], 3, mErr);
        FUN_14030e8b0(&entries);
        if (deRoot.capacity > 0xF)
            thunk_FUN_140e3676c(deRoot.u.heap_ptr);
        return false;
    }

    for (MsvcStdString *it = entries.begin; it != entries.end; ++it) {
        /* Ghidra 8409-8468: userDir = deRoot + entryName. */
        uint64_t nameLen = it->size;
        if (0x7fffffffffffffffULL - deRoot.size < nameLen)
            FUN_1400e7ad0();

        MsvcStdString userDir = {};
        uint64_t total = deRoot.size + nameLen;
        uint64_t cap = 0xF;
        char *buf = userDir.u.inline_buf;
        if (total > 0xF) {
            cap = total | 0xF;
            if (cap < 0x16)
                cap = 0x16;
            buf = static_cast<char *>(FUN_140e361a4(static_cast<size_t>(cap + 1)));
            userDir.u.heap_ptr = buf;
        }
        userDir.size = total;
        userDir.capacity = cap;
        memcpy(buf, msvcStrData(&deRoot), deRoot.size);
        memcpy(buf + deRoot.size, msvcStrData(it), static_cast<size_t>(nameLen));
        buf[total] = '\0';

        /* Ghidra 8473-8488: kiểm tra tên toàn digit + thư mục con có tệp. */
        const char *nameData = msvcStrData(it);
        bool validDeDir = true;
        for (uint64_t i = 0; i < nameLen; ++i) {
            if (isdigit(static_cast<unsigned char>(nameData[i])) == 0) {
                validDeDir = false;
                break;
            }
        }

        StrVec subEntries = {};
        if (validDeDir) {
            long long *curVft = *reinterpret_cast<long long **>(param1[0]);
            char subOk = reinterpret_cast<ListDirFn>(curVft[4])(
                param1[0], &userDir, &subEntries);
            if (subOk == '\0' || subEntries.begin == subEntries.end)
                validDeDir = false;
        }

        if (!validDeDir) {
            /* Ghidra 8490-8534: log qDebug(0) "Skipping non-de-key %s". */
            MsvcStdString msgSkip = {};
            const char *mSkip = reinterpret_cast<const char *>(
                FUN_140482120(&msgSkip, "Skipping non-de-key %s",
                              reinterpret_cast<int64_t>(msvcStrData(it)),
                              reinterpret_cast<int64_t>(baseData)));
            logMsg(param1[0], 0, mSkip);
            FUN_14030e8b0(&subEntries);
            if (userDir.capacity > 0xF)
                thunk_FUN_140e3676c(userDir.u.heap_ptr);
            continue;
        }

        /* Ghidra 8537-8592: khởi tạo VoldEncryptedKeyEntry rỗng rồi đọc. */
        VoldEncryptedKeyEntry entry = {};
        entry.version.capacity = 0xF;
        entry.secdiscardable.capacity = 0xF;
        entry.stretching.capacity = 0xF;
        entry.salt.capacity = 0xF;
        entry.encryptedKey.capacity = 0xF;
        entry.keymasterKeyBlob.capacity = 0xF;

        uint64_t readOk = readVoldKeyDirectory(param1, &entry, &userDir);
        if (static_cast<char>(readOk) == '\0') {
            /* Ghidra 8564-8575 + 8677-8690: thất bại → log qCritical(3) & return false. */
            MsvcStdString msgFail = {};
            const char *mFail = reinterpret_cast<const char *>(
                FUN_140482120(&msgFail, "Failed reading de key for user %s",
                              reinterpret_cast<int64_t>(msvcStrData(it)),
                              reinterpret_cast<int64_t>(baseData)));
            logMsg(param1[0], 3, mFail);
            FUN_1403ea9f0(reinterpret_cast<long long>(&entry));
            FUN_14030e8b0(&subEntries);
            if (userDir.capacity > 0xF)
                thunk_FUN_140e3676c(userDir.u.heap_ptr);
            FUN_14030e8b0(&entries);
            if (deRoot.capacity > 0xF)
                thunk_FUN_140e3676c(deRoot.u.heap_ptr);
            return false;
        }

        /* Ghidra 8576-8591: log qInfo(1) + push_back vào outKeys. */
        MsvcStdString msgFound = {};
        const char *mFound = reinterpret_cast<const char *>(
            FUN_140482120(&msgFound, "Found de key for user %s",
                          reinterpret_cast<int64_t>(msvcStrData(it)),
                          reinterpret_cast<int64_t>(baseData)));
        logMsg(param1[0], 1, mFound);

        pushBackVoldKeyEntry(outKeys, &entry);
        FUN_1403ea9f0(reinterpret_cast<long long>(&entry));
        FUN_14030e8b0(&subEntries);
        if (userDir.capacity > 0xF)
            thunk_FUN_140e3676c(userDir.u.heap_ptr);
    }

    /* Ghidra 8662: trả true nếu tìm thấy ít nhất 1 DE key. */
    result = (outKeys->begin != outKeys->end);
    FUN_14030e8b0(&entries);
    if (deRoot.capacity > 0xF)
        thunk_FUN_140e3676c(deRoot.u.heap_ptr);
    return result;
}

/* ============================================================================
 * [VA: 0x14044f980 | MOBILeditForensic.exe.c:713361 | FUN_14044f980]
 * Reconstructed: androidDecrypt::support::readVoldKeyDirectory
 *                (INFERRED — đọc thư mục vold encrypted key:
 *                /version == "1", /encrypted_key, /stretching [default "none"],
 *                /salt, /secdiscardable, /keymaster_key_blob)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Evidence:      literals "/version" (8741), "Failed to read key version" (8763),
 *                "Key version mismatch, expected 1 got %s" (8785),
 *                "/encrypted_key" (8799), "Failed to read encrypted key" (8821),
 *                "/stretching" (8831), "Failed to read key stretching, defaulting to none" (8854),
 *                "/salt" (8865), "Failed to read key salt" (8901),
 *                "/secdiscardable" (8917), "/keymaster_key_blob" (8939);
 *                owner->vft[2] (+0x10) = readFile(owner, pathStr, outStr).
 * Ghidra 8708-8959.
 * ============================================================================ */
uint64_t readVoldKeyDirectory(void **param1, VoldEncryptedKeyEntry *outKey,
                              const MsvcStdString *dirPath)
{
    typedef char (*ReadFileFn)(void *self, const MsvcStdString *path,
                               MsvcStdString *outContent);

    /* 1. /version (Ghidra 8731-8789) */
    {
        if (0x7fffffffffffffffULL - dirPath->size < 8)
            FUN_1400e7ad0();
        const char *dirData = msvcStrData(dirPath);
        MsvcStdString verPath = {};
        FUN_140434dc0(&verPath, 0, dirPath, dirData, dirPath->size, "/version", 8);

        void *owner = param1[0];
        long long *vft = *reinterpret_cast<long long **>(owner);
        char ok = reinterpret_cast<ReadFileFn>(vft[2])(owner, &verPath, &outKey->version);
        bool failed = (ok == '\0' || outKey->version.size == 0);
        if (verPath.capacity > 0xF)
            thunk_FUN_140e3676c(verPath.u.heap_ptr);

        if (failed) {
            MsvcStdString msgSlot = {};
            const char *msg = reinterpret_cast<const char *>(
                FUN_140482120(&msgSlot, "Failed to read key version",
                              reinterpret_cast<int64_t>(&outKey->version),
                              reinterpret_cast<int64_t>(dirData)));
            logMsg(param1[0], 3, msg);
            return 0;
        }

        const char *verData = msvcStrData(&outKey->version);
        if (!(outKey->version.size == 1 && memcmp(verData, "1", 1) == 0)) {
            MsvcStdString msgSlot = {};
            const char *msg = reinterpret_cast<const char *>(
                FUN_140482120(&msgSlot, "Key version mismatch, expected 1 got %s",
                              reinterpret_cast<int64_t>(verData),
                              reinterpret_cast<int64_t>(dirData)));
            logMsg(param1[0], 3, msg);
            return 0;
        }
    }

    /* 2. /encrypted_key (Ghidra 8790-8824) */
    {
        if (0x7fffffffffffffffULL - dirPath->size < 0xe)
            FUN_1400e7ad0();
        const char *dirData = msvcStrData(dirPath);
        MsvcStdString encPath = {};
        FUN_140434dc0(&encPath, 0, dirPath, dirData, dirPath->size, "/encrypted_key", 0xe);

        void *owner = param1[0];
        long long *vft = *reinterpret_cast<long long **>(owner);
        char ok = reinterpret_cast<ReadFileFn>(vft[2])(owner, &encPath, &outKey->encryptedKey);
        bool failed = (ok == '\0' || outKey->encryptedKey.size == 0);
        if (encPath.capacity > 0xF)
            thunk_FUN_140e3676c(encPath.u.heap_ptr);

        if (failed) {
            MsvcStdString msgSlot = {};
            const char *msg = reinterpret_cast<const char *>(
                FUN_140482120(&msgSlot, "Failed to read encrypted key",
                              reinterpret_cast<int64_t>(&outKey->encryptedKey),
                              reinterpret_cast<int64_t>(dirData)));
            logMsg(param1[0], 3, msg);
            return 0;
        }
    }

    /* 3. /stretching — optional, default "none" (Ghidra 8825-8857) */
    {
        if (0x7fffffffffffffffULL - dirPath->size <= 10)
            FUN_1400e7ad0();
        const char *dirData = msvcStrData(dirPath);
        MsvcStdString strPath = {};
        FUN_140434dc0(&strPath, 0, dirPath, dirData, dirPath->size, "/stretching", 0xb);

        void *owner = param1[0];
        long long *vft = *reinterpret_cast<long long **>(owner);
        char ok = reinterpret_cast<ReadFileFn>(vft[2])(owner, &strPath, &outKey->stretching);
        bool failed = (ok == '\0' || outKey->stretching.size == 0);
        if (strPath.capacity > 0xF)
            thunk_FUN_140e3676c(strPath.u.heap_ptr);

        if (failed) {
            MsvcStdString msgSlot = {};
            const char *msg = reinterpret_cast<const char *>(
                FUN_140482120(&msgSlot,
                              "Failed to read key stretching, defaulting to none",
                              reinterpret_cast<int64_t>(&outKey->stretching),
                              reinterpret_cast<int64_t>(dirData)));
            logMsg(param1[0], 2, msg);
            FUN_140295800(&outKey->stretching, "none", 4);
        }
    }

    /* 4. /salt — bắt buộc trừ khi stretching là "nopassword" hoặc "none" (Ghidra 8858-8906) */
    {
        if (0x7fffffffffffffffULL - dirPath->size <= 4)
            FUN_1400e7ad0();
        const char *dirData = msvcStrData(dirPath);
        MsvcStdString saltPath = {};
        FUN_140434dc0(&saltPath, 0, dirPath, dirData, dirPath->size, "/salt", 5);

        void *owner = param1[0];
        long long *vft = *reinterpret_cast<long long **>(owner);
        char ok = reinterpret_cast<ReadFileFn>(vft[2])(owner, &saltPath, &outKey->salt);
        bool failed = (ok == '\0' || outKey->salt.size == 0);
        if (saltPath.capacity > 0xF)
            thunk_FUN_140e3676c(saltPath.u.heap_ptr);

        if (failed) {
            const char *stData = msvcStrData(&outKey->stretching);
            uint64_t stLen = outKey->stretching.size;
            bool noSaltNeeded =
                (stLen == 10 && memcmp(stData, "nopassword", 10) == 0) ||
                (stLen == 4 && memcmp(stData, "none", 4) == 0);
            if (!noSaltNeeded) {
                MsvcStdString msgSlot = {};
                const char *msg = reinterpret_cast<const char *>(
                    FUN_140482120(&msgSlot, "Failed to read key salt",
                                  static_cast<int64_t>(stLen),
                                  reinterpret_cast<int64_t>(dirData)));
                logMsg(param1[0], 3, msg);
                return 0;
            }
        }
    }

    /* 5. /secdiscardable — optional (Ghidra 8907-8928) */
    {
        if (0x7fffffffffffffffULL - dirPath->size < 0xf)
            FUN_1400e7ad0();
        const char *dirData = msvcStrData(dirPath);
        MsvcStdString secPath = {};
        FUN_140434dc0(&secPath, 0, dirPath, dirData, dirPath->size, "/secdiscardable", 0xf);

        void *owner = param1[0];
        long long *vft = *reinterpret_cast<long long **>(owner);
        reinterpret_cast<ReadFileFn>(vft[2])(owner, &secPath, &outKey->secdiscardable);
        if (secPath.capacity > 0xF)
            thunk_FUN_140e3676c(secPath.u.heap_ptr);
    }

    /* 6. /keymaster_key_blob — optional (Ghidra 8929-8952) */
    {
        if (0x7fffffffffffffffULL - dirPath->size < 0x13)
            FUN_1400e7ad0();
        const char *dirData = msvcStrData(dirPath);
        MsvcStdString kmPath = {};
        FUN_140434dc0(&kmPath, 0, dirPath, dirData, dirPath->size,
                      "/keymaster_key_blob", 0x13);

        void *owner = param1[0];
        long long *vft = *reinterpret_cast<long long **>(owner);
        reinterpret_cast<ReadFileFn>(vft[2])(owner, &kmPath, &outKey->keymasterKeyBlob);
        if (kmPath.capacity > 0xF)
            thunk_FUN_140e3676c(kmPath.u.heap_ptr);
    }

    return 1;
}

/* ============================================================================
 * [VA: 0x14044ffc0 | MOBILeditForensic.exe.c:713618 | FUN_14044ffc0]
 * Reconstructed: androidDecrypt::support::retrieveMetadataEncryptionKey
 *                (INFERRED — kiểm tra thư mục metadata encryption key tồn tại
 *                qua listDir vft[4], rồi đọc VoldEncryptedKeyEntry)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Evidence:      literals "e4crypt_retrieve_metadata_encryption_key" (8981, qInfo 1),
 *                "Metadata encryption key does not exist: %s" (8993, qCritical 3),
 *                "Metadata encryption key exists, using: %s" (9003, qInfo 1),
 *                "Failed reading metadata encryption key" (9012, qCritical 3).
 * Ghidra 8962-9044.
 * ============================================================================ */
uint64_t retrieveMetadataEncryptionKey(void **param1,
                                       VoldEncryptedKeyEntry *outKey,
                                       const MsvcStdString *dirPath,
                                       int64_t logCtx)
{
    MsvcStdString msgStart = {};
    const char *mStart = reinterpret_cast<const char *>(
        FUN_140482120(&msgStart, "e4crypt_retrieve_metadata_encryption_key",
                      reinterpret_cast<int64_t>(dirPath), logCtx));
    logMsg(param1[0], 1, mStart);

    struct StrVec {
        MsvcStdString *begin;
        MsvcStdString *end;
        MsvcStdString *cap;
    } entries = {};

    typedef char (*ListDirFn)(void *self, const MsvcStdString *dir, void *outVec);
    void *owner = param1[0];
    long long *vft = *reinterpret_cast<long long **>(owner);
    char exists = reinterpret_cast<ListDirFn>(vft[4])(owner, dirPath, &entries);

    uint64_t result = 0;
    if (exists == '\0' || entries.begin == entries.end) {
        MsvcStdString msgMiss = {};
        const char *mMiss = reinterpret_cast<const char *>(
            FUN_140482120(&msgMiss, "Metadata encryption key does not exist: %s",
                          reinterpret_cast<int64_t>(msvcStrData(dirPath)), logCtx));
        logMsg(param1[0], 3, mMiss);
    } else {
        MsvcStdString msgUse = {};
        const char *mUse = reinterpret_cast<const char *>(
            FUN_140482120(&msgUse, "Metadata encryption key exists, using: %s",
                          reinterpret_cast<int64_t>(msvcStrData(dirPath)), logCtx));
        logMsg(param1[0], 1, mUse);

        if (static_cast<char>(readVoldKeyDirectory(param1, outKey, dirPath)) != '\0') {
            result = 1;
        } else {
            MsvcStdString msgFail = {};
            const char *mFail = reinterpret_cast<const char *>(
                FUN_140482120(&msgFail, "Failed reading metadata encryption key",
                              reinterpret_cast<int64_t>(dirPath), logCtx));
            logMsg(param1[0], 3, mFail);
        }
    }

    FUN_14030e8b0(&entries);
    return result;
}

/* ============================================================================
 * [VA: 0x1404501c0 | MOBILeditForensic.exe.c:713704 | FUN_1404501c0]
 * Reconstructed: androidDecrypt::support::loadNonSyntheticPasswordFiles
 *                (INFERRED — đọc tệp gatekeeper legacy:
 *                "/data/system/" [hoặc + format("users/{}/", userId)]:
 *                thử "gatekeeper.pattern.key" (type=8) rồi
 *                "gatekeeper.password.key" (type=6) vào SpPasswordData)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Evidence:      literals "/data/system/" (0x79732f617461642f + 0x2f6d657473),
 *                "gatekeeper.pattern.key" (9264-9266),
 *                "gatekeeper.password.key" (9340-9343),
 *                "Failed finding non-synthetic password file" (9369, qCritical 3),
 *                "Failed reading non-synthetic password file: %s" (9389, qCritical 3);
 *                owner->vft[3] (+0x18) = fileExists/fileSize; vft[2] (+0x10) = readFile.
 * Ghidra 9049-9419.
 * ============================================================================ */
uint64_t loadNonSyntheticPasswordFiles(void **param1, SpPasswordData *outData,
                                       int32_t userId, void *logCtx)
{
    /* Ghidra 9131-9171: khởi tạo default SpPasswordData (passwordType = 0xe)
     * rồi copy vào outData + dtor bản tạm. */
    SpPasswordData def = {};
    def.passwordType = 0xe;
    def.handle.capacity = 0xF;
    def.str48.capacity = 0xF;
    def.tail.capacity = 0xF;
    def.secdiscardable.capacity = 0xF;
    def.strA.capacity = 0xF;
    def.strB.capacity = 0xF;
    def.strC.capacity = 0xF;
    copySpPasswordData(outData, &def);
    FUN_1403eac00(&def);

    /* Ghidra 9172-9213: dir = "/data/system/"; nếu userId != 0 nối "users/{}/"
     * (literal 9B @DAT_141cf1a68 qua FUN_140433830). */
    MsvcStdString dir = {};
    memcpy(dir.u.inline_buf, "/data/system/", 0xe);
    dir.size = 0xd;
    dir.capacity = 0xF;

    if (userId != 0) {
        struct FmtArg {
            uint64_t typeTag;
            int32_t val;
            int32_t pad;
        } arg = { 0x2000000000000000ULL, userId, 0 };
        struct FmtArgsRef {
            uint64_t count;
            FmtArg *args;
        } argsRef = { 1, &arg };
        struct FmtView {
            const char *ptr;
            uint64_t len;
        } fmtView = { "users/{}/", 9 };           /* INFERRED: DAT_141cf1a68 len 9 */

        MsvcStdString sub = {};
        FUN_140433830(&sub, &fmtView, &argsRef);
        const char *subData = msvcStrData(&sub);
        if (dir.capacity - dir.size < sub.size) {
            FUN_140305a70(&dir, sub.size, 0, subData, sub.size);
        } else {
            char *dst = (dir.capacity > 0xF) ? dir.u.heap_ptr : dir.u.inline_buf;
            memmove(dst + dir.size, subData, sub.size);
            dir.size += sub.size;
            dst[dir.size] = '\0';
        }
        if (sub.capacity > 0xF)
            thunk_FUN_140e3676c(sub.u.heap_ptr);
    }

    typedef char (*StatFileFn)(void *self, const MsvcStdString *path, int64_t *outSize);
    typedef char (*ReadFileFn)(void *self, const MsvcStdString *path, MsvcStdString *outBuf);

    /* Ghidra 9214-9285: thử dir + "gatekeeper.pattern.key" (len 0x16 = 22). */
    MsvcStdString candidate = {};
    candidate.capacity = 0xF;
    if (0x7fffffffffffffffULL - dir.size < 0x16)
        FUN_1400e7ad0();

    {
        MsvcStdString patPath = {};
        uint64_t total = dir.size + 0x16;
        uint64_t cap = total | 0xF;
        if (cap < 0x16)
            cap = 0x16;
        char *buf = static_cast<char *>(FUN_140e361a4(static_cast<size_t>(cap + 1)));
        patPath.u.heap_ptr = buf;
        patPath.size = total;
        patPath.capacity = cap;
        memcpy(buf, msvcStrData(&dir), dir.size);
        memcpy(buf + dir.size, "gatekeeper.pattern.key", 0x17);

        if (candidate.capacity > 0xF)
            thunk_FUN_140e3676c(candidate.u.heap_ptr);
        candidate = patPath;
    }

    int64_t fileSize = 0;
    long long *vft = *reinterpret_cast<long long **>(param1[0]);
    char hasFile = reinterpret_cast<StatFileFn>(vft[3])(param1[0], &candidate, &fileSize);

    int32_t pwdType = 8;
    if (hasFile == '\0' || fileSize == 0) {
        /* Ghidra 9286-9371: fallback sang dir + "gatekeeper.password.key" (len 0x17 = 23). */
        if (0x7fffffffffffffffULL - dir.size < 0x17)
            FUN_1400e7ad0();

        MsvcStdString pwdPath = {};
        uint64_t total = dir.size + 0x17;
        uint64_t cap = total | 0xF;
        if (cap < 0x16)
            cap = 0x16;
        char *buf = static_cast<char *>(FUN_140e361a4(static_cast<size_t>(cap + 1)));
        pwdPath.u.heap_ptr = buf;
        pwdPath.size = total;
        pwdPath.capacity = cap;
        memcpy(buf, msvcStrData(&dir), dir.size);
        memcpy(buf + dir.size, "gatekeeper.password.key", 0x18);

        if (candidate.capacity > 0xF)
            thunk_FUN_140e3676c(candidate.u.heap_ptr);
        candidate = pwdPath;

        fileSize = 0;
        long long *vft2 = *reinterpret_cast<long long **>(param1[0]);
        hasFile = reinterpret_cast<StatFileFn>(vft2[3])(param1[0], &candidate, &fileSize);
        if (hasFile == '\0' || fileSize == 0) {
            MsvcStdString msgSlot = {};
            const char *msg = reinterpret_cast<const char *>(
                FUN_140482120(&msgSlot, "Failed finding non-synthetic password file",
                              reinterpret_cast<int64_t>(&fileSize),
                              reinterpret_cast<int64_t>(logCtx)));
            logMsg(param1[0], 3, msg);
            if (candidate.capacity > 0xF)
                thunk_FUN_140e3676c(candidate.u.heap_ptr);
            if (dir.capacity > 0xF)
                thunk_FUN_140e3676c(dir.u.heap_ptr);
            return 0;
        }
        pwdType = 6;
    }

    /* Ghidra 9375-9393: đọc nội dung tệp vào outData->handle (+0x10). */
    outData->passwordType = pwdType;
    long long *vftRead = *reinterpret_cast<long long **>(param1[0]);
    char readOk = reinterpret_cast<ReadFileFn>(vftRead[2])(
        param1[0], &candidate, &outData->handle);

    uint64_t result = 0;
    if (readOk != '\0' && outData->handle.size != 0) {
        outData->hasSynthetic = 0;
        outData->uid = userId;
        result = 1;
    } else {
        MsvcStdString msgSlot = {};
        const char *msg = reinterpret_cast<const char *>(
            FUN_140482120(&msgSlot, "Failed reading non-synthetic password file: %s",
                          reinterpret_cast<int64_t>(msvcStrData(&candidate)),
                          reinterpret_cast<int64_t>(logCtx)));
        logMsg(param1[0], 3, msg);
    }

    if (candidate.capacity > 0xF)
        thunk_FUN_140e3676c(candidate.u.heap_ptr);
    if (dir.capacity > 0xF)
        thunk_FUN_140e3676c(dir.u.heap_ptr);
    return result;
}

/* ---- forward decl: REA1 CFileBased::loadSyntheticPasswordFiles (0x140451040) ---- */
uint64_t loadSyntheticPasswordFiles(void **param1, int64_t spHandle,
                                    SpPasswordData *outData, uint64_t userId);

/* ============================================================================
 * [VA: 0x1404508a0 | MOBILeditForensic.exe.c:714080 | FUN_1404508a0]
 * Reconstructed: androidDecrypt::support::loadUserPasswordData
 *                (INFERRED — thử synthetic password qua locksettings.db +
 *                loadSyntheticPasswordFiles; nếu không có fallback sang
 *                loadNonSyntheticPasswordFiles; vẫn không có → default password)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Evidence:      literals "Using synthetic password" (9444, qInfo 1),
 *                "Using non-synthetic password" (9460, qInfo 1),
 *                "Password data not found, trying default password" (9454, qInfo 1).
 * Ghidra 9423-9465.
 * ============================================================================ */
uint64_t loadUserPasswordData(void **param1, SpPasswordData *outData,
                              uint64_t userId, void *logCtx)
{
    uint32_t uid32 = static_cast<uint32_t>(userId);
    uint64_t handle = findSyntheticPasswordHandle(
        param1, uid32, userId, reinterpret_cast<int64_t>(logCtx));
    if (handle == 0 && param1 && param1[0]) {
        /* Fallback: scan /data/system_de/<uid>/spblob/ for <16-hex>.spblob when
         * locksettings.db is unavailable or lacks sp-handle. */
        char spDirBuf[64]{};
        std::snprintf(spDirBuf, sizeof(spDirBuf), "/data/system_de/%u/spblob", uid32);
        MsvcStdString spDir = {};
        spDir.capacity = 0xF;
        FUN_1400ff800(&spDir, spDirBuf, std::strlen(spDirBuf));
        struct { MsvcStdString *begin; MsvcStdString *end; MsvcStdString *cap; } entries = {};
        typedef char (*ListDirFn)(void *self, const MsvcStdString *dir, void *outVec);
        long long *vft = *reinterpret_cast<long long **>(param1[0]);
        if (reinterpret_cast<ListDirFn>(vft[4])(param1[0], &spDir, &entries) != '\0') {
            for (MsvcStdString *it = entries.begin; it != entries.end; ++it) {
                if (it->size == 23 && std::memcmp(msvcStrData(it) + 16, ".spblob", 7) == 0) {
                    char hexBuf[17]{};
                    std::memcpy(hexBuf, msvcStrData(it), 16);
                    char *endPtr = nullptr;
                    uint64_t cand = std::strtoull(hexBuf, &endPtr, 16);
                    if (endPtr == hexBuf + 16 && cand != 0) {
                        handle = cand;
                        break;
                    }
                }
            }
        }
        FUN_14030e8b0(&entries);
        if (spDir.capacity > 0xF) thunk_FUN_140e3676c(spDir.u.heap_ptr);
    }
    if (handle != 0) {
        uint64_t spOk = loadSyntheticPasswordFiles(
            param1, static_cast<int64_t>(handle), outData, uid32);
        if (static_cast<char>(spOk) != '\0') {
            MsvcStdString msgSlot = {};
            const char *msg = reinterpret_cast<const char *>(
                FUN_140482120(&msgSlot, "Using synthetic password",
                              reinterpret_cast<int64_t>(outData),
                              static_cast<int64_t>(uid32)));
            logMsg(param1[0], 1, msg);
            return 1;
        }
    }

    uint64_t legacyOk = loadNonSyntheticPasswordFiles(
        param1, outData, static_cast<int32_t>(uid32), logCtx);
    if (static_cast<char>(legacyOk) == '\0') {
        MsvcStdString msgSlot = {};
        const char *msg = reinterpret_cast<const char *>(
            FUN_140482120(&msgSlot, "Password data not found, trying default password",
                          static_cast<int64_t>(uid32),
                          reinterpret_cast<int64_t>(logCtx)));
        logMsg(param1[0], 1, msg);
        outData->passwordType = 0;
        return 1;
    }

    MsvcStdString msgSlot = {};
    const char *msg = reinterpret_cast<const char *>(
        FUN_140482120(&msgSlot, "Using non-synthetic password",
                      static_cast<int64_t>(uid32),
                      reinterpret_cast<int64_t>(logCtx)));
    logMsg(param1[0], 1, msg);
    return 1;
}

/* ============================================================================
 * [VA: 0x140450970 | MOBILeditForensic.exe.c:714127 | FUN_140450970]
 * Reconstructed: androidDecrypt::support::readGatekeeperProfileKey
 *                (INFERRED — đọc "/data/system/users/<uid>/gatekeeper.profile.key";
 *                cũng khớp forward decl ::FUN_140450970 gọi bởi decryptProfileKey)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Evidence:      literals "/data/system/users/" (9531), "gatekeeper.profile.key"
 *                (9595); owner->vft[4] (+0x20) = listDir, vft[2] (+0x10) = readFile.
 * Ghidra 9470-9702.
 * ============================================================================ */
MsvcStdString *readGatekeeperProfileKey(void **param1, MsvcStdString *outData,
                                        uint64_t userId)
{
    resetEmptySso(outData);

    /* Ghidra 9522-9551: userDir = "/data/system/users/" + dec(uid32) + "/". */
    char numBuf[16];
    char *p = numBuf + sizeof(numBuf);
    uint64_t u = userId & 0xffffffffULL;
    do {
        --p;
        uint64_t q = u / 10;
        *p = static_cast<char>(u) + static_cast<char>(q) * -10 + '0';
        u = q;
    } while (static_cast<int32_t>(u) != 0);

    MsvcStdString uidStr = {};
    FUN_14041c8a0(&uidStr, p, numBuf + sizeof(numBuf));
    MsvcStdString *prefixed = reinterpret_cast<MsvcStdString *>(
        FUN_140443a30(&uidStr, 0, "/data/system/users/", 0x13));

    MsvcStdString tmpDir = *prefixed;
    prefixed->size = 0;
    prefixed->capacity = 0xF;
    prefixed->u.inline_buf[0] = '\0';

    if (tmpDir.capacity == tmpDir.size) {
        FUN_140305a70(&tmpDir, 1, 0, "/", 1);
    } else {
        char *d = (tmpDir.capacity > 0xF) ? tmpDir.u.heap_ptr : tmpDir.u.inline_buf;
        d[tmpDir.size] = '/';
        d[tmpDir.size + 1] = '\0';
        tmpDir.size += 1;
    }

    MsvcStdString userDir = tmpDir;
    tmpDir.size = 0;
    tmpDir.capacity = 0xF;
    tmpDir.u.inline_buf[0] = '\0';
    if (uidStr.capacity > 0xF)
        thunk_FUN_140e3676c(uidStr.u.heap_ptr);

    /* Ghidra 9590-9600: targetName = "gatekeeper.profile.key" (len 0x16 = 22);
     * listDir(userDir). */
    static const char kProfileKeyName[] = "gatekeeper.profile.key";
    char *targetBuf = static_cast<char *>(FUN_140e361a4(0x20));
    memcpy(targetBuf, kProfileKeyName, 0x17);

    struct StrVec {
        MsvcStdString *begin;
        MsvcStdString *end;
        MsvcStdString *cap;
    } entries = {};

    typedef char (*ListDirFn)(void *self, const MsvcStdString *dir, void *outVec);
    typedef char (*ReadFileFn)(void *self, const MsvcStdString *path, MsvcStdString *outBuf);
    long long *vft = *reinterpret_cast<long long **>(param1[0]);
    reinterpret_cast<ListDirFn>(vft[4])(param1[0], &userDir, &entries);

    /* Ghidra 9603-9701: tìm đúng tệp tên "gatekeeper.profile.key" rồi đọc. */
    for (MsvcStdString *it = entries.begin; it != entries.end; ++it) {
        if (it->size == 0x16 && memcmp(msvcStrData(it), targetBuf, 0x16) == 0) {
            if (0x7fffffffffffffffULL - userDir.size < 0x16)
                FUN_1400e7ad0();

            MsvcStdString fullPath = {};
            uint64_t total = userDir.size + 0x16;
            uint64_t cap = total | 0xF;
            if (cap < 0x16)
                cap = 0x16;
            char *buf = static_cast<char *>(FUN_140e361a4(static_cast<size_t>(cap + 1)));
            fullPath.u.heap_ptr = buf;
            fullPath.size = total;
            fullPath.capacity = cap;
            memcpy(buf, msvcStrData(&userDir), userDir.size);
            memcpy(buf + userDir.size, targetBuf, 0x16);
            buf[total] = '\0';

            long long *vftRead = *reinterpret_cast<long long **>(param1[0]);
            reinterpret_cast<ReadFileFn>(vftRead[2])(param1[0], &fullPath, outData);

            if (fullPath.capacity > 0xF)
                thunk_FUN_140e3676c(fullPath.u.heap_ptr);
            break;
        }
    }

    FUN_14030e8b0(&entries);
    thunk_FUN_140e3676c(targetBuf);
    if (userDir.capacity > 0xF)
        thunk_FUN_140e3676c(userDir.u.heap_ptr);
    return outData;
}

/* ============================================================================
 * [VA: 0x140450e50 | MOBILeditForensic.exe.c:714365 | FUN_140450e50]
 * Reconstructed: androidDecrypt::support::parseSyntheticPasswordBlobFile
 *                (INFERRED — đọc và phân tích tệp ".spblob":
 *                [0] version u8 → *outVersion,
 *                [1] blobType u8 (bỏ qua sau đọc),
 *                [2..14) 12B IV → outIv,
 *                [14..size-16) (size - 0x1e)B payload → outCiphertext,
 *                [size-16..size) 16B GCM tag → outTag)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Evidence:      literals "Cannot read file %s" (9748, qCritical 3),
 *                "Parsing synthetic password blob" (9756, qDebug 0).
 * Ghidra 9707-9804.
 * ============================================================================ */
uint64_t parseSyntheticPasswordBlobFile(void **param1,
                                        const MsvcStdString *filePath,
                                        uint8_t *outVersion,
                                        MsvcStdString *outIv,
                                        MsvcStdString *outCiphertext,
                                        MsvcStdString *outTag)
{
    MsvcStdString raw = {};
    raw.capacity = 0xF;

    typedef char (*ReadFileFn)(void *self, const MsvcStdString *path, MsvcStdString *outBuf);
    long long *vft = *reinterpret_cast<long long **>(param1[0]);
    char readOk = reinterpret_cast<ReadFileFn>(vft[2])(param1[0], filePath, &raw);

    uint64_t result = 0;
    if (readOk == '\0' || raw.size == 0) {
        MsvcStdString msgSlot = {};
        const char *msg = reinterpret_cast<const char *>(
            FUN_140482120(&msgSlot, "Cannot read file %s",
                          reinterpret_cast<int64_t>(msvcStrData(filePath)),
                          reinterpret_cast<int64_t>(outIv)));
        logMsg(param1[0], 3, msg);
    } else {
        MsvcStdString msgSlot = {};
        const char *msg = reinterpret_cast<const char *>(
            FUN_140482120(&msgSlot, "Parsing synthetic password blob",
                          reinterpret_cast<int64_t>(&raw),
                          reinterpret_cast<int64_t>(outIv)));
        logMsg(param1[0], 0, msg);

        const uint8_t *begin = reinterpret_cast<const uint8_t *>(msvcStrData(&raw));
        const uint8_t *end = begin + raw.size;
        if (raw.size < 0x1e) {
            if (raw.capacity > 0xF)
                thunk_FUN_140e3676c(raw.u.heap_ptr);
            return 0;
        }
        size_t payloadLen = static_cast<size_t>(raw.size - 0x1e);

        MsvcStdVectorBytes cursor = {};
        cursor.begin = const_cast<uint8_t *>(begin);
        cursor.end = const_cast<uint8_t *>(end);

        if (begin + 1 <= end) {
            *outVersion = begin[0];
            uint8_t verBuf[32] = { begin[0] };
            FUN_140e33af0(verBuf, verBuf + 1);

            if (begin + 2 <= end) {
                uint8_t typeBuf[32] = { begin[1] };
                cursor.begin = const_cast<uint8_t *>(begin + 2);
                FUN_140e33af0(typeBuf, typeBuf + 1);

                if (readCountedBytes(&cursor, outIv, 0xc) &&
                    readCountedBytes(&cursor, outCiphertext, payloadLen) &&
                    readCountedBytes(&cursor, outTag, 0x10)) {
                    result = 1;
                }
            }
        }
    }

    if (raw.capacity > 0xF)
        thunk_FUN_140e3676c(raw.u.heap_ptr);
    return result;
}

/* ---- forward decls cho 08c ---- */
uint64_t parseSyntheticPasswordPwdFile(void **param1,
                                       const MsvcStdString *filePath,
                                       int32_t *outPasswordType,
                                       int64_t *outScryptAndHandle,
                                       MsvcStdString *outHandlePart,
                                       MsvcStdString *outTail);
uint64_t extractNonceAndCiphertext(const MsvcStdString *encryptedBlob,
                                   void *attrTree,
                                   MsvcStdString *outCiphertextAndTag);

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CFileBased::loadSyntheticPasswordFiles (VA: 0x140451040)
 * Original Unit : Android FBE module
 * Source Line   : MOBILeditForensic.exe.c:714468
 * REA Evidence  : ev_e8f52adc7c998acf534a5b7b53c2e170380298e98cd2d69145b40d1c05d1e012
 * Role          : Loads /data/system_de/{uid}/spblob/{handle}.pwd/.spblob/.secdis (and detects hardware SE .weaver block)
 * ========================================================================== */
uint64_t loadSyntheticPasswordFiles(void **param1, int64_t spHandle,
                                    SpPasswordData *outData, uint64_t userId)
{
    /* Ghidra 9937-9978: reset outData về mặc định (passwordType = 0xe),
     * gán spHandle (+0x88), hasSynthetic = 1 (+0x08), uid = userId (+0x00). */
    SpPasswordData def = {};
    def.passwordType = 0xe;
    def.handle.capacity = 0xF;
    def.str48.capacity = 0xF;
    def.tail.capacity = 0xF;
    def.secdiscardable.capacity = 0xF;
    def.strA.capacity = 0xF;
    def.strB.capacity = 0xF;
    def.strC.capacity = 0xF;
    copySpPasswordData(outData, &def);
    FUN_1403eac00(&def);

    outData->spHandle = spHandle;
    outData->hasSynthetic = 1;
    outData->uid = static_cast<int32_t>(userId);

    /* Ghidra 9979-9995: spDir = format("/data/system_de/{}/spblob/", uid)
     * (literal 0x1a=26B @0x141cf1b08); spHandle == 0 → log qCritical(3) & return 0. */
    struct FmtArgI32 {
        uint64_t typeTag;
        int64_t  val;
    };
    struct FmtArgsRef {
        uint64_t   count;
        FmtArgI32 *args;
    };
    struct FmtView {
        const char *ptr;
        uint64_t    len;
    };

    MsvcStdString spDir = {};
    {
        FmtArgI32 uidArg = { 0x2000000000000000ULL,
                             static_cast<int32_t>(userId) };
        FmtArgsRef argsRef = { 1, &uidArg };
        FmtView fmtView = { "/data/system_de/{}/spblob/", 0x1a };
        FUN_140433830(&spDir, &fmtView, &argsRef);
    }

    if (spHandle == 0) {
        MsvcStdString msgSlot = {};
        const char *msg = reinterpret_cast<const char *>(
            FUN_140482120(&msgSlot, "Cannot find synthetic password data",
                          0, static_cast<int64_t>(userId)));
        logMsg(param1[0], 3, msg);
        if (spDir.capacity > 0xF)
            thunk_FUN_140e3676c(spDir.u.heap_ptr);
        return 0;
    }

    /* Ghidra 9996-10002: handleHex = format("{:016x}", spHandle)
     * (literal 7B @DAT_141cf1b50). */
    MsvcStdString handleHex = {};
    {
        FmtArgI32 hArg = { 0x4000000000000000ULL, spHandle };
        FmtArgsRef argsRef = { 1, &hArg };
        FmtView fmtView = { "{:016x}", 7 };
        FUN_140433830(&handleHex, &fmtView, &argsRef);
    }

    /* Helper lambda nội bộ: dựng spDir + handleHex + ext. */
    auto buildSpPath = [&](MsvcStdString *dst, const char *ext, size_t extLen) {
        if (0x7fffffffffffffffULL - spDir.size < handleHex.size)
            FUN_1400e7ad0();
        MsvcStdString tmp = {};
        FUN_140434dc0(&tmp, 0, &spDir,
                      msvcStrData(&spDir), spDir.size,
                      msvcStrData(&handleHex), handleHex.size);
        MsvcStdString *app = reinterpret_cast<MsvcStdString *>(
            FUN_1403137b0(&tmp, ext, extLen));
        *dst = *app;
        app->size = 0;
        app->capacity = 0xF;
        app->u.inline_buf[0] = '\0';
        if (tmp.capacity > 0xF)
            FUN_1400f47c0(&tmp, tmp.u.heap_ptr, tmp.capacity);
    };

    /* 1. Tệp ".pwd" (0x6477702e LE — Ghidra 10021-10242) */
    {
        MsvcStdString pwdPath = {};
        buildSpPath(&pwdPath, ".pwd", 4);
        uint64_t pwdOk = parseSyntheticPasswordPwdFile(
            param1, &pwdPath, &outData->passwordType,
            &outData->scryptN, &outData->handle, &outData->tail);
        if (pwdPath.capacity > 0xF)
            thunk_FUN_140e3676c(pwdPath.u.heap_ptr);

        if (static_cast<char>(pwdOk) == '\0') {
            MsvcStdString errPath = {};
            buildSpPath(&errPath, ".pwd", 4);
            MsvcStdString msgSlot = {};
            const char *msg = reinterpret_cast<const char *>(
                FUN_140482120(&msgSlot,
                              "Cannot read synthetic password struct: %s",
                              reinterpret_cast<int64_t>(msvcStrData(&errPath)),
                              0));
            logMsg(param1[0], 3, msg);
            if (errPath.capacity > 0xF)
                thunk_FUN_140e3676c(errPath.u.heap_ptr);
            if (handleHex.capacity > 0xF)
                thunk_FUN_140e3676c(handleHex.u.heap_ptr);
            if (spDir.capacity > 0xF)
                thunk_FUN_140e3676c(spDir.u.heap_ptr);
            return 0;
        }
    }

    /* 2. Tệp ".spblob" (Ghidra 10244-10405) */
    {
        MsvcStdString blobPath = {};
        buildSpPath(&blobPath, ".spblob", 7);
        uint64_t blobOk = parseSyntheticPasswordBlobFile(
            param1, &blobPath, &outData->version,
            &outData->strA, &outData->strB, &outData->strC);
        if (blobPath.capacity > 0xF)
            thunk_FUN_140e3676c(blobPath.u.heap_ptr);

        if (static_cast<char>(blobOk) == '\0') {
            MsvcStdString errPath = {};
            buildSpPath(&errPath, ".spblob", 7);
            MsvcStdString msgSlot = {};
            const char *msg = reinterpret_cast<const char *>(
                FUN_140482120(&msgSlot,
                              "Cannot read synthetic password blob: %s",
                              reinterpret_cast<int64_t>(msvcStrData(&errPath)),
                              reinterpret_cast<int64_t>(msvcStrData(&spDir))));
            logMsg(param1[0], 3, msg);
            if (errPath.capacity > 0xF)
                thunk_FUN_140e3676c(errPath.u.heap_ptr);
            if (handleHex.capacity > 0xF)
                thunk_FUN_140e3676c(handleHex.u.heap_ptr);
            if (spDir.capacity > 0xF)
                thunk_FUN_140e3676c(spDir.u.heap_ptr);
            return 0;
        }
    }

    /* 3. Tệp ".secdis" & kiểm tra ".weaver" (Ghidra 10406-10557) */
    typedef char (*ReadFileFn)(void *self, const MsvcStdString *path, MsvcStdString *outBuf);
    typedef char (*StatFileFn)(void *self, const MsvcStdString *path, int64_t *outSize);

    MsvcStdString secdisRaw = {};
    secdisRaw.capacity = 0xF;
    {
        MsvcStdString secPath = {};
        buildSpPath(&secPath, ".secdis", 7);
        long long *vft = *reinterpret_cast<long long **>(param1[0]);
        char secOk = reinterpret_cast<ReadFileFn>(vft[2])(
            param1[0], &secPath, &secdisRaw);
        if (secPath.capacity > 0xF)
            thunk_FUN_140e3676c(secPath.u.heap_ptr);

        uint64_t retVal = 1;
        if (secOk == '\0' || secdisRaw.size == 0) {
            /* Không đọc được .secdis → kiểm tra .weaver (hardware SE Weaver). */
            int64_t weaverSize = 0;
            MsvcStdString weaverPath = {};
            buildSpPath(&weaverPath, ".weaver", 7);
            long long *vftStat = *reinterpret_cast<long long **>(param1[0]);
            char wOk = reinterpret_cast<StatFileFn>(vftStat[3])(
                param1[0], &weaverPath, &weaverSize);
            bool hasWeaver = (wOk != '\0' && weaverSize != 0);
            if (weaverPath.capacity > 0xF)
                thunk_FUN_140e3676c(weaverPath.u.heap_ptr);

            if (!hasWeaver) {
                MsvcStdString msgSlot = {};
                const char *msg = reinterpret_cast<const char *>(
                    FUN_140482120(&msgSlot,
                                  "Cannot read synthetic password secdis",
                                  0, reinterpret_cast<int64_t>(msvcStrData(&spDir))));
                logMsg(param1[0], 2, msg);
                retVal = 1;
            } else {
                MsvcStdString msgSlot = {};
                const char *msg = reinterpret_cast<const char *>(
                    FUN_140482120(&msgSlot,
                                  "Weaver synthetic password not supported",
                                  0, reinterpret_cast<int64_t>(msvcStrData(&spDir))));
                logMsg(param1[0], 3, msg);
                outData->hasWeaver = 1;
                retVal = 0;
            }
        } else {
            /* Ghidra 10520-10542: có .secdis → transform bằng "secdiscardable-transform". */
            MsvcStdString msgSlot = {};
            const char *msg = reinterpret_cast<const char *>(
                FUN_140482120(&msgSlot, "Synthetic password - using secdis",
                              0, reinterpret_cast<int64_t>(msvcStrData(&spDir))));
            logMsg(param1[0], 1, msg);

            static const char kSecTransform[] = "secdiscardable-transform";
            MsvcStdString prefixStr = {};
            prefixStr.capacity = 0xF;
            size_t tLen = 0;
            while (kSecTransform[tLen] != '\0')
                tLen++;
            FUN_1400ff800(&prefixStr, kSecTransform, tLen);

            MsvcStdString transformed = {};
            transformed.capacity = 0xF;
            MsvcStdString *res = personalizeSecdiscardableHash(
                param1, &transformed, &prefixStr, &secdisRaw);
            FUN_14030e920(&outData->secdiscardable, res);
            FUN_1400f48a0(&transformed);
            FUN_1400f48a0(&prefixStr);
            retVal = 1;
        }

        FUN_1400f48a0(&secdisRaw);
        FUN_1400f48a0(&handleHex);
        FUN_1400f48a0(&spDir);
        return retVal;
    }
}

/* ============================================================================
 * [VA: 0x1404520f0 | MOBILeditForensic.exe.c:715243 | FUN_1404520f0]
 * Reconstructed: androidDecrypt::support::parseSyntheticPasswordPwdFile
 *                (INFERRED — đọc và giải mã cấu trúc nhị phân tệp ".pwd":
 *                i32 rawPwdType, u8 logN, u8 logR, u8 logP,
 *                i32 len1 + bytes → outScryptAndHandle[+0x18] (str48),
 *                i32 len2 + bytes → outHandlePart (+0x10 handle),
 *                phần còn lại → outTail (+0x68 tail);
 *                map rawPwdType: -1→0, 1→8, 2→6, 3→2, 4→4)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Evidence:      literals "Failed reading synthetic password data %s, defaulting to no password" (10636, qWarning 2),
 *                "Parsing synthetic password data" (10646, qDebug 0),
 *                "Cannot load password data - missing handle" (10685, qCritical 3),
 *                "Cannot load password data - handle content" (10702, qCritical 3),
 *                "Unknown password type" (10725, qCritical 3),
 *                "Cannot load password data - content" (10745, qCritical 3).
 * Ghidra 10589-10762.
 * ============================================================================ */
uint64_t parseSyntheticPasswordPwdFile(void **param1,
                                       const MsvcStdString *filePath,
                                       int32_t *outPasswordType,
                                       int64_t *outScryptAndHandle,
                                       MsvcStdString *outHandlePart,
                                       MsvcStdString *outTail)
{
    MsvcStdString raw = {};
    raw.capacity = 0xF;

    typedef char (*ReadFileFn)(void *self, const MsvcStdString *path, MsvcStdString *outBuf);
    long long *vft = *reinterpret_cast<long long **>(param1[0]);
    char readOk = reinterpret_cast<ReadFileFn>(vft[2])(param1[0], filePath, &raw);

    uint64_t result = 0;
    if (readOk == '\0' || raw.size == 0) {
        /* Ghidra 10630-10642: không có .pwd → default no password (type 0), return 1. */
        MsvcStdString msgSlot = {};
        const char *msg = reinterpret_cast<const char *>(
            FUN_140482120(&msgSlot,
                          "Failed reading synthetic password data %s, defaulting to no password",
                          reinterpret_cast<int64_t>(msvcStrData(filePath)),
                          reinterpret_cast<int64_t>(outScryptAndHandle)));
        logMsg(param1[0], 2, msg);
        *outPasswordType = 0;
        result = 1;
    } else {
        MsvcStdString msgDbg = {};
        const char *mDbg = reinterpret_cast<const char *>(
            FUN_140482120(&msgDbg, "Parsing synthetic password data",
                          reinterpret_cast<int64_t>(&raw),
                          reinterpret_cast<int64_t>(outScryptAndHandle)));
        logMsg(param1[0], 0, mDbg);

        const uint8_t *begin = reinterpret_cast<const uint8_t *>(msvcStrData(&raw));
        const uint8_t *end = begin + raw.size;
        MsvcStdVectorBytes cursor = { const_cast<uint8_t *>(begin),
                                      const_cast<uint8_t *>(end),
                                      nullptr };

        bool headerValid = false;
        if (begin + 0xb <= end) {
            auto readBe32 = [](const uint8_t *p) -> int32_t {
                return static_cast<int32_t>(
                    (static_cast<uint32_t>(p[0]) << 24) |
                    (static_cast<uint32_t>(p[1]) << 16) |
                    (static_cast<uint32_t>(p[2]) << 8)  |
                    static_cast<uint32_t>(p[3]));
            };
            int32_t rawTypeLe = *reinterpret_cast<const int32_t *>(begin);
            int32_t saltLenLe = *reinterpret_cast<const int32_t *>(begin + 7);
            int32_t rawTypeBe = readBe32(begin);
            int32_t saltLenBe = readBe32(begin + 7);
            const size_t avail = static_cast<size_t>(end - (begin + 0xb));
            const bool isBigEndian =
                (saltLenBe >= 0 && static_cast<size_t>(saltLenBe) <= avail &&
                 (rawTypeBe == -1 || (rawTypeBe >= 1 && rawTypeBe <= 4)));
            int32_t rawType = isBigEndian ? rawTypeBe : rawTypeLe;
            uint8_t logN = begin[4];
            uint8_t logR = begin[5];
            uint8_t logP = begin[6];
            int32_t saltOrFieldLen = isBigEndian ? saltLenBe : saltLenLe;
            cursor.begin = const_cast<uint8_t *>(begin + 0xb);

            MsvcStdString *str48Dst =
                reinterpret_cast<MsvcStdString *>(outScryptAndHandle + 3);
            if (saltOrFieldLen >= 0 &&
                readCountedBytes(&cursor, str48Dst,
                                 static_cast<size_t>(saltOrFieldLen))) {
                headerValid = true;
                if (cursor.begin + 4 > cursor.end) {
                    MsvcStdString msgSlot = {};
                    const char *msg = reinterpret_cast<const char *>(
                        FUN_140482120(&msgSlot,
                                      "Cannot load password data - missing handle",
                                      saltOrFieldLen,
                                      reinterpret_cast<int64_t>(outScryptAndHandle)));
                    logMsg(param1[0], 3, msg);
                    if (raw.capacity > 0xF)
                        thunk_FUN_140e3676c(raw.u.heap_ptr);
                    return 0;
                }

                int32_t handleLen = isBigEndian
                    ? readBe32(cursor.begin)
                    : *reinterpret_cast<const int32_t *>(cursor.begin);
                cursor.begin += 4;
                if (handleLen > 0 &&
                    !readCountedBytes(&cursor, outHandlePart,
                                      static_cast<size_t>(handleLen))) {
                    MsvcStdString msgSlot = {};
                    const char *msg = reinterpret_cast<const char *>(
                        FUN_140482120(&msgSlot,
                                      "Cannot load password data - handle content",
                                      handleLen,
                                      reinterpret_cast<int64_t>(outScryptAndHandle)));
                    logMsg(param1[0], 3, msg);
                    if (raw.capacity > 0xF)
                        thunk_FUN_140e3676c(raw.u.heap_ptr);
                    return 0;
                }

                size_t rem = static_cast<size_t>(cursor.end - cursor.begin);
                readCountedBytes(&cursor, outTail, rem);

                /* Ghidra 10709-10732: ánh xạ rawType → passwordType. */
                if (rawType == -1) {
                    *outPasswordType = 0;
                } else if (rawType == 1) {
                    *outPasswordType = 8;
                } else if (rawType == 2) {
                    *outPasswordType = 6;
                } else if (rawType == 3) {
                    *outPasswordType = 2;
                } else if (rawType == 4) {
                    *outPasswordType = 4;
                } else {
                    MsvcStdString msgSlot = {};
                    const char *msg = reinterpret_cast<const char *>(
                        FUN_140482120(&msgSlot, "Unknown password type",
                                      static_cast<int64_t>(rem),
                                      reinterpret_cast<int64_t>(outScryptAndHandle)));
                    logMsg(param1[0], 3, msg);
                    if (raw.capacity > 0xF)
                        thunk_FUN_140e3676c(raw.u.heap_ptr);
                    return 0;
                }

                outScryptAndHandle[0] = static_cast<int64_t>(1 << (logN & 0x1f));
                outScryptAndHandle[1] = static_cast<int64_t>(1 << (logR & 0x1f));
                outScryptAndHandle[2] = static_cast<int64_t>(1 << (logP & 0x1f));
                result = 1;
            }
        }

        if (!headerValid) {
            MsvcStdString msgSlot = {};
            const char *msg = reinterpret_cast<const char *>(
                FUN_140482120(&msgSlot, "Cannot load password data - content",
                              0, reinterpret_cast<int64_t>(outScryptAndHandle)));
            logMsg(param1[0], 3, msg);
            result = 0;
        }
    }

    if (raw.capacity > 0xF)
        thunk_FUN_140e3676c(raw.u.heap_ptr);
    return result;
}

/* ============================================================================
 * [VA: 0x1404524a0 | MOBILeditForensic.exe.c:715422 | FUN_1404524a0]
 * Reconstructed: androidDecrypt::support::readUserCeKey
 *                (INFERRED — đọc CE key của userId từ "<base>/ce/<userId>/"
 *                trong thư mục con bắt đầu bằng 'c' — vd "current")
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Evidence:      literals "{}/ce/{}/" (10827),
 *                "Unable to open ce key directory: %s" (10845, qCritical 3),
 *                "Found ce key for user %d" (10932, qInfo 1),
 *                "Failed to read ce key for user %d" (10940, qWarning 2),
 *                "Skipping non-ce-key %s" (10986, qDebug 0),
 *                "Failed to find ce key for user %d" (11031, qCritical 3).
 * Ghidra 10768-11091.
 * ============================================================================ */
uint64_t readUserCeKey(void **param1, VoldEncryptedKeyEntry *outKey,
                       uint32_t userId, const MsvcStdString *baseDir)
{
    /* Ghidra 10818-10833: ceDir = format("{}/ce/{}/", baseDir, userId). */
    struct CeFmtPack {
        int64_t     tags0;
        uint64_t    tags1;
        const char *basePtr;
        uint64_t    baseLen;
        uint32_t    uid;
        uint32_t    pad;
    } pack = {
        -0x4000000000000000LL,
        0x2000000000000010ULL,
        msvcStrData(baseDir),
        baseDir->size,
        userId,
        0
    };
    struct FmtArgsRef {
        uint64_t   count;
        CeFmtPack *data;
    } argsRef = { 2, &pack };
    struct FmtView {
        const char *ptr;
        uint64_t    len;
    } fmtView = { "{}/ce/{}/", 9 };

    MsvcStdString ceDir = {};
    FUN_140433830(&ceDir, &fmtView, &argsRef);

    struct StrVec {
        MsvcStdString *begin;
        MsvcStdString *end;
        MsvcStdString *cap;
    } entries = {};

    typedef char (*ListDirFn)(void *self, const MsvcStdString *dir, void *outVec);
    long long *vft = *reinterpret_cast<long long **>(param1[0]);
    if (reinterpret_cast<ListDirFn>(vft[4])(param1[0], &ceDir, &entries) == '\0') {
        MsvcStdString msgSlot = {};
        const char *msg = reinterpret_cast<const char *>(
            FUN_140482120(&msgSlot, "Unable to open ce key directory: %s",
                          reinterpret_cast<int64_t>(msvcStrData(&ceDir)),
                          reinterpret_cast<int64_t>(baseDir)));
        logMsg(param1[0], 3, msg);
        FUN_14030e8b0(&entries);
        if (ceDir.capacity > 0xF)
            thunk_FUN_140e3676c(ceDir.u.heap_ptr);
        return 0;
    }

    for (MsvcStdString *it = entries.begin; it != entries.end; ++it) {
        if (0x7fffffffffffffffULL - ceDir.size < it->size)
            FUN_1400e7ad0();

        MsvcStdString subPath = {};
        uint64_t total = ceDir.size + it->size;
        uint64_t cap = 0xF;
        char *buf = subPath.u.inline_buf;
        if (total > 0xF) {
            cap = total | 0xF;
            if (cap < 0x16)
                cap = 0x16;
            buf = static_cast<char *>(FUN_140e361a4(static_cast<size_t>(cap + 1)));
            subPath.u.heap_ptr = buf;
        }
        subPath.size = total;
        subPath.capacity = cap;
        memcpy(buf, msvcStrData(&ceDir), ceDir.size);
        memcpy(buf + ceDir.size, msvcStrData(it), it->size);
        buf[total] = '\0';

        const char *nameData = msvcStrData(it);
        StrVec subEntries = {};
        bool isCeSlot = false;
        if (nameData[0] == 'c') {
            long long *curVft = *reinterpret_cast<long long **>(param1[0]);
            char subOk = reinterpret_cast<ListDirFn>(curVft[4])(
                param1[0], &subPath, &subEntries);
            if (subOk != '\0' && subEntries.begin != subEntries.end)
                isCeSlot = true;
        }

        if (isCeSlot) {
            uint64_t readOk = readVoldKeyDirectory(param1, outKey, &subPath);
            if (static_cast<char>(readOk) != '\0') {
                MsvcStdString msgSlot = {};
                const char *msg = reinterpret_cast<const char *>(
                    FUN_140482120(&msgSlot, "Found ce key for user %d",
                                  static_cast<int64_t>(userId),
                                  reinterpret_cast<int64_t>(baseDir)));
                logMsg(param1[0], 1, msg);
                FUN_14030e8b0(&subEntries);
                if (subPath.capacity > 0xF)
                    thunk_FUN_140e3676c(subPath.u.heap_ptr);
                FUN_14030e8b0(&entries);
                if (ceDir.capacity > 0xF)
                    thunk_FUN_140e3676c(ceDir.u.heap_ptr);
                return 1;
            }

            MsvcStdString msgWarn = {};
            const char *mWarn = reinterpret_cast<const char *>(
                FUN_140482120(&msgWarn, "Failed to read ce key for user %d",
                              static_cast<int64_t>(userId),
                              reinterpret_cast<int64_t>(baseDir)));
            logMsg(param1[0], 2, mWarn);
        } else {
            MsvcStdString msgSkip = {};
            const char *mSkip = reinterpret_cast<const char *>(
                FUN_140482120(&msgSkip, "Skipping non-ce-key %s",
                              reinterpret_cast<int64_t>(nameData),
                              reinterpret_cast<int64_t>(baseDir)));
            logMsg(param1[0], 0, mSkip);
        }

        FUN_14030e8b0(&subEntries);
        if (subPath.capacity > 0xF)
            thunk_FUN_140e3676c(subPath.u.heap_ptr);
    }

    MsvcStdString msgEnd = {};
    const char *mEnd = reinterpret_cast<const char *>(
        FUN_140482120(&msgEnd, "Failed to find ce key for user %d",
                      static_cast<int64_t>(userId),
                      reinterpret_cast<int64_t>(baseDir)));
    logMsg(param1[0], 3, mEnd);

    FUN_14030e8b0(&entries);
    if (ceDir.capacity > 0xF)
        thunk_FUN_140e3676c(ceDir.u.heap_ptr);
    return 0;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CFileBased::decryptVoldUserKey (VA: 0x140452ba0)
 * Original Unit : Android FBE module
 * Source Line   : MOBILeditForensic.exe.c:715752
 * REA Evidence  : ev_80ff821205058680511289aecf87a1d86aa6681d58c0af5bc1c55ee92479a7cb
 * Role          : Unwraps /misc/vold/user_keys via Android secdiscardable SHA512 appId + AES-256-GCM (software SHA512 or TEE Keymaster)
 * ========================================================================== */
MsvcStdString *decryptVoldUserKey(void **param1, MsvcStdString *outKey,
                                  const VoldEncryptedKeyEntry *voldEntry,
                                  const MsvcStdString *secret,
                                  const MsvcStdString *authToken)
{
    MsvcStdString appId = {};
    appId.capacity = 0xF;
    stretchVoldKey(param1, &appId, secret,
                   &voldEntry->stretching,
                   &voldEntry->salt,
                   &voldEntry->secdiscardable);

    if (appId.size == 0) {
        MsvcStdString msgSlot = {};
        const char *msg = reinterpret_cast<const char *>(
            FUN_140482120(&msgSlot, "Failed generating app id",
                          reinterpret_cast<int64_t>(secret),
                          reinterpret_cast<int64_t>(&voldEntry->stretching)));
        logMsg(param1[0], 3, msg);
        resetEmptySso(outKey);
        if (appId.capacity > 0xF)
            thunk_FUN_140e3676c(appId.u.heap_ptr);
        return outKey;
    }

    /* Ghidra 11185-11202: log qDebug(0) "Generated appID: %s". */
    {
        MsvcStdString appHex = {};
        MsvcStdString *hexPtr = reinterpret_cast<MsvcStdString *>(
            FUN_1404814b0(&appHex, reinterpret_cast<const char *>(&appId), '\0'));
        MsvcStdString msgSlot = {};
        const char *msg = reinterpret_cast<const char *>(
            FUN_140482120(&msgSlot, "Generated appID: %s",
                          reinterpret_cast<int64_t>(msvcStrData(hexPtr)),
                          reinterpret_cast<int64_t>(&voldEntry->stretching)));
        logMsg(param1[0], 0, msg);
        if (appHex.capacity > 0xF)
            thunk_FUN_140e3676c(appHex.u.heap_ptr);
    }

    /* Ghidra 11203-11230: dựng attrTree 0x58: "AES/GCM/NoPadding" + APPLICATION_ID(0x90000259). */
    long long *attrTree = static_cast<long long *>(FUN_140e361a4(0x58));
    attrTree[0] = reinterpret_cast<long long>(attrTree);
    attrTree[1] = reinterpret_cast<long long>(attrTree);
    attrTree[2] = reinterpret_cast<long long>(attrTree);
    *reinterpret_cast<uint16_t *>(attrTree + 3) = 0x101;
    uint64_t attrTreeHolder[2] = { reinterpret_cast<uint64_t>(attrTree), 0 };

    {
        MsvcStdString padStr = {};
        padStr.u.heap_ptr = static_cast<char *>(FUN_140e361a4(0x20));
        padStr.size = 0x11;
        padStr.capacity = 0x1f;
        memcpy(padStr.u.heap_ptr, "AES/GCM/NoPadding", 0x12);
        FUN_14047f720(attrTreeHolder, &padStr, 1);
        if (padStr.capacity > 0xF)
            thunk_FUN_140e3676c(padStr.u.heap_ptr);
    }
    FUN_14047f340(attrTreeHolder, 0x90000259ULL, &appId);

    /* Ghidra 11230-11237: tách nonce (12B → tag 0x900003e9, MAC_LENGTH 0x80) + ct||tag. */
    MsvcStdString ctAndTag = {};
    ctAndTag.capacity = 0xF;
    if (static_cast<char>(extractNonceAndCiphertext(
            &voldEntry->encryptedKey, attrTreeHolder, &ctAndTag)) == '\0') {
        /* Ghidra 11559-11612 */
        MsvcStdString encHex = {};
        MsvcStdString *hexPtr = reinterpret_cast<MsvcStdString *>(
            FUN_1404814b0(&encHex,
                          reinterpret_cast<const char *>(&voldEntry->encryptedKey),
                          '\0'));
        MsvcStdString msgSlot = {};
        const char *msg = reinterpret_cast<const char *>(
            FUN_140482120(&msgSlot, "Encrypted key too small: %s",
                          reinterpret_cast<int64_t>(msvcStrData(hexPtr)),
                          reinterpret_cast<int64_t>(&voldEntry->stretching)));
        logMsg(param1[0], 3, msg);
        if (encHex.capacity > 0xF)
            thunk_FUN_140e3676c(encHex.u.heap_ptr);

        resetEmptySso(outKey);
        if (ctAndTag.capacity > 0xF)
            thunk_FUN_140e3676c(ctAndTag.u.heap_ptr);
        FUN_1403e9060(attrTreeHolder, attrTreeHolder,
                      *reinterpret_cast<long long *>(attrTreeHolder[0] + 8));
        thunk_FUN_140e3676c(reinterpret_cast<void *>(attrTreeHolder[0]));
        if (appId.capacity > 0xF)
            thunk_FUN_140e3676c(appId.u.heap_ptr);
        return outKey;
    }

    typedef char (*KeymasterDecryptFn)(void *self, int purpose,
                                       const MsvcStdString *keyBlob,
                                       const void *inParams,
                                       const MsvcStdString *ciphertext,
                                       void *outParams,
                                       MsvcStdString *outPlain);

    auto runKeymasterDecrypt = [&](MsvcStdString *plainOut) -> char {
        long long *outTree = static_cast<long long *>(FUN_140e361a4(0x58));
        outTree[0] = reinterpret_cast<long long>(outTree);
        outTree[1] = reinterpret_cast<long long>(outTree);
        outTree[2] = reinterpret_cast<long long>(outTree);
        *reinterpret_cast<uint16_t *>(outTree + 3) = 0x101;
        uint64_t outTreeHolder[2] = { reinterpret_cast<uint64_t>(outTree), 0 };

        long long *vftKm = *reinterpret_cast<long long **>(param1[0]);
        char kmOk = reinterpret_cast<KeymasterDecryptFn>(vftKm[5])(
            param1[0], 1, &voldEntry->keymasterKeyBlob,
            attrTreeHolder, &ctAndTag, outTreeHolder, plainOut);

        FUN_1403e9060(outTreeHolder, outTreeHolder,
                      *reinterpret_cast<long long *>(outTreeHolder[0] + 8));
        thunk_FUN_140e3676c(reinterpret_cast<void *>(outTreeHolder[0]));
        return kmOk;
    };

    /* Ghidra 11238-11246: chọn software AES-GCM hay Keymaster. */
    bool useKeymaster = (voldEntry->keymasterKeyBlob.size != 0 &&
                         !(secret->size == 0 && authToken != nullptr && authToken->size != 0));

    if (!useKeymaster) {
        /* Ghidra 11246-11444: Software unwrap bằng "Android key wrapping key generation SHA512". */
        MsvcStdString msgSw = {};
        const char *mSw = reinterpret_cast<const char *>(
            FUN_140482120(&msgSw, "Decrypting without keymaster",
                          reinterpret_cast<int64_t>(&ctAndTag),
                          reinterpret_cast<int64_t>(&voldEntry->stretching)));
        logMsg(param1[0], 0, mSw);

        MsvcStdString nonceHolder = {};
        MsvcStdString *noncePtr = FUN_14047ed10(
            attrTreeHolder, &nonceHolder, 0x900003e9ULL, &PTR_143021428);

        static const char kWrapPrefix[] = "Android key wrapping key generation SHA512";
        MsvcStdString wrapPrefixStr = {};
        size_t wLen = 0;
        while (kWrapPrefix[wLen] != '\0')
            wLen++;
        FUN_1400ff800(&wrapPrefixStr, kWrapPrefix, wLen);

        MsvcStdString fullWrapHash = {};
        MsvcStdString *hashRes = personalizeSecdiscardableHash(
            param1, &fullWrapHash, &wrapPrefixStr, &appId);

        MsvcStdString aesKey = {};
        size_t keyTake = (hashRes->size < 0x20) ? hashRes->size : 0x20;
        FUN_1400ff800(&aesKey, msvcStrData(hashRes), keyTake);

        TwoStringHolder gcmOut = {};
        FUN_1404858f0(&gcmOut, 0, &aesKey, noncePtr, &ctAndTag);

        if (aesKey.capacity > 0xF)
            thunk_FUN_140e3676c(aesKey.u.heap_ptr);
        if (fullWrapHash.capacity > 0xF)
            thunk_FUN_140e3676c(fullWrapHash.u.heap_ptr);
        if (wrapPrefixStr.capacity > 0xF)
            thunk_FUN_140e3676c(wrapPrefixStr.u.heap_ptr);
        if (nonceHolder.capacity > 0xF)
            thunk_FUN_140e3676c(nonceHolder.u.heap_ptr);

        if (static_cast<uint8_t>(gcmOut.field00) != 0) {
            FUN_140293c50(outKey, &gcmOut.strA);
            clearTwoStrings(&gcmOut);
        } else if (voldEntry->keymasterKeyBlob.size != 0) {
            /* Ghidra 11362-11412: fallback sang Keymaster khi có keymasterKeyBlob. */
            MsvcStdString msgFb = {};
            const char *mFb = reinterpret_cast<const char *>(
                FUN_140482120(&msgFb, "Decrypt with keymaster fallback",
                              0, reinterpret_cast<int64_t>(noncePtr)));
            logMsg(param1[0], 0, mFb);

            MsvcStdString kmPlain = {};
            kmPlain.capacity = 0xF;
            if (runKeymasterDecrypt(&kmPlain) == '\0') {
                MsvcStdString msgKmErr = {};
                const char *mKmErr = reinterpret_cast<const char *>(
                    FUN_140482120(&msgKmErr, "Keymaster failed to decrypt key",
                                  0, reinterpret_cast<int64_t>(attrTreeHolder)));
                logMsg(param1[0], 3, mKmErr);
                resetEmptySso(outKey);
                if (kmPlain.capacity > 0xF)
                    FUN_1400f47c0(&kmPlain, kmPlain.u.heap_ptr, kmPlain.capacity);
            } else {
                *outKey = kmPlain;
            }
            clearTwoStrings(&gcmOut);
        } else {
            MsvcStdString msgErr = {};
            const char *mErr = reinterpret_cast<const char *>(
                FUN_140482120(&msgErr, "%s",
                              reinterpret_cast<int64_t>(msvcStrData(&gcmOut.strB)),
                              reinterpret_cast<int64_t>(noncePtr)));
            logMsg(param1[0], 3, mErr);
            resetEmptySso(outKey);
            clearTwoStrings(&gcmOut);
        }
    } else {
        /* Ghidra 11445-11557: Keymaster decrypt trực tiếp. */
        MsvcStdString msgKm = {};
        const char *mKm = reinterpret_cast<const char *>(
            FUN_140482120(&msgKm, "Decrypting with keymaster",
                          reinterpret_cast<int64_t>(&ctAndTag),
                          reinterpret_cast<int64_t>(&voldEntry->stretching)));
        logMsg(param1[0], 0, mKm);

        if (voldEntry->keymasterKeyBlob.size == 0) {
            MsvcStdString msgMiss = {};
            const char *mMiss = reinterpret_cast<const char *>(
                FUN_140482120(&msgMiss, "Missing keymaster_key_blob",
                              reinterpret_cast<int64_t>(mKm),
                              reinterpret_cast<int64_t>(&voldEntry->stretching)));
            logMsg(param1[0], 3, mMiss);
            resetEmptySso(outKey);
        } else {
            MsvcStdString kmPlain = {};
            kmPlain.capacity = 0xF;
            if (runKeymasterDecrypt(&kmPlain) != '\0') {
                *outKey = kmPlain;
            } else {
                MsvcStdString msgErr = {};
                const char *mErr = reinterpret_cast<const char *>(
                    FUN_140482120(&msgErr, "Keymaster failed to decrypt key",
                                  0, reinterpret_cast<int64_t>(attrTreeHolder)));
                logMsg(param1[0], 3, mErr);
                resetEmptySso(outKey);
                if (kmPlain.capacity > 0xF)
                    FUN_1400f47c0(&kmPlain, kmPlain.u.heap_ptr, kmPlain.capacity);
            }
        }
    }

    if (ctAndTag.capacity > 0xF)
        thunk_FUN_140e3676c(ctAndTag.u.heap_ptr);
    FUN_1403e9060(attrTreeHolder, attrTreeHolder,
                  *reinterpret_cast<long long *>(attrTreeHolder[0] + 8));
    thunk_FUN_140e3676c(reinterpret_cast<void *>(attrTreeHolder[0]));
    if (appId.capacity > 0xF)
        thunk_FUN_140e3676c(appId.u.heap_ptr);
    return outKey;
}

/* ============================================================================
 * [VA: 0x140453820 | MOBILeditForensic.exe.c:716269 | FUN_140453820]
 * Reconstructed: androidDecrypt::support::splitGcmBlobTriplet
 *                (INFERRED — tách blob ≥ 0x1c (28) byte thành:
 *                [0..12) 12B IV → outIv,
 *                [12..size-16) (size - 0x1c)B ciphertext → outCiphertext,
 *                [size-16..size) 16B GCM auth tag → outTag)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 11618-11716.
 * ============================================================================ */
uint64_t splitGcmBlobTriplet(const MsvcStdString *inBlob,
                             MsvcStdString *outIv,
                             MsvcStdString *outCiphertext,
                             MsvcStdString *outTag)
{
    uint64_t total = inBlob->size;
    if (total < 0x1c)
        return 0;

    /* 1. 12 byte đầu → outIv (Ghidra 11640-11656) */
    {
        MsvcStdString tmp = {};
        FUN_1400ff800(&tmp, msvcStrData(inBlob), 0xc);
        FUN_14030e920(outIv, &tmp);
        if (tmp.capacity > 0xF)
            thunk_FUN_140e3676c(tmp.u.heap_ptr);
    }

    /* 2. Phần giữa [0xc .. total - 0x10) → outCiphertext (Ghidra 11657-11679) */
    if (inBlob->size <= 0xb)
        FUN_140313790();
    {
        uint64_t rem = inBlob->size - 0xc;
        uint64_t ctLen = total - 0x1c;
        if (rem < ctLen)
            ctLen = rem;
        MsvcStdString tmp = {};
        FUN_1400ff800(&tmp, msvcStrData(inBlob) + 0xc, static_cast<size_t>(ctLen));
        FUN_14030e920(outCiphertext, &tmp);
        if (tmp.capacity > 0xF)
            thunk_FUN_140e3676c(tmp.u.heap_ptr);
    }

    /* 3. 16 byte cuối [total - 0x10 .. total) → outTag (Ghidra 11680-11708) */
    uint64_t tagOffset = total - 0x10;
    if (tagOffset > inBlob->size)
        FUN_140313790();
    {
        uint64_t avail = inBlob->size - tagOffset;
        size_t take = (avail < 0x10) ? static_cast<size_t>(avail) : 0x10;
        MsvcStdString tmp = {};
        FUN_1400ff800(&tmp, msvcStrData(inBlob) + tagOffset, take);
        FUN_14030e920(outTag, &tmp);
        if (tmp.capacity > 0xF)
            thunk_FUN_140e3676c(tmp.u.heap_ptr);
    }

    return 1;
}

/* ============================================================================
 * [VA: 0x140453a30 | MOBILeditForensic.exe.c:716373 | FUN_140453a30]
 * Reconstructed: androidDecrypt::support::extractNonceAndCiphertext
 *                (INFERRED — kiểm tra blob ≥ 0x1c byte; ghi 12B đầu làm
 *                KM_TAG_NONCE (0x900003e9) + KM_TAG_MAC_LENGTH (0x300003eb = 0x80)
 *                vào attrTree; phần dư [0xc..end) → outCiphertextAndTag)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 11721-11793.
 * ============================================================================ */
uint64_t extractNonceAndCiphertext(const MsvcStdString *encryptedBlob,
                                   void *attrTree,
                                   MsvcStdString *outCiphertextAndTag)
{
    if (encryptedBlob->size < 0x1c)
        return 0;

    {
        MsvcStdString nonce = {};
        FUN_1400ff800(&nonce, msvcStrData(encryptedBlob), 0xc);
        FUN_14047f340(attrTree, 0x900003e9ULL, &nonce);
        if (nonce.capacity > 0xF)
            thunk_FUN_140e3676c(nonce.u.heap_ptr);
    }

    FUN_14047f570(attrTree, 0x300003ebULL, 0x80);

    if (encryptedBlob->size < 0xc)
        FUN_140313790();
    {
        size_t rem = encryptedBlob->size - 0xc;
        MsvcStdString ct = {};
        FUN_1400ff800(&ct, msvcStrData(encryptedBlob) + 0xc, rem);
        FUN_14030e920(outCiphertextAndTag, &ct);
        if (ct.capacity > 0xF)
            thunk_FUN_140e3676c(ct.u.heap_ptr);
    }

    return 1;
}

/* ============================================================================
 * [VA: 0x140453bb0 | MOBILeditForensic.exe.c:716451 | FUN_140453bb0]
 * Reconstructed: androidDecrypt::support::stoiWithIndex
 *                (INFERRED — std::stoi(str, idx, base): validate + ghi số ký tự
 *                đã đọc vào *outIdx nếu khác nullptr)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 11796-11820.
 * ============================================================================ */
void stoiWithIndex(const MsvcStdString *str, int64_t *outIdx, int base)
{
    int *err = _errno();
    const char *data = msvcStrData(str);
    char *endPtr = nullptr;

    *err = 0;
    strtol(data, &endPtr, base);
    if (data != endPtr) {
        if (*err != 0x22 /* ERANGE */) {
            if (outIdx != nullptr)
                *outIdx = static_cast<int64_t>(endPtr - data);
            return;
        }
        /* WARNING: Subroutine does not return */
        std::_Xout_of_range("stoi argument out of range");
    }
    /* WARNING: Subroutine does not return */
    std::_Xinvalid_argument("invalid stoi argument");
}

/* ============================================================================
 * [VA: 0x140453c40 | MOBILeditForensic.exe.c:716479 | FUN_140453c40]
 * Reconstructed: androidDecrypt::support::stoullWithIndex
 *                (INFERRED — std::stoull(str, idx, base): validate + ghi số ký tự
 *                đã đọc vào *outIdx nếu khác nullptr)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 11823-11847.
 * ============================================================================ */
void stoullWithIndex(const MsvcStdString *str, int64_t *outIdx, int base)
{
    int *err = _errno();
    const char *data = msvcStrData(str);
    char *endPtr = nullptr;

    *err = 0;
    strtoull(data, &endPtr, base);
    if (data != endPtr) {
        if (*err != 0x22 /* ERANGE */) {
            if (outIdx != nullptr)
                *outIdx = static_cast<int64_t>(endPtr - data);
            return;
        }
        /* WARNING: Subroutine does not return */
        std::_Xout_of_range("stoull argument out of range");
    }
    /* WARNING: Subroutine does not return */
    std::_Xinvalid_argument("invalid stoull argument");
}

/* ============================================================================
 * [VA: 0x140453cd0 | MOBILeditForensic.exe.c:716507 | FUN_140453cd0]
 * Reconstructed: androidDecrypt::support::int32ToString
 *                (INFERRED — std::to_string(int): đổi số nguyên có dấu 32-bit
 *                sang MsvcStdString thập phân)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 11852-11886.
 * ============================================================================ */
MsvcStdString *int32ToString(MsvcStdString *outStr, uint32_t value)
{
    char buf[24];
    char *end = buf + sizeof(buf);
    char *p = end;

    if (static_cast<int32_t>(value) < 0) {
        uint32_t mag = 0U - value;
        do {
            --p;
            *p = static_cast<char>(mag) +
                 static_cast<char>(static_cast<uint64_t>(mag) / 10) * -10 + '0';
            mag = static_cast<uint32_t>(static_cast<uint64_t>(mag) / 10);
        } while (mag != 0);
        --p;
        *p = '-';
    } else {
        uint32_t u = value;
        do {
            --p;
            *p = static_cast<char>(u) +
                 static_cast<char>(static_cast<uint64_t>(u) / 10) * -10 + '0';
            u = static_cast<uint32_t>(static_cast<uint64_t>(u) / 10);
        } while (u != 0);
    }

    FUN_14041c8a0(outStr, p, end);
    return outStr;
}

/* ============================================================================
 * [VA: 0x140453da0 | MOBILeditForensic.exe.c:716547 | FUN_140453da0]
 * Reconstructed: androidDecrypt::support::uint32ToString
 *                (INFERRED — std::to_string(unsigned int): đổi số nguyên không
 *                dấu 32-bit sang MsvcStdString thập phân; khớp ::FUN_140453da0)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Ghidra 11891-11910.
 * ============================================================================ */
MsvcStdString *uint32ToString(MsvcStdString *outStr, uint32_t value)
{
    char buf[20];
    char *end = buf + sizeof(buf);
    char *p = end;
    uint32_t u = value;
    do {
        --p;
        *p = static_cast<char>(u) +
             static_cast<char>(static_cast<uint64_t>(u) / 10) * -10 + '0';
        u = static_cast<uint32_t>(static_cast<uint64_t>(u) / 10);
    } while (u != 0);

    FUN_14041c8a0(outStr, p, end);
    return outStr;
}

/* ============================================================================
 * [VA: 0x140453e30 | MOBILeditForensic.exe.c:716572 | FUN_140453e30]
 * Reconstructed: androidDecrypt::support::unwrapSpblobOuterLayer
 *                (INFERRED — bóc lớp ngoài của spblob theo version (+0xb0):
 *                - v1: lớp ngoài là inner layer nên copy trực tiếp strA/strB/strC
 *                  (+0xb8/+0xd8/+0xf8) ra outIv/outCiphertext/outTag;
 *                - v2/v3: lấy keystore entry (buildKeystoreEntry) cho spHandle
 *                  (+0x88), giải mã AES-GCM qua Keymaster vft[5] (+0x28) để thu
 *                  intermediate blob rồi tách bằng splitGcmBlobTriplet)
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Evidence:      literals "Cannot unwrap non-synthetic password" (11958, qCritical 3),
 *                "Unsupported spblob version" (11991, qCritical 3),
 *                "AES/GCM/NoPadding" (12010),
 *                "Failed to create an intermediate key" (12057, qCritical 3),
 *                "Failed to split intermediate key" (12067, qCritical 3).
 * Ghidra 11915-12107.
 * ============================================================================ */
uint64_t unwrapSpblobOuterLayer(void **param1,
                                const SpPasswordData *spData,
                                uint32_t *userIdPtr,
                                MsvcStdString *outIv,
                                MsvcStdString *outCiphertext,
                                MsvcStdString *outTag)
{
    if (spData->hasSynthetic == 0) {
        MsvcStdString msgSlot = {};
        const char *msg = reinterpret_cast<const char *>(
            FUN_140482120(&msgSlot, "Cannot unwrap non-synthetic password",
                          reinterpret_cast<int64_t>(userIdPtr),
                          reinterpret_cast<int64_t>(outIv)));
        logMsg(param1[0], 3, msg);
        return 0;
    }

    if (spData->version == 1) {
        /* Ghidra 11964-11987: v1 — copy strA, strB, strC trực tiếp. */
        if (outIv != &spData->strA)
            FUN_140295800(outIv, msvcStrData(&spData->strA), spData->strA.size);
        if (outCiphertext != &spData->strB)
            FUN_140295800(outCiphertext, msvcStrData(&spData->strB), spData->strB.size);
        if (outTag != &spData->strC)
            FUN_140295800(outTag, msvcStrData(&spData->strC), spData->strC.size);
        return 1;
    }

    if (spData->version != 2 && spData->version != 3) {
        MsvcStdString msgSlot = {};
        const char *msg = reinterpret_cast<const char *>(
            FUN_140482120(&msgSlot, "Unsupported spblob version",
                          reinterpret_cast<int64_t>(userIdPtr),
                          reinterpret_cast<int64_t>(outIv)));
        logMsg(param1[0], 3, msg);
        return 0;
    }

    /* Ghidra 11995-12026: v2 / v3 — lấy keystore entry & tạo attrTree AES/GCM/NoPadding. */
    MapStringHolder ksEntry = {};
    ksEntry.str.capacity = 0xF;
    buildKeystoreEntry(param1, reinterpret_cast<long long *>(&ksEntry),
                       static_cast<uint64_t>(spData->spHandle),
                       userIdPtr);

    long long *attrTree = static_cast<long long *>(FUN_140e361a4(0x58));
    attrTree[0] = reinterpret_cast<long long>(attrTree);
    attrTree[1] = reinterpret_cast<long long>(attrTree);
    attrTree[2] = reinterpret_cast<long long>(attrTree);
    *reinterpret_cast<uint16_t *>(attrTree + 3) = 0x101;
    uint64_t attrTreeHolder[2] = { reinterpret_cast<uint64_t>(attrTree), 0 };

    {
        MsvcStdString padStr = {};
        padStr.u.heap_ptr = static_cast<char *>(FUN_140e361a4(0x20));
        padStr.size = 0x11;
        padStr.capacity = 0x1f;
        memcpy(padStr.u.heap_ptr, "AES/GCM/NoPadding", 0x12);
        FUN_14047f720(attrTreeHolder, &padStr, 1);
        if (padStr.capacity > 0xF)
            thunk_FUN_140e3676c(padStr.u.heap_ptr);
    }

    FUN_14047f340(attrTreeHolder, 0x900003e9ULL, &spData->strA);
    FUN_14047f570(attrTreeHolder, 0x300003ebULL, spData->strC.size << 3);

    /* Ghidra 12027-12055: ctWithTag = strB || strC → Keymaster decrypt vft[5] (+0x28). */
    if (0x7fffffffffffffffULL - spData->strB.size < spData->strC.size)
        FUN_1400e7ad0();

    MsvcStdString ctWithTag = {};
    FUN_140434dc0(&ctWithTag, 0, &spData->strB,
                  msvcStrData(&spData->strB), spData->strB.size,
                  msvcStrData(&spData->strC), spData->strC.size);

    MsvcStdString intermediate = {};
    intermediate.capacity = 0xF;

    typedef char (*KeymasterDecryptFn)(void *self, int purpose,
                                       const MsvcStdString *keyBlob,
                                       const void *inParams,
                                       const MsvcStdString *ciphertext,
                                       const void *extraCtx,
                                       MsvcStdString *outPlain);
    long long *vft = *reinterpret_cast<long long **>(param1[0]);
    char kmOk = reinterpret_cast<KeymasterDecryptFn>(vft[5])(
        param1[0], 1, &ksEntry.str, attrTreeHolder,
        &ctWithTag, &ksEntry, &intermediate);

    if (ctWithTag.capacity > 0xF)
        thunk_FUN_140e3676c(ctWithTag.u.heap_ptr);

    uint64_t result = 0;
    const char *errLiteral = nullptr;
    if (kmOk == '\0') {
        errLiteral = "Failed to create an intermediate key";
    } else if (static_cast<char>(splitGcmBlobTriplet(
                   &intermediate, outIv, outCiphertext, outTag)) != '\0') {
        result = 1;
    } else {
        errLiteral = "Failed to split intermediate key";
    }

    if (errLiteral != nullptr) {
        MsvcStdString msgSlot = {};
        const char *msg = reinterpret_cast<const char *>(
            FUN_140482120(&msgSlot, errLiteral,
                          reinterpret_cast<int64_t>(outCiphertext),
                          reinterpret_cast<int64_t>(outTag)));
        logMsg(param1[0], 3, msg);
    }

    if (intermediate.capacity > 0xF)
        thunk_FUN_140e3676c(intermediate.u.heap_ptr);
    FUN_1403e9060(attrTreeHolder, attrTreeHolder,
                  *reinterpret_cast<long long *>(attrTreeHolder[0] + 8));
    thunk_FUN_140e3676c(reinterpret_cast<void *>(attrTreeHolder[0]));
    mapStringHolderDtor(&ksEntry);
    return result;
}

/* ============================================================================
 * [VA: 0x1404542c0 | MOBILeditForensic.exe.c:716770 | FUN_1404542c0]
 * Reconstructed: androidDecrypt::support::deriveFbeKeyFromSyntheticSecret
 *                (INFERRED — từ synthetic password secret (param_5) suy ra
 *                "fbe-key" theo version (+0xb0):
 *                - v3: SP800-108 KDF (FUN_140487420) với label "fbe-key" và
 *                  context "android-synthetic-password-personalization-context";
 *                - v2: personalizeSecdiscardableHash("fbe-key", secret);
 *                - v1: intermediate secret còn bọc Keystore → giải mã qua
 *                  buildKeystoreEntry + extractNonceAndCiphertext + vft[5],
 *                  rồi personalizeSecdiscardableHash("fbe-key", sp))
 * Original unit: CFileBased.cpp (range 2 — dải VA)
 * Evidence:      literals "Cannot unwrap non-synthetic password" (12163),
 *                "Unsupported spblob version" (12179),
 *                "android-synthetic-password-personalization-context" (12197),
 *                "fbe-key" (@DAT_141cf1398 — strlen scan `"be-key" + sVar9` @12206/12265/12366),
 *                "SP800 failed: %s" (12244, qCritical 3),
 *                "Failed to split intermediate secret" (12305, qCritical 3),
 *                "Failed to decrypt intermediate secret using keystore blob" (12354, qCritical 3).
 * Ghidra 12112-12410.
 * ============================================================================ */
MsvcStdString *deriveFbeKeyFromSyntheticSecret(void **param1,
                                               MsvcStdString *outFbeKey,
                                               const SpPasswordData *spData,
                                               uint32_t *userIdPtr,
                                               const MsvcStdString *unwrappedSecret)
{
    static const char kFbeKeyLabel[] = "fbe-key";

    if (spData->hasSynthetic == 0) {
        MsvcStdString msgSlot = {};
        const char *msg = reinterpret_cast<const char *>(
            FUN_140482120(&msgSlot, "Cannot unwrap non-synthetic password",
                          reinterpret_cast<int64_t>(spData),
                          reinterpret_cast<int64_t>(userIdPtr)));
        logMsg(param1[0], 3, msg);
        resetEmptySso(outFbeKey);
        return outFbeKey;
    }

    /* ---- Version 3: SP800-108 KDF (Ghidra 12176-12257) ---- */
    if (spData->version == 3) {
        static const char kSp800Ctx[] =
            "android-synthetic-password-personalization-context";
        MsvcStdString ctxStr = {};
        size_t ctxLen = 0;
        while (kSp800Ctx[ctxLen] != '\0')
            ctxLen++;
        FUN_1400ff800(&ctxStr, kSp800Ctx, ctxLen);

        MsvcStdString labelStr = {};
        size_t lblLen = 0;
        while (kFbeKeyLabel[lblLen] != '\0')
            lblLen++;
        FUN_1400ff800(&labelStr, kFbeKeyLabel, lblLen);

        TwoStringHolder kdfOut = {};
        FUN_140487420(&kdfOut, &labelStr, &ctxStr, unwrappedSecret);

        if (labelStr.capacity > 0xF)
            thunk_FUN_140e3676c(labelStr.u.heap_ptr);
        if (ctxStr.capacity > 0xF)
            thunk_FUN_140e3676c(ctxStr.u.heap_ptr);

        if (static_cast<uint8_t>(kdfOut.field00) == 0) {
            MsvcStdString msgSlot = {};
            const char *msg = reinterpret_cast<const char *>(
                FUN_140482120(&msgSlot, "SP800 failed: %s",
                              reinterpret_cast<int64_t>(msvcStrData(&kdfOut.strB)),
                              reinterpret_cast<int64_t>(unwrappedSecret)));
            logMsg(param1[0], 3, msg);
            resetEmptySso(outFbeKey);
            clearTwoStrings(&kdfOut);
            return outFbeKey;
        }

        FUN_140293c50(outFbeKey, &kdfOut.strA);
        clearTwoStrings(&kdfOut);
        return outFbeKey;
    }

    /* ---- Version 2: SHA-512 personalization("fbe-key", secret) (Ghidra 12258-12282) ---- */
    if (spData->version == 2) {
        MsvcStdString labelStr = {};
        size_t lblLen = 0;
        while (kFbeKeyLabel[lblLen] != '\0')
            lblLen++;
        FUN_1400ff800(&labelStr, kFbeKeyLabel, lblLen);

        personalizeSecdiscardableHash(param1, outFbeKey, &labelStr, unwrappedSecret);
        if (labelStr.capacity > 0xF)
            thunk_FUN_140e3676c(labelStr.u.heap_ptr);
        return outFbeKey;
    }

    /* ---- Unsupported version (≠ 1, 2, 3) (Ghidra 12174-12187) ---- */
    if (spData->version != 1) {
        MsvcStdString msgSlot = {};
        const char *msg = reinterpret_cast<const char *>(
            FUN_140482120(&msgSlot, "Unsupported spblob version",
                          reinterpret_cast<int64_t>(spData),
                          reinterpret_cast<int64_t>(userIdPtr)));
        logMsg(param1[0], 3, msg);
        resetEmptySso(outFbeKey);
        return outFbeKey;
    }

    /* ---- Version 1: unwrap intermediate secret bằng Keystore rồi SHA-512("fbe-key", sp) (Ghidra 12283-12410) ---- */
    MapStringHolder ksEntry = {};
    ksEntry.str.capacity = 0xF;
    buildKeystoreEntry(param1, reinterpret_cast<long long *>(&ksEntry),
                       static_cast<uint64_t>(spData->spHandle),
                       reinterpret_cast<uint *>(userIdPtr));

    long long *attrTree = static_cast<long long *>(FUN_140e361a4(0x58));
    attrTree[0] = reinterpret_cast<long long>(attrTree);
    attrTree[1] = reinterpret_cast<long long>(attrTree);
    attrTree[2] = reinterpret_cast<long long>(attrTree);
    *reinterpret_cast<uint16_t *>(attrTree + 3) = 0x101;
    uint64_t attrTreeHolder[2] = { reinterpret_cast<uint64_t>(attrTree), 0 };

    MsvcStdString ctAndTag = {};
    ctAndTag.capacity = 0xF;
    MsvcStdString syntheticPwd = {};
    syntheticPwd.capacity = 0xF;

    if (static_cast<char>(extractNonceAndCiphertext(
            unwrappedSecret, attrTreeHolder, &ctAndTag)) == '\0') {
        MsvcStdString msgSlot = {};
        const char *msg = reinterpret_cast<const char *>(
            FUN_140482120(&msgSlot, "Failed to split intermediate secret",
                          reinterpret_cast<int64_t>(&ctAndTag),
                          reinterpret_cast<int64_t>(userIdPtr)));
        logMsg(param1[0], 3, msg);
        resetEmptySso(outFbeKey);
    } else {
        typedef char (*KeymasterDecryptFn)(void *self, int purpose,
                                           const MsvcStdString *keyBlob,
                                           const void *inParams,
                                           const MsvcStdString *ciphertext,
                                           const void *extraCtx,
                                           MsvcStdString *outPlain);
        long long *vft = *reinterpret_cast<long long **>(param1[0]);
        char kmOk = reinterpret_cast<KeymasterDecryptFn>(vft[5])(
            param1[0], 1, &ksEntry.str, attrTreeHolder,
            &ctAndTag, &ksEntry, &syntheticPwd);

        if (kmOk == '\0') {
            MsvcStdString msgSlot = {};
            const char *msg = reinterpret_cast<const char *>(
                FUN_140482120(&msgSlot,
                              "Failed to decrypt intermediate secret using keystore blob",
                              reinterpret_cast<int64_t>(&ksEntry.str),
                              reinterpret_cast<int64_t>(attrTreeHolder)));
            logMsg(param1[0], 3, msg);
            resetEmptySso(outFbeKey);
        } else {
            MsvcStdString labelStr = {};
            size_t lblLen = 0;
            while (kFbeKeyLabel[lblLen] != '\0')
                lblLen++;
            FUN_1400ff800(&labelStr, kFbeKeyLabel, lblLen);

            personalizeSecdiscardableHash(param1, outFbeKey, &labelStr, &syntheticPwd);
            if (labelStr.capacity > 0xF)
                thunk_FUN_140e3676c(labelStr.u.heap_ptr);
        }
    }

    if (syntheticPwd.capacity > 0xF)
        thunk_FUN_140e3676c(syntheticPwd.u.heap_ptr);
    if (ctAndTag.capacity > 0xF)
        thunk_FUN_140e3676c(ctAndTag.u.heap_ptr);
    FUN_1403e9060(attrTreeHolder, attrTreeHolder,
                  *reinterpret_cast<long long *>(attrTreeHolder[0] + 8));
    thunk_FUN_140e3676c(reinterpret_cast<void *>(attrTreeHolder[0]));
    mapStringHolderDtor(&ksEntry);
    return outFbeKey;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CFileBased::unwrapSpblobToFbeKey (VA: 0x1404548f0)
 * Original Unit : Android FBE module
 * Source Line   : MOBILeditForensic.exe.c:717074
 * REA Evidence  : ev_e21a66e5635640dc7b615a8942f774e4cdcbe4047203d1f73e18db99fedfa0ca
 * Role          : Unwraps Keystore outer AES-GCM & inner application-id AES-256-GCM spblob layers to derive fbe-key
 * ========================================================================== */
MsvcStdString *unwrapSpblobToFbeKey(void **param1,
                                    MsvcStdString *outFbeKey,
                                    const MsvcStdString *passwordToken,
                                    const SpPasswordData *spData,
                                    uint32_t *userIdPtr)
{
    /* Ghidra 12489-12501: bắt buộc phải có secdiscardable (+0x90, size @+0xa0). */
    if (spData->secdiscardable.size == 0) {
        MsvcStdString msgSlot = {};
        const char *msg = reinterpret_cast<const char *>(
            FUN_140482120(&msgSlot,
                          "Cannot unwrap synthetic password without secdis",
                          reinterpret_cast<int64_t>(passwordToken),
                          reinterpret_cast<int64_t>(spData)));
        logMsg(param1[0], 3, msg);
        resetEmptySso(outFbeKey);
        return outFbeKey;
    }

    /* Ghidra 12502-12572: appIdKey = truncate_32B(SHA512(pad128("application-id") || (passwordToken || secdiscardable))). */
    if (0x7fffffffffffffffULL - passwordToken->size < spData->secdiscardable.size)
        FUN_1400e7ad0();

    MsvcStdString tokenPlusSecdis = {};
    FUN_140434dc0(&tokenPlusSecdis, 0, passwordToken,
                  msvcStrData(passwordToken), passwordToken->size,
                  msvcStrData(&spData->secdiscardable), spData->secdiscardable.size);

    static const char kAppIdLabel[] = "application-id";
    MsvcStdString appIdLabel = {};
    size_t lblLen = 0;
    while (kAppIdLabel[lblLen] != '\0')
        lblLen++;
    FUN_1400ff800(&appIdLabel, kAppIdLabel, lblLen);

    MsvcStdString fullAppHash = {};
    MsvcStdString *hashPtr = personalizeSecdiscardableHash(
        param1, &fullAppHash, &appIdLabel, &tokenPlusSecdis);

    MsvcStdString appAesKey = {};
    size_t keyTake = (hashPtr->size < 0x20) ? hashPtr->size : 0x20;
    FUN_1400ff800(&appAesKey, msvcStrData(hashPtr), keyTake);

    if (fullAppHash.capacity > 0xF)
        thunk_FUN_140e3676c(fullAppHash.u.heap_ptr);
    if (appIdLabel.capacity > 0xF)
        thunk_FUN_140e3676c(appIdLabel.u.heap_ptr);
    if (tokenPlusSecdis.capacity > 0xF)
        thunk_FUN_140e3676c(tokenPlusSecdis.u.heap_ptr);

    /* Ghidra 12573-12645: bóc lớp ngoài spblob → innerIv, innerCt, innerTag. */
    MsvcStdString innerIv = {};
    innerIv.capacity = 0xF;
    MsvcStdString innerCt = {};
    innerCt.capacity = 0xF;
    MsvcStdString innerTag = {};
    innerTag.capacity = 0xF;

    if (static_cast<char>(unwrapSpblobOuterLayer(
            param1, spData, userIdPtr, &innerIv, &innerCt, &innerTag)) == '\0') {
        MsvcStdString msgSlot = {};
        const char *msg = reinterpret_cast<const char *>(
            FUN_140482120(&msgSlot, "Unwrap spblob password failed",
                          reinterpret_cast<int64_t>(userIdPtr),
                          reinterpret_cast<int64_t>(&innerIv)));
        logMsg(param1[0], 3, msg);
        resetEmptySso(outFbeKey);

        if (innerTag.capacity > 0xF)
            thunk_FUN_140e3676c(innerTag.u.heap_ptr);
        if (innerCt.capacity > 0xF)
            thunk_FUN_140e3676c(innerCt.u.heap_ptr);
        if (innerIv.capacity > 0xF)
            thunk_FUN_140e3676c(innerIv.u.heap_ptr);
        if (appAesKey.capacity > 0xF)
            thunk_FUN_140e3676c(appAesKey.u.heap_ptr);
        return outFbeKey;
    }

    /* Ghidra 12647-12756: nối innerCt || innerTag rồi giải mã AES-256-GCM bằng appAesKey + innerIv. */
    if (0x7fffffffffffffffULL - innerCt.size < innerTag.size)
        FUN_1400e7ad0();

    MsvcStdString innerCtAndTag = {};
    uint64_t totalCt = innerCt.size + innerTag.size;
    uint64_t ctCap = 0xF;
    char *ctBuf = innerCtAndTag.u.inline_buf;
    if (totalCt > 0xF) {
        ctCap = totalCt | 0xF;
        if (ctCap < 0x16)
            ctCap = 0x16;
        ctBuf = static_cast<char *>(FUN_140e361a4(static_cast<size_t>(ctCap + 1)));
        innerCtAndTag.u.heap_ptr = ctBuf;
    }
    innerCtAndTag.size = totalCt;
    innerCtAndTag.capacity = ctCap;
    memcpy(ctBuf, msvcStrData(&innerCt), innerCt.size);
    memcpy(ctBuf + innerCt.size, msvcStrData(&innerTag), innerTag.size);
    ctBuf[totalCt] = '\0';

    TwoStringHolder gcmOut = {};
    FUN_1404858f0(&gcmOut, 0, &appAesKey, &innerIv, &innerCtAndTag);
    if (innerCtAndTag.capacity > 0xF)
        thunk_FUN_140e3676c(innerCtAndTag.u.heap_ptr);

    if (static_cast<uint8_t>(gcmOut.field00) == 0) {
        MsvcStdString msgSlot = {};
        const char *msg = reinterpret_cast<const char *>(
            FUN_140482120(&msgSlot, "AES GCM decrypt failed: %s",
                          reinterpret_cast<int64_t>(msvcStrData(&gcmOut.strB)),
                          reinterpret_cast<int64_t>(&innerIv)));
        logMsg(param1[0], 3, msg);
        resetEmptySso(outFbeKey);
        clearTwoStrings(&gcmOut);
    } else {
        /* Ghidra 12757-12778: move unwrapped secret → deriveFbeKeyFromSyntheticSecret. */
        MsvcStdString secret = gcmOut.strA;
        gcmOut.strA.size = 0;
        gcmOut.strA.capacity = 0xF;
        gcmOut.strA.u.inline_buf[0] = '\0';

        deriveFbeKeyFromSyntheticSecret(param1, outFbeKey, spData, userIdPtr, &secret);
        if (secret.capacity > 0xF)
            thunk_FUN_140e3676c(secret.u.heap_ptr);
        clearTwoStrings(&gcmOut);
    }

    if (innerTag.capacity > 0xF)
        thunk_FUN_140e3676c(innerTag.u.heap_ptr);
    if (innerCt.capacity > 0xF)
        thunk_FUN_140e3676c(innerCt.u.heap_ptr);
    if (innerIv.capacity > 0xF)
        thunk_FUN_140e3676c(innerIv.u.heap_ptr);
    if (appAesKey.capacity > 0xF)
        thunk_FUN_140e3676c(appAesKey.u.heap_ptr);
    return outFbeKey;
}

} // namespace support
} // namespace androidDecrypt
