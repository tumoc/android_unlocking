/*
 * AndroidDecryptTrustonicTrustlets.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\AndroidDecryptTrustonicTrustlets.cpp
 * Nguồn tái tạo: ../src/04_tee_samsung_teegris_kinibi_mdfpp.c — 14 khối marker
 *   (VA 0x14048d900..0x14048f9c0, src lines 2917..4471):
 *   FUN_14048d900, FUN_14048d940, FUN_14048db70, FUN_14048dc00, FUN_14048dc70,
 *   FUN_14048dfb0, FUN_14048e510, FUN_14048e610, FUN_14048e8b0, FUN_14048eaa0,
 *   FUN_14048ede0, FUN_14048f370, FUN_14048f950, FUN_14048f9c0
 *   (ngoài ra 1 khối `[FID Helper | MOBILeditForensic.exe.c:759806]`
 *   `deallocate` của Visual Studio 2019 Release ở src 3067-3107 — không phải
 *   VA marker).
 * Subsystem: Trustonic Kinibi Keymaster & Gatekeeper trustlet providers
 *   (kinh qua base interface của CAndroidDecryptKinibiTrustonicKeymaster /
 *   CAndroidDecryptKinibiTrustonicGatekeeper, vftable symbol tại KinibiTee
 *   initialize src 04:242/261; gọi bởi CAndroidDecryptTrustlet @06:719179..719377
 *   qua vft[2] +0x10 / vft[3] +0x18) + 2 hàm TLS error formatter cuối range 3
 *   (FUN_14048f950/f9c0 — auxtools/imgtools/mmtools/fstools/hashtools/auto/pool).
 * Style: xem STYLE_GUIDE.md. QtMsgType: 2 = qWarning (toàn bộ 13 logger site).
 * Bằng chứng phân ranh unit:
 *   - 4 helper `std::vector<QByteArray>` đầu tiên (`d900/d940/db70/dc00`) thuộc
 *     unit này vì `FUN_14048d940` chỉ được gọi từ `FUN_14048dfb0` (4 call-site
 *     src 3305/3323/3413/3430), `d940` gọi `FUN_14048dc00` (@2948), và
 *     `AndroidDecryptMdfppKeymaster.cpp` không hề dùng `std::vector<QByteArray>`.
 *   - Literal QMessageLogger `"…\qunlocking\AndroidDecryptTrustonicTrustlets.cpp"`
 *     xuất hiện xuyên suốt `dc70` (lines 0x72, 0x7f), `e610` (0x23, 0x2b),
 *     `e8b0` (0xb1, 0xb7, 0xbd, 0xc4), `eaa0` (0xef), `ede0` (0x38, 0x48, 0x53,
 *     0x5d), `f370` (0x8a).
 *   - `f950/f9c0` nằm ở đuôi contiguous VA range 3 (`0x14048bf00..0x14048f9c0`)
 *     ngay sau `f370` (STYLE_GUIDE §4.2).
 */

#include "qunlocking/android_decrypt_tee.h"

#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- ext khai báo (hàm ngoài tệp carved — MSVC CRT / Qt5 / helpers) ---- */

void _invalid_parameter_noinfo_noreturn(void);   /* ext: MSVC noreturn assert */
void *FUN_140e361a4(size_t size);                /* ext: operator new thunk */
void  thunk_FUN_140e3676c(void *block);          /* ext: operator delete thunk */
void  FUN_1400e7ad0(void);                       /* ext: MSVC std::string _Xlen (noreturn) */
void  FUN_1400eab20(void);                       /* ext: MSVC std::_Throw_bad_array_new_length (noreturn) */
void  FUN_1404571c0(void);                       /* ext: MSVC span/range guard (noreturn) */

namespace std {
void _Xlength_error(const char *msg);            /* ext: MSVC STL noreturn */
} // namespace std

/* ext: MSVC thread-safe local static init (`__Init_thread_header` /
 * `_Init_thread_footer` + atexit dtors). */
void FUN_140e3681c(int *guard);                  /* ext: _Init_thread_header */
void _Init_thread_footer(int *guard);            /* ext: MSVC CRT */
void FUN_1418c51d0(void);                        /* ext: atexit ~DAT_143666030 */
void FUN_1418c51e0(void);                        /* ext: atexit ~DAT_143666010 */
void FUN_1418c51f0(void);                        /* ext: atexit ~DAT_143666020 */

/* ext: MsvcStdString helpers. */
void  FUN_1400ff800(MsvcStdString *out, const void *data, size_t len);
                                                 /* ext: MsvcString ctor (ptr,len) */
void  FUN_14030e920(MsvcStdString *dst, MsvcStdString *src);
                                                 /* ext: MsvcString move/copy-assign */

/* ext: Keymaster param lookup theo tag — Ghidra FUN_14047ed10 (mode 0x90000259 =
 * KM_TAG_APPLICATION_ID). Precedent: AndroidDecryptMdfppKeymaster.cpp:61. */
MsvcStdString *FUN_14047ed10(longlong *inParams, MsvcStdString *out,
                             uint32_t tag, const void *vtable);
extern const void *PTR_143021428;                /* ext: vtable constant */

/* ext: Span pair {data, size} + AES-GCM / AEAD unwrap helper FUN_1403d8820
 * (def file 11:2619; precedent PhysicalCracker.cpp:143-156). */
struct TrustonicSpan {
    const void *data;                            /* +0x00 */
    uint64_t    size;                            /* +0x08 */
};
MsvcStdString *FUN_1403d8820(MsvcStdString *out, int mode,
                             const TrustonicSpan *ct,
                             const TrustonicSpan *key,
                             const TrustonicSpan *iv,
                             const TrustonicSpan *tag,
                             const TrustonicSpan *aad);

/* ext: TLS error context getter (0xC08 B block) — FUN_1404ed730 (f950/f9c0). */
void *FUN_1404ed730(uint32_t tlsSize);

/* ext: Wrapping layout descriptors (16 B = {u32 aadLen, u32 ivLen, u32 tagLen,
 * u8 useAppIdHash, pad[3]}) — truyền vào FUN_14048f370 từ FUN_14048dc70. */
struct TrustonicWrapSpec {
    uint32_t aadSize;                            /* +0x00 (puVar8[0]) */
    uint32_t ivSize;                             /* +0x04 (puVar8[1]) */
    uint32_t tagSize;                            /* +0x08 (puVar8[2]) */
    uint8_t  deriveWithAppId;                    /* +0x0C ((char)puVar8[3] != 0) */
    uint8_t  pad0D[3];
};
extern const TrustonicWrapSpec DAT_141cf61c0;    /* ext: legacy/KemasterM layout */
extern const TrustonicWrapSpec DAT_141cf61d0;    /* ext: Trustonic wrapping v1 */
extern const TrustonicWrapSpec DAT_141cf61e0;    /* ext: Trustonic wrapping v2 */

/* ext: Thread-safe static QByteArray singletons (dfb0 / eaa0). */
extern QByteArray DAT_143666010;                 /* ext: QByteArray(0x20, '\x0c') */
extern int        DAT_143666018;                 /* ext: init guard */
extern QByteArray DAT_143666020;                 /* ext: "Trustonic Keymaster wrapping key\0" */
extern int        DAT_143666028;                 /* ext: init guard */
extern QByteArray DAT_143666030;                 /* ext: "gatekeeper" + fromHex("0076023B...") */
extern int        DAT_143666038;                 /* ext: init guard */

/* ext: Error message tables cho FUN_14048f9c0. */
extern const char  DAT_141cf1d40[];              /* ext: "%s" format string */
extern const char *PTR_s_Insufficient_memory_1434e8b90[];            /* bit 24: auxtools (< 2) */
extern const char *PTR_s_Missing_image_file_names_1434e8c00[];       /* bit 25: imgtools (< 0xe) */
extern const char *PTR_s_Cannot_determine_partition_type_1434e8c70[];/* bit 26: mmtools (< 10) */
extern const char *PTR_s_Cannot_determine_file_system_typ_1434e8cc0[];/* bit 27: fstools (< 0x16) */
extern const char *PTR_s_Cannot_determine_hash_database_t_1434e8d70[];/* bit 28: hashtools (< 0xd) */
extern const char *PTR_s_Database_Error_1434e8dd8[];                 /* bit 29: auto (< 4) */
extern const char *PTR_s_Cannot_determine_pool_container_t_1434e8df8[];/* bit 30: pool (< 4) */

/* ext: Qt5 logger + QCryptographicHash + QByteArray helpers (provided by qt_ghidra_compat.h). */

/* ---- helper nội bộ ---- */
namespace {

/* ext: MSVC SSO heap-free — Ghidra idiom: if cap > 0xF { p = data;
 * if cap + 1 > 0xFFF p = *(data - 8); check 0x1f < dist → noreturn; delete p; } */
void freeMsvcStringHeap(char *data, uint64_t cap)
{
    if (cap > 0xF) {
        char *p = data;
        if (cap + 1 > 0xFFF) {
            p = *reinterpret_cast<char **>(data - 8);
            if (0x1F < static_cast<uint64_t>(data - 8 - p))
                _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(p);
    }
}

/* Ghidra SSO-reset idiom: {data = 0, size = 0, capacity = 0xF, byte0 = 0}. */
void msvcClear(MsvcStdString *s)
{
    s->u.heap_ptr = nullptr;
    *reinterpret_cast<uint64_t *>(s->u.inline_buf + 8) = 0;
    s->size = 0;
    s->capacity = 0xF;
    s->u.inline_buf[0] = 0;
}

/* Ghidra SSO-resolve idiom: cap > 0xF ? heap_ptr : inline_buf. */
const char *ssoData(const MsvcStdString *s)
{
    return (s->capacity > 0xF) ? s->u.heap_ptr : s->u.inline_buf;
}

char *ssoMutableData(MsvcStdString *s)
{
    return (s->capacity > 0xF) ? s->u.heap_ptr : s->u.inline_buf;
}

/* Big-endian u32 byte-swap — Ghidra:
 * u >> 24 | (u & 0xff0000) >> 8 | (u & 0xff00) << 8 | u << 24. */
uint32_t bswap32(uint32_t u)
{
    return (u >> 0x18) | ((u & 0x00FF0000U) >> 8) |
           ((u & 0x0000FF00U) << 8) | (u << 0x18);
}

/* Giải phóng buffer aligned (> 0xFFF dùng header tại ptr - 8) của std::vector<QByteArray>. */
void freeAlignedVectorBuffer(void *buf, uint64_t byteCap)
{
    void *raw = buf;
    if (0xFFF < (byteCap & ~static_cast<uint64_t>(7))) {
        raw = *reinterpret_cast<void **>(static_cast<char *>(buf) - 8);
        if (0x1F < static_cast<uint64_t>(
                       static_cast<char *>(buf) - 8 - static_cast<char *>(raw))) {
            _invalid_parameter_noinfo_noreturn();
        }
    }
    thunk_FUN_140e3676c(raw);
}

} // namespace

namespace qunlocking {

/* ============================================================================
 * Layout INFERRED (offset Ghidra param_1 + KinibiTee.cpp:139-156 + Trustlet.cpp):
 *
 * QByteArrayVector (24 B — MSVC std::vector<QByteArray>, sizeof(QByteArray)==8):
 *   +0x00 QByteArray* first  (*param_1)
 *   +0x08 QByteArray* last   (param_1[1])
 *   +0x10 QByteArray* end    (param_1[2])
 *   Lưu ý Ghidra pointer arithmetic: QByteArray được khai báo là mảng 1 byte
 *   opaque trong header Ghidra nên `ptr + 8` trong `.c` chính là `+ 1` phần tử
 *   QByteArray (8 byte/phần tử, `>> 3` để tính count @2946/2954).
 *
 * TrustonicRootOfTrustInfo (0x30 B — out slot của vft[5] +0x28 tại dfb0:3332):
 *   +0x00 int           kind   (0 == có ROT string, 2 == empty — cf. KinibiMaterialInfo)
 *   +0x04 uint32_t      pad04
 *   +0x08 MsvcStdString rot    (local_78/local_68/local_60 @3338-3341/3441)
 *   +0x28 uint8_t       flag
 *
 * CAndroidDecryptTrustonicKeymaster (INFERRED base/implementation cho
 * CAndroidDecryptKinibiTrustonicKeymaster — KinibiTee.cpp:151):
 *   vft slots gọi trên `this`:
 *     [2] +0x10 getAesKeyMaterial(kmBlob, params, outKey) -> bool (e610;
 *               caller: CAndroidDecryptTrustlet::getAesKeyMaterial @06:249)
 *     [3] +0x18 getRsaKeyMaterial(kmBlob, rsaOut) -> bool (ede0;
 *               caller: CAndroidDecryptTrustlet::getRsaKeyMaterial @06:288)
 *     [4] +0x20 deriveWrappingKey(outQba, seedQba, keyLen=0x10, flags) -> QByteArray*
 *               (vcall tại dfb0:3302/3320/3409/3427 — uVar flags: 1, 3, 0x13,
 *               7/0x17, 0xf/0x1f)
 *     [5] +0x28 getRootOfTrustInfo(outRotInfo) -> TrustonicRootOfTrustInfo*
 *               (vcall tại dfb0:3332 — khớp KinibiTee::getMaterialInfoViaSub d520)
 *
 * CAndroidDecryptTrustonicGatekeeper (INFERRED base/implementation cho
 * CAndroidDecryptKinibiTrustonicGatekeeper — KinibiTee.cpp:153):
 *   vft slots gọi trên `this`:
 *     [2] +0x10 unwrapPasswordHandle(handle58B, outFlag, outHmacKey, outSalt17,
 *               outExtra8) -> bool (eaa0; caller: CAndroidDecryptTrustlet::
 *               getGatekeeperHmacKey @06:165)
 *     [3] +0x18 deriveGatekeeperKey(outQba, contextQba, keyLen=0x20) -> QByteArray*
 *               (vcall tại eaa0:3778)
 * ============================================================================ */

struct QByteArrayVector {
    QByteArray *first;                           /* +0x00 */
    QByteArray *last;                            /* +0x08 */
    QByteArray *end;                             /* +0x10 */
};

struct TrustonicRootOfTrustInfo {
    int           kind;                          /* +0x00 (local_80[0]) */
    uint32_t      pad04;                         /* +0x04 */
    MsvcStdString rot;                           /* +0x08 (local_78..local_60) */
    uint8_t       flag;                          /* +0x28 */
    uint8_t       pad29[7];
};

/* RSA component descriptor (24 B — local_178/1a8/190/88/70/58/40/28 trong ede0):
 * +0x00 uint32 len, +0x04 pad, +0x08 const void* data, +0x10 uint32 capLen, +0x14 0. */
struct TrustonicRsaComponent {
    uint32_t    size;                            /* +0x00 (**ppuVar9 = iVar2) */
    uint32_t    pad04;                           /* +0x04 */
    const void *data;                            /* +0x08 (*(puVar3 + 2) = ptr) */
    uint32_t    copiedSize;                      /* +0x10 (puVar3[4] = *puVar3) */
    uint32_t    zero14;                          /* +0x14 (puVar3[5] = 0) */
};

class CAndroidDecryptTrustonicKeymaster {
public:
    virtual ~CAndroidDecryptTrustonicKeymaster();                    /* [0] +0x00 */
    virtual void *getUuid(void *out);                                /* [1] +0x08 */
    virtual bool getAesKeyMaterial(const TrustonicSpan *kmBlob,
                                   longlong *keyParams,
                                   MsvcStdString *outAesKey);        /* [2] +0x10 (e610) */
    virtual bool getRsaKeyMaterial(const TrustonicSpan *kmBlob,
                                   void *outRsaKey);                 /* [3] +0x18 (ede0) */
    virtual QByteArray *deriveWrappingKey(QByteArray *out,
                                          const QByteArray *seed,
                                          int keyLen,
                                          uint32_t flags);           /* [4] +0x20 */
    virtual TrustonicRootOfTrustInfo *getRootOfTrustInfo(
        TrustonicRootOfTrustInfo *out);                              /* [5] +0x28 */

    MsvcStdString *decryptKeyBlob(MsvcStdString *out,
                                  const TrustonicSpan *kmBlob,
                                  const TrustonicSpan *appId);       /* dc70 */
    QByteArrayVector *deriveWrappingKeys(QByteArrayVector *out);     /* dfb0 */
    static MsvcStdString *deriveAppBoundKey(MsvcStdString *out,
                                            const QByteArray *baseKey,
                                            const TrustonicSpan *appId,
                                            const TrustonicSpan *appData); /* e510 */
    TrustonicSpan *extractKeyPayload(TrustonicSpan *out,
                                     const TrustonicSpan *plainBlob,
                                     uint32_t expectedAlgorithm);    /* e8b0 */
    MsvcStdString *tryUnwrapKeyBlob(MsvcStdString *out,
                                    const TrustonicSpan *kmBlob,
                                    const TrustonicSpan *appId,
                                    const TrustonicWrapSpec *spec);  /* f370 */
};

class CAndroidDecryptTrustonicGatekeeper {
public:
    virtual ~CAndroidDecryptTrustonicGatekeeper();                   /* [0] +0x00 */
    virtual void *getUuid(void *out);                                /* [1] +0x08 */
    virtual bool unwrapPasswordHandle(const void *handle58,
                                      uint32_t *outHasExtra,
                                      MsvcStdString *outHmacKey,
                                      MsvcStdString *outHandlePrefix17,
                                      MsvcStdString *outHandleExtra8);/* [2] +0x10 (eaa0) */
    virtual QByteArray *deriveGatekeeperKey(QByteArray *out,
                                            const QByteArray *context,
                                            int keyLen);             /* [3] +0x18 */
};

/* Forward decl cho decryptKeyBlob → tryUnwrapKeyBlob → tidyQByteArrayVector */
void tidyQByteArrayVector(QByteArrayVector *vec);

/* ============================================================================
 * 1–4. MSVC std::vector<QByteArray> instantiation helpers (d900..dc00)
 * ============================================================================ */

/* [VA: 0x14048d900 | MOBILeditForensic.exe.c:759652 | FUN_14048d900]
 * Reconstructed: qunlocking::destroyQByteArrayRange
 *   (INFERRED: std::_Destroy_range<std::allocator<QByteArray>>)
 * Original unit: AndroidDecryptTrustonicTrustlets.cpp (contiguous đầu slice
 *   std::vector<QByteArray> dùng bởi FUN_14048dfb0/f370, STYLE_GUIDE §4.2-4.3).
 * Ghidra: src/04:2917-2925. Lặp `first != last`, gọi `QByteArray::~QByteArray`
 *   trên từng phần tử 8 byte (`param_1 + 8` trong Ghidra = `+ 1` QByteArray).
 */
void destroyQByteArrayRange(QByteArray *first, QByteArray *last)
{
    for (; first != last; ++first) {
        first->~QByteArray();
    }
}

/* [VA: 0x14048dc00 | MOBILeditForensic.exe.c:759797 | FUN_14048dc00]
 * Reconstructed: qunlocking::throwQByteArrayVectorLengthError
 *   (INFERRED: std::vector<QByteArray>::_Xlength)
 * Original unit: AndroidDecryptTrustonicTrustlets.cpp (caller duy nhất:
 *   FUN_14048d940 @2948).
 * Ghidra: src/04:3059-3065. Noreturn — ném `std::_Xlength_error("vector too long")`.
 */
// WARNING: Subroutine does not return
void throwQByteArrayVectorLengthError()
{
    std::_Xlength_error("vector too long");
}

/* [VA: 0x14048d940 | MOBILeditForensic.exe.c:759663 | FUN_14048d940]
 * Reconstructed: qunlocking::emplaceReallocateQByteArray
 *   (INFERRED: std::vector<QByteArray>::_Emplace_reallocate<const QByteArray&>)
 * Original unit: AndroidDecryptTrustonicTrustlets.cpp (4 call-site duy nhất
 *   trong toàn binary đều từ FUN_14048dfb0 @3305/3323/3413/3430).
 * Ghidra: src/04:2927-3026. Tăng gấp 1.5x capacity (max 0x1fffffffffffffff
 *   phần tử 8 B; tràn → FUN_14048dc00 / FUN_1400eab20), cấp phát aligned
 *   (>= 0x1000 kèm header 0x27/&~0x1f), copy-construct phần tử mới tại `where`
 *   rồi copy-construct prefix `[first, where)` và suffix `[where, last)`,
 *   hủy + giải phóng mảng cũ, cập nhật `{first, last, end}`, trả con trỏ phần tử mới.
 */
QByteArray *emplaceReallocateQByteArray(QByteArrayVector *vec,
                                        QByteArray *where,
                                        const QByteArray *val)
{
    constexpr uint64_t kMaxCount = 0x1FFFFFFFFFFFFFFFULL;
    QByteArray *oldFirst = vec->first;
    uint64_t oldSize = static_cast<uint64_t>(vec->last - oldFirst);
    if (oldSize == kMaxCount) {
        throwQByteArrayVectorLengthError();          /* FUN_14048dc00 — noreturn */
    }

    uint64_t newSize = oldSize + 1;
    uint64_t oldCap = static_cast<uint64_t>(vec->end - oldFirst);
    uint64_t grownCap = (oldCap > kMaxCount - (oldCap >> 1))
                            ? (FUN_1400eab20(), 0ULL) /* ext: MSVC length guard */
                            : (oldCap + (oldCap >> 1));
    uint64_t newCap = (newSize > grownCap) ? newSize : grownCap;
    if (newCap > kMaxCount) {
        // WARNING: Subroutine does not return
        FUN_1400eab20();
    }

    uint64_t byteCap = newCap * sizeof(QByteArray);
    QByteArray *newBuf = nullptr;
    if (byteCap != 0) {
        if (byteCap < 0x1000) {
            newBuf = static_cast<QByteArray *>(FUN_140e361a4(byteCap));
        } else {
            if (byteCap + 0x27 <= byteCap) {
                // WARNING: Subroutine does not return
                FUN_1400eab20();
            }
            uintptr_t raw = reinterpret_cast<uintptr_t>(
                FUN_140e361a4(byteCap + 0x27));
            if (raw == 0) {
                // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
            }
            uintptr_t aligned = (raw + 0x27U) & ~static_cast<uintptr_t>(0x1FU);
            *reinterpret_cast<uintptr_t *>(aligned - 8) = raw;
            newBuf = reinterpret_cast<QByteArray *>(aligned);
        }
    }

    uint64_t insertIdx = static_cast<uint64_t>(where - oldFirst);
    QByteArray *inserted = newBuf + insertIdx;
    new (inserted) QByteArray(*val);                 /* Ghidra 2981 */

    QByteArray *dst = newBuf;
    QByteArray *oldLast = vec->last;
    if (where == oldLast) {
        for (QByteArray *p = oldFirst; p != oldLast; ++p, ++dst) {
            new (dst) QByteArray(*p);
        }
    } else {
        for (QByteArray *p = oldFirst; p != where; ++p, ++dst) {
            new (dst) QByteArray(*p);
        }
        QByteArray *afterInsert = inserted + 1;
        for (QByteArray *p = where; p != oldLast; ++p, ++afterInsert) {
            new (afterInsert) QByteArray(*p);
        }
    }

    if (oldFirst != nullptr) {
        destroyQByteArrayRange(oldFirst, vec->last);
        freeAlignedVectorBuffer(
            oldFirst,
            static_cast<uint64_t>(
                reinterpret_cast<char *>(vec->end) -
                reinterpret_cast<char *>(oldFirst)));
    }

    vec->first = newBuf;
    vec->last  = newBuf + newSize;
    vec->end   = newBuf + newCap;
    return inserted;
}

/* [VA: 0x14048db70 | MOBILeditForensic.exe.c:759765 | FUN_14048db70]
 * Reconstructed: qunlocking::tidyQByteArrayVector
 *   (INFERRED: std::vector<QByteArray>::_Tidy / destructor)
 * Original unit: AndroidDecryptTrustonicTrustlets.cpp (cùng nhóm instantiation
 *   `std::vector<QByteArray>` với d900/d940/dc00).
 * Ghidra: src/04:3028-3057. Nếu `first != nullptr`: hủy `[first, last)`,
 *   giải phóng buffer (aligned > 0xFFF kiểm tra header tại `ptr - 8`),
 *   reset `{first, last, end} = {0, 0, 0}`.
 */
void tidyQByteArrayVector(QByteArrayVector *vec)
{
    if (vec->first != nullptr) {
        destroyQByteArrayRange(vec->first, vec->last);
        freeAlignedVectorBuffer(
            vec->first,
            static_cast<uint64_t>(
                reinterpret_cast<char *>(vec->end) -
                reinterpret_cast<char *>(vec->first)));
        vec->first = nullptr;
        vec->last  = nullptr;
        vec->end   = nullptr;
    }
}

/* ============================================================================
 * 5–12. Trustonic Keymaster & Gatekeeper trustlet methods (dc70..f370)
 * ============================================================================ */

/* [VA: 0x14048dc70 | MOBILeditForensic.exe.c:759849 | FUN_14048dc70]
 * Reconstructed: qunlocking::CAndroidDecryptTrustonicKeymaster::decryptKeyBlob
 *   (INFERRED tên — giải mã `keymaster_key_blob` qua 3 phiên bản wrapping:
 *   legacy/KemasterM `DAT_141cf61c0`, Trustonic v1 `DAT_141cf61d0`, v2 `DAT_141cf61e0`).
 * Original unit: AndroidDecryptTrustonicTrustlets.cpp (literal QMessageLogger
 *   lines 0x72 = 114, 0x7f = 127).
 * Ghidra: src/04:3109-3238. Thử `tryUnwrapKeyBlob(..., &DAT_141cf61c0)` trước;
 *   nếu kết quả rỗng (`size == 0`): kiểm tra `kmBlob->size >= 4` (nhỏ hơn →
 *   qWarning `"KemasterM keymaster_key_blob too small"` + trả chuỗi rỗng),
 *   đọc wrapping version `byte[1]` tại `kmBlob->data + 1`:
 *   - `1` → `tryUnwrapKeyBlob(..., &DAT_141cf61d0)`
 *   - `2` → `tryUnwrapKeyBlob(..., &DAT_141cf61e0)`
 *   - khác → qWarning `"Unhandled Trustonic keymaster keymaster_key_blob wrapping version "`
 *     + `(ulonglong)version`.
 */
MsvcStdString *CAndroidDecryptTrustonicKeymaster::decryptKeyBlob(
    MsvcStdString *out,
    const TrustonicSpan *kmBlob,
    const TrustonicSpan *appId)
{
    MsvcStdString plain;
    tryUnwrapKeyBlob(&plain, kmBlob, appId, &DAT_141cf61c0); /* Ghidra 3128 */

    if (plain.size == 0) {
        if (kmBlob->size < 4) {
            /* QMessageLogger — AndroidDecryptTrustonicTrustlets.cpp:114 (0x72), QtMsgType 2 */
            qWarning() << "KemasterM keymaster_key_blob too small";
            msvcClear(out);
            freeMsvcStringHeap(plain.u.heap_ptr, plain.capacity);
            return out;
        }

        uint8_t wrapVer = static_cast<const uint8_t *>(kmBlob->data)[1]; /* Ghidra 3157 */
        if (wrapVer == 1) {
            MsvcStdString tmp;
            tryUnwrapKeyBlob(&tmp, kmBlob, appId, &DAT_141cf61d0); /* Ghidra 3159 */
            freeMsvcStringHeap(plain.u.heap_ptr, plain.capacity);
            plain = tmp;
        } else if (wrapVer == 2) {
            MsvcStdString tmp;
            tryUnwrapKeyBlob(&tmp, kmBlob, appId, &DAT_141cf61e0); /* Ghidra 3201 */
            freeMsvcStringHeap(plain.u.heap_ptr, plain.capacity);
            plain = tmp;
        } else {
            /* QMessageLogger — AndroidDecryptTrustonicTrustlets.cpp:127 (0x7f), QtMsgType 2 */
            qWarning()
                << "Unhandled Trustonic keymaster keymaster_key_blob wrapping version "
                << static_cast<uint64_t>(wrapVer);
        }
    }

    *out = plain;                                    /* move 4 words → sret */
    return out;
}

/* [VA: 0x14048dfb0 | MOBILeditForensic.exe.c:759981 | FUN_14048dfb0]
 * Reconstructed: qunlocking::CAndroidDecryptTrustonicKeymaster::deriveWrappingKeys
 *   (INFERRED tên — sinh danh sách 2 hoặc 4 candidate wrapping key 16 B qua
 *   vft[4] `+0x20` và Root-of-Trust từ vft[5] `+0x28`).
 * Original unit: AndroidDecryptTrustonicTrustlets.cpp (gọi bởi FUN_14048f370 @4152;
 *   literal `"Trustonic Keymaster wrapping key"` @3290).
 * Ghidra: src/04:3240-3452.
 *   1. Lazy-init 2 thread-safe static:
 *      - `DAT_143666010` = `QByteArray(0x20, '\x0c')` (32 byte `0x0C`)
 *      - `DAT_143666020` = `QByteArray("Trustonic Keymaster wrapping key") + '\0'`
 *        (lưu ý Ghidra quirk: khi nhánh init thứ hai chạy lần đầu, biến register
 *        `uVar14` đổi từ `1` sang `0x11` cho các lần gọi vft[4] trong lượt đầu đó).
 *   2. Candidate [0]: `this->vft[+0x20](DAT_143666010, 0x10, flags=1)` → push_back.
 *   3. Candidate [1]: `SHA256(DAT_143666020 + DAT_143666010)` (QCryptographicHash::hash,
 *      algo UNKNOWN — INFERRED Sha256) → `this->vft[+0x20](digest, 0x10, flags|2)`
 *      → push_back.
 *   4. Gọi `this->vft[+0x28](&rotInfo)`. Nếu `rotInfo.kind == 0` (có ROT):
 *      dựng chuỗi `rotWithOne = rotInfo.rot + '\x01'`, băm `rotHash = hash(rotWithOne)`:
 *      - Candidate [2]: `this->vft[+0x20](rotHash, 0x10, flags|6)` → push_back.
 *      - Candidate [3]: `hash(DAT_143666020 + rotHash)` →
 *        `this->vft[+0x20](digest, 0x10, flags|0xe)` → push_back.
 */
QByteArrayVector *CAndroidDecryptTrustonicKeymaster::deriveWrappingKeys(
    QByteArrayVector *out)
{
    out->first = nullptr;
    out->last  = nullptr;
    out->end   = nullptr;

    uint32_t baseFlags = 1;

    /* Ghidra 3282-3300: MSVC thread-safe static init cho DAT_143666010 & DAT_143666020.
     * C++ tương đương: `static const QByteArray kDefaultSeed(0x20, '\x0c');`
     * và `static const QByteArray kWrapLabel = QByteArray("Trustonic Keymaster wrapping key") + '\0';` */
    if (DAT_143666018 == 0) {
        FUN_140e3681c(&DAT_143666018);
        if (DAT_143666018 == -1) {
            DAT_143666010 = QByteArray(0x20, '\f');
            atexit(FUN_1418c51e0);
            _Init_thread_footer(&DAT_143666018);
        }
    }
    if (DAT_143666028 == 0) {
        FUN_140e3681c(&DAT_143666028);
        if (DAT_143666028 == -1) {
            QByteArray label("Trustonic Keymaster wrapping key", -1);
            QByteArray labelWithNul(label);
            labelWithNul.append('\0');
            DAT_143666020 = labelWithNul;
            baseFlags = 0x11;                        /* Ghidra 3294-3295 register artifact */
            atexit(FUN_1418c51f0);
            _Init_thread_footer(&DAT_143666028);
        }
    }

    auto pushBack = [](QByteArrayVector *vec, const QByteArray &item) {
        if (vec->last == vec->end) {
            emplaceReallocateQByteArray(vec, vec->last, &item);
        } else {
            new (vec->last) QByteArray(item);
            ++vec->last;
        }
    };

    /* Candidate 0: derive trực tiếp từ 32B '\x0c' seed (flags = 1 / 0x11). */
    {
        QByteArray key0;
        deriveWrappingKey(&key0, &DAT_143666010, 0x10, baseFlags); /* vft[+0x20] @3302 */
        pushBack(out, key0);
    }

    /* Candidate 1: hash("Trustonic Keymaster wrapping key\0" || seed_0c) (flags |= 2). */
    {
        QByteArray labeledSeed(DAT_143666020);
        labeledSeed.append(DAT_143666010);
        QByteArray digest = QCryptographicHash::hash(labeledSeed, 0 /* UNKNOWN algo */);
        QByteArray key1;
        deriveWrappingKey(&key1, &digest, 0x10, baseFlags | 2U);   /* vft[+0x20] @3320 */
        pushBack(out, key1);
    }

    /* Ghidra 3332: lấy Root-of-Trust qua vft[+0x28]. Nếu kind == 0 → thêm 2 key ROT. */
    TrustonicRootOfTrustInfo rotInfo;
    msvcClear(&rotInfo.rot);
    getRootOfTrustInfo(&rotInfo);                    /* vft[+0x28] @3332 */

    if (rotInfo.kind == 0) {
        if (rotInfo.rot.size == 0x7FFFFFFFFFFFFFFFULL) {
            // WARNING: Subroutine does not return
            FUN_1400e7ad0();                         /* ext: MSVC string max_size guard */
        }

        /* Ghidra 3342-3395: dựng std::string = rotInfo.rot + '\x01', chuyển qua
         * QByteArray::fromStdString rồi QCryptographicHash::hash. */
        const char *rotPtr = ssoData(&rotInfo.rot);
        MsvcStdString rotPlusOne;
        msvcClear(&rotPlusOne);
        FUN_1400ff800(&rotPlusOne, rotPtr, static_cast<size_t>(rotInfo.rot.size));
        QByteArray rotBytes(ssoData(&rotPlusOne),
                            static_cast<int>(rotInfo.rot.size));
        rotBytes.append('\x01');                     /* Ghidra 3390: byte +local_68 = 1 */
        freeMsvcStringHeap(rotPlusOne.u.heap_ptr, rotPlusOne.capacity);

        QByteArray rotHash = QCryptographicHash::hash(rotBytes, 0 /* UNKNOWN algo */);

        /* Candidate 2: derive từ rotHash (flags |= 6). */
        {
            QByteArray key2;
            deriveWrappingKey(&key2, &rotHash, 0x10, baseFlags | 6U); /* vft[+0x20] @3409 */
            pushBack(out, key2);
        }

        /* Candidate 3: derive từ hash(label || rotHash) (flags |= 0xe). */
        {
            QByteArray labeledRot(DAT_143666020);
            labeledRot.append(rotHash);
            QByteArray digest = QCryptographicHash::hash(labeledRot, 0 /* UNKNOWN algo */);
            QByteArray key3;
            deriveWrappingKey(&key3, &digest, 0x10, baseFlags | 0xEU); /* vft[+0x20] @3427 */
            pushBack(out, key3);
        }
    }

    freeMsvcStringHeap(rotInfo.rot.u.heap_ptr, rotInfo.rot.capacity);
    return out;
}

/* [VA: 0x14048e510 | MOBILeditForensic.exe.c:760196 | FUN_14048e510]
 * Reconstructed: qunlocking::CAndroidDecryptTrustonicKeymaster::deriveAppBoundKey
 *   (INFERRED tên — băm `baseKey || BE32(appId.size) || appId || BE32(appData.size) || appData`,
 *   cắt `.left(...)` và trả về `std::string`; cùng công thức được inline ở
 *   FUN_14048f370 @4188-4203 với `appData = empty`).
 * Original unit: AndroidDecryptTrustonicTrustlets.cpp (nằm giữa dfb0 và e610
 *   trong slice Trustonic Keymaster, STYLE_GUIDE §4.2).
 * Ghidra: src/04:3454-3488. `param_1` = this (unused), `param_2` = sret
 *   `MsvcStdString*`, `param_3` = `const QByteArray* baseKey`, `param_4` =
 *   `appId` span `{data, size}`, `param_5` = `appData` span `{data, size}`.
 *   UNKNOWN: độ dài truyền vào `QByteArray::left` (Ghidra hiển thị `(int)local_20`
 *   do trùng sret register RDX/R8 — INFERRED `16` hoặc `baseKey->size()`, vì
 *   wrapping key AES trong Trustonic dài 16 byte).
 */
MsvcStdString *CAndroidDecryptTrustonicKeymaster::deriveAppBoundKey(
    MsvcStdString *out,
    const QByteArray *baseKey,
    const TrustonicSpan *appId,
    const TrustonicSpan *appData)
{
    uint32_t appIdLenBe   = bswap32(static_cast<uint32_t>(appId->size));
    uint32_t appDataLenBe = bswap32(static_cast<uint32_t>(appData->size));

    QByteArray buf(*baseKey);
    buf.append(reinterpret_cast<const char *>(&appIdLenBe), 4);
    buf.append(static_cast<const char *>(appId->data),
               static_cast<int>(appId->size));
    buf.append(reinterpret_cast<const char *>(&appDataLenBe), 4);
    buf.append(static_cast<const char *>(appData->data),
               static_cast<int>(appData->size));

    QByteArray digest = QCryptographicHash::hash(buf, 0 /* UNKNOWN algo */);
    QByteArray truncated = digest.left(baseKey->size() /* UNKNOWN: Ghidra sret noise */);
    *out = truncated.toStdString();
    return out;
}

/* [VA: 0x14048e610 | MOBILeditForensic.exe.c:760233 | FUN_14048e610]
 * Reconstructed: qunlocking::CAndroidDecryptTrustonicKeymaster::getAesKeyMaterial
 *   (vft slot [2] `+0x10` của TrustletKeymasterProvider — gọi bởi
 *   `CAndroidDecryptTrustlet::getAesKeyMaterial` @06:249).
 * Original unit: AndroidDecryptTrustonicTrustlets.cpp (literal QMessageLogger
 *   lines 0x23 = 35, 0x2b = 43).
 * Ghidra: src/04:3490-3610.
 *   1. Trích `KM_TAG_APPLICATION_ID` (`0x90000259`) từ `keyParams` qua `FUN_14047ed10`.
 *   2. Gọi `decryptKeyBlob(&plain, kmBlob, &appIdSpan)`. Rỗng → qWarning line 35 + false.
 *   3. Gọi `extractKeyPayload(&keyData, &plainSpan, 0x20)` (`0x20 = 32 = KM_ALGORITHM_AES`).
 *   4. Payload AES có dạng `{uint32 keyBits, uint8 keyBytes[keyBits / 8]}`:
 *      kiểm tra `keyData.size > 3`, `(keyData.size - 4) * 8 == keyBits` và `keyBits != 0`;
 *      copy `keyBits >> 3` byte vào `outAesKey` (`FUN_1400ff800` + `FUN_14030e920`),
 *      trả `true`. Sai định dạng → qWarning line 43 + false.
 */
bool CAndroidDecryptTrustonicKeymaster::getAesKeyMaterial(
    const TrustonicSpan *kmBlob,
    longlong *keyParams,
    MsvcStdString *outAesKey)
{
    MsvcStdString appIdStr;
    msvcClear(&appIdStr);
    FUN_14047ed10(keyParams, &appIdStr, 0x90000259U, &PTR_143021428); /* Ghidra 3518 */

    TrustonicSpan appIdSpan;
    appIdSpan.data = ssoData(&appIdStr);
    appIdSpan.size = appIdStr.size;

    MsvcStdString plain;
    decryptKeyBlob(&plain, kmBlob, &appIdSpan);      /* FUN_14048dc70 @3524 */
    freeMsvcStringHeap(appIdStr.u.heap_ptr, appIdStr.capacity);

    if (plain.size == 0) {
        /* QMessageLogger — AndroidDecryptTrustonicTrustlets.cpp:35 (0x23), QtMsgType 2 */
        qWarning() << "Trustonic keymaster failed decrypting keymaster_key_blob";
        freeMsvcStringHeap(plain.u.heap_ptr, plain.capacity);
        return false;
    }

    TrustonicSpan plainSpan = { ssoData(&plain), plain.size };
    TrustonicSpan keyData   = { nullptr, 0 };
    extractKeyPayload(&keyData, &plainSpan, 0x20U);  /* FUN_14048e8b0 @3553: KM_ALGORITHM_AES=32 */

    if (keyData.size > 3) {
        const uint32_t *hdr = static_cast<const uint32_t *>(keyData.data);
        uint32_t keyBits = hdr[0];
        uint64_t remBytes = keyData.size - 4;
        if (remBytes * 8 == static_cast<uint64_t>(keyBits) && keyBits != 0) {
            if (remBytes < static_cast<uint64_t>(keyBits >> 3)) {
                // WARNING: Subroutine does not return
                FUN_1404571c0();
            }
            MsvcStdString keyStr;
            msvcClear(&keyStr);
            FUN_1400ff800(&keyStr, hdr + 1, static_cast<size_t>(keyBits >> 3));
            FUN_14030e920(outAesKey, &keyStr);
            freeMsvcStringHeap(keyStr.u.heap_ptr, keyStr.capacity);
            freeMsvcStringHeap(plain.u.heap_ptr, plain.capacity);
            return true;
        }
    }

    /* QMessageLogger — AndroidDecryptTrustonicTrustlets.cpp:43 (0x2b), QtMsgType 2 */
    qWarning() << "Trustonic keymaster failed extracting AES key from keymaster_key_blob";
    freeMsvcStringHeap(plain.u.heap_ptr, plain.capacity);
    return false;
}

/* [VA: 0x14048e8b0 | MOBILeditForensic.exe.c:760356 | FUN_14048e8b0]
 * Reconstructed: qunlocking::CAndroidDecryptTrustonicKeymaster::extractKeyPayload
 *   (INFERRED tên — parse cấu trúc plaintext bên trong Trustonic keymaster blob:
 *   `{uint32 paramsSize, uint8 params[paramsSize], uint32 kmAlgorithm, uint8 keyData[...]}`).
 * Original unit: AndroidDecryptTrustonicTrustlets.cpp (literal QMessageLogger
 *   lines 0xb1 = 177, 0xb7 = 183, 0xbd = 189, 0xc4 = 196).
 * Ghidra: src/04:3612-3692. Kiểm tra tuần tự:
 *   - `plainBlob->size < 4` → line 177 `"Trustonic keymaster key blob too small"`
 *   - `plainBlob->size - 4 < paramsSize` → line 183 `"Trustonic keymaster key blob key params too large"`
 *   - `remAfterParams < 8` → line 189 `"Trustonic keymaster key blob key data too small"`
 *   - `blobAlgo != expectedAlgorithm` → line 196 `"Trustonic keymaster key blob km algorithm mismatch, expected "`
 *     + `expectedAlgorithm` + `" but blob has "` + `blobAlgo`
 *   - Hợp lệ → trả `{ptr sau kmAlgorithm, remAfterParams - 4}`.
 */
TrustonicSpan *CAndroidDecryptTrustonicKeymaster::extractKeyPayload(
    TrustonicSpan *out,
    const TrustonicSpan *plainBlob,
    uint32_t expectedAlgorithm)
{
    if (plainBlob->size < 4) {
        /* QMessageLogger — AndroidDecryptTrustonicTrustlets.cpp:177 (0xb1), QtMsgType 2 */
        qWarning() << "Trustonic keymaster key blob too small";
    } else {
        uint64_t afterLen = plainBlob->size - 4;
        const uint8_t *base = static_cast<const uint8_t *>(plainBlob->data);
        uint64_t paramsSize = *reinterpret_cast<const uint32_t *>(base);

        if (afterLen < paramsSize) {
            /* QMessageLogger — AndroidDecryptTrustonicTrustlets.cpp:183 (0xb7), QtMsgType 2 */
            qWarning() << "Trustonic keymaster key blob key params too large";
        } else {
            uint64_t keySectionSize = afterLen - paramsSize;
            const uint32_t *algoPtr =
                reinterpret_cast<const uint32_t *>(base + 4 + paramsSize);

            if (keySectionSize < 8) {
                /* QMessageLogger — AndroidDecryptTrustonicTrustlets.cpp:189 (0xbd), QtMsgType 2 */
                qWarning() << "Trustonic keymaster key blob key data too small";
            } else {
                uint32_t blobAlgo = algoPtr[0];
                if (blobAlgo == expectedAlgorithm) {
                    out->data = algoPtr + 1;
                    out->size = keySectionSize - 4;
                    return out;
                }
                /* QMessageLogger — AndroidDecryptTrustonicTrustlets.cpp:196 (0xc4), QtMsgType 2 */
                qWarning()
                    << "Trustonic keymaster key blob km algorithm mismatch, expected "
                    << expectedAlgorithm << " but blob has " << blobAlgo;
            }
        }
    }

    out->data = nullptr;
    out->size = 0;
    return out;
}

/* [VA: 0x14048eaa0 | MOBILeditForensic.exe.c:760439 | FUN_14048eaa0]
 * Reconstructed: qunlocking::CAndroidDecryptTrustonicGatekeeper::unwrapPasswordHandle
 *   (vft slot [2] `+0x10` của Gatekeeper provider — gọi bởi
 *   `CAndroidDecryptTrustlet::getGatekeeperHmacKey` @06:165 với 58-byte
 *   `password_handle_t` và `params->field10/+0x30/+0x50`).
 * Original unit: AndroidDecryptTrustonicTrustlets.cpp (literal QMessageLogger
 *   line 0xef = 239).
 * Ghidra: src/04:3694-3811.
 *   1. Tách header `password_handle_t`:
 *      - `outHandlePrefix17` (`param_5`): 0x11 (17) byte đầu `handle[0x00..0x11)`
 *        (version + user_id + flags).
 *      - Nếu `*(uint64_t*)(handle + 0x11) != 0` (salt / handle tail khác 0):
 *        copy 8 byte `handle[0x11..0x19)` vào `outHandleExtra8` (`param_6`) và
 *        ghi `*outHasExtra = 1`; ngược lại `*outHasExtra = 0`.
 *   2. Lazy-init thread-safe static `DAT_143666030`:
 *      `"gatekeeper" + QByteArray::fromHex("0076023B040603080509000303020202090909090305")`.
 *   3. Gọi `this->vft[+0x18](&gkKey, &DAT_143666030, 0x20)` để dẫn xuất 32-byte
 *      Gatekeeper HMAC key, gán sang `outHmacKey` (`param_4`).
 *   4. Nếu `outHmacKey->size == 0` → qWarning line 239 `"Trustonic gatekeeper failed to derive key"`
 *      + trả `false`; ngược lại trả `true`.
 */
bool CAndroidDecryptTrustonicGatekeeper::unwrapPasswordHandle(
    const void *handle58,
    uint32_t *outHasExtra,
    MsvcStdString *outHmacKey,
    MsvcStdString *outHandlePrefix17,
    MsvcStdString *outHandleExtra8)
{
    const uint8_t *handleBytes = static_cast<const uint8_t *>(handle58);
    uint32_t hasExtra = 0;

    /* Ghidra 3718-3736: cấp phát chuỗi 0x11 byte rỗng rồi memcpy 17 byte đầu handle. */
    {
        MsvcStdString tmp17;
        msvcClear(&tmp17);
        tmp17.u.heap_ptr = static_cast<char *>(FUN_140e361a4(0x20));
        tmp17.size = 0x11;
        tmp17.capacity = 0x1F;
        memset(tmp17.u.heap_ptr, 0, 0x12);
        FUN_14030e920(outHandlePrefix17, &tmp17);
        freeMsvcStringHeap(tmp17.u.heap_ptr, tmp17.capacity);
        memcpy(ssoMutableData(outHandlePrefix17), handleBytes,
               static_cast<size_t>(outHandlePrefix17->size));
    }

    /* Ghidra 3737-3760: kiểm tra u64 tại offset +0x11; nếu != 0 thì xuất 8 byte. */
    if (*reinterpret_cast<const uint64_t *>(handleBytes + 0x11) != 0) {
        MsvcStdString tmp8;
        msvcClear(&tmp8);
        tmp8.size = 8;
        tmp8.capacity = 0xF;
        FUN_14030e920(outHandleExtra8, &tmp8);
        freeMsvcStringHeap(tmp8.u.heap_ptr, tmp8.capacity);
        memcpy(ssoMutableData(outHandleExtra8), handleBytes + 0x11,
               static_cast<size_t>(outHandleExtra8->size));
        hasExtra = 1;
    }
    *outHasExtra = hasExtra;

    /* Ghidra 3762-3777: thread-safe static init cho context Gatekeeper. */
    if (DAT_143666038 == 0) {
        FUN_140e3681c(&DAT_143666038);
        if (DAT_143666038 == -1) {
            QByteArray hexAscii("0076023B040603080509000303020202090909090305", -1);
            QByteArray suffix = QByteArray::fromHex(hexAscii);
            QByteArray gkCtx("gatekeeper", -1);
            gkCtx.append(suffix);
            DAT_143666030 = gkCtx;
            atexit(FUN_1418c51d0);
            _Init_thread_footer(&DAT_143666038);
        }
    }

    /* Ghidra 3778-3794: vft[+0x18] derive 32-byte key → outHmacKey. */
    QByteArray derived;
    deriveGatekeeperKey(&derived, &DAT_143666030, 0x20); /* vft[+0x18] @3778 */
    MsvcStdString derivedStr = derived.toStdString();
    FUN_14030e920(outHmacKey, &derivedStr);
    freeMsvcStringHeap(derivedStr.u.heap_ptr, derivedStr.capacity);

    if (outHmacKey->size == 0) {
        /* QMessageLogger — AndroidDecryptTrustonicTrustlets.cpp:239 (0xef), QtMsgType 2 */
        qWarning() << "Trustonic gatekeeper failed to derive key";
        return false;
    }
    return true;
}

/* [VA: 0x14048ede0 | MOBILeditForensic.exe.c:760559 | FUN_14048ede0]
 * Reconstructed: qunlocking::CAndroidDecryptTrustonicKeymaster::getRsaKeyMaterial
 *   (vft slot [3] `+0x18` của TrustletKeymasterProvider — gọi bởi
 *   `CAndroidDecryptTrustlet::getRsaKeyMaterial` @06:288).
 * Original unit: AndroidDecryptTrustonicTrustlets.cpp (literal QMessageLogger
 *   lines 0x38 = 56, 0x48 = 72, 0x53 = 83, 0x5d = 93).
 * Ghidra: src/04:3813-4043.
 *   1. Gọi `decryptKeyBlob(&plain, kmBlob, &emptyAppId)`. Rỗng → qWarning line 56 + false.
 *   2. Gọi `extractKeyPayload(&rsaData, &plainSpan, 1)` (`1 = KM_ALGORITHM_RSA`).
 *   3. Kiểm tra header RSA raw (> 0x27 = 39 B): 2 word u32 đầu tiên phải bằng nhau
 *      và khác 0 (`hdr[0] == hdr[1] && hdr[0] != 0`); sai → qWarning line 72 + false.
 *   4. Đọc 8 độ dài u32 của 8 thành phần CRT RSA (`n, e, d, p, q, dp, dq, qinv`),
 *      tính tổng `totalLen`. Nếu `remaining < totalLen` → qWarning line 83 + false.
 *   5. Gán con trỏ slice cho 8 thành phần. Ghi chú Ghidra (`WARNING: Removing
 *      unreachable block` x19 tại 0x14048f109..0x14048f279): nhánh dựng `RSA*` /
 *      `BIGNUM*` thành công bị Ghidra cắt nhầm thành unreachable (do hằng kiểm tra
 *      kích thước hoặc quy ước trả về của OpenSSL helper), để lại đường báo lỗi
 *      line 93 `"Some RSA private key components in Trustonic keymaster keymaster_key_blob have invalid size"`
 *      và `return 0`. Giữ trung thành luồng Ghidra xuất + đánh dấu UNKNOWN cho
 *      khối unreachable `0x14048f109..0x14048f279`.
 */
bool CAndroidDecryptTrustonicKeymaster::getRsaKeyMaterial(
    const TrustonicSpan *kmBlob,
    void * /*outRsaKey — UNKNOWN: dùng trong unreachable block 0x14048f109..f279*/)
{
    TrustonicSpan emptyAppId = { nullptr, 0 };
    MsvcStdString plain;
    decryptKeyBlob(&plain, kmBlob, &emptyAppId);     /* FUN_14048dc70 @3887 */

    if (plain.size == 0) {
        /* QMessageLogger — AndroidDecryptTrustonicTrustlets.cpp:56 (0x38), QtMsgType 2 */
        qWarning() << "Trustonic keymaster failed decrypting keymaster_key_blob";
        freeMsvcStringHeap(plain.u.heap_ptr, plain.capacity);
        return false;
    }

    TrustonicSpan plainSpan = { ssoData(&plain), plain.size };
    TrustonicSpan rsaSpan   = { nullptr, 0 };
    extractKeyPayload(&rsaSpan, &plainSpan, 1U);     /* FUN_14048e8b0 @3902: KM_ALGORITHM_RSA=1 */

    TrustonicRsaComponent comps[8] = {};             /* n, e, d, p, q, dp, dq, qinv */

    if (rsaSpan.size > 0x27) {
        const uint8_t *cursor = static_cast<const uint8_t *>(rsaSpan.data);
        uint64_t rem = rsaSpan.size;

        if (rem < 8) {
            // WARNING: Subroutine does not return
            FUN_1404571c0();
        }
        uint32_t modLen0 = *reinterpret_cast<const uint32_t *>(cursor);
        uint32_t modLen1 = *reinterpret_cast<const uint32_t *>(cursor + 4);
        cursor += 8;
        rem -= 8;

        if (modLen0 == modLen1 && modLen0 != 0) {
            uint64_t totalCompBytes = 0;
            for (int i = 0; i < 8; ++i) {
                if (rem < 4) {
                    // WARNING: Subroutine does not return
                    FUN_1404571c0();
                }
                uint32_t compLen = *reinterpret_cast<const uint32_t *>(cursor);
                cursor += 4;
                rem -= 4;
                comps[i].size = compLen;
                totalCompBytes = static_cast<uint32_t>(
                    static_cast<uint32_t>(totalCompBytes) + compLen);
            }

            if (rem < totalCompBytes) {
                /* QMessageLogger — AndroidDecryptTrustonicTrustlets.cpp:83 (0x53), QtMsgType 2 */
                qWarning()
                    << "Size mismatch of RSA raw key data in Trustonic keymaster keymaster_key_blob";
            } else {
                for (int i = 0; i < 8; ++i) {
                    uint64_t n = comps[i].size;
                    if (rem < n) {
                        // WARNING: Subroutine does not return
                        FUN_1404571c0();
                    }
                    comps[i].data       = cursor;
                    comps[i].copiedSize = comps[i].size;
                    comps[i].zero14     = 0;
                    cursor += n;
                    rem -= n;
                }

                /* UNKNOWN: Ghidra stripped 19 blocks at 0x14048f109..0x14048f279
                 * ("WARNING: Removing unreachable block") where validated RSA CRT
                 * components populate outRsaKey and return true. Only the failure
                 * diagnostic below survived decompilation. */
                /* QMessageLogger — AndroidDecryptTrustonicTrustlets.cpp:93 (0x5d), QtMsgType 2 */
                qWarning()
                    << "Some RSA private key components in Trustonic keymaster keymaster_key_blob have invalid size";
            }

            freeMsvcStringHeap(plain.u.heap_ptr, plain.capacity);
            return false;
        }
    }

    /* QMessageLogger — AndroidDecryptTrustonicTrustlets.cpp:72 (0x48), QtMsgType 2 */
    qWarning()
        << "Trustonic keymaster failed extracting RSA key metadata from keymaster_key_blob";
    freeMsvcStringHeap(plain.u.heap_ptr, plain.capacity);
    return false;
}

/* [VA: 0x14048f370 | MOBILeditForensic.exe.c:760792 | FUN_14048f370]
 * Reconstructed: qunlocking::CAndroidDecryptTrustonicKeymaster::tryUnwrapKeyBlob
 *   (INFERRED tên — tách `kmBlob` thành `{aad, iv, ciphertext, tag}` theo
 *   `TrustonicWrapSpec` rồi thử giải mã AES-GCM qua `FUN_1403d8820` trên từng
 *   wrapping key từ `deriveWrappingKeys`).
 * Original unit: AndroidDecryptTrustonicTrustlets.cpp (literal QMessageLogger
 *   line 0x8a = 138).
 * Ghidra: src/04:4045-4326.
 *   1. `headerTotal = spec->aadSize + spec->ivSize + spec->tagSize`. Nếu
 *      `kmBlob->size < headerTotal` → qWarning line 138
 *      `"Trustonic keymaster keymaster_key_blob too small"` + trả chuỗi rỗng.
 *   2. Cắt 4 slice từ `kmBlob`:
 *      - `aad` = `[0, spec->aadSize)`
 *      - `iv`  = `[spec->aadSize, spec->aadSize + spec->ivSize)`
 *      - `ct`  = `[spec->aadSize + spec->ivSize, kmBlob->size - spec->tagSize)`
 *      - `tag` = `[kmBlob->size - spec->tagSize, kmBlob->size)`
 *   3. Lấy danh sách candidate keys từ `deriveWrappingKeys(&keys)`. Với mỗi `k`:
 *      - Nếu `spec->deriveWithAppId == 0`: dùng trực tiếp `k.toStdString()`.
 *      - Ngược lại: băm `k || BE32(appId.size) || appId || BE32(0)` rồi `.left(...)`
 *        (cùng cấu trúc `deriveAppBoundKey` với `appData = empty`).
 *      - Gọi `FUN_1403d8820(&plain, 0, &ct, &keySpan, &iv, &tag, &aad)`.
 *        Nếu `plain.size != 0` → dọn vector + trả `plain`.
 *   4. Hết key không giải mã được → dọn vector + trả chuỗi rỗng.
 */
MsvcStdString *CAndroidDecryptTrustonicKeymaster::tryUnwrapKeyBlob(
    MsvcStdString *out,
    const TrustonicSpan *kmBlob,
    const TrustonicSpan *appId,
    const TrustonicWrapSpec *spec)
{
    uint64_t aadLen = spec->aadSize;
    uint64_t ivLen  = spec->ivSize;
    uint64_t tagLen = spec->tagSize;
    uint64_t minTotal = static_cast<uint64_t>(
        spec->aadSize + spec->ivSize + spec->tagSize);

    if (kmBlob->size < minTotal) {
        /* QMessageLogger — AndroidDecryptTrustonicTrustlets.cpp:138 (0x8a), QtMsgType 2 */
        qWarning() << "Trustonic keymaster keymaster_key_blob too small";
        msvcClear(out);
        return out;
    }

    const uint8_t *base = static_cast<const uint8_t *>(kmBlob->data);
    uint64_t blobSize = kmBlob->size;

    if (blobSize < aadLen || (aadLen + ivLen) > blobSize ||
        (blobSize - tagLen) > blobSize) {
        // WARNING: Subroutine does not return
        FUN_1404571c0();
    }

    TrustonicSpan aadSpan = { base, aadLen };
    TrustonicSpan ivSpan  = { base + aadLen, ivLen };
    TrustonicSpan ctSpan  = { base + aadLen + ivLen, blobSize - minTotal };
    TrustonicSpan tagSpan = { base + (blobSize - tagLen), tagLen };

    QByteArrayVector keys = { nullptr, nullptr, nullptr };
    deriveWrappingKeys(&keys);                       /* FUN_14048dfb0 @4152 */

    for (QByteArray *it = keys.first; it != keys.last; ++it) {
        MsvcStdString keyBytes;
        msvcClear(&keyBytes);

        if (spec->deriveWithAppId == 0) {
            keyBytes = it->toStdString();            /* Ghidra 4184 */
        } else {
            uint32_t appIdLenBe = bswap32(static_cast<uint32_t>(appId->size));
            uint32_t zeroLenBe  = 0;
            QByteArray buf(*it);
            buf.append(reinterpret_cast<const char *>(&appIdLenBe), 4);
            buf.append(static_cast<const char *>(appId->data),
                       static_cast<int>(appId->size));
            buf.append(reinterpret_cast<const char *>(&zeroLenBe), 4);
            buf.append(static_cast<const char *>(nullptr), 0);
            QByteArray digest = QCryptographicHash::hash(buf, 0 /* UNKNOWN algo */);
            QByteArray truncated =
                digest.left(it->size() /* UNKNOWN: Ghidra `(int)local_d0` sret noise */);
            keyBytes = truncated.toStdString();
        }

        TrustonicSpan keySpan = { ssoData(&keyBytes), keyBytes.size };
        MsvcStdString plain;
        msvcClear(&plain);
        FUN_1403d8820(&plain, 0, &ctSpan, &keySpan, &ivSpan, &tagSpan, &aadSpan);
        freeMsvcStringHeap(keyBytes.u.heap_ptr, keyBytes.capacity);

        if (plain.size != 0) {
            *out = plain;
            tidyQByteArrayVector(&keys);
            return out;
        }
        freeMsvcStringHeap(plain.u.heap_ptr, plain.capacity);
    }

    tidyQByteArrayVector(&keys);
    msvcClear(out);
    return out;
}

} // namespace qunlocking

/* ============================================================================
 * 13–14. TLS Error Buffer Formatters (cuối VA range 3: 0x14048f950..0x14048f9c0)
 * INFERRED: hàm C/global scope thuộc subsystem filesystem/image tools nằm liền
 * sau AndroidDecryptTrustonicTrustlets.cpp trong binary (gán vào tệp này theo
 * header `04_tee_samsung_teegris_kinibi_mdfpp.c` VA range 3, STYLE_GUIDE §4.2).
 *
 * Cấu trúc khối TLS `0xC08` byte trả về bởi `FUN_1404ed730(0xC08)`:
 *   +0x000 uint32_t errorCode     (bit 24..30 chọn subsystem, bit 0..23 = index)
 *   +0x004 char     primaryDetail[0x401]  (`(char*)(puVar2 + 1)`)
 *   +0x405 char     extraDetail[0x401]    (nối thêm bằng `' '` + `vsnprintf` @f950)
 *   +0x806 char     formattedMsg[0x400]   (output của `FUN_14048f9c0`)
 * ============================================================================ */

/* [VA: 0x14048f950 | MOBILeditForensic.exe.c:761076 | FUN_14048f950]
 * Reconstructed: appendTlsErrorDetail (global helper — INFERRED tên; không có
 *   caller trong các tệp `.c` đã carve).
 * Original unit: AndroidDecryptTrustonicTrustlets.cpp (tail range 3 của file 04;
 *   INFERRED: có thể đến từ TU C lân cận của `auxtools`/`fstools` được linker
 *   xếp ngay sau TrustonicTrustlets).
 * Ghidra: src/04:4328-4356. Lấy khối TLS `0xC08` B qua `FUN_1404ed730(0xc08)`,
 *   đo độ dài chuỗi hiện có tại `+0x405` (Ghidra đếm từ `+0x406` nên `iVar4` =
 *   `strlen(buf + 0x406) + 1`), ghi dấu cách `' '` (`0x20`) tại `+0x404 + iVar4`
 *   rồi `vsnprintf` phần còn lại của buffer `0x400` byte.
 */
void FUN_14048f950(const char *fmt, ...)
{
    char *tls = static_cast<char *>(FUN_1404ed730(0xC08));
    int64_t lenAfterFirst = -1;
    do {
        ++lenAfterFirst;
    } while (tls[lenAfterFirst + 0x406] != '\0');

    int offset = static_cast<int>(lenAfterFirst) + 1;
    if (offset > 0) {
        tls[offset + 0x404] = ' ';                   /* 0x20 */
        va_list args;
        va_start(args, fmt);
        vsnprintf(tls + offset + 0x405,
                  static_cast<size_t>(0x400 - offset),
                  fmt, args);
        va_end(args);
    }
}

/* [VA: 0x14048f9c0 | MOBILeditForensic.exe.c:761107 | FUN_14048f9c0]
 * Reconstructed: formatTlsErrorMessage (global helper — INFERRED tên; không có
 *   caller trong các tệp `.c` đã carve).
 * Original unit: AndroidDecryptTrustonicTrustlets.cpp (tail range 3 của file 04,
 *   liền kề `FUN_14048f950`).
 * Ghidra: src/04:4358-4471. Đọc `errorCode = *(uint32_t*)tls` từ khối TLS `0xC08`:
 *   - `errorCode == 0` → trả `nullptr`.
 *   - Xóa buffer `formattedMsg` (`0x400` B tại `tls + 0x806`).
 *   - Kiểm tra các cờ bit từ bit 24 đến bit 30 để tra bảng thông báo lỗi:
 *       bit 24 (`0x01000000`): `auxtools`  (code < 2)
 *       bit 25 (`0x02000000`): `imgtools`  (code < 0x0e)
 *       bit 26 (`0x04000000`): `mmtools`   (code < 10)
 *       bit 27 (`0x08000000`): `fstools`   (code < 0x16)
 *       bit 28 (`0x10000000`): `hashtools` (code < 0x0d)
 *       bit 29 (`0x20000000`): `auto`      (code < 4)
 *       bit 30 (`0x40000000`): `pool`      (code < 4)
 *       không cờ nào:          `"Unknown Error: %u"` với toàn bộ `errorCode`.
 *   - Nếu chuỗi phụ tại `tls + 0x004` khác rỗng → nối `" (%s)"`.
 *   - Nếu chuỗi phụ tại `tls + 0x405` khác rỗng → nối `" (%s)"`.
 *   - Trả con trỏ `tls + 0x806`.
 */
const char *FUN_14048f9c0(void)
{
    uint32_t *tlsWords = static_cast<uint32_t *>(FUN_1404ed730(0xC08));
    uint32_t err = tlsWords[0];
    if (err == 0) {
        return nullptr;
    }

    char *tlsBytes = reinterpret_cast<char *>(tlsWords);
    char *dst = tlsBytes + 0x806;
    memset(dst, 0, 0x400);

    uint32_t subCode = err & 0x00FFFFFFU;
    const char *fallbackFmt = nullptr;
    uint64_t fmtArg = err;

    if ((err >> 0x18) & 1U) {
        fmtArg = subCode;
        if (subCode < 2U) {
            snprintf(dst, 0x400, DAT_141cf1d40,
                     PTR_s_Insufficient_memory_1434e8b90[subCode]);
        } else {
            fallbackFmt = "auxtools error: %u";
        }
    } else if ((err >> 0x19) & 1U) {
        fmtArg = subCode;
        if (subCode < 0xEU) {
            snprintf(dst, 0x400, DAT_141cf1d40,
                     PTR_s_Missing_image_file_names_1434e8c00[subCode]);
        } else {
            fallbackFmt = "imgtools error: %u";
        }
    } else if ((err >> 0x1A) & 1U) {
        fmtArg = subCode;
        if (subCode < 10U) {
            snprintf(dst, 0x400, DAT_141cf1d40,
                     PTR_s_Cannot_determine_partition_type_1434e8c70[subCode]);
        } else {
            fallbackFmt = "mmtools error: %u";
        }
    } else if ((err >> 0x1B) & 1U) {
        fmtArg = subCode;
        if (subCode < 0x16U) {
            snprintf(dst, 0x400, DAT_141cf1d40,
                     PTR_s_Cannot_determine_file_system_typ_1434e8cc0[subCode]);
        } else {
            fallbackFmt = "fstools error: %u";
        }
    } else if ((err >> 0x1C) & 1U) {
        fmtArg = subCode;
        if (subCode < 0xDU) {
            snprintf(dst, 0x400, DAT_141cf1d40,
                     PTR_s_Cannot_determine_hash_database_t_1434e8d70[subCode]);
        } else {
            fallbackFmt = "hashtools error: %u";
        }
    } else if ((err >> 0x1D) & 1U) {
        fmtArg = subCode;
        if (subCode < 4U) {
            snprintf(dst, 0x400, DAT_141cf1d40,
                     PTR_s_Database_Error_1434e8dd8[subCode]);
        } else {
            fallbackFmt = "auto error: %u";
        }
    } else if ((err >> 0x1E) & 1U) {
        fmtArg = subCode;
        if (subCode < 4U) {
            snprintf(dst, 0x400, DAT_141cf1d40,
                     PTR_s_Cannot_determine_pool_container_t_1434e8df8[subCode]);
        } else {
            fallbackFmt = "pool error: %u";
        }
    } else {
        fallbackFmt = "Unknown Error: %u";
    }

    if (fallbackFmt != nullptr) {
        snprintf(dst, 0x400, fallbackFmt, fmtArg);
    }

    size_t len = strlen(dst);
    const char *detail1 = reinterpret_cast<const char *>(tlsWords + 1);
    if (detail1[0] != '\0') {
        snprintf(dst + len, 0x400 - len, " (%s)", detail1);
        len = strlen(dst);
    }
    const char *detail2 = tlsBytes + 0x405;
    if (detail2[0] != '\0') {
        snprintf(dst + len, 0x400 - len, " (%s)", detail2);
    }

    return dst;
}
