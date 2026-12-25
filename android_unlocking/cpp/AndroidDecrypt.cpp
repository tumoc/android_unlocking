/*
 * AndroidDecrypt.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\AndroidDecrypt.cpp
 * Nguồn tái tạo: ../src/02_ree_tee_orchestrator.c — vùng VA
 *   0x1403e88e0..0x1403f17a0 (123 hàm) + 4 default-method của
 *   AndroidDecryptTee.h (đã represented bởi include\qunlocking\android_decrypt_tee.h
 *   — xem comment từng hàm FUN_1403ef450/ef4b0/ef520/ef580).
 * Subsystem: REE orchestrator — init/detect 1 trong 7 TEE, FBE unlock state
 *   machine (4-tier key installation), ctor 7 lớp con CAndroidDecryptTee.
 * Style: xem STYLE_GUIDE.md.
 *
 * Mã QtMsgType trong các literal QMessageLogger: 2 = qWarning, 3 = qCritical.
 * Bằng chứng layout: ../include/android_unlocking_structs.h §1B/§3/§7 +
 *   cpp/include/qunlocking/AndroidDecrypt.h (subclass vftables — Ghidra symbols).
 * Ghi chú: đơn vị gốc AndroidDecryptTee.h KHÔNG có tệp .cpp riêng trong output
 *   này — các default-method inline của nó (logger "AndroidDecryptTee.h") vẫn
 *   nằm ở đây để mọi block [VA: ...] xuất hiện đúng một lần.
 */

#include "qunlocking/AndroidDecrypt.h"
#include <intrin.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* ---- ext khai báo (hàm ngoài tập carved — Qt5 / MSVC CRT / OpenSSL) ---- */
void  *FUN_140e361a4(size_t size);              /* ext: operator new thunk */
void   FUN_140e3676c(void *block);              /* ext: operator delete thunk */
extern "C" __declspec(dllimport) void _invalid_parameter_noinfo_noreturn(void);/* ext: MSVC noreturn assert */
void   FUN_1400eab20(void);                     /* ext: MSVC _Xlength_error throw */
void   FUN_140313770(void);                     /* ext: MSVC throw (length) — noreturn */
void   FUN_1403d2fd0(MsvcStdString *str, uint64_t reserveSize, char fill);
                                                /* ext: MsvcStdString::reserve/resize */
uint64_t FUN_1405db950(int mode, const char *d1, uint64_t n1, const char *d2,
                       uint64_t n2, char *buf, uint64_t bufSize,
                       const char *d3, byte flag3);
                                                /* ext: nối 3 buffer vào buf (SSO) */
longlong *FUN_140293c50(void *dst, const void *src);
                                                /* ext: copy 32 byte — MSVC vector
                                                 * element (blob 6×MsvcStdString
                                                 * 0xC0 B / MsvcStdString 0x20 B).
                                                 * Return = dst (big-export
                                                 * .c:373421 undefined8*) — decl
                                                 * đổi void → longlong* vì call-site
                                                 * eed70/ef590 gán return */
void   FUN_140295800(MsvcStdString *dst, const char *src, uint64_t len);
                                                /* ext: MsvcStdString::assign(data,len) */
void   FUN_14030de00(void *a, void *b);         /* ext: vector destroy/fill helper — UNKNOWN */
void   FUN_1403a0ce0(void *blob);               /* ext: destroy KeymasterBlob (0x1A0 B) —
                                                 * free 12 MsvcString; dùng cho value
                                                 * map node +0x20 / blob temp (edd80/eb550) */
void   FUN_1404130b0(void *self, void *argsBlock);
                                                /* ext: dispatcher operation (Ops) */
void  *CRYPTO_free(void *ptr, const char *file, int line); /* ext: OpenSSL */
void   FUN_14030e920(MsvcStdString *dst, const MsvcStdString *src);
                                                /* ext: MsvcStdString copy-assign
                                                 * (Ghidra: eb230 — 12× string-assign) */

void   FUN_14030e8b0(longlong *block);
                                                 /* ext: helper destroy/clear — UNKNOWN
                                                  * chi tiết (cùng dải FUN_14030xxxx
                                                  * với FUN_14030de00/FUN_14030e920 —
                                                  * unit khác); Ghidra: FUN_1403ebbb0
                                                  * gọi tại param_1+0x48 (.c:2706) */
bool   FUN_140443c20(longlong *self, undefined8 *pair, longlong *a3, longlong *a4);
                                                 /* ext: dispatch/schedule gate — UNKNOWN
                                                  * chi tiết (FUN_14044xxxx = đơn vị
                                                  * khác); Ghidra: FUN_1403ec1c0/ec270
                                                  * gọi tại self = *(this+0x38) với
                                                  * pair = cặp shared_ptr {+0x28,+0x30}
                                                  * trên stack (local_18/uStack_10) */
void   FUN_140440a10(undefined8 *self, longlong a2, longlong *a3, longlong *a4,
                    longlong *a5, undefined8 a6, longlong a7);
                                                 /* ext: invoke/dispatch — UNKNOWN;
                                                  * Ghidra: FUN_1403ec1c0 (a2 = param_2)
                                                  * / FUN_1403ec270 (a2 = 0 literal) */
void   std__Xlength_error(const char *message);  /* ext: std::_Xlength_error (MSVC STL)
                                                  * — Ghidra: FUN_1403ec1a0
                                                  * "vector too long" (.c:3161) */

/* ext: MSVC CRT TLS-init idiom — Ghidra symbols tại FUN_1403ec310 (.c:3223): */
extern void        *ThreadLocalStoragePointer;    /* CRT: TLS array base */
extern int          _tls_index;                    /* CRT: TLS index */
extern undefined8   DAT_143665f70;                 /* Ghidra data: init guard (0 / -1) */
extern undefined8   DAT_143665dd0;                 /* Ghidra data: guard object + sentinel
                                                    * "empty value" mặc định (trả về
                                                    * FUN_1403ec310 khi không tìm thấy) */
void   FUN_140e3681c(undefined8 *guard);           /* ext: CRT guard init (msvc) */
void   FUN_140413410(undefined4 *p);               /* ext: CRT init (msvc) */
                                                 /* atexit: dùng khai báo <stdlib.h> */
typedef void (*_func_5014)(void);
extern void        LAB_1418c40d0(void);           /* Ghidra label @0x1418c40d0 — CRT
                                                    * destructor (đơn vị khác, ngoài
                                                    * dải 0x1403e88e0..0x1403f17a0);
                                                    * tại exit arg của FUN_1403ec310 */

struct QMapNodeBase;
struct QMapDataBase;
struct QHashData;

/* Ghidra symbol: qunlocking::CAndroidDecryptTee::vftable — vftable compiler-sinh
 * cho virtual base class (android_decrypt_tee.h không editable để khai báo
 * vftable member); cùng pattern extern với PhysicalCracker.cpp. */
extern const void *const CAndroidDecryptTee_vftable;
/* Ghidra symbol: std::_Ref_count_obj2<>::vftable (MSVC CRT control block) —
 * FUN_1403eb670..eb850; cùng symbol với cpassword_cracker.h
 * std__Ref_count_obj2_vftable. */
extern const void *const std__Ref_count_obj2_vftable;

/* Ghidra: static members QMapDataBase / QHashData (opaque struct ở đây) —
 * transcribe theo tên Ghidra (precedent std__Ref_count_obj2_vftable ở trên). */
void   QMapDataBase_freeTree(QMapDataBase *data, QMapNodeBase *node, int nodeSize);
                                                 /* Ghidra: QMapDataBase::freeTree(data,
                                                  * root, 8) — FUN_1403ec090 .c:3090,
                                                  * FUN_1403edd80 .c:4534 */
void   QMapDataBase_freeData(QMapDataBase *data);
                                                 /* Ghidra: QMapDataBase::freeData(data)
                                                  * — FUN_1403ec090 .c:3092,
                                                  * FUN_1403edd80 .c:4538 */
struct QHashData;                               /* Qt5 QHash backing data (opaque) */
typedef void (*_func_void_Node_ptr)(longlong);
void   QHashData_free_helper(QHashData *data, _func_void_Node_ptr nodeDtor);
                                                 /* Ghidra: QHashData::free_helper —
                                                  * FUN_1403ec090 .c:3061,
                                                  * FUN_1403eddf0 .c:4574 */
void   LAB_1403edd00(longlong node);             /* Ghidra label @0x1403edd00 — địa chỉ
                                                  * node-dtor passed to QHashData::
                                                  * free_helper (FUN_1403ec090 .c:3061;
                                                  * Ree .c:9629/9633); 0x10 byte trước
                                                  * entry FUN_1403edd10 (0x1403edd10) —
                                                  * INFERRED: comdat-fold stub / label
                                                  * trong vùng `deallocate` (FID Helper
                                                  * .c:4457-4482). Không có trong 242
                                                  * marker của đơn vị này — extern. */

/* ---- forward declarations (định nghĩa bên dưới — cùng tệp) ---- */
undefined8 *FUN_1403e9f10(undefined8 *dst, undefined8 *src);
                                                /* move Blob6Strings (6 string) */
void   FUN_1403ea910(longlong arg);             /* clear MsvcString tại arg+0x10 */
void   FUN_1403ea9f0(longlong *blob);           /* dtor Blob6Strings (6 string) */
void   FUN_1403ebdd0(MsvcStdVectorBytes *vec, void *newBlock,
                     uint64_t newSize, uint64_t newCap);
undefined8 *FUN_1403e9870(undefined8 *self, undefined8 *pairA, undefined8 *pairB);
                                                /* base ctor CAndroidDecryptTee */
undefined8 *FUN_1403e9280(undefined8 *self, undefined8 *pairA, undefined8 *pairB);
                                                /* ctor CAndroidDecryptCommonTrustletsTee */
undefined4 *FUN_1403e95b0(undefined4 *dst, undefined4 kind,
                          longlong *srcStr, undefined1 flag);
                                                /* SKeymasterParamsBlob builder */
void   *FUN_1403e90e0(void *srcBase, uint64_t n, void *dst);
longlong *FUN_1403e91a0(void *src, uint64_t n, longlong *dst);
void   *FUN_1403e9220(void *srcBegin, void *srcEnd, void *dst);
void   FUN_1403ec1a0(void);                     /* throw helper — noreturn-ish */
void   FUN_1403eb050(longlong strBase);         /* clear MsvcString tại strBase+0x18 */
QMapNodeBase *FUN_1403edc40(QMapDataBase *data, uint32_t *keyPtr,
                            uint32_t *valueSrc, QMapNodeBase *parent, bool hint);
void   FUN_1403edd80(QMapDataBase *data);       /* destroy tree + freeData */
void   FUN_1403edee0(longlong *mapHeader);      /* QMap detach (COW) */
void   FUN_1403eddf0(longlong node);            /* dtor node chain (recursive) —
                                                * Ghidra: FUN_1403ec090 .c:3089 gọi;
                                                * định nghĩa FUN_1403eddf0 .c:4543 */

/* ---- ext: blob 6×MsvcStdString = 0xC0 byte (phần tử vector trong
 * FUN_1403e89b0/e8e20/e90e0/e9220/e9f10 — INFERRED từ stride /0xC0, *0xC0
 * và e9f10: move đúng 6 string, word capacity tại byte 0x18/0x38/…/0xB8) ---- */
typedef struct Blob6Strings {
    MsvcStdString items[6];                     /* 6 × 0x20 = 0xC0 B */
} Blob6Strings;

namespace {

/* ext: MSVC interlocked decrement — Ghidra: LOCK()/UNLOCK() quanh
 * *(int*)(ctrl+offset). Trả về giá trị CŨ. */
int atomicDecAndTestOld(void *ctrl, int offset)
{
    volatile long *slot = reinterpret_cast<volatile long *>(
        reinterpret_cast<char *>(ctrl) + offset);
    return static_cast<int>(_InterlockedDecrement(slot) + 1);
}

/* ext: MSVC interlocked increment — Ghidra: LOCK(); ++*(int*)(ctrl+0x08);
 * UNLOCK() (QAtomicInt _Uses khi copy std::shared_ptr — FUN_1403eb110/
 * eb1a0). Cùng helper với PhysicalCracker.cpp. */
void atomicIncUses(void *ctrl)
{
    volatile long *uses = reinterpret_cast<volatile long *>(
        reinterpret_cast<char *>(ctrl) + 0x08);
    _InterlockedIncrement(uses);
}

/* Ghidra (mẫu lặp FUN_1403e9280..e9b80, FUN_140448050, FUN_1403ea2b0..):
 * nhả control block std::shared_ptr — _Uses-- (ctrl+0x08); nếu old==1:
 * ctrl vft[0](ctrl) (destroy object); _Weak-- (ctrl+0xC); nếu old==1:
 * ctrl vft[1](ctrl) (dispose block). */
void releaseControlBlock(undefined8 *ctrl)
{
    if (ctrl != nullptr) {
        if (atomicDecAndTestOld(ctrl, 0x08) == 1) {   /* QAtomicInt _Uses */
            void (**vt)(void *) =
                *reinterpret_cast<void (***)(void *)>(ctrl);
            vt[0](ctrl);                               /* ctrl vft[0]: destroy */
            if (atomicDecAndTestOld(ctrl, 0x0C) == 1) /* QAtomicInt _Weak */
                vt[1](ctrl);                           /* ctrl vft[1]: dispose */
        }
    }
}

/* Ghidra: nhả cặp shared_ptr {object, controlBlock} sau khi move —
 * ctrl = pair[1]. */
void releaseMovedPair(undefined8 *pair)
{
    releaseControlBlock(reinterpret_cast<undefined8 *>(pair[1]));
}

/* ext: cấp phát heap cho MsvcStdString — Ghidra: operator new làm tròn block
 * thành (len|0xF)+1 (floor 0x16), lưu con trỏ block thô tại data-8 và căn
 * lại con trỏ trả về với block > 0xFFF. */
char *allocateMsvcStringBlock(uint64_t len)
{
    uint64_t cap = (len | 0xF) + 1;
    if (cap < 0x16) cap = 0x16;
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
 * word tại data-8 (kèm sanity check 0x1F → _invalid_parameter_noinfo). */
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
            if (gap > 0x1F) _invalid_parameter_noinfo_noreturn();
            FUN_140e3676c(headerWord);
        }
        else {
            FUN_140e3676c(data);
        }
    }
}

/* ext: xoá một MsvcStdString tại chỗ — free block nếu capacity > 0xF;
 * size = 0; capacity = 0xF; NUL inline. */
void clearMsvcStringInPlace(MsvcStdString *str)
{
    freeMsvcStringBlock(str);
    str->size = 0;
    str->capacity = 0xF;
    str->u.inline_buf[0] = '\0';
}

/* ext: family dtor-string (FUN_1403ea070/ea740/ea910/ea980/ea9f0 +
 * FUN_1403ea3f0 + eac00/eae30/eaf50/eb050 — 2c): clear một MsvcString tại
 * base word — pattern Ghidra verbatim: cap > 0xF → free block (cap+1 > 0xFFF:
 * header word tại data-8, gap check 0x1F → _invalid_parameter_noinfo; ngược
 * lại free thẳng data); size = 0; cap = 0xF; NUL inline. Không null-check
 * data (faithful — khác freeMsvcStringBlock có check heap_ptr != nullptr).
 * Ghidra ghi `cap + 1U` (32-bit suffix) — cùng giá trị sau conversion. */
void clearMsvcStringAt(char *strBase)
{
    undefined8 *w0 = reinterpret_cast<undefined8 *>(strBase);
    undefined8 *sizeWord = w0 + 2;
    undefined8 *capWord = w0 + 3;
    if (0xf < static_cast<ulonglong>(*capWord)) {
        char *data = reinterpret_cast<char *>(*w0);
        char *freed = data;
        if ((0xfff < static_cast<ulonglong>(*capWord) + 1) &&
            (freed = *reinterpret_cast<char **>(
                 reinterpret_cast<longlong>(data) - 8),
             0x1f < static_cast<ulonglong>(
                 reinterpret_cast<longlong>(data) +
                 (-8 - reinterpret_cast<longlong>(freed))))) {
            _invalid_parameter_noinfo_noreturn();
            /* WARNING: Subroutine does not return */
        }
        FUN_140e3676c(freed);
    }
    *sizeWord = 0;
    *capWord = 0xf;
    *reinterpret_cast<undefined1 *>(strBase) = 0;
}

/* Ghidra: chọn data pointer theo SSO — (cap > 0xF) ? heap_ptr : inline_buf. */
char *msvcStringData(const MsvcStdString *str)
{
    if (str->capacity > 0xF)
        return str->u.heap_ptr;
    return const_cast<char *>(str->u.inline_buf);
}

/* ext: cấp phát block cho vector<0xC0 blob> — Ghidra: bytes==0 → null;
 * bytes < 0x1000 → new thẳng; ngược lại new(bytes+0x27) rồi căn (p+0x27)&~0x1F
 * và lưu raw tại p[-1] (alignment 0x20, MSVC vector growth 1.5×). */
void *allocateAlignedBlobBlock(uint64_t bytes)
{
    if (bytes == 0) return nullptr;
    if (bytes < 0x1000)
        return FUN_140e361a4(static_cast<size_t>(bytes));
    uint64_t withHeader = bytes + 0x27;
    if (withHeader <= bytes) {                  /* overflow */
        FUN_1400eab20();                        /* ext: _Xlength_error */
        /* WARNING: Subroutine does not return */
    }
    char *raw = static_cast<char *>(FUN_140e361a4(static_cast<size_t>(withHeader)));
    if (raw == nullptr)
        _invalid_parameter_noinfo_noreturn();
    char *aligned = reinterpret_cast<char *>(
        (reinterpret_cast<uintptr_t>(raw) + 0x27) &
        ~static_cast<uintptr_t>(0x1F));
    *reinterpret_cast<void **>(aligned - 8) = raw;   /* block header tại -8 */
    return aligned;
}

} // namespace

/* ============================================================================
 * [VA: 0x1403e88e0 | MOBILeditForensic.exe.c:635057 | FUN_1403e88e0]
 * Reconstructed: MsvcStdString::appendConcat3 (helper — INFERRED: nối 3
 *                (data,len) vào string, reserve trước theo len3+0x10)
 * Original unit: AndroidDecrypt.cpp (VA neighborhood 0x1403e88e0.. — không logger)
 * Ghidra: init rỗng (cap=0xF) → FUN_1403d2fd0 reserve(n3len+0x10) → chọn
 *   data theo SSO → FUN_1405db950(mode, d1,n1, d2,n2, data, size, d3, flag)
 *   → FUN_1403d2fd0 resize(uVar1).
 * ============================================================================ */
MsvcStdString *FUN_1403e88e0(MsvcStdString *str, int mode,
                            const char *d1, uint64_t n1,
                            const char *d2, uint64_t n2,
                            const char *d3, byte flag3)
{
    str->u.heap_ptr = nullptr;      /* Ghidra: *param_1 = 0; param_1[1] = 0 */
    str->size = 0;                  /* +0x10 */
    str->capacity = 0xF;            /* +0x18 */
    str->u.inline_buf[0] = '\0';
    FUN_1403d2fd0(str, n1 + 0x10, '\0');        /* ext: reserve */
    char *data = msvcStringData(str);
    uint64_t newLen = FUN_1405db950(mode, d1, n1, d2, n2,
                                    data, str->size, d3, flag3);
    FUN_1403d2fd0(str, newLen, '\0');            /* ext: resize */
    return str;
}

/* ============================================================================
 * [VA: 0x1403e89b0 | MOBILeditForensic.exe.c:635083 | FUN_1403e89b0]
 * Reconstructed: BlobVector<0xC0>::appendRange (std::vector<Blob6Strings> —
 *                INFERRED từ stride 0xC0 + growth 1.5× MSVC vector)
 * Original unit: AndroidDecrypt.cpp (không logger)
 * Ghidra: n==0 → return; còn chỗ (n <= (capEnd-end)/0xC0) → copy-in-place
 *   FUN_1403e90e0(src, n, end); ngược lại grow: newCap = max(size+n,
 *   (capacity>>1)+capacity), cấp block aligned, copy n blob mới vào cuối,
 *   move [begin,end) cũ lên đầu (FUN_1403e9220→e9f10), FUN_1403ebdd0 cập nhật.
 * ============================================================================ */
void FUN_1403e89b0(MsvcStdVectorBytes *vec, const void *srcItems, uint64_t n)
{
    char *begin = reinterpret_cast<char *>(vec->begin);
    char *end = reinterpret_cast<char *>(vec->end);
    if (n == 0) {
        return;
    }
    if (n <= static_cast<uint64_t>((reinterpret_cast<char *>(vec->cap_end) - end) / 0xC0)) {
        /* fast path — copy-in-place vào cuối capacity */
        vec->end = reinterpret_cast<uint8_t *>(
            FUN_1403e90e0(const_cast<void *>(srcItems), n, end));
        return;
    }
    /* slow path — grow (MSVC vector growth 1.5×) */
    uint64_t size = static_cast<uint64_t>(
        (reinterpret_cast<uintptr_t>(end) - reinterpret_cast<uintptr_t>(begin)) / 0xC0);
    uint64_t capacity = static_cast<uint64_t>(
        (reinterpret_cast<char *>(vec->cap_end) - begin) / 0xC0);
    uint64_t newCap;
    uint64_t newSize = size + n;
    const uint64_t kMax = 0x155555555555555ULL;
    if (kMax == capacity) {
        FUN_1403ec1a0();                          /* ext: throw (overflow) */
        /* WARNING: Subroutine does not return */
        return;
    }
    if (kMax - (capacity >> 1) < capacity) {
        newCap = kMax;                           /* Ghidra: 0xffffffffffffffe7 */
    }
    else {
        newCap = (capacity >> 1) + capacity;     /* 1.5× capacity */
        if (newCap < newSize)
            newCap = newSize;
    }
    if (kMax < newCap) {
        FUN_1400eab20();                         /* ext: _Xlength_error */
        /* WARNING: Subroutine does not return */
        return;
    }
    uint64_t bytes = newCap * 0xC0;
    char *newBlock = static_cast<char *>(allocateAlignedBlobBlock(bytes));
    /* copy n blob MỚI vào newBlock[size..] (src bắt đầu tại +0x1C0 — xem
     * FUN_1403e90e0), rồi move [begin,end) cũ lên newBlock[0..] */
    FUN_1403e90e0(const_cast<void *>(srcItems), n,
                  newBlock + size * 0xC0);
    FUN_1403e9220(begin, end, newBlock);
    FUN_1403ebdd0(vec, newBlock, newSize, newCap);
}

/* ============================================================================
 * [VA: 0x1403e8bc0 | MOBILeditForensic.exe.c:635160 | FUN_1403e8bc0]
 * Reconstructed: StringVector::assignFrom (vector<MsvcStdString>::assign —
 *                INFERRED: element 0x20 B = MsvcStdString; copy từng string
 *                qua FUN_140295800(dst, srcData, srcSize))
 * Original unit: AndroidDecrypt.cpp (không logger)
 * Ghidra: n <= capacity → copy/assign [begin,end) từ src array rồi fill phần
 *   dư qua FUN_1403e91a0; capacity không đủ → free block cũ, cấp newCap
 *   = max(n, 1.5×capacity) × 0x20, fill toàn bộ qua FUN_1403e91a0.
 * ============================================================================ */
void FUN_1403e8bc0(MsvcStdVectorBytes *vec, MsvcStdString *srcArray, uint64_t n)
{
    MsvcStdString *begin = reinterpret_cast<MsvcStdString *>(vec->begin);
    uint64_t capacity = static_cast<uint64_t>(
        (reinterpret_cast<char *>(vec->cap_end) -
         reinterpret_cast<char *>(begin)) >> 5);     /* /32 = /sizeof(MsvcStdString) */
    if (capacity < n) {
        /* grow: newCap = max(n, capacity + capacity/2) */
        if (0x7ffffffffffffffULL < n) {
            FUN_140313770();                       /* ext: MSVC throw — noreturn */
            return;
        }
        uint64_t grownCap;
        if (0x7ffffffffffffffULL - (capacity >> 1) < capacity) {
            grownCap = 0x7ffffffffffffffULL;
        }
        else {
            grownCap = (capacity >> 1) + capacity;
            if (grownCap < n)
                grownCap = n;
        }
        MsvcStdString *newBlock = nullptr;
        if (begin != nullptr) {
            FUN_14030de00(begin, vec->end);        /* ext: destroy range — UNKNOWN */
            char *oldData = reinterpret_cast<char *>(begin);
            void *headerWord = oldData;
            /* Ghidra: blockBytes = (capEnd - begin) & ~0x1F; nếu > 0xFFF thì
             * header tại begin-8 phải satisfy gap <= 0x1F (else invalid param) */
            if ((0xFFF < ((reinterpret_cast<char *>(vec->cap_end) - oldData) &
                          ~static_cast<uintptr_t>(0x1F))) &&
                (headerWord = *reinterpret_cast<void **>(oldData - 8),
                 0x1F < static_cast<uint64_t>(
                     reinterpret_cast<uintptr_t>(oldData) - 8 -
                     reinterpret_cast<uintptr_t>(headerWord)))) {
                _invalid_parameter_noinfo_noreturn();
                /* WARNING: Subroutine does not return */
            }
            FUN_140e3676c(headerWord);
            vec->begin = nullptr;
            vec->end = nullptr;
            vec->cap_end = nullptr;
        }
        uint64_t bytes = grownCap * 0x20;
        if (bytes != 0) {
            if (bytes < 0x1000) {
                newBlock = reinterpret_cast<MsvcStdString *>(
                    FUN_140e361a4(static_cast<size_t>(bytes)));
            }
            else {
                uint64_t withHeader = bytes + 0x27;
                if (withHeader <= bytes) {
                    FUN_1400eab20();               /* ext: _Xlength_error */
                    /* WARNING: Subroutine does not return */
                }
                char *raw = static_cast<char *>(
                    FUN_140e361a4(static_cast<size_t>(withHeader)));
                if (raw == nullptr)
                    _invalid_parameter_noinfo_noreturn();
                newBlock = reinterpret_cast<MsvcStdString *>(
                    (reinterpret_cast<uintptr_t>(raw) + 0x27) &
                    ~static_cast<uintptr_t>(0x1F));
                *reinterpret_cast<void **>(
                    reinterpret_cast<char *>(newBlock) - 8) = raw;
            }
        }
        vec->begin = reinterpret_cast<uint8_t *>(newBlock);
        vec->end = reinterpret_cast<uint8_t *>(newBlock);
        vec->cap_end = reinterpret_cast<uint8_t *>(newBlock + grownCap);
        vec->end = reinterpret_cast<uint8_t *>(
            FUN_1403e91a0(srcArray, n,
                          reinterpret_cast<longlong *>(vec->begin)));
        return;
    }
    /* capacity đủ */
    MsvcStdString *end = reinterpret_cast<MsvcStdString *>(vec->end);
    uint64_t size = static_cast<uint64_t>(
        (reinterpret_cast<char *>(end) - reinterpret_cast<char *>(begin)) >> 5);
    if (size < n) {
        /* copy [begin,end) từ src (string-assign từng phần tử qua
         * FUN_140295800(dst, srcData, srcSize)), rồi fill phần dư [end,
         * begin+n) qua FUN_1403e91a0. Ghidra: dst/plVar3 += 4 (longlong*),
         * src/param_2 += 4 (undefined8*) — cả hai 32 B/iter. */
        MsvcStdString *d = begin;
        MsvcStdString *s = srcArray;
        while (d != end) {
            if (d != s)
                FUN_140295800(d, msvcStringData(s), s->size);
            d += 1;
            s += 1;
        }
        vec->end = reinterpret_cast<uint8_t *>(
            FUN_1403e91a0(s, n - size, reinterpret_cast<longlong *>(end)));
        return;
    }
    /* shrink: copy n phần tử đầu, destroy [newEnd, oldEnd) */
    MsvcStdString *d = begin;
    MsvcStdString *s = srcArray;
    for (uint64_t k = 0; k != n; ++k) {
        if (d != s)
            FUN_140295800(d, msvcStringData(s), s->size);
        d += 1;
        s += 1;
    }
    FUN_14030de00(d, vec->end);                 /* ext: destroy range — UNKNOWN */
    vec->end = reinterpret_cast<uint8_t *>(d);
}

/* ============================================================================
 * [VA: 0x1403e8de0 | MOBILeditForensic.exe.c:635272 | FUN_1403e8de0]
 * Reconstructed: BlobVector::destroyRange ([begin,last) — gọi dtor Blob6Strings
 *                FUN_1403ea9f0 từng phần tử; Ghidra: param_1 += 0x18
 *                (undefined8*) = +192 B = sizeof(Blob6Strings))
 * Original unit: AndroidDecrypt.cpp (không logger)
 * ============================================================================ */
void FUN_1403e8de0(MsvcStdString *first, MsvcStdString *last)
{
    /* Ghidra: param_1 += 0x18 (undefined8*) = +192 B/iter; element = Blob6Strings
     * (0xC0 B) — giữ nguyên con trỏ Ghidra qua void*. */
    char *p = reinterpret_cast<char *>(first);
    char *e = reinterpret_cast<char *>(last);
    for (; p != e; p += 0x18 * 8) {              /* 0x18 undefined8* = 0xC0 B */
        FUN_1403ea9f0(reinterpret_cast<longlong *>(p));
    }
}

/* ============================================================================
 * [VA: 0x1403e8e20 | MOBILeditForensic.exe.c:635283 | FUN_1403e8e20]
 * Reconstructed: BlobVector<0xC0>::insert(at, value) — trả con trỏ phần tử mới
 * Original unit: AndroidDecrypt.cpp (không logger)
 * Ghidra: index = (at-begin)/0xC0; newCap = max(size+1, 1.5×capacity); cấp
 *   block aligned; move value vào newBlock[index] (FUN_1403e9f10); copy
 *   [begin,at) lên đầu; move [at,end) sang index+1 (2 nhánh theo at==end);
 *   FUN_1403ebdd0 cập nhật vector; return newBlock[index].
 * ============================================================================ */
void *FUN_1403e8e20(MsvcStdVectorBytes *vec, void *at, const void *value)
{
    char *begin = reinterpret_cast<char *>(vec->begin);
    char *endPtr = reinterpret_cast<char *>(vec->end);
    uint64_t size = static_cast<uint64_t>((endPtr - begin) / 0xC0);
    uint64_t capacity = static_cast<uint64_t>(
        (reinterpret_cast<char *>(vec->cap_end) - begin) / 0xC0);
    const uint64_t kMax = 0x155555555555555ULL;
    if (capacity == kMax) {
        FUN_1403ec1a0();                          /* ext: throw — noreturn */
        return nullptr;
    }
    uint64_t newSize = size + 1;
    uint64_t newCap;
    if (kMax - (capacity >> 1) < capacity) {
        newCap = 0xffffffffffffffe7ULL;           /* Ghidra: -25 */
    }
    else {
        newCap = (capacity >> 1) + capacity;
        if (newCap < newSize)
            newCap = newSize;
        if (kMax < newCap) {
            FUN_1400eab20();                      /* ext: _Xlength_error */
            /* WARNING: Subroutine does not return */
        }
    }
    uint64_t bytes = newCap * 0xC0;
    char *newBlock = static_cast<char *>(allocateAlignedBlobBlock(bytes));
    /* index tại vị trí chèn (Ghidra: (param_2-begin)/6 >> 5 = /0xC0) */
    uint64_t index = static_cast<uint64_t>((static_cast<char *>(at) - begin) / 0xC0);
    char *insertSlot = newBlock + index * 0xC0;
    FUN_1403e9f10(reinterpret_cast<undefined8 *>(insertSlot),
                  const_cast<undefined8 *>(reinterpret_cast<const undefined8 *>(value)));
    if (at == endPtr) {
        /* at == end: copy [begin,end) → newBlock[0..size) */
        char *src = begin;
        char *dst = newBlock;
        for (; src != endPtr; src += 0xC0, dst += 0xC0)
            FUN_1403e9f10(reinterpret_cast<undefined8 *>(dst),
                          reinterpret_cast<undefined8 *>(src));
    }
    else {
        /* copy [begin,at) → newBlock[0..index) */
        char *src = begin;
        char *dst = newBlock;
        for (; src != static_cast<char *>(at); src += 0xC0, dst += 0xC0)
            FUN_1403e9f10(reinterpret_cast<undefined8 *>(dst),
                          reinterpret_cast<undefined8 *>(src));
        /* move [at,end) → newBlock[index+1..) — Ghidra: dst = puVar12+0xC0 */
        char *tailSrc = static_cast<char *>(at);
        char *tailDst = insertSlot + 0xC0;
        if (tailSrc != endPtr) {
            do {
                FUN_1403e9f10(reinterpret_cast<undefined8 *>(tailDst),
                              reinterpret_cast<undefined8 *>(tailSrc));
                tailSrc += 0xC0;
                tailDst += 0xC0;
            } while (tailSrc != endPtr);
        }
    }
    FUN_1403ebdd0(vec, newBlock, newSize, newCap);
    return insertSlot;
}

/* ============================================================================
 * [VA: 0x1403e9060 | MOBILeditForensic.exe.c:635377 | FUN_1403e9060]
 * Reconstructed: Tree::clearNodesRecursive (std::_Tree node — EVIDENCE:
 *                *(char*)(node+0x19) == _Isnil; value tại node+0x28)
 * Original unit: AndroidDecrypt.cpp (không logger)
 * Ghidra: while (!_Isnil(node)): recurse(node[2] = +0x10 child), destroy value
 *   (+0x28, FUN_1403ea910), free node, node = node[0] (đã lưu trước khi free).
 * ============================================================================ */
void FUN_1403e9060(longlong *unusedA, longlong *unusedB, longlong *node)
{
    (void)unusedA; (void)unusedB;   /* Ghidra: param_1/param_2 không đổi trong thân */
    char isNil = *reinterpret_cast<char *>(reinterpret_cast<char *>(node) + 0x19);
    while (isNil == '\0') {
        longlong *child = reinterpret_cast<longlong *>(node[2]);   /* Ghidra: param_3[2] (+0x10) — nhánh con */
        longlong *next = reinterpret_cast<longlong *>(node[0]);     /* Ghidra: *param_3 (+0x00) — lưu trước khi free */
        FUN_1403e9060(unusedA, unusedB, child);
        FUN_1403ea910(reinterpret_cast<longlong>(
            reinterpret_cast<char *>(node) + 0x28));   /* destroy value (+0x28) */
        FUN_140e3676c(node);
        node = next;
        isNil = *reinterpret_cast<char *>(reinterpret_cast<char *>(node) + 0x19);
    }
}

/* ============================================================================
 * [VA: 0x1403e90e0 | MOBILeditForensic.exe.c:635397 | FUN_1403e90e0]
 * Reconstructed: BlobVector::copyN (copy n blob 0xC0 B, mỗi blob = 6×copy32 —
 *                INFERRED: FUN_140293c50 copy 32 byte; src element đầu tại
 *                srcBase+0x1C0 theo pointer arithmetic Ghidra)
 * Original unit: AndroidDecrypt.cpp (không logger)
 * ============================================================================ */
void *FUN_1403e90e0(void *srcBase, uint64_t n, void *dst)
{
    if (n != 0) {
        /* Ghidra: puVar1 = param_1 + 0x40 (longlong*) = srcBase + 0x200;
         * 6 copy tại -0x40,-0x20,0,+0x20,+0x40,+0x60 → src[+0x1C0..+0x280) */
        const char *src = static_cast<const char *>(srcBase) + 0x1C0;
        char *d = static_cast<char *>(dst);
        do {
            FUN_140293c50(d + 0x00, src + 0x00);
            FUN_140293c50(d + 0x20, src + 0x20);
            FUN_140293c50(d + 0x40, src + 0x40);
            FUN_140293c50(d + 0x60, src + 0x60);
            FUN_140293c50(d + 0x80, src + 0x80);
            FUN_140293c50(d + 0xA0, src + 0xA0);
            d += 0xC0;
            src += 0xC0;
            n -= 1;
        } while (n != 0);
    }
    return dst;
}

/* ============================================================================
 * [VA: 0x1403e91a0 | MOBILeditForensic.exe.c:635421 | FUN_1403e91a0]
 * Reconstructed: StringVector::fillRange (copy n MsvcStdString 0x20 B bằng
 *                copy32, stride 32 B — Ghidra param += 4 (longlong* / undefined8*))
 * Original unit: AndroidDecrypt.cpp (không logger)
 * ============================================================================ */
longlong *FUN_1403e91a0(void *src, uint64_t n, longlong *dst)
{
    char *s = static_cast<char *>(src);
    char *d = reinterpret_cast<char *>(dst);
    for (; n != 0; n -= 1) {
        FUN_140293c50(d, s);
        d += 0x20;
        s += 0x20;
    }
    FUN_14030de00(d, d);                  /* ext: vector fill/construct — UNKNOWN */
    return dst;
}

/* ============================================================================
 * [VA: 0x1403e9220 | MOBILeditForensic.exe.c:635435 | FUN_1403e9220]
 * Reconstructed: BlobVector::moveRange ([srcBegin,srcEnd) → dst, mỗi blob
 *                0xC0 B move 6 string qua FUN_1403e9f10)
 * Original unit: AndroidDecrypt.cpp (không logger)
 * ============================================================================ */
void *FUN_1403e9220(void *srcBegin, void *srcEnd, void *dst)
{
    char *s = static_cast<char *>(srcBegin);
    char *e = static_cast<char *>(srcEnd);
    char *d = static_cast<char *>(dst);
    for (; s != e; s += 0xC0, d += 0xC0) {
        FUN_1403e9f10(reinterpret_cast<undefined8 *>(d),
                       reinterpret_cast<undefined8 *>(s));
    }
    return dst;
}

/* ============================================================================
 * vftable definitions — Ghidra symbols qunlocking::CAndroidDecrypt<Name>::vftable
 * (ghi bởi 8 ctor FUN_1403e9280..e9b80 bên dưới; các dtor reset vft ở đơn vị
 * 03..06 tham chiếu cùng symbol). 7 slot [0..6] theo vft slot map
 * android_decrypt_tee.h / structs.h §1B (dtor, initialize, transformFscryptKey,
 * getGatekeeperHmacKey, getAesKeyMaterial, getRsaKeyMaterial,
 * inspectKeymasterBlobInfo) — thân slot thuộc các tệp .c TEE 03..06 (ngoài tập
 * carved này) → placeholder nullptr. INFERRED: thứ tự slot theo vft slot map.
 * ============================================================================ */
const CAndroidDecryptTeeVtbl qunlocking::CAndroidDecryptCommonTrustletsTee::vftable =
    { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };
const CAndroidDecryptTeeVtbl qunlocking::CAndroidDecryptFuchsiaTee::vftable =
    { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };
const CAndroidDecryptTeeVtbl qunlocking::CAndroidDecryptKinibiTee::vftable =
    { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };
const CAndroidDecryptTeeVtbl qunlocking::CAndroidDecryptSoterTee::vftable =
    { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };
const CAndroidDecryptTeeVtbl qunlocking::CAndroidDecryptT6Tee::vftable =
    { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };
const CAndroidDecryptTeeVtbl qunlocking::CAndroidDecryptTeegrisTee::vftable =
    { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };
const CAndroidDecryptTeeVtbl qunlocking::CAndroidDecryptTrustedCoreTee::vftable =
    { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };
const CAndroidDecryptTeeVtbl qunlocking::CAndroidDecryptUnisocTrustOsTee::vftable =
    { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };

/* ============================================================================
 * [VA: 0x1403e9280 | MOBILeditForensic.exe.c:635447 | FUN_1403e9280]
 * Reconstructed: qunlocking::CAndroidDecryptCommonTrustletsTee::CAndroidDecryptCommonTrustletsTee
 *                (ctor — base "common trustlets"; FUN_1403e9480 (Kinibi) và
 *                FUN_1403e9960 (Teegris) gọi lại FUN này rồi ghi đè vftable)
 * Original unit: AndroidDecrypt.cpp (ctor không logger — §4.3: theo class)
 * Ghidra: prologue move-consume 2 cặp shared_ptr nguồn (pairB→local_28/20,
 *   pairA→local_18/10, zero nguồn) → FUN_1403e9870 (base ctor) →
 *   *param_1 = CommonTrustletsTee::vftable → zero param_1[5..10]
 *   (+0x28..+0x50) → release 2 cặp nguồn (no-op — prologue đã zero).
 * ============================================================================ */
undefined8 *FUN_1403e9280(undefined8 *param_1, undefined8 *param_2, undefined8 *param_3)
{
    /* Ghidra prologue — move-consume 2 cặp {object, controlBlock} vào temp
     * stack, zero nguồn (Ghidra xen kẽ đọc/zero từng word — nhóm đọc rồi zero;
     * không alias nên tương đương):
     *   local_28 = *param_3; *param_3 = 0; local_20 = param_3[1]; param_3[1] = 0;
     *   local_18 = *param_2; local_10 = param_2[1]; param_2[1] = 0; *param_2 = 0; */
    undefined8 movedB[2] = { param_3[0], param_3[1] };   /* local_28/local_20 */
    param_3[0] = 0;                                     /* *param_3 = 0 */
    param_3[1] = 0;                                     /* param_3[1] = 0 */
    undefined8 movedA[2] = { param_2[0], param_2[1] };   /* local_18/local_10 */
    param_2[1] = 0;                                     /* param_2[1] = 0 */
    param_2[0] = 0;                                     /* *param_2 = 0 */

    FUN_1403e9870(param_1, movedA, movedB);   /* base ctor: vftable Tee +
                                               * move 2 cặp vào +0x08/+0x10
                                               * và +0x18/+0x20 */

    /* Ghidra: *param_1 = qunlocking::CAndroidDecryptCommonTrustletsTee::vftable */
    *reinterpret_cast<const CAndroidDecryptTeeVtbl **>(param_1) =
        &qunlocking::CAndroidDecryptCommonTrustletsTee::vftable;

    /* zero +0x28..+0x50 — param_1[5..10] (6 word) */
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[8] = 0;
    param_1[9] = 0;
    param_1[10] = 0;

    /* Ghidra tail — release 2 cặp nguồn (no-op: prologue đã zero param_2/3): */
    releaseMovedPair(param_2);
    releaseMovedPair(param_3);
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403e9380 | MOBILeditForensic.exe.c:635519 | FUN_1403e9380]
 * Reconstructed: qunlocking::CAndroidDecryptFuchsiaTee::CAndroidDecryptFuchsiaTee
 *                (ctor — OP-TEE/Trusty/Beanpod; alloc 0x60 B = ctrl 0x10 +
 *                object 0x50 B = base 0x28 + u64@+0x28 + MsvcStdString@+0x30)
 * Original unit: AndroidDecrypt.cpp (ctor không logger — §4.3: theo class)
 * Ghidra: base ctor → vftable FuchsiaTee → zero param_1[5..8] (+0x28..+0x48),
 *   param_1[9] = 0xF (+0x48 = capacity SSO), byte@+0x30 = 0 (NUL inline)
 *   → release 2 cặp nguồn (no-op).
 * ============================================================================ */
undefined8 *FUN_1403e9380(undefined8 *param_1, undefined8 *param_2, undefined8 *param_3)
{
    /* Ghidra prologue — giống FUN_1403e9280 (move-consume 2 cặp, zero nguồn) */
    undefined8 movedB[2] = { param_3[0], param_3[1] };   /* local_28/local_20 */
    param_3[0] = 0;
    param_3[1] = 0;
    undefined8 movedA[2] = { param_2[0], param_2[1] };   /* local_18/local_10 */
    param_2[1] = 0;
    param_2[0] = 0;

    FUN_1403e9870(param_1, movedA, movedB);

    /* Ghidra: *param_1 = qunlocking::CAndroidDecryptFuchsiaTee::vftable */
    *reinterpret_cast<const CAndroidDecryptTeeVtbl **>(param_1) =
        &qunlocking::CAndroidDecryptFuchsiaTee::vftable;

    param_1[5] = 0;                  /* +0x28: u64 field = 0 */
    param_1[6] = 0;                  /* +0x30: string w0 (data/inline) */
    param_1[7] = 0;                  /* +0x38: string w1 (inline 8..15) */
    param_1[8] = 0;                  /* +0x40: string size */
    param_1[9] = 0xf;                /* +0x48: string capacity = 0xF (SSO) */
    *reinterpret_cast<undefined1 *>(param_1 + 6) = 0;   /* byte @+0x30 = 0 (NUL) */

    releaseMovedPair(param_2);       /* no-op — prologue đã zero */
    releaseMovedPair(param_3);
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403e9480 | MOBILeditForensic.exe.c:635591 | FUN_1403e9480]
 * Reconstructed: qunlocking::CAndroidDecryptKinibiTee::CAndroidDecryptKinibiTee
 *                (ctor — Trustonic Kinibi; alloc 0xA8 B = ctrl 0x10 + object
 *                0x98 B = base 0x28 + [5..10] 0x28 (CommonTrustlets) +
 *                QByteArray@+0x58/+0x60 + SKeymasterParamsBlob@+0x68 0x30 B)
 * Original unit: AndroidDecrypt.cpp (ctor không logger — §4.3: theo class)
 * Ghidra: FUN_1403e9280 (CommonTrustlets ctor — ghi đè vftable sau đó) →
 *   QByteArray()@+0x58/+0x60 → string rỗng local_28..local_10 {0,0,0,0xF} →
 *   FUN_1403e95b0(param_1+0xd, kind=2, &local_28, flag=0) → release (no-op).
 * ============================================================================ */
undefined8 *FUN_1403e9480(undefined8 *param_1, undefined8 *param_2, undefined8 *param_3)
{
    /* Ghidra prologue — move-consume 2 cặp (pairB→local_38/30, pairA→
     * local_28/lStack_20), zero nguồn — giống FUN_1403e9280 */
    undefined8 movedB[2] = { param_3[0], param_3[1] };   /* local_38/local_30 */
    param_3[0] = 0;
    param_3[1] = 0;
    undefined8 movedA[2] = { param_2[0], param_2[1] };   /* local_28/lStack_20 */
    param_2[1] = 0;
    param_2[0] = 0;

    FUN_1403e9280(param_1, movedA, movedB);  /* CommonTrustlets ctor */

    /* Ghidra: *param_1 = qunlocking::CAndroidDecryptKinibiTee::vftable */
    *reinterpret_cast<const CAndroidDecryptTeeVtbl **>(param_1) =
        &qunlocking::CAndroidDecryptKinibiTee::vftable;

    /* Ghidra: QByteArray::QByteArray((QByteArray *)(param_1 + 0xb));
     *         QByteArray::QByteArray((QByteArray *)(param_1 + 0xc));  — +0x58/+0x60 */
    *reinterpret_cast<QByteArray *>(reinterpret_cast<char *>(param_1) + 0x58) = QByteArray();
    *reinterpret_cast<QByteArray *>(reinterpret_cast<char *>(param_1) + 0x60) = QByteArray();

    /* Ghidra: local_18 = 0; lStack_20 = 0; local_28 = 0; local_10 = 0xf —
     * MsvcStdString rỗng (SSO) làm nguồn cho FUN_1403e95b0 */
    undefined8 emptyParams[4] = { 0, 0, 0, 0xf };

    /* Ghidra: FUN_1403e95b0((undefined4 *)(param_1 + 0xd), 2, &local_28, 0)
     * — SKeymasterParamsBlob tại +0x68, kind = 2, flag = 0 */
    FUN_1403e95b0(reinterpret_cast<undefined4 *>(reinterpret_cast<char *>(param_1) + 0x68),
                  2, reinterpret_cast<longlong *>(emptyParams), 0);

    releaseMovedPair(param_2);       /* no-op — prologue đã zero */
    releaseMovedPair(param_3);
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403e95b0 | MOBILeditForensic.exe.c:635666 | FUN_1403e95b0]
 * Reconstructed: SKeymasterParamsBlob::buildFrom (builder — INFERRED layout:
 *                {u32 kind@+0x00; MsvcStdString embedded@+0x08 (w0@+0x08,
 *                w1@+0x10, size@+0x18, capacity@+0x20); u8 flag@+0x28};
 *                dst = +0x68 (Kinibi — FUN_1403e9480) / +0x58 (Teegris —
 *                FUN_1403e9960); cả 2 call-site: kind = 2, flag = 0,
 *                src = MsvcStdString rỗng)
 * Original unit: AndroidDecrypt.cpp (builder không logger)
 * Ghidra: kind = param_2; zero 4 word string dst; move-consume 4 word từ src
 *   (raw copy w0..w3 rồi reset src: size=0, cap=0xF, byte0=0); flag@+0x28;
 *   check `0xF < src.cap` SAU khi reset cap → LUÔN FALSE (dead — giữ nguyên
 *   thân hàm faithful); reset src lần 2; return dst.
 * ============================================================================ */
undefined4 *FUN_1403e95b0(undefined4 *param_1, undefined4 param_2,
                          longlong *param_3, undefined1 param_4)
{
    *param_1 = param_2;                                /* +0x00: kind */
    *reinterpret_cast<undefined8 *>(param_1 + 2) = 0;    /* +0x08: string w0 */
    *reinterpret_cast<undefined8 *>(param_1 + 4) = 0;    /* +0x10: string w1 */
    *reinterpret_cast<undefined8 *>(param_1 + 6) = 0;    /* +0x18: size */
    *reinterpret_cast<undefined8 *>(param_1 + 8) = 0;    /* +0x20: capacity */

    /* move-consume string nguồn: raw copy 4 word rồi reset src về SSO rỗng */
    const undefined8 srcW1 = static_cast<undefined8>(param_3[1]);
    *reinterpret_cast<undefined8 *>(param_1 + 2) = static_cast<undefined8>(param_3[0]);
    *reinterpret_cast<undefined8 *>(param_1 + 4) = srcW1;
    const undefined8 srcCap = static_cast<undefined8>(param_3[3]);
    *reinterpret_cast<undefined8 *>(param_1 + 6) = static_cast<undefined8>(param_3[2]);
    *reinterpret_cast<undefined8 *>(param_1 + 8) = srcCap;
    param_3[2] = 0;                                     /* src.size = 0 */
    param_3[3] = 0xf;                                   /* src.capacity = 0xF */
    *reinterpret_cast<undefined1 *>(param_3) = 0;        /* src byte0 = 0 */

    *reinterpret_cast<undefined1 *>(param_1 + 10) = param_4;   /* +0x28: flag */

    /* Ghidra verbatim — DEAD: src.capacity vừa reset = 0xF nên điều kiện luôn
     * false (cả 2 call-site truyền string rỗng). Giữ nguyên thân hàm. */
    if (0xf < static_cast<undefined8>(param_3[3])) {
        void *pvVar1 = reinterpret_cast<void *>(param_3[0]);
        void *pvVar3 = pvVar1;
        if ((0xfff < static_cast<uint64_t>(param_3[3]) + 1) &&
            (pvVar3 = *reinterpret_cast<void **>(
                 reinterpret_cast<longlong>(pvVar1) - 8),
             0x1f < static_cast<uint64_t>(
                 reinterpret_cast<longlong>(pvVar1) +
                 (-8 - reinterpret_cast<longlong>(pvVar3))))) {
            _invalid_parameter_noinfo_noreturn();
            /* WARNING: Subroutine does not return */
        }
        FUN_140e3676c(pvVar3);                           /* ext: operator delete */
    }
    /* reset src lần 2 (Ghidra verbatim — duplicate của đầu hàm) */
    param_3[2] = 0;
    *reinterpret_cast<undefined1 *>(param_3) = 0;
    param_3[3] = 0xf;
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403e9660 | MOBILeditForensic.exe.c:635708 | FUN_1403e9660]
 * Reconstructed: qunlocking::CAndroidDecryptSoterTee::CAndroidDecryptSoterTee
 *                (ctor — MediaTek/Tencent Soter; alloc 0x60 B = ctrl 0x10 +
 *                object 0x50 B = base 0x28 + i64 sentinel@+0x28 +
 *                MsvcStdString@+0x30)
 * Original unit: AndroidDecrypt.cpp (ctor không logger — §4.3: theo class)
 * Ghidra: base ctor FUN_1403e9870 → vftable SoterTee → param_1[5] = -1
 *   (sentinel — INFERRED: "chưa chọn slot/uid") → MsvcStdString rỗng tại
 *   +0x30 (w0/w1/size = 0, cap@+0x48 = 0xF, byte@+0x30 = 0) → release ×2
 *   (no-op).
 * ============================================================================ */
extern "C" const CAndroidDecryptTeeVtbl g_soterTeeRealVftable;

undefined8 *FUN_1403e9660(undefined8 *param_1, undefined8 *param_2, undefined8 *param_3)
{
    /* Ghidra prologue — move-consume 2 cặp (pairB→local_38/30, pairA→
     * local_28/local_20), zero nguồn — giống FUN_1403e9280 */
    undefined8 movedB[2] = { param_3[0], param_3[1] };   /* local_38/local_30 */
    param_3[0] = 0;
    param_3[1] = 0;
    undefined8 movedA[2] = { param_2[0], param_2[1] };   /* local_28/local_20 */
    param_2[1] = 0;
    param_2[0] = 0;

    FUN_1403e9870(param_1, movedA, movedB);   /* base ctor */

    /* Wire live Soter TEE vftable (slots [0..6] from AndroidDecryptSoterTee.cpp) */
    *reinterpret_cast<const CAndroidDecryptTeeVtbl **>(param_1) = &g_soterTeeRealVftable;

    param_1[5] = 0xffffffffffffffff;  /* +0x28: i64 sentinel = -1 */
    param_1[6] = 0;                   /* +0x30: string w0 */
    param_1[7] = 0;                   /* +0x38: string w1 */
    param_1[8] = 0;                   /* +0x40: string size */
    param_1[9] = 0xf;                  /* +0x48: string capacity = 0xF (SSO) */
    *reinterpret_cast<undefined1 *>(param_1 + 6) = 0;   /* byte @+0x30 = 0 (NUL) */

    releaseMovedPair(param_2);       /* no-op — prologue đã zero */
    releaseMovedPair(param_3);
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403e9760 | MOBILeditForensic.exe.c:635780 | FUN_1403e9760]
 * Reconstructed: qunlocking::CAndroidDecryptT6Tee::CAndroidDecryptT6Tee
 *                (ctor — TrustKernel T6; alloc 0x70 B = ctrl 0x10 + object
 *                0x60 B = base 0x28 + MsvcStdString@+0x28 + reserved[3]@+0x48)
 * Original unit: AndroidDecrypt.cpp (ctor không logger — §4.3: theo class)
 * Ghidra: base ctor FUN_1403e9870 → vftable T6Tee → MsvcStdString rỗng tại
 *   +0x28 (w0/w1/size = 0, cap@+0x40 = 0xF, byte@+0x28 = 0) → zero
 *   +0x48..+0x58 (param_1[9..11]) → release ×2 (no-op).
 * ============================================================================ */
undefined8 *FUN_1403e9760(undefined8 *param_1, undefined8 *param_2, undefined8 *param_3)
{
    /* Ghidra prologue — move-consume 2 cặp (pairB→local_28/20, pairA→
     * local_18/local_10), zero nguồn — giống FUN_1403e9280 */
    undefined8 movedB[2] = { param_3[0], param_3[1] };   /* local_28/local_20 */
    param_3[0] = 0;
    param_3[1] = 0;
    undefined8 movedA[2] = { param_2[0], param_2[1] };   /* local_18/local_10 */
    param_2[1] = 0;
    param_2[0] = 0;

    FUN_1403e9870(param_1, movedA, movedB);   /* base ctor */

    /* Ghidra: *param_1 = qunlocking::CAndroidDecryptT6Tee::vftable */
    *reinterpret_cast<const CAndroidDecryptTeeVtbl **>(param_1) =
        &qunlocking::CAndroidDecryptT6Tee::vftable;

    param_1[5] = 0;                   /* +0x28: string w0 */
    param_1[6] = 0;                   /* +0x30: string w1 */
    param_1[7] = 0;                   /* +0x38: string size */
    param_1[8] = 0xf;                  /* +0x40: string capacity = 0xF (SSO) */
    *reinterpret_cast<undefined1 *>(param_1 + 5) = 0;   /* byte @+0x28 = 0 (NUL) */
    param_1[9] = 0;                   /* +0x48 */
    param_1[10] = 0;                  /* +0x50 */
    param_1[11] = 0;                  /* +0x58 */

    releaseMovedPair(param_2);       /* no-op — prologue đã zero */
    releaseMovedPair(param_3);
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403e9870 | MOBILeditForensic.exe.c:635854 | FUN_1403e9870]
 * Reconstructed: qunlocking::CAndroidDecryptTee::CAndroidDecryptTee (base ctor
 *                — free function; android_decrypt_tee.h không editable nên
 *                không khai báo ctor → giữ FUN name ở signature).
 *                vftable base qua extern CAndroidDecryptTee_vftable (line 62);
 *                move 2 cặp shared_ptr {object, controlBlock} vào +0x08/+0x10
 *                (pairA) và +0x18/+0x20 (pairB).
 * Original unit: AndroidDecrypt.cpp (ctor không logger — §4.3: theo class)
 * Ghidra: *param_1 = CAndroidDecryptTee::vftable → zero + move pair2 → zero
 *   nguồn → zero + move pair3 → zero nguồn → release ×2 (no-op).
 * ============================================================================ */
undefined8 *FUN_1403e9870(undefined8 *param_1, undefined8 *param_2, undefined8 *param_3)
{
    /* Ghidra: *param_1 = qunlocking::CAndroidDecryptTee::vftable */
    *reinterpret_cast<const void **>(param_1) = CAndroidDecryptTee_vftable;

    /* move pairA (param_2) → +0x08/+0x10: zero trước rồi copy raw */
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[1] = *param_2;
    param_1[2] = param_2[1];
    param_2[1] = 0;                  /* zero nguồn */
    *param_2 = 0;

    /* move pairB (param_3) → +0x18/+0x20 */
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[3] = *param_3;
    param_1[4] = param_3[1];
    *param_3 = 0;
    param_3[1] = 0;

    /* Ghidra tail — release 2 cặp nguồn (no-op: thân hàm đã zero param_2/3): */
    releaseMovedPair(param_2);
    releaseMovedPair(param_3);
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403e9960 | MOBILeditForensic.exe.c:635919 | FUN_1403e9960]
 * Reconstructed: qunlocking::CAndroidDecryptTeegrisTee::CAndroidDecryptTeegrisTee
 *                (ctor — Samsung Teegris; alloc 0xA0 B = ctrl 0x10 + object
 *                0x90 B = base 0x28 + CommonTrustlets [5..10]@+0x28..+0x58 +
 *                SKeymasterParamsBlob@+0x58..+0x88 + QByteArray@+0x88).
 *                Gọi ctor CommonTrustlets (FUN_1403e9280) rồi GHI ĐÈ vftable.
 * Original unit: AndroidDecrypt.cpp (ctor không logger — §4.3: theo class)
 * Ghidra: CommonTrustlets ctor → local string rỗng {0,0,0,0xF} → vftable
 *   Teegris → FUN_1403e95b0(param_1+0xb, kind=2, &local, flag=0) →
 *   QByteArray()@+0x88 → release ×2 (no-op).
 * ============================================================================ */
undefined8 *FUN_1403e9960(undefined8 *param_1, undefined8 *param_2, undefined8 *param_3)
{
    /* Ghidra prologue — move-consume 2 cặp (pairB→local_38/30, pairA→
     * local_28/lStack_20), zero nguồn (đọc cả 2 word rồi zero ngược thứ tự) */
    undefined8 movedB[2] = { param_3[0], param_3[1] };   /* local_38/local_30 */
    param_3[0] = 0;
    param_3[1] = 0;
    undefined8 movedA[2] = { param_2[0], param_2[1] };   /* local_28/lStack_20 */
    param_2[1] = 0;
    param_2[0] = 0;

    FUN_1403e9280(param_1, movedA, movedB);  /* CommonTrustlets ctor */

    /* Ghidra: local_18 = 0; local_10 = 0xf; lStack_20 = 0; local_28 = 0 —
     * MsvcStdString rỗng (SSO) làm nguồn cho FUN_1403e95b0 */
    undefined8 emptyParams[4] = { 0, 0, 0, 0xf };

    /* Ghidra: *param_1 = qunlocking::CAndroidDecryptTeegrisTee::vftable */
    *reinterpret_cast<const CAndroidDecryptTeeVtbl **>(param_1) =
        &qunlocking::CAndroidDecryptTeegrisTee::vftable;

    /* Ghidra: FUN_1403e95b0((undefined4 *)(param_1 + 0xb), 2, &local_28, 0)
     * — SKeymasterParamsBlob tại +0x58, kind = 2, flag = 0 */
    FUN_1403e95b0(reinterpret_cast<undefined4 *>(reinterpret_cast<char *>(param_1) + 0x58),
                  2, reinterpret_cast<longlong *>(emptyParams), 0);

    /* Ghidra: QByteArray::QByteArray((QByteArray *)(param_1 + 0x11)); — +0x88 */
    *reinterpret_cast<QByteArray *>(reinterpret_cast<char *>(param_1) + 0x88) = QByteArray();

    releaseMovedPair(param_2);       /* no-op — prologue đã zero */
    releaseMovedPair(param_3);
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403e9a90 | MOBILeditForensic.exe.c:635993 | FUN_1403e9a90]
 * Reconstructed: qunlocking::CAndroidDecryptTrustedCoreTee::CAndroidDecryptTrustedCoreTee
 *                (ctor — Huawei Kirin TrustedCore; alloc 0x38 B = ctrl 0x10 +
 *                object 0x28 B = base-only, không thêm member nào).
 * Original unit: AndroidDecrypt.cpp (ctor không logger — §4.3: theo class)
 * Ghidra: base ctor FUN_1403e9870 → vftable TrustedCoreTee → release ×2
 *   (no-op). Prologue KHÁC các ctor khác: pair3 đọc cả 2 word rồi mới zero;
 *   pair2 xen kẽ đọc word0/zero/đọc word1/zero — giữ faithful.
 * ============================================================================ */
undefined8 *FUN_1403e9a90(undefined8 *param_1, undefined8 *param_2, undefined8 *param_3)
{
    /* Ghidra prologue — thứ tự đọc/zero faithful (xem header comment) */
    undefined8 movedB[2] = { param_3[0], param_3[1] };   /* local_28/local_20 */
    param_3[0] = 0;
    param_3[1] = 0;
    undefined8 movedA[2];
    movedA[0] = param_2[0];         /* local_18 */
    param_2[0] = 0;                 /* *param_2 = 0 */
    movedA[1] = param_2[1];         /* local_10 */
    param_2[1] = 0;                 /* param_2[1] = 0 */

    FUN_1403e9870(param_1, movedA, movedB);   /* base ctor */

    /* Ghidra: *param_1 = qunlocking::CAndroidDecryptTrustedCoreTee::vftable */
    *reinterpret_cast<const CAndroidDecryptTeeVtbl **>(param_1) =
        &qunlocking::CAndroidDecryptTrustedCoreTee::vftable;

    releaseMovedPair(param_2);       /* no-op — prologue đã zero */
    releaseMovedPair(param_3);
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403e9b80 | MOBILeditForensic.exe.c:636059 | FUN_1403e9b80]
 * Reconstructed: qunlocking::CAndroidDecryptUnisocTrustOsTee::CAndroidDecryptUnisocTrustOsTee
 *                (ctor — Unisoc/Spreadtrum TrustOS; alloc 0x50 B = ctrl 0x10 +
 *                object 0x40 B = base 0x28 + reserved[3]@+0x28..+0x40).
 * Original unit: AndroidDecrypt.cpp (ctor không logger — §4.3: theo class)
 * Ghidra: base ctor FUN_1403e9870 → vftable UnisocTrustOsTee → zero
 *   param_1[5..7] (+0x28..+0x38) → release ×2 (no-op).
 * ============================================================================ */
undefined8 *FUN_1403e9b80(undefined8 *param_1, undefined8 *param_2, undefined8 *param_3)
{
    /* Ghidra prologue — move-consume 2 cặp (pairB→local_28/20, pairA→
     * local_18/local_10), zero nguồn — giống FUN_1403e9280 */
    undefined8 movedB[2] = { param_3[0], param_3[1] };   /* local_28/local_20 */
    param_3[0] = 0;
    param_3[1] = 0;
    undefined8 movedA[2] = { param_2[0], param_2[1] };   /* local_18/local_10 */
    param_2[1] = 0;
    param_2[0] = 0;

    FUN_1403e9870(param_1, movedA, movedB);   /* base ctor */

    /* Ghidra: *param_1 = qunlocking::CAndroidDecryptUnisocTrustOsTee::vftable */
    *reinterpret_cast<const CAndroidDecryptTeeVtbl **>(param_1) =
        &qunlocking::CAndroidDecryptUnisocTrustOsTee::vftable;

    /* zero +0x28..+0x38 — param_1[5..7] (3 word) */
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;

    releaseMovedPair(param_2);       /* no-op — prologue đã zero */
    releaseMovedPair(param_3);
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403e9c70 | MOBILeditForensic.exe.c:636128 | FUN_1403e9c70]
 * Reconstructed: KeymasterBlob::KeymasterBlob (copy-ctor — INFERRED layout:
 *                32-byte prefix {u32@+0x00, u32@+0x04, u64@+0x08, u64@+0x10,
 *                u64@+0x18} + 12 MsvcString @+0x20..+0x180, tổng 0x1A0 B;
 *                EVIDENCE: FUN_1403e9da0 init đúng 12 string + 3 u64 prefix;
 *                EVIDENCE caller: .c:4453 copy vào pQVar1+0x20)
 * Original unit: AndroidDecrypt.cpp (không logger)
 * Ghidra: copy prefix 32 B (2 dword + 3 qword) rồi 12 × FUN_140293c50
 *   (ext: copy 32 byte / MsvcString) stride 0x20 từ param_2 → param_1.
 * ============================================================================ */
undefined4 *FUN_1403e9c70(undefined4 *param_1, undefined4 *param_2)
{
    *param_1 = *param_2;                             /* +0x00: u32 prefix #1 */
    param_1[1] = param_2[1];                          /* +0x04: u32 prefix #2 */
    *reinterpret_cast<undefined8 *>(param_1 + 2) =     /* +0x08: u64 */
        *reinterpret_cast<undefined8 *>(param_2 + 2);
    *reinterpret_cast<undefined8 *>(param_1 + 4) =     /* +0x10: u64 */
        *reinterpret_cast<undefined8 *>(param_2 + 4);
    *reinterpret_cast<undefined8 *>(param_1 + 6) =     /* +0x18: u64 */
        *reinterpret_cast<undefined8 *>(param_2 + 6);

    /* 12 × copy MsvcString (0x20 B) — FUN_140293c50 ext: copy 32 byte */
    FUN_140293c50(reinterpret_cast<undefined8 *>(param_1 + 8),
                  reinterpret_cast<undefined8 *>(param_2 + 8));
    FUN_140293c50(reinterpret_cast<undefined8 *>(param_1 + 0x10),
                  reinterpret_cast<undefined8 *>(param_2 + 0x10));
    FUN_140293c50(reinterpret_cast<undefined8 *>(param_1 + 0x18),
                  reinterpret_cast<undefined8 *>(param_2 + 0x18));
    FUN_140293c50(reinterpret_cast<undefined8 *>(param_1 + 0x20),
                  reinterpret_cast<undefined8 *>(param_2 + 0x20));
    FUN_140293c50(reinterpret_cast<undefined8 *>(param_1 + 0x28),
                  reinterpret_cast<undefined8 *>(param_2 + 0x28));
    FUN_140293c50(reinterpret_cast<undefined8 *>(param_1 + 0x30),
                  reinterpret_cast<undefined8 *>(param_2 + 0x30));
    FUN_140293c50(reinterpret_cast<undefined8 *>(param_1 + 0x38),
                  reinterpret_cast<undefined8 *>(param_2 + 0x38));
    FUN_140293c50(reinterpret_cast<undefined8 *>(param_1 + 0x40),
                  reinterpret_cast<undefined8 *>(param_2 + 0x40));
    FUN_140293c50(reinterpret_cast<undefined8 *>(param_1 + 0x48),
                  reinterpret_cast<undefined8 *>(param_2 + 0x48));
    FUN_140293c50(reinterpret_cast<undefined8 *>(param_1 + 0x50),
                  reinterpret_cast<undefined8 *>(param_2 + 0x50));
    FUN_140293c50(reinterpret_cast<undefined8 *>(param_1 + 0x58),
                  reinterpret_cast<undefined8 *>(param_2 + 0x58));
    FUN_140293c50(reinterpret_cast<undefined8 *>(param_1 + 0x60),
                  reinterpret_cast<undefined8 *>(param_2 + 0x60));
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403e9da0 | MOBILeditForensic.exe.c:636153 | FUN_1403e9da0]
 * Reconstructed: KeymasterBlob::initEmpty (init 12 MsvcString rỗng SSO tại
 *                +0x20..+0x180 + zero 3 u64 prefix @+0x08/+0x10/+0x18;
 *                2 u32 đầu +0x00/+0x04 KHÔNG init tại đây — INFERRED: caller
 *                set kind/flags). EVIDENCE caller: .c:2353 (FUN_1403eb550 —
 *                blob temp trên stack trước khi insert vào map node).
 * Original unit: AndroidDecrypt.cpp (không logger)
 * Ghidra: verbatim — zero prefix rồi 12 lần {w0=0, w1=0, size=0, cap=0xF,
 *   byte0=0}; Ghidra unroll 12 lần → vòng lặp tương đương (không overlap).
 * ============================================================================ */
longlong FUN_1403e9da0(longlong param_1)
{
    /* Ghidra: *(param_1+8) = 0; *(param_1+0x10) = 0; *(param_1+0x18) = 0 */
    *reinterpret_cast<undefined8 *>(param_1 + 0x8) = 0;
    *reinterpret_cast<undefined8 *>(param_1 + 0x10) = 0;
    *reinterpret_cast<undefined8 *>(param_1 + 0x18) = 0;

    /* 12 string rỗng: stride 0x20, base +0x20..+0x180 (end-exclusive +0x1A0) */
    char *p = reinterpret_cast<char *>(param_1) + 0x20;
    const char *end = reinterpret_cast<char *>(param_1) + 0x1a0;
    for (; p != end; p += 0x20) {
        *reinterpret_cast<undefined8 *>(p) = 0;           /* w0 */
        *reinterpret_cast<undefined8 *>(p + 8) = 0;       /* w1 */
        *reinterpret_cast<undefined8 *>(p + 0x10) = 0;    /* size */
        *reinterpret_cast<undefined8 *>(p + 0x18) = 0xf;  /* capacity (SSO) */
        *reinterpret_cast<undefined1 *>(p) = 0;           /* NUL inline */
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403e9f10 | MOBILeditForensic.exe.c:636224 | FUN_1403e9f10]
 * Reconstructed: Blob6Strings::moveAssign — move 6 MsvcString: mỗi string
 *                zero 4 word dst → copy raw w0/w1/size/cap → reset src về
 *                SSO rỗng {size=0, cap=0xF, byte0=0}. Ghidra unroll 6 lần;
 *                vòng lặp tương đương (string thứ 6 Ghidra reset size trước
 *                cap — 2 write độc lập nên fold được).
 * Original unit: AndroidDecrypt.cpp (không logger)
 * EVIDENCE callers: .c:298/304/310/317/386 (vector ops), 3462/3505/3610,
 *   13452/13461/13474 (region D) + FUN_1403e9220 (moveRange).
 * ============================================================================ */
undefined8 *FUN_1403e9f10(undefined8 *param_1, undefined8 *param_2)
{
    undefined8 uVar1;   /* Ghidra temp — giữ tên cho faithful */
    undefined8 *d = param_1;
    undefined8 *s = param_2;
    for (int i = 0; i < 6; i++, d += 4, s += 4) {
        d[0] = 0;
        d[1] = 0;
        d[2] = 0;
        d[3] = 0;
        uVar1 = s[1];
        d[0] = s[0];
        d[1] = uVar1;
        uVar1 = s[3];
        d[2] = s[2];
        d[3] = uVar1;
        s[3] = 0xf;
        s[2] = 0;
        *reinterpret_cast<undefined1 *>(s) = 0;
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403ea070 | MOBILeditForensic.exe.c:636312 | FUN_1403ea070]
 * Reconstructed: destroy aggregate 4 MsvcString (0x80 B) — NGƯỢC thứ tự
 *                +0x60 → +0x40 → +0x20 → +0x00 (clearMsvcStringAt helper).
 *                EVIDENCE caller: FUN_1403ea070(&local_3d8) .c:6525/6615.
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void FUN_1403ea070(longlong *param_1)
{
    char *base = reinterpret_cast<char *>(param_1);
    clearMsvcStringAt(base + 0x60);
    clearMsvcStringAt(base + 0x40);
    clearMsvcStringAt(base + 0x20);
    clearMsvcStringAt(base + 0x00);
}

/* ============================================================================
 * [VA: 0x1403ea270 | MOBILeditForensic.exe.c:636371 | FUN_1403ea270]
 * Reconstructed: destroy các phần tử vector Blob6Strings [begin,end) —
 *                stride 0xC0 B, mỗi element FUN_1403ea9f0; KHÔNG free block
 *                (free block tại FUN_1403ea540). Ghidra: param_1 = vector
 *                header {begin@+0x00, end@+0x08, cap_end@+0x10};
 *                plVar2 += 0x18 (longlong*) = +0xC0 byte.
 * Original unit: AndroidDecrypt.cpp (không logger)
 * ============================================================================ */
void FUN_1403ea270(undefined8 *param_1)
{
    undefined8 *end = reinterpret_cast<undefined8 *>(param_1[1]);                       /* end */
    for (undefined8 *cur = reinterpret_cast<undefined8 *>(param_1[0]); cur != end; cur += 0x18) {  /* +0xC0 B */
        FUN_1403ea9f0(reinterpret_cast<longlong *>(cur));
    }
}

/* ============================================================================
 * [VA: 0x1403ea2b0 | MOBILeditForensic.exe.c:636386 | FUN_1403ea2b0]
 * Reconstructed: dtor COMDAT — release control block shared_ptr tại +0x08
 *                (Ghidra: plVar4 = *(longlong **)(param_1 + 8)). COMDAT ×6:
 *                FUN_1403ea2b0/ea300/ea350/ea3a0/ea840/ea890 — 6 bản sao
 *                giống hệt nhau (MSVC ICF folding); mỗi bản giữ 1 marker.
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void FUN_1403ea2b0(longlong param_1)
{
    releaseControlBlock(reinterpret_cast<undefined8 *>(
        *reinterpret_cast<longlong **>(param_1 + 8)));
}

/* ============================================================================
 * [VA: 0x1403ea300 | MOBILeditForensic.exe.c:636419 | FUN_1403ea300]
 * Reconstructed: giống FUN_1403ea2b0 (COMDAT — release ctrl shared_ptr
 *                @+0x08).
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void FUN_1403ea300(longlong param_1)
{
    releaseControlBlock(reinterpret_cast<undefined8 *>(
        *reinterpret_cast<longlong **>(param_1 + 8)));
}

/* ============================================================================
 * [VA: 0x1403ea350 | MOBILeditForensic.exe.c:636452 | FUN_1403ea350]
 * Reconstructed: giống FUN_1403ea2b0 (COMDAT — release ctrl shared_ptr
 *                @+0x08). EVIDENCE caller: .c:4033 (dtor temp stack).
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void FUN_1403ea350(longlong param_1)
{
    releaseControlBlock(reinterpret_cast<undefined8 *>(
        *reinterpret_cast<longlong **>(param_1 + 8)));
}

/* ============================================================================
 * [VA: 0x1403ea3a0 | MOBILeditForensic.exe.c:636485 | FUN_1403ea3a0]
 * Reconstructed: giống FUN_1403ea2b0 (COMDAT — release ctrl shared_ptr
 *                @+0x08).
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void FUN_1403ea3a0(longlong param_1)
{
    releaseControlBlock(reinterpret_cast<undefined8 *>(
        *reinterpret_cast<longlong **>(param_1 + 8)));
}

/* ============================================================================
 * [VA: 0x1403ea3f0 | MOBILeditForensic.exe.c:636518 | FUN_1403ea3f0]
 * Reconstructed: dtor vector<record 2×MsvcString> — element 0x40 B =
 *                {MsvcString A@+0x00, MsvcString B@+0x20}; destroy B rồi A
 *                mỗi element (clearMsvcStringAt) + free block (size =
 *                (cap_end - begin) & ~0x3F; size > 0xFFF → header word tại
 *                data-8, gap check 0x1F → _invalid_parameter_noinfo).
 *                INFERRED: record 2-string (pair id/label — UNKNOWN).
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void FUN_1403ea3f0(longlong *param_1)
{
    longlong *begin = reinterpret_cast<longlong *>(*param_1);
    if (begin != nullptr) {
        longlong *end = reinterpret_cast<longlong *>(param_1[1]);
        if (begin != end) {
            for (longlong *el = begin; el != end; el += 8) {  /* +0x40 B */
                clearMsvcStringAt(reinterpret_cast<char *>(el) + 0x20); /* B */
                clearMsvcStringAt(reinterpret_cast<char *>(el) + 0x00); /* A */
            }
        }
        /* Ghidra: free block — size = (cap_end - begin) & ~0x3F */
        char *raw = reinterpret_cast<char *>(begin);
        char *freed = raw;
        const uint64_t bytes = static_cast<uint64_t>(
            param_1[2] - reinterpret_cast<longlong>(begin)) & ~0x3FULL;
        if ((0xfff < bytes) &&
            (freed = *reinterpret_cast<char **>(
                 reinterpret_cast<longlong>(raw) - 8),
             0x1f < static_cast<uint64_t>(
                 reinterpret_cast<longlong>(raw) +
                 (-8 - reinterpret_cast<longlong>(freed))))) {
            _invalid_parameter_noinfo_noreturn();
            /* WARNING: Subroutine does not return */
        }
        FUN_140e3676c(freed);
        *param_1 = 0;
        param_1[1] = 0;
        param_1[2] = 0;
    }
}

/* ============================================================================
 * [VA: 0x1403ea540 | MOBILeditForensic.exe.c:636578 | FUN_1403ea540]
 * Reconstructed: dtor vector<Blob6Strings> — destroy [begin,end) stride
 *                0xC0 B qua FUN_1403ea9f0 + free block (size =
 *                (cap_end - begin)/0xC0*0xC0 — làm tròn xuống bội 0xC0).
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void FUN_1403ea540(longlong *param_1)
{
    longlong *begin = reinterpret_cast<longlong *>(*param_1);
    if (begin != nullptr) {
        longlong *end = reinterpret_cast<longlong *>(param_1[1]);
        for (longlong *cur = begin; cur != end; cur += 0x18) {  /* +0xC0 B */
            FUN_1403ea9f0(cur);
        }
        /* Ghidra: free block — size = (cap_end - begin)/0xC0*0xC0 */
        char *raw = reinterpret_cast<char *>(begin);
        char *freed = raw;
        const uint64_t bytes = (static_cast<uint64_t>(param_1[2]) -
                                reinterpret_cast<uint64_t>(begin)) / 0xc0 * 0xc0;
        if ((0xfff < bytes) &&
            (freed = *reinterpret_cast<char **>(
                 reinterpret_cast<longlong>(raw) - 8),
             0x1f < static_cast<uint64_t>(
                 reinterpret_cast<longlong>(raw) +
                 (-8 - reinterpret_cast<longlong>(freed))))) {
            _invalid_parameter_noinfo_noreturn();
            /* WARNING: Subroutine does not return */
        }
        FUN_140e3676c(freed);
        *param_1 = 0;
        param_1[1] = 0;
        param_1[2] = 0;
    }
}

/* ============================================================================
 * [VA: 0x1403ea600 | MOBILeditForensic.exe.c:636610 | FUN_1403ea600]
 * Reconstructed: dtor vector<T*> — mỗi element: vft[0](obj, 1) nếu obj != 0
 *                (Ghidra: `(**(code **)*puVar2)(puVar2, 1)` — INFERRED:
 *                releasing-dtor/release có flags) + free block (size =
 *                (cap_end - begin) & ~7). COMDAT ×2: FUN_1403ea600/ea6a0
 *                giống hệt nhau (ICF). EVIDENCE caller: dtor thunk
 *                FUN_1403eb9c0/ebab0/ebc90 gọi tại obj+0x40 và obj+0x28
 *                (.c:2613-2614, 2662-2663, 2745-2746).
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void FUN_1403ea600(longlong *param_1)
{
    longlong *begin = reinterpret_cast<longlong *>(*param_1);
    if (begin != nullptr) {
        longlong *end = reinterpret_cast<longlong *>(param_1[1]);
        for (longlong *cur = begin; cur != end; cur += 1) {   /* T* 8 B */
            void *obj = reinterpret_cast<void *>(*cur);
            if (obj != nullptr) {
                void ***vftSlot = reinterpret_cast<void ***>(obj);  /* *obj = vft */
                void (*vt0)(void *, uint32_t) =
                    reinterpret_cast<void (*)(void *, uint32_t)>((*vftSlot)[0]);
                vt0(obj, 1);
            }
        }
        /* Ghidra: free block — size = (cap_end - begin) & ~7 */
        char *raw = reinterpret_cast<char *>(begin);
        char *freed = raw;
        const uint64_t bytes = static_cast<uint64_t>(
            param_1[2] - reinterpret_cast<longlong>(begin)) & ~0x7FULL;
        if ((0xfff < bytes) &&
            (freed = *reinterpret_cast<char **>(
                 reinterpret_cast<longlong>(raw) - 8),
             0x1f < static_cast<uint64_t>(
                 reinterpret_cast<longlong>(raw) +
                 (-8 - reinterpret_cast<longlong>(freed))))) {
            _invalid_parameter_noinfo_noreturn();
            /* WARNING: Subroutine does not return */
        }
        FUN_140e3676c(freed);
        *param_1 = 0;
        param_1[1] = 0;
        param_1[2] = 0;
    }
}

/* ============================================================================
 * [VA: 0x1403ea6a0 | MOBILeditForensic.exe.c:636646 | FUN_1403ea6a0]
 * Reconstructed: giống FUN_1403ea600 (COMDAT ×2 — dtor vector<T*>).
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void FUN_1403ea6a0(longlong *param_1)
{
    longlong *begin = reinterpret_cast<longlong *>(*param_1);
    if (begin != nullptr) {
        longlong *end = reinterpret_cast<longlong *>(param_1[1]);
        for (longlong *cur = begin; cur != end; cur += 1) {   /* T* 8 B */
            void *obj = reinterpret_cast<void *>(*cur);
            if (obj != nullptr) {
                void ***vftSlot = reinterpret_cast<void ***>(obj);  /* *obj = vft */
                void (*vt0)(void *, uint32_t) =
                    reinterpret_cast<void (*)(void *, uint32_t)>((*vftSlot)[0]);
                vt0(obj, 1);
            }
        }
        /* Ghidra: free block — size = (cap_end - begin) & ~7 */
        char *raw = reinterpret_cast<char *>(begin);
        char *freed = raw;
        const uint64_t bytes = static_cast<uint64_t>(
            param_1[2] - reinterpret_cast<longlong>(begin)) & ~0x7FULL;
        if ((0xfff < bytes) &&
            (freed = *reinterpret_cast<char **>(
                 reinterpret_cast<longlong>(raw) - 8),
             0x1f < static_cast<uint64_t>(
                 reinterpret_cast<longlong>(raw) +
                 (-8 - reinterpret_cast<longlong>(freed))))) {
            _invalid_parameter_noinfo_noreturn();
            /* WARNING: Subroutine does not return */
        }
        FUN_140e3676c(freed);
        *param_1 = 0;
        param_1[1] = 0;
        param_1[2] = 0;
    }
}

/* ============================================================================
 * [VA: 0x1403ea740 | MOBILeditForensic.exe.c:636682 | FUN_1403ea740]
 * Reconstructed: clear MsvcString tại +0x08 (w0@+0x08, size@+0x18,
 *                cap@+0x20) — clearMsvcStringAt(base+0x08).
 *                EVIDENCE caller: dtor thunk FUN_1403ebab0/ebc90 gọi tại
 *                param_1+0x68 / param_1+0x58 (.c:2659, 2744) → string tại
 *                object+0x70 / object+0x60.
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void FUN_1403ea740(longlong param_1)
{
    clearMsvcStringAt(reinterpret_cast<char *>(param_1) + 0x08);
}

/* ============================================================================
 * [VA: 0x1403ea7b0 | MOBILeditForensic.exe.c:636707 | FUN_1403ea7b0]
 * Reconstructed: dtor 2 cặp shared_ptr — release ctrl tại +0x20 (pair #2)
 *                RỒI ctrl tại +0x10 (pair #1): thứ tự ngược khai báo
 *                (pair = {obj@+0x08, ctrl@+0x10} và {obj@+0x18, ctrl@+0x20};
 *                INFERRED: cùng hình dạng CAndroidDecryptOperations).
 *                EVIDENCE caller: 9 dtor thunk FUN_1403eb9c0/eba10/ebab0/
 *                ebb20/ebbb0/ebc50/ebc90/ebcf0/ebd30 (.c:2615/2648/2664/
 *                2692/2721/2732/2747/2758/2799).
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void FUN_1403ea7b0(longlong param_1)
{
    releaseControlBlock(reinterpret_cast<undefined8 *>(
        *reinterpret_cast<longlong **>(param_1 + 0x20)));
    releaseControlBlock(reinterpret_cast<undefined8 *>(
        *reinterpret_cast<longlong **>(param_1 + 0x10)));
}

/* ============================================================================
 * [VA: 0x1403ea840 | MOBILeditForensic.exe.c:636759 | FUN_1403ea840]
 * Reconstructed: giống FUN_1403ea2b0 (COMDAT — release ctrl shared_ptr
 *                @+0x08). Không có caller trong .c này — INFERRED: gọi từ
 *                vft/đơn vị TEE 03..06.
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void FUN_1403ea840(longlong param_1)
{
    releaseControlBlock(reinterpret_cast<undefined8 *>(
        *reinterpret_cast<longlong **>(param_1 + 8)));
}

/* ============================================================================
 * [VA: 0x1403ea890 | MOBILeditForensic.exe.c:636792 | FUN_1403ea890]
 * Reconstructed: giống FUN_1403ea2b0 (COMDAT — release ctrl shared_ptr
 *                @+0x08). Không có caller trong .c này — INFERRED: gọi từ
 *                vft/đơn vị TEE 03..06.
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void FUN_1403ea890(longlong param_1)
{
    releaseControlBlock(reinterpret_cast<undefined8 *>(
        *reinterpret_cast<longlong **>(param_1 + 8)));
}

/* ============================================================================
 * [VA: 0x1403ea8e0 | MOBILeditForensic.exe.c:636825 | FUN_1403ea8e0]
 * Reconstructed: tree destroy — FUN_1403e9060 (clear đệ quy node + destroy
 *                value string) khởi từ node = *(*(param_1) + 8), rồi free
 *                block *param_1. INFERRED: param_1 → {head_node, size}
 *                (MsvcStdMapHeader — common_ghidra_types.h); *(head+8) =
 *                node đầu tiên. Không có caller trong .c này — INFERRED:
 *                gọi từ đơn vị TEE 03..06.
 * Original unit: AndroidDecrypt.cpp (không logger)
 * ============================================================================ */
void FUN_1403ea8e0(longlong *param_1)
{
    longlong **slot = reinterpret_cast<longlong **>(
        static_cast<longlong>(*param_1) + 8);
    FUN_1403e9060(param_1, param_1, *slot);
    FUN_140e3676c(reinterpret_cast<void *>(*param_1));
}

/* ============================================================================
 * [VA: 0x1403ea910 | MOBILeditForensic.exe.c:636835 | FUN_1403ea910]
 * Reconstructed: clear MsvcString tại +0x10 (w0@+0x10, size@+0x20,
 *                cap@+0x28) — clearMsvcStringAt(base+0x10).
 *                EVIDENCE caller: FUN_1403e9060 .c:337 — tree node value
 *                destroy (node+0x28 truyền vào → string base node+0x38).
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void FUN_1403ea910(longlong param_1)
{
    clearMsvcStringAt(reinterpret_cast<char *>(param_1) + 0x10);
}

/* ============================================================================
 * [VA: 0x1403ea980 | MOBILeditForensic.exe.c:636860 | FUN_1403ea980]
 * Reconstructed: clear MsvcString tại +0x00 (blob 1-string 0x20 B) —
 *                clearMsvcStringAt(base). Không có caller trong .c này —
 *                INFERRED: gọi từ vft/đơn vị TEE 03..06.
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void FUN_1403ea980(longlong *param_1)
{
    clearMsvcStringAt(reinterpret_cast<char *>(param_1));
}

/* ============================================================================
 * [VA: 0x1403ea9f0 | MOBILeditForensic.exe.c:636885 | FUN_1403ea9f0]
 * Reconstructed: dtor Blob6Strings — clear 6 MsvcString NGƯỢC thứ tự
 *                +0xA0 → +0x80 → +0x60 → +0x40 → +0x20 → +0x00.
 *                EVIDENCE caller: FUN_1403ea270/ea540 (element destroy
 *                vector<Blob6Strings>).
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void FUN_1403ea9f0(longlong *param_1)
{
    char *base = reinterpret_cast<char *>(param_1);
    clearMsvcStringAt(base + 0xa0);
    clearMsvcStringAt(base + 0x80);
    clearMsvcStringAt(base + 0x60);
    clearMsvcStringAt(base + 0x40);
    clearMsvcStringAt(base + 0x20);
    clearMsvcStringAt(base + 0x00);
}

/* ============================================================================
 * [VA: 0x1403eac00 | MOBILeditForensic.exe.c:636966 | FUN_1403eac00]
 * Reconstructed: destroy aggregate 7 MsvcString — NGƯỢC thứ tự +0xF8 →
 *                +0xD8 → +0xB8 → +0x90 → +0x68 → (FUN_1403eb050: string
 *                +0x48) → +0x10. INFERRED layout: các string nằm xen field
 *                khác (stride bất đều 0x20/0x28/0x38 — struct ~0x120 B);
 *                string thứ 6 clear qua FUN_1403eb050(param+0x30) → string
 *                base +0x48 (eb050: string tại arg+0x18).
 *                EVIDENCE caller: .c:5296 FUN_1403eac00(&local_168) (temp
 *                stack trong hàm xử lý key material — region A).
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void FUN_1403eac00(longlong param_1)
{
    char *base = reinterpret_cast<char *>(param_1);
    clearMsvcStringAt(base + 0xf8);
    clearMsvcStringAt(base + 0xd8);
    clearMsvcStringAt(base + 0xb8);
    clearMsvcStringAt(base + 0x90);
    clearMsvcStringAt(base + 0x68);
    FUN_1403eb050(param_1 + 0x30);   /* string +0x48 qua eb050 */
    clearMsvcStringAt(base + 0x10);
}

/* ============================================================================
 * [VA: 0x1403eae30 | MOBILeditForensic.exe.c:637048 | FUN_1403eae30]
 * Reconstructed: destroy aggregate 4 MsvcString — NGƯỢC thứ tự +0x80 →
 *                +0x60 → +0x40 → (FUN_1403eb050: string +0x20). String thứ
 *                4 clear qua FUN_1403eb050(param+8) → string base +0x20.
 *                EVIDENCE caller: .c:5596 FUN_1403eae30((longlong)local_c8)
 *                — local_c8 giữ con trỏ struct.
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void FUN_1403eae30(longlong param_1)
{
    char *base = reinterpret_cast<char *>(param_1);
    clearMsvcStringAt(base + 0x80);
    clearMsvcStringAt(base + 0x60);
    clearMsvcStringAt(base + 0x40);
    FUN_1403eb050(param_1 + 8);      /* string +0x20 qua eb050 */
}

/* ============================================================================
 * [VA: 0x1403eaf50 | MOBILeditForensic.exe.c:637097 | FUN_1403eaf50]
 * Reconstructed: destroy aggregate 3 MsvcString (0x60 B) — NGƯỢC thứ tự
 *                +0x40 → +0x20 → +0x00. Ghidra: param_1[0xb]/[7]/[3] =
 *                capacity (word) → string base +0x40/+0x20/+0x00; size tại
 *                param_1[0xa]/[6]/[2]. Ghidra ghi `param_1[0xb] + 1U`
 *                (32-bit suffix) — cùng giá trị sau conversion (helper).
 *                EVIDENCE caller: .c:6899/6946/6951 FUN_1403eaf50(local_360).
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void FUN_1403eaf50(longlong *param_1)
{
    char *base = reinterpret_cast<char *>(param_1);
    clearMsvcStringAt(base + 0x40);
    clearMsvcStringAt(base + 0x20);
    clearMsvcStringAt(base + 0x00);
}

/* ============================================================================
 * [VA: 0x1403eb050 | MOBILeditForensic.exe.c:637145 | FUN_1403eb050]
 * Reconstructed: clear MsvcString tại +0x18 (data@+0x18, size@+0x28,
 *                cap@+0x30) — clearMsvcStringAt(param_1 + 0x18).
 *                EVIDENCE callers: .c:1942 (FUN_1403eac00 — string +0x48),
 *                2005 (FUN_1403eae30 — string +0x20), 7778/7998/8219/8414/
 *                8575 (region B — AndroidDecryptOperations.cpp:
 *                FUN_1403eb050(param_3) trong các opcode wrapper).
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void FUN_1403eb050(longlong param_1)
{
    clearMsvcStringAt(reinterpret_cast<char *>(param_1) + 0x18);
}

/* ============================================================================
 * [VA: 0x1403eb0c0 | MOBILeditForensic.exe.c:637170 | FUN_1403eb0c0]
 * Reconstructed: reset tagged union / tagged variant — tag = *(u32@+0x38)
 *                & 3: 0 = empty (chỉ reset tag word); 1 = indirect: holder
 *                ptr tại +0x30, fn = *holder (qword đầu), arg = *(longlong
 *                @+0x28); 2 = self: fn = *holder, arg = this. INFERRED:
 *                std::function-like _Manager/invoker reset hoặc tagged
 *                variant destroy. EVIDENCE callers: .c:10951/11052/11118/
 *                11216/11317 (region C — AndroidDecryptRee.cpp).
 * Original unit: AndroidDecrypt.cpp (không logger)
 * ============================================================================ */
void FUN_1403eb0c0(longlong param_1)
{
    char *base = reinterpret_cast<char *>(param_1);
    const uint uVar1 = *reinterpret_cast<uint *>(base + 0x38) & 3;
    undefined8 **puVar2;
    longlong lVar3;

    if (uVar1 == 1) {
        puVar2 = *reinterpret_cast<undefined8 ***>(base + 0x30);
        lVar3 = *reinterpret_cast<longlong *>(base + 0x28);
    }
    else {
        if (uVar1 != 2) {
            *reinterpret_cast<undefined8 *>(base + 0x38) = 0;
            return;
        }
        puVar2 = *reinterpret_cast<undefined8 ***>(base + 0x30);
        lVar3 = static_cast<longlong>(param_1);
    }
    reinterpret_cast<void (*)(longlong)>(*puVar2)(lVar3);
    *reinterpret_cast<undefined8 *>(base + 0x38) = 0;
}

/* ============================================================================
 * [VA: 0x1403eb110 | MOBILeditForensic.exe.c:637197 | FUN_1403eb110]
 * Reconstructed: std::shared_ptr copy-assign (COMDAT ×2: FUN_1403eb110/
 *                eb1a0) — _Uses++ ctrl nguồn (param_2[1]) qua LOCK();
 *                ++*(int*)(ctrl+0x08); UNLOCK(), copy 2 word {obj, ctrl}
 *                (param_1 ← param_2), rồi release ctrl cũ param_1[1] —
 *                Ghidra inline _Uses-- (old==1 → vft[0]) / _Weak-- (old==1
 *                → vft[1]) = releaseControlBlock. INFERRED: copy-assign cho
 *                shared_ptr<CAndroidDecryptTee> trong ops vector/list.
 *                EVIDENCE caller: .c:4315 (FUN_1403eb110(pppplVar13 + 3,
 *                &local_70)).
 * Original unit: AndroidDecrypt.cpp (không logger)
 * ============================================================================ */
undefined8 *FUN_1403eb110(undefined8 *param_1, undefined8 *param_2)
{
    /* Ghidra: if (param_2[1] != 0) { LOCK(); ++*(int*)(ctrl+8); UNLOCK(); } */
    if (param_2[1] != 0) {
        atomicIncUses(reinterpret_cast<void *>(param_2[1]));
    }
    longlong *old = reinterpret_cast<longlong *>(param_1[1]);  /* ctrl cũ */
    *param_1 = *param_2;                 /* copy object ptr (+0x00) */
    param_1[1] = param_2[1];              /* copy ctrl ptr  (+0x08) */
    if (old != nullptr) {
        releaseControlBlock(reinterpret_cast<undefined8 *>(old));
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403eb1a0 | MOBILeditForensic.exe.c:637241 | FUN_1403eb1a0]
 * Reconstructed: giống FUN_1403eb110 (COMDAT ×2 — shared_ptr copy-assign).
 *                EVIDENCE caller: .c:4314 (FUN_1403eb1a0(pppplVar13 + 1,
 *                &local_b8)) — ghép đôi với eb110 tại .c:4315.
 * Original unit: AndroidDecrypt.cpp (không logger)
 * ============================================================================ */
undefined8 *FUN_1403eb1a0(undefined8 *param_1, undefined8 *param_2)
{
    /* Ghidra: if (param_2[1] != 0) { LOCK(); ++*(int*)(ctrl+8); UNLOCK(); } */
    if (param_2[1] != 0) {
        atomicIncUses(reinterpret_cast<void *>(param_2[1]));
    }
    longlong *old = reinterpret_cast<longlong *>(param_1[1]);  /* ctrl cũ */
    *param_1 = *param_2;                 /* copy object ptr (+0x00) */
    param_1[1] = param_2[1];              /* copy ctrl ptr  (+0x08) */
    if (old != nullptr) {
        releaseControlBlock(reinterpret_cast<undefined8 *>(old));
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403eb230 | MOBILeditForensic.exe.c:637285 | FUN_1403eb230]
 * Reconstructed: KeymasterBlob copy-assign — copy prefix 32 B (2 dword +
 *                3 qword, giống FUN_1403e9c70) rồi 12 × FUN_14030e920 ext
 *                (MsvcStdString copy-assign) stride 8 word = 0x20 B từ
 *                param_2+8 → param_1+8. EVIDENCE callers: .c:6350/6483/
 *                6549/6563/6592/6611/6623/6823/6837/6895/6916 — luôn ngay
 *                sau FUN_1403eb550 (copy-assign value vào value slot trả về).
 * Original unit: AndroidDecrypt.cpp (không logger)
 * ============================================================================ */
undefined4 *FUN_1403eb230(undefined4 *param_1, undefined4 *param_2)
{
    *param_1 = *param_2;                             /* +0x00: u32 prefix #1 */
    param_1[1] = param_2[1];                          /* +0x04: u32 prefix #2 */
    *reinterpret_cast<undefined8 *>(param_1 + 2) =     /* +0x08: u64 */
        *reinterpret_cast<undefined8 *>(param_2 + 2);
    *reinterpret_cast<undefined8 *>(param_1 + 4) =     /* +0x10: u64 */
        *reinterpret_cast<undefined8 *>(param_2 + 4);
    *reinterpret_cast<undefined8 *>(param_1 + 6) =     /* +0x18: u64 */
        *reinterpret_cast<undefined8 *>(param_2 + 6);

    /* 12 × string copy-assign — FUN_14030e920 ext (stride 8 word = 0x20 B) */
    FUN_14030e920(reinterpret_cast<MsvcStdString *>(param_1 + 8),
                  reinterpret_cast<const MsvcStdString *>(param_2 + 8));
    FUN_14030e920(reinterpret_cast<MsvcStdString *>(param_1 + 0x10),
                  reinterpret_cast<const MsvcStdString *>(param_2 + 0x10));
    FUN_14030e920(reinterpret_cast<MsvcStdString *>(param_1 + 0x18),
                  reinterpret_cast<const MsvcStdString *>(param_2 + 0x18));
    FUN_14030e920(reinterpret_cast<MsvcStdString *>(param_1 + 0x20),
                  reinterpret_cast<const MsvcStdString *>(param_2 + 0x20));
    FUN_14030e920(reinterpret_cast<MsvcStdString *>(param_1 + 0x28),
                  reinterpret_cast<const MsvcStdString *>(param_2 + 0x28));
    FUN_14030e920(reinterpret_cast<MsvcStdString *>(param_1 + 0x30),
                  reinterpret_cast<const MsvcStdString *>(param_2 + 0x30));
    FUN_14030e920(reinterpret_cast<MsvcStdString *>(param_1 + 0x38),
                  reinterpret_cast<const MsvcStdString *>(param_2 + 0x38));
    FUN_14030e920(reinterpret_cast<MsvcStdString *>(param_1 + 0x40),
                  reinterpret_cast<const MsvcStdString *>(param_2 + 0x40));
    FUN_14030e920(reinterpret_cast<MsvcStdString *>(param_1 + 0x48),
                  reinterpret_cast<const MsvcStdString *>(param_2 + 0x48));
    FUN_14030e920(reinterpret_cast<MsvcStdString *>(param_1 + 0x50),
                  reinterpret_cast<const MsvcStdString *>(param_2 + 0x50));
    FUN_14030e920(reinterpret_cast<MsvcStdString *>(param_1 + 0x58),
                  reinterpret_cast<const MsvcStdString *>(param_2 + 0x58));
    FUN_14030e920(reinterpret_cast<MsvcStdString *>(param_1 + 0x60),
                  reinterpret_cast<const MsvcStdString *>(param_2 + 0x60));
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403eb350 | MOBILeditForensic.exe.c:637310 | FUN_1403eb350]
 * Reconstructed: KeymasterBlob self-check string-assign — copy prefix 32 B
 *                (giống FUN_1403eb230) rồi 12 string: mỗi string kiểm tra
 *                self-assign (&dst != &src); cap > 0xF → dùng heap data (w0),
 *                ngược lại dùng inline buffer (SSO) → FUN_140295800 ext
 *                (assign(dst, data, size)). Ghidra unroll 12 lần → vòng lặp
 *                tương đương (size string #12 tại `param_2 + 100` word =
 *                baseW + 4 ✓). EVIDENCE caller: .c:2377 (FUN_1403eb550 —
 *                assign path khi key đã tồn tại trong map).
 * Original unit: AndroidDecrypt.cpp (không logger)
 * ============================================================================ */
undefined4 *FUN_1403eb350(undefined4 *param_1, undefined4 *param_2)
{
    *param_1 = *param_2;                             /* +0x00: u32 prefix #1 */
    param_1[1] = param_2[1];                          /* +0x04: u32 prefix #2 */
    *reinterpret_cast<undefined8 *>(param_1 + 2) =     /* +0x08: u64 */
        *reinterpret_cast<undefined8 *>(param_2 + 2);
    *reinterpret_cast<undefined8 *>(param_1 + 4) =     /* +0x10: u64 */
        *reinterpret_cast<undefined8 *>(param_2 + 4);
    *reinterpret_cast<undefined8 *>(param_1 + 6) =     /* +0x18: u64 */
        *reinterpret_cast<undefined8 *>(param_2 + 6);

    /* 12 × self-check string-assign — Ghidra unroll; vòng lặp tương đương */
    for (int k = 0; k < 12; k++) {
        const longlong baseW = 8 + 8 * k;            /* word offset string k */
        longlong *plVar1 =
            reinterpret_cast<longlong *>(param_2 + baseW);   /* &src string */
        if (reinterpret_cast<longlong *>(param_1 + baseW) != plVar1) {
            if (0xf < *reinterpret_cast<ulonglong *>(
                    reinterpret_cast<char *>(param_2 + baseW) + 0x18)) {
                plVar1 = reinterpret_cast<longlong *>(*plVar1);  /* heap data */
            }
            FUN_140295800(reinterpret_cast<MsvcStdString *>(param_1 + baseW),
                         reinterpret_cast<const char *>(plVar1),
                         *reinterpret_cast<size_t *>(param_2 + baseW + 4));
        }
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403eb550 | MOBILeditForensic.exe.c:637409 | FUN_1403eb550]
 * Reconstructed: QMap<uint, KeymasterBlob> insert-or-assign — detach (edee0,
 *                COW), descend BST tìm node key == *param_2 (hint = node sâu
 *                nhất có key >= target; Ghidra: hint set khi rẽ trái); nếu
 *                có → trả value slot (node+0x20). Không có → init Keymaster
 *                Blob rỗng trên stack (e9da0 + memset 0x1A0), detach lần 2,
 *                descend lần 2 (parent tracking: pQVar9 = node cuối, bVar8 =
 *                node cuối có key >= target) rồi edc40 tạo node mới (parent =
 *                header node data+0x08 nếu tree rỗng, ngược lại node cuối)
 *                HOẶC eb350 assign vào node tìm thấy; destroy blob temp
 *                (a0ce0); trả value slot (node+0x20). Node layout (byte):
 *                +0x08 left, +0x10 right, +0x18 key (u32), +0x20 value —
 *                EVIDENCE edc40 createNode(data, 0x1C0, ...). INFERRED: map
 *                4-tier key installation (unlockFbeHierarchy). EVIDENCE
 *                callers: .c:6349/6482/6548/6562/6591/6610/6622/6822/6836/
 *                6894/6915 — luôn kèm FUN_1403eb230 copy-assign value mới.
 * Original unit: AndroidDecrypt.cpp (không logger)
 * Ghidra: QMapNodeBase/QMapDataBase opaque → arithmetic BYTE (cast char*);
 *   LAB_1403eb5aa (hint null) / LAB_1403eb629 (edc40) / LAB_1403eb653
 *   (return node+0x20) fold thành if/else + early return.
 * ============================================================================ */
QMapNodeBase *FUN_1403eb550(longlong *param_1, uint *param_2)
{
    uint uVar1;
    QMapDataBase *pQVar2;
    QMapNodeBase *pQVar3;
    QMapNodeBase *pQVar4;
    undefined4 *puVar5;
    QMapNodeBase *pQVar6;
    QMapNodeBase *pQVar7;
    QMapNodeBase *pQVar9;
    bool bVar8;
    undefined1 local_1a8[416];        /* KeymasterBlob temp trên stack (0x1A0) */

    FUN_1403edee0(param_1);           /* QMap detach (COW) */
    pQVar6 = nullptr;                 /* hint/parent node */
    /* Ghidra: *(QMapNodeBase **)(*param_1 + 0x10) — root tại data+0x10 */
    QMapNodeBase *root = reinterpret_cast<QMapNodeBase *>(
        *reinterpret_cast<longlong *>(
            reinterpret_cast<char *>(static_cast<longlong>(*param_1)) + 0x10));
    if (root != nullptr) {
        pQVar3 = root;
        pQVar7 = pQVar6;
        do {
            /* key = *(uint*)(node + 0x18) */
            if (*reinterpret_cast<uint *>(
                    reinterpret_cast<char *>(pQVar3) + 0x18) < *param_2) {
                pQVar4 = reinterpret_cast<QMapNodeBase *>(
                    *reinterpret_cast<longlong *>(
                        reinterpret_cast<char *>(pQVar3) + 0x10));  /* right */
            }
            else {
                pQVar4 = reinterpret_cast<QMapNodeBase *>(
                    *reinterpret_cast<longlong *>(
                        reinterpret_cast<char *>(pQVar3) + 0x08));  /* left */
                pQVar7 = pQVar3;
            }
            pQVar3 = pQVar4;
        } while (pQVar4 != nullptr);
        if ((pQVar7 == nullptr) ||
            (*param_2 < *reinterpret_cast<uint *>(
                reinterpret_cast<char *>(pQVar7) + 0x18))) {
            pQVar7 = pQVar6;          /* LAB_1403eb5aa — hint không khớp */
        }
    }
    else {
        pQVar7 = pQVar6;               /* LAB_1403eb5aa — tree rỗng */
    }
    if (pQVar7 != nullptr) {
        /* LAB_1403eb653 — tìm thấy: trả về value slot (node+0x20) */
        return reinterpret_cast<QMapNodeBase *>(
            reinterpret_cast<char *>(pQVar7) + 0x20);
    }

    /* ---- insert-or-assign path ---- */
    memset(local_1a8, 0, 0x1a0);
    puVar5 = reinterpret_cast<undefined4 *>(
        FUN_1403e9da0(reinterpret_cast<longlong>(local_1a8)));
    FUN_1403edee0(param_1);            /* detach lần 2 (data có thể đổi) */
    pQVar2 = reinterpret_cast<QMapDataBase *>(*param_1);
    /* Ghidra: pQVar9 = pQVar2 + 8 — header node tại data+0x08 */
    pQVar9 = reinterpret_cast<QMapNodeBase *>(
        reinterpret_cast<char *>(pQVar2) + 0x08);
    bVar8 = true;
    /* Ghidra: *(QMapNodeBase **)(pQVar2 + 0x10) — root (đọc lại sau detach) */
    QMapNodeBase *root2 = reinterpret_cast<QMapNodeBase *>(
        *reinterpret_cast<longlong *>(
            reinterpret_cast<char *>(pQVar2) + 0x10));
    if (root2 == nullptr) {
        /* LAB_1403eb629 — tree rỗng: tạo node mới (parent = header node) */
        pQVar6 = FUN_1403edc40(pQVar2, param_2,
                              reinterpret_cast<uint32_t *>(puVar5),
                              pQVar9, bVar8);
    }
    else {
        uVar1 = *param_2;
        pQVar7 = root2;
        do {
            pQVar9 = reinterpret_cast<QMapNodeBase *>(pQVar7);  /* node hiện hành */
            if (*reinterpret_cast<uint *>(
                    reinterpret_cast<char *>(pQVar9) + 0x18) < uVar1) {
                pQVar7 = reinterpret_cast<QMapNodeBase *>(
                    *reinterpret_cast<longlong *>(
                        reinterpret_cast<char *>(pQVar9) + 0x10)); /* right */
            }
            else {
                pQVar7 = reinterpret_cast<QMapNodeBase *>(
                    *reinterpret_cast<longlong *>(
                        reinterpret_cast<char *>(pQVar9) + 0x08)); /* left */
                pQVar6 = pQVar9;      /* hint = node có key >= target */
            }
            bVar8 = *reinterpret_cast<uint *>(
                reinterpret_cast<char *>(pQVar9) + 0x18) >= uVar1;
        } while (pQVar7 != nullptr);
        if ((pQVar6 == nullptr) ||
            (uVar1 < *reinterpret_cast<uint *>(
                reinterpret_cast<char *>(pQVar6) + 0x18))) {
            /* LAB_1403eb629 — không có: tạo node mới (parent = node cuối) */
            pQVar6 = FUN_1403edc40(pQVar2, param_2,
                                  reinterpret_cast<uint32_t *>(puVar5),
                                  pQVar9, bVar8);
        }
        else {
            /* key đã tồn tại — assign value vào node+0x20 */
            FUN_1403eb350(reinterpret_cast<undefined4 *>(
                reinterpret_cast<char *>(pQVar6) + 0x20), puVar5);
        }
    }
    FUN_1403a0ce0(reinterpret_cast<void *>(local_1a8));  /* destroy blob temp */
    pQVar7 = pQVar6;
    /* LAB_1403eb653 */
    return reinterpret_cast<QMapNodeBase *>(
        reinterpret_cast<char *>(pQVar7) + 0x20);
}

/* ============================================================================
 * [VA: 0x1403eb670 | MOBILeditForensic.exe.c:637481 | FUN_1403eb670]
 * Reconstructed: vft-reset + deleting-dtor thunk — *param_1 =
 *                std::_Ref_count_obj2<>::vftable; nếu (param_2 & 1) → free
 *                block. COMDAT ×11: FUN_1403eb670/eb6a0/eb6d0/eb700/eb730/
 *                eb760/eb790/eb7c0/eb7f0/eb820/eb850 — 11 bản sao giống hệt
 *                nhau (MSVC ICF folding), mỗi bản giữ 1 marker. Không có
 *                caller trong .c này — INFERRED: gọi từ vft/đơn vị TEE
 *                03..06 (control block std::shared_ptr cho 11 lớp).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
undefined8 *FUN_1403eb670(undefined8 *param_1, ulonglong param_2)
{
    *reinterpret_cast<const void **>(param_1) = std__Ref_count_obj2_vftable;
    if ((param_2 & 1) != 0) {
        FUN_140e3676c(param_1);
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403eb6a0 | MOBILeditForensic.exe.c:637493 | FUN_1403eb6a0]
 * Reconstructed: giống FUN_1403eb670 (COMDAT ×11 — vft-reset +
 *                deleting-dtor thunk).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
undefined8 *FUN_1403eb6a0(undefined8 *param_1, ulonglong param_2)
{
    *reinterpret_cast<const void **>(param_1) = std__Ref_count_obj2_vftable;
    if ((param_2 & 1) != 0) {
        FUN_140e3676c(param_1);
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403eb6d0 | MOBILeditForensic.exe.c:637505 | FUN_1403eb6d0]
 * Reconstructed: giống FUN_1403eb670 (COMDAT ×11 — vft-reset +
 *                deleting-dtor thunk).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
undefined8 *FUN_1403eb6d0(undefined8 *param_1, ulonglong param_2)
{
    *reinterpret_cast<const void **>(param_1) = std__Ref_count_obj2_vftable;
    if ((param_2 & 1) != 0) {
        FUN_140e3676c(param_1);
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403eb700 | MOBILeditForensic.exe.c:637517 | FUN_1403eb700]
 * Reconstructed: giống FUN_1403eb670 (COMDAT ×11 — vft-reset +
 *                deleting-dtor thunk).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
undefined8 *FUN_1403eb700(undefined8 *param_1, ulonglong param_2)
{
    *reinterpret_cast<const void **>(param_1) = std__Ref_count_obj2_vftable;
    if ((param_2 & 1) != 0) {
        FUN_140e3676c(param_1);
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403eb730 | MOBILeditForensic.exe.c:637529 | FUN_1403eb730]
 * Reconstructed: giống FUN_1403eb670 (COMDAT ×11 — vft-reset +
 *                deleting-dtor thunk).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
undefined8 *FUN_1403eb730(undefined8 *param_1, ulonglong param_2)
{
    *reinterpret_cast<const void **>(param_1) = std__Ref_count_obj2_vftable;
    if ((param_2 & 1) != 0) {
        FUN_140e3676c(param_1);
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403eb760 | MOBILeditForensic.exe.c:637541 | FUN_1403eb760]
 * Reconstructed: giống FUN_1403eb670 (COMDAT ×11 — vft-reset +
 *                deleting-dtor thunk).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
undefined8 *FUN_1403eb760(undefined8 *param_1, ulonglong param_2)
{
    *reinterpret_cast<const void **>(param_1) = std__Ref_count_obj2_vftable;
    if ((param_2 & 1) != 0) {
        FUN_140e3676c(param_1);
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403eb790 | MOBILeditForensic.exe.c:637553 | FUN_1403eb790]
 * Reconstructed: giống FUN_1403eb670 (COMDAT ×11 — vft-reset +
 *                deleting-dtor thunk).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
undefined8 *FUN_1403eb790(undefined8 *param_1, ulonglong param_2)
{
    *reinterpret_cast<const void **>(param_1) = std__Ref_count_obj2_vftable;
    if ((param_2 & 1) != 0) {
        FUN_140e3676c(param_1);
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403eb7c0 | MOBILeditForensic.exe.c:637565 | FUN_1403eb7c0]
 * Reconstructed: giống FUN_1403eb670 (COMDAT ×11 — vft-reset +
 *                deleting-dtor thunk).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
undefined8 *FUN_1403eb7c0(undefined8 *param_1, ulonglong param_2)
{
    *reinterpret_cast<const void **>(param_1) = std__Ref_count_obj2_vftable;
    if ((param_2 & 1) != 0) {
        FUN_140e3676c(param_1);
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403eb7f0 | MOBILeditForensic.exe.c:637577 | FUN_1403eb7f0]
 * Reconstructed: giống FUN_1403eb670 (COMDAT ×11 — vft-reset +
 *                deleting-dtor thunk).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
undefined8 *FUN_1403eb7f0(undefined8 *param_1, ulonglong param_2)
{
    *reinterpret_cast<const void **>(param_1) = std__Ref_count_obj2_vftable;
    if ((param_2 & 1) != 0) {
        FUN_140e3676c(param_1);
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403eb820 | MOBILeditForensic.exe.c:637589 | FUN_1403eb820]
 * Reconstructed: giống FUN_1403eb670 (COMDAT ×11 — vft-reset +
 *                deleting-dtor thunk).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
undefined8 *FUN_1403eb820(undefined8 *param_1, ulonglong param_2)
{
    *reinterpret_cast<const void **>(param_1) = std__Ref_count_obj2_vftable;
    if ((param_2 & 1) != 0) {
        FUN_140e3676c(param_1);
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403eb850 | MOBILeditForensic.exe.c:637601 | FUN_1403eb850]
 * Reconstructed: giống FUN_1403eb670 (COMDAT ×11 — vft-reset +
 *                deleting-dtor thunk).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
undefined8 *FUN_1403eb850(undefined8 *param_1, ulonglong param_2)
{
    *reinterpret_cast<const void **>(param_1) = std__Ref_count_obj2_vftable;
    if ((param_2 & 1) != 0) {
        FUN_140e3676c(param_1);
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403eb880 | MOBILeditForensic.exe.c:637613 | FUN_1403eb880]
 * Reconstructed: releasing-dtor — nhả 4 ctrl shared_ptr tại +0x40 → +0x30
 *                → +0x20 → +0x10 (NGƯỢC khai báo; Ghidra inline _Uses--/
 *                _Weak-- = releaseControlBlock) rồi release QMap refcount:
 *                *param_1 = data ptr; ref == -1 → shared-null sentinel skip;
 *                old == 1 → FUN_1403edd80 (destroy tree + free data); cuối
 *                cùng deleting-dtor (param_2 & 1 → free block). INFERRED:
 *                dtor cho lớp chứa QMap (data ptr @+0x00, refcount tại
 *                data+0x00) + 4 cặp shared_ptr. Không có caller trong .c
 *                này — INFERRED: gọi từ vft/đơn vị TEE 03..06.
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
undefined8 *FUN_1403eb880(undefined8 *param_1, ulonglong param_2)
{
    releaseControlBlock(reinterpret_cast<undefined8 *>(param_1[8]));  /* +0x40 */
    releaseControlBlock(reinterpret_cast<undefined8 *>(param_1[6]));  /* +0x30 */
    releaseControlBlock(reinterpret_cast<undefined8 *>(param_1[4]));  /* +0x20 */
    releaseControlBlock(reinterpret_cast<undefined8 *>(param_1[2]));  /* +0x10 */

    /* QMap refcount release — Ghidra: piVar2 = (int *)*param_1 (data->_ref) */
    int *piVar2 = reinterpret_cast<int *>(param_1[0]);
    if (*piVar2 != 0) {
        if (*piVar2 == -1) goto LAB_1403eb987;   /* shared-null sentinel */
        /* Ghidra: LOCK(); old = *piVar2; *piVar2 = old - 1; UNLOCK(); */
        const int oldValue = *piVar2;
        *piVar2 = oldValue - 1;
        if (oldValue != 1) goto LAB_1403eb987;
    }
    FUN_1403edd80(reinterpret_cast<QMapDataBase *>(param_1[0]));
LAB_1403eb987:
    if ((param_2 & 1) != 0) {
        FUN_140e3676c(param_1);
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403eb9c0 | MOBILeditForensic.exe.c:637717 | FUN_1403eb9c0]
 * Reconstructed: deleting-dtor thunk — destroy vector<T*> tại +0x40
 *                (FUN_1403ea600) và +0x28 (FUN_1403ea6a0), rồi nhả 2 cặp
 *                shared_ptr (FUN_1403ea7b0), cuối cùng free block nếu
 *                (param_2 & 1). INFERRED: scalar deleting dtor cho lớp con
 *                (vft slot -1 / deleting thunk). Không có caller trong .c
 *                này — INFERRED: gọi từ vft/đơn vị TEE 03..06.
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void *FUN_1403eb9c0(void *param_1, uint param_2)
{
    FUN_1403ea600(reinterpret_cast<longlong *>(
        reinterpret_cast<char *>(param_1) + 0x40));   /* vector<T*> #1 */
    FUN_1403ea6a0(reinterpret_cast<longlong *>(
        reinterpret_cast<char *>(param_1) + 0x28));   /* vector<T*> #2 */
    FUN_1403ea7b0(reinterpret_cast<longlong>(param_1)); /* 2 cặp shared_ptr */
    if ((param_2 & 1) != 0) {
        FUN_140e3676c(param_1);
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403eba10 | MOBILeditForensic.exe.c:637731 | FUN_1403eba10]
 * Reconstructed: deleting-dtor thunk — clear MsvcString tại +0x30 (data,
 *                size@+0x40, cap@+0x48) rồi release obj tại +0x28 qua
 *                vft[0](obj, 1) (Ghidra: `(**(code **)*puVar2)(puVar2,1)`
 *                — releasing-dtor có flags, cùng idiom FUN_1403ea600), rồi
 *                FUN_1403ea7b0 + free block. Không có caller trong .c này
 *                — INFERRED: gọi từ vft/đơn vị TEE 03..06.
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void *FUN_1403eba10(void *param_1, uint param_2)
{
    clearMsvcStringAt(reinterpret_cast<char *>(param_1) + 0x30);
    undefined8 *puVar2 = reinterpret_cast<undefined8 *>(
        *reinterpret_cast<undefined8 **>(
            reinterpret_cast<char *>(param_1) + 0x28));
    if (puVar2 != nullptr) {
        void ***vftSlot = reinterpret_cast<void ***>(puVar2);
        void (*vt0)(void *, uint32_t) =
            reinterpret_cast<void (*)(void *, uint32_t)>((*vftSlot)[0]);
        vt0(puVar2, 1);
    }
    FUN_1403ea7b0(reinterpret_cast<longlong>(param_1));
    if ((param_2 & 1) != 0) {
        FUN_140e3676c(param_1);
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403ebab0 | MOBILeditForensic.exe.c:637765 | FUN_1403ebab0]
 * Reconstructed: deleting-dtor thunk — clear MsvcString tại +0x70 (qua
 *                FUN_1403ea740(param_1+0x68) — string base arg+0x08), reset
 *                2 QByteArray tại +0x60/+0x58 (Ghidra: QByteArray::~QByteArray
 *                — transcribe theo assignment idiom `= QByteArray()`,
 *                precedent AndroidDecryptPlatform.cpp:216 + ctor FUN_1403e9480/
 *                e9960), destroy 2 vector<T*> (+0x40/+0x28), FUN_1403ea7b0,
 *                free block. Không có caller trong .c này — INFERRED: gọi
 *                từ vft/đơn vị TEE 03..06.
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void *FUN_1403ebab0(void *param_1, uint param_2)
{
    FUN_1403ea740(reinterpret_cast<longlong>(param_1) + 0x68); /* string +0x70 */
    *reinterpret_cast<QByteArray *>(
        reinterpret_cast<char *>(param_1) + 0x60) = QByteArray();
    *reinterpret_cast<QByteArray *>(
        reinterpret_cast<char *>(param_1) + 0x58) = QByteArray();
    FUN_1403ea600(reinterpret_cast<longlong *>(
        reinterpret_cast<char *>(param_1) + 0x40));   /* vector<T*> #1 */
    FUN_1403ea6a0(reinterpret_cast<longlong *>(
        reinterpret_cast<char *>(param_1) + 0x28));   /* vector<T*> #2 */
    FUN_1403ea7b0(reinterpret_cast<longlong>(param_1)); /* 2 cặp shared_ptr */
    if ((param_2 & 1) != 0) {
        FUN_140e3676c(param_1);
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403ebb20 | MOBILeditForensic.exe.c:637782 | FUN_1403ebb20]
 * Reconstructed: deleting-dtor thunk — clear MsvcString tại +0x30 (data,
 *                size@+0x40, cap@+0x48), rồi FUN_1403ea7b0 + free block.
 *                Không có caller trong .c này — INFERRED: gọi từ vft/đơn vị
 *                TEE 03..06.
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void *FUN_1403ebb20(void *param_1, uint param_2)
{
    clearMsvcStringAt(reinterpret_cast<char *>(param_1) + 0x30);
    FUN_1403ea7b0(reinterpret_cast<longlong>(param_1)); /* 2 cặp shared_ptr */
    if ((param_2 & 1) != 0) {
        FUN_140e3676c(param_1);
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403ebbb0 | MOBILeditForensic.exe.c:637811 | FUN_1403ebbb0]
 * Reconstructed: deleting-dtor thunk — FUN_14030e8b0 ext (helper destroy —
 *                UNKNOWN, gọi tại +0x48), clear MsvcString tại +0x28 (data,
 *                size@+0x38, cap@+0x40), rồi FUN_1403ea7b0 + free block.
 *                Không có caller trong .c này — INFERRED: gọi từ vft/đơn vị
 *                TEE 03..06.
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void *FUN_1403ebbb0(void *param_1, uint param_2)
{
    FUN_14030e8b0(reinterpret_cast<longlong *>(
        reinterpret_cast<char *>(param_1) + 0x48));
    clearMsvcStringAt(reinterpret_cast<char *>(param_1) + 0x28);
    FUN_1403ea7b0(reinterpret_cast<longlong>(param_1)); /* 2 cặp shared_ptr */
    if ((param_2 & 1) != 0) {
        FUN_140e3676c(param_1);
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403ebc50 | MOBILeditForensic.exe.c:637841 | FUN_1403ebc50]
 * Reconstructed: deleting-dtor thunk — chỉ nhả 2 cặp shared_ptr
 *                (FUN_1403ea7b0) + free block. Không có caller trong .c này
 *                — INFERRED: gọi từ vft/đơn vị TEE 03..06.
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void *FUN_1403ebc50(void *param_1, uint param_2)
{
    FUN_1403ea7b0(reinterpret_cast<longlong>(param_1)); /* 2 cặp shared_ptr */
    if ((param_2 & 1) != 0) {
        FUN_140e3676c(param_1);
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403ebc90 | MOBILeditForensic.exe.c:637853 | FUN_1403ebc90]
 * Reconstructed: deleting-dtor thunk — reset QByteArray tại +0x88 (Ghidra:
 *                QByteArray::~QByteArray — assignment idiom `= QByteArray()`,
 *                precedent AndroidDecryptPlatform.cpp:216), clear MsvcString
 *                tại +0x60 (qua FUN_1403ea740(param_1+0x58) — string base
 *                arg+0x08), destroy 2 vector<T*> (+0x40/+0x28),
 *                FUN_1403ea7b0, free block. Không có caller trong .c này —
 *                INFERRED: gọi từ vft/đơn vị TEE 03..06.
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void *FUN_1403ebc90(void *param_1, uint param_2)
{
    *reinterpret_cast<QByteArray *>(
        reinterpret_cast<char *>(param_1) + 0x88) = QByteArray();
    FUN_1403ea740(reinterpret_cast<longlong>(param_1) + 0x58); /* string +0x60 */
    FUN_1403ea600(reinterpret_cast<longlong *>(
        reinterpret_cast<char *>(param_1) + 0x40));   /* vector<T*> #1 */
    FUN_1403ea6a0(reinterpret_cast<longlong *>(
        reinterpret_cast<char *>(param_1) + 0x28));   /* vector<T*> #2 */
    FUN_1403ea7b0(reinterpret_cast<longlong>(param_1)); /* 2 cặp shared_ptr */
    if ((param_2 & 1) != 0) {
        FUN_140e3676c(param_1);
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403ebcf0 | MOBILeditForensic.exe.c:637869 | FUN_1403ebcf0]
 * Reconstructed: giống FUN_1403ebc50 (deleting-dtor thunk — FUN_1403ea7b0 +
 *                free block); Ghidra phát sinh 2 bản riêng cho 2 lớp khác
 *                nhau (ICF không gộp vì khác vft). Không có caller trong .c
 *                này — INFERRED: gọi từ vft/đơn vị TEE 03..06.
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void *FUN_1403ebcf0(void *param_1, uint param_2)
{
    FUN_1403ea7b0(reinterpret_cast<longlong>(param_1)); /* 2 cặp shared_ptr */
    if ((param_2 & 1) != 0) {
        FUN_140e3676c(param_1);
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403ebd30 | MOBILeditForensic.exe.c:637881 | FUN_1403ebd30]
 * Reconstructed: deleting-dtor thunk — release obj tại +0x38 qua vft[0]
 *                (obj, 1) (Ghidra: `(**(code **)*puVar4)(puVar4,1)` —
 *                releasing-dtor có flags, idiom FUN_1403ea600), rồi release
 *                ctrl shared_ptr tại +0x30 (Ghidra inline _Uses--/_Weak-- =
 *                releaseControlBlock), FUN_1403ea7b0, free block. Không có
 *                caller trong .c này — INFERRED: gọi từ vft/đơn vị 03..06.
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void *FUN_1403ebd30(void *param_1, uint param_2)
{
    undefined8 *puVar4 = reinterpret_cast<undefined8 *>(
        *reinterpret_cast<undefined8 **>(
            reinterpret_cast<char *>(param_1) + 0x38));
    if (puVar4 != nullptr) {
        void ***vftSlot = reinterpret_cast<void ***>(puVar4);
        void (*vt0)(void *, uint32_t) =
            reinterpret_cast<void (*)(void *, uint32_t)>((*vftSlot)[0]);
        vt0(puVar4, 1);
    }
    releaseControlBlock(reinterpret_cast<undefined8 *>(
        *reinterpret_cast<undefined8 *>(
            reinterpret_cast<char *>(param_1) + 0x30)));
    FUN_1403ea7b0(reinterpret_cast<longlong>(param_1)); /* 2 cặp shared_ptr */
    if ((param_2 & 1) != 0) {
        FUN_140e3676c(param_1);
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403ebdd0 | MOBILeditForensic.exe.c:637923 | FUN_1403ebdd0]
 * Reconstructed: vector<Blob6Strings> splice/replace — destroy các phần tử
 *                [begin,end) stride 0xC0 B qua FUN_1403ea9f0, free block
 *                (size = (cap_end - begin)/0xC0*0xC0 — làm tròn bội 0xC0;
 *                cap > 0xFFF → header word tại data-8, gap check 0x1F →
 *                _invalid_parameter_noinfo), rồi gán vec = {newBegin,
 *                count*0xC0 + newBegin, capCount*0xC0 + newBegin}.
 *                Ghidra: param_2 = newBegin, param_3 = count, param_4 =
 *                capCount. EVIDENCE callers: .c:108 (FUN_1403e90e0), .c:322
 *                (FUN_1403e91a0) — replace block mới cho vector.
 * Original unit: AndroidDecrypt.cpp (không logger)
 * ============================================================================ */
void FUN_1403ebdd0(MsvcStdVectorBytes *vec, void *newBlock,
                   uint64_t newSize, uint64_t newCap)
{
    uint8_t *begin = vec->begin;
    if (begin != nullptr) {
        uint8_t *end = vec->end;
        for (uint8_t *cur = begin; cur != end; cur += 0xc0) {  /* +0xC0 B */
            FUN_1403ea9f0(reinterpret_cast<longlong *>(cur));
        }
        /* Ghidra: free block — size = (cap_end - begin)/0xC0*0xC0 */
        char *raw = reinterpret_cast<char *>(begin);
        char *freed = raw;
        const uint64_t bytes = (reinterpret_cast<uint64_t>(vec->cap_end) -
                                reinterpret_cast<uint64_t>(begin)) / 0xc0 * 0xc0;
        if ((0xfff < bytes) &&
            (freed = *reinterpret_cast<char **>(
                 reinterpret_cast<longlong>(raw) - 8),
             0x1f < static_cast<uint64_t>(
                 reinterpret_cast<longlong>(raw) +
                 (-8 - reinterpret_cast<longlong>(freed))))) {
            _invalid_parameter_noinfo_noreturn();
            /* WARNING: Subroutine does not return */
        }
        FUN_140e3676c(freed);
    }
    vec->begin = reinterpret_cast<uint8_t *>(newBlock);
    vec->end = reinterpret_cast<uint8_t *>(
        static_cast<uint64_t>(newSize) * 0xc0 +
        reinterpret_cast<uint64_t>(newBlock));
    vec->cap_end = reinterpret_cast<uint8_t *>(
        static_cast<uint64_t>(newCap) * 0xc0 +
        reinterpret_cast<uint64_t>(newBlock));
}

/* ============================================================================
 * [VA: 0x1403ebeb0 | MOBILeditForensic.exe.c:637955 | FUN_1403ebeb0]
 * Reconstructed: releasing-dtor thunk (COMDAT ×11: FUN_1403ebeb0/ebed0/
 *                ebef0/ebf10/ebf30/ebf50/ebf70/ebf90/ebfb0/ebfd0/ebff0 —
 *                11 bản sao giống hệt, MSVC ICF) — null-check param_1 rồi
 *                gọi vft[2](param_1, 1) (Ghidra: `(**(code **)(*param_1 +
 *                0x10))(param_1,1)` — vft = word@+0x00; slot 2 tại byte
 *                +0x10). INFERRED: releasing-dtor cho sub-object (flag 1)
 *                của 11 lớp con; không caller trong .c này.
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
void FUN_1403ebeb0(longlong *param_1)
{
    if (param_1 != nullptr) {
        void ***vftSlot = reinterpret_cast<void ***>(param_1);
        void (*vt2)(void *, uint32_t) =
            reinterpret_cast<void (*)(void *, uint32_t)>((*vftSlot)[2]);
        vt2(param_1, 1);
    }
}

/* ============================================================================
 * [VA: 0x1403ebed0 | MOBILeditForensic.exe.c:637969 | FUN_1403ebed0]
 * Reconstructed: giống FUN_1403ebeb0 (COMDAT ×11 — releasing-dtor thunk
 *                vft[2](param_1,1)).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
void FUN_1403ebed0(longlong *param_1)
{
    if (param_1 != nullptr) {
        void ***vftSlot = reinterpret_cast<void ***>(param_1);
        void (*vt2)(void *, uint32_t) =
            reinterpret_cast<void (*)(void *, uint32_t)>((*vftSlot)[2]);
        vt2(param_1, 1);
    }
}

/* ============================================================================
 * [VA: 0x1403ebef0 | MOBILeditForensic.exe.c:637983 | FUN_1403ebef0]
 * Reconstructed: giống FUN_1403ebeb0 (COMDAT ×11 — releasing-dtor thunk
 *                vft[2](param_1,1)).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
void FUN_1403ebef0(longlong *param_1)
{
    if (param_1 != nullptr) {
        void ***vftSlot = reinterpret_cast<void ***>(param_1);
        void (*vt2)(void *, uint32_t) =
            reinterpret_cast<void (*)(void *, uint32_t)>((*vftSlot)[2]);
        vt2(param_1, 1);
    }
}

/* ============================================================================
 * [VA: 0x1403ebf10 | MOBILeditForensic.exe.c:637997 | FUN_1403ebf10]
 * Reconstructed: giống FUN_1403ebeb0 (COMDAT ×11 — releasing-dtor thunk
 *                vft[2](param_1,1)).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
void FUN_1403ebf10(longlong *param_1)
{
    if (param_1 != nullptr) {
        void ***vftSlot = reinterpret_cast<void ***>(param_1);
        void (*vt2)(void *, uint32_t) =
            reinterpret_cast<void (*)(void *, uint32_t)>((*vftSlot)[2]);
        vt2(param_1, 1);
    }
}

/* ============================================================================
 * [VA: 0x1403ebf30 | MOBILeditForensic.exe.c:638011 | FUN_1403ebf30]
 * Reconstructed: giống FUN_1403ebeb0 (COMDAT ×11 — releasing-dtor thunk
 *                vft[2](param_1,1)).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
void FUN_1403ebf30(longlong *param_1)
{
    if (param_1 != nullptr) {
        void ***vftSlot = reinterpret_cast<void ***>(param_1);
        void (*vt2)(void *, uint32_t) =
            reinterpret_cast<void (*)(void *, uint32_t)>((*vftSlot)[2]);
        vt2(param_1, 1);
    }
}

/* ============================================================================
 * [VA: 0x1403ebf50 | MOBILeditForensic.exe.c:638025 | FUN_1403ebf50]
 * Reconstructed: giống FUN_1403ebeb0 (COMDAT ×11 — releasing-dtor thunk
 *                vft[2](param_1,1)).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
void FUN_1403ebf50(longlong *param_1)
{
    if (param_1 != nullptr) {
        void ***vftSlot = reinterpret_cast<void ***>(param_1);
        void (*vt2)(void *, uint32_t) =
            reinterpret_cast<void (*)(void *, uint32_t)>((*vftSlot)[2]);
        vt2(param_1, 1);
    }
}

/* ============================================================================
 * [VA: 0x1403ebf70 | MOBILeditForensic.exe.c:638039 | FUN_1403ebf70]
 * Reconstructed: giống FUN_1403ebeb0 (COMDAT ×11 — releasing-dtor thunk
 *                vft[2](param_1,1)).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
void FUN_1403ebf70(longlong *param_1)
{
    if (param_1 != nullptr) {
        void ***vftSlot = reinterpret_cast<void ***>(param_1);
        void (*vt2)(void *, uint32_t) =
            reinterpret_cast<void (*)(void *, uint32_t)>((*vftSlot)[2]);
        vt2(param_1, 1);
    }
}

/* ============================================================================
 * [VA: 0x1403ebf90 | MOBILeditForensic.exe.c:638053 | FUN_1403ebf90]
 * Reconstructed: giống FUN_1403ebeb0 (COMDAT ×11 — releasing-dtor thunk
 *                vft[2](param_1,1)).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
void FUN_1403ebf90(longlong *param_1)
{
    if (param_1 != nullptr) {
        void ***vftSlot = reinterpret_cast<void ***>(param_1);
        void (*vt2)(void *, uint32_t) =
            reinterpret_cast<void (*)(void *, uint32_t)>((*vftSlot)[2]);
        vt2(param_1, 1);
    }
}

/* ============================================================================
 * [VA: 0x1403ebfb0 | MOBILeditForensic.exe.c:638067 | FUN_1403ebfb0]
 * Reconstructed: giống FUN_1403ebeb0 (COMDAT ×11 — releasing-dtor thunk
 *                vft[2](param_1,1)).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
void FUN_1403ebfb0(longlong *param_1)
{
    if (param_1 != nullptr) {
        void ***vftSlot = reinterpret_cast<void ***>(param_1);
        void (*vt2)(void *, uint32_t) =
            reinterpret_cast<void (*)(void *, uint32_t)>((*vftSlot)[2]);
        vt2(param_1, 1);
    }
}

/* ============================================================================
 * [VA: 0x1403ebfd0 | MOBILeditForensic.exe.c:638081 | FUN_1403ebfd0]
 * Reconstructed: giống FUN_1403ebeb0 (COMDAT ×11 — releasing-dtor thunk
 *                vft[2](param_1,1)).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
void FUN_1403ebfd0(longlong *param_1)
{
    if (param_1 != nullptr) {
        void ***vftSlot = reinterpret_cast<void ***>(param_1);
        void (*vt2)(void *, uint32_t) =
            reinterpret_cast<void (*)(void *, uint32_t)>((*vftSlot)[2]);
        vt2(param_1, 1);
    }
}

/* ============================================================================
 * [VA: 0x1403ebff0 | MOBILeditForensic.exe.c:638095 | FUN_1403ebff0]
 * Reconstructed: giống FUN_1403ebeb0 (COMDAT ×11 — releasing-dtor thunk
 *                vft[2](param_1,1)).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
void FUN_1403ebff0(longlong *param_1)
{
    if (param_1 != nullptr) {
        void ***vftSlot = reinterpret_cast<void ***>(param_1);
        void (*vt2)(void *, uint32_t) =
            reinterpret_cast<void (*)(void *, uint32_t)>((*vftSlot)[2]);
        vt2(param_1, 1);
    }
}

/* ============================================================================
 * [VA: 0x1403ec010 | MOBILeditForensic.exe.c:638109 | FUN_1403ec010]
 * Reconstructed: deleting-dtor thunk (COMDAT ×9: FUN_1403ec010/ec020/
 *                ec030/ec140/ec150/ec160/ec170/ec180/ec190 — 9 bản sao
 *                giống hệt) — word@(+0x10) = vft pointer; gọi vft[0]
 *                (this+0x10, 0) (Ghidra: `(*(code *)**(undefined8 **)(param_1
 *                + 0x10))(param_1 + 0x10,0)` — flag 0, không null-check).
 *                INFERRED: sub-object tại +0x10 của 9 lớp con; không
 *                caller trong .c này.
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
void FUN_1403ec010(longlong param_1)
{
    undefined8 *vft = *reinterpret_cast<undefined8 **>(
        reinterpret_cast<char *>(param_1) + 0x10);
    void (*vt0)(void *, uint32_t) =
        reinterpret_cast<void (*)(void *, uint32_t)>(
            *reinterpret_cast<undefined8 *>(vft));
    vt0(reinterpret_cast<char *>(param_1) + 0x10, 0);
}

/* ============================================================================
 * [VA: 0x1403ec020 | MOBILeditForensic.exe.c:638120 | FUN_1403ec020]
 * Reconstructed: giống FUN_1403ec010 (COMDAT ×9 — deleting-dtor thunk
 *                vft[0](this+0x10, 0)).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
void FUN_1403ec020(longlong param_1)
{
    undefined8 *vft = *reinterpret_cast<undefined8 **>(
        reinterpret_cast<char *>(param_1) + 0x10);
    void (*vt0)(void *, uint32_t) =
        reinterpret_cast<void (*)(void *, uint32_t)>(
            *reinterpret_cast<undefined8 *>(vft));
    vt0(reinterpret_cast<char *>(param_1) + 0x10, 0);
}

/* ============================================================================
 * [VA: 0x1403ec030 | MOBILeditForensic.exe.c:638131 | FUN_1403ec030]
 * Reconstructed: giống FUN_1403ec010 (COMDAT ×9 — deleting-dtor thunk
 *                vft[0](this+0x10, 0)).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
void FUN_1403ec030(longlong param_1)
{
    undefined8 *vft = *reinterpret_cast<undefined8 **>(
        reinterpret_cast<char *>(param_1) + 0x10);
    void (*vt0)(void *, uint32_t) =
        reinterpret_cast<void (*)(void *, uint32_t)>(
            *reinterpret_cast<undefined8 *>(vft));
    vt0(reinterpret_cast<char *>(param_1) + 0x10, 0);
}

/* ============================================================================
 * [VA: 0x1403ec040 | MOBILeditForensic.exe.c:638142 | FUN_1403ec040]
 * Reconstructed: releasing-dtor — release control block std::shared_ptr tại
 *                +0x18 (Ghidra: plVar4 = *(longlong **)(param_1 + 0x18);
 *                _Uses-- (ctrl+0x08); old==1 → vft[0]; _Weak-- (ctrl+0xC);
 *                old==1 → vft[1]) = releaseControlBlock helper (null-check
 *                đã gấp vào helper). Không free block. INFERRED: releasing-
 *                dtor của sub-object sở hữu shared_ptr tại +0x18; không
 *                caller trong .c này.
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * ============================================================================ */
void FUN_1403ec040(longlong param_1)
{
    releaseControlBlock(reinterpret_cast<undefined8 *>(
        *reinterpret_cast<undefined8 *>(
            reinterpret_cast<char *>(param_1) + 0x18)));
}

/* ============================================================================
 * [VA: 0x1403ec090 | MOBILeditForensic.exe.c:638175 | FUN_1403ec090]
 * Reconstructed: releasing-dtor cho lớp sở hữu {QMap@+0x10, weak-ctrl@+0x20,
 *                QHashData@+0x28}:
 *  (1) +0x28 → P: refcount-like int tại P+0x10 (0 / -1 sentinel / dec —
 *      idiom shared-ctrl); old==1 (hoặc P+0x10 == 0 sẵn) → QHashData::
 *      free_helper(P, LAB_1403edd00) — destroy node chain.
 *  (2) +0x20 → ctrl: CHỈ nhả _Weak (ctrl+0xC dec; old==1 → ctrl vft[1]()
 *      — Ghidra hiển thị () không arg). Không _Uses/vft[0] → weak-release.
 *  (3) +0x10 → QMapDataBase* D: refcount D+0x00 (0/-1/dec idiom); old==1 →
 *      FUN_1403eddf0(D->root) (destroy node chain) + QMapDataBase::freeTree
 *      (D, D->root, 8) + QMapDataBase::freeData(D).
 * INFERRED: dtor cho lớp chứa QMap<uint, ...> + QHash + weak_ptr; không
 * caller trong .c này.
 * Original unit: AndroidDecrypt.cpp (dtor không logger — §4.3)
 * Ghidra: param_1 = longlong (BYTE offset); LAB_1403ec0cf fold.
 * ============================================================================ */
void FUN_1403ec090(longlong param_1)
{
    /* ---- (1) QHashData tại +0x28: refcount-like tại P+0x10 ---- */
    undefined8 *hashData = reinterpret_cast<undefined8 *>(
        *reinterpret_cast<undefined8 *>(
            reinterpret_cast<char *>(param_1) + 0x28));
    int *hashRef = reinterpret_cast<int *>(
        reinterpret_cast<char *>(hashData) + 0x10);
    if (*hashRef != 0) {
        if (*hashRef == -1) goto LAB_1403ec0cf;   /* shared-null sentinel */
        const int oldValue = *hashRef;              /* Ghidra: LOCK/UNLOCK */
        *hashRef = oldValue - 1;
        if (oldValue != 1) goto LAB_1403ec0cf;
    }
    QHashData_free_helper(reinterpret_cast<QHashData *>(hashData),
                          &LAB_1403edd00);
LAB_1403ec0cf:
    /* ---- (2) ctrl tại +0x20: CHỈ nhả _Weak ---- */
    undefined8 *ctrl = reinterpret_cast<undefined8 *>(
        *reinterpret_cast<undefined8 *>(
            reinterpret_cast<char *>(param_1) + 0x20));
    if (ctrl != nullptr) {
        if (atomicDecAndTestOld(ctrl, 0x0C) == 1) { /* QAtomicInt _Weak */
            void (*vt1)(void) = reinterpret_cast<void (*)(void)>(
                (*reinterpret_cast<void ***>(ctrl))[1]);
            vt1();   /* Ghidra: (**(code **)(*plVar3 + 8))(); — không arg */
        }
    }
    /* ---- (3) QMapDataBase tại +0x10: refcount D+0x00 ---- */
    undefined8 *mapDataWord = *reinterpret_cast<undefined8 **>(
        reinterpret_cast<char *>(param_1) + 0x10);
    int *mapRef = reinterpret_cast<int *>(mapDataWord);
    if (*mapRef != 0) {
        if (*mapRef == -1) return;                 /* shared-null sentinel */
        const int oldValue = *mapRef;
        *mapRef = oldValue - 1;
        if (oldValue != 1) return;
    }
    QMapDataBase *mapData = reinterpret_cast<QMapDataBase *>(mapDataWord);
    QMapNodeBase *root = reinterpret_cast<QMapNodeBase *>(
        *reinterpret_cast<undefined8 *>(
            reinterpret_cast<char *>(mapData) + 0x10));
    if (root != nullptr) {
        FUN_1403eddf0(reinterpret_cast<longlong>(root));
        QMapDataBase_freeTree(mapData, root, 8);
    }
    QMapDataBase_freeData(mapData);
}

/* ============================================================================
 * [VA: 0x1403ec140 | MOBILeditForensic.exe.c:638230 | FUN_1403ec140]
 * Reconstructed: giống FUN_1403ec010 (COMDAT ×9 — deleting-dtor thunk
 *                vft[0](this+0x10, 0)).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
void FUN_1403ec140(longlong param_1)
{
    undefined8 *vft = *reinterpret_cast<undefined8 **>(
        reinterpret_cast<char *>(param_1) + 0x10);
    void (*vt0)(void *, uint32_t) =
        reinterpret_cast<void (*)(void *, uint32_t)>(
            *reinterpret_cast<undefined8 *>(vft));
    vt0(reinterpret_cast<char *>(param_1) + 0x10, 0);
}

/* ============================================================================
 * [VA: 0x1403ec150 | MOBILeditForensic.exe.c:638241 | FUN_1403ec150]
 * Reconstructed: giống FUN_1403ec010 (COMDAT ×9 — deleting-dtor thunk
 *                vft[0](this+0x10, 0)).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
void FUN_1403ec150(longlong param_1)
{
    undefined8 *vft = *reinterpret_cast<undefined8 **>(
        reinterpret_cast<char *>(param_1) + 0x10);
    void (*vt0)(void *, uint32_t) =
        reinterpret_cast<void (*)(void *, uint32_t)>(
            *reinterpret_cast<undefined8 *>(vft));
    vt0(reinterpret_cast<char *>(param_1) + 0x10, 0);
}

/* ============================================================================
 * [VA: 0x1403ec160 | MOBILeditForensic.exe.c:638252 | FUN_1403ec160]
 * Reconstructed: giống FUN_1403ec010 (COMDAT ×9 — deleting-dtor thunk
 *                vft[0](this+0x10, 0)).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
void FUN_1403ec160(longlong param_1)
{
    undefined8 *vft = *reinterpret_cast<undefined8 **>(
        reinterpret_cast<char *>(param_1) + 0x10);
    void (*vt0)(void *, uint32_t) =
        reinterpret_cast<void (*)(void *, uint32_t)>(
            *reinterpret_cast<undefined8 *>(vft));
    vt0(reinterpret_cast<char *>(param_1) + 0x10, 0);
}

/* ============================================================================
 * [VA: 0x1403ec170 | MOBILeditForensic.exe.c:638263 | FUN_1403ec170]
 * Reconstructed: giống FUN_1403ec010 (COMDAT ×9 — deleting-dtor thunk
 *                vft[0](this+0x10, 0)).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
void FUN_1403ec170(longlong param_1)
{
    undefined8 *vft = *reinterpret_cast<undefined8 **>(
        reinterpret_cast<char *>(param_1) + 0x10);
    void (*vt0)(void *, uint32_t) =
        reinterpret_cast<void (*)(void *, uint32_t)>(
            *reinterpret_cast<undefined8 *>(vft));
    vt0(reinterpret_cast<char *>(param_1) + 0x10, 0);
}

/* ============================================================================
 * [VA: 0x1403ec180 | MOBILeditForensic.exe.c:638274 | FUN_1403ec180]
 * Reconstructed: giống FUN_1403ec010 (COMDAT ×9 — deleting-dtor thunk
 *                vft[0](this+0x10, 0)).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
void FUN_1403ec180(longlong param_1)
{
    undefined8 *vft = *reinterpret_cast<undefined8 **>(
        reinterpret_cast<char *>(param_1) + 0x10);
    void (*vt0)(void *, uint32_t) =
        reinterpret_cast<void (*)(void *, uint32_t)>(
            *reinterpret_cast<undefined8 *>(vft));
    vt0(reinterpret_cast<char *>(param_1) + 0x10, 0);
}

/* ============================================================================
 * [VA: 0x1403ec190 | MOBILeditForensic.exe.c:638285 | FUN_1403ec190]
 * Reconstructed: giống FUN_1403ec010 (COMDAT ×9 — deleting-dtor thunk
 *                vft[0](this+0x10, 0)).
 * Original unit: AndroidDecrypt.cpp (thunk không logger)
 * ============================================================================ */
void FUN_1403ec190(longlong param_1)
{
    undefined8 *vft = *reinterpret_cast<undefined8 **>(
        reinterpret_cast<char *>(param_1) + 0x10);
    void (*vt0)(void *, uint32_t) =
        reinterpret_cast<void (*)(void *, uint32_t)>(
            *reinterpret_cast<undefined8 *>(vft));
    vt0(reinterpret_cast<char *>(param_1) + 0x10, 0);
}

/* ============================================================================
 * [VA: 0x1403ec1a0 | MOBILeditForensic.exe.c:638296 | FUN_1403ec1a0]
 * Reconstructed: throw helper — std::_Xlength_error("vector too long")
 *                (Ghidra: `std::_Xlength_error("vector too long")` — MSVC
 *                STL length_error; noreturn). INFERRED: throw path của
 *                vector resize (capacity overflow) cho vector<Blob6Strings>.
 * Original unit: AndroidDecrypt.cpp (throw helper — noreturn)
 * ============================================================================ */
void FUN_1403ec1a0(void)
{
    std__Xlength_error("vector too long");
    /* WARNING: Subroutine does not return */
}

/* ============================================================================
 * [VA: 0x1403ec1c0 | MOBILeditForensic.exe.c:638305 | FUN_1403ec1c0]
 * Reconstructed: acquire-reference + dispatch — (1) nếu ctrl tại +0x30 khác
 *                null → LOCK(); _Uses++ (ctrl+0x08); UNLOCK() (shared_ptr
 *                use-increment — idiom atomicIncUses); (2) build cặp stack
 *                local_18/uStack_10 = {obj@+0x28, ctrl@+0x30} (shared_ptr
 *                copy); (3) FUN_140443c20(this+0x38, &pair, param_3,
 *                param_4) → bool; (4) nếu true → FUN_140440a10(*(this+0x38),
 *                param_2, param_3, param_4, param_5, param_6, param_7).
 *                INFERRED: dispatch operation qua delegate tại +0x38
 *                (FUN_14044xxxx = đơn vị khác — UNKNOWN).
 * Original unit: AndroidDecrypt.cpp (không logger)
 * ============================================================================ */
void FUN_1403ec1c0(longlong param_1, uint param_2, longlong **param_3,
                   uint *param_4, longlong *param_5, undefined8 param_6,
                   longlong param_7)
{
    undefined8 *ctrl = reinterpret_cast<undefined8 *>(
        *reinterpret_cast<undefined8 *>(
            reinterpret_cast<char *>(param_1) + 0x30));
    if (ctrl != nullptr) {
        /* Ghidra: LOCK(); *piVar1 = *piVar1 + 1; UNLOCK() — _Uses++ */
        atomicIncUses(reinterpret_cast<void *>(ctrl));
    }
    undefined8 local_18 = *reinterpret_cast<undefined8 *>(
        reinterpret_cast<char *>(param_1) + 0x28);
    undefined8 uStack_10 = *reinterpret_cast<undefined8 *>(
        reinterpret_cast<char *>(param_1) + 0x30);
    bool bVar2 = FUN_140443c20(
        reinterpret_cast<longlong *>(
            reinterpret_cast<char *>(param_1) + 0x38),
        &local_18, reinterpret_cast<longlong *>(param_3),
        reinterpret_cast<longlong *>(param_4));
    if (bVar2) {
        FUN_140440a10(reinterpret_cast<undefined8 *>(
            *reinterpret_cast<undefined8 *>(
                reinterpret_cast<char *>(param_1) + 0x38)),
            static_cast<longlong>(param_2),
            reinterpret_cast<longlong *>(param_3),
            reinterpret_cast<longlong *>(param_4), param_5, param_6, param_7);
    }
}

/* ============================================================================
 * [VA: 0x1403ec270 | MOBILeditForensic.exe.c:638331 | FUN_1403ec270]
 * Reconstructed: giống FUN_1403ec1c0 (acquire-reference + dispatch) —
 *                khác: 6 tham số; FUN_140440a10 nhận a2 = 0 literal rồi
 *                param_2..param_6 (Ghidra: `FUN_140440a10(*(this+0x38), 0,
 *                param_2, param_3, param_4, param_5, param_6)`).
 * Original unit: AndroidDecrypt.cpp (không logger)
 * ============================================================================ */
void FUN_1403ec270(longlong param_1, longlong **param_2, uint *param_3,
                   longlong *param_4, undefined8 param_5, longlong param_6)
{
    undefined8 *ctrl = reinterpret_cast<undefined8 *>(
        *reinterpret_cast<undefined8 *>(
            reinterpret_cast<char *>(param_1) + 0x30));
    if (ctrl != nullptr) {
        /* Ghidra: LOCK(); *piVar1 = *piVar1 + 1; UNLOCK() — _Uses++ */
        atomicIncUses(reinterpret_cast<void *>(ctrl));
    }
    undefined8 local_18 = *reinterpret_cast<undefined8 *>(
        reinterpret_cast<char *>(param_1) + 0x28);
    undefined8 uStack_10 = *reinterpret_cast<undefined8 *>(
        reinterpret_cast<char *>(param_1) + 0x30);
    bool bVar2 = FUN_140443c20(
        reinterpret_cast<longlong *>(
            reinterpret_cast<char *>(param_1) + 0x38),
        &local_18, reinterpret_cast<longlong *>(param_3),
        reinterpret_cast<longlong *>(param_4));
    if (bVar2) {
        FUN_140440a10(reinterpret_cast<undefined8 *>(
            *reinterpret_cast<undefined8 *>(
                reinterpret_cast<char *>(param_1) + 0x38)),
            0,   /* Ghidra: a2 = 0 literal */
            reinterpret_cast<longlong *>(param_2),
            reinterpret_cast<longlong *>(param_3),
            reinterpret_cast<longlong *>(param_4), param_5, param_6);
    }
}

/* ============================================================================
 * [VA: 0x1403ec310 | MOBILeditForensic.exe.c:638357 | FUN_1403ec310]
 * Reconstructed: (1) MSVC CRT TLS-init guard (idiom _Init_thread_footer —
 *                Ghidra symbols ThreadLocalStoragePointer/_tls_index/
 *                DAT_143665f70/DAT_143665dd0/FUN_140e3681c/FUN_140413410/
 *                atexit(&LAB_1418c40d0)/_Init_thread_footer); (2) QMap
 *                lower-bound value lookup: descend BST từ root (D->root
 *                tại data+0x10) tìm hint = node cuối có key >= target
 *                (key tại node+0x18; rẽ trái khi key >= target); nếu hint
 *                hợp lệ (hint != null, hint.key <= target, hint != header
 *                node data+0x08) → trả value slot (hint+0x20); ngược lại trả
 *                sentinel &DAT_143665dd0 ("empty value" mặc định).
 *                INFERRED: QMap<uint, ...>::value(key) — trả con trỏ value
 *                hoặc default sentinel. EVIDENCE: node layout +0x08 left/
 *                +0x10 right/+0x18 key/+0x20 value (eb550/edc40).
 * Original unit: AndroidDecrypt.cpp (không logger)
 * ============================================================================ */
undefined *FUN_1403ec310(longlong *param_1, uint param_2)
{
    /* ---- (1) MSVC CRT TLS-init guard ---- */
    /* Ghidra: *(int *)(*(longlong *)((longlong)ThreadLocalStoragePointer
     * + (ulonglong)_tls_index * 8) + 0x74) < DAT_143665f70 */
    int *tlsGuard = reinterpret_cast<int *>(
        reinterpret_cast<char *>(
            *reinterpret_cast<longlong *>(
                reinterpret_cast<char *>(ThreadLocalStoragePointer) +
                static_cast<ulonglong>(_tls_index) * 8)) + 0x74);
    if (*tlsGuard < DAT_143665f70) {
        FUN_140e3681c(&DAT_143665f70);
        if (DAT_143665f70 == -1) {
            FUN_140413410(reinterpret_cast<undefined4 *>(&DAT_143665dd0));
            atexit(reinterpret_cast<_func_5014>(&LAB_1418c40d0));
            _Init_thread_footer(reinterpret_cast<int *>(&DAT_143665f70));
        }
    }
    /* ---- (2) QMap lower-bound value lookup ---- */
    /* Ghidra: lVar2 = *(longlong *)(*param_1 + 0x10) — root tại data+0x10 */
    longlong lVar2 = *reinterpret_cast<longlong *>(
        reinterpret_cast<char *>(*param_1) + 0x10);
    undefined *puVar4 = reinterpret_cast<undefined *>(&DAT_143665dd0);
    if (lVar2 != 0) {
        longlong lVar1 = 0;      /* hint node */
        longlong lVar3;
        do {
            if (*reinterpret_cast<uint *>(
                    reinterpret_cast<char *>(lVar2) + 0x18) < param_2) {
                lVar3 = *reinterpret_cast<longlong *>(
                    reinterpret_cast<char *>(lVar2) + 0x10);   /* right */
            }
            else {
                lVar3 = *reinterpret_cast<longlong *>(
                    reinterpret_cast<char *>(lVar2) + 0x08);    /* left */
                lVar1 = lVar2;                                  /* hint */
            }
            lVar2 = lVar3;
        } while (lVar3 != 0);
        if ((lVar1 != 0) &&
            (*reinterpret_cast<uint *>(
                reinterpret_cast<char *>(lVar1) + 0x18) <= param_2) &&
            (lVar1 != *param_1 + 8)) {   /* hint != header node (data+0x08) */
            puVar4 = reinterpret_cast<undefined *>(lVar1 + 0x20);  /* value slot */
        }
    }
    return puVar4;
}

/* ---- ext khai báo (vùng append 0x1403ec3e0.. — hàm ngoài tập carved:
 * đơn vị Operations FUN_14044xxxx/FUN_14045xxxx, engine FUN_14041xxxx,
 * handle FUN_14019xxxx, MSVC CRT / Qt5) + forward declaration FUN_1403efa70
 * (định nghĩa .c:5989 — cùng tệp, chunk 4) ---- */

/* Ghidra: QMapNodeBase::Color enum — 4 byte (0 = black, 1 = red). FUN_1403ecea0
 * dùng Color* arithmetic (+2 = left @+0x08, +4 = right @+0x10, +6 = key @+0x18,
 * +8 = value @+0x20) — sizeof(Color) = 4. */
typedef int Color;

void   QMapNodeBase_setColor(QMapNodeBase *node, int color);
                                                 /* Ghidra: QMapNodeBase::setColor
                                                  * — FUN_1403ecea0 .c:3700 */
void   QMapNodeBase_setParent(QMapNodeBase *child, QMapNodeBase *parent);
                                                 /* Ghidra: QMapNodeBase::setParent
                                                  * — FUN_1403ecea0 .c:3707/3712 */
extern void *const shared_null_exref;
                                                 /* Ghidra: _S_null control block
                                                  * của std::shared_ptr<_Empty> —
                                                  * finalBlock[0] FUN_1403ecf60
                                                  * .c:4302 */
longlong FUN_14019fd10(longlong *pair);           /* ext: engine handle — UNKNOWN */
void   FUN_14019d4a0(longlong handle);            /* ext: release engine handle —
                                                  * UNKNOWN */
void   FUN_1403a7890(longlong handle, longlong *****outPair);
                                                 /* ext: ghi out-pair {obj,ctrl}
                                                  * (16 byte) từ handle — FUN_
                                                  * 1403ecf60 .c:3769 */
int    FUN_1403e8720(longlong *engine);           /* ext: TEE kind (0..9) — UNKNOWN */
void   FUN_1403a0000(longlong *pair);             /* ext: destroy engine pair copy
                                                  * {local_98,pppplStack_90} */
void   FUN_1404154c0(undefined8 *pairSlot, undefined8 *srcPair);
                                                 /* ext: construct managed object
                                                  * tại ctrl block +0x10 (move
                                                  * pair nguồn) — ctrl1 engine */
void   FUN_140417480(undefined8 *pairSlot, undefined8 *srcPair);
                                                 /* ext: như FUN_1404154c0 — ctrl2
                                                  * REE */
undefined8 FUN_140418e30(longlong pairA, longlong pairB);
                                                 /* ext: REE init gate — trả bool;
                                                  * FUN_1403ecf60 .c:4287 */
longlong *FUN_14041a850(longlong *src, longlong *outVec, undefined8 kind,
                        undefined8 *a4);
                                                 /* ext: list entries + scan →
                                                  * vector {begin,end,capEnd}
                                                  * (local_180/178/170) — UNKNOWN */
longlong *FUN_14041a3c0(longlong *srcList, longlong *outVec);
                                                 /* ext: scan dir → vector<string>
                                                  * {begin,end,capEnd}; trả outVec
                                                  * (empty check *p == p[1]) */
void   FUN_1403878f0(undefined8 *out, longlong *in, const char *literal);
                                                 /* ext: build path string tại out
                                                  * (nối literal — UNKNOWN chi
                                                  * tiết) */
undefined8 FUN_14044ffc0(undefined8 *pair, undefined8 *outBlob,
                        undefined8 *path, undefined8 *a4);
                                                 /* ext: build key blob kind 0
                                                  * (Operations) — UNKNOWN */
undefined8 FUN_14044f0f0(undefined8 *pair, undefined8 *outBlob,
                        undefined8 *path, undefined8 *a4);
                                                 /* ext: build key blob kind 1 */
undefined8 FUN_14044f190(undefined8 *pair, longlong *outVec,
                        undefined8 *path, undefined8 *a4);
                                                 /* ext: build vector<Blob6Strings>
                                                  * (kind 2) */
undefined8 FUN_1404524a0(undefined8 *pair, undefined8 *outBlob, uint mode,
                        undefined8 *path);       /* ext: build key blob kind 3
                                                  * (mode = (uint)param_4) */
undefined8 *FUN_14044b9a0(undefined8 *dstPair, undefined8 *srcPair);
                                                 /* ext: move pair {obj,ctrl}
                                                  * (zero nguồn) — định nghĩa
                                                  * Operations .c:14043 */
undefined8 *FUN_140448050(undefined8 *self, undefined8 *pairA, undefined8 *pairB);
                                                 /* ext: CAndroidDecryptOperations
                                                  * ctor — Operations .c:11384 */

/* ---- ext: Qt5 logger (FOLD idiom — STYLE_GUIDE §5; precedent KinibiTee.cpp:69-71;
 * ecf60 trong tệp dùng qWarning/qInfo @3815/3897 nhưng thiếu khai báo) ---- */
/* Qt5 logger qWarning/qCritical/qInfo/qDebug & operator<< provided by qt_ghidra_compat.h */

/* ---- ext: Operations helpers — sig từ call-site FUN_1403ee390 (định nghĩa ở
 * đơn vị khác: CFileBased.cpp / Operations) ---- */
void   FUN_1404508a0(undefined8 *pair, undefined8 ****out, ulonglong userId,
                    undefined8 ****path);         /* ext: Operations — UNKNOWN */
undefined8 *FUN_140450970(undefined8 *holder, undefined8 *outStr,
                         ulonglong userId);       /* ext: CFileBased.cpp:153 —
                                                  * profile key (marker 0x140450970) */
void  **FUN_14044c920(undefined8 *pair, undefined8 *out, longlong *a3,
                     longlong *a4);               /* ext: Operations — UNKNOWN;
                                                  * a4 = (longlong*)(ulonglong)
                                                  * userId (Ghidra cast @4980) */
void  *FUN_14044ede0(undefined8 *pair, ulonglong *out, void *key,
                    void *vec);                   /* ext: Operations — UNKNOWN */
longlong *FUN_14044c680(undefined8 *pair, longlong *out, void *a3,
                        longlong *a4);            /* ext: Operations — UNKNOWN */
void  *FUN_1404548f0(undefined8 *pair, ulonglong *out, longlong *a3,
                    longlong a4, uint *a5);       /* ext: CFileBased — unwrap
                                                  * spblob → fbe key */
ulonglong *FUN_140452ba0(undefined8 *pair, ulonglong *out, longlong blob,
                        longlong a4, void *a5);   /* ext: CFileBased — decrypt
                                                  * vold user key */

/* ---- ext: chunk 2 (edc40..ee390) — helper/data/fwd ---- */
void   FUN_1400ff800(MsvcStdString *dst, const char *src, size_t len);
                                                 /* ext: copy literal vào
                                                  * MsvcString (ee390 "Android FBE
                                                  * credential hash" @src 5053) */
undefined8 FUN_1404184b0(longlong param_1);
                                                 /* ext: INFERRED — big-export
                                                  * .c:672086 (gọi FUN_140418d70
                                                  * bên trong); ee2e0 gọi với
                                                  * param_1[3] */
MsvcStdString *FUN_140305a70(MsvcStdString *str, uint64_t addSize,
                             uint64_t reservedNoise, const char *src,
                             uint64_t srcSize);
                                                 /* ext: MSVC std::string grow+append
                                                  * slow path — verbatim
                                                  * PhysicalCracker.cpp:80-85 */
void   FUN_14030e3d0(MsvcStdString *str, uint64_t n, uint64_t reservedNoise,
                     uint64_t n2, char ch);
                                                 /* ext: grow-fill (str,n,noise,n,ch)
                                                  * — verbatim TrustedCoreTee.cpp:64 */
QMapNodeBase *QMapDataBase_createNode(QMapDataBase *data, int sizeA,
                                     int sizeB, QMapNodeBase *parent,
                                     bool hint);
                                                 /* ext: Ghidra: QMapDataBase::
                                                  * createNode(data, 0x1c0, 8, parent,
                                                  * hint) — underscore convention
                                                  * (@108); sizeA/sizeB INFERRED */
QMapDataBase *QMapDataBase_createData(void);
                                                 /* ext: Ghidra: QMapDataBase::
                                                  * createData() — QMap detach (edee0) */
QMapDataBase *QMapDataBase_recalcMostLeftNode(QMapDataBase *data);
                                                 /* ext: Ghidra: QMapDataBase::
                                                  * recalcMostLeftNode(data) */
struct Data;                                      /* Ghidra: QListData placeholder
                                                 * struct (big-export .c:4946 —
                                                 * "PlaceHolder Structure", sizeof 1);
                                                 * layout: ref@+0x00, N@+0x08,
                                                 * size@+0xC, QString elements@+0x10 */
void   QListData_dispose(Data *list);              /* ext: Ghidra: QListData::dispose
                                                 * — underscore convention */
void   FUN_1403a7950(longlong node);               /* ext: destroy subtree VALUE
                                                 * (left +0x08 / right +0x10) —
                                                 * big-export .c:587696 */
extern undefined DAT_141ce6908;                    /* Ghidra data: static 16 byte
                                                 * (edf70 d2 span — big-export
                                                 * .c:478229) */
extern undefined DAT_8000000000000027;             /* Ghidra data: sentinel max-size
                                                 * (vector growth overflow — ee390
                                                 * @src 5103; big-export .c:22598) */

/* ---- ext: chunk 3 (eed70..ef800) — sig đối chiếu big-export ---- */
undefined8 *FUN_1404552a0(undefined8 *param_1, undefined8 *param_2);
                                                 /* ext: move pair {obj,ctrl} —
                                                  * big-export .c:717558 (cùng
                                                  * idiom 44b9a0) */
undefined8 *FUN_140418100(longlong *param_1, undefined8 *param_2,
                         undefined8 param_3, undefined8 param_4);
                                                 /* ext: big-export .c:671924 —
                                                  * eed70 gọi với engine
                                                  * *(param_1+0x18) + sret vùng
                                                  * local_168 */
ulonglong FUN_140456150(undefined8 *param_1, undefined8 *param_2,
                       undefined4 *param_3);     /* ext: big-export .c:718258 —
                                                 * load FDE password data vào
                                                 * buffer local_c8[44] */
undefined8 FUN_1404552d0(undefined8 *param_1, undefined8 *param_2, int *param_3,
                         longlong *param_4);     /* ext: big-export .c:717574 —
                                                 * decrypt/lookup key */
QVariant *FUN_140415a30(undefined8 *param_1, QVariant *param_2, int param_3);
                                                 /* ext: big-export .c:669975 —
                                                  * fetch QVariant #9 (sret) */
ulonglong FUN_140455f60(undefined8 *param_1, undefined8 *param_2,
                        longlong *param_3);      /* ext: big-export .c:718166 —
                                                 * load FDE encryption info */
undefined8 FUN_1404192c0(undefined8 *param_1, longlong *param_2, int param_3,
                        longlong *param_4, undefined8 *param_5);
                                                 /* ext: big-export .c:672869 —
                                                 * install key (mode 1/2) */
void FUN_1403eae30(longlong param_1);            /* ext: big-export .c:637048 —
                                                 * clear buffer int[44] (local_c8) */
ulonglong FUN_1400f48a0(longlong *param_1);
                                                 /* ext: big-export def .c:82266
                                                  * = void; call-site eed70/ef590/
                                                  * ef800 đọc return → declare
                                                  * ulonglong (INFERRED) */
ulonglong FUN_1404191e0(undefined8 *param_1, longlong *param_2, int param_3,
                        longlong *param_4);      /* ext: big-export .c:672824 —
                                                 * install metadata key (mode 0) */
longlong *FUN_14044deb0(undefined8 param_1, longlong *param_2,
                        undefined8 *param_3);    /* ext: big-export .c:712034 —
                                                 * param_1 là VALUE (undefined8);
                                                 * call-site ef590 truyền
                                                 * &local_98 → cast */
extern undefined *PTR_FUN_141ce6490;             /* Ghidra data — big-export
                                                 * .c:478230: con trỏ gán vào
                                                 * local_e0/local_38 (struct
                                                 * 32 B + vptr + hash) */

/* ---- ext: chunk 4 (efa70..efcc0) — sig đối chiếu big-export ---- */
void   _eh_vector_destructor_iterator_(void *vec, size_t elemSize,
                                      size_t elemCount,
                                      void (*elemDtor)(long long));
                                                 /* ext: MSVC STL vector dtor
                                                  * iterator — big-export
                                                  * .c:2486847 (void __cdecl;
                                                  * param_2/3 = __uint64;
                                                  * param_4 =
                                                  * _func_void_void_ptr =
                                                  * void(*)(void*)) — precedent
                                                  * AndroidBackupCracker.cpp:47 */
undefined8 *FUN_14030de90(longlong *param_1, longlong *param_2,
                          undefined8 *param_3);
                                                 /* ext: vector grow + copy
                                                  * element — big-export def
                                                  * .c:463215 */
longlong *FUN_14044e830(undefined8 *param_1, longlong *param_2);
                                                 /* ext: big-export .c:712496 —
                                                  * efcc0 @src 6234: copy pair
                                                  * {local_498, local_490} từ
                                                  * param_1[5]/[6] */
void   FUN_140416b90(longlong *param_1);         /* ext: big-export .c:670809 —
                                                 * efcc0: destroy gatekeeper
                                                 * hmac key (*(param_1[1]+0x18))
                                                 * khi local_538 & 2 */
undefined4 *FUN_1404153a0(undefined4 *param_1);  /* ext: big-export .c:669645 —
                                                 * efcc0: nhánh (local_538&2)==0 */
undefined8 FUN_140453e30(undefined8 *param_1, longlong param_2,
                        undefined8 param_3, uint *param_4, longlong *param_5,
                        void **param_6);
                                                 /* ext: big-export .c:716575 —
                                                 * efcc0: profile lookup; result
                                                 * → uVar11 */
undefined4 *FUN_140413970(undefined4 *param_1, undefined4 param_2,
                         void **param_3, void **param_4, void **param_5);
                                                 /* ext: big-export .c:668255 —
                                                 * efcc0: key path 5-arg */
undefined4 *FUN_140413530(undefined4 *param_1, undefined4 param_2,
                         void **param_3, void **param_4, void **param_5,
                         void **param_6);
                                                 /* ext: big-export .c:668040 —
                                                 * efcc0: key path 6-arg */
undefined4 *FUN_140413cf0(undefined4 *param_1, undefined4 param_2,
                          undefined8 *param_3, void **param_4, void **param_5,
                          void **param_6, void **param_7);
                                                 /* ext: big-export .c:668455 —
                                                 * efcc0: key path 7-arg */
undefined4 *FUN_1404141c0(undefined4 *param_1, undefined4 param_2,
                          undefined8 *param_3, void **param_4, void **param_5,
                          void **param_6);
                                                 /* ext: big-export .c:668685 —
                                                 * efcc0: key path 6-arg
                                                 * (undefined8* variant) */
undefined4 *FUN_1404145d0(undefined4 *param_1, undefined4 param_2,
                          undefined8 *param_3, void **param_4, void **param_5,
                          void **param_6, void **param_7);
                                                 /* ext: big-export .c:668898 —
                                                 * efcc0: fail path 7-arg */

/* ---- ext: chunk 5 (f0cc0..f17a0) — sig đối chiếu carved src ---- */
ulonglong FUN_140456590(undefined8 *param_1, undefined8 *param_2,
                        undefined8 param_3, undefined8 param_4);
                                                 /* ext: CFullDisk::parseCryptoFooter
                                                  * (src/07 .c:974) — f0cc0
                                                  * validate crypt_mnt_ftr */
ulonglong FUN_1404564a0(undefined8 *param_1, undefined8 *param_2,
                        undefined4 *param_3);
                                                 /* ext: src/07 .c:922 — f0cc0
                                                  * map crypt_mnt_ftr kdf kind */
undefined4 *FUN_140414aa0(undefined4 *param_1, undefined4 param_2,
                          undefined8 *param_3, void **param_4);
                                                 /* ext: src/02 .c:8280 — f0cc0
                                                  * FDE kdf type 1 */
undefined4 *FUN_140414d30(undefined4 *param_1, undefined4 param_2,
                          undefined8 *param_3, void **param_4);
                                                 /* ext: src/02 .c:8441 — f0cc0
                                                  * FDE kdf type 2 */
undefined4 *FUN_140414fc0(undefined4 *param_1, undefined4 param_2,
                          undefined8 *param_3, void **param_4, void **param_5,
                          longlong *param_6);
                                                 /* ext: src/02 .c:8605 — f0cc0
                                                  * FDE kdf type 5 (keymaster RSA) */

/* ---- forward declarations (định nghĩa bên dưới — cùng tệp, chunk 2-3) ---- */
byte   FUN_1403ee390(longlong param_1, undefined8 *param_2, uint param_3,
                     undefined8 ****param_4);      /* ee2e0 gọi @src 4807 trước
                                                 * def @src 4815 */
undefined8 FUN_1403eed70(longlong param_1, undefined8 *param_2,
                        undefined8 param_3, undefined8 param_4);
                                                 /* ee2e0 gọi @src 4801; def
                                                 * @src 5318 (chunk 3) */
ulonglong FUN_1403ef590(longlong param_1, longlong *param_2);
                                                 /* ee390 gọi @src 5250; def
                                                 * @src 5728 (chunk 3) */

/* ---- forward declarations (định nghĩa bên dưới — cùng tệp, chunk 4-5) ---- */
longlong *FUN_1403efa70(longlong *outVec, char flag, longlong *src);
                                                 /* build "/data" + "/keydata"
                                                  * (flag=0) / "/metadata"
                                                  * (flag!=0) + copy MsvcString
                                                  * thứ 2 (offset +0x20) của mỗi
                                                  * element 0x40 B trong src
                                                  * vector — decode literal
                                                  * @src 6004-6021 */
bool   FUN_1403efcc0(longlong *param_1, char param_2);
                                                 /* efbf0 gọi @src 6069/6073;
                                                  * def @src 6111 (chunk 4 —
                                                  * append ngay sau efbf0) */
undefined8 FUN_1403f0cc0(longlong *param_1, undefined8 param_2,
                        undefined8 param_3, undefined8 param_4);
                                                 /* efbf0 gọi @src 6065; def
                                                  * @src 6686 (chunk 5) */
byte   FUN_1403f1480(longlong param_1, longlong *param_2, char param_3);
                                                 /* efcc0 gọi sau ec3e0 fail;
                                                  * def @src 7000 (chunk 5) */

/* ============================================================================
 * [VA: 0x1403ec3e0 | MOBILeditForensic.exe.c:638397 | FUN_1403ec3e0]
 * Reconstructed: build danh sách key blob theo kind (param_3 = 0..3): lặp từng
 *                candidate path (plVar8 — vector output của FUN_1403efa70:
 *                "/data/key/"|"/data/media/"), FUN_1403878f0 nối suffix
 *                ("/vold/metadata_encryption/key" | "/unencrypted/key" |
 *                "/misc/vold/user_keys"), FUN_14041a3c0 scan entries, build
 *                blob (FUN_14044ffc0/f0f0/f190/f524a0 theo kind), append
 *                Blob6Strings vào vector<Blob6Strings> param_2 (e8e20
 *                append+destroy | e9f10 move + +=0xC0; kind 2 bulk e89b0).
 *                INFERRED: tên symbol — không có REA evidence.
 * Original unit: AndroidDecrypt.cpp (không logger)
 * Ghidra: local_180/178/170 = vector header {begin,end,capEnd} của FUN_
 *   14041a850 (clear 2 MsvcString/iter ngược — clearMsvcStringAt, free block
 *   mask &~0x3F); local_130/plStack_128/local_120 = vector output FUN_
 *   1403efa70 (stride 0x20 — plVar8 += 4); &local_118 = cặp shared_ptr {obj,
 *   ctrl} move từ {*(param_1+0x28),*(param_1+0x30)} qua FUN_14044b9a0
 *   (acquire ++_Uses ctrl +0x30 trước); &local_108 = Blob6Strings scratch
 *   6×MsvcString (0xC0 B, SP-0x108..SP-0x48); &local_150 = MsvcString
 *   path#0 (heap ptr = CONCAT71(uStack_14f, local_150)); LAB_1403ecbcf =
 *   tail clear; LAB_1403ecbc4 = free-thunk dùng chung; data &= ~0xFF INFERRED
 *   (xoá low byte data pointer sau clear — tag/alignment).
 * ========================================================================== */
longlong *FUN_1403ec3e0(longlong param_1, longlong *param_2, undefined8 param_3,
                        undefined8 *param_4)
{
    int *piVar1;
    ulonglong *puVar2;
    undefined8 *puVar3;
    longlong *plVar4;
    longlong lVar5;
    longlong *plVar6;
    bool bVar7;
    longlong *plVar8;
    longlong *plVar9;
    undefined8 uVar10;
    void *pvVar11;
    ulonglong *puVar12;
    void *pvVar13;
    ulonglong *puVar14;
    int iVar15;
    undefined8 *puVar16;
    undefined8 *puVar17;
    struct {
        ulonglong *local_180;
        ulonglong *local_178;
        longlong local_170;
        longlong *local_168;
        longlong *plStack_160;
        longlong local_158;
        union {
            struct {
                undefined1 local_150;
                uint8_t pad_14f[7];
            };
            ulonglong uFull_150;
        };
        undefined8 uStack_148;
        undefined8 local_140;
        ulonglong local_138;
        longlong *local_130;
        longlong *plStack_128;
        longlong local_120;
        undefined8 local_118;
        longlong *local_110;
        void *local_108;
        undefined8 uStack_100;
        undefined8 local_f8;
        ulonglong local_f0;
        void *local_e8;
        undefined8 uStack_e0;
        undefined8 local_d8;
        ulonglong local_d0;
        void *local_c8;
        undefined8 uStack_c0;
        undefined8 local_b8;
        ulonglong local_b0;
        void *local_a8;
        undefined8 uStack_a0;
        undefined8 local_98;
        ulonglong local_90;
        void *local_88;
        undefined8 uStack_80;
        undefined8 local_78;
        ulonglong local_70;
        void *local_68;
        undefined8 uStack_60;
        undefined8 local_58;
        ulonglong local_50;
    } sf = {};
    auto &local_180 = sf.local_180;
    auto &local_178 = sf.local_178;
    auto &local_170 = sf.local_170;
    auto &local_168 = sf.local_168;
    auto &plStack_160 = sf.plStack_160;
    auto &local_158 = sf.local_158;
    auto &local_150 = sf.local_150;
    auto &local_140 = sf.local_140;
    auto &local_138 = sf.local_138;
    auto &local_130 = sf.local_130;
    auto &plStack_128 = sf.plStack_128;
    auto &local_120 = sf.local_120;
    auto &local_118 = sf.local_118;
    auto &local_110 = sf.local_110;
    auto &local_108 = sf.local_108;
    auto &uStack_100 = sf.uStack_100;
    auto &local_f8 = sf.local_f8;
    auto &local_f0 = sf.local_f0;
    auto &local_e8 = sf.local_e8;
    auto &uStack_e0 = sf.uStack_e0;
    auto &local_d8 = sf.local_d8;
    auto &local_d0 = sf.local_d0;
    auto &local_c8 = sf.local_c8;
    auto &uStack_c0 = sf.uStack_c0;
    auto &local_b8 = sf.local_b8;
    auto &local_b0 = sf.local_b0;
    auto &local_a8 = sf.local_a8;
    auto &uStack_a0 = sf.uStack_a0;
    auto &local_98 = sf.local_98;
    auto &local_90 = sf.local_90;
    auto &local_88 = sf.local_88;
    auto &uStack_80 = sf.uStack_80;
    auto &local_78 = sf.local_78;
    auto &local_70 = sf.local_70;
    auto &local_68 = sf.local_68;
    auto &uStack_60 = sf.uStack_60;
    auto &local_58 = sf.local_58;
    auto &local_50 = sf.local_50;

    iVar15 = (int)param_3;
    /* Ghidra 3315-3320: acquire-ref ctrl {param_1+0x30} — ++_Uses qua
     * LOCK/UNLOCK → atomicIncUses helper */
    if (*(longlong *)(param_1 + 0x30) != 0) {
        atomicIncUses(reinterpret_cast<void *>(*(longlong *)(param_1 + 0x30)));
    }
    /* Ghidra 3321-3324: copy pair {+0x28,+0x30} rồi move → {local_118,
     * local_110} (FUN_14044b9a0 zero nguồn) */
    local_168 = reinterpret_cast<longlong *>(param_1 + 0x28);
    plStack_160 = reinterpret_cast<longlong *>(param_1 + 0x30);
    puVar16 = param_4;
    FUN_14044b9a0(reinterpret_cast<undefined8 *>(&local_118),
                  reinterpret_cast<undefined8 *>(&local_168));
    plVar8 = FUN_14041a850(reinterpret_cast<longlong *>(param_1 + 0x18),
                          reinterpret_cast<longlong *>(&local_180),
                          param_3, puVar16);
    FUN_1403efa70(reinterpret_cast<longlong *>(&local_130), iVar15 == 0, plVar8);
    /* Ghidra 3327-3367: destroy vector FUN_14041a850 — clear 2 MsvcString/iter
     * ngược từ cuối (element base = puVar14-3 / puVar14-7, stride 0x20;
     * pattern = clearMsvcStringAt: free block cap>0xF + size=0 + cap=0xF +
     * NUL inline; goto LAB_1403ec583 fold vào helper noreturn), rồi free block
     * (capacity mask &~0x3F > 0xFFF → header word tại data-8, gap check
     * 0x1F → _invalid_parameter_noinfo) */
    puVar12 = local_178;
    if (local_180 != (ulonglong *)0x0) {
        if (local_180 != local_178) {
            puVar14 = local_180 + 7;
            do {
                clearMsvcStringAt(reinterpret_cast<char *>(puVar14[-3]));
                clearMsvcStringAt(reinterpret_cast<char *>(puVar14[-7]));
                puVar2 = puVar14 + 1;
                puVar14 = puVar14 + 8;
            } while (puVar2 != puVar12);
        }
        puVar12 = local_180;
        if ((0xfff < (local_170 - (longlong)local_180 & 0xffffffffffffffc0U)) &&
           (puVar12 = (ulonglong *)local_180[-1],
            0x1f < (ulonglong)((longlong)local_180 + (-8 - (longlong)puVar12)))) {
            /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
        }
        FUN_140e3676c(puVar12);
    }
    plVar6 = plStack_128;
    puVar17 = reinterpret_cast<undefined8 *>(param_1 + 0x18);
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    plVar8 = local_130;
    do {
        if (plVar8 == plVar6) {
            /* Ghidra 3375-3409: exit — destroy output vector FUN_1403efa70
             * (destroy range + free block mask &~0x1F + zero header) rồi
             * release ctrl local_110 (releaseControlBlock) */
            if (local_130 != (longlong *)0x0) {
                FUN_14030de00(local_130, plStack_128);
                plVar8 = local_130;
                if ((0xfff < (local_120 - (longlong)local_130 & 0xffffffffffffffe0U)) &&
                   (plVar8 = (longlong *)local_130[-1],
                    0x1f < (ulonglong)((longlong)local_130 + (-8 - (longlong)plVar8)))) {
                    /* WARNING: Subroutine does not return */
                    _invalid_parameter_noinfo_noreturn();
                }
                FUN_140e3676c(plVar8);
                local_130 = (longlong *)0x0;
                plStack_128 = (longlong *)0x0;
                local_120 = 0;
            }
            if (local_110 != (longlong *)0x0) {
                releaseControlBlock(reinterpret_cast<undefined8 *>(local_110));
            }
            return param_2;
        }
        /* Ghidra 3410-3433: init 6 MsvcString scratch của Blob6Strings
         * (&local_108) về SSO rỗng (data=0, word+8=0, size=0, cap=0xF) */
        uStack_100 = 0;
        local_f8 = 0;
        local_f0 = 0xf;
        local_108 = (void *)0x0;
        uStack_e0 = 0;
        local_d8 = 0;
        local_d0 = 0xf;
        local_e8 = (void *)0x0;
        uStack_c0 = 0;
        local_b8 = 0;
        local_b0 = 0xf;
        local_c8 = (void *)0x0;
        uStack_a0 = 0;
        local_98 = 0;
        local_90 = 0xf;
        local_a8 = (void *)0x0;
        uStack_80 = 0;
        local_78 = 0;
        local_70 = 0xf;
        local_88 = (void *)0x0;
        uStack_60 = 0;
        local_58 = 0;
        local_50 = 0xf;
        local_68 = (void *)0x0;
        if (iVar15 == 0) {
            FUN_1403878f0(reinterpret_cast<undefined8 *>(&local_150), plVar8,
                         "/vold/metadata_encryption/key");
            plVar9 = FUN_14041a3c0(reinterpret_cast<longlong *>(*puVar17),
                                  reinterpret_cast<longlong *>(&local_180));
            if ((*plVar9 == plVar9[1]) ||
               (uVar10 = FUN_14044ffc0(reinterpret_cast<undefined8 *>(&local_118),
                                      reinterpret_cast<undefined8 *>(&local_108),
                                      reinterpret_cast<undefined8 *>(&local_150),
                                      puVar16),
                (char)uVar10 == '\0')) {
                bVar7 = false;
            }
            else {
                bVar7 = true;
            }
            if (local_180 != (ulonglong *)0x0) {
                FUN_14030de00((longlong *)local_180, (longlong *)local_178);
                puVar12 = local_180;
                if ((0xfff < (local_170 - (longlong)local_180 & 0xffffffffffffffe0U)) &&
                   (puVar12 = (ulonglong *)local_180[-1],
                    0x1f < (ulonglong)((longlong)local_180 + (-8 - (longlong)puVar12)))) {
                    /* WARNING: Subroutine does not return */
                    _invalid_parameter_noinfo_noreturn();
                }
                FUN_140e3676c(puVar12);
            }
            if (bVar7) {
                puVar3 = reinterpret_cast<undefined8 *>(param_2[1]);
                if (puVar3 == reinterpret_cast<undefined8 *>(param_2[2])) {
                    FUN_1403e8e20(reinterpret_cast<MsvcStdVectorBytes *>(param_2),
                                 puVar3,
                                 reinterpret_cast<const void *>(&local_108));
                }
                else {
                    FUN_1403e9f10(puVar3,
                                 reinterpret_cast<undefined8 *>(&local_108));
                    param_2[1] = param_2[1] + 0xc0;
                }
            }
            if (local_138 < 0x10) goto LAB_1403ecbcf;
            plVar4 = reinterpret_cast<longlong *>(sf.uFull_150);
            plVar9 = plVar4;
            if ((0xfff < local_138 + 1) &&
               (plVar9 = reinterpret_cast<longlong *>(plVar4[-1]),
                0x1f < (ulonglong)((longlong)plVar4 + (-8 - plVar4[-1])))) {
                /* WARNING: Subroutine does not return */
                _invalid_parameter_noinfo_noreturn();
            }
LAB_1403ecbc4:
            FUN_140e3676c(plVar9);
        }
        else if (iVar15 == 1) {
            FUN_1403878f0(reinterpret_cast<undefined8 *>(&local_150), plVar8,
                         "/unencrypted/key");
            plVar9 = FUN_14041a3c0(reinterpret_cast<longlong *>(*puVar17),
                                  reinterpret_cast<longlong *>(&local_180));
            if ((*plVar9 == plVar9[1]) ||
               (bVar7 = FUN_14044f0f0(reinterpret_cast<undefined8 *>(&local_118),
                                     reinterpret_cast<undefined8 *>(&local_108),
                                     reinterpret_cast<undefined8 *>(&local_150),
                                     puVar16), !bVar7)) {
                bVar7 = false;
            }
            else {
                bVar7 = true;
            }
            if (local_180 != (ulonglong *)0x0) {
                FUN_14030de00((longlong *)local_180, (longlong *)local_178);
                puVar12 = local_180;
                if ((0xfff < (local_170 - (longlong)local_180 & 0xffffffffffffffe0U)) &&
                   (puVar12 = (ulonglong *)local_180[-1],
                    0x1f < (ulonglong)((longlong)local_180 + (-8 - (longlong)puVar12)))) {
                    /* WARNING: Subroutine does not return */
                    _invalid_parameter_noinfo_noreturn();
                }
                FUN_140e3676c(puVar12);
            }
            if (bVar7) {
                puVar3 = reinterpret_cast<undefined8 *>(param_2[1]);
                if (puVar3 == reinterpret_cast<undefined8 *>(param_2[2])) {
                    FUN_1403e8e20(reinterpret_cast<MsvcStdVectorBytes *>(param_2),
                                 puVar3,
                                 reinterpret_cast<const void *>(&local_108));
                }
                else {
                    FUN_1403e9f10(puVar3,
                                 reinterpret_cast<undefined8 *>(&local_108));
                    param_2[1] = param_2[1] + 0xc0;
                }
            }
            if (0xf < local_138) {
                plVar4 = reinterpret_cast<longlong *>(sf.uFull_150);
                plVar9 = plVar4;
                if ((0xfff < local_138 + 1) &&
                   (plVar9 = reinterpret_cast<longlong *>(plVar4[-1]),
                    0x1f < (ulonglong)((longlong)plVar4 + (-8 - plVar4[-1])))) {
                    /* WARNING: Subroutine does not return */
                    _invalid_parameter_noinfo_noreturn();
                }
                goto LAB_1403ecbc4;
            }
        }
        else if (iVar15 == 2) {
            local_168 = (longlong *)0x0;
            plStack_160 = (longlong *)0x0;
            local_158 = 0;
            FUN_1403878f0(reinterpret_cast<undefined8 *>(&local_150), plVar8,
                         "/misc/vold/user_keys");
            plVar9 = FUN_14041a3c0(reinterpret_cast<longlong *>(*puVar17),
                                  reinterpret_cast<longlong *>(&local_180));
            if ((*plVar9 == plVar9[1]) ||
               (bVar7 = FUN_14044f190(reinterpret_cast<undefined8 *>(&local_118),
                                     reinterpret_cast<longlong *>(&local_168),
                                     reinterpret_cast<undefined8 *>(&local_150),
                                     puVar16), !bVar7)) {
                bVar7 = false;
            }
            else {
                bVar7 = true;
            }
            if (local_180 != (ulonglong *)0x0) {
                FUN_14030de00((longlong *)local_180, (longlong *)local_178);
                puVar12 = local_180;
                if ((0xfff < (local_170 - (longlong)local_180 & 0xffffffffffffffe0U)) &&
                   (puVar12 = (ulonglong *)local_180[-1],
                    0x1f < (ulonglong)((longlong)local_180 + (-8 - (longlong)puVar12)))) {
                    /* WARNING: Subroutine does not return */
                    _invalid_parameter_noinfo_noreturn();
                }
                FUN_140e3676c(puVar12);
            }
            if (bVar7) {
                /* Ghidra 3547-3548: bulk append (plStack_160-local_168)/0xC0
                 * phần tử Blob6Strings */
                FUN_1403e89b0(reinterpret_cast<MsvcStdVectorBytes *>(param_2),
                             reinterpret_cast<const void *>(local_168),
                             static_cast<uint64_t>(
                                 ((longlong)plStack_160 - (longlong)local_168) /
                                 0xc0));
            }
            if (0xf < local_138) {
                pvVar11 = reinterpret_cast<void *>(sf.uFull_150);
                pvVar13 = pvVar11;
                if ((0xfff < local_138 + 1) &&
                   (pvVar13 = *(void **)((longlong)pvVar11 + -8),
                    0x1f < (ulonglong)((longlong)pvVar11 +
                                       (-8 - (longlong)pvVar13)))) {
                    /* WARNING: Subroutine does not return */
                    _invalid_parameter_noinfo_noreturn();
                }
                FUN_140e3676c(pvVar13);
            }
            plVar4 = plStack_160;
            /* Ghidra 3561-3564: reset path string#0 về SSO rỗng */
            local_140 = 0;
            local_138 = 0xf;
            local_150 = 0;
            plVar9 = local_168;
            if (local_168 != (longlong *)0x0) {
                /* Ghidra 3567-3568: destroy từng phần tử vector<Blob6Strings>
                 * (stride 0xC0 = 0x18 word) */
                for (; plVar9 != plVar4; plVar9 = plVar9 + 0x18) {
                    FUN_1403ea9f0(plVar9);
                }
                plVar9 = local_168;
                if ((0xfff < (ulonglong)(((local_158 - (longlong)local_168) /
                                            0xc0) * 0xc0)) &&
                   (plVar9 = (longlong *)local_168[-1],
                    0x1f < (ulonglong)((longlong)local_168 +
                                       (-8 - (longlong)plVar9)))) {
                    /* WARNING: Subroutine does not return */
                    _invalid_parameter_noinfo_noreturn();
                }
                goto LAB_1403ecbc4;
            }
        }
        else if (iVar15 == 3) {
            FUN_1403878f0(reinterpret_cast<undefined8 *>(&local_150), plVar8,
                         "/misc/vold/user_keys");
            plVar9 = FUN_14041a3c0(reinterpret_cast<longlong *>(*puVar17),
                                  reinterpret_cast<longlong *>(&local_168));
            if (*plVar9 == plVar9[1]) {
LAB_1403ec6b6:
                bVar7 = false;
            }
            else {
                puVar16 = reinterpret_cast<undefined8 *>(&local_150);
                uVar10 = FUN_1404524a0(reinterpret_cast<undefined8 *>(&local_118),
                                      reinterpret_cast<undefined8 *>(&local_108),
                                      static_cast<uint>(reinterpret_cast<uintptr_t>(param_4)), puVar16);
                if ((char)uVar10 == '\0') goto LAB_1403ec6b6;
                bVar7 = true;
            }
            if (local_168 != (longlong *)0x0) {
                FUN_14030de00(local_168, plStack_160);
                plVar9 = local_168;
                if ((0xfff < (local_158 - (longlong)local_168 & 0xffffffffffffffe0U)) &&
                   (plVar9 = (longlong *)local_168[-1],
                    0x1f < (ulonglong)((longlong)local_168 +
                                       (-8 - (longlong)plVar9)))) {
                    /* WARNING: Subroutine does not return */
                    _invalid_parameter_noinfo_noreturn();
                }
                FUN_140e3676c(plVar9);
            }
            if (bVar7) {
                puVar3 = reinterpret_cast<undefined8 *>(param_2[1]);
                if (puVar3 == reinterpret_cast<undefined8 *>(param_2[2])) {
                    FUN_1403e8e20(reinterpret_cast<MsvcStdVectorBytes *>(param_2),
                                 puVar3,
                                 reinterpret_cast<const void *>(&local_108));
                }
                else {
                    FUN_1403e9f10(puVar3,
                                 reinterpret_cast<undefined8 *>(&local_108));
                    param_2[1] = param_2[1] + 0xc0;
                }
            }
            if (0xf < local_138) {
                plVar4 = reinterpret_cast<longlong *>(sf.uFull_150);
                plVar9 = plVar4;
                if ((0xfff < local_138 + 1) &&
                   (plVar9 = reinterpret_cast<longlong *>(plVar4[-1]),
                    0x1f < (ulonglong)((longlong)plVar4 + (-8 - plVar4[-1])))) {
                    /* WARNING: Subroutine does not return */
                    _invalid_parameter_noinfo_noreturn();
                }
                goto LAB_1403ecbc4;
            }
        }
LAB_1403ecbcf:
        /* Ghidra 3626-3687: clear Blob6Strings scratch tại &local_108
         * (6 × MsvcString 0x20 B, SP-0x108..SP-0x48) — item5..item1: free
         * block (cap > 0xF) + size=0 + cap=0xF + data &= ~0xFF (INFERRED: xoá
         * low byte data pointer); item0: chỉ free (reset do FUN_1403878f0/
         * consumer xử lý ở iteration sau) */
        if (0xf < local_50) {
            pvVar13 = local_68;
            if ((0xfff < local_50 + 1) &&
               (pvVar13 = *(void **)((longlong)local_68 + -8),
                0x1f < (ulonglong)((longlong)local_68 + (-8 - (longlong)pvVar13))))
                goto LAB_1403ecdd8;
            FUN_140e3676c(pvVar13);
        }
        local_58 = 0;
        local_50 = 0xf;
        local_68 = (void *)((ulonglong)local_68 & 0xffffffffffffff00);
        if (0xf < local_70) {
            pvVar13 = local_88;
            if ((0xfff < local_70 + 1) &&
               (pvVar13 = *(void **)((longlong)local_88 + -8),
                0x1f < (ulonglong)((longlong)local_88 + (-8 - (longlong)pvVar13))))
                goto LAB_1403ecdd8;
            FUN_140e3676c(pvVar13);
        }
        local_78 = 0;
        local_70 = 0xf;
        local_88 = (void *)((ulonglong)local_88 & 0xffffffffffffff00);
        if (0xf < local_90) {
            pvVar13 = local_a8;
            if ((0xfff < local_90 + 1) &&
               (pvVar13 = *(void **)((longlong)local_a8 + -8),
                0x1f < (ulonglong)((longlong)local_a8 + (-8 - (longlong)pvVar13))))
                goto LAB_1403ecdd8;
            FUN_140e3676c(pvVar13);
        }
        local_98 = 0;
        local_90 = 0xf;
        local_a8 = (void *)((ulonglong)local_a8 & 0xffffffffffffff00);
        if (0xf < local_b0) {
            pvVar13 = local_c8;
            if ((0xfff < local_b0 + 1) &&
               (pvVar13 = *(void **)((longlong)local_c8 + -8),
                0x1f < (ulonglong)((longlong)local_c8 + (-8 - (longlong)pvVar13))))
                goto LAB_1403ecdd8;
            FUN_140e3676c(pvVar13);
        }
        local_b8 = 0;
        local_b0 = 0xf;
        local_c8 = (void *)((ulonglong)local_c8 & 0xffffffffffffff00);
        if (0xf < local_d0) {
            pvVar13 = local_e8;
            if ((0xfff < local_d0 + 1) &&
               (pvVar13 = *(void **)((longlong)local_e8 + -8),
                0x1f < (ulonglong)((longlong)local_e8 + (-8 - (longlong)pvVar13))))
                goto LAB_1403ecdd8;
            FUN_140e3676c(pvVar13);
        }
        local_d8 = 0;
        local_d0 = 0xf;
        local_e8 = (void *)((ulonglong)local_e8 & 0xffffffffffffff00);
        if (0xf < local_f0) {
            pvVar13 = local_108;
            if ((0xfff < local_f0 + 1) &&
               (pvVar13 = *(void **)((longlong)local_108 + -8),
                0x1f < (ulonglong)((longlong)local_108 +
                                   (-8 - (longlong)pvVar13)))) {
LAB_1403ecdd8:
                /* WARNING: Subroutine does not return */
                _invalid_parameter_noinfo_noreturn();
            }
            FUN_140e3676c(pvVar13);
        }
        plVar8 = plVar8 + 4;
    } while( true );
}

/* ============================================================================
 * [VA: 0x1403ecea0 | MOBILeditForensic.exe.c:638837 | FUN_1403ecea0]
 * Reconstructed: QMap clone — đệ quy nhân bản subtree node: edc40 tạo node
 *                mới (copy key @+0x18 / value @+0x20 từ node nguồn), setColor
 *                giữ màu, nhân bản left (+0x08) / right (+0x10) rồi setParent
 *                nối lại tree mới. INFERRED: tên symbol — không caller trong
 *                .c này (gọi từ QMap copy ctor / đơn vị khác).
 * Original unit: AndroidDecrypt.cpp (không logger)
 * Ghidra: param_1 = node nguồn — sizeof(Color) = 4 nên param_1+2/+4/+6/+8 =
 *   byte +0x08/+0x10/+0x18/+0x20 (khớp layout node eb550: left/right/key/
 *   value); Ghidra đặt tên local `this` (keyword C++) → đổi tên pThis;
 *   QMapNodeBase opaque → arithmetic qua reinterpret_cast<char*> (idiom
 *   eb550 .c:1915-2027).
 * ========================================================================== */
QMapNodeBase *FUN_1403ecea0(Color *param_1, QMapDataBase *param_2)
{
    QMapNodeBase *pQVar1;
    QMapNodeBase *pThis;   /* Ghidra: `this` — node mới tạo */

    /* Ghidra 3699: tạo node mới — keyPtr = src+0x18, valueSrc = src+0x20,
     * parent = null, hint = false */
    pThis = FUN_1403edc40(param_2, reinterpret_cast<uint32_t *>(param_1 + 6),
                          reinterpret_cast<uint32_t *>(param_1 + 8),
                          nullptr, false);
    QMapNodeBase_setColor(pThis, *param_1 & 1);
    if (*reinterpret_cast<Color **>(param_1 + 2) == nullptr) {
        *reinterpret_cast<undefined8 *>(
            reinterpret_cast<char *>(pThis) + 0x08) = 0;
    }
    else {
        pQVar1 = FUN_1403ecea0(*reinterpret_cast<Color **>(param_1 + 2),
                               param_2);
        *reinterpret_cast<QMapNodeBase **>(
            reinterpret_cast<char *>(pThis) + 0x08) = pQVar1;
        QMapNodeBase_setParent(pQVar1, pThis);
    }
    if (*reinterpret_cast<Color **>(param_1 + 4) != nullptr) {
        pQVar1 = FUN_1403ecea0(*reinterpret_cast<Color **>(param_1 + 4),
                               param_2);
        *reinterpret_cast<QMapNodeBase **>(
            reinterpret_cast<char *>(pThis) + 0x10) = pQVar1;
        QMapNodeBase_setParent(pQVar1, pThis);
        return pThis;
    }
    *reinterpret_cast<undefined8 *>(
        reinterpret_cast<char *>(pThis) + 0x10) = 0;
    return pThis;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] AndroidDecrypt::initAndDetectTee (VA: 0x1403ecf60)
 * Original Unit : AndroidDecrypt.cpp
 * Source Line   : MOBILeditForensic.exe.c:638865
 * REA Evidence  : ev_ac97f7576765be9f3ce23e54cf140114a2227bf884088a71531f0ecd309e4157
 * Role          : Initializes REE + auto-selects among 7 hardware TEE emulators (TrustedCore, Soter, T6, Kinibi, Fuchsia, UnisocTrustOs, Teegris)
 * ========================================================================== */
// WARNING: Type propagation algorithm not settling

/* Reconstructed: ctor CAndroidDecrypt — detect + init REE/TEE:
 *   (1) FUN_14019fd10(param_2) → handle; FUN_1403a7890(handle, &local_88)
 *       → engine pair {obj,ctrl}; null → qWarning(99) "Cannot create android
 *       decrypt without crypto engine", *param_1 = 0, release engine + ctrl
 *       param_2[1].
 *   (2) ctrl1 = new block 0x20 (control engine pair): init {0,0,_Uses=1,
 *       _Weak=1,vftable std::_Ref_count_obj2} + atomicIncUses(engine ctrl)
 *       + FUN_1404154c0(ctrl1+0x10, move pair) → local_58/60 = {ctrl1,
 *       ctrl1+2}. ctrl2 = new block 0x30 (control REE pair param_2) — tương
 *       tự qua FUN_140417480 → local_68/70 = {ctrl2,ctrl2+2}; ctrl2 alloc
 *       fail → qWarning(0x6b) "Failed initializing android decrypt REE" +
 *       release ctrl2/ctrl1/engine → LAB_1403ed24d.
 *   (3) Copy engine pair (local_98/pppplStack_90, ++_Uses); FUN_1403e8720
 *       → TEE kind; switch kind: 0/6 → destroy copy → LAB None; 1/2 =
 *       TrustedCore (block 0x38 + e9a90); 3 = Soter (0x60 + e9660);
 *       4 = T6 (0x70 + e9760); 5 = Kinibi (0xa8 + e9480); 7 = Fuchsia
 *       (0x60 + e9380); 8 = UnisocTrustOs (0x50 + e9b80); 9 = Teegris
 *       (0xa0 + e9960); default → release copy → LAB None. Mỗi case:
 *       qInfo(0x7a..0x8e) "Current TEE: X" + init ctrl block {0,0,1,1,
 *       vftable} + atomicIncUses(ctrl1/ctrl2) + copy pair ctrl2 vào
 *       local_a8/a0, ctrl1 vào local_c8/pppplStack_c0 + ctor(tee+0x10,
 *       &local_a8, &local_c8) → pppplVar16 = tee ctrl.
 *   (4) LAB_1403ed882: qInfo(0x72) "Current TEE: None" + block 0x38 +
 *       e9870 (base ctor). Post-switch: pppplVar9 = pppplVar16+2;
 *       local_b8/pppplStack_b0 = tee pair.
 *   (5) LAB_1403ed945 gate: tee null hoặc vft[1](tee obj) fail → qWarning
 *       (0x94) "Failed initializing android decrypt TEE" → *param_1 = 0;
 *       FUN_140418e30(ree obj, tee obj) fail → qWarning(0x99) "...REE";
 *       success → finalBlock 0x48 {[0]=shared_null_exref, [1..8]=0 —
 *       double-write artifact} + eb1a0 move tee pair → +0x08 + eb110 move
 *       ctrl2 pair → +0x18 + ctrl3 = block 0x38 {0,0,1,1,vftable} +
 *       atomicIncUses(tee/ctrl2) + copy pair + FUN_140448050(ctrl3+0x10,
 *       &local_98, &local_c8) (ops ctor); finalBlock[5]=ctrl3+2,
 *       [6]=ctrl3 (release old); *param_1 = finalBlock.
 *   (6) Release tail: tee → ctrl2 → ctrl1 → engine; LAB_1403ed24d:
 *       FUN_14019d4a0(handle); return local_res20 (= param_2).
 * Original unit: AndroidDecrypt.cpp
 * INFERRED: tên symbol = REA (structs.h:221 alias AndroidDecrypt_initAndDetectTee;
 *   giữ tên Ghidra FUN_1403ecf60 cho nhất quán); QtMsgType 4 = qInfo
 *   (message "Current TEE: X" là info — comment giữ giá trị Ghidra 4).
 * Ghidra: pppplVar13 = scratch ctrl (init 0); pppplVar16/17/18 = ctrl
 *   tee/ctrl1/ctrl2; local_58/60 = pair {ctrl1,ctrl1+2}; local_68/70 = pair
 *   {ctrl2,ctrl2+2}; local_88/pppplStack_80 = engine pair; local_98/
 *   pppplStack_90 = engine copy; local_a8/a0 = ctrl2 pair copy; local_b8/
 *   pppplStack_b0 = tee pair; local_c8/pppplStack_c0 = ctrl1 pair copy;
 *   pppplVar9/10/11 = ctrl value-slot (+2 word = +0x10); local_res18/20 =
 *   scratch. Release inline (LOCK/uses--/vft[0]/weak--/vft[1]) =
 *   releaseControlBlock; ++uses = atomicIncUses; ctrl-block init inline
 *   faithful (KHÔNG helper — đã chốt); default-case: weak-dec/vft[1] qua
 *   pppplVar11 (= pppplStack_90 tại điểm đó) — artifact; null-engine path
 *   có 4 return point trả local_res18/plVar14/plVar15 — artifact thanh
 *   ghi → gộp một return; case 3 có tail riêng (zero copy pair +
 *   FUN_1403ea350) khác các case còn lại.
 * ========================================================================== */
undefined8 *FUN_1403ecf60(undefined8 *param_1, longlong *param_2)
{
    int *piVar1;
    longlong ****pppplVar2;
    longlong ***ppplVar3;
    longlong ***ppplVar4;
    char cVar5;
    int iVar6;
    longlong lVar7;
    undefined8 *puVar8;
    longlong ****pppplVar9;
    longlong ****pppplVar10;
    longlong ****pppplVar11;
    undefined8 uVar12;
    longlong ****pppplVar13;
    longlong *plVar14;
    longlong *plVar15;
    longlong ****pppplVar16;
    longlong ****pppplVar17;
    longlong ****pppplVar18;
    longlong ****local_res18 = nullptr;
    longlong *local_res20;
    struct {
        longlong ****local_c8;
        longlong ****pppplStack_c0;
        longlong ****local_b8;
        longlong ****pppplStack_b0;
        longlong ****local_a8;
        longlong ****local_a0;
        longlong ****local_98;
        longlong ****pppplStack_90;
        longlong ****local_88;
        longlong ****pppplStack_80;
        longlong ****local_70;
        longlong ****local_68;
        longlong ****local_60;
        longlong ****local_58;
    } sf = {};
    auto &local_c8 = sf.local_c8;
    auto &pppplStack_c0 = sf.pppplStack_c0;
    auto &local_b8 = sf.local_b8;
    auto &pppplStack_b0 = sf.pppplStack_b0;
    auto &local_a8 = sf.local_a8;
    auto &local_a0 = sf.local_a0;
    auto &local_98 = sf.local_98;
    auto &pppplStack_90 = sf.pppplStack_90;
    auto &local_88 = sf.local_88;
    auto &pppplStack_80 = sf.pppplStack_80;
    auto &local_70 = sf.local_70;
    auto &local_68 = sf.local_68;
    auto &local_60 = sf.local_60;
    auto &local_58 = sf.local_58;

    pppplVar13 = (longlong ****)0x0;
    local_res20 = param_2;
    lVar7 = FUN_14019fd10(param_2);
    FUN_1403a7890(lVar7, &local_88);
    if (local_88 == (longlong ****)0x0) {
        /* QMessageLogger — AndroidDecrypt.cpp:99 (0x63), QtMsgType 2 */
        qWarning() << "Cannot create android decrypt without crypto engine";
        *param_1 = 0;
        releaseControlBlock(reinterpret_cast<undefined8 *>(pppplStack_80));
        /* Ghidra 3802-3825: release ctrl param_2[1] — 4 return point
         * (local_res18/plVar14/plVar15) là artifact thanh ghi → gộp */
        releaseControlBlock(reinterpret_cast<undefined8 *>(param_2[1]));
        return reinterpret_cast<undefined8 *>(local_res18);
    }
    /* Ghidra 3827-3845: ctrl1 = control block 0x20 cho engine pair */
    pppplVar9 = reinterpret_cast<longlong ****>(FUN_140e361a4(0x20));
    pppplVar17 = pppplVar13;
    local_res18 = pppplVar9;
    if (pppplVar9 != (longlong ****)0x0) {
        *pppplVar9 = (longlong ***)0x0;
        pppplVar9[1] = (longlong ***)0x0;
        *(undefined4 *)(pppplVar9 + 1) = 1;               /* _Uses @+0x08 */
        *(undefined4 *)((longlong)pppplVar9 + 0xc) = 1;   /* _Weak @+0x0C */
        *pppplVar9 = (longlong ***)std__Ref_count_obj2_vftable;
        if (pppplStack_80 != (longlong ****)0x0) {
            atomicIncUses(pppplStack_80);   /* ++_Uses engine ctrl */
        }
        local_b8 = local_88;
        pppplStack_b0 = pppplStack_80;
        FUN_1404154c0(reinterpret_cast<undefined8 *>(pppplVar9 + 2),
                      reinterpret_cast<undefined8 *>(&local_b8));
        pppplVar17 = pppplVar9;
    }
    pppplVar9 = pppplVar17 + 2;
    local_60 = pppplVar9;
    local_58 = pppplVar17;
    /* Ghidra 3849-3868: ctrl2 = control block 0x30 cho REE pair param_2 */
    pppplVar10 = reinterpret_cast<longlong ****>(FUN_140e361a4(0x30));
    pppplVar18 = pppplVar13;
    local_res18 = pppplVar10;
    if (pppplVar10 != (longlong ****)0x0) {
        *pppplVar10 = (longlong ***)0x0;
        pppplVar10[1] = (longlong ***)0x0;
        *(undefined4 *)(pppplVar10 + 1) = 1;
        *(undefined4 *)((longlong)pppplVar10 + 0xc) = 1;
        *pppplVar10 = (longlong ***)std__Ref_count_obj2_vftable;
        if (param_2[1] != 0) {
            atomicIncUses(reinterpret_cast<void *>(param_2[1]));
        }
        local_b8 = reinterpret_cast<longlong ****>(*param_2);
        pppplStack_b0 = reinterpret_cast<longlong ****>(param_2[1]);
        FUN_140417480(reinterpret_cast<undefined8 *>(pppplVar10 + 2),
                      reinterpret_cast<undefined8 *>(&local_b8));
        pppplVar18 = pppplVar10;
    }
    pppplVar10 = pppplVar18 + 2;
    local_70 = pppplVar10;
    local_68 = pppplVar18;
    if (pppplVar10 == (longlong ****)0x0) {
        /* QMessageLogger — AndroidDecrypt.cpp:107 (0x6b), QtMsgType 2 */
        qWarning() << "Failed initializing android decrypt REE";
        *param_1 = 0;
        releaseControlBlock(reinterpret_cast<undefined8 *>(pppplVar18));
        releaseControlBlock(reinterpret_cast<undefined8 *>(pppplVar17));
        releaseControlBlock(reinterpret_cast<undefined8 *>(pppplStack_80));
        goto LAB_1403ed24d;
    }
    /* Ghidra 3938-3950: copy engine pair (atomicIncUses) rồi đọc TEE kind */
    local_b8 = (longlong ****)0x0;
    pppplStack_b0 = (longlong ****)0x0;
    if (pppplStack_80 != (longlong ****)0x0) {
        atomicIncUses(pppplStack_80);
    }
    local_98 = local_88;
    pppplStack_90 = pppplStack_80;
    local_res18 = reinterpret_cast<longlong ****>(&local_98);
    iVar6 = FUN_1403e8720(reinterpret_cast<longlong *>(local_88));
    pppplVar11 = pppplStack_90;
    pppplVar16 = pppplVar13;
    switch (iVar6) {
    case 0:
    case 6:
        FUN_1403a0000(reinterpret_cast<longlong *>(&local_98));
        goto LAB_1403ed882;
    case 1:
    case 2:
        FUN_1403a0000(reinterpret_cast<longlong *>(&local_98));
        /* QMessageLogger — AndroidDecrypt.cpp:122 (0x7a), QtMsgType 4 */
        qInfo() << "Current TEE: TrustedCore";
        pppplVar11 = reinterpret_cast<longlong ****>(FUN_140e361a4(0x38));
        local_res18 = pppplVar11;
        if (pppplVar11 != (longlong ****)0x0) {
            *pppplVar11 = (longlong ***)0x0;
            pppplVar11[1] = (longlong ***)0x0;
            *(undefined4 *)(pppplVar11 + 1) = 1;
            *(undefined4 *)((longlong)pppplVar11 + 0xc) = 1;
            *pppplVar11 = (longlong ***)std__Ref_count_obj2_vftable;
            if (pppplVar17 != (longlong ****)0x0) {
                atomicIncUses(pppplVar17);   /* ++_Uses ctrl1 */
            }
            if (pppplVar18 != (longlong ****)0x0) {
                atomicIncUses(pppplVar18);   /* ++_Uses ctrl2 */
            }
            local_c8 = pppplVar9;
            pppplStack_c0 = pppplVar17;
            local_a8 = pppplVar10;
            local_a0 = pppplVar18;
            FUN_1403e9a90(reinterpret_cast<undefined8 *>(pppplVar11 + 2),
                         reinterpret_cast<undefined8 *>(&local_a8),
                         reinterpret_cast<undefined8 *>(&local_c8));
            pppplVar16 = pppplVar11;
        }
        break;
    case 3:
        FUN_1403a0000(reinterpret_cast<longlong *>(&local_98));
        /* QMessageLogger — AndroidDecrypt.cpp:118 (0x76), QtMsgType 4 */
        qInfo() << "Current TEE: Soter";
        pppplVar11 = reinterpret_cast<longlong ****>(FUN_140e361a4(0x60));
        local_res18 = pppplVar11;
        if (pppplVar11 != (longlong ****)0x0) {
            *pppplVar11 = (longlong ***)0x0;
            pppplVar11[1] = (longlong ***)0x0;
            *(undefined4 *)(pppplVar11 + 1) = 1;
            *(undefined4 *)((longlong)pppplVar11 + 0xc) = 1;
            *pppplVar11 = (longlong ***)std__Ref_count_obj2_vftable;
            if (pppplVar17 != (longlong ****)0x0) {
                atomicIncUses(pppplVar17);
            }
            if (pppplVar18 != (longlong ****)0x0) {
                atomicIncUses(pppplVar18);
            }
            local_c8 = pppplVar9;
            pppplStack_c0 = pppplVar17;
            local_a8 = pppplVar10;
            local_a0 = pppplVar18;
            FUN_1403e9660(reinterpret_cast<undefined8 *>(pppplVar11 + 2),
                         reinterpret_cast<undefined8 *>(&local_a8),
                         reinterpret_cast<undefined8 *>(&local_c8));
            pppplVar16 = pppplVar11;
        }
        /* Ghidra 4028-4033: tail riêng case 3 — zero ctrl1 pair copy, tee
         * pair = {pppplVar16+2, pppplVar16}, rồi FUN_1403ea350 (param
         * longlong — cast (longlong)&local_c8 như src) */
        local_c8 = (longlong ****)0x0;
        pppplStack_c0 = (longlong ****)0x0;
        pppplVar9 = pppplVar16 + 2;
        local_b8 = pppplVar9;
        pppplStack_b0 = pppplVar16;
        FUN_1403ea350(reinterpret_cast<longlong>(&local_c8));
        goto LAB_1403ed945;
    case 4:
        FUN_1403a0000(reinterpret_cast<longlong *>(&local_98));
        /* QMessageLogger — AndroidDecrypt.cpp:126 (0x7e), QtMsgType 4 */
        qInfo() << "Current TEE: T6";
        pppplVar11 = reinterpret_cast<longlong ****>(FUN_140e361a4(0x70));
        local_res18 = pppplVar11;
        if (pppplVar11 != (longlong ****)0x0) {
            *pppplVar11 = (longlong ***)0x0;
            pppplVar11[1] = (longlong ***)0x0;
            *(undefined4 *)(pppplVar11 + 1) = 1;
            *(undefined4 *)((longlong)pppplVar11 + 0xc) = 1;
            *pppplVar11 = (longlong ***)std__Ref_count_obj2_vftable;
            if (pppplVar17 != (longlong ****)0x0) {
                atomicIncUses(pppplVar17);
            }
            if (pppplVar18 != (longlong ****)0x0) {
                atomicIncUses(pppplVar18);
            }
            local_c8 = pppplVar9;
            pppplStack_c0 = pppplVar17;
            local_a8 = pppplVar10;
            local_a0 = pppplVar18;
            FUN_1403e9760(reinterpret_cast<undefined8 *>(pppplVar11 + 2),
                         reinterpret_cast<undefined8 *>(&local_a8),
                         reinterpret_cast<undefined8 *>(&local_c8));
            pppplVar16 = pppplVar11;
        }
        break;
    case 5:
        FUN_1403a0000(reinterpret_cast<longlong *>(&local_98));
        /* QMessageLogger — AndroidDecrypt.cpp:130 (0x82), QtMsgType 4 */
        qInfo() << "Current TEE: Kinibi";
        pppplVar11 = reinterpret_cast<longlong ****>(FUN_140e361a4(0xa8));
        local_res18 = pppplVar11;
        if (pppplVar11 != (longlong ****)0x0) {
            *pppplVar11 = (longlong ***)0x0;
            pppplVar11[1] = (longlong ***)0x0;
            *(undefined4 *)(pppplVar11 + 1) = 1;
            *(undefined4 *)((longlong)pppplVar11 + 0xc) = 1;
            *pppplVar11 = (longlong ***)std__Ref_count_obj2_vftable;
            if (pppplVar17 != (longlong ****)0x0) {
                atomicIncUses(pppplVar17);
            }
            if (pppplVar18 != (longlong ****)0x0) {
                atomicIncUses(pppplVar18);
            }
            local_c8 = pppplVar9;
            pppplStack_c0 = pppplVar17;
            local_a8 = pppplVar10;
            local_a0 = pppplVar18;
            /* Ghidra 4103: cast (longlong *)&local_a8 — trung gian, giữ ý nghĩa */
            FUN_1403e9480(reinterpret_cast<undefined8 *>(pppplVar11 + 2),
                         reinterpret_cast<undefined8 *>(&local_a8),
                         reinterpret_cast<undefined8 *>(&local_c8));
            pppplVar16 = pppplVar11;
        }
        break;
    case 7:
        FUN_1403a0000(reinterpret_cast<longlong *>(&local_98));
        /* QMessageLogger — AndroidDecrypt.cpp:134 (0x86), QtMsgType 4 */
        qInfo() << "Current TEE: Fuchsia";
        pppplVar11 = reinterpret_cast<longlong ****>(FUN_140e361a4(0x60));
        local_res18 = pppplVar11;
        if (pppplVar11 != (longlong ****)0x0) {
            *pppplVar11 = (longlong ***)0x0;
            pppplVar11[1] = (longlong ***)0x0;
            *(undefined4 *)(pppplVar11 + 1) = 1;
            *(undefined4 *)((longlong)pppplVar11 + 0xc) = 1;
            *pppplVar11 = (longlong ***)std__Ref_count_obj2_vftable;
            if (pppplVar17 != (longlong ****)0x0) {
                atomicIncUses(pppplVar17);
            }
            if (pppplVar18 != (longlong ****)0x0) {
                atomicIncUses(pppplVar18);
            }
            local_c8 = pppplVar9;
            pppplStack_c0 = pppplVar17;
            local_a8 = pppplVar10;
            local_a0 = pppplVar18;
            FUN_1403e9380(reinterpret_cast<undefined8 *>(pppplVar11 + 2),
                         reinterpret_cast<undefined8 *>(&local_a8),
                         reinterpret_cast<undefined8 *>(&local_c8));
            pppplVar16 = pppplVar11;
        }
        break;
    case 8:
        FUN_1403a0000(reinterpret_cast<longlong *>(&local_98));
        /* QMessageLogger — AndroidDecrypt.cpp:138 (0x8a), QtMsgType 4 */
        qInfo() << "Current TEE: UnisocTrustOs";
        pppplVar11 = reinterpret_cast<longlong ****>(FUN_140e361a4(0x50));
        local_res18 = pppplVar11;
        if (pppplVar11 != (longlong ****)0x0) {
            *pppplVar11 = (longlong ***)0x0;
            pppplVar11[1] = (longlong ***)0x0;
            *(undefined4 *)(pppplVar11 + 1) = 1;
            *(undefined4 *)((longlong)pppplVar11 + 0xc) = 1;
            *pppplVar11 = (longlong ***)std__Ref_count_obj2_vftable;
            if (pppplVar17 != (longlong ****)0x0) {
                atomicIncUses(pppplVar17);
            }
            if (pppplVar18 != (longlong ****)0x0) {
                atomicIncUses(pppplVar18);
            }
            local_c8 = pppplVar9;
            pppplStack_c0 = pppplVar17;
            local_a8 = pppplVar10;
            local_a0 = pppplVar18;
            FUN_1403e9b80(reinterpret_cast<undefined8 *>(pppplVar11 + 2),
                         reinterpret_cast<undefined8 *>(&local_a8),
                         reinterpret_cast<undefined8 *>(&local_c8));
            pppplVar16 = pppplVar11;
        }
        break;
    case 9:
        FUN_1403a0000(reinterpret_cast<longlong *>(&local_98));
        /* QMessageLogger — AndroidDecrypt.cpp:142 (0x8e), QtMsgType 4 */
        qInfo() << "Current TEE: Teegris";
        pppplVar11 = reinterpret_cast<longlong ****>(FUN_140e361a4(0xa0));
        local_res18 = pppplVar11;
        if (pppplVar11 != (longlong ****)0x0) {
            *pppplVar11 = (longlong ***)0x0;
            pppplVar11[1] = (longlong ***)0x0;
            *(undefined4 *)(pppplVar11 + 1) = 1;
            *(undefined4 *)((longlong)pppplVar11 + 0xc) = 1;
            *pppplVar11 = (longlong ***)std__Ref_count_obj2_vftable;
            if (pppplVar17 != (longlong ****)0x0) {
                atomicIncUses(pppplVar17);
            }
            if (pppplVar18 != (longlong ****)0x0) {
                atomicIncUses(pppplVar18);
            }
            local_c8 = pppplVar9;
            pppplStack_c0 = pppplVar17;
            local_a8 = pppplVar10;
            local_a0 = pppplVar18;
            /* Ghidra 4211: cast (longlong *)&local_a8 — trung gian */
            FUN_1403e9960(reinterpret_cast<undefined8 *>(pppplVar11 + 2),
                         reinterpret_cast<undefined8 *>(&local_a8),
                         reinterpret_cast<undefined8 *>(&local_c8));
            pppplVar16 = pppplVar11;
        }
        break;
    default:
        /* Ghidra 4215-4232: release engine copy — uses-dec qua
         * pppplStack_90 nhưng weak-dec/vft[1] qua pppplVar11 (=
         * pppplStack_90 tại điểm đó, src 3949) — artifact thanh ghi
         * = releaseControlBlock(pppplStack_90) */
        releaseControlBlock(reinterpret_cast<undefined8 *>(pppplStack_90));
        /* fallthrough */
    LAB_1403ed882:
        /* QMessageLogger — AndroidDecrypt.cpp:114 (0x72), QtMsgType 4 */
        qInfo() << "Current TEE: None";
        pppplVar11 = reinterpret_cast<longlong ****>(FUN_140e361a4(0x38));
        local_res18 = pppplVar11;
        if (pppplVar11 != (longlong ****)0x0) {
            *pppplVar11 = (longlong ***)0x0;
            pppplVar11[1] = (longlong ***)0x0;
            *(undefined4 *)(pppplVar11 + 1) = 1;
            *(undefined4 *)((longlong)pppplVar11 + 0xc) = 1;
            *pppplVar11 = (longlong ***)std__Ref_count_obj2_vftable;
            if (pppplVar17 != (longlong ****)0x0) {
                atomicIncUses(pppplVar17);
            }
            if (pppplVar18 != (longlong ****)0x0) {
                atomicIncUses(pppplVar18);
            }
            local_c8 = pppplVar9;
            pppplStack_c0 = pppplVar17;
            local_a8 = pppplVar10;
            local_a0 = pppplVar18;
            FUN_1403e9870(reinterpret_cast<undefined8 *>(pppplVar11 + 2),
                         reinterpret_cast<undefined8 *>(&local_a8),
                         reinterpret_cast<undefined8 *>(&local_c8));
            pppplVar16 = pppplVar11;
        }
    }
    /* Ghidra 4269-4271: tee pair = {ctrl3+2, ctrl3} */
    pppplVar9 = pppplVar16 + 2;
    local_b8 = pppplVar9;
    pppplStack_b0 = pppplVar16;
LAB_1403ed945:
    /* Ghidra 4273-4274: gate — tee null hoặc vft[1](tee obj) fail
     * (cVar5 = (*(code *)(*pppplVar9)[1])(pppplVar9)) → fold thành
     * null-check + vft[1] call trước if gộp (idiom vt[] như releaseControlBlock) */
    if (pppplVar9 != (longlong ****)0x0) {
        char (**vt)(void *) = *reinterpret_cast<char (***)(void *)>(pppplVar9);
        cVar5 = vt[1](pppplVar9);
    }
    if ((pppplVar9 == (longlong ****)0x0) || (cVar5 == '\0')) {
        /* QMessageLogger — AndroidDecrypt.cpp:148 (0x94), QtMsgType 2 */
        qWarning() << "Failed initializing android decrypt TEE";
LAB_1403edae4:
        *param_1 = 0;
    }
    else {
        uVar12 = FUN_140418e30(reinterpret_cast<longlong>(pppplVar10),
                               reinterpret_cast<longlong>(pppplVar9));
        if ((char)uVar12 == '\0') {
            /* QMessageLogger — AndroidDecrypt.cpp:153 (0x99), QtMsgType 2 */
            qWarning() << "Failed initializing android decrypt REE";
            goto LAB_1403edae4;
        }
        /* Ghidra 4296-4312: finalBlock 0x48 — double-write artifact
         * ([2],[4],[6],[8] ghi 2 lần; [0] = shared_null_exref) — giữ NGUYÊN VĂN */
        pppplVar9 = reinterpret_cast<longlong ****>(FUN_140e361a4(0x48));
        if (pppplVar9 != (longlong ****)0x0) {
            pppplVar9[2] = (longlong ***)0x0;
            pppplVar9[4] = (longlong ***)0x0;
            pppplVar9[6] = (longlong ***)0x0;
            pppplVar9[8] = (longlong ***)0x0;
            *pppplVar9 = (longlong ***)shared_null_exref;
            pppplVar9[1] = (longlong ***)0x0;
            pppplVar9[2] = (longlong ***)0x0;
            pppplVar9[3] = (longlong ***)0x0;
            pppplVar9[4] = (longlong ***)0x0;
            pppplVar9[5] = (longlong ***)0x0;
            pppplVar9[6] = (longlong ***)0x0;
            pppplVar9[7] = (longlong ***)0x0;
            pppplVar9[8] = (longlong ***)0x0;
            pppplVar13 = pppplVar9;
        }
        local_res18 = pppplVar13;
        FUN_1403eb1a0(reinterpret_cast<undefined8 *>(pppplVar13 + 1),
                     reinterpret_cast<undefined8 *>(&local_b8));
        FUN_1403eb110(reinterpret_cast<undefined8 *>(pppplVar13 + 3),
                     reinterpret_cast<undefined8 *>(&local_70));
        /* Ghidra 4316-4342: ctrl3 = control block 0x38 — ops pair cho
         * FUN_140448050 (Operations ctor): {ctrl2 pair, tee pair} */
        pppplVar9 = reinterpret_cast<longlong ****>(FUN_140e361a4(0x38));
        local_a8 = pppplVar9;
        if (pppplVar9 == (longlong ****)0x0) {
            pppplVar9 = (longlong ****)0x0;
        }
        else {
            *pppplVar9 = (longlong ***)0x0;
            pppplVar9[1] = (longlong ***)0x0;
            *(undefined4 *)(pppplVar9 + 1) = 1;
            *(undefined4 *)((longlong)pppplVar9 + 0xc) = 1;
            *pppplVar9 = (longlong ***)std__Ref_count_obj2_vftable;
            if (pppplVar16 != (longlong ****)0x0) {
                atomicIncUses(pppplVar16);   /* ++_Uses tee ctrl */
            }
            local_c8 = local_b8;
            pppplStack_c0 = pppplStack_b0;
            if (pppplVar18 != (longlong ****)0x0) {
                atomicIncUses(pppplVar18);   /* ++_Uses ctrl2 */
            }
            local_98 = pppplVar10;
            pppplStack_90 = pppplVar18;
            FUN_140448050(reinterpret_cast<undefined8 *>(pppplVar9 + 2),
                         reinterpret_cast<undefined8 *>(&local_98),
                         reinterpret_cast<undefined8 *>(&local_c8));
        }
        pppplVar13[5] = reinterpret_cast<longlong ***>(pppplVar9 + 2);
        ppplVar4 = pppplVar13[6];
        pppplVar13[6] = (longlong ***)pppplVar9;
        if (ppplVar4 != (longlong ***)0x0) {
            releaseControlBlock(reinterpret_cast<undefined8 *>(ppplVar4));
        }
        *param_1 = reinterpret_cast<undefined8>(pppplVar13);
    }
    /* Ghidra 4366-4437: release tail — tee → ctrl2 → ctrl1 → engine */
    releaseControlBlock(reinterpret_cast<undefined8 *>(pppplVar16));
    releaseControlBlock(reinterpret_cast<undefined8 *>(pppplVar18));
    releaseControlBlock(reinterpret_cast<undefined8 *>(pppplVar17));
    releaseControlBlock(reinterpret_cast<undefined8 *>(pppplStack_80));
LAB_1403ed24d:
    FUN_14019d4a0(reinterpret_cast<longlong>(local_res20));
    return reinterpret_cast<undefined8 *>(local_res20);
}

/* ============================================================================
 * [VA: 0x1403edc40 | MOBILeditForensic.exe.c:639584 | FUN_1403edc40]
 * Reconstructed: QMap::createNode — cấp phát node mới qua QMapDataBase_
 *                createNode(data, 0x1c0, 8, parent, hint), ghi key *keyPtr
 *                vào +0x18, copy value qua FUN_1403e9c70 vào +0x20.
 * Original unit: AndroidDecrypt.cpp (không logger)
 * Ghidra: pQVar1 + 0x18/+0x20 = char* arithmetic trên QMapNodeBase opaque
 *   (@94); key@+0x18 / value@+0x20 theo layout Color* @3075-3077; fwd @151
 *   (param names data/keyPtr/valueSrc/parent/hint). INFERRED: tên symbol.
 * ============================================================================ */
QMapNodeBase *FUN_1403edc40(QMapDataBase *data, uint32_t *keyPtr,
                           uint32_t *valueSrc, QMapNodeBase *parent, bool hint)
{
    QMapNodeBase *pQVar1 = QMapDataBase_createNode(data, 0x1c0, 8, parent, hint);
    *reinterpret_cast<uint32_t *>(
        reinterpret_cast<char *>(pQVar1) + 0x18) = *keyPtr;
    FUN_1403e9c70(reinterpret_cast<undefined4 *>(
                      reinterpret_cast<char *>(pQVar1) + 0x20), valueSrc);
    return pQVar1;
}

/* ============================================================================
 * [FID Helper | MOBILeditForensic.exe.c:639599 | deallocate]
 * Reconstructed: deallocate — library function, multiple matches cùng base
 *                name (xem comment Ghidra bên dưới); KHÔNG tính trong 242
 *                marker VA; giữ vị trí nguồn .c:4457-4482. Element size =
 *                0xC0 (Blob6Strings).
 * Original unit: AndroidDecrypt.cpp
 * Ghidra: capBytes = param_3 * 0xC0; nếu > 0xFFF ⇒ raw = *(param_2 - 8)
 *   (block header), sanity gap ≤ 0x1F → _invalid_parameter_noinfo_noreturn;
 *   FUN_140e3676c(pvVar1) (Ghidra: thunk_FUN_140e3676c — cùng idiom
 *   freeVectorBlock).
 * ============================================================================ */
// Library Function - Multiple Matches With Same Base Name
//  public: void __cdecl std::allocator<struct `protected: int __cdecl GSI1::readHash(unsigned
// short,long,long) __ptr64'::`2'::FileSymbolInfo>::deallocate(struct `protected: int __cdecl
// GSI1::readHash(unsigned short,long,long) __ptr64'::`2'::FileSymbolInfo * __ptr64 const,unsigned
// __int64) __ptr64
//  public: void __cdecl std::allocator<struct GSISymbolEntry>::deallocate(struct GSISymbolEntry *
// __ptr64 const,unsigned __int64) __ptr64
//
// Library: Visual Studio 2019 Release

void deallocate(undefined8 param_1, void *param_2, longlong param_3)
{
    void *pvVar1;

    pvVar1 = param_2;
    if ((0xfff < (ulonglong)(param_3 * 0xc0)) &&
        (pvVar1 = *(void **)((longlong)param_2 + -8),
         0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)pvVar1)))) {
        // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
    }
    FUN_140e3676c(pvVar1);
}

/* ============================================================================
 * [VA: 0x1403edd10 | MOBILeditForensic.exe.c:639627 | FUN_1403edd10]
 * Reconstructed: node-dtor QHash — nhả control block std::shared_ptr tại
 *                param_1+0x30 (_Uses dec → vft[0] destroy object; _Weak dec
 *                → vft[1] dispose block — idiom releaseControlBlock @191),
 *                rồi dtor QString tại +0x10.
 * Original unit: AndroidDecrypt.cpp (không logger)
 * Ghidra: 2 WARNING jumptable @src 4513-4514 giữ nguyên; không cần fwd
 *   (def .c:4484 trước use @4574 trong FUN_1403eddf0). Pass cho
 *   QHashData_free_helper tại eddf0. INFERRED: tên symbol.
 * ============================================================================ */
void FUN_1403edd10(longlong param_1)
{
    /* Ghidra 4494-4512: ctrl = *(param_1 + 0x30); LOCK/UNLOCK quanh
     * _Uses--/vft[0](ctrl) + _Weak--/vft[1](ctrl) → releaseControlBlock
     * idiom (@191: atomicDecAndTestOld) */
    releaseControlBlock(reinterpret_cast<undefined8 *>(
        *reinterpret_cast<undefined8 *>(param_1 + 0x30)));
    // WARNING: Could not recover jumptable at 0x0001403edd6a. Too many branches
    // WARNING: Treating indirect jump as call
    reinterpret_cast<QString *>(param_1 + 0x10)->~QString();
}

/* ============================================================================
 * [VA: 0x1403edd80 | MOBILeditForensic.exe.c:639663 | FUN_1403edd80]
 * Reconstructed: QMapDataBase destroy-root — nếu root tại data+0x10 khác 0:
 *                destroy value blob root+0x20 (FUN_1403a0ce0 — KeymasterBlob
 *                0x1A0 B, free 12 MsvcString), destroy subtree VALUE left
 *                (+0x08) / right (+0x10) qua FUN_1403a7950 (đệ quy), rồi
 *                QMapDataBase_freeTree(data, root, 8); sau đó freeData.
 * Original unit: AndroidDecrypt.cpp (không logger)
 * Ghidra: 2 WARNING jumptable @src 4536-4537 giữ nguyên; lVar1 = root;
 *   fwd @153 (param name data); a0ce0 decl @45 ghi rõ "dùng cho value map
 *   node +0x20 ... (edd80/eb550)". Called từ edee0 khi refcount old == 1.
 *   INFERRED: tên symbol.
 * ============================================================================ */
void FUN_1403edd80(QMapDataBase *data)
{
    longlong lVar1 = *reinterpret_cast<longlong *>(
        reinterpret_cast<char *>(data) + 0x10);
    if (lVar1 != 0) {
        FUN_1403a0ce0(reinterpret_cast<void *>(lVar1 + 0x20));
        if (*reinterpret_cast<longlong *>(lVar1 + 8) != 0) {
            FUN_1403a7950(*reinterpret_cast<longlong *>(lVar1 + 8));
        }
        if (*reinterpret_cast<longlong *>(lVar1 + 0x10) != 0) {
            FUN_1403a7950(*reinterpret_cast<longlong *>(lVar1 + 0x10));
        }
        QMapDataBase_freeTree(data, reinterpret_cast<QMapNodeBase *>(lVar1), 8);
    }
    // WARNING: Could not recover jumptable at 0x0001403edddb. Too many branches
    // WARNING: Treating indirect jump as call
    QMapDataBase_freeData(data);
}

/* ============================================================================
 * [VA: 0x1403eddf0 | MOBILeditForensic.exe.c:639687 | FUN_1403eddf0]
 * Reconstructed: dtor node chain QMap (đệ quy) — mỗi node:
 *                (1) list slot +0x20: refcount 0 (hoặc dec old==1) → destroy
 *                    các QString element từ cuối (index size-1 xuống N) +
 *                    QListData_dispose;
 *                (2) hash slot +0x28: refcount 0 (hoặc dec old==1) →
 *                    QHashData_free_helper(hash, FUN_1403edd10);
 *                (3) đệ quy left child (+0x08), rồi loop sang right (+0x10).
 * Original unit: AndroidDecrypt.cpp (không logger)
 * Ghidra: `Data` = Ghidra placeholder struct (big-export .c:4946 — "PlaceHolder
 *   Structure", sizeof 1) → char* byte arithmetic; layout: ref@+0x00, N@+0x08,
 *   size@+0xC, QString elements@+0x10 (8 B/element); refcount dec = bare
 *   idiom ec090 (@2772-2777: LOCK/UNLOCK → const oldValue); giữ labels
 *   LAB_1403ede2d/LAB_1403ede9b + shape do/while(true); `Data *this` →
 *   rename pThis; left-recursion +0x08, tail-loop right +0x10; fwd @155
 *   (param name node). INFERRED: tên symbol.
 * ============================================================================ */
void FUN_1403eddf0(longlong node)
{
    int *piVar2;
    int iVar1;
    Data *pDVar3;
    char *pThis;

    do {
        piVar2 = *reinterpret_cast<int **>(node + 0x20);
        if (*piVar2 == 0) {
LAB_1403ede2d:
            pDVar3 = *reinterpret_cast<Data **>(node + 0x20);
            iVar1 = *reinterpret_cast<int *>(
                reinterpret_cast<char *>(pDVar3) + 0x08);
            pThis = reinterpret_cast<char *>(pDVar3) +
                    static_cast<longlong>(*reinterpret_cast<int *>(
                        reinterpret_cast<char *>(pDVar3) + 0x0C)) * 8 + 0x10;
            while (pThis != reinterpret_cast<char *>(pDVar3) +
                            static_cast<longlong>(iVar1) * 8 + 0x10) {
                pThis = pThis + -8;
                reinterpret_cast<QString *>(pThis)->~QString();
            }
            QListData_dispose(pDVar3);
        }
        else if (*piVar2 != -1) {
            const int oldValue = *piVar2;   /* Ghidra: LOCK()/UNLOCK() */
            *piVar2 = oldValue - 1;
            if (oldValue == 1) goto LAB_1403ede2d;
        }
        iVar1 = *reinterpret_cast<int *>(
            *reinterpret_cast<longlong *>(node + 0x28) + 0x10);
        if (iVar1 == 0) {
LAB_1403ede9b:
            QHashData_free_helper(
                reinterpret_cast<QHashData *>(
                    *reinterpret_cast<longlong *>(node + 0x28)),
                FUN_1403edd10);
        }
        else if (iVar1 != -1) {
            piVar2 = reinterpret_cast<int *>(
                *reinterpret_cast<longlong *>(node + 0x28) + 0x10);
            const int oldValue = *piVar2;   /* Ghidra: LOCK()/UNLOCK() */
            *piVar2 = oldValue - 1;
            if (oldValue == 1) goto LAB_1403ede9b;
        }
        if (*reinterpret_cast<longlong *>(node + 8) != 0) {
            FUN_1403eddf0(*reinterpret_cast<longlong *>(node + 8));
        }
        node = *reinterpret_cast<longlong *>(node + 0x10);
        if (node == 0) {
            return;
        }
    } while (true);
}

/* ============================================================================
 * [VA: 0x1403edee0 | MOBILeditForensic.exe.c:639740 | FUN_1403edee0]
 * Reconstructed: QMap detach (COW) — nếu refcount old-data ≥ 2: createData()
 *                data mới, clone root tree qua FUN_1403ecea0(old root, new),
 *                store vào new+0x10 + QMapNodeBase_setParent(clone, new+0x08);
 *                rồi nhả old data (refcount dec; old==1 → FUN_1403edd80 destroy
 *                tree + freeData); *mapHeader = new; recalcMostLeftNode(new).
 * Original unit: AndroidDecrypt.cpp (không logger)
 * Ghidra: gate `*(uint *)*param_1 < 2` → return; rename this→newData,
 *   this_00→pThis_00; `*(QMapNodeBase **)(this + 0x10)` / `(QMapNodeBase *)
 *   (this + 8)` = char* arithmetic trên QMapDataBase opaque (@95); root đọc
 *   dưới Color* tại oldData+0x10 (member đầu node = Color, @3075-3078);
 *   refcount old-data 0/-1/dec = bare idiom (ec090); fwd @154 (param name
 *   mapHeader). INFERRED: tên symbol.
 * ============================================================================ */
void FUN_1403edee0(longlong *mapHeader)
{
    int iVar1;
    int *piVar2;
    QMapDataBase *newData;
    QMapNodeBase *pThis_00;

    if (*reinterpret_cast<uint *>(*mapHeader) < 2) {
        return;
    }
    newData = QMapDataBase_createData();
    if (*reinterpret_cast<Color **>(*mapHeader + 0x10) != (Color *)0x0) {
        pThis_00 = FUN_1403ecea0(*reinterpret_cast<Color **>(*mapHeader + 0x10),
                                 newData);
        *reinterpret_cast<QMapNodeBase **>(
            reinterpret_cast<char *>(newData) + 0x10) = pThis_00;
        QMapNodeBase_setParent(pThis_00, reinterpret_cast<QMapNodeBase *>(
            reinterpret_cast<char *>(newData) + 0x08));
    }
    piVar2 = reinterpret_cast<int *>(*mapHeader);
    if (*piVar2 != 0) {
        if (*piVar2 == -1) goto LAB_1403edf4a;
        const int oldValue = *piVar2;     /* Ghidra: LOCK()/UNLOCK() */
        *piVar2 = oldValue - 1;
        if (oldValue != 1) goto LAB_1403edf4a;
    }
    FUN_1403edd80(reinterpret_cast<QMapDataBase *>(*mapHeader));
LAB_1403edf4a:
    *mapHeader = reinterpret_cast<longlong>(newData);
    QMapDataBase_recalcMostLeftNode(newData);
}

/* ============================================================================
 * [VA: 0x1403edf70 | MOBILeditForensic.exe.c:639775 | FUN_1403edf70]
 * Reconstructed: default password từ serial — serial rỗng ⇒ qCritical(62, 0x3e)
 *                "Cannot compute default password from empty serialno" + out
 *                param_1 = MsvcString SSO rỗng (0/0/0/0xF/NUL verbatim);
 *                ngược lại: QByteArray::toStdString(param_2) → nối
 *                "aessecurity" (grow qua FUN_140305a70 nếu cap-size < 0xB,
 *                không thì memmove + NUL) → move 4 word vào vùng local_b8 →
 *                pad '0' đến size % 0x10 == 0 (FUN_14030e3d0 grow-path hoặc
 *                memset 0x30 + NUL) → FUN_1403e88e0 (appendConcat3, mode 0:
 *                d1=local_70/n1=local_68, d2=&DAT_141ce6908/n2=0x10,
 *                d3=local_90=0, flag3=0) → QByteArray::fromStdString
 *                (local_res18) → toHex → toStdString (sret &local_60) →
 *                clear 2 vùng string + free block local_b8.
 * Original unit: AndroidDecrypt.cpp (1 qCritical logger — FOLD)
 * Ghidra: plVar4 = QByteArray::toStdString(param_2) — sret buffer INFERRED =
 *   vùng local_40/uStack_3f/local_30/uStack_28; clearMsvcStringAt(&local_40)
 *   @src 4702-4715 và clearMsvcStringAt(&local_60) @src 4745-4758 (helper
 *   @268 — free-then-reset khớp exact); free block local_b8 @src 4759-4768
 *   (KHÔNG reset) = verbatim. local_res18 = `basic_string<> local_res18[8]` —
 *   sret slot, nguồn UNKNOWN (precedent KinibiTee.cpp:476-478). Ghidra
 *   undefined7 (uStackX_11/uStack_5f/uStack_3f) → undefined8.
 *   (ulonglong)(byte)local_res10 @src 4684/4718 = register noise →
 *   static_cast<ulonglong>(*reinterpret_cast<byte *>(&local_res10)). local_88
 *   unused. INFERRED: tên symbol.
 * ============================================================================ */
undefined8 *FUN_1403edf70(undefined8 *param_1, QByteArray *param_2)
{
    void *pvVar1;
    longlong lVar2;
    undefined8 *puVar3;
    longlong *plVar4;
    longlong *plVar5;
    QByteArray *pQVar6;
    undefined8 ****ppppuVar7;
    void *pvVar8;
    ulonglong _Size;
    QByteArray local_res10;
    undefined8 uStackX_11;                       /* Ghidra: undefined7 — 7 byte
                                                 * còn lại của union */
    undefined8 local_res18[8];                    /* Ghidra: basic_string<>
                                                 * local_res18[8] — sret slot;
                                                 * nguồn UNKNOWN */
    undefined8 ***local_b8;
    longlong lStack_b0;
    longlong local_a8;
    ulonglong uStack_a0;
    undefined8 local_90;
    undefined8 local_88;
    undefined *local_80;
    undefined8 local_78;
    undefined8 ***local_70;
    longlong local_68;
    undefined1 local_60;
    undefined8 uStack_5f;                         /* Ghidra: undefined7 */
    undefined8 local_50;
    ulonglong uStack_48;
    undefined1 local_40;
    undefined8 uStack_3f;                         /* Ghidra: undefined7 */
    undefined8 local_30;
    ulonglong uStack_28;

    if (*reinterpret_cast<int *>(
            *reinterpret_cast<longlong *>(param_2) + 4) == 0) {
        /* QMessageLogger — AndroidDecrypt.cpp:62 (0x3e), QtMsgType 3 */
        qCritical() << "Cannot compute default password from empty serialno";
        /* Ghidra 4664-4673: FUN_1400e1f80 + FUN_140565240(logger, stream, 3,
         * "...", 0x3e) + operator<< chain + CONCAT71 stream-dtor tail
         * (vft[0](p,1)) → folded RAII */
        *param_1 = 0;
        param_1[1] = 0;
        param_1[2] = 0;
        param_1[3] = 0xf;
        *reinterpret_cast<undefined1 *>(param_1) = 0;
    }
    else {
        /* Ghidra 4681: plVar4 = QByteArray::toStdString(param_2) — sret buffer
         * = vùng local_40/uStack_3f/local_30/uStack_28 (INFERRED) */
        plVar4 = reinterpret_cast<longlong *>(
            QByteArray::toStdString(param_2));
        lVar2 = plVar4[2];
        if (static_cast<ulonglong>(plVar4[3] - lVar2) < 0xb) {
            plVar4 = reinterpret_cast<longlong *>(
                FUN_140305a70(reinterpret_cast<MsvcStdString *>(plVar4), 0xb,
                              static_cast<ulonglong>(
                                  *reinterpret_cast<byte *>(&local_res10)),
                              "aessecurity", 0xb));
        }
        else {
            plVar4[2] = lVar2 + 0xb;
            plVar5 = plVar4;
            if (0xf < static_cast<ulonglong>(plVar4[3])) {
                plVar5 = reinterpret_cast<longlong *>(*plVar4);
            }
            memmove(reinterpret_cast<void *>(
                        reinterpret_cast<longlong>(plVar5) + lVar2),
                    "aessecurity", 0xb);
            *reinterpret_cast<undefined1 *>(
                reinterpret_cast<longlong>(plVar5) + lVar2 + 0xb) = 0;
        }
        local_b8 = reinterpret_cast<undefined8 ***>(*plVar4);
        lStack_b0 = plVar4[1];
        local_a8 = plVar4[2];
        uStack_a0 = plVar4[3];
        plVar4[2] = 0;
        plVar4[3] = 0xf;
        *reinterpret_cast<undefined1 *>(plVar4) = 0;
        clearMsvcStringAt(reinterpret_cast<char *>(&local_40));
        _Size = 0x10 - static_cast<ulonglong>(
            static_cast<uint>(local_a8) & 0xf);
        if (uStack_a0 - local_a8 < _Size) {
            FUN_14030e3d0(reinterpret_cast<MsvcStdString *>(&local_b8), _Size,
                         static_cast<ulonglong>(
                             *reinterpret_cast<byte *>(&local_res10)),
                         _Size, '0');
        }
        else {
            ppppuVar7 = reinterpret_cast<undefined8 ****>(&local_b8);
            if (0xf < uStack_a0) {
                ppppuVar7 = reinterpret_cast<undefined8 ****>(local_b8);
            }
            pvVar8 = reinterpret_cast<void *>(
                reinterpret_cast<longlong>(ppppuVar7) + local_a8);
            local_a8 = _Size + local_a8;
            memset(pvVar8, 0x30, _Size);
            *reinterpret_cast<undefined1 *>(
                reinterpret_cast<longlong>(pvVar8) + _Size) = 0;
        }
        local_90 = 0;
        local_88 = 0;
        local_80 = &DAT_141ce6908;
        local_78 = 0x10;
        local_70 = reinterpret_cast<undefined8 ***>(&local_b8);
        if (0xf < uStack_a0) {
            local_70 = local_b8;
        }
        local_68 = local_a8;
        FUN_1403e88e0(reinterpret_cast<MsvcStdString *>(&local_60), 0,
                      reinterpret_cast<const char *>(local_70),
                      static_cast<uint64_t>(local_68),
                      reinterpret_cast<const char *>(local_80), local_78,
                      reinterpret_cast<const char *>(local_90), 0);
        pQVar6 = reinterpret_cast<QByteArray *>(QByteArray::fromStdString(local_res18));
        pQVar6 = QByteArray::toHex(pQVar6);
        QByteArray::toStdString(pQVar6);
        (&local_res10)->~QByteArray();
        reinterpret_cast<QByteArray *>(local_res18)->~QByteArray();
        clearMsvcStringAt(reinterpret_cast<char *>(&local_60));
        if (0xf < uStack_a0) {
            ppppuVar7 = reinterpret_cast<undefined8 ****>(local_b8);
            if ((0xfff < uStack_a0 + 1) &&
                (ppppuVar7 = reinterpret_cast<undefined8 ****>(local_b8[-1]),
                 0x1f < static_cast<ulonglong>(
                     reinterpret_cast<longlong>(local_b8) +
                     (-8 - reinterpret_cast<longlong>(ppppuVar7))))) {
                /* WARNING: Subroutine does not return */
                _invalid_parameter_noinfo_noreturn();
            }
            FUN_140e3676c(ppppuVar7);
        }
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403ee2e0 | MOBILeditForensic.exe.c:639921 | FUN_1403ee2e0]
 * Reconstructed: dispatch decrypt-with-password — FUN_1403ec310(map, userId):
 *                *val == 0 → gọi lại ec310; *val == 1 → bVar7 = (param_2[2]
 *                == 0), ngược lại bVar7 = (param_2[2] != 0); gộp CONCAT71 vào
 *                piVar3. bVar7 == true → FUN_1404184b0(param_1[3]): == 1 →
 *                return FUN_1403eed70(...); (kind−2) ∈ {0,1} → FUN_1403ee390
 *                + CONCAT71(extraout_var, bVar1); còn lại → return piVar3 &
 *                ~0xFF (mask byte thấp).
 * Original unit: AndroidDecrypt.cpp (không logger)
 * Ghidra: ec310 trả undefined* (@3021) → cast (int*); CONCAT71 render =
 *   LO | (HI7 << 8) (precedent @3379); extraout_var = Ghidra local không ghi
 *   trong hàm (artifact) → giữ nguyên trong CONCAT71 + note; FUN_1404184b0
 *   INFERRED (big-export .c:672086). INFERRED: tên symbol.
 * ============================================================================ */
ulonglong FUN_1403ee2e0(longlong *param_1, undefined8 *param_2,
                        undefined8 param_3, undefined8 ****param_4)
{
    byte bVar1;
    uint uVar2;
    int *piVar3;
    undefined8 uVar4;
    undefined8 extraout_var = 0;           /* Ghidra: undefined7 — local không
                                           * được ghi (artifact) */
    ulonglong uVar5;
    uint uVar6;
    bool bVar7;

    uVar6 = (uint)param_3;
    piVar3 = (int *)FUN_1403ec310(param_1, uVar6);
    if (*piVar3 != 0) {
        piVar3 = (int *)FUN_1403ec310(param_1, uVar6);
        if (*piVar3 == 1) {
            bVar7 = param_2[2] == 0;
        }
        else {
            bVar7 = param_2[2] != 0;
        }
        piVar3 = (int *)((ulonglong)bVar7 |
                         (((ulonglong)piVar3 >> 8) << 8));
                                  /* Ghidra: CONCAT71((int7)((ulonglong)piVar3
                                   * >> 8), bVar7) */
        if (bVar7 != false) {
            uVar4 = FUN_1404184b0(param_1[3]);
            if ((int)uVar4 == 1) {
                uVar5 = FUN_1403eed70((longlong)param_1, param_2, param_3,
                                      reinterpret_cast<undefined8>(param_4));
                return uVar5;
            }
            uVar2 = (int)uVar4 - 2;
            piVar3 = (int *)(ulonglong)uVar2;
            if ((uVar2 == 0) || (uVar2 == 1)) {
                bVar1 = FUN_1403ee390((longlong)param_1, param_2, uVar6,
                                      param_4);
                return static_cast<ulonglong>(bVar1) |
                       (static_cast<ulonglong>(extraout_var) << 8);
                        /* Ghidra: CONCAT71(extraout_var, bVar1) */
            }
        }
    }
    return (ulonglong)piVar3 & 0xffffffffffffff00;
}

/* ============================================================================
 * [VA: 0x1403ee390 | MOBILeditForensic.exe.c:639964 | FUN_1403ee390]
 * Reconstructed: decrypt user blob — move pair {obj,ctrl} param_1+0x28/+0x30
 *                vào vùng local_218 (44b9a0); init vùng local_168;
 *                FUN_1404508a0(pair, &local_168, userId, path); copy vector
 *                param_2 → &local_208 (293c50); gate 450970 (puVar7[2]==0 →
 *                LAB_1403ee523, bVar6=false); free MsvcString local_1c8 nếu
 *                cap>0xF; bVar6 → 44c920 move-from-ppvVar8 (self-move guard
 *                &local_208 != ppvVar8) + free local_1c8; logger A qWarning(
 *                459) "User <id> has no password, but trying to decrypt with
 *                <str>" → bVar22=0 → LAB_1403eecb2; ngược lại init vùng
 *                local_238/258; local_164 != 0 && local_160 == 0 → strlen
 *                "Android FBE credential hash" + FUN_1400ff800 + 44ede0
 *                move-from + free local_1a8/local_1e8 + SSO-growth
 *                "compelson-auth-token" (cap<0x14 → max(cap+cap>>1, 0x1f);
 *                overflow → DAT_8000000000000027 → LAB_1403ee8da; literals
 *                0x6f736c65706d6f63/0x742d687475612d6e/0x6e656b6f) →
 *                LAB_1403ee99d; local_e0 != 0 → 44c680 + 4548f0 move-from +
 *                free local_1a8/local_1c8/local_1e8; FUN_1403ec3e0(param_1,
 *                &local_188, 3, userId); rỗng → logger C qWarning(475) "User
 *                <id>: Failed reading unlockUser key data " + bVar22=0; khác
 *                → loop blob stride 0xC0 (452ba0 + FUN_1403ef590, OR tích
 *                lũy); finally: ea540 clear vector local_188, free
 *                local_258/238/208 (mask & ~0xFF verbatim), eac00 clear vùng
 *                local_168, release ctrl local_210; return bVar22.
 * Original unit: AndroidDecrypt.cpp (2 qWarning logger — FOLD)
 * Ghidra: ~30 local + SSO-init block @src 4921-4953 verbatim; 44b9a0 move
 *   @src 4920; ctrl acquire @src 4912-4917 → atomicIncUses idiom (ec3e0
 *   @3239-3241); labels: ee523(4964), ee62a(5003), ee81d(5080), ee99d(5037),
 *   ee9a7(5160), eea9d(5194), ee8da(5104), ee98c(5141), eecb2(5282);
 *   CONCAT71 → LO | (HI7 << 8); `local_res8._0_4_ = 0` → local_res8 = 0
 *   (chỉ 4 byte đầu); logger A operand cuối = *QString::fromStdString(&
 *   local_res8) — nguồn UNKNOWN (chỉ init low-4-bytes @4911); Operations
 *   helpers 4508a0/450970/44c920/44ede0/44c680/4548f0/452ba0 = ext (sig
 *   call-site). INFERRED: tên symbol.
 * ============================================================================ */
byte FUN_1403ee390(longlong param_1, undefined8 *param_2, uint param_3,
                   undefined8 ****param_4)
{
    int *piVar1;
    undefined1 *puVar2;
    ulonglong uVar3;
    int iVar4;
    void *pvVar5;
    bool bVar6;
    undefined8 *puVar7;
    void **ppvVar8;
    longlong lVar9;
    QTextStream *pQVar10;
    QString *pQVar11;
    undefined8 *******pppppppuVar12;
    undefined1 *puVar13;
    char ****ppppcVar14;
    longlong *plVar15;
    ulonglong *puVar16;
    ulonglong uVar17;
    undefined8 ******ppppppuVar18;
    void *pvVar19;
    char *****pppppcVar20;
    char *****pppppcVar21;
    byte bVar22;
    ulonglong uVar23;
    size_t sVar24;
    undefined8 local_res8;
    undefined8 *local_res20;
    struct {
        undefined8 ******local_258;
        undefined8 ******ppppppuStack_250;
        undefined8 ******local_248;
        undefined8 ******ppppppuStack_240;
        char ****local_238;
        undefined8 uStack_230;
        undefined8 local_228;
        ulonglong local_220;
        undefined8 local_218;
        longlong *local_210;
        void *local_208;
        void *pvStack_200;
        void *local_1f8;
        void *pvStack_1f0;
        void *local_1e8;
        undefined8 uStack_1e0;
        undefined8 local_1d8;
        ulonglong uStack_1d0;
        union {
            struct {
                undefined1 local_1c8;
                uint8_t pad_1c7[7];
            };
            ulonglong uFull_1c8;
        };
        undefined8 uStack_1c0;
        undefined8 local_1b8;
        ulonglong uStack_1b0;
        union {
            struct {
                undefined1 local_1a8;
                uint8_t pad_1a7[7];
            };
            ulonglong uFull_1a8;
        };
        undefined8 uStack_1a0;
        undefined8 local_198;
        ulonglong uStack_190;
        longlong local_188;
        longlong local_180;
        longlong local_178;
        undefined8 local_170;
        undefined4 local_168;
        int local_164;
        char local_160;
        char pad_15f[7];
        undefined8 local_158;
        undefined8 uStack_150;
        undefined8 local_148;
        undefined8 uStack_140;
        undefined8 local_138;
        undefined8 local_130;
        undefined8 local_128;
        undefined8 local_120;
        undefined8 uStack_118;
        undefined8 local_110;
        undefined8 local_108;
        undefined8 local_100;
        undefined8 uStack_f8;
        undefined8 local_f0;
        undefined8 local_e8;
        longlong local_e0;
        undefined8 local_d8;
        undefined8 uStack_d0;
        undefined8 local_c8;
        undefined8 uStack_c0;
        undefined8 pad_b8;
        undefined8 local_b0;
        undefined8 uStack_a8;
        undefined8 local_a0;
        undefined8 local_98;
        undefined8 local_90;
        undefined8 uStack_88;
        undefined8 local_80;
        undefined8 local_78;
        undefined8 local_70;
        undefined8 uStack_68;
        undefined8 local_60;
        undefined8 local_58;
        undefined8 pad_50[2];
    } sf = {};
    auto &local_258 = sf.local_258;
    auto &ppppppuStack_250 = sf.ppppppuStack_250;
    auto &local_248 = sf.local_248;
    auto &ppppppuStack_240 = sf.ppppppuStack_240;
    auto &local_238 = sf.local_238;
    auto &uStack_230 = sf.uStack_230;
    auto &local_228 = sf.local_228;
    auto &local_220 = sf.local_220;
    auto &local_218 = sf.local_218;
    auto &local_210 = sf.local_210;
    auto &local_208 = sf.local_208;
    auto &pvStack_200 = sf.pvStack_200;
    auto &local_1f8 = sf.local_1f8;
    auto &pvStack_1f0 = sf.pvStack_1f0;
    auto &local_1e8 = sf.local_1e8;
    auto &uStack_1e0 = sf.uStack_1e0;
    auto &local_1d8 = sf.local_1d8;
    auto &uStack_1d0 = sf.uStack_1d0;
    auto &local_1c8 = sf.local_1c8;
    auto &local_1b8 = sf.local_1b8;
    auto &uStack_1b0 = sf.uStack_1b0;
    auto &local_1a8 = sf.local_1a8;
    auto &local_198 = sf.local_198;
    auto &uStack_190 = sf.uStack_190;
    auto &local_188 = sf.local_188;
    auto &local_180 = sf.local_180;
    auto &local_168 = sf.local_168;
    auto &local_164 = sf.local_164;
    auto &local_160 = sf.local_160;
    auto &local_158 = sf.local_158;
    auto &uStack_150 = sf.uStack_150;
    auto &local_148 = sf.local_148;
    auto &uStack_140 = sf.uStack_140;
    auto &local_138 = sf.local_138;
    auto &local_130 = sf.local_130;
    auto &local_128 = sf.local_128;
    auto &local_120 = sf.local_120;
    auto &uStack_118 = sf.uStack_118;
    auto &local_110 = sf.local_110;
    auto &local_108 = sf.local_108;
    auto &local_100 = sf.local_100;
    auto &uStack_f8 = sf.uStack_f8;
    auto &local_f0 = sf.local_f0;
    auto &local_e8 = sf.local_e8;
    auto &local_e0 = sf.local_e0;
    auto &local_d8 = sf.local_d8;
    auto &uStack_d0 = sf.uStack_d0;
    auto &local_c8 = sf.local_c8;
    auto &uStack_c0 = sf.uStack_c0;
    auto &local_b0 = sf.local_b0;
    auto &uStack_a8 = sf.uStack_a8;
    auto &local_a0 = sf.local_a0;
    auto &local_98 = sf.local_98;
    auto &local_90 = sf.local_90;
    auto &uStack_88 = sf.uStack_88;
    auto &local_80 = sf.local_80;
    auto &local_78 = sf.local_78;
    auto &local_70 = sf.local_70;
    auto &uStack_68 = sf.uStack_68;
    auto &local_60 = sf.local_60;
    auto &local_58 = sf.local_58;
    size_t sVar25;

    pppppcVar21 = (char *****)0x0;
    local_res8 = 0;                       /* Ghidra: local_res8._0_4_ = 0 —
                                           * chỉ 4 byte đầu */
    if (*reinterpret_cast<longlong *>(param_1 + 0x30) != 0) {
        atomicIncUses(reinterpret_cast<void *>(
            *reinterpret_cast<longlong *>(param_1 + 0x30)));
    }
    local_1e8 = *reinterpret_cast<void **>(param_1 + 0x28);
    uStack_1e0 = *reinterpret_cast<undefined8 *>(param_1 + 0x30);
    FUN_14044b9a0(reinterpret_cast<undefined8 *>(&local_218),
                  reinterpret_cast<undefined8 *>(&local_1e8));
    local_168 = 0;
    local_164 = 0xe;
    uStack_150 = 0;
    local_148 = 0;
    uStack_140 = 0xf;
    local_158 = 0;
    local_138 = 0;
    local_130 = 0;
    local_128 = 0;
    uStack_118 = 0;
    local_110 = 0;
    local_108 = 0xf;
    local_120 = 0;
    uStack_f8 = 0;
    local_f0 = 0;
    local_e8 = 0xf;
    local_100 = 0;
    uStack_d0 = 0;
    local_c8 = 0;
    uStack_c0 = 0xf;
    local_d8 = 0;
    uStack_a8 = 0;
    local_a0 = 0;
    local_98 = 0xf;
    local_b0 = 0;
    uStack_88 = 0;
    local_80 = 0;
    local_78 = 0xf;
    local_90 = 0;
    uStack_68 = 0;
    local_60 = 0;
    local_58 = 0xf;
    local_70 = 0;
    FUN_1404508a0(&local_218, (undefined8 ****)&local_168, (ulonglong)param_3,
                  param_4);
    FUN_140293c50(reinterpret_cast<void *>(&local_208), param_2);
    pppppcVar20 = pppppcVar21;
    if (local_1f8 == (void *)0x0) {
        puVar7 = FUN_140450970(reinterpret_cast<undefined8 *>(&local_218),
                              (undefined8 *)&local_1c8, (ulonglong)param_3);
        pppppcVar20 = (char *****)0x1;
        if (puVar7[2] == 0) goto LAB_1403ee523;
        bVar6 = true;
    }
    else {
LAB_1403ee523:
        bVar6 = false;
    }
    if ((pppppcVar20 != (char *****)0x0) && (0xf < uStack_1b0)) {
        pvVar5 = reinterpret_cast<void *>(sf.uFull_1c8);
        pvVar19 = pvVar5;
        if ((0xfff < uStack_1b0 + 1) &&
            (pvVar19 = *(void **)((longlong)pvVar5 + -8),
             0x1f < (ulonglong)((longlong)pvVar5 + (-8 - (longlong)pvVar19)))) {
            /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
        }
        FUN_140e3676c(pvVar19);
    }
    if (bVar6) {
        ppvVar8 = (void **)FUN_14044c920(reinterpret_cast<undefined8 *>(&local_218),
                                        (undefined8 *)&local_1c8,
                                        (longlong *)(param_1 + 0x38),
                                        (longlong *)(ulonglong)param_3);
        if (&local_208 != ppvVar8) {
            if ((void *)0xf < pvStack_1f0) {
                pvVar19 = local_208;
                if ((0xfff < (longlong)pvStack_1f0 + 1U) &&
                    (pvVar19 = *(void **)((longlong)local_208 + -8),
                     0x1f < (ulonglong)((longlong)local_208 +
                                        (-8 - (longlong)pvVar19)))) {
                    goto LAB_1403ee62a;
                }
                FUN_140e3676c(pvVar19);
            }
            local_208 = *ppvVar8;
            pvStack_200 = ppvVar8[1];
            local_1f8 = ppvVar8[2];
            pvStack_1f0 = ppvVar8[3];
            ppvVar8[2] = (void *)0x0;
            ppvVar8[3] = (void *)0xf;
            *reinterpret_cast<undefined1 *>(ppvVar8) = 0;
        }
        if (0xf < uStack_1b0) {
            pvVar5 = reinterpret_cast<void *>(sf.uFull_1c8);
            pvVar19 = pvVar5;
            if ((0xfff < uStack_1b0 + 1) &&
                (pvVar19 = *(void **)((longlong)pvVar5 + -8),
                 0x1f < (ulonglong)((longlong)pvVar5 + (-8 - (longlong)pvVar19)))) {
LAB_1403ee62a:
                /* WARNING: Subroutine does not return */
                _invalid_parameter_noinfo_noreturn();
            }
            FUN_140e3676c(pvVar19);
        }
    }
    if ((local_164 == 0) && (local_1f8 != (void *)0x0)) {
        /* QMessageLogger — AndroidDecrypt.cpp:459 (0x1cb), QtMsgType 2 */
        qWarning() << "User " << param_3
                  << " has no password, but trying to decrypt with "
                  << QString::fromStdString(
                         *reinterpret_cast<const MsvcStdString *>(&local_res8));
        /* Ghidra 5011-5023: FUN_1400e1f80 + FUN_140565240(logger, &local_res20,
         * 2, "c:\\Build\\...\\AndroidDecrypt.cpp", 0x1cb) + chain
         * QTextStream::operator<< ("User ", param_3, " has no password...",
         * pQVar11) + QString::~QString(&local_res8) + CONCAT44 stream-dtor
         * tail (**(code**)*local_res20)(local_res20,1) → folded RAII.
         * Operand cuối: src cast (basic_string<> *)&local_res8 — local_res8
         * chỉ init low-4-bytes @4911, nguồn UNKNOWN. */
        bVar22 = 0;
        goto LAB_1403eecb2;
    }
    uStack_230 = 0;
    local_228 = 0;
    local_220 = 0xf;
    local_238 = (char ****)0x0;
    ppppppuStack_250 = (undefined8 ******)0x0;
    local_248 = (undefined8 ******)0x0;
    ppppppuStack_240 = (undefined8 ******)0xf;
    local_258 = (undefined8 ******)0x0;
    pppppcVar20 = (char *****)local_238;
    if (local_164 == 0) {
LAB_1403ee99d:
        local_238 = (char ****)pppppcVar20;
        if (local_160 != '\0') goto LAB_1403ee9a7;
    }
    else {
        if (local_160 == '\0') {
            local_1e8 = (void *)0x0;
            uStack_1e0 = 0;
            local_1d8 = 0;
            uStack_1d0 = 0;
            sVar25 = 0xffffffffffffffff;
            do {
                sVar24 = sVar25 + 1;
                lVar9 = sVar25 + 1;
                sVar25 = sVar24;
            } while ("Android FBE credential hash"[lVar9] != '\0');
            FUN_1400ff800(reinterpret_cast<MsvcStdString *>(&local_1e8),
                          "Android FBE credential hash", sVar24);
            pppppppuVar12 =
                (undefined8 *******)
                FUN_14044ede0(&local_218, (ulonglong *)&local_1a8, &local_1e8,
                             &local_208);
            if (&local_258 != pppppppuVar12) {
                if ((undefined8 ******)0xf < ppppppuStack_240) {
                    ppppppuVar18 = local_258;
                    if ((0xfff < (longlong)ppppppuStack_240 + 1U) &&
                        (ppppppuVar18 = (undefined8 ******)local_258[-1],
                         0x1f < (ulonglong)((longlong)local_258 +
                                            (-8 - (longlong)ppppppuVar18)))) {
                        goto LAB_1403ee81d;
                    }
                    FUN_140e3676c(ppppppuVar18);
                }
                local_258 = *pppppppuVar12;
                ppppppuStack_250 = pppppppuVar12[1];
                local_248 = pppppppuVar12[2];
                ppppppuStack_240 = pppppppuVar12[3];
                pppppppuVar12[2] = (undefined8 ******)0x0;
                pppppppuVar12[3] = (undefined8 ******)0xf;
                *(undefined1 *)pppppppuVar12 = 0;
            }
            if (0xf < uStack_190) {
                pvVar5 = reinterpret_cast<void *>(sf.uFull_1a8);
                pvVar19 = pvVar5;
                if ((0xfff < uStack_190 + 1) &&
                    (pvVar19 = *(void **)((longlong)pvVar5 + -8),
                     0x1f < (ulonglong)((longlong)pvVar5 +
                                        (-8 - (longlong)pvVar19)))) {
LAB_1403ee81d:
                    /* WARNING: Subroutine does not return */
                    _invalid_parameter_noinfo_noreturn();
                }
                FUN_140e3676c(pvVar19);
            }
            local_198 = 0;
            uStack_190 = 0xf;
            local_1a8 = 0;
            if (0xf < uStack_1d0) {
                pvVar19 = local_1e8;
                if ((0xfff < uStack_1d0 + 1) &&
                    (pvVar19 = *(void **)((longlong)local_1e8 + -8),
                     0x1f < (ulonglong)((longlong)local_1e8 +
                                        (-8 - (longlong)pvVar19)))) {
                    /* WARNING: Subroutine does not return */
                    _invalid_parameter_noinfo_noreturn();
                }
                FUN_140e3676c(pvVar19);
            }
            uVar17 = local_220;
            if (local_220 < 0x14) {
                uVar23 = 0x7fffffffffffffff;
                if (0x7fffffffffffffff - (local_220 >> 1) < local_220) {
                    puVar13 = reinterpret_cast<undefined1 *>(static_cast<uintptr_t>(0x8000000000000027ULL));
LAB_1403ee8da:
                    ppppcVar14 = (char ****)FUN_140e361a4((size_t)puVar13);
                    if (ppppcVar14 == (char ****)0x0) goto LAB_1403ee98c;
                    pppppcVar21 = (char *****)((longlong)ppppcVar14 + 0x27U &
                                               0xffffffffffffffe0);
                    pppppcVar21[-1] = ppppcVar14;
                }
                else {
                    uVar3 = local_220 + (local_220 >> 1);
                    uVar23 = 0x1f;
                    if (0x1f < uVar3) {
                        uVar23 = uVar3;
                    }
                    puVar2 = (undefined1 *)(uVar23 + 1);
                    if (puVar2 != (undefined1 *)0x0) {
                        if ((undefined1 *)0xfff < puVar2) {
                            puVar13 = (undefined1 *)(uVar23 + 0x28);
                            if (puVar13 <= puVar2) {
                                /* WARNING: Subroutine does not return */
                                FUN_1400eab20();
                            }
                            goto LAB_1403ee8da;
                        }
                        pppppcVar21 =
                            (char *****)FUN_140e361a4((size_t)puVar2);
                    }
                }
                local_228 = 0x14;
                *pppppcVar21 = (char ****)0x6f736c65706d6f63;
                pppppcVar21[1] = (char ****)0x742d687475612d6e;
                *(undefined4 *)(pppppcVar21 + 2) = 0x6e656b6f;
                *(char *)((longlong)pppppcVar21 + 0x14) = '\0';
                pppppcVar20 = pppppcVar21;
                local_220 = uVar23;
                if (0xf < uVar17) {
                    pppppcVar21 = (char *****)local_238;
                    if ((0xfff < uVar17 + 1) &&
                        (pppppcVar21 = (char *****)local_238[-1],
                         (char *)0x1f < (char *)((longlong)local_238 +
                                                 (-8 - (longlong)pppppcVar21)))) {
LAB_1403ee98c:
                        /* WARNING: Subroutine does not return */
                        _invalid_parameter_noinfo_noreturn();
                    }
                    FUN_140e3676c(pppppcVar21);
                }
            }
            else {
                pppppcVar21 = &local_238;
                if (0xf < local_220) {
                    pppppcVar21 = (char *****)local_238;
                }
                local_228 = 0x14;
                memmove(pppppcVar21, "compelson-auth-token", 0x14);
                *(char *)((longlong)pppppcVar21 + 0x14) = '\0';
                pppppcVar20 = (char *****)local_238;
            }
            goto LAB_1403ee99d;
        }
LAB_1403ee9a7:
        if (local_e0 != 0) {
            uStack_1e0 = 0;
            local_1d8 = 0;
            uStack_1d0 = 0xf;
            local_1e8 = (void *)0x0;
            plVar15 = FUN_14044c680(&local_218, (longlong *)&local_1c8,
                                    &local_208, reinterpret_cast<longlong *>(&local_138));
            pppppppuVar12 =
                (undefined8 *******)
                FUN_1404548f0(&local_218, (ulonglong *)&local_1a8, plVar15,
                             (longlong)&local_168, (uint *)&local_1e8);
            if (&local_258 != pppppppuVar12) {
                if ((undefined8 ******)0xf < ppppppuStack_240) {
                    ppppppuVar18 = local_258;
                    if ((0xfff < (longlong)ppppppuStack_240 + 1U) &&
                        (ppppppuVar18 = (undefined8 ******)local_258[-1],
                         0x1f < (ulonglong)((longlong)local_258 +
                                            (-8 - (longlong)ppppppuVar18)))) {
                        goto LAB_1403eea9d;
                    }
                    FUN_140e3676c(ppppppuVar18);
                }
                local_258 = *pppppppuVar12;
                ppppppuStack_250 = pppppppuVar12[1];
                local_248 = pppppppuVar12[2];
                ppppppuStack_240 = pppppppuVar12[3];
                pppppppuVar12[2] = (undefined8 ******)0x0;
                pppppppuVar12[3] = (undefined8 ******)0xf;
                *(undefined1 *)pppppppuVar12 = 0;
            }
            if (0xf < uStack_190) {
                pvVar5 = reinterpret_cast<void *>(sf.uFull_1a8);
                pvVar19 = pvVar5;
                if ((0xfff < uStack_190 + 1) &&
                    (pvVar19 = *(void **)((longlong)pvVar5 + -8),
                     0x1f < (ulonglong)((longlong)pvVar5 +
                                        (-8 - (longlong)pvVar19)))) {
LAB_1403eea9d:
                    /* WARNING: Subroutine does not return */
                    _invalid_parameter_noinfo_noreturn();
                }
                FUN_140e3676c(pvVar19);
            }
            local_198 = 0;
            uStack_190 = 0xf;
            local_1a8 = 0;
            if (0xf < uStack_1b0) {
                pvVar5 = reinterpret_cast<void *>(sf.uFull_1c8);
                pvVar19 = pvVar5;
                if ((0xfff < uStack_1b0 + 1) &&
                    (pvVar19 = *(void **)((longlong)pvVar5 + -8),
                     0x1f < (ulonglong)((longlong)pvVar5 +
                                        (-8 - (longlong)pvVar19)))) {
                    /* WARNING: Subroutine does not return */
                    _invalid_parameter_noinfo_noreturn();
                }
                FUN_140e3676c(pvVar19);
            }
            local_1b8 = 0;
            uStack_1b0 = 0xf;
            local_1c8 = 0;
            if (0xf < uStack_1d0) {
                pvVar19 = local_1e8;
                if ((0xfff < uStack_1d0 + 1) &&
                    (pvVar19 = *(void **)((longlong)local_1e8 + -8),
                     0x1f < (ulonglong)((longlong)local_1e8 +
                                        (-8 - (longlong)pvVar19)))) {
                    /* WARNING: Subroutine does not return */
                    _invalid_parameter_noinfo_noreturn();
                }
                FUN_140e3676c(pvVar19);
            }
        }
    }
    FUN_1403ec3e0(param_1, &local_188, 3, (undefined8 *)(ulonglong)param_3);
    if (local_188 == local_180) {
        /* QMessageLogger — AndroidDecrypt.cpp:475 (0x1db), QtMsgType 2 */
        qWarning() << "User " << param_3
                  << ": Failed reading unlockUser key data ";
        /* Ghidra 5231-5241: FUN_1400e1f80 + FUN_140565240(logger, &local_res8,
         * 2, "...AndroidDecrypt.cpp", 0x1db) + chain operator<< ("User ",
         * param_3, ": Failed reading unlockUser key data ") + CONCAT44
         * (local_res8._4_4_, local_res8) stream-dtor tail (vft[0](p,1)) →
         * folded RAII */
        bVar22 = 0;
    }
    else {
        bVar22 = 0;
        lVar9 = local_188;
        do {
            puVar16 = FUN_140452ba0(&local_218, (ulonglong *)&local_1c8, lVar9,
                                    (longlong)&local_238, &local_258);
            uVar17 = FUN_1403ef590(param_1,
                                   reinterpret_cast<longlong *>(puVar16));
            bVar22 = bVar22 | (byte)uVar17;
            lVar9 = lVar9 + 0xc0;
        } while (lVar9 != local_180);
    }
    FUN_1403ea540(&local_188);
    if ((undefined8 ******)0xf < ppppppuStack_240) {
        ppppppuVar18 = local_258;
        if ((0xfff < (longlong)ppppppuStack_240 + 1U) &&
            (ppppppuVar18 = (undefined8 ******)local_258[-1],
             0x1f < (ulonglong)((longlong)local_258 +
                                (-8 - (longlong)ppppppuVar18)))) {
            /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
        }
        FUN_140e3676c(ppppppuVar18);
    }
    local_248 = (undefined8 ******)0x0;
    ppppppuStack_240 = (undefined8 ******)0xf;
    local_258 = (undefined8 ******)((ulonglong)local_258 & 0xffffffffffffff00);
    if (0xf < local_220) {
        pppppcVar21 = (char *****)local_238;
        if ((0xfff < local_220 + 1) &&
            (pppppcVar21 = (char *****)local_238[-1],
             (char *)0x1f < (char *)((longlong)local_238 +
                                     (-8 - (longlong)pppppcVar21)))) {
            /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
        }
        FUN_140e3676c(pppppcVar21);
    }
    local_228 = 0;
    local_220 = 0xf;
    local_238 = (char ****)((ulonglong)local_238 & 0xffffffffffffff00);
LAB_1403eecb2:
    if ((void *)0xf < pvStack_1f0) {
        pvVar19 = local_208;
        if ((0xfff < (longlong)pvStack_1f0 + 1U) &&
            (pvVar19 = *(void **)((longlong)local_208 + -8),
             0x1f < (ulonglong)((longlong)local_208 +
                                (-8 - (longlong)pvVar19)))) {
            /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
        }
        FUN_140e3676c(pvVar19);
    }
    local_1f8 = (void *)0x0;
    pvStack_1f0 = (void *)0xf;
    local_208 = (void *)((ulonglong)local_208 & 0xffffffffffffff00);
    FUN_1403eac00((longlong)&local_168);
    /* Ghidra 5297-5314: release ctrl local_210 — LOCK/_Uses dec (ctrl+0x08) /
     * vft[0](ctrl) destroy + LOCK/_Weak dec (ctrl+0x0C) / vft[1](ctrl) dispose
     * → releaseControlBlock idiom (@191) */
    releaseControlBlock(reinterpret_cast<undefined8 *>(local_210));
    return bVar22;
}

/* ============================================================================
 * [VA: 0x1403eed70 | MOBILeditForensic.exe.c:640468 | FUN_1403eed70]
 * Reconstructed: FDE unlock — acquire ctrl param_1+0x30 (atomicIncUses);
 *                move pair {local_198,uStack_190} → &local_1a8 (4552a0);
 *                FUN_140418100(engine *(param_1+0x18), sret &local_168,
 *                param_3, param_4) load FDE password data; init local_c8[44]
 *                (3 vùng SSO: 0×N / 0xF cap / NUL — thứ tự verbatim);
 *                FUN_140456150 load → (char)uVar4 == 0: qWarning(409) "Failed
 *                loading FDE password data" → uVar4=0 → LAB_1403ef34c;
 *                param_2[2]==0 (key rỗng): strlen "default_password" +
 *                0ff800 + 4552d0(&local_1a8,&local_1c8,local_c8,&local_188) +
 *                free local_1c8 → (int)uVar4==0: goto ef11b; khác: 415a30
 *                fetch QVariant#9 (sret &local_198) + QVariant::toByteArray +
 *                FUN_1403edf70(&local_1c8, pQVar7) (default-password từ serial)
 *                + ~QByteArray(&local_res8) + ~QVariant(&local_198);
 *                local_1b8==0 → LAB_1403ef0db free local_1c8 → ef11b; ngược
 *                lại 4552d0 retry với local_1c8 → (int)uVar4==0 → ef0db; khác:
 *                qWarning(423) "Failed decrypting default-encrypted device" +
 *                free local_1c8 (goto ef10f) → uVar4=0 → ef2fc; SSO →
 *                LAB_1403ef173 uVar4=0; else (key ≠ rỗng): 4552d0(param_2) →
 *                (int)uVar4 != 0: qWarning(416) "FDE checkPassword failed" →
 *                LAB_1403ef15d (tail) → ef173; ef11b: local_178==0 →
 *                qWarning(430) "Master key is empty" → ef15d; init vùng
 *                local_148; 455f60 load encryption info → (char)uVar8==0:
 *                qWarning(436) "Failed loading FDE encryption info data" →
 *                LAB_1403ef297 uVar4=0; khác: engine=*(param_1+0x18);
 *                local_res8=&local_110; struct 32 B local_110 zero +
 *                293c50(&local_110,&local_148) + local_e0=&PTR_FUN_141ce6490
 *                + uStack_d8=0x14357d4b2 + plVar9=293c50(&local_1c8,&local_188)
 *                + 4192c0(engine, *(param_1+8), 1, plVar9, &local_110) install
 *                mode 1 → fail: qWarning(441) "Failed installing FDE key" →
 *                ef297; khác uVar4=1; free local_148 + reset; ef2fc: free
 *                local_188 (mask & ~0xFF verbatim); ef34c: eae30((longlong)
 *                local_c8) clear + free vùng local_168 (CONCAT71(uStack_167,
 *                local_168)) + reset + release ctrl local_1a0; return uVar4.
 * Original unit: AndroidDecrypt.cpp (6 qWarning logger — FOLD: 0x199/0x1a7/
 *   0x1a0/0x1ae/0x1b4/0x1b9, tất cả type 2, sret &local_res8/&local_res18)
 * Ghidra: `QVariant *this` → rename pThis (keyword C++); 4552a0 = move pair
 *   (idiom 44b9a0 @3138); tail stream-dtor shared: LAB_1403ef15d (logger
 *   0x1a0/0x1ae), LAB_1403ef297 (logger 0x1b4/0x1b9) — fold giữ label + note;
 *   labels: ef0db(5465), ef10f(5471), ef11b(5515), ef15d(5509), ef173(5498),
 *   ef297(5535), ef2fc(5581), ef34c(5595) — goto chéo if/else block (Ghidra
 *   spaghetti) giữ verbatim; ++uses = atomicIncUses; release ctrl local_1a0 =
 *   releaseControlBlock; undefined7 (uStack_167) → undefined8; 293c50 trả dst
 *   (decl @38 đã đổi void → longlong*). INFERRED: tên symbol.
 * ============================================================================ */
undefined8 FUN_1403eed70(longlong param_1, undefined8 *param_2, undefined8 param_3,
                        undefined8 param_4)
{
    int *piVar1;
    int iVar2;
    void *pvVar3;
    undefined8 uVar4;
    longlong lVar5;
    undefined8 *puVar6;
    QVariant *pThis;                              /* Ghidra: `this` — keyword
                                                  * C++ → rename */
    QByteArray *pQVar7;
    ulonglong uVar8;
    longlong *plVar9;
    void *pvVar10;
    size_t sVar11;
    undefined8 *local_res8;
    undefined8 *local_res18;
    struct {
        void *local_1c8;
        undefined8 uStack_1c0;
        longlong local_1b8;
        ulonglong uStack_1b0;
        undefined8 local_1a8;
        longlong *local_1a0;
        undefined8 local_198;
        undefined8 uStack_190;
        void *local_188;
        undefined8 uStack_180;
        longlong local_178;
        ulonglong local_170;
        union {
            struct {
                undefined1 local_168;
                uint8_t pad_167[7];
            };
            ulonglong uFull_168;
        };
        undefined8 uStack_160;
        undefined8 local_158;
        ulonglong uStack_150;
        void *local_148;
        undefined8 uStack_140;
        undefined8 local_138;
        ulonglong uStack_130;
        undefined8 pad_128[3];
        undefined8 local_110;
        undefined8 uStack_108;
        undefined8 local_100;
        undefined8 uStack_f8;
        undefined8 local_f0;
        undefined8 uStack_e8;
        undefined **local_e0;
        undefined8 uStack_d8;
        undefined8 pad_d0;
        int local_c8 [44];
    } sf = {};
    auto &local_1c8 = sf.local_1c8;
    auto &uStack_1c0 = sf.uStack_1c0;
    auto &local_1b8 = sf.local_1b8;
    auto &uStack_1b0 = sf.uStack_1b0;
    auto &local_1a8 = sf.local_1a8;
    auto &local_1a0 = sf.local_1a0;
    auto &local_198 = sf.local_198;
    auto &uStack_190 = sf.uStack_190;
    auto &local_188 = sf.local_188;
    auto &uStack_180 = sf.uStack_180;
    auto &local_178 = sf.local_178;
    auto &local_170 = sf.local_170;
    auto &local_168 = sf.local_168;
    auto &local_158 = sf.local_158;
    auto &uStack_150 = sf.uStack_150;
    auto &local_148 = sf.local_148;
    auto &uStack_140 = sf.uStack_140;
    auto &local_138 = sf.local_138;
    auto &uStack_130 = sf.uStack_130;
    auto &local_110 = sf.local_110;
    auto &uStack_108 = sf.uStack_108;
    auto &local_100 = sf.local_100;
    auto &uStack_f8 = sf.uStack_f8;
    auto &local_f0 = sf.local_f0;
    auto &uStack_e8 = sf.uStack_e8;
    auto &local_e0 = sf.local_e0;
    auto &uStack_d8 = sf.uStack_d8;
    auto &local_c8 = sf.local_c8;
    size_t sVar12;

    if (*reinterpret_cast<longlong *>(param_1 + 0x30) != 0) {
        atomicIncUses(reinterpret_cast<void *>(
            *reinterpret_cast<longlong *>(param_1 + 0x30)));
    }
    local_198 = *reinterpret_cast<undefined8 *>(param_1 + 0x28);
    uStack_190 = *reinterpret_cast<undefined8 *>(param_1 + 0x30);
    FUN_1404552a0(&local_1a8, &local_198);
    FUN_140418100(*reinterpret_cast<longlong **>(param_1 + 0x18),
                 reinterpret_cast<undefined8 *>(&local_168), param_3, param_4);
    local_c8[0] = 0;
    local_c8[1] = 0;
    local_c8[2] = 0;
    local_c8[3] = 0;
    local_c8[4] = 0;
    local_c8[5] = 0;
    local_c8[6] = 0;
    local_c8[7] = 0;
    local_c8[10] = 0;
    local_c8[0xb] = 0;
    local_c8[0xc] = 0;
    local_c8[0xd] = 0;
    local_c8[0xe] = 0xf;
    local_c8[0xf] = 0;
    local_c8[8] = 0;
    local_c8[9] = 0;
    local_c8[0x12] = 0;
    local_c8[0x13] = 0;
    local_c8[0x14] = 0;
    local_c8[0x15] = 0;
    local_c8[0x16] = 0xf;
    local_c8[0x17] = 0;
    local_c8[0x10] = 0;
    local_c8[0x11] = 0;
    local_c8[0x1a] = 0;
    local_c8[0x1b] = 0;
    local_c8[0x1c] = 0;
    local_c8[0x1d] = 0;
    local_c8[0x1e] = 0xf;
    local_c8[0x1f] = 0;
    local_c8[0x18] = 0;
    local_c8[0x19] = 0;
    local_c8[0x22] = 0;
    local_c8[0x23] = 0;
    local_c8[0x24] = 0;
    local_c8[0x25] = 0;
    local_c8[0x26] = 0xf;
    local_c8[0x27] = 0;
    local_c8[0x20] = 0;
    local_c8[0x21] = 0;
    uVar4 = FUN_140456150(&local_1a8,
                         reinterpret_cast<undefined8 *>(&local_168),
                         reinterpret_cast<undefined4 *>(local_c8));
    if ((char)uVar4 == '\0') {
        /* QMessageLogger — AndroidDecrypt.cpp:409 (0x199), QtMsgType 2 */
        qWarning() << "Failed loading FDE password data";
        /* Ghidra 5419-5426: FUN_1400e1f80 + FUN_140565240(logger, &local_res8,
         * 2, "...AndroidDecrypt.cpp", 0x199) + operator<< + stream-dtor tail
         * (vft[0](p,1)) → folded RAII */
        uVar4 = 0;
        goto LAB_1403ef34c;
    }
    uStack_180 = 0;
    local_178 = 0;
    local_170 = 0xf;
    local_188 = (void *)0x0;
    if (param_2[2] == 0) {
        local_1c8 = (void *)0x0;
        uStack_1c0 = 0;
        local_1b8 = 0;
        uStack_1b0 = 0;
        sVar12 = 0xffffffffffffffff;
        do {
            sVar11 = sVar12 + 1;
            lVar5 = sVar12 + 1;
            sVar12 = sVar11;
        } while ("default_password"[lVar5] != '\0');
        FUN_1400ff800(reinterpret_cast<MsvcStdString *>(&local_1c8),
                      "default_password", sVar11);
        uVar4 = FUN_1404552d0(&local_1a8,
                              reinterpret_cast<undefined8 *>(&local_1c8), local_c8,
                              reinterpret_cast<longlong *>(&local_188));
        if (0xf < uStack_1b0) {
            pvVar10 = local_1c8;
            if ((0xfff < uStack_1b0 + 1) &&
                (pvVar10 = *(void **)((longlong)local_1c8 + -8),
                 0x1f < (ulonglong)((longlong)local_1c8 +
                                    (-8 - (longlong)pvVar10)))) {
                /* WARNING: Subroutine does not return */
                _invalid_parameter_noinfo_noreturn();
            }
            FUN_140e3676c(pvVar10);
        }
        if ((int)uVar4 == 0) goto LAB_1403ef11b;
        pThis = FUN_140415a30(*reinterpret_cast<undefined8 **>(
                                 *reinterpret_cast<longlong *>(param_1 + 8) + 0x18),
                             reinterpret_cast<QVariant *>(&local_198), 9);
        pQVar7 = (QByteArray *)QVariant::toByteArray(pThis);
        FUN_1403edf70(reinterpret_cast<undefined8 *>(&local_1c8), pQVar7);
        reinterpret_cast<QByteArray *>(&local_res8)->~QByteArray();
        reinterpret_cast<QVariant *>(&local_198)->~QVariant();
        if (local_1b8 == 0) {
LAB_1403ef0db:
            if (0xf < uStack_1b0) {
                pvVar10 = local_1c8;
                if ((0xfff < uStack_1b0 + 1) &&
                    (pvVar10 = *(void **)((longlong)local_1c8 + -8),
                     0x1f < (ulonglong)((longlong)local_1c8 +
                                        (-8 - (longlong)pvVar10)))) {
LAB_1403ef10f:
                    /* WARNING: Subroutine does not return */
                    _invalid_parameter_noinfo_noreturn();
                }
                FUN_140e3676c(pvVar10);
            }
            goto LAB_1403ef11b;
        }
        uVar4 = FUN_1404552d0(&local_1a8,
                              reinterpret_cast<undefined8 *>(&local_1c8), local_c8,
                              reinterpret_cast<longlong *>(&local_188));
        if ((int)uVar4 == 0) goto LAB_1403ef0db;
        /* QMessageLogger — AndroidDecrypt.cpp:423 (0x1a7), QtMsgType 2 */
        qWarning() << "Failed decrypting default-encrypted device";
        /* Ghidra 5481-5488: logger chain (sret &local_res18, type 2, 0x1a7) +
         * stream-dtor tail → folded RAII */
        if (0xf < uStack_1b0) {
            pvVar10 = local_1c8;
            if ((0xfff < uStack_1b0 + 1) &&
                (pvVar10 = *(void **)((longlong)local_1c8 + -8),
                 0x1f < (ulonglong)((longlong)local_1c8 +
                                    (-8 - (longlong)pvVar10)))) goto LAB_1403ef10f;
            FUN_140e3676c(pvVar10);
            uVar4 = 0;
            goto LAB_1403ef2fc;
        }
LAB_1403ef173:
        uVar4 = 0;
    }
    else {
        uVar4 = FUN_1404552d0(&local_1a8, param_2, local_c8,
                              reinterpret_cast<longlong *>(&local_188));
        if ((int)uVar4 != 0) {
            /* QMessageLogger — AndroidDecrypt.cpp:416 (0x1a0), QtMsgType 2 */
            qWarning() << "FDE checkPassword failed";
            /* Ghidra 5504-5508: logger chain (sret &local_res8) → tail
             * LAB_1403ef15d → folded RAII */
LAB_1403ef15d:
            /* Ghidra 5510-5512: stream-dtor tail (vft[0](local_res8,1)) —
             * folded; label = merge point với logger 0x1ae */
            goto LAB_1403ef173;
        }
LAB_1403ef11b:
        if (local_178 == 0) {
            /* QMessageLogger — AndroidDecrypt.cpp:430 (0x1ae), QtMsgType 2 */
            qWarning() << "Master key is empty";
            /* Ghidra 5517-5521: logger chain (sret &local_res8) → goto
             * LAB_1403ef15d → folded */
            goto LAB_1403ef15d;
        }
        uStack_140 = 0;
        local_138 = 0;
        uStack_130 = 0xf;
        local_148 = (void *)0x0;
        uVar8 = FUN_140455f60(&local_1a8,
                              reinterpret_cast<undefined8 *>(&local_168),
                              reinterpret_cast<longlong *>(&local_148));
        if ((char)uVar8 == '\0') {
            /* QMessageLogger — AndroidDecrypt.cpp:436 (0x1b4), QtMsgType 2 */
            qWarning() << "Failed loading FDE encryption info data";
            /* Ghidra 5530-5534: logger chain (sret &local_res8) → tail
             * LAB_1403ef297 → folded RAII */
LAB_1403ef297:
            /* Ghidra 5536-5538: stream-dtor tail — folded; label = merge point
             * với logger 0x1b9 */
            uVar4 = 0;
        }
        else {
            puVar6 = *reinterpret_cast<undefined8 **>(param_1 + 0x18);
            local_res8 = &local_110;
            local_110 = 0;
            uStack_108 = 0;
            local_100 = 0;
            uStack_f8 = 0;
            local_f0 = 0;
            uStack_e8 = 0;
            local_e0 = (undefined **)0x0;
            uStack_d8 = 0;
            FUN_140293c50(&local_110, &local_148);
            local_e0 = &PTR_FUN_141ce6490;
            uStack_d8 = 0x14357d4b2;
            plVar9 = FUN_140293c50(&local_1c8, &local_188);
            uVar4 = FUN_1404192c0(puVar6, *reinterpret_cast<longlong **>(param_1 + 8),
                                 1, plVar9, &local_110);
            if ((char)uVar4 == '\0') {
                /* QMessageLogger — AndroidDecrypt.cpp:441 (0x1b9), QtMsgType 2 */
                qWarning() << "Failed installing FDE key";
                /* Ghidra 5558-5562: logger chain (sret &local_res8) → goto
                 * LAB_1403ef297 → folded */
                goto LAB_1403ef297;
            }
            uVar4 = 1;
        }
        if (0xf < uStack_130) {
            pvVar10 = local_148;
            if ((0xfff < uStack_130 + 1) &&
                (pvVar10 = *(void **)((longlong)local_148 + -8),
                 0x1f < (ulonglong)((longlong)local_148 +
                                    (-8 - (longlong)pvVar10)))) {
                /* WARNING: Subroutine does not return */
                _invalid_parameter_noinfo_noreturn();
            }
            FUN_140e3676c(pvVar10);
        }
        local_138 = 0;
        uStack_130 = 0xf;
        local_148 = (void *)((ulonglong)local_148 & 0xffffffffffffff00);
    }
LAB_1403ef2fc:
    if (0xf < local_170) {
        pvVar10 = local_188;
        if ((0xfff < local_170 + 1) &&
            (pvVar10 = *(void **)((longlong)local_188 + -8),
             0x1f < (ulonglong)((longlong)local_188 +
                                (-8 - (longlong)pvVar10)))) {
            /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
        }
        FUN_140e3676c(pvVar10);
    }
    local_178 = 0;
    local_170 = 0xf;
    local_188 = (void *)((ulonglong)local_188 & 0xffffffffffffff00);
LAB_1403ef34c:
    FUN_1403eae30((longlong)local_c8);
    if (0xf < uStack_150) {
        pvVar3 = reinterpret_cast<void *>(sf.uFull_168);
        pvVar10 = pvVar3;
        if ((0xfff < uStack_150 + 1) &&
            (pvVar10 = *(void **)((longlong)pvVar3 + -8),
             0x1f < (ulonglong)((longlong)pvVar3 +
                                (-8 - (longlong)pvVar10)))) {
            /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
        }
        FUN_140e3676c(pvVar10);
    }
    local_158 = 0;
    uStack_150 = 0xf;
    local_168 = 0;
    /* Ghidra 5611-5627: release ctrl local_1a0 — LOCK/_Uses dec/vft[0]/
     * LOCK/_Weak dec/vft[1] → releaseControlBlock idiom (@191) */
    releaseControlBlock(reinterpret_cast<undefined8 *>(local_1a0));
    return uVar4;
}

/* ============================================================================
 * [VA: 0x1403ef3f0 | MOBILeditForensic.exe.c:640783 | FUN_1403ef3f0]
 * Reconstructed: default-method AndroidDecryptTee — vtable slot [2]
 *                transformFscryptKey (android_decrypt_tee.h): qCritical
 *                "Fscrypt key transform not implemented" → false.
 * Original unit: AndroidDecryptTee.h default-method inline (logger
 *   "AndroidDecryptTee.h")
 * Ghidra 5641-5649: FUN_1400e1f80 + FUN_140565240(logger, local_res18, 3,
 *   "...AndroidDecryptTee.h", 0x83=131) + operator<< + stream-dtor tail
 *   (pQVar3 = vft[0](p,1)) → folded RAII; return Ghidra = (ulonglong)pQVar3 &
 *   ~0xFF (artifact thanh ghi dtor) — vtable slot [2] → bool; default = false
 *   → return 0 (INFERRED slot + return).
 * ============================================================================ */
ulonglong FUN_1403ef3f0(void)
{
    /* QMessageLogger — AndroidDecryptTee.h:131 (0x83), QtMsgType 3 */
    qCritical() << "Fscrypt key transform not implemented";
    return 0;
}

/* ============================================================================
 * [VA: 0x1403ef450 | MOBILeditForensic.exe.c:640804 | FUN_1403ef450]
 * Reconstructed: default-method AndroidDecryptTee — vtable slot [3]
 *                getGatekeeperHmacKey: qCritical "Get Hmac signature material
 *                not implemented" → false.
 * Original unit: AndroidDecryptTee.h default-method inline
 * Ghidra 5661-5670: idiom ef3f0 (logger 0x7d=125, type 3) → folded RAII;
 *   return 0 (INFERRED — bool false).
 * ============================================================================ */
ulonglong FUN_1403ef450(void)
{
    /* QMessageLogger — AndroidDecryptTee.h:125 (0x7d), QtMsgType 3 */
    qCritical() << "Get Hmac signature material not implemented";
    return 0;
}

/* ============================================================================
 * [VA: 0x1403ef4b0 | MOBILeditForensic.exe.c:640826 | FUN_1403ef4b0]
 * Reconstructed: default-method AndroidDecryptTee — vtable slot [4]
 *                getAesKeyMaterial: qCritical "Get AES key material not
 *                implemented" → false.
 * Original unit: AndroidDecryptTee.h default-method inline
 * Ghidra 5682-5690: idiom ef3f0 (logger 0x71=113, type 3) → folded RAII;
 *   return 0 (INFERRED — bool false).
 * ============================================================================ */
ulonglong FUN_1403ef4b0(void)
{
    /* QMessageLogger — AndroidDecryptTee.h:113 (0x71), QtMsgType 3 */
    qCritical() << "Get AES key material not implemented";
    return 0;
}

/* ============================================================================
 * [VA: 0x1403ef510 | MOBILeditForensic.exe.c:640847 | FUN_1403ef510]
 * Reconstructed: default-method TEE — ghi 0 vào *(undefined4 *)(param_2 +
 *                0x10), return true. Không logger.
 * Original unit: AndroidDecryptTee.h default-method (UNKNOWN slot — vtable
 *   [2..6] còn lại; param_1 unused)
 * Ghidra: verbatim 3 dòng; `*(undefined4 *)(param_2 + 0x10) = 0` — char*
 *   arithmetic trên longlong opaque. INFERRED: slot mapping.
 * ============================================================================ */
undefined1 FUN_1403ef510(undefined8 param_1, longlong param_2)
{
    *reinterpret_cast<undefined4 *>(param_2 + 0x10) = 0;
    return 1;
}

/* ============================================================================
 * [VA: 0x1403ef520 | MOBILeditForensic.exe.c:640856 | FUN_1403ef520]
 * Reconstructed: default-method AndroidDecryptTee — vtable slot [5]
 *                getRsaKeyMaterial: qCritical "Get RSA key material not
 *                implemented" → false.
 * Original unit: AndroidDecryptTee.h default-method inline
 * Ghidra 5710-5718: idiom ef3f0 (logger 0x77=119, type 3) → folded RAII;
 *   return 0 (INFERRED — bool false).
 * ============================================================================ */
ulonglong FUN_1403ef520(void)
{
    /* QMessageLogger — AndroidDecryptTee.h:119 (0x77), QtMsgType 3 */
    qCritical() << "Get RSA key material not implemented";
    return 0;
}

/* ============================================================================
 * [VA: 0x1403ef580 | MOBILeditForensic.exe.c:640877 | FUN_1403ef580]
 * Reconstructed: default-method AndroidDecryptTee — return true (initialize
 *                mặc định; vtable slot [1] INFERRED). Không logger.
 * Original unit: AndroidDecryptTee.h default-method inline
 * Ghidra: verbatim `return 1;` (undefined1 = bool).
 * ============================================================================ */
undefined1 FUN_1403ef580(void)
{
    return 1;
}

/* ============================================================================
 * [VA: 0x1403ef590 | MOBILeditForensic.exe.c:640885 | FUN_1403ef590]
 * Reconstructed: install Fscrypt key — acquire ctrl param_1+0x30 (atomicIncUses);
 *                local_res10 = param_2 (noise); move pair {local_88,uStack_80}
 *                → &local_98 (44b9a0); FUN_14044deb0(reinterpret_cast<
 *                undefined8>(&local_98), (longlong*)&local_b8, param_2) extract
 *                key → vùng SSO local_b8; param_2[2]==0 (key rỗng): qWarning
 *                (564) "Fscrypt key is empty" + free vùng local_b8 (CONCAT71)
 *                + release ctrl local_90 + return f48a0(param_2) & ~0xFF; khác:
 *                engine = *(param_1+0x18); local_res8 = &local_68; struct 32 B
 *                local_68 zero + 293c50(&local_68, &local_b8) copy key +
 *                local_38 = &PTR_FUN_141ce6490 + uStack_30 = 0x14357d4b2 +
 *                plVar7 = 293c50(&local_88, param_2) copy blob + 4192c0(engine,
 *                *(param_1+8), 2, plVar7, &local_68) install mode 2 → free vùng
 *                local_b8 + release ctrl local_90 + f48a0(param_2) & 0xFF.
 * Original unit: AndroidDecrypt.cpp (1 qWarning logger — FOLD 0x234=564)
 * Ghidra: 44b9a0 move pair (decl @3138); 44deb0 param_1 = VALUE undefined8 →
 *   call-site truyền &local_98 → reinterpret_cast<undefined8> (big-export
 *   .c:712034); vùng local_b8 = SSO 32 B (local_b8/uStack_b7 undefined7 →
 *   undefined8/local_a8/uStack_a0, cap@uStack_a0); release ctrl local_90 (2
 *   block inline LOCK/dec/vft0/dec/vft1) → releaseControlBlock; f48a0 declare
 *   ulonglong (def big-export .c:82266 = void — INFERRED); return @5812 & ~0xFF
 *   vs @5862 & 0xFF — verbatim khác nhau. INFERRED: tên symbol.
 * ============================================================================ */
ulonglong FUN_1403ef590(longlong param_1, longlong *param_2)
{
    int *piVar1;
    int iVar2;
    void *pvVar3;
    longlong lVar4;
    undefined8 *puVar5;
    ulonglong uVar6;
    longlong *plVar7;
    void *pvVar8;
    undefined8 *local_res8;
    longlong *local_res10;
    struct {
        union {
            struct {
                undefined1 local_b8;
                uint8_t pad_b7[7];
            };
            ulonglong uFull_b8;
        };
        undefined8 uStack_b0;
        undefined8 local_a8;
        ulonglong uStack_a0;
        undefined8 local_98;
        longlong *local_90;
        undefined8 local_88;
        undefined8 uStack_80;
        undefined8 pad_78[2];
        undefined8 local_68;
        undefined8 uStack_60;
        undefined8 local_58;
        undefined8 uStack_50;
        undefined8 local_48;
        undefined8 uStack_40;
        undefined **local_38;
        undefined8 uStack_30;
    } sf = {};
    auto &local_b8 = sf.local_b8;
    auto &local_a8 = sf.local_a8;
    auto &uStack_a0 = sf.uStack_a0;
    auto &local_98 = sf.local_98;
    auto &local_90 = sf.local_90;
    auto &local_88 = sf.local_88;
    auto &uStack_80 = sf.uStack_80;
    auto &local_68 = sf.local_68;
    auto &uStack_60 = sf.uStack_60;
    auto &local_58 = sf.local_58;
    auto &uStack_50 = sf.uStack_50;
    auto &local_48 = sf.local_48;
    auto &uStack_40 = sf.uStack_40;
    auto &local_38 = sf.local_38;
    auto &uStack_30 = sf.uStack_30;

    if (*reinterpret_cast<longlong *>(param_1 + 0x30) != 0) {
        atomicIncUses(reinterpret_cast<void *>(
            *reinterpret_cast<longlong *>(param_1 + 0x30)));
    }
    local_88 = *reinterpret_cast<undefined8 *>(param_1 + 0x28);
    uStack_80 = *reinterpret_cast<undefined8 *>(param_1 + 0x30);
    local_res10 = param_2;
    FUN_14044b9a0(&local_98, &local_88);
    FUN_14044deb0(reinterpret_cast<undefined8>(&local_98),
                  reinterpret_cast<longlong *>(&local_b8),
                  reinterpret_cast<undefined8 *>(param_2));
    if (param_2[2] == 0) {
        /* QMessageLogger — AndroidDecrypt.cpp:564 (0x234), QtMsgType 2 */
        qWarning() << "Fscrypt key is empty";
        /* Ghidra 5771-5778: FUN_1400e1f80 + FUN_140565240(logger, &local_res8,
         * 2, "...AndroidDecrypt.cpp", 0x234) + operator<< + stream-dtor tail →
         * folded RAII */
        if (0xf < uStack_a0) {
            pvVar3 = reinterpret_cast<void *>(sf.uFull_b8);
            pvVar8 = pvVar3;
            if ((0xfff < uStack_a0 + 1) &&
                (pvVar8 = *(void **)((longlong)pvVar3 + -8),
                 0x1f < (ulonglong)((longlong)pvVar3 +
                                    (-8 - (longlong)pvVar8)))) {
                /* WARNING: Subroutine does not return */
                _invalid_parameter_noinfo_noreturn();
            }
            FUN_140e3676c(pvVar8);
        }
        local_a8 = 0;
        uStack_a0 = 0xf;
        local_b8 = 0;
        /* Ghidra 5793-5810: release ctrl local_90 (LOCK/_Uses dec/vft[0]/
         * LOCK/_Weak dec/vft[1]) → releaseControlBlock idiom (@191) */
        releaseControlBlock(reinterpret_cast<undefined8 *>(local_90));
        uVar6 = FUN_1400f48a0(param_2);
        return uVar6 & 0xffffffffffffff00;
    }
    puVar5 = *reinterpret_cast<undefined8 **>(param_1 + 0x18);
    local_res8 = &local_68;
    local_68 = 0;
    uStack_60 = 0;
    local_58 = 0;
    uStack_50 = 0;
    local_48 = 0;
    uStack_40 = 0;
    local_38 = (undefined **)0x0;
    uStack_30 = 0;
    FUN_140293c50(&local_68, reinterpret_cast<undefined8 *>(&local_b8));
    local_38 = &PTR_FUN_141ce6490;
    uStack_30 = 0x14357d4b2;
    plVar7 = FUN_140293c50(&local_88, param_2);
    uVar6 = FUN_1404192c0(puVar5, *reinterpret_cast<longlong **>(param_1 + 8),
                         2, plVar7, &local_68);
    if (0xf < uStack_a0) {
        pvVar3 = reinterpret_cast<void *>(sf.uFull_b8);
        pvVar8 = pvVar3;
        if ((0xfff < uStack_a0 + 1) &&
            (pvVar8 = *(void **)((longlong)pvVar3 + -8),
             0x1f < (ulonglong)((longlong)pvVar3 +
                                (-8 - (longlong)pvVar8)))) {
            /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
        }
        FUN_140e3676c(pvVar8);
    }
    local_a8 = 0;
    uStack_a0 = 0xf;
    local_b8 = 0;
    /* Ghidra 5843-5860: release ctrl local_90 → releaseControlBlock idiom */
    releaseControlBlock(reinterpret_cast<undefined8 *>(local_90));
    FUN_1400f48a0(param_2);
    return uVar6 & 0xff;
}

/* ============================================================================
 * [VA: 0x1403ef800 | MOBILeditForensic.exe.c:641023 | FUN_1403ef800]
 * Reconstructed: install metadata encryption key — acquire ctrl param_1+0x30
 *                (atomicIncUses); local_res10 = param_2 (noise); move pair
 *                {local_68,uStack_60} → &local_58 (44b9a0); param_2[2] != 0:
 *                qInfo(579) "Install metadata encryption key: " +
 *                QByteArray::fromStdString(local_res18) → toHex → stream
 *                (2× ~QByteArray + tail → FOLD); engine = *(param_1+0x18);
 *                move-from param_2 → vùng local_48 (4 word: local_48/
 *                lStack_40/local_38/lStack_30; reset param_2[2]=0/[3]=0xF/NUL);
 *                FUN_1404191e0(engine, *(param_1+8), 0, &local_48) install
 *                mode 0 → release ctrl local_50 + free *param_2 (cap>0xF) +
 *                reset param_2 → return uVar7 & 0xFF; else (key rỗng):
 *                qWarning(575) "Metadata key is empty" + tail + release ctrl
 *                local_50 + return f48a0(param_2) & ~0xFF.
 * Original unit: AndroidDecrypt.cpp (qInfo 0x243=579 type 4 + qWarning
 *   0x23f=575 type 2 — FOLD)
 * Ghidra: `QTextStream *this` → rename pStream (keyword C++); local_res18 =
 *   `basic_string<> local_res18[8]` → undefined8 local_res18[8] (sret slot,
 *   nguồn UNKNOWN — precedent edf70); QByteArray::fromStdString/toHex/
 *   ~QByteArray bare render (KinibiTee:476-494); operator<< QByteArray overload
 *   đã khai báo; move-from 4 word verbatim (param_2[0] KHÔNG reset); release
 *   ctrl local_50 (2 block inline LOCK/dec/vft0/dec/vft1) →
 *   releaseControlBlock; f48a0 declare ulonglong (def void — INFERRED).
 *   INFERRED: tên symbol.
 * ============================================================================ */
ulonglong FUN_1403ef800(longlong param_1, longlong *param_2)
{
    int *piVar1;
    longlong *plVar2;
    int iVar3;
    void *pvVar4;
    longlong lVar5;
    undefined8 *puVar6;
    ulonglong uVar7;
    QTextStream *pStream;                        /* Ghidra: `this` — keyword
                                                  * C++ → rename */
    QByteArray *pQVar8;
    void *pvVar9;
    undefined8 *local_res8;
    longlong *local_res10;
    undefined8 local_res18 [8];                   /* Ghidra: basic_string<>
                                                  * local_res18[8] — sret slot;
                                                  * nguồn UNKNOWN */
    undefined8 *local_res20;
    struct {
        undefined8 local_68;
        undefined8 uStack_60;
        undefined8 local_58;
        longlong *local_50;
        longlong local_48;
        longlong lStack_40;
        longlong local_38;
        longlong lStack_30;
    } sf = {};
    auto &local_68 = sf.local_68;
    auto &uStack_60 = sf.uStack_60;
    auto &local_58 = sf.local_58;
    auto &local_50 = sf.local_50;
    auto &local_48 = sf.local_48;
    auto &lStack_40 = sf.lStack_40;
    auto &local_38 = sf.local_38;
    auto &lStack_30 = sf.lStack_30;

    if (*reinterpret_cast<longlong *>(param_1 + 0x30) != 0) {
        atomicIncUses(reinterpret_cast<void *>(
            *reinterpret_cast<longlong *>(param_1 + 0x30)));
    }
    local_68 = *reinterpret_cast<undefined8 *>(param_1 + 0x28);
    uStack_60 = *reinterpret_cast<undefined8 *>(param_1 + 0x30);
    local_res10 = param_2;
    FUN_14044b9a0(&local_58, &local_68);
    if (param_2[2] != 0) {
        /* QMessageLogger — AndroidDecrypt.cpp:579 (0x243), QtMsgType 4 */
        qInfo() << "Install metadata encryption key: "
                << *QByteArray::toHex(QByteArray::fromStdString(local_res18));
        /* Ghidra 5903-5915: FUN_1400e1f80 + FUN_140565240(logger, &local_res20,
         * 4, "...AndroidDecrypt.cpp", 0x243) + chain operator<< (pStream) +
         * QByteArray::fromStdString(local_res18) → toHex (pQVar8) +
         * ~QByteArray(&local_res8) + ~QByteArray(local_res18) + stream-dtor
         * tail → folded RAII */
        puVar6 = *reinterpret_cast<undefined8 **>(param_1 + 0x18);
        local_48 = *param_2;
        lStack_40 = param_2[1];
        local_38 = param_2[2];
        lStack_30 = param_2[3];
        param_2[2] = 0;
        param_2[3] = 0xf;
        *(undefined1 *)param_2 = 0;
        uVar7 = FUN_1404191e0(puVar6, *reinterpret_cast<longlong **>(param_1 + 8),
                             0, &local_48);
        /* Ghidra 5925-5942: release ctrl local_50 → releaseControlBlock */
        releaseControlBlock(reinterpret_cast<undefined8 *>(local_50));
        if (0xf < (ulonglong)param_2[3]) {
            pvVar4 = (void *)*param_2;
            pvVar9 = pvVar4;
            if ((0xfff < param_2[3] + 1U) &&
                (pvVar9 = *(void **)((longlong)pvVar4 + -8),
                 0x1f < (ulonglong)((longlong)pvVar4 +
                                    (-8 - (longlong)pvVar9)))) {
                /* WARNING: Subroutine does not return */
                _invalid_parameter_noinfo_noreturn();
            }
            FUN_140e3676c(pvVar9);
        }
        param_2[2] = 0;
        param_2[3] = 0xf;
        *(undefined1 *)param_2 = 0;
        return uVar7 & 0xff;
    }
    /* QMessageLogger — AndroidDecrypt.cpp:575 (0x23f), QtMsgType 2 */
    qWarning() << "Metadata key is empty";
    /* Ghidra 5959-5966: FUN_1400e1f80 + FUN_140565240(logger, &local_res8, 2,
     * "...AndroidDecrypt.cpp", 0x23f) + operator<< + stream-dtor tail →
     * folded RAII */
    /* Ghidra 5967-5984: release ctrl local_50 → releaseControlBlock */
    releaseControlBlock(reinterpret_cast<undefined8 *>(local_50));
    uVar7 = FUN_1400f48a0(param_2);
    return uVar7 & 0xffffffffffffff00;
}

/* ============================================================================
 * [VA: 0x1403efa70 | MOBILeditForensic.exe.c:641148 | FUN_1403efa70]
 * Reconstructed: build vector candidate path param_1 (MsvcStdVectorBytes —
 *                3 word {begin,end,capEnd}, zero hoá tại entry): param_2 == 0
 *                → append 2 MsvcString inline "/data" (len 5) + "/keydata"
 *                (len 8) qua e8bc0(vec, strings, 2); ngược lại → "/metadata"
 *                (len 9, inline span word0 = "/metadat" + word1 = "a") qua
 *                e8bc0(..., 1); destroy temp strings qua _eh_vector_
 *                destructor_iterator_ + FUN_1400f48a0 (dtor MsvcString).
 *                Sau đó lặp vector src param_3 {begin=*param_3, end=param_3
 *                [1]}, stride 0x40: copy MsvcString THỨ HAI (offset +0x20)
 *                của mỗi element vào vector param_1 — grow qua 30de90 khi
 *                end==capEnd, nếu không 293c50 copy + end += 0x20.
 * Original unit: AndroidDecrypt.cpp (không logger)
 * Ghidra: decode literal — 0x617461642f = "/data"; 0x6174616479656b2f =
 *   "/keydata"; 0x7461646174656d2f + 0x61 = "/metadata" (INFERRED). f48a0
 *   declare ulonglong(longlong*) @3267 nhưng truyền làm elemDtor
 *   void(*)(long long) → reinterpret_cast tại call-site. local_48 =
 *   longlong[8] = 2 MsvcString (0x20 B); word[1]/[5] = high word inline
 *   buffer (local_48[1]=0 @6003; [5]=0 @6011 — verbatim). INFERRED: tên
 *   symbol — không có REA evidence.
 * ============================================================================ */
longlong *FUN_1403efa70(longlong *param_1, char param_2, longlong *param_3)
{
    longlong lVar1;
    longlong *plVar2;
    undefined8 *puVar3;
    longlong lVar4;
    __uint64 _Var5;
    longlong local_48 [8];

    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    local_48[1] = 0;
    if (param_2 == '\0') {
        local_48[2] = 5;                       /* len("/data") */
        local_48[3] = 0xf;
        local_48[0] = 0x617461642f;              /* "/data" — inline 5 B */
        local_48[6] = 8;                         /* len("/keydata") */
        local_48[7] = 0xf;
        local_48[4] = 0x6174616479656b2f;         /* "/keydata" — inline 8 B */
        local_48[5] = 0;
        FUN_1403e8bc0(reinterpret_cast<MsvcStdVectorBytes *>(param_1),
                      reinterpret_cast<MsvcStdString *>(local_48), 2);
        _Var5 = 2;
    }
    else {
        local_48[2] = 9;                         /* len("/metadata") */
        local_48[3] = 0xf;
        local_48[0] = 0x7461646174656d2f;         /* "/metadat" — inline low */
        local_48[1] = 0x61;                       /* "a" — inline high */
        FUN_1403e8bc0(reinterpret_cast<MsvcStdVectorBytes *>(param_1),
                      reinterpret_cast<MsvcStdString *>(local_48), 1);
        _Var5 = 1;
    }
    _eh_vector_destructor_iterator_(local_48, 0x20, _Var5,
                                   reinterpret_cast<void (*)(long long)>(
                                       FUN_1400f48a0));
    /* Ghidra 6023: _eh_vector_destructor_iterator_(local_48, 0x20, _Var5,
     * FUN_1400f48a0) — f48a0 trả ulonglong → cast elemDtor */
    lVar1 = param_3[1];
    lVar4 = *param_3;
    if (lVar4 != lVar1) {
        puVar3 = (undefined8 *)(lVar4 + 0x20);   /* MsvcString thứ 2 @ +0x20 */
        do {
            plVar2 = (longlong *)param_1[1];
            if (plVar2 == (longlong *)param_1[2]) {
                FUN_14030de90(param_1, plVar2, puVar3);
            }
            else {
                FUN_140293c50(plVar2, puVar3);
                param_1[1] = param_1[1] + 0x20;
            }
            lVar4 = lVar4 + 0x40;                /* stride element 0x40 B */
            puVar3 = puVar3 + 8;
        } while (lVar4 != lVar1);
    }
    return param_1;
}

/* ============================================================================
 * [VA: 0x1403efbf0 | MOBILeditForensic.exe.c:641204 | FUN_1403efbf0]
 * Reconstructed: dispatch unlock FBE — kind = FUN_1404184b0(param_1[3]):
 *                *(int)(*param_1+4) != 0 → early return CONCAT71((int7)(*
 *                param_1 >> 8), 1); kind 1 → f0cc0 (pass-through return);
 *                kind 2 → efcc0(param_1,'\0'); kind 3 → efcc0(param_1,
 *                '\x01') (bool → CONCAT71(extraout, bVar4)); default → detach
 *                map: pQVar2 = *param_1, *param_1 = shared_null_exref;
 *                refcount == 0 → edd80; != -1 → atomic decrement (LOCK/
 *                UNLOCK idiom), old == 1 → edd80; rồi release pcVar3 (=
 *                shared_null_exref) idiom tương tự (0xffffffff → LAB_1403
 *                efc79; old != 1 → return) + edd80 → return uVar7 &
 *                0xffffffffffffff00 (xoá byte thấp).
 * Original unit: AndroidDecrypt.cpp (không logger)
 * Ghidra: pcVar3 = code* → undefined8* (noise; shared_null_exref = void *const
 *   @3090). edd80 def = void (big-export .c:639663) → Ghidra `uVar7 =
 *   FUN_1403edd80(...)` @6099 là artifact gán — render statement, uVar7 giữ
 *   (ulonglong)uVar1. extraout_var/_00 = undefined7 artifact (precedent
 *   @4798). CONCAT71 render LO | (HI7 << 8) (precedent @4814). INFERRED:
 *   tên symbol — không có REA evidence.
 * ============================================================================ */
ulonglong FUN_1403efbf0(longlong *param_1, undefined8 param_2,
                        undefined8 param_3, undefined8 param_4)
{
    uint uVar1;
    QMapDataBase *pQVar2;
    undefined8 *pcVar3;            /* Ghidra: code * — noise (xem header) */
    bool bVar4;
    int iVar5;
    undefined8 uVar6;
    ulonglong uVar7;
    undefined8 extraout_var = 0;   /* Ghidra: undefined7 — local không được
                                    * ghi (artifact) */
    undefined8 extraout_var_00 = 0;

    if (*(int *)(*param_1 + 4) != 0) {
        return (ulonglong)1 | (((ulonglong)*param_1 >> 8) << 8);
        /* Ghidra 6059: CONCAT71((int7)((ulonglong)*param_1 >> 8), 1) —
         * artifact byte-ghép (precedent @4814: LO | (HI7 << 8)) */
    }
    uVar6 = FUN_1404184b0(param_1[3]);
    pcVar3 = reinterpret_cast<undefined8 *>(shared_null_exref);
    iVar5 = (int)uVar6;
    if (iVar5 == 1) {
        uVar7 = FUN_1403f0cc0(param_1, param_2, param_3, param_4);
        return uVar7;
    }
    if (iVar5 == 2) {
        bVar4 = FUN_1403efcc0(param_1, '\0');
        return static_cast<ulonglong>(bVar4) |
               (static_cast<ulonglong>(extraout_var_00) << 8);
        /* Ghidra 6070: CONCAT71(extraout_var_00, bVar4) — precedent @4830 */
    }
    if (iVar5 == 3) {
        bVar4 = FUN_1403efcc0(param_1, '\x01');
        return static_cast<ulonglong>(bVar4) |
               (static_cast<ulonglong>(extraout_var) << 8);
        /* Ghidra 6074: CONCAT71(extraout_var, bVar4) */
    }
    pQVar2 = (QMapDataBase *)*param_1;
    *param_1 = (longlong)shared_null_exref;
    if (*(int *)pQVar2 == 0) {
LAB_1403efc56:
        FUN_1403edd80(pQVar2);
    }
    else if (*(int *)pQVar2 != -1) {
        iVar5 = atomicDecAndTestOld(reinterpret_cast<void *>(pQVar2), 0);
        /* Ghidra 6083-6086: LOCK(); iVar5 = *pQVar2; *pQVar2 = *pQVar2 + -1;
         * UNLOCK() — interlocked decrement idiom (helper @174) */
        if (iVar5 == 1) goto LAB_1403efc56;
    }
    uVar1 = *(uint *)pcVar3;
    uVar7 = (ulonglong)uVar1;
    if (uVar1 != 0) {
        if (uVar1 == 0xffffffff) goto LAB_1403efc79;
        iVar5 = atomicDecAndTestOld(reinterpret_cast<void *>(pcVar3), 0);
        /* Ghidra 6093-6096: LOCK/UNLOCK idiom */
        if (iVar5 != 1) goto LAB_1403efc79;
    }
    FUN_1403edd80(reinterpret_cast<QMapDataBase *>(pcVar3));
    /* Ghidra 6099: uVar7 = FUN_1403edd80((QMapDataBase *)pcVar3) — edd80 =
     * void (big-export .c:639663): gán return vào uVar7 là artifact; uVar7
     * thực tế giữ (ulonglong)uVar1 @6090 */
LAB_1403efc79:
    return uVar7 & 0xffffffffffffff00;
}


/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] AndroidDecrypt::unlockFbeHierarchy (VA: 0x1403efcc0)
 * Original Unit : AndroidDecrypt.cpp
 * Source Line   : MOBILeditForensic.exe.c:641265
 * REA Evidence  : ev_f96395fc72b5b047fd2e137bb3f984e7552218124afba8c229b6708a006577e6
 * Role          : 4-stage FBE unlock state machine (Metadata -> Global DE -> User 0 DE -> Per-User CE & Gatekeeper/spblob routing)
 * ========================================================================== */
/* Reconstructed: AndroidDecrypt::unlockFbeHierarchy — 4-stage FBE state machine:
 *   (0) param_2 != 0 → stage 0 Metadata: ec3e0(this, &local_4b0, 0, nullptr) →
 *       f1480(this, vec, 1) + ea540(&local_4b0); fail → qWarning(0x120=288)
 *       "Failed installing metadata key" → return false; ok → goto stage 1.
 *   (1) Stage 1 Global DE (enablefilecrypto): ec3e0(..., 1, nullptr) →
 *       f1480(..., 0) + ea540; fail → qWarning(0x126=294) "Failed installing
 *       enablefilecrypto key" → return false.
 *   (2) Stage 2 User 0 DE (init_user_0): ec3e0(..., 2, nullptr) →
 *       f1480(..., 0) + ea540; fail → qWarning(299=0x12b) "Failed installing
 *       init_user_0 key" → return false.
 *   (3) Stage 3 Per-User CE & Gatekeeper/spblob routing: FUN_14044e830(&local_498,
 *       &local_4b0) lấy vector<uint> userIds {local_4b0..local_4a8, cap local_4a0};
 *       với mỗi userId = *puVar18:
 *       - ec3e0(this, &local_528, 3, userId): rỗng → qWarning(0x135=309)
 *         "User <id>: Prepare unlockUser0Key failed" + ea540(&local_528) → next;
 *       - nếu blob km_blob (+0xA0..+0xB8) không rỗng: gọi TEE vtbl+0x30
 *         (param_1[1] = CAndroidDecryptTee*) lấy keymaster key info; fail →
 *         qWarning(0x13f=319) "...failed getting keymaster key info"; nếu
 *         (local_538 & 2) → FUN_140416b90(*(param_1[1]+0x18)); ea540(&local_528).
 *       - FUN_140450970(&local_498, &local_4d0, userId) đọc profile key; nếu
 *         không rỗng (lVar6 != 0) → insert default entry FUN_1404153a0(local_1d8)
 *         vào QMap param_1 qua eb550 + eb230 + a0ce0.
 *       - Nếu không phải profile user (lVar6 == 0): FUN_1404508a0 load credential
 *         struct (&local_318, 0x128 B); nếu kind (local_318_hi) == 0 → insert
 *         empty entry FUN_1404153a0 + eac00(&local_318); ngược lại gọi TEE
 *         vtbl+0x18 lấy gatekeeper signature material (&local_3e8):
 *         * fail (cVar4 == 0): qCritical(0x15a=346) "...Failed getting gatekeeper
 *           signature material"; non-synthetic (local_310 == 0) → qWarning(0x188=392)
 *           "...Cannot brute force non-synthetic password without gatekeeper";
 *           synthetic (local_310 != 0) → qDebug(0x17d=381, QtMsgType 5) "...Brute
 *           force synthetic password without gatekeeper" + FUN_140453e30 unwrap
 *           spblob (fail → qWarning(0x180=384) "...Unwrap spblob password failed",
 *           ok → FUN_1404145d0 + eb550 + eb230 + a0ce0) + free scratch strings;
 *           tail ea070(&local_3d8) + eac00(&local_318).
 *         * ok (cVar4 != 0): non-synthetic → qDebug(0x16e=366, QtMsgType 5) +
 *           dispatch local_358==0 (FUN_140413970) / ==1 (FUN_140413530);
 *           synthetic → qDebug(0x15f=351, QtMsgType 5) + dispatch local_358==0
 *           (FUN_1404141c0) / ==1 (FUN_140413cf0); a0ce0 + ea070 + eac00.
 *       - Cuối vòng lặp: free vector userIds local_4b0, trả về
 *         `*(int *)(*param_1 + 4) != 0` (QMap size != 0) + releaseControlBlock(local_490).
 * Original unit: AndroidDecrypt.cpp (11 QMessageLogger sites: lines 0x120, 0x126,
 *   299, 0x135, 0x13f, 0x15a, 0x15f, 0x16e, 0x17d, 0x180, 0x188 — FOLD)
 * EVIDENCE: ev_f96395fc72b5b047fd2e137bb3f984e7552218124afba8c229b6708a006577e6
 *   (structs.h §7 alias AndroidDecrypt_unlockFbeHierarchy).
 * Ghidra: `local_318._0_4_`/`local_318._4_4_` → tách 2× undefined4
 *   `local_318` + `local_314` (cùng layout 8 B với ee390 `local_168`/`local_164`
 *   truyền vào FUN_1404508a0 + FUN_1403eac00); `local_308`/`local_2b8` src lẫn
 *   3/4 dấu `*` → chuẩn hoá `undefined8 ***`; `FUN_140453e30` arg3 declare
 *   `undefined8` → `reinterpret_cast<undefined8>(&local_548)`; release ctrl
 *   `local_490` → `releaseControlBlock`; `++_Uses` → `atomicIncUses`.
 */
bool FUN_1403efcc0(longlong *param_1, char param_2)
{
    byte bVar3;
    char cVar4;
    longlong *plVar5;
    longlong lVar6;
    undefined8 *puVar7;
    undefined4 *puVar9;
    QMapNodeBase *pQVar10;
    undefined8 uVar11;
    void **ppvVar12;
    void **ppvVar13;
    void **ppvVar14;
    void **ppvVar15;
    void *pvVar16;
    undefined8 ****ppppuVar17;
    uint *puVar18;
    bool bVar19;
    struct {
        undefined8 *local_548;
        longlong lStack_540;
        ulonglong local_538;
        ulonglong local_530;
        void *local_528;
        void *pvStack_520;
        undefined8 local_518;
        ulonglong local_510;
        undefined8 *local_508;
        undefined8 *local_500;
        undefined8 *local_4f8;
        void *local_4f0;
        undefined8 uStack_4e8;
        undefined8 local_4e0;
        ulonglong local_4d8;
        void *local_4d0;
        undefined8 uStack_4c8;
        undefined8 local_4c0;
        ulonglong local_4b8;
        uint *local_4b0;
        uint *local_4a8;
        longlong local_4a0;
        undefined8 local_498;
        longlong *local_490;
        undefined8 local_488;
        undefined8 local_480;
        undefined8 local_478;
        undefined8 local_470 [4];
        undefined8 local_450 [4];
        undefined8 local_430 [4];
        undefined8 local_410 [5];
        void *local_3e8;
        undefined8 local_3e0;
        longlong local_3d8;
        undefined8 uStack_3d0;
        undefined8 local_3c8;
        undefined8 local_3c0;
        undefined8 local_3b8;
        undefined8 uStack_3b0;
        undefined8 local_3a8;
        undefined8 local_3a0;
        undefined8 local_398;
        undefined8 uStack_390;
        undefined8 local_388;
        undefined8 local_380;
        undefined8 local_378;
        undefined8 uStack_370;
        undefined8 local_368;
        undefined8 local_360;
        int local_358;
        int pad_354;
        undefined8 pad_350[6];
        undefined8 *local_320;
        undefined4 local_318;                     /* Ghidra: local_318._0_4_ */
        undefined4 local_314;                     /* Ghidra: local_318._4_4_ */
        char local_310;
        char pad_30f[7];
        undefined8 ***local_308;
        undefined8 uStack_300;
        undefined8 local_2f8;
        ulonglong local_2f0;
        undefined8 local_2e8;
        undefined8 local_2e0;
        undefined8 local_2d8;
        undefined8 local_2d0;
        undefined8 uStack_2c8;
        undefined8 local_2c0;
        undefined8 local_2b8;
        undefined8 local_2b0;
        undefined8 uStack_2a8;
        undefined8 local_2a0;
        undefined8 local_298;
        undefined8 pad_290;
        undefined8 local_288;
        undefined8 uStack_280;
        undefined8 local_278;
        undefined8 local_270;
        undefined8 pad_268;
        undefined8 local_260;
        undefined8 uStack_258;
        undefined8 local_250;
        undefined8 local_248;
        undefined8 local_240;
        undefined8 uStack_238;
        undefined8 local_230;
        undefined8 local_228;
        undefined8 local_220;
        undefined8 uStack_218;
        undefined8 local_210;
        undefined8 local_208;
        undefined8 pad_200;
        undefined8 local_1f8 [4];
        undefined4 local_1d8 [104];
    } sf = {};
    auto &local_548 = sf.local_548;
    auto &lStack_540 = sf.lStack_540;
    auto &local_538 = sf.local_538;
    auto &local_530 = sf.local_530;
    auto &local_528 = sf.local_528;
    auto &pvStack_520 = sf.pvStack_520;
    auto &local_518 = sf.local_518;
    auto &local_510 = sf.local_510;
    auto &local_508 = sf.local_508;
    auto &local_500 = sf.local_500;
    auto &local_4f8 = sf.local_4f8;
    auto &local_4f0 = sf.local_4f0;
    auto &uStack_4e8 = sf.uStack_4e8;
    auto &local_4e0 = sf.local_4e0;
    auto &local_4d8 = sf.local_4d8;
    auto &local_4d0 = sf.local_4d0;
    auto &uStack_4c8 = sf.uStack_4c8;
    auto &local_4c0 = sf.local_4c0;
    auto &local_4b8 = sf.local_4b8;
    auto &local_4b0 = sf.local_4b0;
    auto &local_4a8 = sf.local_4a8;
    auto &local_4a0 = sf.local_4a0;
    auto &local_498 = sf.local_498;
    auto &local_490 = sf.local_490;
    auto &local_488 = sf.local_488;
    auto &local_480 = sf.local_480;
    auto &local_478 = sf.local_478;
    auto &local_470 = sf.local_470;
    auto &local_450 = sf.local_450;
    auto &local_430 = sf.local_430;
    auto &local_410 = sf.local_410;
    auto &local_3e8 = sf.local_3e8;
    auto &local_3e0 = sf.local_3e0;
    auto &local_3d8 = sf.local_3d8;
    auto &uStack_3d0 = sf.uStack_3d0;
    auto &local_3c8 = sf.local_3c8;
    auto &local_3c0 = sf.local_3c0;
    auto &local_3b8 = sf.local_3b8;
    auto &uStack_3b0 = sf.uStack_3b0;
    auto &local_3a8 = sf.local_3a8;
    auto &local_3a0 = sf.local_3a0;
    auto &local_398 = sf.local_398;
    auto &uStack_390 = sf.uStack_390;
    auto &local_388 = sf.local_388;
    auto &local_380 = sf.local_380;
    auto &local_378 = sf.local_378;
    auto &uStack_370 = sf.uStack_370;
    auto &local_368 = sf.local_368;
    auto &local_360 = sf.local_360;
    auto &local_358 = sf.local_358;
    auto &local_320 = sf.local_320;
    auto &local_318 = sf.local_318;
    auto &local_314 = sf.local_314;
    auto &local_310 = sf.local_310;
    auto &local_308 = sf.local_308;
    auto &uStack_300 = sf.uStack_300;
    auto &local_2f8 = sf.local_2f8;
    auto &local_2f0 = sf.local_2f0;
    auto &local_2e8 = sf.local_2e8;
    auto &local_2e0 = sf.local_2e0;
    auto &local_2d8 = sf.local_2d8;
    auto &local_2d0 = sf.local_2d0;
    auto &uStack_2c8 = sf.uStack_2c8;
    auto &local_2c0 = sf.local_2c0;
    auto &local_2b8 = sf.local_2b8;
    auto &local_2b0 = sf.local_2b0;
    auto &uStack_2a8 = sf.uStack_2a8;
    auto &local_2a0 = sf.local_2a0;
    auto &local_298 = sf.local_298;
    auto &local_288 = sf.local_288;
    auto &uStack_280 = sf.uStack_280;
    auto &local_278 = sf.local_278;
    auto &local_270 = sf.local_270;
    auto &local_260 = sf.local_260;
    auto &uStack_258 = sf.uStack_258;
    auto &local_250 = sf.local_250;
    auto &local_248 = sf.local_248;
    auto &local_240 = sf.local_240;
    auto &uStack_238 = sf.uStack_238;
    auto &local_230 = sf.local_230;
    auto &local_228 = sf.local_228;
    auto &local_220 = sf.local_220;
    auto &uStack_218 = sf.uStack_218;
    auto &local_210 = sf.local_210;
    auto &local_208 = sf.local_208;
    auto &local_1f8 = sf.local_1f8;
    auto &local_1d8 = sf.local_1d8;

    if (param_1[6] != 0) {
        atomicIncUses(reinterpret_cast<void *>(param_1[6]));
    }
    local_548 = reinterpret_cast<undefined8 *>(param_1[5]);
    lStack_540 = param_1[6];
    FUN_14044b9a0(&local_498, reinterpret_cast<undefined8 *>(&local_548));
    if (param_2 == '\0') {
LAB_1403efd91:
        plVar5 = FUN_1403ec3e0((longlong)param_1,
                               reinterpret_cast<longlong *>(&local_4b0), 1,
                               (undefined8 *)0x0);
        bVar3 = FUN_1403f1480((longlong)param_1, plVar5, '\0');
        FUN_1403ea540(reinterpret_cast<longlong *>(&local_4b0));
        if (bVar3 == 0) {
            /* QMessageLogger — AndroidDecrypt.cpp:294 (0x126), QtMsgType 2 */
            qWarning() << "Failed installing enablefilecrypto key";
            /* Ghidra 6243-6247 + tail 6659-6661: logger chain (sret &local_res8) +
             * stream-dtor tail → folded RAII */
        }
        else {
            plVar5 = FUN_1403ec3e0((longlong)param_1,
                                   reinterpret_cast<longlong *>(&local_4b0), 2,
                                   (undefined8 *)0x0);
            bVar3 = FUN_1403f1480((longlong)param_1, plVar5, '\0');
            FUN_1403ea540(reinterpret_cast<longlong *>(&local_4b0));
            if (bVar3 != 0) {
                FUN_14044e830(&local_498,
                              reinterpret_cast<longlong *>(&local_4b0));
                for (puVar18 = local_4b0; puVar18 != local_4a8;
                     puVar18 = puVar18 + 1) {
                    ppppuVar17 = reinterpret_cast<undefined8 ****>(
                        static_cast<ulonglong>(*puVar18));
                    FUN_1403ec3e0((longlong)param_1,
                                  reinterpret_cast<longlong *>(&local_528), 3,
                                  reinterpret_cast<undefined8 *>(ppppuVar17));
                    if (local_528 == pvStack_520) {
                        /* QMessageLogger — AndroidDecrypt.cpp:309 (0x135), QtMsgType 2 */
                        qWarning() << "User " << *puVar18
                                   << ": Prepare unlockUser0Key failed";
                        /* Ghidra 6259-6270: logger chain (sret &local_res8) →
                         * LAB_1403eff35 stream-dtor tail → folded RAII */
LAB_1403eff35:
                        FUN_1403ea540(reinterpret_cast<longlong *>(&local_528));
                    }
                    else {
                        if (*reinterpret_cast<longlong *>(
                                (longlong)local_528 + 0xb0) != 0) {
                            local_548 = reinterpret_cast<undefined8 *>(
                                (longlong)local_528 + 0xa0);
                            if (0xf < *reinterpret_cast<ulonglong *>(
                                          (longlong)local_528 + 0xb8)) {
                                local_548 = *reinterpret_cast<undefined8 **>(
                                    (longlong)local_528 + 0xa0);
                            }
                            lStack_540 = *reinterpret_cast<longlong *>(
                                (longlong)local_528 + 0xb0);
                            local_538 = 0;
                            cVar4 = (*reinterpret_cast<
                                char (**)(longlong *, void *)>(
                                *reinterpret_cast<longlong *>(param_1[1]) +
                                0x30))(
                                reinterpret_cast<longlong *>(param_1[1]),
                                &local_548);
                            if (cVar4 == '\0') {
                                /* QMessageLogger — AndroidDecrypt.cpp:319 (0x13f), QtMsgType 2 */
                                qWarning() << "User " << *puVar18
                                           << ": Prepare unlockUserKey - failed getting keymaster key info";
                                /* Ghidra 6284-6293: logger chain (sret &local_res18) →
                                 * goto LAB_1403eff35 stream-dtor tail → folded RAII */
                                goto LAB_1403eff35;
                            }
                            if ((local_538 & 2) != 0) {
                                FUN_140416b90(*reinterpret_cast<longlong **>(
                                    param_1[1] + 0x18));
                            }
                        }
                        FUN_1403ea540(reinterpret_cast<longlong *>(&local_528));
                        puVar7 = FUN_140450970(
                            &local_498,
                            reinterpret_cast<undefined8 *>(&local_4d0),
                            static_cast<ulonglong>(*puVar18));
                        lVar6 = static_cast<longlong>(puVar7[2]);
                        if (0xf < local_4b8) {
                            pvVar16 = local_4d0;
                            if ((0xfff < local_4b8 + 1) &&
                                (pvVar16 = *reinterpret_cast<void **>(
                                     (longlong)local_4d0 + -8),
                                 0x1f < (ulonglong)((longlong)local_4d0 +
                                                    (-8 - (longlong)pvVar16)))) {
                                /* WARNING: Subroutine does not return */
                                _invalid_parameter_noinfo_noreturn();
                            }
                            FUN_140e3676c(pvVar16);
                        }
                        if (lVar6 == 0) {
                            local_318 = 0;
                            local_314 = 0xe;
                            uStack_300 = 0;
                            local_2f8 = 0;
                            local_2f0 = 0xf;
                            local_308 = (undefined8 ***)0x0;
                            local_2e8 = 0;
                            local_2e0 = 0;
                            local_2d8 = 0;
                            uStack_2c8 = 0;
                            local_2c0 = 0;
                            local_2b8 = 0xf;
                            local_2d0 = 0;
                            uStack_2a8 = 0;
                            local_2a0 = 0;
                            local_298 = 0xf;
                            local_2b0 = 0;
                            uStack_280 = 0;
                            local_278 = 0;
                            local_270 = 0xf;
                            local_288 = 0;
                            uStack_258 = 0;
                            local_250 = 0;
                            local_248 = 0xf;
                            local_260 = 0;
                            uStack_238 = 0;
                            local_230 = 0;
                            local_228 = 0xf;
                            local_240 = 0;
                            uStack_218 = 0;
                            local_210 = 0;
                            local_208 = 0xf;
                            local_220 = 0;
                            FUN_1404508a0(
                                &local_498,
                                reinterpret_cast<undefined8 ****>(&local_318),
                                static_cast<ulonglong>(*puVar18), ppppuVar17);
                            if (local_314 == 0) {
                                puVar9 = FUN_1404153a0(local_1d8);
                                pQVar10 = FUN_1403eb550(param_1, puVar18);
                                FUN_1403eb230(
                                    reinterpret_cast<undefined4 *>(pQVar10),
                                    puVar9);
                                FUN_1403a0ce0(
                                    reinterpret_cast<void *>(local_1d8));
                                FUN_1403eac00((longlong)&local_318);
                            }
                            else {
                                local_3e8 = &local_308;
                                if (0xf < local_2f0) {
                                    local_3e8 = local_308;
                                }
                                local_3e0 = local_2f8;
                                uStack_3d0 = 0;
                                local_3c8 = 0;
                                local_3c0 = 0xf;
                                local_3d8 = 0;
                                uStack_3b0 = 0;
                                local_3a8 = 0;
                                local_3a0 = 0xf;
                                local_3b8 = 0;
                                uStack_390 = 0;
                                local_388 = 0;
                                local_380 = 0xf;
                                local_398 = 0;
                                uStack_370 = 0;
                                local_368 = 0;
                                local_360 = 0xf;
                                local_378 = 0;
                                local_358 = 0;
                                cVar4 = (*reinterpret_cast<
                                    char (**)(longlong *, void *)>(
                                    *reinterpret_cast<longlong *>(param_1[1]) +
                                    0x18))(
                                    reinterpret_cast<longlong *>(param_1[1]),
                                    &local_3e8);
                                if (cVar4 == '\0') {
                                    /* QMessageLogger — AndroidDecrypt.cpp:346 (0x15a), QtMsgType 3 */
                                    qCritical() << "User " << *puVar18
                                                << ": Failed getting gatekeeper signature material";
                                    /* Ghidra 6380-6389: logger chain (sret &local_res20,
                                     * type 3) + stream-dtor tail → folded RAII */
                                    if (local_310 == '\0') {
                                        /* QMessageLogger — AndroidDecrypt.cpp:392 (0x188), QtMsgType 2 */
                                        qWarning() << "User " << *puVar18
                                                   << ": Cannot brute force non-synthetic password without gatekeeper";
                                        /* Ghidra 6391-6402: logger chain (sret &local_338,
                                         * type 2) + stream-dtor tail → folded RAII */
                                    }
                                    else {
                                        /* QMessageLogger — AndroidDecrypt.cpp:381 (0x17d), QtMsgType 5 */
                                        qDebug() << "User " << *puVar18
                                                 << ": Brute force synthetic password without gatekeeper";
                                        /* Ghidra 6405-6415: logger chain (sret &local_348,
                                         * type 5) + stream-dtor tail → folded RAII */
                                        uStack_4c8 = 0;
                                        local_4c0 = 0;
                                        local_4b8 = 0xf;
                                        local_4d0 = (void *)0x0;
                                        uStack_4e8 = 0;
                                        local_4e0 = 0;
                                        local_4d8 = 0xf;
                                        local_4f0 = (void *)0x0;
                                        pvStack_520 = (void *)0x0;
                                        local_518 = 0;
                                        local_510 = 0xf;
                                        local_528 = (void *)0x0;
                                        lStack_540 = 0;
                                        local_538 = 0;
                                        local_530 = 0xf;
                                        local_548 = (undefined8 *)0x0;
                                        uVar11 = FUN_140453e30(
                                            &local_498, (longlong)&local_318,
                                            reinterpret_cast<undefined8>(
                                                &local_548),
                                            reinterpret_cast<uint *>(
                                                &local_4d0),
                                            reinterpret_cast<longlong *>(
                                                &local_4f0),
                                            &local_528);
                                        if (0xf < local_530) {
                                            puVar7 = local_548;
                                            if ((0xfff < local_530 + 1) &&
                                                (puVar7 = reinterpret_cast<
                                                     undefined8 *>(
                                                     local_548[-1]),
                                                 0x1f < (ulonglong)(
                                                            (longlong)local_548 +
                                                            (-8 -
                                                             (longlong)puVar7)))) {
                                                /* WARNING: Subroutine does not return */
                                                _invalid_parameter_noinfo_noreturn();
                                            }
                                            FUN_140e3676c(puVar7);
                                        }
                                        if ((char)uVar11 == '\0') {
                                            /* QMessageLogger — AndroidDecrypt.cpp:384 (0x180), QtMsgType 2 */
                                            qWarning() << "User " << *puVar18
                                                       << ": Unwrap spblob password failed";
                                            /* Ghidra 6445-6454: logger chain (sret &local_340,
                                             * type 2) + stream-dtor tail → folded RAII */
                                            if (0xf < local_510) {
                                                pvVar16 = local_528;
                                                if ((0xfff < local_510 + 1) &&
                                                    (pvVar16 =
                                                         *reinterpret_cast<
                                                             void **>(
                                                             (longlong)
                                                                 local_528 -
                                                             8),
                                                     0x1f <
                                                         (ulonglong)(
                                                             (longlong)
                                                                 local_528 +
                                                             (-8 -
                                                              (longlong)
                                                                  pvVar16)))) {
LAB_1403f0c36:
                                                    /* WARNING: Subroutine does not return */
                                                    _invalid_parameter_noinfo_noreturn();
                                                }
                                                FUN_140e3676c(pvVar16);
                                            }
                                        }
                                        else {
                                            local_320 = local_1f8;
                                            ppvVar12 = reinterpret_cast<void **>(
                                                FUN_140293c50(local_1f8,
                                                              &local_528));
                                            local_4f8 = local_450;
                                            ppvVar13 = reinterpret_cast<void **>(
                                                FUN_140293c50(local_450,
                                                              &local_4f0));
                                            local_508 = local_430;
                                            ppvVar14 = reinterpret_cast<void **>(
                                                FUN_140293c50(local_430,
                                                              &local_4d0));
                                            local_500 = local_410;
                                            ppvVar15 = reinterpret_cast<void **>(
                                                FUN_140293c50(local_410,
                                                              &local_288));
                                            local_488 = local_2e8;
                                            local_480 = local_2e0;
                                            local_478 = local_2d8;
                                            FUN_140293c50(local_470, &local_2d0);
                                            puVar9 = FUN_1404145d0(
                                                local_1d8, local_314,
                                                &local_488, ppvVar15, ppvVar14,
                                                ppvVar13, ppvVar12);
                                            pQVar10 =
                                                FUN_1403eb550(param_1, puVar18);
                                            FUN_1403eb230(
                                                reinterpret_cast<undefined4 *>(
                                                    pQVar10),
                                                puVar9);
                                            FUN_1403a0ce0(
                                                reinterpret_cast<void *>(
                                                    local_1d8));
                                            if (0xf < local_510) {
                                                pvVar16 = local_528;
                                                if ((0xfff < local_510 + 1) &&
                                                    (pvVar16 =
                                                         *reinterpret_cast<
                                                             void **>(
                                                             (longlong)
                                                                 local_528 -
                                                             8),
                                                     0x1f <
                                                         (ulonglong)(
                                                             (longlong)
                                                                 local_528 +
                                                             (-8 -
                                                              (longlong)
                                                                  pvVar16))))
                                                    goto LAB_1403f0c36;
                                                FUN_140e3676c(pvVar16);
                                            }
                                        }
                                        local_528 = reinterpret_cast<void *>(
                                            (ulonglong)local_528 &
                                            0xffffffffffffff00ULL);
                                        local_510 = 0xf;
                                        local_518 = 0;
                                        if (0xf < local_4d8) {
                                            pvVar16 = local_4f0;
                                            if ((0xfff < local_4d8 + 1) &&
                                                (pvVar16 =
                                                     *reinterpret_cast<void **>(
                                                         (longlong)local_4f0 +
                                                         -8),
                                                 0x1f <
                                                     (ulonglong)(
                                                         (longlong)local_4f0 +
                                                         (-8 -
                                                          (longlong)pvVar16)))) {
                                                /* WARNING: Subroutine does not return */
                                                _invalid_parameter_noinfo_noreturn();
                                            }
                                            FUN_140e3676c(pvVar16);
                                        }
                                        local_4f0 = reinterpret_cast<void *>(
                                            (ulonglong)local_4f0 &
                                            0xffffffffffffff00ULL);
                                        local_4d8 = 0xf;
                                        local_4e0 = 0;
                                        if (0xf < local_4b8) {
                                            pvVar16 = local_4d0;
                                            if ((0xfff < local_4b8 + 1) &&
                                                (pvVar16 =
                                                     *reinterpret_cast<void **>(
                                                         (longlong)local_4d0 +
                                                         -8),
                                                 0x1f <
                                                     (ulonglong)(
                                                         (longlong)local_4d0 +
                                                         (-8 -
                                                          (longlong)pvVar16)))) {
                                                /* WARNING: Subroutine does not return */
                                                _invalid_parameter_noinfo_noreturn();
                                            }
                                            FUN_140e3676c(pvVar16);
                                        }
                                        local_4c0 = 0;
                                        local_4b8 = 0xf;
                                        local_4d0 = reinterpret_cast<void *>(
                                            (ulonglong)local_4d0 &
                                            0xffffffffffffff00ULL);
                                    }
LAB_1403f072e:
                                    FUN_1403ea070(&local_3d8);
                                    FUN_1403eac00((longlong)&local_318);
                                }
                                else {
                                    if (local_310 == '\0') {
                                        /* QMessageLogger — AndroidDecrypt.cpp:366 (0x16e), QtMsgType 5 */
                                        qDebug() << "User " << *puVar18
                                                 << ": Brute force non-synthetic password with gatekeeper";
                                        /* Ghidra 6530-6540: logger chain (sret &local_328,
                                         * type 5) + stream-dtor tail → folded RAII */
                                        if (local_358 == 0) {
                                            local_548 = local_410;
                                            ppvVar12 = reinterpret_cast<void **>(
                                                FUN_140293c50(local_410,
                                                              &local_378));
                                            local_500 = local_430;
                                            ppvVar13 = reinterpret_cast<void **>(
                                                FUN_140293c50(local_430,
                                                              &local_3b8));
                                            ppvVar14 = reinterpret_cast<void **>(
                                                FUN_140293c50(local_450,
                                                              &local_3d8));
                                            puVar9 = FUN_140413970(
                                                local_1d8, local_314, ppvVar14,
                                                ppvVar13, ppvVar12);
                                            pQVar10 =
                                                FUN_1403eb550(param_1, puVar18);
                                            FUN_1403eb230(
                                                reinterpret_cast<undefined4 *>(
                                                    pQVar10),
                                                puVar9);
                                        }
                                        else {
                                            if (local_358 != 1)
                                                goto LAB_1403f072e;
                                            local_548 = local_410;
                                            ppvVar12 = reinterpret_cast<void **>(
                                                FUN_140293c50(local_410,
                                                              &local_378));
                                            local_500 = local_430;
                                            ppvVar13 = reinterpret_cast<void **>(
                                                FUN_140293c50(local_430,
                                                              &local_398));
                                            local_508 = local_450;
                                            ppvVar14 = reinterpret_cast<void **>(
                                                FUN_140293c50(local_450,
                                                              &local_3b8));
                                            ppvVar15 = reinterpret_cast<void **>(
                                                FUN_140293c50(local_1f8,
                                                              &local_3d8));
                                            puVar9 = FUN_140413530(
                                                local_1d8, local_314, ppvVar15,
                                                ppvVar14, ppvVar13, ppvVar12);
                                            pQVar10 =
                                                FUN_1403eb550(param_1, puVar18);
                                            FUN_1403eb230(
                                                reinterpret_cast<undefined4 *>(
                                                    pQVar10),
                                                puVar9);
                                        }
                                    }
                                    else {
                                        /* QMessageLogger — AndroidDecrypt.cpp:351 (0x15f), QtMsgType 5 */
                                        qDebug() << "User " << *puVar18
                                                 << ": Brute force synthetic password with gatekeeper";
                                        /* Ghidra 6567-6577: logger chain (sret &local_330,
                                         * type 5) + stream-dtor tail → folded RAII */
                                        if (local_358 == 0) {
                                            local_548 = local_410;
                                            ppvVar12 = reinterpret_cast<void **>(
                                                FUN_140293c50(local_410,
                                                              &local_378));
                                            local_500 = local_430;
                                            ppvVar13 = reinterpret_cast<void **>(
                                                FUN_140293c50(local_430,
                                                              &local_3b8));
                                            local_508 = local_450;
                                            ppvVar14 = reinterpret_cast<void **>(
                                                FUN_140293c50(local_450,
                                                              &local_3d8));
                                            local_488 = local_2e8;
                                            local_480 = local_2e0;
                                            local_478 = local_2d8;
                                            FUN_140293c50(local_470, &local_2d0);
                                            puVar9 = FUN_1404141c0(
                                                local_1d8, local_314,
                                                &local_488, ppvVar14, ppvVar13,
                                                ppvVar12);
                                            pQVar10 =
                                                FUN_1403eb550(param_1, puVar18);
                                            FUN_1403eb230(
                                                reinterpret_cast<undefined4 *>(
                                                    pQVar10),
                                                puVar9);
                                        }
                                        else {
                                            if (local_358 != 1)
                                                goto LAB_1403f072e;
                                            local_548 = local_410;
                                            ppvVar12 = reinterpret_cast<void **>(
                                                FUN_140293c50(local_410,
                                                              &local_378));
                                            local_500 = local_430;
                                            ppvVar13 = reinterpret_cast<void **>(
                                                FUN_140293c50(local_430,
                                                              &local_398));
                                            local_508 = local_450;
                                            ppvVar14 = reinterpret_cast<void **>(
                                                FUN_140293c50(local_450,
                                                              &local_3b8));
                                            local_4f8 = local_1f8;
                                            ppvVar15 = reinterpret_cast<void **>(
                                                FUN_140293c50(local_1f8,
                                                              &local_3d8));
                                            local_488 = local_2e8;
                                            local_480 = local_2e0;
                                            local_478 = local_2d8;
                                            FUN_140293c50(local_470, &local_2d0);
                                            puVar9 = FUN_140413cf0(
                                                local_1d8, local_314,
                                                &local_488, ppvVar15, ppvVar14,
                                                ppvVar13, ppvVar12);
                                            pQVar10 =
                                                FUN_1403eb550(param_1, puVar18);
                                            FUN_1403eb230(
                                                reinterpret_cast<undefined4 *>(
                                                    pQVar10),
                                                puVar9);
                                        }
                                    }
                                    FUN_1403a0ce0(
                                        reinterpret_cast<void *>(local_1d8));
                                    FUN_1403ea070(&local_3d8);
                                    FUN_1403eac00((longlong)&local_318);
                                }
                            }
                        }
                        else {
                            puVar9 = FUN_1404153a0(local_1d8);
                            pQVar10 = FUN_1403eb550(param_1, puVar18);
                            FUN_1403eb230(
                                reinterpret_cast<undefined4 *>(pQVar10),
                                puVar9);
                            FUN_1403a0ce0(reinterpret_cast<void *>(local_1d8));
                        }
                    }
                }
                if (local_4b0 != (uint *)0x0) {
                    puVar18 = local_4b0;
                    if ((0xfff < (ulonglong)(((local_4a0 - (longlong)local_4b0) >>
                                              2) *
                                             4)) &&
                        (puVar18 = *reinterpret_cast<uint **>(local_4b0 + -2),
                         0x1f < (ulonglong)((longlong)local_4b0 +
                                            (-8 - (longlong)puVar18)))) {
                        /* WARNING: Subroutine does not return */
                        _invalid_parameter_noinfo_noreturn();
                    }
                    FUN_140e3676c(puVar18);
                }
                bVar19 = *reinterpret_cast<int *>(*param_1 + 4) != 0;
                goto LAB_1403f0c5f;
            }
            /* QMessageLogger — AndroidDecrypt.cpp:299 (0x12b), QtMsgType 2 */
            qWarning() << "Failed installing init_user_0 key";
            /* Ghidra 6641-6645 + tail 6659-6661: logger chain (sret &local_res8) +
             * stream-dtor tail → folded RAII */
        }
    }
    else {
        plVar5 = FUN_1403ec3e0((longlong)param_1,
                               reinterpret_cast<longlong *>(&local_4b0), 0,
                               (undefined8 *)0x0);
        bVar3 = FUN_1403f1480((longlong)param_1, plVar5, '\x01');
        FUN_1403ea540(reinterpret_cast<longlong *>(&local_4b0));
        if (bVar3 != 0) goto LAB_1403efd91;
        /* QMessageLogger — AndroidDecrypt.cpp:288 (0x120), QtMsgType 2 */
        qWarning() << "Failed installing metadata key";
        /* Ghidra 6653-6661: logger chain (sret &local_res8) + stream-dtor tail
         * → folded RAII */
    }
    bVar19 = false;
LAB_1403f0c5f:
    /* Ghidra 6664-6681: release ctrl local_490 → releaseControlBlock */
    releaseControlBlock(reinterpret_cast<undefined8 *>(local_490));
    return bVar19;
}

/* ============================================================================
 * [VA: 0x1403f0cc0 | MOBILeditForensic.exe.c:641841 | FUN_1403f0cc0]
 * Reconstructed: prepare FDE credential entry cho QMap userId=0:
 *                (1) Acquire + move pair {param_1[5], param_1[6]} → &local_390
 *                    qua FUN_1404552a0; đọc raw footer FUN_140418100(param_1[3],
 *                    &local_258, param_3, param_4) + validate FUN_140456590
 *                    (CFullDisk::parseCryptoFooter); fail → qWarning(0xec=236)
 *                    "Invalid FDE crypto footer" → return 0.
 *                (2) Load FDE password data FUN_140456150(..., &local_2f8) +
 *                    map cipher/kdf kind FUN_1404564a0(..., local_res8); fail
 *                    → qWarning(0xf3=243) "Failed loading FDE password data"
 *                    → return 0.
 *                (3) Nếu local_res8[0] != 0 (có password): dispatch theo
 *                    (int)local_2f8 (crypt_type):
 *                    - 1: FUN_140414aa0 → insert QMap[0] (eb550 + eb230 + a0ce0)
 *                    - 2: FUN_140414d30 → insert QMap[0]
 *                    - 5: alloc tree sentinel 0x58 B (local_3e8, flags 0x101) +
 *                         gọi TEE vtbl+0x20 lấy keymaster RSA key material;
 *                         fail → qWarning(0x10d=269) "Failed getting keymaster
 *                         RSA key material" (return 0); ok → FUN_140414fc0 +
 *                         insert QMap[0] (return 1); cleanup eaf50 + e9060 +
 *                         free sentinel.
 *                    - khác / -1: qWarning(0x115=277) "Unknown FDE key
 *                      derivation type" → return 0.
 *                (4) Nếu local_res8[0] == 0 (default-encrypted): insert empty
 *                    entry FUN_1404153a0 vào QMap[0]; nếu crypt_type == 5 thì
 *                    verify TEE vtbl+0x20 (fail → return 0); cuối cùng gọi
 *                    FUN_140415a30(*(param_1[1]+0x18), &local_3e8, 9) +
 *                    QVariant::~QVariant → return 1.
 *                (5) Epilogue: eae30(&local_2f8) + free footer string local_258
 *                    (CONCAT71) + releaseControlBlock(local_388).
 * Original unit: AndroidDecrypt.cpp (4× qWarning lines 0xec, 0xf3, 0x10d, 0x115
 *   — FOLD)
 * Ghidra: `uStack_257` undefined7 → undefined8; `local_2b8` src lẫn 4/5 dấu `*`
 *   → chuẩn hoá `undefined8 ****`; CONCAT71 → LO | (HI7 << 8); userId key = 0
 *   (Ghidra mask `local_res10 & 0xffffffff00000000` để xoá low 32-bit rồi truyền
 *   `(uint *)&local_res10` vào eb550). INFERRED: tên symbol.
 * ============================================================================ */
undefined8 FUN_1403f0cc0(longlong *param_1, undefined8 param_2,
                         undefined8 param_3, undefined8 param_4)
{
    void *pvVar3;
    char cVar4;
    ulonglong uVar5;
    undefined8 uVar8;
    undefined4 *puVar9;
    QMapNodeBase *pQVar10;
    longlong *plVar11;
    void **ppvVar12;
    void **ppvVar13;
    void *pvVar14;
    int local_res8 [2];
    undefined8 *local_res10;
    undefined8 *local_res18;
    undefined8 *local_res20;
    struct {
        void *local_3e8;
        longlong lStack_3e0;
        void *local_3d8;
        undefined8 local_3d0;
        undefined8 local_3c8;
        undefined8 local_3c0;
        undefined8 local_3b8;
        undefined8 local_3b0 [4];
        undefined8 local_390;
        longlong *local_388;
        undefined8 pad_380;
        void *local_378;
        undefined8 local_370;
        void **local_368;
        longlong local_360 [13];
        undefined8 local_2f8;
        undefined8 local_2f0;
        undefined8 local_2e8;
        undefined8 local_2e0;
        undefined8 local_2d8;
        undefined8 uStack_2d0;
        undefined8 local_2c8;
        undefined8 uStack_2c0;
        undefined8 ****local_2b8;
        undefined8 uStack_2b0;
        undefined8 local_2a8;
        ulonglong local_2a0;
        undefined8 local_298;
        undefined8 uStack_290;
        undefined8 local_288;
        undefined8 uStack_280;
        undefined8 local_278;
        undefined8 uStack_270;
        undefined8 local_268;
        undefined8 uStack_260;
        union {
            struct {
                undefined1 local_258;
                uint8_t pad_257[7];
            };
            ulonglong uFull_258;
        };
        undefined8 uStack_250;
        undefined8 local_248;
        ulonglong uStack_240;
        undefined8 local_238 [4];
        undefined8 local_218 [4];
        undefined8 local_1f8 [4];
        undefined4 local_1d8 [106];
    } sf = {};
    auto &local_3e8 = sf.local_3e8;
    auto &lStack_3e0 = sf.lStack_3e0;
    auto &local_3d8 = sf.local_3d8;
    auto &local_3d0 = sf.local_3d0;
    auto &local_3c8 = sf.local_3c8;
    auto &local_3c0 = sf.local_3c0;
    auto &local_3b8 = sf.local_3b8;
    auto &local_3b0 = sf.local_3b0;
    auto &local_390 = sf.local_390;
    auto &local_388 = sf.local_388;
    auto &local_378 = sf.local_378;
    auto &local_370 = sf.local_370;
    auto &local_368 = sf.local_368;
    auto &local_360 = sf.local_360;
    auto &local_2f8 = sf.local_2f8;
    auto &local_2f0 = sf.local_2f0;
    auto &local_2e8 = sf.local_2e8;
    auto &local_2e0 = sf.local_2e0;
    auto &local_2d8 = sf.local_2d8;
    auto &uStack_2d0 = sf.uStack_2d0;
    auto &local_2c8 = sf.local_2c8;
    auto &uStack_2c0 = sf.uStack_2c0;
    auto &local_2b8 = sf.local_2b8;
    auto &uStack_2b0 = sf.uStack_2b0;
    auto &local_2a8 = sf.local_2a8;
    auto &local_2a0 = sf.local_2a0;
    auto &local_298 = sf.local_298;
    auto &uStack_290 = sf.uStack_290;
    auto &local_288 = sf.local_288;
    auto &uStack_280 = sf.uStack_280;
    auto &local_278 = sf.local_278;
    auto &uStack_270 = sf.uStack_270;
    auto &local_268 = sf.local_268;
    auto &uStack_260 = sf.uStack_260;
    auto &local_258 = sf.local_258;
    auto &local_248 = sf.local_248;
    auto &uStack_240 = sf.uStack_240;
    auto &local_238 = sf.local_238;
    auto &local_218 = sf.local_218;
    auto &local_1f8 = sf.local_1f8;
    auto &local_1d8 = sf.local_1d8;

    (void)param_2;
    local_res10 = (undefined8 *)0x0;
    if (param_1[6] != 0) {
        atomicIncUses(reinterpret_cast<void *>(param_1[6]));
    }
    local_3e8 = reinterpret_cast<void *>(param_1[5]);
    lStack_3e0 = param_1[6];
    FUN_1404552a0(&local_390, reinterpret_cast<undefined8 *>(&local_3e8));
    FUN_140418100(reinterpret_cast<longlong *>(param_1[3]),
                  reinterpret_cast<undefined8 *>(&local_258), param_3, param_4);
    uVar5 = FUN_140456590(&local_390,
                          reinterpret_cast<undefined8 *>(&local_258), param_3,
                          param_4);
    if ((char)uVar5 == '\0') {
        /* QMessageLogger — AndroidDecrypt.cpp:236 (0xec), QtMsgType 2 */
        qWarning() << "Invalid FDE crypto footer";
        /* Ghidra 6762-6769: logger chain (sret &local_res10, type 2) +
         * stream-dtor tail → folded RAII */
        uVar8 = 0;
        goto LAB_1403f13ce;
    }
    local_2f8 = 0;
    local_2f0 = 0;
    local_2e8 = 0;
    local_2e0 = 0;
    uStack_2d0 = 0;
    local_2c8 = 0;
    uStack_2c0 = 0xf;
    local_2d8 = 0;
    uStack_2b0 = 0;
    local_2a8 = 0;
    local_2a0 = 0xf;
    local_2b8 = (undefined8 ****)0x0;
    uStack_290 = 0;
    local_288 = 0;
    uStack_280 = 0xf;
    local_298 = 0;
    uStack_270 = 0;
    local_268 = 0;
    uStack_260 = 0xf;
    local_278 = 0;
    uVar8 = FUN_140456150(&local_390,
                          reinterpret_cast<undefined8 *>(&local_258),
                          reinterpret_cast<undefined4 *>(&local_2f8));
    if ((char)uVar8 == '\0') {
LAB_1403f1370:
        /* QMessageLogger — AndroidDecrypt.cpp:243 (0xf3), QtMsgType 2 */
        qWarning() << "Failed loading FDE password data";
        /* Ghidra 6796-6804: logger chain (sret &local_res10, type 2) →
         * LAB_1403f13ab stream-dtor tail → folded RAII */
LAB_1403f13ab:
LAB_1403f13c1:
        uVar8 = 0;
    }
    else {
        uVar5 = FUN_1404564a0(&local_390,
                              reinterpret_cast<undefined8 *>(&local_258),
                              reinterpret_cast<undefined4 *>(local_res8));
        if ((char)uVar5 == '\0') goto LAB_1403f1370;
        if (local_res8[0] != 0) {
            if ((int)local_2f8 != -1) {
                if ((int)local_2f8 == 1) {
                    local_res10 = local_238;
                    ppvVar12 = reinterpret_cast<void **>(
                        FUN_140293c50(local_238, &local_298));
                    local_3c8 = local_2f0;
                    local_3c0 = local_2e8;
                    local_3b8 = local_2e0;
                    FUN_140293c50(local_3b0, &local_2d8);
                    puVar9 = FUN_140414aa0(
                        local_1d8, static_cast<undefined4>(local_res8[0]),
                        &local_3c8, ppvVar12);
                    local_res10 = reinterpret_cast<undefined8 *>(
                        (ulonglong)local_res10 & 0xffffffff00000000ULL);
                    pQVar10 = FUN_1403eb550(
                        param_1, reinterpret_cast<uint *>(&local_res10));
                    FUN_1403eb230(reinterpret_cast<undefined4 *>(pQVar10),
                                  puVar9);
                    FUN_1403a0ce0(reinterpret_cast<void *>(local_1d8));
                    uVar8 = 1;
                }
                else if ((int)local_2f8 == 2) {
                    local_res10 = local_238;
                    ppvVar12 = reinterpret_cast<void **>(
                        FUN_140293c50(local_238, &local_298));
                    local_3c8 = local_2f0;
                    local_3c0 = local_2e8;
                    local_3b8 = local_2e0;
                    FUN_140293c50(local_3b0, &local_2d8);
                    puVar9 = FUN_140414d30(
                        local_1d8, static_cast<undefined4>(local_res8[0]),
                        &local_3c8, ppvVar12);
                    local_res10 = reinterpret_cast<undefined8 *>(
                        (ulonglong)local_res10 & 0xffffffff00000000ULL);
                    pQVar10 = FUN_1403eb550(
                        param_1, reinterpret_cast<uint *>(&local_res10));
                    FUN_1403eb230(reinterpret_cast<undefined4 *>(pQVar10),
                                  puVar9);
                    FUN_1403a0ce0(reinterpret_cast<void *>(local_1d8));
                    uVar8 = 1;
                }
                else {
                    if ((int)local_2f8 != 5) goto LAB_1403f1333;
                    local_378 = &local_2b8;
                    if (0xf < local_2a0) {
                        local_378 = local_2b8;
                    }
                    local_370 = local_2a8;
                    local_3e8 = (void *)0x0;
                    lStack_3e0 = 0;
                    local_3e8 = FUN_140e361a4(0x58);
                    *reinterpret_cast<void **>(local_3e8) = local_3e8;
                    *reinterpret_cast<void **>((longlong)local_3e8 + 8) =
                        local_3e8;
                    *reinterpret_cast<void **>((longlong)local_3e8 + 0x10) =
                        local_3e8;
                    *reinterpret_cast<undefined2 *>((longlong)local_3e8 +
                                                    0x18) = 0x101;
                    local_368 = &local_3e8;
                    local_360[1] = 0;
                    local_360[2] = 0;
                    local_360[3] = 0xf;
                    local_360[0] = 0;
                    local_360[5] = 0;
                    local_360[6] = 0;
                    local_360[7] = 0xf;
                    local_360[4] = 0;
                    local_360[9] = 0;
                    local_360[10] = 0;
                    local_360[0xb] = 0xf;
                    local_360[8] = 0;
                    cVar4 = (*reinterpret_cast<char (**)(longlong *, void *)>(
                        *reinterpret_cast<longlong *>(param_1[1]) + 0x20))(
                        reinterpret_cast<longlong *>(param_1[1]), &local_378);
                    if (cVar4 == '\0') {
                        /* QMessageLogger — AndroidDecrypt.cpp:269 (0x10d), QtMsgType 2 */
                        qWarning() << "Failed getting keymaster RSA key material";
                        /* Ghidra 6870-6878: logger chain (sret &local_res10,
                         * type 2) + stream-dtor tail → folded RAII */
                        uVar8 = 0;
                    }
                    else {
                        local_res10 = local_218;
                        plVar11 = FUN_140293c50(local_218, local_360 + 8);
                        local_res18 = local_1f8;
                        ppvVar12 = reinterpret_cast<void **>(
                            FUN_140293c50(local_1f8, local_360));
                        local_res20 = local_238;
                        ppvVar13 = reinterpret_cast<void **>(
                            FUN_140293c50(local_238, &local_298));
                        local_3c8 = local_2f0;
                        local_3c0 = local_2e8;
                        local_3b8 = local_2e0;
                        FUN_140293c50(local_3b0, &local_2d8);
                        puVar9 = FUN_140414fc0(
                            local_1d8, static_cast<undefined4>(local_res8[0]),
                            &local_3c8, ppvVar13, ppvVar12, plVar11);
                        local_res10 = reinterpret_cast<undefined8 *>(
                            (ulonglong)local_res10 & 0xffffffff00000000ULL);
                        pQVar10 = FUN_1403eb550(
                            param_1, reinterpret_cast<uint *>(&local_res10));
                        FUN_1403eb230(reinterpret_cast<undefined4 *>(pQVar10),
                                      puVar9);
                        FUN_1403a0ce0(reinterpret_cast<void *>(local_1d8));
                        uVar8 = 1;
                    }
                    FUN_1403eaf50(local_360);
                    FUN_1403e9060(
                        reinterpret_cast<longlong *>(&local_3e8),
                        reinterpret_cast<longlong *>(&local_3e8),
                        *reinterpret_cast<longlong **>((longlong)local_3e8 +
                                                       8));
                    FUN_140e3676c(local_3e8);
                }
                goto LAB_1403f13c4;
            }
LAB_1403f1333:
            /* QMessageLogger — AndroidDecrypt.cpp:277 (0x115), QtMsgType 2 */
            qWarning() << "Unknown FDE key derivation type";
            /* Ghidra 6906-6911: logger chain (sret &local_res10, type 2) →
             * goto LAB_1403f13ab stream-dtor tail → folded RAII */
            goto LAB_1403f13ab;
        }
        puVar9 = FUN_1404153a0(local_1d8);
        local_res10 = reinterpret_cast<undefined8 *>(
            (ulonglong)local_res10 & 0xffffffff00000000ULL);
        pQVar10 =
            FUN_1403eb550(param_1, reinterpret_cast<uint *>(&local_res10));
        FUN_1403eb230(reinterpret_cast<undefined4 *>(pQVar10), puVar9);
        FUN_1403a0ce0(reinterpret_cast<void *>(local_1d8));
        if ((int)local_2f8 == 5) {
            local_378 = &local_2b8;
            if (0xf < local_2a0) {
                local_378 = local_2b8;
            }
            local_370 = local_2a8;
            local_3d8 = (void *)0x0;
            local_3d0 = 0;
            local_3d8 = FUN_140e361a4(0x58);
            *reinterpret_cast<void **>(local_3d8) = local_3d8;
            *reinterpret_cast<void **>((longlong)local_3d8 + 8) = local_3d8;
            *reinterpret_cast<void **>((longlong)local_3d8 + 0x10) = local_3d8;
            *reinterpret_cast<undefined2 *>((longlong)local_3d8 + 0x18) = 0x101;
            local_368 = &local_3d8;
            local_360[1] = 0;
            local_360[2] = 0;
            local_360[3] = 0xf;
            local_360[0] = 0;
            local_360[5] = 0;
            local_360[6] = 0;
            local_360[7] = 0xf;
            local_360[4] = 0;
            local_360[9] = 0;
            local_360[10] = 0;
            local_360[0xb] = 0xf;
            local_360[8] = 0;
            cVar4 = (*reinterpret_cast<char (**)(longlong *, void *)>(
                *reinterpret_cast<longlong *>(param_1[1]) + 0x20))(
                reinterpret_cast<longlong *>(param_1[1]), &local_378);
            if (cVar4 != '\0') {
                FUN_1403eaf50(local_360);
                FUN_1403e9060(
                    reinterpret_cast<longlong *>(&local_3d8),
                    reinterpret_cast<longlong *>(&local_3d8),
                    *reinterpret_cast<longlong **>((longlong)local_3d8 + 8));
                FUN_140e3676c(local_3d8);
                goto LAB_1403f0f8a;
            }
            FUN_1403eaf50(local_360);
            FUN_1403e9060(
                reinterpret_cast<longlong *>(&local_3d8),
                reinterpret_cast<longlong *>(&local_3d8),
                *reinterpret_cast<longlong **>((longlong)local_3d8 + 8));
            FUN_140e3676c(local_3d8);
            goto LAB_1403f13c1;
        }
LAB_1403f0f8a:
        FUN_140415a30(*reinterpret_cast<undefined8 **>(param_1[1] + 0x18),
                      reinterpret_cast<QVariant *>(&local_3e8), 9);
        reinterpret_cast<QVariant *>(&local_3e8)->~QVariant();
        uVar8 = 1;
    }
LAB_1403f13c4:
    FUN_1403eae30((longlong)&local_2f8);
LAB_1403f13ce:
    if (0xf < uStack_240) {
        pvVar3 = reinterpret_cast<void *>(sf.uFull_258);
        pvVar14 = pvVar3;
        if ((0xfff < uStack_240 + 1) &&
            (pvVar14 = *reinterpret_cast<void **>((longlong)pvVar3 + -8),
             0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar14)))) {
            /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
        }
        FUN_140e3676c(pvVar14);
    }
    local_248 = 0;
    uStack_240 = 0xf;
    local_258 = 0;
    /* Ghidra 6978-6995: release ctrl local_388 → releaseControlBlock */
    releaseControlBlock(reinterpret_cast<undefined8 *>(local_388));
    return uVar8;
}

/* ============================================================================
 * [VA: 0x1403f1480 | MOBILeditForensic.exe.c:642156 | FUN_1403f1480]
 * Reconstructed: decrypt + install danh sách vold key blobs trong vector
 *                param_2 {begin=*param_2, end=param_2[1]} (stride 0xC0 =
 *                Blob6Strings): acquire + move pair {*(param_1+0x28),
 *                *(param_1+0x30)} → &local_78; với mỗi blob lVar10:
 *                FUN_140452ba0(&local_78, local_48, lVar10, &local_98,
 *                &local_68) (decrypt vold key với empty secret &local_98);
 *                param_3 == 0 → FUN_1403ef590 (install fscrypt key);
 *                param_3 != 0 → FUN_1403ef800 (install metadata key);
 *                OR kết quả byte thấp vào bVar11; free scratch strings
 *                local_98 + local_68; kết thúc vòng lặp → releaseControlBlock
 *                (plVar5) + return bVar11.
 * Original unit: AndroidDecrypt.cpp (không logger)
 * Ghidra: release ctrl plVar5 (= local_70) → releaseControlBlock; LAB_1403f169c
 *   = shared free tail cho local_68 giữa 2 nhánh param_3. INFERRED: tên symbol.
 * ============================================================================ */
byte FUN_1403f1480(longlong param_1, longlong *param_2, char param_3)
{
    longlong lVar4;
    longlong *plVar5;
    ulonglong *puVar6;
    ulonglong uVar7;
    void *pvVar8;
    undefined8 ******ppppppuVar9;
    longlong lVar10;
    byte bVar11;
    struct {
        void *local_98;
        undefined8 uStack_90;
        undefined8 local_88;
        ulonglong local_80;
        undefined8 local_78;
        longlong *local_70;
        undefined8 ******local_68;
        undefined8 uStack_60;
        undefined8 local_58;
        ulonglong local_50;
        ulonglong local_48 [4];
    } sf = {};
    auto &local_98 = sf.local_98;
    auto &uStack_90 = sf.uStack_90;
    auto &local_88 = sf.local_88;
    auto &local_80 = sf.local_80;
    auto &local_78 = sf.local_78;
    auto &local_70 = sf.local_70;
    auto &local_68 = sf.local_68;
    auto &uStack_60 = sf.uStack_60;
    auto &local_58 = sf.local_58;
    auto &local_50 = sf.local_50;
    auto &local_48 = sf.local_48;

    if (*reinterpret_cast<longlong *>(param_1 + 0x30) != 0) {
        atomicIncUses(reinterpret_cast<void *>(
            *reinterpret_cast<longlong *>(param_1 + 0x30)));
    }
    local_98 = *reinterpret_cast<void **>(param_1 + 0x28);
    uStack_90 = *reinterpret_cast<undefined8 *>(param_1 + 0x30);
    FUN_14044b9a0(&local_78, reinterpret_cast<undefined8 *>(&local_98));
    bVar11 = 0;
    lVar10 = *param_2;
    lVar4 = param_2[1];
    plVar5 = local_70;
    do {
        if (lVar10 == lVar4) {
            /* Ghidra 7041-7058: release ctrl plVar5 → releaseControlBlock */
            releaseControlBlock(reinterpret_cast<undefined8 *>(plVar5));
            return bVar11;
        }
        local_58 = 0;
        local_50 = 0xf;
        uStack_60 = 0;
        local_68 = (undefined8 ******)0x0;
        local_70 = plVar5;
        if (param_3 == '\0') {
            uStack_90 = 0;
            local_88 = 0;
            local_80 = 0xf;
            local_98 = (void *)0x0;
            puVar6 = FUN_140452ba0(&local_78, local_48, lVar10,
                                   (longlong)&local_98, &local_68);
            uVar7 = FUN_1403ef590(param_1, reinterpret_cast<longlong *>(puVar6));
            bVar11 = bVar11 | static_cast<byte>(uVar7);
            if (0xf < local_80) {
                pvVar8 = local_98;
                if ((0xfff < local_80 + 1) &&
                    (pvVar8 = *reinterpret_cast<void **>((longlong)local_98 +
                                                         -8),
                     0x1f < (ulonglong)((longlong)local_98 +
                                        (-8 - (longlong)pvVar8)))) {
                    /* WARNING: Subroutine does not return */
                    _invalid_parameter_noinfo_noreturn();
                }
                FUN_140e3676c(pvVar8);
            }
            local_88 = 0;
            local_80 = 0xf;
            local_98 = reinterpret_cast<void *>(
                (ulonglong)local_98 & 0xffffffffffffff00ULL);
            if (0xf < local_50) {
                ppppppuVar9 = local_68;
                if ((0xfff < local_50 + 1) &&
                    (ppppppuVar9 =
                         reinterpret_cast<undefined8 ******>(local_68[-1]),
                     0x1f < (ulonglong)((longlong)local_68 +
                                        (-8 - (longlong)ppppppuVar9)))) {
                    /* WARNING: Subroutine does not return */
                    _invalid_parameter_noinfo_noreturn();
                }
                goto LAB_1403f169c;
            }
        }
        else {
            uStack_90 = 0;
            local_88 = 0;
            local_80 = 0xf;
            local_98 = (void *)0x0;
            puVar6 = FUN_140452ba0(&local_78, local_48, lVar10,
                                   (longlong)&local_98, &local_68);
            uVar7 = FUN_1403ef800(param_1, reinterpret_cast<longlong *>(puVar6));
            bVar11 = bVar11 | static_cast<byte>(uVar7);
            if (0xf < local_80) {
                pvVar8 = local_98;
                if ((0xfff < local_80 + 1) &&
                    (pvVar8 = *reinterpret_cast<void **>((longlong)local_98 +
                                                         -8),
                     0x1f < (ulonglong)((longlong)local_98 +
                                        (-8 - (longlong)pvVar8)))) {
                    /* WARNING: Subroutine does not return */
                    _invalid_parameter_noinfo_noreturn();
                }
                FUN_140e3676c(pvVar8);
            }
            local_88 = 0;
            local_80 = 0xf;
            local_98 = reinterpret_cast<void *>(
                (ulonglong)local_98 & 0xffffffffffffff00ULL);
            if (0xf < local_50) {
                ppppppuVar9 = local_68;
                if ((0xfff < local_50 + 1) &&
                    (ppppppuVar9 =
                         reinterpret_cast<undefined8 ******>(local_68[-1]),
                     0x1f < (ulonglong)((longlong)local_68 +
                                        (-8 - (longlong)local_68[-1])))) {
                    /* WARNING: Subroutine does not return */
                    _invalid_parameter_noinfo_noreturn();
                }
LAB_1403f169c:
                local_80 = 0xf;
                local_88 = 0;
                FUN_140e3676c(ppppppuVar9);
            }
        }
        lVar10 = lVar10 + 0xc0;
        plVar5 = local_70;
    } while (true);
}

/* ============================================================================
 * [VA: 0x1403f1720 | MOBILeditForensic.exe.c:642296 | FUN_1403f1720]
 * Reconstructed: kiểm tra password candidate param_2 (MsvcStdString*, length
 *                tại +0x10) có khớp credential kind của userId param_3 trong
 *                QMap param_1 (tra qua FUN_1403ec310):
 *                - kind == 0 (invalid/none) → false;
 *                - kind == 1 (empty/default password) → param_2.size == 0;
 *                - kind != 0,1 (có password) → param_2.size != 0.
 * Original unit: AndroidDecrypt.cpp (không logger)
 * INFERRED: tên symbol — predicate validate credential input trước unlock.
 * ============================================================================ */
bool FUN_1403f1720(longlong *param_1, longlong param_2, uint param_3)
{
    int *piVar1;

    piVar1 = reinterpret_cast<int *>(FUN_1403ec310(param_1, param_3));
    if (*piVar1 == 0) {
        return false;
    }
    piVar1 = reinterpret_cast<int *>(FUN_1403ec310(param_1, param_3));
    if (*piVar1 == 1) {
        return *reinterpret_cast<longlong *>(param_2 + 0x10) == 0;
    }
    return *reinterpret_cast<longlong *>(param_2 + 0x10) != 0;
}

/* ============================================================================
 * [VA: 0x1403f17a0 | MOBILeditForensic.exe.c:642314 | FUN_1403f17a0]
 * Reconstructed: khởi tạo std::function / callback progress slot tại
 *                param_1+0x38..+0x48 (MSVC std::_Func_class SBO 64-byte
 *                `param_3`, target pointer tại `param_3[7]` = +0x38):
 *                - clone/move callable `param_3[7]` sang `*(param_1+0x38)` qua
 *                  vft[0](puVar1, param_1);
 *                - set `*(uint32_t*)(param_1+0x40) = param_2`,
 *                  `*(uint32_t*)(param_1+0x44) = 0xffffffff`,
 *                  `*(uint64_t*)(param_1+0x48) = 0`;
 *                - nếu callable khác null: invoke vft[2] (+0x10) với
 *                  `(0, 100)` (initial progress 0 / 100);
 *                - destroy nguồn `param_3[7]` qua vft[4] (+0x20, flag
 *                  `plVar2 != param_3`) và zero `param_3[7]`.
 * Original unit: AndroidDecrypt.cpp (không logger)
 * INFERRED: tên symbol — hàm cuối vùng Range 1 (0x1403e88e0..0x1403f17a0)
 *   thuộc AndroidDecrypt.cpp.
 * ============================================================================ */
longlong FUN_1403f17a0(longlong param_1, undefined4 param_2, longlong *param_3)
{
    undefined8 *puVar1;
    longlong *plVar2;
    longlong local_res20;
    undefined8 local_28 [2];

    plVar2 = (longlong *)0x0;
    *reinterpret_cast<undefined8 *>(param_1 + 0x38) = 0;
    puVar1 = reinterpret_cast<undefined8 *>(param_3[7]);
    local_res20 = param_1;
    if (puVar1 != (undefined8 *)0x0) {
        plVar2 = (*reinterpret_cast<longlong *(**)(undefined8 *, longlong)>(
            *puVar1))(puVar1, param_1);
        *reinterpret_cast<longlong **>(param_1 + 0x38) = plVar2;
    }
    *reinterpret_cast<undefined4 *>(param_1 + 0x40) = param_2;
    *reinterpret_cast<undefined4 *>(param_1 + 0x44) = 0xffffffff;
    *reinterpret_cast<undefined8 *>(param_1 + 0x48) = 0;
    if (plVar2 != (longlong *)0x0) {
        local_res20 = 100;
        local_28[0] = 0;
        (*reinterpret_cast<void (**)(longlong *, undefined8 *, longlong *)>(
            *plVar2 + 0x10))(plVar2, local_28, &local_res20);
    }
    plVar2 = reinterpret_cast<longlong *>(param_3[7]);
    if (plVar2 != (longlong *)0x0) {
        (*reinterpret_cast<void (**)(longlong *, bool)>(*plVar2 + 0x20))(
            plVar2, plVar2 != param_3);
        param_3[7] = 0;
    }
    return param_1;
}
