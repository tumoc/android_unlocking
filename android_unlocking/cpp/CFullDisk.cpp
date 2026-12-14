/*
 * CFullDisk.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\CFullDisk.cpp
 *   (INFERRED — không có literal QMessageLogger "...CFullDisk.cpp" trong dải
 *    carved; tên unit theo header src/07 "Original Units: CFullDisk, ..." +
 *    REA banner "CFullDisk::deriveScryptKeymasterKey" + alias structs.h §7:
 *    CFullDisk_deriveScryptKeymasterKey = FUN_1404552d0,
 *    CFullDisk_parseCryptoFooter = FUN_140456590.)
 * Nguồn tái tạo: ../src/07_fde_fulldisk_and_mtk_lba.c — 24 hàm:
 *   20 hàm mang marker `[VA: ...]` + 2 hàm REA banner
 *   (FUN_1404552d0 = CFullDisk::deriveScryptKeymasterKey,
 *    FUN_140456590 = CFullDisk::parseCryptoFooter) + 2 FID library helper
 *   (deallocate ×2 @src:1610/1652 — comdat fold, không tính 44 marker).
 * Subsystem: Full-Disk Encryption (crypt_mnt_ftr 0xD0B5B1C4) — FDE scrypt
 *   intermediate-key derivation + TEE RSA-2048 unwrap master key + crypto
 *   footer parsing; dải 0x140456c20..0x140457240 = MSVC STL/string_view
 *   COMDAT helpers (linker fold vào dải VA của unit này).
 * Style: xem STYLE_GUIDE.md. Trung thành hành vi + layout; idiom MSVC/Qt
 *   viết lại C++ (RAII) nhưng giữ control flow, hằng số, literal, thứ tự
 *   vftable slot.
 *
 * Mã QtMsgType trong các literal QMessageLogger: 2 = qWarning, 3 = qCritical.
 * ĐẶC BIỆT unit này: logger của các hàm CFullDisk là **vcall vft slot [1]**
 *   qua holder — `(*vft[1])(obj, 3, FUN_140482120(fmt,...))` (type 3 =
 *   qCritical) — KHÔNG phải literal QMessageLogger trực tiếp → giữ nguyên
 *   pattern vcall + ext comment (STYLE_GUIDE §5).
 * Namespace: INFERRED filesystem_library — vftable symbol evidence chỉ có cho
 *   các class decryptor/PEI/tsk (exe.c:732557/732648/732751/733830...);
 *   CFullDisk không có vftable symbol riêng → theo cluster module 07.
 * Bằng chứng layout: ../include/android_unlocking_structs.h §2/§7 +
 *   common_ghidra_types.h (MsvcStdString: +0x00 data/inline_buf[16],
 *   +0x10 size, +0x18 capacity; SSO ≤ 0xF).
 */

#include "../include/android_unlocking_structs.h"

#include <stdint.h>
#include <stddef.h>
#include <string.h>

/* ---- struct kết quả ext (dùng trong khai báo ext FUN dưới) ----
 * Layout giải từ exe.c: FUN_1404858f0 @753866 / FUN_140486a40 @754658 /
 * FUN_140486e10 — cả 3 ghi ra cùng shape {status, A, B}; status = 1 khi
 * success (builder FUN_140486970 @754610). A @+0x08 (data 16B @+0x08,
 * size @+0x18, cap @+0x20); B @+0x28 (data 16B @+0x28, size @+0x38,
 * cap @+0x40) — đối chiếu local_88/local_b8 trong thân hàm carved. */
struct KeyDeriveResult {
    uint8_t       status;     /* +0x00: 1 = success */
    uint8_t       pad0[7];
    MsvcStdString  value;     /* +0x08: A — derived key / master key */
    MsvcStdString  err;       /* +0x28: B — err message */
};

/* ---- ext khai báo (hàm ngoài tập carved — MSVC CRT / STL) ---- */

/* ext: MSVC CRT — operator new/delete + size guards (idiom MSVC x64) */
void *FUN_140e361a4(size_t size);               /* ext: operator new */
void  thunk_FUN_140e3676c(void *block);         /* ext: operator delete */
void  FUN_1400e7ad0(void);                     /* ext: _invalid_parameter
                                                * guard (noreturn) */
void  FUN_1400eab20(void);                     /* ext: _Xlength_error guard
                                                * (noreturn) */
void  _invalid_parameter_noinfo_noreturn(void);/* ext: MSVC noreturn assert */

/* ext: string machinery — FUN_140481480: zero 4 word đầu rồi assign string
 * từ buffer (MSVC std::string::assign(const char*, n) COMDAT). */
undefined8 *FUN_140481480(undefined8 *dst, const void *src, size_t n);

/* ext: FUN_1400ff800 @89448 — MsvcStdString::assign từ buffer (twin 1:1 của
 * fillMsvcStringChar @0x140455130 nhưng src là buffer): SSO (< 0x10) hoặc
 * heap cap = len|0xF (floor 0x16) + big-path (raw+0x27)&~0x1F. */
void FUN_1400ff800(undefined8 *dst, const void *src, size_t n);

/* ext: FUN_14030e920 @463776 — MsvcStdString move-assign: free buffer dst
 * (guard 0x1f) → copy 4 word src → reset src {size=0, cap=0xF, byte0=0}. */
longlong *FUN_14030e920(longlong *dst, longlong *src);

/* ext: FUN_140313790 @467906 — guard noreturn ("Subroutine does not
 * return"; điều kiện: derivedKey.size < 0x10 tại src:190-193). */
void FUN_140313790(void);

/* ext: FUN_1403eb050 @637145 — free + reset MsvcStdString tại +0x18 của
 * record base (cap @+0x30, size @+0x28, data @+0x18): cap > 0xF → delete
 * block (big-path raw = data[-1] + guard 0x1f) → reset {size 0, cap 0xF,
 * byte0 data 0}. Caller 456590 src:1266 (&local_a10 = spec+8 → string
 * salt = arg+0x18 = spec+0x20). */
void FUN_1403eb050(void *param_1);

/* ext: FUN_14047f420 @749781 — tree insert: (holder, tag, mode); tag
 * 0x10000002 (nhánh param_2 & 0xf0000000 — exe.c:749793). */
void FUN_14047f420(longlong *holder, uint32_t tag, uint32_t mode);

/* ext: FUN_1403e9060 @635377 — tree dispose walker: đệ quy node[2], dừng
 * khi byte +0x19 != 0 (leaf); helper detach FUN_1403ea910 / FUN_14047da50
 * roles INFERRED (exe.c:635383-635385). */
void FUN_1403e9060(void *root, void *holder, longlong *node);

/* ext: FUN_14044baf0 @710221 — destr KeyDeriveResult: free B (data @+0x28,
 * cap @+0x40) trước rồi A (data @+0x08, cap @+0x20) — cùng idiom free
 * MsvcStringField với helper dưới. */
void FUN_14044baf0(void *result);

/* ext: FUN_140482120 @751755 — build message vào fmtBuf (scratch stack):
 * (fmtBuf, fmt, arg1, arg2) → msg ptr; arg được consume theo %s trong fmt
 * (fmt không có %s → arg bỏ qua, vẫn truyền như Ghidra). */
longlong *FUN_140482120(longlong *fmtBuf, const char *fmt,
                        const void *arg1, const void *arg2);

/* ext: FUN_1404858f0 @753866 — RSA-unwrap master key: (out KeyDeriveResult,
 * mode=1, intermediate, salt, keyBlob) → {status, A key, B err}. */
void FUN_1404858f0(KeyDeriveResult *out, int mode, undefined8 *intermediate,
                  undefined8 *salt, char *keyBlob);

/* ext: FUN_140486970 @754610 — success builder: status=1, A = move(param_2),
 * B = empty (giải thích "status 1 = success" trong layout KeyDeriveResult). */
undefined8 *FUN_140486970(undefined8 *out, longlong *src);

/* ext: FUN_140486a40 @754658 — PKCS5_PBKDF2_HMAC_SHA1 wrapper: (out,
 * password, salt, iter, keyLen) → {status, A key, B err}. */
void FUN_140486a40(KeyDeriveResult *out, undefined8 *password,
                  undefined8 *salt, uint32_t iter, uint32_t keyLen);

/* ext: FUN_140486e10 — scrypt KDF qua EVP_PKEY: EVP_PKEY_CTX_new_id(0x3cd)
 * + EVP_PKEY_derive_init + ctrl(0x1008: set1_pbe_pass = password) +
 * ctrl(0x1009: set1_scrypt_salt) + ctrl_uint64(0x100a: N) +
 * ctrl_uint64(0x100b: r) + (p, derive; keyLen = param_7).
 * INFERRED: tên ctrl theo chuỗi error "EVP_PKEY_CTX_set*scrypt*" trong thân;
 * NID 0x3cd (973) — UNKNOWN (không resolve được tên NID trong exe.c). */
void FUN_140486e10(KeyDeriveResult *out, undefined8 *password,
                  undefined8 *salt, uint64_t n, uint32_t r, uint32_t p,
                  uint64_t keyLen);

/* ext: strnlen — provided by <string.h> */

/* ext: MSVC STL throw helpers (noreturn) — dùng bởi vector<unique_ptr>::_Xlength
 * (FUN_140457180 / FUN_1404571a0) và string_view::_Xran (FUN_1404571c0). */
namespace std {
void _Xlength_error(const char *msg);
void _Xout_of_range(const char *msg);
} // namespace std

/* ==========================================================================
 * MSVC STL COMDAT helpers — global namespace.
 * INFERRED: không có bằng chứng class-qualify (không vftable symbol, không
 *   logger literal); thân hàm là machinery MSVC std::string / shared_ptr
 *   được linker fold vào dải VA 0x140455130..0x1404552ff của unit này.
 *   Tên mô tả camelCase + ghi FUN id gốc (STYLE_GUIDE §2).
 *   - FUN_140455130 / FUN_140455240: không có caller trong exe.c → ứng viên
 *     comdat fold (giữ lại theo quyết định ledger).
 *   - FUN_1404552a0: caller exe.c:640524/641913 (cluster unit-02 — holder
 *     {obj, ctrl} shared_ptr được dựng trước khi gọi FUN_1404552d0/456590).
 * ========================================================================== */

/* [VA: 0x140455130 | MOBILeditForensic.exe.c:717484 | FUN_140455130]
 * Reconstructed: fillMsvcStringChar
 *                (INFERRED descriptive name — fill MsvcStdString bằng ký tự
 *                 ch, kiểu std::string::assign(size_type, char); không alias)
 * Original unit: CFullDisk.cpp (INFERRED — §4.2 dải VA; không caller trong
 *                exe.c → comdat fold candidate)
 * Evidence:      common_ghidra_types.h MsvcStdString layout (+0x00 data/
 *                inline_buf, +0x10 size, +0x18 capacity; SSO ≤ 0xF →
 *                capacity = 0xF khi inline).
 * Ghidra 12-70: guard len > 0x7FFFFFFFFFFFFFFF (FUN_1400e7ad0) → SSO path
 *                (memset inline + NUL, cap = 0xF) → heap path cap = len|0xF
 *                (floor 0x16); alloc(cap+1) khi cap+1 < 0x1000, ngược lại
 *                big-path alloc(cap+0x28) + căn chỉnh (raw+0x27)&~0x1F với
 *                raw header tại data-8; nhánh overflow dùng immediate
 *                0x8000000000000027 (mirror precedent
 *                AndroidBackupCracker.cpp:561-566).
 */
void fillMsvcStringChar(MsvcStdString *str, char ch, size_t len)
{
    /* Ghidra 21-24: size guard — 0x7fffffffffffffff < len → FUN_1400e7ad0()
     * (ext: _invalid_parameter guard; "Subroutine does not return"). */
    if (0x7FFFFFFFFFFFFFFFULL < len)
        FUN_1400e7ad0();

    if (len < 0x10) {
        /* Ghidra 25-31: SSO path — buffer inline tại +0x00; ghi size/cap
         * trước rồi memset len byte ch + NUL terminator. */
        str->size = len;                      /* Ghidra: param_1[2] (+0x10) */
        str->capacity = 0xF;                  /* Ghidra: param_1[3] (+0x18) */
        memset(str->u.inline_buf, (int)ch, len);
        str->u.inline_buf[len] = '\0';
        return;
    }

    /* Ghidra 32: heap path — cap = len | 0xF (floor 0x16 tại 34-36). */
    uint64_t cap = len | 0xF;
    uint64_t allocSize;
    char *dst;

    if (cap >= 0x8000000000000000ULL) {
        /* Ghidra 52-55: nhánh overflow — puVar3 = immediate
         * 0x8000000000000027 (Ghidra render &DAT_8000000000000027); cap =
         * 2^63-1; rơi vào big-path alloc. */
        allocSize = 0x8000000000000027ULL;
        cap = 0x7FFFFFFFFFFFFFFFULL;
        goto bigAllocPath;
    }
    if (cap < 0x16)
        cap = 0x16;                        /* Ghidra 34-36 */
    allocSize = cap + 1;                   /* Ghidra 37: puVar1 */
    if (allocSize == 0) {                  /* Ghidra 38-41 — dead: cap ≥ 0x16
                                             ⇒ cap+1 ≠ 0 */
        dst = nullptr;
        goto storeBuilt;
    }
    if (allocSize < 0x1000) {
        /* Ghidra 42-44: small heap path — alloc(cap+1), không căn chỉnh. */
        dst = static_cast<char *>(
            FUN_140e361a4(static_cast<size_t>(allocSize)));
        goto storeBuilt;
    }
    {
        /* Ghidra 46-50: big path — alloc(cap+0x28), overflow guard
         * FUN_1400eab20 (ext: _Xlength_error, noreturn; điều kiện
         * cap+0x28 <= cap+1 luôn false → dead). */
        const uint64_t bigSize = cap + 0x28;   /* Ghidra: puVar3 */
        if (bigSize <= allocSize)              /* Ghidra 47 */
            FUN_1400eab20();
        allocSize = bigSize;
    }
bigAllocPath:
    /* Ghidra 56-62: alloc + căn chỉnh 0x20: data = (raw+0x27)&~0x1F; raw
     * header tại data-8; alloc == 0 → _invalid_parameter_noinfo_noreturn. */
    {
        char *raw = static_cast<char *>(
            FUN_140e361a4(static_cast<size_t>(allocSize)));
        if (raw == nullptr)
            _invalid_parameter_noinfo_noreturn();   /* Ghidra 57-60 */
        dst = reinterpret_cast<char *>(
            (reinterpret_cast<uintptr_t>(raw) + 0x27) &
            ~static_cast<uintptr_t>(0x1F));
        *reinterpret_cast<void **>(dst - 8) = raw;
    }
storeBuilt:
    /* Ghidra 63-69: ghi data/size/capacity + memset len byte ch + NUL. */
    str->u.heap_ptr = dst;
    str->size = len;
    str->capacity = cap;
    memset(dst, (int)ch, len);
    dst[len] = '\0';
}

/* [VA: 0x140455240 | MOBILeditForensic.exe.c:717546 | FUN_140455240]
 * Reconstructed: assignStringFieldClamped
 *                (INFERRED descriptive name — clamp độ dài đọc theo
 *                 0x930 - offset rồi assign string từ buffer; không alias)
 * Original unit: CFullDisk.cpp (INFERRED — §4.2 dải VA; không caller trong
 *                exe.c → comdat fold candidate)
 * Evidence:      FUN_140481480 (ext — zero 4 word + string assign từ buffer).
 * Ghidra 76-81:  if (0x930U - offset < len) len = 0x930 - offset;
 *                FUN_140481480(dst, buf, len); return dst.
 * UNKNOWN: hằng 0x930 (2352) — Ghidra không đủ ngữ cảnh (kích thước record
 *          cố định của miền caller; không có call-site trong exe.c).
 */
undefined8 *assignStringFieldClamped(undefined8 *dst, const void *buf,
                                     ulonglong len, longlong offset)
{
    /* Ghidra 76-78: unsigned arithmetic — (0x930 - offset) mod 2^64; offset >
     * 0x930 → wrap lại thành giá trị lớn (giữ nguyên semantics Ghidra). */
    const ulonglong remaining = 0x930ULL - static_cast<ulonglong>(offset);
    if (remaining < len)
        len = remaining;
    FUN_140481480(dst, buf, static_cast<size_t>(len));
    return dst;                              /* Ghidra 80 */
}

/* [VA: 0x1404552a0 | MOBILeditForensic.exe.c:717558 | FUN_1404552a0]
 * Reconstructed: moveSharedPair
 *                (INFERRED descriptive name — move cặp shared_ptr {obj,
 *                 ctrl}: zero dst → copy 2 word → zero src; không alias)
 * Original unit: CFullDisk.cpp (INFERRED — §4.2 dải VA)
 * Evidence:      caller exe.c:640524/641913 — pattern FUN_1404552a0(&dst,&src)
 *                ngay trước khi gọi FUN_140418100/FUN_140456590 → holder
 *                {obj, ctrl} shared_ptr (mirror idiom copy span pair
 *                FUN_1400e1e10, AndroidBackupCracker.cpp:519-523).
 * Ghidra 87-93: zero dst (87-88) → copy 2 word (89-90) → zero src (91-92);
 *               return dst (93).
 */
undefined8 *moveSharedPair(undefined8 *dst, undefined8 *src)
{
    dst[0] = 0;                      /* Ghidra 87 — zero dst trước khi copy
                                       (redundant; giữ trung thành) */
    dst[1] = 0;                      /* Ghidra 88 */
    dst[0] = src[0];                 /* Ghidra 89: copy obj */
    dst[1] = src[1];                 /* Ghidra 90: copy ctrl */
    src[0] = 0;                      /* Ghidra 91: zero nguồn */
    src[1] = 0;                      /* Ghidra 92 */
    return dst;                      /* Ghidra 93 */
}

/* ==========================================================================
 * Reconstruction helpers (anonymous namespace) — idiom lặp lại trong dải
 * 0x1404552d0..0x1404559d0; mirror precedent AndroidDecrypt.cpp:3584-3632
 * (free idiom) + AndroidBackupCracker.cpp (~0xFF reset idiom).
 * ========================================================================== */
namespace {

/* ext: resolve MsvcStdString data ptr — Ghidra idiom lặp (SSO-aware:
 * data = (cap > 0xF) ? heap_ptr : inline_buf; src/07 160-163/176-181/
 * 198-201/208-211 + 4557b0 380-383, 4558b0 436-439, 4559d0 543-550).
 * Mirror AndroidBackupCracker.cpp:131-134. */
const char *msvcStringData(const MsvcStdString *str)
{
    return (str->capacity > 0xF) ? str->u.heap_ptr : str->u.inline_buf;
}

/* Ghidra idiom "free MsvcString heap block" (lặp tại src/07 219-228, 238-247,
 * 248-257, 262-271; mirror AndroidDecrypt.cpp:3589-3596):
 *   cap > 0xF  → heap block:
 *     cap+1 > 0xFFF → big path: raw = *(data-8) (header lưu raw pointer —
 *                     xem fillMsvcStringChar Ghidra 61-62); alignment guard
 *                     0x1f → _invalid_parameter_noinfo_noreturn; delete(raw).
 *     ngược lại     → small path: delete(data) trực tiếp (Ghidra: data =
 *                     pppppppuVar4 tại 592/639 rồi delete tại 685).
 *   cap ≤ 0xF → SSO: không free. */
void freeMsvcStringField(void *data, uint64_t capacity)
{
    if (capacity > 0xF) {
        if (0xFFF < capacity + 1) {
            void *raw = *reinterpret_cast<void **>(
                reinterpret_cast<char *>(data) - 8);
            if (0x1F < static_cast<ulonglong>(
                    reinterpret_cast<longlong>(data) +
                    (-8 - reinterpret_cast<longlong>(raw))))
                /* WARNING: Subroutine does not return */
                _invalid_parameter_noinfo_noreturn();
            thunk_FUN_140e3676c(raw);
        } else {
            thunk_FUN_140e3676c(data);
        }
    }
}

/* Ghidra idiom "reset string về empty": size = 0, cap = 0xF, data &= ~0xFF
 * (src/07 229-231/258-260/634/665/673; mirror AndroidBackupCracker.cpp:628-631
 * + AndroidDecrypt.cpp:3597-3599 — INFERRED: xoá low byte data pointer sau
 * khi free; con trỏ heap 0x20-aligned nên low byte đã = 0). */
void resetMsvcStringField(char **data, uint64_t *size, uint64_t *capacity)
{
    *size = 0;
    *capacity = 0xF;
    *data = reinterpret_cast<char *>(
        reinterpret_cast<ulonglong>(*data) & 0xFFFFFFFFFFFFFF00ULL);
}

/* Ghidra idiom "init MsvcString = empty SSO": {word0 0, word1 0, size 0,
 * capacity 0xF} — lặp tại src/07 1101-1116 (456590 spec init); mirror
 * idiom str2 cpp 930-934 (ptr 0 + memset word1 + size 0 + cap 0xF). */
void initEmptyMsvcString(MsvcStdString *str)
{
    str->u.heap_ptr = nullptr;
    memset(&str->u.inline_buf[8], 0, 8);      /* word 1 = 0 */
    str->size = 0;
    str->capacity = 0xF;
}

/* Logger vcall — pattern RIÊNG của unit này (KHÔNG fold QMessageLogger,
 * xem header): obj = *holder (Ghidra: plVar1 = *param_1); vft = *obj;
 * slot = vft[1] (+0x08); call slot(obj, msgType, msg) — "this" = obj.
 * EVIDENCE obj: caller exe.c:640522 local_198 = *(param_1 + 0x28) +
 * FUN_1404552a0 (moveSharedPair) → V = word ptr của shared_ptr field
 * +0x28/+0x30; vft[1] = log method; msgType 3 = qCritical. */
void logCriticalViaVft(undefined8 *logVftHolder, longlong *fmtBuf,
                      const char *fmt, const void *arg1, const void *arg2)
{
    undefined8 **obj = reinterpret_cast<undefined8 **>(
        *reinterpret_cast<ulonglong *>(logVftHolder));   /* Ghidra: plVar1 */
    undefined8 **vft = reinterpret_cast<undefined8 **>(*obj);
    void (*slot1)(undefined8 **, int, longlong *) =
        reinterpret_cast<void (*)(undefined8 **, int, longlong *)>(vft[1]);
    slot1(obj, 3, FUN_140482120(fmtBuf, fmt, arg1, arg2));
}
inline void logCriticalViaVft(undefined8 *logVftHolder, longlong *fmtBuf,
                              const char *fmt, const void *arg1, ulonglong arg2)
{
    logCriticalViaVft(logVftHolder, fmtBuf, fmt, arg1, reinterpret_cast<const void *>(arg2));
}

/* Logger vcall — variant TRẢ VỀ (Ghidra: uVar3 = (*pcVar1)(plVar1, 3, msg);
 * mask & ~0xFF thực hiện tại call-site — src/07 719-720 (455f60) +
 * 765-766 (4560a0)). Cùng shape logCriticalViaVft: obj = *holder;
 * vft = *obj; slot = vft[1]; msgType 3 = qCritical. */
ulonglong logCriticalViaVftRet(undefined8 *logVftHolder, longlong *fmtBuf,
                              const char *fmt, const void *arg1,
                              const void *arg2)
{
    undefined8 **obj = reinterpret_cast<undefined8 **>(
        *reinterpret_cast<ulonglong *>(logVftHolder));   /* Ghidra: plVar1 */
    undefined8 **vft = reinterpret_cast<undefined8 **>(*obj);
    ulonglong (*slot1)(undefined8 **, int, longlong *) =
        reinterpret_cast<ulonglong (*)(undefined8 **, int, longlong *)>(vft[1]);
    return slot1(obj, 3, FUN_140482120(fmtBuf, fmt, arg1, arg2));
}
inline ulonglong logCriticalViaVftRet(undefined8 *logVftHolder, longlong *fmtBuf,
                                      const char *fmt, const void *arg1,
                                      ulonglong arg2)
{
    return logCriticalViaVftRet(logVftHolder, fmtBuf, fmt, arg1, reinterpret_cast<const void *>(arg2));
}

/* Logger vcall — msgType 2 (qWarning): cùng shape logCriticalViaVft
 * (Ghidra src:865 — 456150 "Footer params too high for scrypt"; return
 * discard tại call-site → void). */
void logWarningViaVft(undefined8 *logVftHolder, longlong *fmtBuf,
                     const char *fmt, const void *arg1, const void *arg2)
{
    undefined8 **obj = reinterpret_cast<undefined8 **>(
        *reinterpret_cast<ulonglong *>(logVftHolder));   /* Ghidra: plVar1 */
    undefined8 **vft = reinterpret_cast<undefined8 **>(*obj);
    void (*slot1)(undefined8 **, int, longlong *) =
        reinterpret_cast<void (*)(undefined8 **, int, longlong *)>(vft[1]);
    slot1(obj, 2, FUN_140482120(fmtBuf, fmt, arg1, arg2));
}
inline void logWarningViaVft(undefined8 *logVftHolder, longlong *fmtBuf,
                             const char *fmt, const void *arg1, ulonglong arg2)
{
    logWarningViaVft(logVftHolder, fmtBuf, fmt, arg1, reinterpret_cast<const void *>(arg2));
}

} // namespace

/* Namespace INFERRED filesystem_library — vftable symbols exe.c:732557/
 * 732648/732751/733830 chứng kiến namespace cho 4 class decryptor/PEI/tsk;
 * CFullDisk không có vftable symbol riêng → theo cluster module 07
 * (quyết định ledger). COMDAT helpers (3 hàm trên) giữ global namespace. */
namespace filesystem_library {

/* ---- forward declarations (thứ tự VA; 4552d0 gọi trước khi def) ---- */
undefined8 *deriveKdfKeyByType(undefined8 *logVftHolder, MsvcStdString *outKey,
                              undefined8 *password, int *spec);   /* FUN_140455640 */
undefined8 *derivePbkdf2KeyFromSpec(undefined8 *logVftHolder,
                                   MsvcStdString *outKey,
                                   undefined8 *password, longlong specBase);
                                                                   /* FUN_1404557b0 */
undefined8 *deriveScryptKey(undefined8 *logVftHolder,
                            MsvcStdString *outKey, undefined8 *password,
                            longlong specBase);                     /* FUN_1404558b0 */
undefined8 *deriveKeyFdeScryptKeymaster(
    undefined8 *logVftHolder, MsvcStdString *outKey, undefined8 *password,
    longlong specBase);                                             /* FUN_1404559d0 */

/* ---- struct spec KDF/FDE — layout từ các call-site trong dải ----
 * EVIDENCE: 455640 (*spec = kdfType; salt = spec+0x20), 4558b0 (N = *(u64*)
 * (spec+8), r = *(u32*)(spec+0x10), p = *(u32*)(spec+0x18), salt = spec+0x20),
 * 4552d0 (storedScryptedKey @+0x60, keyBlob @+0x80), 4559d0 (vft[5] nhận
 * spec+0x40), 456150 (qword store N/R/P tại +0x08/+0x10/+0x18 — src:869-871;
 * move-assign salt +0x20, kmBlob +0x40, storedKey +0x60, keyBlob +0x80 —
 * src:843/877/889/905; callers exe.c:640566 + 641948). Caller:
 * exe.c:640566-640651 (AndroidDecrypt.cpp unit — "default_password" + FDE
 * spec). */
struct FdeKdfSpec {
    int32_t       kdfType;           /* +0x00: 1 = pbkdf2, 2 = scrypt,
                                     *         5 = scrypt+keymaster RSA */
    uint32_t      pad0[1];
    uint64_t      scryptN;           /* +0x08 */
    uint64_t      scryptR;           /* +0x10 — EVIDENCE 456150 (src:870:
                                      * qword store *(longlong*)(param_3+4))
                                      * + 4558b0 đọc low u32 tại +0x10. */
    uint64_t      scryptP;           /* +0x18 — EVIDENCE 456150 (src:871) +
                                      * 4558b0 (p = *(u32*)(spec+0x18)). */
    MsvcStdString salt;              /* +0x20 */
    MsvcStdString keymasterBlob;    /* +0x40 — EVIDENCE 456150 (src:876-877:
                                     * move-assign ← km blob footer +0xE8,
                                     * len @+0x8E8 clamp 0x848) + caller
                                     * exe.c:641998-642023 (SSO-aware data
                                     * ptr của string này) + 4559d0 (arg3
                                     * vft[5] = &spec->keymasterBlob,
                                     * src:578). Trước: uint8[0x20] INFERRED
                                     * — sửa theo evidence 456150. */
    MsvcStdString storedScryptedKey; /* +0x60: scrypted_intermediate_key
                                     * đã lưu (verify tại src:175-184) */
    MsvcStdString keyBlob;           /* +0x80: RSA-encrypted master key
                                     * (param_5 của FUN_1404858f0) */
};

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CFullDisk::deriveScryptKeymasterKey (VA: 0x1404552d0)
 * Original Unit : Android FDE module
 * Source Line   : MOBILeditForensic.exe.c:717572
 * REA Evidence  : ev_fb5040ec3a0435d33774db09aedab8ec1899bb3803fb091498e31d2c700d126f
 * Role          : Derives FDE intermediate key via scrypt + TEE RSA-2048 signing, verifies scrypted_intermediate_key & unwraps master key
 * Reconstructed: deriveScryptKeymasterKey — KDF(spec) → intermediate = 16
 *                byte đầu derivedKey → scrypt(intermediate) → verify vs
 *                storedScryptedKey (size + memcmp) → salt2 = bytes 16..32 →
 *                FUN_1404858f0 RSA-unwrap(intermediate, salt2, keyBlob) →
 *                move A → *outMasterKey. Ret 0 = success, 2 = scrypted
 *                mismatch, 4 = fail (KDF/scrypt/unwrap). Logger = vcall vft
 *                slot [1] type 3 (qCritical) — xem logCriticalViaVft.
 *                INFERRED: tên chữ ký từ REA banner + structs.h §7 alias
 *                CFullDisk_deriveScryptKeymasterKey = FUN_1404552d0.
 * Evidence:      structs.h §2 (crypt_mnt_ftr 0xD0B5B1C4) + §7 alias;
 *                callers exe.c:640595/640628/640651 (param_2 = password
 *                string — "default_password" tại 640594; param_4 = out
 *                master key &local_188); layout FdeKdfSpec từ call-sites.
 * ======================================================================== */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 deriveScryptKeymasterKey(undefined8 *logVftHolder,
                                   undefined8 *password, int *specRaw,
                                   longlong *outMasterKey)
{
    /* Ghidra 142: piVar7 = param_3 (re-assign tại 165 — giữ nguyên). */
    int *piVar7 = specRaw;
    FdeKdfSpec *spec = reinterpret_cast<FdeKdfSpec *>(specRaw);
    longlong local_a8[4];                     /* Ghidra: fmt scratch 215:160 */
    MsvcStdString derivedKey;                /* Ghidra: local_140/130/128 */
    MsvcStdString intermediate;              /* Ghidra: local_120/uStack_118/
                                              * local_110/uStack_108 */
    MsvcStdString scryptedKey;               /* Ghidra: local_e0/d0/c8 */
    MsvcStdString salt2;                      /* Ghidra: local_100/f8/f0/e8 */
    KeyDeriveResult unwrapResult;            /* Ghidra: local_b8..local_68 */
    longlong local_160[4];                   /* Ghidra: fmt scratch 170/212 */
    size_t sVar9;
    undefined8 ret = 0;                       /* Ghidra 141: uVar8 = 0 */

    /* Ghidra 143: derivedKey = deriveKdfKeyByType(logOwner, password, spec). */
    deriveKdfKeyByType(logVftHolder, &derivedKey, password,
                       reinterpret_cast<int *>(spec));

    /* Ghidra 144-151: derivedKey.size == 0 → "Failed computing intermediate
     * key" (fmtBuf = local_e0 — scratch ghi đè slot scryptedKey, chưa dùng)
     * → ret 4 → cleanup derivedKey. */
    if (derivedKey.size == 0) {
        logCriticalViaVft(logVftHolder,
                          reinterpret_cast<longlong *>(&scryptedKey),
                          "Failed computing intermediate key",
                          password,
                          reinterpret_cast<undefined8 *>(piVar7));
        ret = 4;
        freeMsvcStringField(derivedKey.u.heap_ptr, derivedKey.capacity);
        return ret;
    }

    /* Ghidra 152-164: intermediate = derivedKey[0 .. min(size, 0x10))
     * (zero-init 4 word tại 152-155; FUN_1400ff800 = MsvcString assign từ
     * buffer — ext @89448). */
    intermediate.u.heap_ptr = nullptr;
    memset(&intermediate.u.inline_buf[8], 0, 8);
                                            /* Ghidra 153 — word 1 = 0 */
    intermediate.size = 0;                    /* Ghidra 154 */
    intermediate.capacity = 0;                /* Ghidra 155 */
    sVar9 = 0x10;
    if (derivedKey.size < 0x10)
        sVar9 = derivedKey.size;             /* Ghidra 157-158 */
    FUN_1400ff800(reinterpret_cast<ulonglong *>(&intermediate),
                 msvcStringData(&derivedKey), sVar9);

    /* Ghidra 165-166: piVar7 = param_3; scryptedKey =
     * deriveScryptKey(logOwner, intermediate, spec). */
    piVar7 = specRaw;
    deriveScryptKey(logVftHolder, &scryptedKey,
                    reinterpret_cast<undefined8 *>(&intermediate),
                    reinterpret_cast<longlong>(spec));

    /* Ghidra 167-173: scryptedKey.size == 0 → "Failed computing scrypted
     * intermediate key" (arg1 = 0) → ret 4 (cleanup tại LAB_140455539). */
    if (scryptedKey.size == 0) {
        logCriticalViaVft(logVftHolder, local_160,
                          "Failed computing scrypted intermediate key",
                          nullptr,
                          reinterpret_cast<undefined8 *>(piVar7));
        ret = 4;
    } else {
        /* Ghidra 175-178: stored = spec->storedScryptedKey (SSO-aware). */
        const char *stored = msvcStringData(&spec->storedScryptedKey);
        /* Ghidra 179-182: computed = scryptedKey (SSO-aware). */
        const char *computed = msvcStringData(&scryptedKey);
        /* Ghidra 183-184: size equal + memcmp == 0 → RSA unwrap path. */
        if (scryptedKey.size == spec->storedScryptedKey.size &&
            memcmp(computed, stored, scryptedKey.size) == 0) {
            /* Ghidra 186-202: salt2 = derivedKey[16 .. min(size-16, 0x10));
             * guard FUN_140313790 noreturn khi derivedKey.size < 0x10. */
            salt2.u.heap_ptr = nullptr;       /* Ghidra 186 */
            memset(&salt2.u.inline_buf[8], 0, 8); /* Ghidra 187 — word 1 = 0 */
            salt2.size = 0;                   /* Ghidra 188 */
            salt2.capacity = 0;               /* Ghidra 189 */
            if (derivedKey.size < 0x10)
                /* WARNING: Subroutine does not return */
                FUN_140313790();              /* Ghidra 190-193 */
            sVar9 = 0x10;
            if (derivedKey.size - 0x10 < 0x10)
                sVar9 = derivedKey.size - 0x10;   /* Ghidra 195-196 */
            FUN_1400ff800(reinterpret_cast<ulonglong *>(&salt2),
                         msvcStringData(&derivedKey) + 16,   /* Ghidra 198-202:
                                              * +2 pointer = +16 byte */
                         sVar9);
            /* Ghidra 204: unwrapResult = RSA-unwrap(intermediate, salt2,
             * keyBlob @spec+0x80). */
            FUN_1404858f0(&unwrapResult, 1,
                          reinterpret_cast<undefined8 *>(&intermediate),
                          reinterpret_cast<undefined8 *>(&salt2),
                          reinterpret_cast<char *>(spec));
            if (unwrapResult.status == 0) {
                /* Ghidra 205-214: "Failed decrypting master key" (arg1 =
                 * B.err data SSO-aware, arg2 = &salt2). */
                logCriticalViaVft(logVftHolder, local_160,
                                 "Failed decrypting master key",
                                 msvcStringData(&unwrapResult.err),
                                 reinterpret_cast<undefined8 *>(&salt2));
            } else {
                /* Ghidra 216: move A (master key) → *outMasterKey. */
                FUN_14030e920(reinterpret_cast<longlong *>(outMasterKey),
                             reinterpret_cast<longlong *>(&unwrapResult.value));
            }
            /* Ghidra 218: free B rồi A của unwrapResult. */
            FUN_14044baf0(&unwrapResult);
            /* Ghidra 219-231: free salt2 + reset. */
            freeMsvcStringField(salt2.u.heap_ptr, salt2.capacity);
            resetMsvcStringField(&salt2.u.heap_ptr, &salt2.size,
                                &salt2.capacity);
            /* Ghidra 232: goto LAB_140455539 → success path: ret vẫn 0. */
            goto cleanupScryptedKey;
        }
        /* Ghidra 235: mismatch (size khác hoặc memcmp != 0) → ret 2;
         * NOTE: nhánh này bỏ qua free scryptedKey (không có tại src). */
        ret = 2;
    }

    /* ---- LAB_140455539 (Ghidra 237-247): free scryptedKey ----
     * Ghidra: MỌI path rơi vào đây — success (goto 232), scrypt-fail
     * (uVar8 = 4 tại 172), mismatch (uVar8 = 2 tại 235 fall-through) →
     * free vô điều kiện (idiom cap > 0xF; không path nào skip free). */
cleanupScryptedKey:
    freeMsvcStringField(scryptedKey.u.heap_ptr, scryptedKey.capacity);

    /* ---- Ghidra 248-260: free intermediate + reset ---- */
    freeMsvcStringField(intermediate.u.heap_ptr, intermediate.capacity);
    resetMsvcStringField(&intermediate.u.heap_ptr, &intermediate.size,
                        &intermediate.capacity);

    /* ---- LAB_1404555cc (Ghidra 261-271): free derivedKey ---- */
    freeMsvcStringField(derivedKey.u.heap_ptr, derivedKey.capacity);
    return ret;
}

/* [VA: 0x140455640 | MOBILeditForensic.exe.c:717746 | FUN_140455640]
 * Reconstructed: deriveKdfKeyByType
 *                (INFERRED descriptive name — dispatcher KDF theo
 *                 spec->kdfType: 1 = pbkdf2, 2 = scrypt, 5 = scrypt+keymaster;
 *                 không alias trong structs.h §7)
 * Original unit: CFullDisk.cpp (INFERRED — §4.2 dải VA; caller duy nhất =
 *                FUN_1404552d0 tại exe.c:717645)
 * Evidence:      486a40 = PKCS5_PBKDF2_HMAC_SHA1 (iter 2000, keyLen 0x20 —
 *                src:302-303); 4558b0/4559d0 = các KDF khác (src:330-335);
 *                logger vcall type 3 "Unknown KDF type" (src:337-345).
 * Ghidra 300:    iVar1 = *param_4 (kdfType). Ghidra 313-317/341-345: out =
 *                empty {0,0,0,0xF} + byte0 = 0. Ghidra 320-326: move A →
 *                *out (4 word) + reset A {size 0, cap 0xF, byte0 0}.
 */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 *deriveKdfKeyByType(undefined8 *logVftHolder, MsvcStdString *outKey,
                              undefined8 *password, int *spec)
{
    longlong local_a8[4];                     /* Ghidra: fmt scratch */
    /* Ghidra 300: iVar1 = *param_4 — kdfType. */
    const int kdfType = *spec;

    if (kdfType == 1) {
        /* Ghidra 301-303: pbkdf2(password, salt @spec+0x20, iter 2000,
         * keyLen 0x20) — FUN_140486a40 = PKCS5_PBKDF2_HMAC_SHA1. */
        KeyDeriveResult result;               /* Ghidra: local_88 */
        FUN_140486a40(&result, password,
                      reinterpret_cast<undefined8 *>(spec + 8), 2000, 0x20);
        if (result.status == 0) {
            /* Ghidra 304-317: "Failed computing pbkdf2: %s" (arg1 = B.err
             * SSO-aware, arg2 = 2000) → out = empty. */
            logCriticalViaVft(logVftHolder, local_a8,
                             "Failed computing pbkdf2: %s",
                             msvcStringData(&result.err),
                             reinterpret_cast<undefined8 *>(
                                 static_cast<ulonglong>(2000)));
            outKey->u.heap_ptr = nullptr;      /* Ghidra 313 */
            memset(&outKey->u.inline_buf[8], 0, 8); /* Ghidra 314 — word 1 = 0 */
            outKey->size = 0;                  /* Ghidra 315 */
            outKey->capacity = 0xF;            /* Ghidra 316 */
            outKey->u.inline_buf[0] = '\0';    /* Ghidra 317 — redundant */
        } else {
            /* Ghidra 320-323: move A → *outKey (4 word: data lo/hi + size +
             * cap — CONCAT71 render = 2 word data). */
            memcpy(&outKey->u, &result.value.u, sizeof(outKey->u));
            outKey->size = result.value.size;
            outKey->capacity = result.value.capacity;
            /* Ghidra 324-326: reset nguồn A. */
            result.value.size = 0;
            result.value.capacity = 0xF;
            result.value.u.inline_buf[0] = '\0';
        }
        /* Ghidra 328: free B rồi A. */
        FUN_14044baf0(&result);
    } else if (kdfType == 2) {
        /* Ghidra 330-332: scrypt KDF. */
        deriveScryptKey(logVftHolder, outKey, password,
                       reinterpret_cast<longlong>(spec));
    } else if (kdfType == 5) {
        /* Ghidra 333-335: scrypt + Keymaster RSA KDF. */
        deriveKeyFdeScryptKeymaster(logVftHolder, outKey, password,
                                    reinterpret_cast<longlong>(spec));
    } else {
        /* Ghidra 336-345: "Unknown KDF type" (arg1 = password, arg2 = spec)
         * → out = empty. */
        logCriticalViaVft(logVftHolder, local_a8, "Unknown KDF type",
                         password,
                         reinterpret_cast<undefined8 *>(spec));
        outKey->u.heap_ptr = nullptr;          /* Ghidra 341 */
        memset(&outKey->u.inline_buf[8], 0, 8); /* Ghidra 342 — word 1 = 0 */
        outKey->size = 0;                      /* Ghidra 343 */
        outKey->capacity = 0xF;                /* Ghidra 344 */
        outKey->u.inline_buf[0] = '\0';        /* Ghidra 345 — redundant */
    }
    return reinterpret_cast<undefined8 *>(outKey); /* Ghidra 347 */
}

/* [VA: 0x1404557b0 | MOBILeditForensic.exe.c:717822 | FUN_1404557b0]
 * Reconstructed: derivePbkdf2KeyFromSpec
 *                (INFERRED descriptive name — pbkdf2(password, spec->salt,
 *                 iter 2000, keyLen 0x20) → move A → *outKey; KHÔNG có
 *                 caller trong exe.c → ứng viên comdat fold, giữ theo ledger)
 * Original unit: CFullDisk.cpp (INFERRED — §4.2 dải VA; mirror 455640
 *                nhánh kdfType==1 src:301-328 — cùng shape 486a40 + logger)
 * Evidence:      FUN_140486a40 @754658 = PKCS5_PBKDF2_HMAC_SHA1 wrapper
 *                (ext decl header; iter 2000 + keyLen 0x20 tại src:375-376);
 *                "Failed computing pbkdf2: %s" vcall type 3 (src:384-385)
 *                — cùng pattern 455640 src:311-312; move A 4 word src:393-396
 *                + reset A src:397-399; 44baf0 free B→A src:401.
 */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 *derivePbkdf2KeyFromSpec(undefined8 *logVftHolder, MsvcStdString *outKey,
                                   undefined8 *password, longlong specBase)
{
    longlong local_a8[4];                     /* Ghidra: fmt scratch */
    KeyDeriveResult result;                   /* Ghidra: local_88..local_48 */
    FdeKdfSpec *spec = reinterpret_cast<FdeKdfSpec *>(specBase);

    /* Ghidra 375-376: pbkdf2(password, salt @spec+0x20, iter 2000,
     * keyLen 0x20) — FUN_140486a40 = PKCS5_PBKDF2_HMAC_SHA1. */
    FUN_140486a40(&result, password,
                  reinterpret_cast<undefined8 *>(&spec->salt), 2000, 0x20);
    if (result.status == 0) {
        /* Ghidra 377-390: "Failed computing pbkdf2: %s" (arg1 = B.err
         * SSO-aware, arg2 = 2000) → out = empty. */
        logCriticalViaVft(logVftHolder, local_a8,
                          "Failed computing pbkdf2: %s",
                          msvcStringData(&result.err),
                          reinterpret_cast<undefined8 *>(
                              static_cast<ulonglong>(2000)));
        outKey->u.heap_ptr = nullptr;          /* Ghidra 386 */
        memset(&outKey->u.inline_buf[8], 0, 8); /* Ghidra 387 — word 1 = 0 */
        outKey->size = 0;                     /* Ghidra 388 */
        outKey->capacity = 0xF;                /* Ghidra 389 */
        outKey->u.inline_buf[0] = '\0';       /* Ghidra 390 — redundant */
    } else {
        /* Ghidra 393-396: move A → *outKey (4 word: data lo/hi + size +
         * cap — CONCAT71 render = 2 word data). */
        memcpy(&outKey->u, &result.value.u, sizeof(outKey->u));
        outKey->size = result.value.size;
        outKey->capacity = result.value.capacity;
        /* Ghidra 397-399: reset nguồn A. */
        result.value.size = 0;
        result.value.capacity = 0xF;
        result.value.u.inline_buf[0] = '\0';
    }
    /* Ghidra 401: free B rồi A. */
    FUN_14044baf0(&result);
    return reinterpret_cast<undefined8 *>(outKey); /* Ghidra 402 */
}

/* [VA: 0x1404558b0 | MOBILeditForensic.exe.c:717878 | FUN_1404558b0]
 * Reconstructed: deriveScryptKey
 *                (INFERRED descriptive name — scrypt KDF qua EVP_PKEY:
 *                 N/r/p đọc từ spec +0x08/+0x10/+0x18, salt = spec->salt,
 *                 keyLen 0x20; không alias trong structs.h §7)
 * Original unit: CFullDisk.cpp (INFERRED — §4.2 dải VA)
 * Evidence:      FUN_140486e10 ext = EVP scrypt wrapper (header decl:
 *                EVP_PKEY_CTX_new_id(0x3cd) + ctrl 0x1008-0x100b + derive);
 *                callers: 4552d0 src:166, 455640 src:331 (kdfType==2),
 *                4559d0 src:506 (scryptResult) + src:652 (re-scrypt str3).
 * Ghidra 430:    uVar5 = *(u64 *)(param_4 + 8) = N. Ghidra 431-432:
 *                486e10(out, password, spec+0x20, N, *(u32*)(spec+0x10) = r,
 *                *(u32*)(spec+0x18) = p, 0x20). Ghidra 433-446: fail →
 *                "Failed computing scrypt: %s" (arg1 = B.err SSO-aware,
 *                arg2 = N) + out = empty. Ghidra 448-455: success → move
 *                A (4 word) + reset A. Ghidra 457: 44baf0. Ghidra 458: return.
 */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 *deriveScryptKey(undefined8 *logVftHolder, MsvcStdString *outKey,
                           undefined8 *password, longlong specBase)
{
    longlong local_a8[4];                     /* Ghidra: fmt scratch */
    KeyDeriveResult result;                   /* Ghidra: local_88..local_48 */
    FdeKdfSpec *spec = reinterpret_cast<FdeKdfSpec *>(specBase);

    /* Ghidra 430: uVar5 = N = *(u64 *)(spec + 8). */
    const uint64_t iterations = spec->scryptN;

    /* Ghidra 431-432: scrypt(password, spec->salt, N, r, p, keyLen 0x20)
     * — FUN_140486e10 = EVP_PKEY scrypt wrapper. */
    FUN_140486e10(&result, password,
                  reinterpret_cast<undefined8 *>(&spec->salt),
                  iterations, spec->scryptR, spec->scryptP, 0x20);
    if (result.status == 0) {
        /* Ghidra 433-446: "Failed computing scrypt: %s" (arg1 = B.err
         * SSO-aware, arg2 = N) → out = empty. */
        logCriticalViaVft(logVftHolder, local_a8,
                          "Failed computing scrypt: %s",
                          msvcStringData(&result.err),
                          reinterpret_cast<undefined8 *>(
                              static_cast<ulonglong>(iterations)));
        outKey->u.heap_ptr = nullptr;          /* Ghidra 442 */
        memset(&outKey->u.inline_buf[8], 0, 8); /* Ghidra 443 — word 1 = 0 */
        outKey->size = 0;                     /* Ghidra 444 */
        outKey->capacity = 0xF;                /* Ghidra 445 */
        outKey->u.inline_buf[0] = '\0';       /* Ghidra 446 — redundant */
    } else {
        /* Ghidra 449-452: move A → *outKey (4 word). */
        memcpy(&outKey->u, &result.value.u, sizeof(outKey->u));
        outKey->size = result.value.size;
        outKey->capacity = result.value.capacity;
        /* Ghidra 453-455: reset nguồn A. */
        result.value.size = 0;
        result.value.capacity = 0xF;
        result.value.u.inline_buf[0] = '\0';
    }
    /* Ghidra 457: free B rồi A. */
    FUN_14044baf0(&result);
    return reinterpret_cast<undefined8 *>(outKey); /* Ghidra 458 */
}

/* [VA: 0x1404559d0 | MOBILeditForensic.exe.c:717935 | FUN_1404559d0]
 * Reconstructed: deriveKeyFdeScryptKeymaster
 *                (INFERRED descriptive name — scrypt intermediate key +
 *                 Keymaster RSA signature: vft[5](obj, 2, spec+0x40);
 *                 keymaster OK + str3 khác rỗng → re-scrypt str3 → outKey;
 *                 không alias trong structs.h §7)
 * Original unit: CFullDisk.cpp (INFERRED — §4.2 dải VA; caller duy nhất =
 *                455640 src:334 (kdfType==5))
 * Evidence:      FUN_1404558b0 tại src:506 (scryptResult) + src:652
 *                (re-scrypt str3); vft[5] = slot +0x28 (src:561) — INFERRED
 *                op 2 = compute RSA signature (message src:596); tree
 *                FUN_14047f420 tag 0x10000002 (src:559) + walker
 *                FUN_1403e9060 (src:580/605/653); sigStr heap 0x110
 *                {size 0x100, cap 0x10F} + NUL@0x100 (src:531-536).
 * UNKNOWN:       (1) memcpy sigStr.data + 1 (offset byte — src:551);
 *                (2) holder table src:573-577 WRITE-ONLY trong hàm —
 *                callee vft[5] fill str2/str3 qua cơ chế chưa resolve;
 *                (3) node 0x58 {self×3, 0x0101@+0x18} — INFERRED: Keymaster
 *                key record trong tree; (4) str2/str3 fill = callee (chưa
 *                resolve — trong hàm chỉ free/reset).
 */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 *deriveKeyFdeScryptKeymaster(undefined8 *logVftHolder,
                                        MsvcStdString *outKey,
                                        undefined8 *password, longlong specBase)
{
    MsvcStdString scryptResult;               /* Ghidra: local_78..local_58 */
    MsvcStdString str3;                       /* Ghidra: local_b8..local_a0 */
    MsvcStdString sigStr;                     /* Ghidra: local_d8..local_c0 */
    MsvcStdString str2;                       /* Ghidra: local_98..uStack_80 */
    undefined8 *node1 = nullptr;              /* Ghidra: local_108 (void*) */
    undefined8 node1Aux = 0;                  /* Ghidra: local_100 — ghi 0,
                                               *   không đọc trong hàm */
    undefined8 *node2 = nullptr;              /* Ghidra: local_f8 */
    undefined8 node2Aux = 0;                  /* Ghidra: local_f0 */
    void *scryptBlock = nullptr;              /* Ghidra: pppppppuVar4 */
    longlong *node2Child = nullptr;           /* Ghidra: plVar5 (src:579) */
    FdeKdfSpec *spec = reinterpret_cast<FdeKdfSpec *>(specBase);

    /* Ghidra 506: scryptResult = deriveScryptKey(logOwner, password, spec). */
    deriveScryptKey(logVftHolder, &scryptResult, password, specBase);

    if (scryptResult.size == 0) {
        /* Ghidra 507-512: scrypt fail → out = empty. */
        outKey->u.heap_ptr = nullptr;
        memset(&outKey->u.inline_buf[8], 0, 8); /* Ghidra 509 — word 1 = 0 */
        outKey->size = 0;                     /* Ghidra 510 */
        outKey->capacity = 0xF;                /* Ghidra 511 */
        outKey->u.inline_buf[0] = '\0';       /* Ghidra 512 — redundant */
        /* Ghidra 513-521: free scryptResult → delete + return
         * (LAB_140455d87); guard alignment → LAB_140455ecb (noreturn). */
        if (scryptResult.capacity < 0x10)
            return reinterpret_cast<undefined8 *>(outKey); /* Ghidra 513-514 — SSO */
        scryptBlock = scryptResult.u.heap_ptr; /* Ghidra 516 */
        if (0xFFF < scryptResult.capacity + 1) {
            scryptBlock = *reinterpret_cast<void **>(
                reinterpret_cast<char *>(scryptResult.u.heap_ptr) - 8);
                                               /* Ghidra 518 — raw header */
            if (0x1F < static_cast<ulonglong>(
                    reinterpret_cast<longlong>(scryptResult.u.heap_ptr) +
                    (-8 - reinterpret_cast<longlong>(scryptBlock))))
                /* WARNING: Subroutine does not return */
                _invalid_parameter_noinfo_noreturn();
                                               /* Ghidra 519-520 → ecb */
        }
        thunk_FUN_140e3676c(scryptBlock);     /* Ghidra 521 → LAB_140455d87 */
        return reinterpret_cast<undefined8 *>(outKey);
    }

    /* ---- Ghidra 523-530: str3 = {data 0, size 0, cap 0xF};
     * sigStr = {data 0, size 0, cap 0} ---- */
    str3.u.heap_ptr = nullptr;                 /* Ghidra 526 */
    memset(&str3.u.inline_buf[8], 0, 8);       /* Ghidra 523 — word 1 = 0 */
    str3.size = 0;                            /* Ghidra 524 */
    str3.capacity = 0xF;                       /* Ghidra 525 */
    sigStr.u.heap_ptr = nullptr;               /* Ghidra 527 */
    memset(&sigStr.u.inline_buf[8], 0, 8);    /* Ghidra 528 — word 1 = 0 */
    sigStr.size = 0;                          /* Ghidra 529 */
    sigStr.capacity = 0;                      /* Ghidra 530 */

    /* ---- Ghidra 531-536: sigStr heap block 0x110, size = 0x100,
     * cap = 0x10F; memset 0x100 + NUL tại byte 0x100 ---- */
    char *sigStrBlock =
        reinterpret_cast<char *>(FUN_140e361a4(0x110));  /* Ghidra 531 */
    sigStr.size = 0x100;                       /* Ghidra 532 */
    sigStr.capacity = 0x10F;                   /* Ghidra 533 */
    sigStr.u.heap_ptr = sigStrBlock;           /* Ghidra 534 */
    memset(sigStrBlock, 0, 0x100);             /* Ghidra 535 */
    sigStrBlock[0x100] = '\0';                 /* Ghidra 536 */

    /* ---- Ghidra 537-542: n = min(scryptResult.size, sigStr.size - 1
     * = 0xFF) (select qua con trỏ local_e0/local_f8 → deref tại 551) ---- */
    size_t copyLen = scryptResult.size;
    if (sigStr.size - 1 <= scryptResult.size)
        copyLen = sigStr.size - 1;

    /* ---- Ghidra 543-551: memcpy(sigStr.data + 1, scryptData SSO-aware, n).
     * UNKNOWN: offset +1 byte (byte 0 giữ 0 — có thể length prefix). ---- */
    const char *scryptData = msvcStringData(&scryptResult);
    char *sigStrData = (sigStr.capacity > 0xF)
        ? sigStr.u.heap_ptr : sigStr.u.inline_buf;  /* Ghidra 547-550 */
    memcpy(sigStrData + 1, scryptData, copyLen);

    /* ---- Ghidra 552-559: node1 = new(0x58) {self×3 @+0/+8/+0x10,
     * 0x0101 @+0x18} + tree insert (tag 0x10000002, mode 1) ---- */
    node1 = reinterpret_cast<undefined8 *>(FUN_140e361a4(0x58));
    node1[0] = reinterpret_cast<undefined8>(node1); /* Ghidra 555 */
    node1[1] = reinterpret_cast<undefined8>(node1); /* Ghidra 556 */
    node1[2] = reinterpret_cast<undefined8>(node1); /* Ghidra 557 */
    *reinterpret_cast<uint16_t *>(
        reinterpret_cast<char *>(node1) + 0x18) = 0x101;  /* Ghidra 558 */
    FUN_14047f420(reinterpret_cast<longlong *>(&node1), 0x10000002, 1);
                                               /* Ghidra 559 */

    /* ---- Ghidra 560-561: obj = *logVftHolder; slot = vft[5] (+0x28) ---- */
    undefined8 *logObj = reinterpret_cast<undefined8 *>(
        *reinterpret_cast<ulonglong *>(logVftHolder));   /* Ghidra: plVar5 */
    undefined8 **logVft = reinterpret_cast<undefined8 **>(*logObj);
    char (*keymasterSlot)(undefined8 *, int, longlong) =
        reinterpret_cast<char (*)(undefined8 *, int, longlong)>(logVft[5]);

    /* ---- Ghidra 562-565: str2 = empty {data 0, size 0, cap 0xF} ---- */
    str2.u.heap_ptr = nullptr;
    memset(&str2.u.inline_buf[8], 0, 8);      /* Ghidra 562 — word 1 = 0 */
    str2.size = 0;                            /* Ghidra 563 */
    str2.capacity = 0xF;                      /* Ghidra 564 */

    /* ---- Ghidra 566-572: node2 = new(0x58) cùng shape node1, KHÔNG
     * tree-insert ---- */
    node2 = reinterpret_cast<undefined8 *>(FUN_140e361a4(0x58));
    node2[0] = reinterpret_cast<undefined8>(node2); /* Ghidra 569 */
    node2[1] = reinterpret_cast<undefined8>(node2); /* Ghidra 570 */
    node2[2] = reinterpret_cast<undefined8>(node2); /* Ghidra 571 */
    *reinterpret_cast<uint16_t *>(
        reinterpret_cast<char *>(node2) + 0x18) = 0x101;  /* Ghidra 572 */

    /* ---- Ghidra 573-577: holder table — WRITE-ONLY trong hàm (UNKNOWN,
     * xem marker mục 2) ---- */
    void **holderStr3 =
        reinterpret_cast<void **>(&str3.u.heap_ptr);  /* Ghidra: local_110 */
    undefined8 **holderSigStr =
        reinterpret_cast<undefined8 **>(&sigStr.u.heap_ptr);
                                                    /* Ghidra: local_118 */
    void **holderStr2 =
        reinterpret_cast<void **>(&str2.u.heap_ptr);  /* Ghidra: local_120 */
    undefined8 **holderNode2 = &node2;           /* Ghidra: local_128 */
    void **holderNode1 =
        reinterpret_cast<void **>(&node1);       /* Ghidra: ppvVar9 */

    /* ---- Ghidra 578: keymasterOk = vft[5](obj, 2, spec + 0x40
     * = keymasterBlob — EVIDENCE 456150 src:876-877: km blob footer +0xE8).
     * INFERRED: op 2 = compute RSA signature ---- */
    char keymasterOk = keymasterSlot(logObj, 2,
                                     reinterpret_cast<longlong>(
                                         &spec->keymasterBlob));

    /* ---- Ghidra 579-581: dispose node2 — walker (no-op với leaf: byte
     * +0x19 = 1) + delete ---- */
    node2Child = reinterpret_cast<longlong *>(node2[1]);  /* Ghidra 579 */
    FUN_1403e9060(reinterpret_cast<undefined8 *>(&node2),
                  reinterpret_cast<undefined8 *>(&node2),
                  node2Child);                             /* Ghidra 580 */
    thunk_FUN_140e3676c(node2);                           /* Ghidra 581 */

    /* ---- Ghidra 582-591: free str2 (guard → noreturn; KHÔNG reset —
     * slot tái sử dụng làm fmtBuf tại 596) ---- */
    freeMsvcStringField(str2.u.heap_ptr, str2.capacity);

    /* ---- Ghidra 592: reload scryptResult.data → pppppppuVar4 ---- */
    scryptBlock = scryptResult.u.heap_ptr;

    if (keymasterOk == '\0') {
        /* ---- Ghidra 593-598: "Keymaster failed computing RSA signature"
         * (fmtBuf = &local_98 — str2 slot tái sử dụng; arg1 = node2Child,
         * arg2 = holderNode1 = &node1) ---- */
        logCriticalViaVft(logVftHolder,
                          reinterpret_cast<longlong *>(
                              &str2.u.heap_ptr),
                          "Keymaster failed computing RSA signature",
                          reinterpret_cast<undefined8 *>(node2Child),
                          reinterpret_cast<undefined8 *>(holderNode1));

    /* ---- LAB_140455c7f (Ghidra 599): fail tail ---- */
    failTail:
        /* Ghidra 600-604: out = empty. */
        outKey->u.heap_ptr = nullptr;
        memset(&outKey->u.inline_buf[8], 0, 8); /* Ghidra 601 — word 1 = 0 */
        outKey->size = 0;                      /* Ghidra 602 */
        outKey->capacity = 0xF;                /* Ghidra 603 */
        outKey->u.inline_buf[0] = '\0';       /* Ghidra 604 — redundant */

        /* ---- Ghidra 605-606: dispose node1 (walker + delete) ---- */
        FUN_1403e9060(reinterpret_cast<undefined8 *>(&node1),
                      reinterpret_cast<undefined8 *>(&node1),
                      reinterpret_cast<longlong *>(node1[1]));
        thunk_FUN_140e3676c(node1);

        /* ---- Ghidra 607-620: free sigStr (guard → LAB_140455e28
         * noreturn) + reset {data &= ~0xFF, cap 0xF, size 0} ---- */
        freeMsvcStringField(sigStr.u.heap_ptr, sigStr.capacity);
        resetMsvcStringField(&sigStr.u.heap_ptr, &sigStr.size,
                             &sigStr.capacity);

        /* ---- Ghidra 621-634: free str3 (guard → LAB_140455e78: reset
         * sigStr CHẾT — đã reset tại 619-620 — rồi noreturn; fold vào
         * helper) + reset data 634 ---- */
        freeMsvcStringField(str3.u.heap_ptr, str3.capacity);
        str3.u.heap_ptr = reinterpret_cast<char *>(
            reinterpret_cast<ulonglong>(str3.u.heap_ptr) &
            0xFFFFFFFFFFFFFF00ULL);              /* Ghidra 634 */

        /* ---- Ghidra 635-648: free scryptResult; large path merge tại
         * joined_r0x000140455ec5 (reset str3 {cap, size} + guard
         * LAB_140455ecb noreturn) ---- */
        if (scryptResult.capacity < 0x10)
            return reinterpret_cast<undefined8 *>(outKey); /* Ghidra 635-636 — SSO */
        if (0xFFF < scryptResult.capacity + 1) {
            scryptBlock = *reinterpret_cast<void **>(
                reinterpret_cast<char *>(scryptResult.u.heap_ptr) - 8);
                                               /* Ghidra 639 — raw */
        joinedScryptReset:                       /* joined_r0x000140455ec5 */
            str3.capacity = 0xF;                /* Ghidra 641 */
            str3.size = 0;                      /* Ghidra 642 */
            if (0x1F < static_cast<ulonglong>(
                    reinterpret_cast<longlong>(scryptResult.u.heap_ptr) +
                    (-8 - reinterpret_cast<longlong>(scryptBlock)))) {
                /* LAB_140455ecb (Ghidra 644-646). */
                /* WARNING: Subroutine does not return */
                _invalid_parameter_noinfo_noreturn();
            }
        }
        /* fall-through → shared tail (Ghidra 682-686) */
    } else {
        /* ---- Ghidra 650-652: keymaster OK. str3 rỗng → fail tail;
         * ngược lại re-scrypt: deriveScryptKey(logOwner, outKey, str3,
         * spec) — password = str3 (callee vft[5] fill — UNKNOWN) ---- */
        if (str3.size == 0)
            goto failTail;                     /* Ghidra 651 */
        deriveScryptKey(logVftHolder, outKey,
                        reinterpret_cast<undefined8 *>(&str3), specBase);
                                               /* Ghidra 652 */

        /* ---- Ghidra 653-665: dispose node1 + free sigStr + reset ---- */
        FUN_1403e9060(reinterpret_cast<undefined8 *>(&node1),
                      reinterpret_cast<undefined8 *>(&node1),
                      reinterpret_cast<longlong *>(node1[1]));
        thunk_FUN_140e3676c(node1);            /* Ghidra 653-654 */
        freeMsvcStringField(sigStr.u.heap_ptr, sigStr.capacity);
        resetMsvcStringField(&sigStr.u.heap_ptr, &sigStr.size,
                             &sigStr.capacity);   /* Ghidra 663-665 */

        /* ---- Ghidra 666-673: free str3 + reset data (guard → e78
         * duplicate; fold vào helper) ---- */
        freeMsvcStringField(str3.u.heap_ptr, str3.capacity);
        str3.u.heap_ptr = reinterpret_cast<char *>(
            reinterpret_cast<ulonglong>(str3.u.heap_ptr) &
            0xFFFFFFFFFFFFFF00ULL);              /* Ghidra 673 */

        /* ---- Ghidra 674-680: free scryptResult; large path → goto
         * joinedScryptReset ---- */
        if (scryptResult.capacity < 0x10)
            return reinterpret_cast<undefined8 *>(outKey); /* Ghidra 674-675 */
        if (0xFFF < scryptResult.capacity + 1) {
            scryptBlock = *reinterpret_cast<void **>(
                reinterpret_cast<char *>(scryptResult.u.heap_ptr) - 8);
                                               /* Ghidra 678 */
            goto joinedScryptReset;              /* Ghidra 679 */
        }
    }

    /* ---- Shared tail (Ghidra 681-686) ---- */
    str3.capacity = 0xF;                        /* Ghidra 682 */
    str3.size = 0;                             /* Ghidra 683 */
deleteScryptBlock:                               /* LAB_140455d87 (684) */
    thunk_FUN_140e3676c(scryptBlock);           /* Ghidra 685 */
    return reinterpret_cast<undefined8 *>(outKey); /* Ghidra 686 */
}

/* [VA: 0x140455f60 | MOBILeditForensic.exe.c:718164 | FUN_140455f60]
 * Reconstructed: loadFdeEncryptionInfo
 *                (INFERRED descriptive name — parse blob "FDE encryption
 *                 info": trích crypto_type_name (+0x24, strnlen 0x40),
 *                 fs_size (+0x18), field +0xC0, flags (+0xC) vào record out;
 *                 message fail tại caller exe.c:640683 "Failed loading FDE
 *                 encryption info data"; không alias trong structs.h §7)
 * Original unit: CFullDisk.cpp (INFERRED — §4.2 dải VA; caller duy nhất =
 *                exe.c:640677 — đường AndroidDecrypt checkPassword)
 * Evidence:      structs.h §2 SAndroidCryptMntFtrHeader (flags/+0xC,
 *                fs_size/+0x18, crypto_type_name[64]/+0x24); caller
 *                exe.c:640673-640677 (out string init empty + free tại
 *                caller 640716-640724); move-assign FUN_14030e920
 *                exe.c:463776-463809 — reset src {size 0, cap 0xF, byte0 0}
 *                → free block src:730-739 CHẾT runtime (giữ faithful qua
 *                helper freeMsvcStringField).
 * Ghidra 692-746: cookie (711) → memset footerBuf 0x930 (712) → size check
 *                (713) → logger qCritical (714-720) → SSO data (723-725) →
 *                memcpy (726) → strnlen + assign + move-assign (727-729) →
 *                free scratch (730-739) → ghi out fields (740-742) →
 *                CONCAT71 (743).
 * UNKNOWN:       (1) footer +0xC0 (local_898 → out+0x28) — structs.h §2
 *                không đặt tên (vượt crypto_type_name[64] kết thúc +0x64);
 *                (2) return CONCAT71((uint7)(flags >> 8), 1) — low byte 1 =
 *                true, bits trên noise (precedent PhysicalCracker.cpp:970).
 */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

/* Output record cho 455f60 — layout từ param_3 writes (src:729/740-742) +
 * caller exe.c:640673-640677 (string field free tại caller). MsvcStdString
 * = 0x20 byte → +0x20/+0x28/+0x30 contiguous (không padding). */
struct FdeEncryptionInfoRecord {
    MsvcStdString cryptoTypeName;  /* +0x00: footer +0x24 (crypt_type_name) */
    ulonglong     fsSize;          /* +0x20: footer +0x18 (fs_size) */
    ulonglong     field0xC0;       /* +0x28: footer +0xC0 — UNKNOWN (marker) */
    ulonglong     flags;           /* +0x30: footer +0xC (flags) */
};

ulonglong loadFdeEncryptionInfo(undefined8 *logVftHolder,
                                MsvcStdString *footerBlob,
                                FdeEncryptionInfoRecord *out)
{
    /* Ghidra: local_980..local_968 = string scratch — fmtBuf nhánh fail
     * (716), string crypto_type_name nhánh success (728). local_958..local_28
     * = footer buffer 0x930 byte (cookie local_28 ghi trước tại 711; memset
     * 712 không覆盖 slot cookie). */
    MsvcStdString scratch;                /* Ghidra: local_980 */
    unsigned char footerBuf[0x930];        /* Ghidra: local_958 */

    memset(footerBuf, 0, 0x930);          /* Ghidra 712 */

    if (static_cast<ulonglong>(footerBlob->size) < 0x930) {
        /* Ghidra 713-721: size < 0x930 → qCritical "Crypto footer too
         * small" (arg1 = size, arg2 = 0x930) → logger return & ~0xFF
         * (low byte 0 → caller thấy false). */
        return logCriticalViaVftRet(
                   logVftHolder,
                   reinterpret_cast<longlong *>(&scratch),
                   "Crypto footer too small: %zu bytes, expected %zu bytes",
                   reinterpret_cast<undefined8 *>(footerBlob->size),
                   reinterpret_cast<undefined8 *>(0x930))
            & 0xFFFFFFFFFFFFFF00ULL;
    }

    /* Ghidra 723-726: SSO-aware data pointer → memcpy 0x930 vào footerBuf. */
    const char *data = msvcStringData(footerBlob);
    memcpy(footerBuf, data, 0x930);

    /* Ghidra 727-729: name = strnlen(footerBuf + 0x24, 0x40) → assign string
     * (FUN_140481480 tự zero 4 word đầu) → move-assign vào out
     * (src reset {size 0, cap 0xF, byte0 0} — exe.c:463804-463806). */
    size_t nameLen = strnlen(reinterpret_cast<const char *>(footerBuf) + 0x24,
                             0x40);
    FUN_140481480(reinterpret_cast<undefined8 *>(&scratch),
                  footerBuf + 0x24, nameLen);
    FUN_14030e920(reinterpret_cast<longlong *>(out),
                  reinterpret_cast<longlong *>(&scratch));

    /* Ghidra 730-739: free block scratch — CHẾT runtime (move-assign đã
     * reset cap = 0xF); giữ trung thành qua helper. */
    freeMsvcStringField(scratch.u.heap_ptr, scratch.capacity);

    /* Ghidra 740-742: out +0x20/+0x28/+0x30 ← footer +0x18/+0xC0/+0xC
     * (local_940/local_898/local_94c — uint widen ulonglong). */
    out->fsSize = *reinterpret_cast<ulonglong *>(footerBuf + 0x18);
    out->field0xC0 = *reinterpret_cast<ulonglong *>(footerBuf + 0xC0);
    out->flags = static_cast<ulonglong>(
        *reinterpret_cast<uint32_t *>(footerBuf + 0xC));

    /* Ghidra 743: CONCAT71((uint7)(flags >> 8), 1) — low byte 1 = true
     * (precedent PhysicalCracker.cpp:970-972); bits trên = noise. */
    return 1;
}

/* [VA: 0x1404560a0 | MOBILeditForensic.exe.c:718224 | FUN_1404560a0]
 * Reconstructed: parseCryptMntFtrHeader
 *                (INFERRED descriptive name — trích 12 byte đầu của crypto
 *                 footer vào {magic, major_version, minor_version,
 *                 ftr_size}; không alias trong structs.h §7)
 * Original unit: CFullDisk.cpp (INFERRED — §4.2 dải VA; KHÔNG caller trong
 *                exe.c → ứng viên comdat fold, như 455240/4557b0)
 * Evidence:      structs.h §2 SAndroidCryptMntFtrHeader — thứ tự field khớp
 *                exact các write param_3 (src:772-775): out+0 = magic
 *                (+0x00), out+4 = major (+0x04), out+6 = minor (+0x06),
 *                out+8 = ftr_size (+0x08); logger message "Crypto footer too
 *                small" trùng 455f60/456590 (cùng footer 0x930).
 * Ghidra 749-777: size check (760) → logger qCritical (761-766) → SSO data
 *                (768-770) → memcpy 0x930 (771) → 4 field writes (772-775)
 *                → CONCAT71 (776). LƯU Ý: decompile KHÔNG cookie + KHÔNG
 *                memset (khác 455f60) — giữ trung thành.
 * UNKNOWN:       (1) return CONCAT71((uint7)(ftr_size >> 8), 1) — low byte
 *                1 = true (ftr_size 0x910/0x930 → >>8 = 9, structs.h §2);
 *                (2) không validate magic trong thân — check 0xD0B5B1C4 có
 *                lẽ nằm trong 456590 (parseCryptoFooter — REA banner).
 */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

/* Output record cho 4560a0 — prefix 12 byte của SAndroidCryptMntFtrHeader
 * (structs.h §2): magic +0x00, major_version +0x04, minor_version +0x06,
 * ftr_size +0x08. */
struct CryptMntFtrHeaderPrefix {
    uint32_t magic;          /* +0x00 */
    uint16_t majorVersion;   /* +0x04 */
    uint16_t minorVersion;   /* +0x06 */
    uint32_t ftrSize;        /* +0x08 */
};

ulonglong parseCryptMntFtrHeader(undefined8 *logVftHolder,
                                 MsvcStdString *footerBlob,
                                 CryptMntFtrHeaderPrefix *out)
{
    longlong fmtBuf[4];                /* Ghidra: local_958 — fmtBuf scratch */
    unsigned char footerBuf[0x930];     /* Ghidra: local_938..local_930 */

    if (static_cast<ulonglong>(footerBlob->size) < 0x930) {
        /* Ghidra 760-767: size < 0x930 → qCritical → & ~0xFF (false). */
        return logCriticalViaVftRet(
                   logVftHolder, fmtBuf,
                   "Crypto footer too small: %zu bytes, expected %zu bytes",
                   reinterpret_cast<undefined8 *>(footerBlob->size),
                   reinterpret_cast<undefined8 *>(0x930))
            & 0xFFFFFFFFFFFFFF00ULL;
    }

    const char *data = msvcStringData(footerBlob);   /* Ghidra 768-770 */
    memcpy(footerBuf, data, 0x930);                  /* Ghidra 771 */

    /* Ghidra 772-775: field writes theo thứ tự decompile (+0, +4 u16, +8,
     * +6 u16) — giữ trung thành. */
    out->magic =
        *reinterpret_cast<uint32_t *>(footerBuf);            /* Ghidra 772 */
    out->majorVersion =
        *reinterpret_cast<uint16_t *>(footerBuf + 4);        /* Ghidra 773 */
    out->ftrSize =
        *reinterpret_cast<uint32_t *>(footerBuf + 8);        /* Ghidra 774 */
    out->minorVersion =
        *reinterpret_cast<uint16_t *>(footerBuf + 6);        /* Ghidra 775 */

    /* Ghidra 776: CONCAT71((uint7)(ftr_size >> 8), 1) — low byte 1 = true. */
    return 1;
}

/* [VA: 0x140456150 | MOBILeditForensic.exe.c:718256 | FUN_140456150]
 * Reconstructed: parseFdeKdfSpecFromFooter
 *                (INFERRED descriptive name — tách KDF spec từ crypto footer
 *                 0x930 byte: crypt_type byte +0xBC → kdfType ∈ {1,2,5,-1};
 *                 salt = copy 0x10 tại +0x98; scrypt exps +0xBD/+0xBE/+0xBF
 *                 → 1 << (exp & 0x1f); km blob +0xE8 (len +0x8E8 clamp
 *                 0x848); stored key = copy 0x20 tại +0x8EC; master-key blob
 *                 +0x68 (len +0x10 clamp 0x8C8); không alias structs.h §7)
 * Original unit: CFullDisk.cpp (INFERRED — §4.2 dải VA; callers exe.c:640566
 *                + 641948 — cả hai trong AndroidDecrypt checkPassword flow;
 *                message fail tại caller: "Failed loading FDE password data")
 * Evidence:      FdeKdfSpec layout — param_3 writes src:841 (kdfType),
 *                843 (salt move), 869-871 (N/R/P qword), 877/889/905 (3
 *                move-assign string); caller exe.c:641967-641997 dispatch
 *                kdfType {-1,1,2,5} (5 = keymaster); logger message "Crypto
 *                footer too small" trùng 455f60/4560a0 (cùng footer 0x930);
 *                REA banner 456590 "km_blob <= 0x800" ↔ local_8a0[2048].
 * Ghidra 782-918: cookie (812) → memset footerBuf 0x930 (813) → size check
 *                (814) → qCritical + mask & ~0xFF (815-821) → SSO data +
 *                memcpy (824-827) → lVar10 = -1 (828) → dispatch crypt_type
 *                (829-841) → salt assign+move+free (842-853) → scrypt exps
 *                (854-871) → km blob (872-887) → stored key (888-899) →
 *                master-key blob (900-915) → CONCAT71 (916).
 * UNKNOWN:       (1) warning fmt "…%d, %d, %d" có 3 %d nhưng chỉ 2 arg
 *                (N cũ +0x08, R cũ +0x10 — đọc trước khi ghi đè); arg3
 *                thiếu, local_9a8 chỉ dead-save P cũ (862);
 *                (2) return CONCAT71((int7)(plVar5 >> 8), 1) — low byte 1 =
 *                true, bits trên noise (precedent PhysicalCracker.cpp:970);
 *                (3) +0x10 (local_978): structs.h §2 = keysize nhưng clamp
 *                0x8C8 (2248) → có lẽ là độ dài master-key blob;
 *                (4) tên field payload +0x68/+0x98/+0xBC/+0xBD..+0xBF/+0xE8
 *                INFERRED từ kích thước copy + dispatch value.
 */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

ulonglong parseFdeKdfSpecFromFooter(undefined8 *logVftHolder,
                                   MsvcStdString *footerBlob,
                                   FdeKdfSpec *spec)
{
    MsvcStdString scratch;              /* Ghidra: local_58 (u@local_58,
                                         * size@local_48, cap@local_40) —
                                         * fmtBuf nhánh fail + string scratch
                                         * các assign dưới đây */
    unsigned char footerBuf[0x930];     /* Ghidra: local_988 */
    ulonglong deadSaveScryptP;          /* Ghidra: local_9a8 — dead-save */

    memset(footerBuf, 0, 0x930);        /* Ghidra 813 */

    if (static_cast<ulonglong>(footerBlob->size) < 0x930) {
        /* Ghidra 814-821: size < 0x930 → qCritical "Crypto footer too
         * small" (arg1 = size, arg2 = 0x930) → logger return & ~0xFF. */
        return logCriticalViaVftRet(
                   logVftHolder,
                   reinterpret_cast<longlong *>(&scratch),
                   "Crypto footer too small: %zu bytes, expected %zu bytes",
                   reinterpret_cast<undefined8 *>(footerBlob->size),
                   reinterpret_cast<undefined8 *>(0x930))
            & 0xFFFFFFFFFFFFFF00ULL;
    }

    /* Ghidra 824-827: SSO-aware data → memcpy 0x930 vào footerBuf. */
    const unsigned char *data =
        reinterpret_cast<const unsigned char *>(msvcStringData(footerBlob));
    memcpy(footerBuf, data, 0x930);

    /* ---- Ghidra 828-841: lVar10 = -1 (828); dispatch crypt_type byte
     * footer +0xBC (local_8cc) → kdfType: 1→1, 2→2, 5→5, khác→-1.
     * INFERRED: +0xBC = type byte trong payload (crypt_type int +0x14 của
     * header prefix xem 4564a0; structs.h §2). ---- */
    longlong lVar10 = -1;                         /* Ghidra 828 */
    const unsigned char cryptTypeByte = footerBuf[0xBC];  /* local_8cc */
    int32_t kdfOut;
    if (cryptTypeByte == 1) {
        kdfOut = 1;                               /* Ghidra 829-830 */
    } else if (cryptTypeByte == 2) {
        kdfOut = 2;                               /* Ghidra 832-833 */
    } else if (cryptTypeByte == 5) {
        kdfOut = 5;                               /* Ghidra 835-836 */
    } else {
        kdfOut = -1;                              /* Ghidra 838-839 */
    }
    spec->kdfType = kdfOut;                       /* Ghidra 841: *param_3 */

    /* ---- Ghidra 842-843: salt = copy 0x10 byte tại footer +0x98
     * (local_8f0 — vùng 36 byte) → move-assign spec->salt (+0x20). ---- */
    FUN_140481480(reinterpret_cast<undefined8 *>(&scratch),
                  footerBuf + 0x98, 0x10);
    FUN_14030e920(reinterpret_cast<longlong *>(&spec->salt),
                  reinterpret_cast<longlong *>(&scratch));

    /* Ghidra 844-853: free block scratch — CHẾT runtime (move-assign reset
     * cap = 0xF); giữ faithful qua helper (idiom 455f60 src:730-739). */
    freeMsvcStringField(scratch.u.heap_ptr, scratch.capacity);

    /* ---- Ghidra 854-871: scrypt params. Exponents footer +0xBD/+0xBE/+0xBF
     * (local_8cb/8ca/8c9) — INFERRED: log2(N/r/p) (tính 1 << (exp & 0x1f);
     * guard cả 3 < 0x40, ngược lại -1 + qWarning). ---- */
    const unsigned char expN = footerBuf[0xBD];   /* Ghidra: local_8cb */
    const unsigned char expR = footerBuf[0xBE];   /* Ghidra: local_8ca */
    const unsigned char expP = footerBuf[0xBF];   /* Ghidra: local_8c9 */
    longlong lVar6;                               /* Ghidra: N result */
    longlong lVar8;                               /* Ghidra: R result */
    if (expN < 0x40 && expR < 0x40 && expP < 0x40) {
        lVar10 = 1LL << (expP & 0x1F);            /* Ghidra 855 — P */
        lVar8  = 1LL << (expR & 0x1F);            /* Ghidra 856 — R */
        lVar6  = 1LL << (expN & 0x1F);            /* Ghidra 857 — N */
    } else {
        /* Ghidra 862: local_9a8 = *(param_3+6) — dead-save P cũ. */
        deadSaveScryptP = spec->scryptP;
        (void)deadSaveScryptP;
        /* Ghidra 863-865: qWarning (msgType 2) — chỉ 2 arg (N cũ +0x08,
         * R cũ +0x10 — đọc tại param_3+2/+4 TRƯỚC khi ghi đè) cho 3 %d;
         * arg3 thiếu (UNKNOWN). */
        logWarningViaVft(logVftHolder,
                         reinterpret_cast<longlong *>(&scratch),
                         "Footer params too high for scrypt: %d, %d, %d",
                         reinterpret_cast<undefined8 *>(
                             static_cast<ulonglong>(spec->scryptN)),
                         reinterpret_cast<undefined8 *>(
                             static_cast<ulonglong>(spec->scryptR)));
        lVar8 = -1;                               /* Ghidra 866 */
        lVar6 = -1;                               /* Ghidra 867 */
    }
    spec->scryptN = static_cast<uint64_t>(lVar6);  /* Ghidra 869 */
    spec->scryptR = static_cast<uint64_t>(lVar8);  /* Ghidra 870 */
    spec->scryptP = static_cast<uint64_t>(lVar10); /* Ghidra 871 */

    /* ---- Ghidra 872-877: km blob = footer +0xE8 (local_8a0, 2048 byte =
     * 0x800 — khớp REA banner 456590 "km_blob <= 0x800"), len = *(u32*)(f
     * +0x8E8) (local_a0) clamp 0x848 → move-assign spec->keymasterBlob
     * (+0x40). ---- */
    size_t kmLen = static_cast<size_t>(
        *reinterpret_cast<uint32_t *>(footerBuf + 0x8E8));
    if (0x848 < kmLen)
        kmLen = 0x848;                            /* Ghidra 873-874 */
    FUN_140481480(reinterpret_cast<undefined8 *>(&scratch),
                  footerBuf + 0xE8, kmLen);
    FUN_14030e920(reinterpret_cast<longlong *>(&spec->keymasterBlob),
                  reinterpret_cast<longlong *>(&scratch));

    /* Ghidra 878-887: free scratch — chết runtime. */
    freeMsvcStringField(scratch.u.heap_ptr, scratch.capacity);

    /* ---- Ghidra 888-889: stored key = copy 0x20 byte tại footer +0x8EC
     * (local_9c, vùng 68 byte) → move-assign spec->storedScryptedKey
     * (+0x60). ---- */
    FUN_140481480(reinterpret_cast<undefined8 *>(&scratch),
                  footerBuf + 0x8EC, 0x20);
    FUN_14030e920(reinterpret_cast<longlong *>(&spec->storedScryptedKey),
                  reinterpret_cast<longlong *>(&scratch));

    /* Ghidra 890-899: free scratch — chết runtime. */
    freeMsvcStringField(scratch.u.heap_ptr, scratch.capacity);

    /* ---- Ghidra 900-905: master-key blob = footer +0x68 (local_920),
     * len = *(u32*)(f+0x10) (local_978) clamp 0x8C8 → move-assign
     * spec->keyBlob (+0x80). ---- */
    size_t keyLen = static_cast<size_t>(
        *reinterpret_cast<uint32_t *>(footerBuf + 0x10));
    if (0x8C8 < keyLen)
        keyLen = 0x8C8;                            /* Ghidra 901-902 */
    FUN_140481480(reinterpret_cast<undefined8 *>(&scratch),
                  footerBuf + 0x68, keyLen);
    longlong *plVar5 = FUN_14030e920(              /* Ghidra 905 — capture */
        reinterpret_cast<longlong *>(&spec->keyBlob),
        reinterpret_cast<longlong *>(&scratch));

    /* Ghidra 906-915: free scratch — chết runtime (Ghidra 914 gán lại
     * plVar5 = delete(...) bên trong nhánh chết). */
    freeMsvcStringField(scratch.u.heap_ptr, scratch.capacity);

    /* Ghidra 916: CONCAT71((int7)((ulonglong)plVar5 >> 8), 1) — low byte
     * 1 = true, bits trên = noise. */
    (void)plVar5;
    return 1;
}

/* [VA: 0x1404564a0 | MOBILeditForensic.exe.c:718399 | FUN_1404564a0]
 * Reconstructed: mapCryptFooterTypeToUnlockMethod
 *                (INFERRED descriptive name — đọc crypt_type int tại
 *                 footer+0x14 (header prefix, structs.h §2) và map sang
 *                 unlock-method enum: 0→4, 1→0, 2→8, 3→2, khác→0xE;
 *                 không alias structs.h §7)
 * Original unit: CFullDisk.cpp (INFERRED — §4.2 dải VA; caller duy nhất
 *                exe.c:641964 — ngay sau 456150 trong cùng flow
 *                checkPassword; out local_res8 được kiểm tra [0] != 0 tại
 *                exe.c:641966)
 * Evidence:      structs.h §2 SAndroidCryptMntFtrHeader crypt_type/+0x14
 *                (iStack_924 = footerBuf+0x14); logger message "Crypto
 *                footer too small" trùng 455f60/4560a0/456150 (cùng footer
 *                0x930); caller exe.c:641964-641966.
 * Ghidra 922-963: size check (933) → qCritical + mask & ~0xFF (934-939) →
 *                SSO data (941-943) → memcpy 0x930 (944) → map if-chain
 *                (945-962, return 1 mọi nhánh). LƯU Ý: decompile KHÔNG
 *                cookie + KHÔNG memset (khác 456150) — giữ trung thành.
 * UNKNOWN:       (1) enum unlock-method của các giá trị {4,0,8,2,0xE} —
 *                chưa resolve tên; (2) crypt_type int +0x14 (4564a0) vs
 *                type byte +0xBC (456150) — hai field khác nhau của cùng
 *                footer 0x930.
 */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

ulonglong mapCryptFooterTypeToUnlockMethod(undefined8 *logVftHolder,
                                          MsvcStdString *footerBlob,
                                          int32_t *outMethod)
{
    longlong fmtBuf[4];               /* Ghidra: local_958 — fmtBuf scratch */
    unsigned char footerBuf[0x930];   /* Ghidra: local_938 */

    if (static_cast<ulonglong>(footerBlob->size) < 0x930) {
        /* Ghidra 933-939: size < 0x930 → qCritical "Crypto footer too
         * small" → logger return & ~0xFF. */
        return logCriticalViaVftRet(
                   logVftHolder, fmtBuf,
                   "Crypto footer too small: %zu bytes, expected %zu bytes",
                   reinterpret_cast<undefined8 *>(footerBlob->size),
                   reinterpret_cast<undefined8 *>(0x930))
            & 0xFFFFFFFFFFFFFF00ULL;
    }

    const char *data = msvcStringData(footerBlob);   /* Ghidra 941-943 */
    memcpy(footerBuf, data, 0x930);                  /* Ghidra 944 */

    /* Ghidra 945-962: map crypt_type int (footer+0x14 = iStack_924) →
     * unlock-method: 0→4, 1→0, 2→8, 3→2, khác→0xE. INFERRED: tên enum chưa
     * resolve; giữ if-chain trung thành. */
    const int32_t cryptType =
        *reinterpret_cast<int32_t *>(footerBuf + 0x14);
    if (cryptType == 0) {
        *outMethod = 4;                              /* Ghidra 945-947 */
        return 1;
    }
    if (cryptType == 1) {
        *outMethod = 0;                             /* Ghidra 949-951 */
        return 1;
    }
    if (cryptType != 2) {                           /* Ghidra 953 */
        if (cryptType != 3) {                       /* Ghidra 954 */
            *outMethod = 0xE;                       /* Ghidra 955 */
            return 1;                               /* Ghidra 956 */
        }
        *outMethod = 2;                              /* Ghidra 958 */
        return 1;                                   /* Ghidra 959 */
    }
    *outMethod = 8;                                 /* Ghidra 961 */
    return 1;                                       /* Ghidra 962 */
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CFullDisk::parseCryptoFooter (VA: 0x140456590)
 * Original Unit : Android FDE module
 * Source Line   : MOBILeditForensic.exe.c:718444
 * REA Evidence  : ev_446b885a16c2f5bc8e430a78632c34d50948e8ca2edc71663a6baf16a3986c93
 * Role          : Validates Android FDE crypt_mnt_ftr (>= 0x930 bytes, magic
 *                 0xD0B5B1C4, scrypt params, keysize <= 0x30, km_blob <= 0x800)
 * Reconstructed: parseCryptoFooter — validate footer 0x930 byte: size ≥ 0x930
 *                → magic 0xD0B5B1C4 → version (major==1 || minor==3) →
 *                ftr_size ∈ {0x910, 0x930} (ngoài ra: blob < ftr_size →
 *                "Invalid footer size" error, ngược lại qWarning "Unknown
 *                footer size") → crypt_type ∈ {0,1,2,3} → KDF spec (456150)
 *                → kdfType ≠ -1 + scrypt N/R/P ≠ -1 + km_blob.size ≤ 0x800 +
 *                keyBlob 16-aligned ≤ 0x30 → copy crypto_type_name (strnlen
 *                0x40 → move raw-word vào cryptoTypeName) → fs_size ≥
 *                encrypted_upto → name len < 0x40 → return 1. Ret 0 = fail.
 *                Logger = vcall vft slot [1] (3 = qCritical, 2 = qWarning).
 *                INFERRED: tên chữ ký từ REA banner + ledger symbol
 *                CFullDisk_parseCryptoFooter = FUN_140456590.
 * Evidence:      ledger android.fde.parse_footer (ev_446b885a...); caller
 *                exe.c:641913-641915 (FUN_1404552a0 → holder local_390;
 *                FUN_140418100 → footer record local_258; fail message
 *                "Invalid FDE crypto footer" tại 641921 — AndroidDecrypt
 *                flow); structs.h §2 (magic/+0, major/+4, minor/+6,
 *                ftr_size/+8, flags/+0xC, crypt_type/+0x14, fs_size/+0x18,
 *                crypto_type_name/+0x24); 4560a0 đã map +0xC0 = field0xC0 ↔
 *                message "Mismatch in footer encrypted_upto and fs_size"
 *                (src:1204) → +0xC0 = encrypted_upto; FdeKdfSpec layout từ
 *                456150 (marker Evidence); FUN_140481480 = zero-4-word +
 *                assign → return dst (exe.c:751095-751104).
 * Ghidra 974-1267: cookie (1031) → size check (1032-1039) → memcpy 0x930 #1
 *                + magic (1041-1051) → version (1053-1059) → ftr_size
 *                (1061-1072) → dead-size-block + LAB_140456789 (1073-1087) →
 *                memcpy #2 + crypt_type check (1088-1095) → spec init
 *                (1096-1116) → 456150 (1117-1118) → 4 spec checks (1119-
 *                1150) → init cryptoTypeName + dead stores (1151-1159) →
 *                memcpy #3 + name assign/move + free-dead (1160-1196) →
 *                dead stores (1197-1199) → mismatch/name checks (1200-1219)
 *                → cleanup 4 string + salt (1221-1266) → return (1267).
 * UNKNOWN:       (1) param_3 unused; param_4 = dead fmt-arg (mọi log call
 *                truyền thêm nhưng fmt không có spec tương ứng) — cả hai
 *                pass-through từ caller exe.c:641915;
 *                (2) vcall 1080 Ghidra show 2-arg `(*pcVar11)(plVar1,3)`
 *                (thiếu msg) — artifact, nhánh dead;
 *                (3) pvVar13 (cap cryptoTypeName tại cleanup 1221) chưa init
 *                trên early-exit path — register artifact (path chính set
 *                1153/1180; khai báo C++ init nullptr);
 *                (4) dead stores local_a50/uStack_a48/local_a40 (1156-1158 +
 *                1197-1199) — mirror triple 4560a0 {fsSize, field0xC0,
 *                flags}; (5) 3 lần memcpy footer vào cùng buffer (1045/1093/
 *                1173) + memset giữa (1159) — artifact decompile của helper
 *                copy nội bộ; (6) version pass = (major==1 || minor==3) —
 *                logic lạ, giữ trung thành; (7) LAB_140456789 Ghidra đặt
 *                TRONG dead if-block 1073-1087 → C++ hoist ra label
 *                function-level `unknownCryptType` (goto-into-closed-block);
 *                control-flow tương đương (label chỉ reachable qua 2 goto).
 */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

ulonglong parseCryptoFooter(undefined8 *logVftHolder, MsvcStdString *footerBlob,
                           undefined8 param_3, undefined8 param_4)
{
    MsvcStdString scratch;            /* Ghidra: local_a38[0..2] + local_a20 —
                                      * fmtBuf FUN_140482120 VÀ string scratch
                                      * record cùng 4 word (ghi đè lẫn nhau). */
    unsigned char footerBuf[0x930];   /* Ghidra: local_978 — footer scratch
                                      * 0x930 byte (cookie local_48 ghi trước
                                      * tại 1031 — comment-only). */
    FdeKdfSpec spec;                   /* Ghidra: local_a18 */
    MsvcStdString cryptoTypeName;      /* Ghidra: local_a70/pvStack_a68/
                                      * local_a60/pvStack_a58 */
    ulonglong fieldA50 = 0;            /* Ghidra: local_a50 — dead store */
    ulonglong uStackA48 = 0;          /* Ghidra: uStack_a48 — dead store */
    ulonglong fieldA40 = 0;           /* Ghidra: local_a40 — dead store */
    void *pvVar13 = nullptr;          /* Ghidra: pvVar13 — register giữ cap
                                      * (init 0xF tại 1153; move 1180;
                                      * cleanup 1221 đọc). */
    ulonglong uVar2 = 0;              /* Ghidra: uVar2 — return code */

    /* Ghidra 1032-1039: size < 0x930 → qCritical "Crypto footer too small:
     * %zu bytes, expected %zu bytes" (arg1 = size, arg2 = 0x930) → logger
     * return & ~0xFF. */
    if (static_cast<ulonglong>(footerBlob->size) < 0x930) {
        return logCriticalViaVftRet(
                   logVftHolder, reinterpret_cast<longlong *>(&scratch),
                   "Crypto footer too small: %zu bytes, expected %zu bytes",
                   reinterpret_cast<undefined8 *>(footerBlob->size),
                   reinterpret_cast<undefined8 *>(0x930))
            & 0xFFFFFFFFFFFFFF00ULL;
    }

    /* Ghidra 1041-1045: SSO-aware data → memcpy 0x930 (lần 1). */
    const unsigned char *data =
        reinterpret_cast<const unsigned char *>(msvcStringData(footerBlob));
    memcpy(footerBuf, data, 0x930);

    /* Ghidra 1046-1051: magic — (int)local_978 != -0x2f4a4e3c (= 0xD0B5B1C4,
     * structs.h §2 magic/+0) → qCritical "Invalid footer magic: %x" (arg1 =
     * qword header, arg2 = param_4 dead) → return & ~0xFF. */
    const ulonglong footerHdr = *reinterpret_cast<ulonglong *>(footerBuf);
    if (static_cast<int32_t>(footerHdr) != -0x2f4a4e3c) {
        return logCriticalViaVftRet(
                   logVftHolder, reinterpret_cast<longlong *>(&scratch),
                   "Invalid footer magic: %x",
                   reinterpret_cast<undefined8 *>(footerHdr),
                   param_4)
            & 0xFFFFFFFFFFFFFF00ULL;
    }

    /* Ghidra 1053-1059: version — major = bits 32-47, minor = bits 48-63
     * (short cast; structs.h §2 major/+4, minor/+6). (major != 1 && minor
     * != 3) → qCritical "Invalid footer version: %d.%d" → return & ~0xFF. */
    if (static_cast<short>(footerHdr >> 0x20) != 1 &&
        static_cast<short>(footerHdr >> 0x30) != 3) {
        return logCriticalViaVftRet(
                   logVftHolder, reinterpret_cast<longlong *>(&scratch),
                   "Invalid footer version: %d.%d",
                   reinterpret_cast<undefined8 *>(footerHdr >> 0x20 & 0xFFFF),
                   reinterpret_cast<undefined8 *>(footerHdr >> 0x30))
            & 0xFFFFFFFFFFFFFF00ULL;
    }

    /* Ghidra 1061-1072: ftr_size (uint32 +8) phải ∈ {0x910, 0x930} —
     * (x - 0x910) & ~0x20 == 0. Ngoài ra: blob < ftr_size → qCritical
     * "Invalid footer size: %x" → return & ~0xFF; ngược lại qWarning
     * "Unknown footer size: %x" (type 2, continue). */
    const ulonglong ftrSize = *reinterpret_cast<uint32_t *>(footerBuf + 8);
    if (((ftrSize - 0x910) & 0xFFFFFFDFULL) != 0) {
        if (footerBlob->size < ftrSize) {
            return logCriticalViaVftRet(
                       logVftHolder, reinterpret_cast<longlong *>(&scratch),
                       "Invalid footer size: %x",
                       reinterpret_cast<undefined8 *>(ftrSize), param_4)
                & 0xFFFFFFFFFFFFFF00ULL;
        }
        logWarningViaVft(logVftHolder, reinterpret_cast<longlong *>(&scratch),
                         "Unknown footer size: %x",
                         reinterpret_cast<undefined8 *>(ftrSize), param_4);
    }

    /* Ghidra 1073-1087: if (size < 0x930) — CHẾT runtime (1032 đã return) —
     * chứa LAB_140456789. 1074-1080: qCritical "Crypto footer too small"
     * lần 2 (param_4 = 0x930 re-assign dead tại 1076; vcall Ghidra show
     * 2-arg — artifact) → fallthrough label. */
    if (static_cast<ulonglong>(footerBlob->size) < 0x930) {
        logCriticalViaVft(
            logVftHolder, reinterpret_cast<longlong *>(&scratch),
            "Crypto footer too small: %zu bytes, expected %zu bytes",
            reinterpret_cast<undefined8 *>(footerBlob->size),
            reinterpret_cast<undefined8 *>(0x930));
        goto unknownCryptType;   /* Ghidra 1081: fallthrough LAB_140456789 */
    }

    /* Ghidra 1088-1095: memcpy 0x930 lần 2 + crypt_type int +0x14
     * (iStack_964) phải ∈ {0,1,2,3} — khác → LAB_140456789. */
    const unsigned char *data2 =
        reinterpret_cast<const unsigned char *>(msvcStringData(footerBlob));
    memcpy(footerBuf, data2, 0x930);
    const int32_t cryptType = *reinterpret_cast<int32_t *>(footerBuf + 0x14);
    if (cryptType != 0 && cryptType != 1 && cryptType != 2 && cryptType != 3)
        goto unknownCryptType;   /* Ghidra 1095: goto LAB_140456789 */

    /* Ghidra 1096-1116: zero-init spec — kdfType/pad0/N/R/P = 0 (1096-1100;
     * 1097 pvVar8 = 0 = dead register write); 4 string empty {word1 0, size
     * 0, cap 0xF, word0 0}: salt 1101-1104, kmBlob 1105-1108, storedKey
     * 1109-1112, keyBlob 1113-1116. */
    spec.kdfType = 0;
    spec.pad0[0] = 0;
    spec.scryptN = 0;
    spec.scryptR = 0;
    spec.scryptP = 0;
    initEmptyMsvcString(&spec.salt);               /* Ghidra 1101-1104 */
    initEmptyMsvcString(&spec.keymasterBlob);      /* Ghidra 1105-1108 */
    initEmptyMsvcString(&spec.storedScryptedKey);  /* Ghidra 1109-1112 */
    initEmptyMsvcString(&spec.keyBlob);            /* Ghidra 1113-1116 */

    /* Ghidra 1117-1118: uVar4 = 456150(param_1, param_2, &local_a18) —
     * parseFdeKdfSpecFromFooter(holder, footerBlob, &spec). */
    const ulonglong uVar4 =
        parseFdeKdfSpecFromFooter(logVftHolder, footerBlob, &spec);

    /* Ghidra 1119-1122: 456150 trả 0 → LAB_140456af5 (uVar2 = 0). */
    if (static_cast<char>(uVar4) == 0) {
        uVar2 = 0;
    } else {
        /* Ghidra 1124-1132: kdfType == -1 → pcVar10 = "Unknown footer kdf
         * type" → LAB_140456acc/ae0 (build fmt runtime + vcall) →
         * LAB_140456af5 (uVar2 = 0). Args dead: puVar9 (spec ptr) + param_4.
         * C++: mỗi nhánh tự log (fold LAB chung). */
        if (static_cast<int32_t>(spec.kdfType) == -1) {
            logCriticalViaVft(
                logVftHolder, reinterpret_cast<longlong *>(&scratch),
                "Unknown footer kdf type",
                reinterpret_cast<undefined8 *>(&spec), param_4);
            uVar2 = 0;
        /* Ghidra 1134-1137: scrypt N/R/P == -1 → "Invalid footer scrypt
         * params" (chung LAB_140456acc/ae0/af5). */
        } else if (static_cast<longlong>(spec.scryptN) == -1 ||
                   static_cast<longlong>(spec.scryptR) == -1 ||
                   static_cast<longlong>(spec.scryptP) == -1) {
            logCriticalViaVft(
                logVftHolder, reinterpret_cast<longlong *>(&scratch),
                "Invalid footer scrypt params",
                reinterpret_cast<undefined8 *>(&spec), param_4);
            uVar2 = 0;
        /* Ghidra 1138-1143: km_blob.size > 0x800 → "Invalid keymaster blob
         * size: %x" → LAB_140456ae0/af5. */
        } else if (spec.keymasterBlob.size > 0x800) {
            logCriticalViaVft(
                logVftHolder, reinterpret_cast<longlong *>(&scratch),
                "Invalid keymaster blob size: %x",
                reinterpret_cast<undefined8 *>(spec.keymasterBlob.size),
                param_4);
            uVar2 = 0;
        /* Ghidra 1145-1149: keyBlob.size phải 16-aligned + ≤ 0x30 (role
         * REA: "keysize <= 0x30") — khác → "Invalid footer key size: %x". */
        } else if ((spec.keyBlob.size & 0xF) != 0 ||
                   spec.keyBlob.size > 0x30) {
            logCriticalViaVft(
                logVftHolder, reinterpret_cast<longlong *>(&scratch),
                "Invalid footer key size: %x",
                reinterpret_cast<undefined8 *>(spec.keyBlob.size), param_4);
            uVar2 = 0;
        } else {
            /* Ghidra 1151-1158: init cryptoTypeName = {word0 0, word1 0,
             * size 0, cap 0xF} + dead stores fieldA50/uStackA48/fieldA40
             * = 0. pvVar13 (1153) = register giữ cap 0xF. */
            cryptoTypeName.u.heap_ptr = nullptr;
            memset(&cryptoTypeName.u.inline_buf[8], 0, 8);
            cryptoTypeName.size = 0;
            pvVar13 = reinterpret_cast<void *>(0xF);
            cryptoTypeName.capacity = 0xF;
            fieldA50 = 0;
            uStackA48 = 0;
            fieldA40 = 0;

            /* Ghidra 1159: memset footerBuf 0x930 (re-clear trước memcpy
             * lần 3). */
            memset(footerBuf, 0, 0x930);

            /* Ghidra 1160-1168: if (size < 0x930) — CHẾT (1032 đã check):
             * qCritical "Crypto footer too small" lần 3 → uVar2 = 0. */
            if (static_cast<ulonglong>(footerBlob->size) < 0x930) {
                logCriticalViaVft(
                    logVftHolder, reinterpret_cast<longlong *>(&scratch),
                    "Crypto footer too small: %zu bytes, expected %zu bytes",
                    reinterpret_cast<undefined8 *>(footerBlob->size),
                    reinterpret_cast<undefined8 *>(0x930));
                uVar2 = 0;
            } else {
                /* Ghidra 1170-1173: SSO data + memcpy 0x930 lần 3. */
                const unsigned char *data3 = reinterpret_cast<
                    const unsigned char *>(msvcStringData(footerBlob));
                memcpy(footerBuf, data3, 0x930);

                /* Ghidra 1174: name len = strnlen(crypto_type_name, 0x40) —
                 * local_954 = footerBuf + 0x24 (structs.h §2). */
                const char *nameData =
                    reinterpret_cast<const char *>(footerBuf) + 0x24;
                size_t nameLen = strnlen(nameData, 0x40);

                /* Ghidra 1175: FUN_140481480(scratch, name, nameLen) —
                 * zero 4 word + assign → return dst = &scratch. */
                undefined8 *rec = FUN_140481480(
                    reinterpret_cast<undefined8 *>(&scratch),
                    nameData, nameLen);

                /* Ghidra 1176-1186: move raw word scratch → cryptoTypeName
                 * (word0/1 ← rec[0]/[1]; size/cap qua pvVar8/pvVar13) +
                 * reset scratch {word2 0, word3 0xF, byte0 0}. Guard
                 * `&local_a70 != ppvVar6` = LUÔN true (return = dst =
                 * &scratch ≠ &cryptoTypeName). KHÔNG free dst (mới init
                 * 1151-1158). */
                if (reinterpret_cast<undefined8 *>(&cryptoTypeName) != rec) {
                    undefined8 *dst =
                        reinterpret_cast<undefined8 *>(&cryptoTypeName);
                    dst[0] = rec[0];
                    dst[1] = rec[1];
                    void *pvVar8 = reinterpret_cast<void *>(rec[2]);
                    pvVar13 = reinterpret_cast<void *>(rec[3]);
                    rec[2] = 0;
                    rec[3] = 0xF;
                    *reinterpret_cast<unsigned char *>(rec) = 0;
                    dst[2] = reinterpret_cast<ulonglong>(pvVar8);
                    dst[3] = reinterpret_cast<ulonglong>(pvVar13);
                }

                /* Ghidra 1187-1196: free block scratch — CHẾT runtime (cap
                 * đã reset 0xF tại 1182); giữ trung thành qua helper
                 * (precedent 4560a0 Ghidra 730-739). */
                freeMsvcStringField(scratch.u.heap_ptr, scratch.capacity);

                /* Ghidra 1197-1199: dead stores — mirror triple 4560a0
                 * {fsSize +0x18, field0xC0 +0xC0, flags +0xC}. */
                fieldA50 = *reinterpret_cast<ulonglong *>(footerBuf + 0x18);
                uStackA48 = *reinterpret_cast<ulonglong *>(footerBuf + 0xC0);
                fieldA40 = static_cast<ulonglong>(
                    *reinterpret_cast<uint32_t *>(footerBuf + 0xC));

                /* Ghidra 1200-1208: fs_size (+0x18) < encrypted_upto
                 * (+0xC0) → qCritical "Mismatch in footer encrypted_upto
                 * and fs_size: %x / %x" (args +0xC0 / +0x18) → uVar2 = 0. */
                if (*reinterpret_cast<ulonglong *>(footerBuf + 0x18) <
                    *reinterpret_cast<ulonglong *>(footerBuf + 0xC0)) {
                    logCriticalViaVft(
                        logVftHolder, reinterpret_cast<longlong *>(&scratch),
                        "Mismatch in footer encrypted_upto and fs_size: %x / %x",
                        reinterpret_cast<undefined8 *>(
                            *reinterpret_cast<ulonglong *>(footerBuf + 0xC0)),
                        reinterpret_cast<undefined8 *>(
                            *reinterpret_cast<ulonglong *>(footerBuf + 0x18)));
                    uVar2 = 0;
                } else if (cryptoTypeName.size < 0x40) {
                    /* Ghidra 1209-1211: pvVar8 = name len < 0x40 → OK. */
                    uVar2 = 1;
                } else {
                    /* Ghidra 1212-1219: name len ≥ 0x40 (không NUL kết thúc
                     * trong field 64 byte) → qCritical (args dead
                     * local_8b8/local_960) → uVar2 = 0. */
                    logCriticalViaVft(
                        logVftHolder, reinterpret_cast<longlong *>(&scratch),
                        "Invalid footer crypto type name length",
                        reinterpret_cast<undefined8 *>(
                            *reinterpret_cast<ulonglong *>(footerBuf + 0xC0)),
                        reinterpret_cast<undefined8 *>(
                            *reinterpret_cast<ulonglong *>(footerBuf + 0x18)));
                    uVar2 = 0;
                }
            }
        }
    }

    /* ---- cleanup (Ghidra 1221-1266) — mọi path rơi vào đây ---- */

    /* Ghidra 1221-1230: free heap cryptoTypeName — cap = pvVar13 (shape =
     * freeMsvcStringField: guard 0xF + big-path 0xFFF/0x1F + delete). */
    freeMsvcStringField(cryptoTypeName.u.heap_ptr,
                        reinterpret_cast<ulonglong>(pvVar13));

    /* Ghidra 1232-1241: free + reset keyBlob. */
    freeMsvcStringField(spec.keyBlob.u.heap_ptr, spec.keyBlob.capacity);
    resetMsvcStringField(&spec.keyBlob.u.heap_ptr, &spec.keyBlob.size,
                        &spec.keyBlob.capacity);

    /* Ghidra 1242-1251: free + reset storedScryptedKey. */
    freeMsvcStringField(spec.storedScryptedKey.u.heap_ptr,
                       spec.storedScryptedKey.capacity);
    resetMsvcStringField(&spec.storedScryptedKey.u.heap_ptr,
                        &spec.storedScryptedKey.size,
                        &spec.storedScryptedKey.capacity);

    /* Ghidra 1252-1265: free + reset keymasterBlob. */
    freeMsvcStringField(spec.keymasterBlob.u.heap_ptr,
                       spec.keymasterBlob.capacity);
    resetMsvcStringField(&spec.keymasterBlob.u.heap_ptr,
                        &spec.keymasterBlob.size,
                        &spec.keymasterBlob.capacity);

    /* Ghidra 1266: FUN_1403eb050(&local_a10) — free + reset salt string
     * (record = arg + 0x18 = &spec.salt; ext helper exe.c:637145-637166). */
    FUN_1403eb050(reinterpret_cast<longlong *>(
        reinterpret_cast<char *>(&spec) + 8));

    /* Ghidra 1267: return uVar2 (0 = fail, 1 = OK). */
    return uVar2;

    /* Ghidra 1081-1086 LAB_140456789: qCritical "Unknown footer crypt
     * type" (args dead plVar3/param_4) → return logger & ~0xFF. Ghidra đặt
     * label TRONG dead if-block; C++ hoist ra function-level sau return
     * chính — xem UNKNOWN (7). */
unknownCryptType:
    return logCriticalViaVftRet(
               logVftHolder, reinterpret_cast<longlong *>(&scratch),
               "Unknown footer crypt type",
               reinterpret_cast<undefined8 *>(0), param_4)
        & 0xFFFFFFFFFFFFFF00ULL;
}

/* ==========================================================================
 * MSVC STL / string_view COMDAT cluster (0x140456c20..0x140457240 + 2 FID)
 * INFERRED: linker MSVC v143 fold các instantiation COMDAT của
 *   `std::vector<std::unique_ptr<T>>` (2 cặp A/B song song cho 2 kiểu T
 *   polymorphic với scalar-deleting dtor tại vftable slot [0]) +
 *   `std::basic_string_view::_Xran` + 2 `std::allocator<Ptr>::deallocate`
 *   vào đuôi dải VA của unit CFullDisk.cpp.
 *   Cross-module callers (exe.c / src/04):
 *     - FUN_1404571e0 / FUN_140457240 được gọi bởi
 *       qunlocking::CAndroidDecryptKinibiTee::initialize (src/04:247/267/286
 *       & 1138) để push_back(unique_ptr&&) các trustlet polymorphic vào 2
 *       vector thành viên tại `this + 0x40` (gatekeeper) và `this + 0x28`
 *       (keymaster) — linker COMDAT-fold về dải địa chỉ này.
 *     - FUN_1404571c0 được gọi xuyên các TEE unit (src/03..06) cho bounds
 *       check `string_view` (`"invalid string_view position"`).
 * ========================================================================== */

/* ---- forward declarations cho _Xlength helpers gọi từ _Emplace_reallocate ---- */
void throwUniquePtrVecTooLongA(void);   /* FUN_140457180 */
void throwUniquePtrVecTooLongB(void);   /* FUN_1404571a0 */

/* [VA: 0x140456c20 | MOBILeditForensic.exe.c:718744 | FUN_140456c20]
 * Reconstructed: destroyUniquePtrRangeA
 *                (INFERRED — MSVC `std::_Destroy_range` cho
 *                 `std::vector<std::unique_ptr<T_A>>`: duyệt `[first, last)`,
 *                 nếu raw pointer `*it != nullptr` thì gọi virtual scalar-
 *                 deleting destructor `(*vft[0])(ptr, 1)`)
 * Original unit: CFullDisk.cpp (INFERRED — §4.2 dải VA COMDAT fold; không có
 *                direct caller trong exe.c — cặp đôi với FUN_140456c60)
 * Ghidra 1271-1283: for (; first != last; ++first) { ptr = *first;
 *                   if (ptr) (**ptr)(ptr, 1); }
 */
void destroyUniquePtrRangeA(longlong *first, longlong *last)
{
    for (; first != last; first = first + 1) {
        undefined8 *ptr = reinterpret_cast<undefined8 *>(*first);
        if (ptr != nullptr) {
            /* Ghidra 1279: (**(code **)*puVar1)(puVar1, 1) — vft slot [0]
             * scalar-deleting dtor (flags = 1: destruct + operator delete). */
            void (**vft)(undefined8 *, uint32_t) =
                *reinterpret_cast<void (***)(undefined8 *, uint32_t)>(ptr);
            (*vft)(ptr, 1);
        }
    }
}

/* [VA: 0x140456c60 | MOBILeditForensic.exe.c:718760 | FUN_140456c60]
 * Reconstructed: destroyUniquePtrRangeB
 *                (INFERRED — MSVC `std::_Destroy_range` instantiation thứ 2
 *                 cho `std::vector<std::unique_ptr<T_B>>`, thân hàm giống hệt
 *                 FUN_140456c20 nhưng chưa bị ICF gộp hoặc giữ tách theo type)
 * Original unit: CFullDisk.cpp (INFERRED — §4.2 dải VA COMDAT fold)
 * Ghidra 1286-1298: loop `[first, last)` → scalar-deleting dtor `(ptr, 1)`.
 */
void destroyUniquePtrRangeB(longlong *first, longlong *last)
{
    for (; first != last; first = first + 1) {
        undefined8 *ptr = reinterpret_cast<undefined8 *>(*first);
        if (ptr != nullptr) {
            void (**vft)(undefined8 *, uint32_t) =
                *reinterpret_cast<void (***)(undefined8 *, uint32_t)>(ptr);
            (*vft)(ptr, 1);
        }
    }
}

/* [VA: 0x140456ca0 | MOBILeditForensic.exe.c:718776 | FUN_140456ca0]
 * Reconstructed: emplaceReallocateUniquePtrVecA
 *                (INFERRED — MSVC `std::vector<std::unique_ptr<T_A>>::
 *                 _Emplace_reallocate<std::unique_ptr<T_A>>`: cấp phát mảng
 *                 8-byte pointer mới theo geometric growth 1.5x, move-construct
 *                 phần tử mới tại `wherePtr` bằng cách lấy `*valPtr` rồi
 *                 `*valPtr = 0`, move các phần tử cũ trước/sau `wherePtr`
 *                 (mỗi slot cũ set về 0), hủy các slot cũ còn khác null qua
 *                 scalar-deleting dtor `(*vft[0])(ptr, 1)` + giải phóng buffer
 *                 cũ với big-allocation alignment guard `> 0xFFF` / `0x1F`,
 *                 cập nhật `{begin, end, capEnd}` và trả về con trỏ slot vừa
 *                 chèn)
 * Original unit: CFullDisk.cpp (INFERRED — §4.2 dải VA COMDAT fold)
 * Evidence:      Caller FUN_1404571e0 (src/07:1564 — vector tại `this + 0x40`,
 *                được dùng bởi CAndroidDecryptKinibiTee::initialize cho
 *                `m_gatekeeperTrustlets`, src/04:267).
 * Ghidra 1301-1413 (1325-1328: `swi(3)` int3 padding artifact sau noreturn
 *                `FUN_140457180()`).
 */
undefined8 *emplaceReallocateUniquePtrVecA(longlong *vec,
                                           undefined8 *wherePtr,
                                           undefined8 *valPtr)
{
    const longlong oldBeginAddr = vec[0];
    const longlong insertIdx =
        (reinterpret_cast<longlong>(wherePtr) - oldBeginAddr) >> 3;
    const longlong oldSize = (vec[1] - oldBeginAddr) >> 3;

    /* Ghidra 1324-1329: max_size() == 0x1FFFFFFFFFFFFFFF (2^61 - 1 elements
     * × 8 B) → gọi _Xlength() noreturn; `swi(3)` phía sau là int3 padding
     * của MSVC sau call noreturn. */
    if (oldSize == 0x1FFFFFFFFFFFFFFFLL) {
        throwUniquePtrVecTooLongA();             /* FUN_140457180 (noreturn) */
        return nullptr;
    }

    const ulonglong newSize = static_cast<ulonglong>(oldSize + 1);
    const ulonglong oldCap =
        static_cast<ulonglong>((vec[2] - oldBeginAddr) >> 3);

    /* Ghidra 1332-1342: _Calculate_growth — geometric 1.5x, clamp max_size;
     * vượt giới hạn tại 1332 hoặc 1342 nhảy tới FUN_1400eab20 (noreturn). */
    if (0x1FFFFFFFFFFFFFFFULL - (oldCap >> 1) < oldCap) {
        /* WARNING: Subroutine does not return */
        FUN_1400eab20();
    }
    const ulonglong grownCap = (oldCap >> 1) + oldCap;
    ulonglong newCap = newSize;
    if (newSize <= grownCap)
        newCap = grownCap;
    if (0x1FFFFFFFFFFFFFFFULL < newCap) {
        /* WARNING: Subroutine does not return */
        FUN_1400eab20();
    }

    /* Ghidra 1343-1356: std::_Allocate<16> cho `newCap * 8` byte — `< 0x1000`
     * gọi thẳng operator new; `>= 0x1000` cấp phát `+ 0x27` rồi căn chỉnh
     * 32-byte `& ~0x1F`, lưu raw pointer tại `newBuf[-1]`. */
    const ulonglong allocBytes = newCap * 8;
    undefined8 *newBuf;
    if (allocBytes == 0) {
        newBuf = nullptr;
    } else if (allocBytes < 0x1000) {
        newBuf = static_cast<undefined8 *>(
            FUN_140e361a4(static_cast<size_t>(allocBytes)));
    } else {
        if (allocBytes + 0x27 <= allocBytes) {
            /* WARNING: Subroutine does not return */
            FUN_1400eab20();
        }
        const uintptr_t raw = reinterpret_cast<uintptr_t>(
            FUN_140e361a4(static_cast<size_t>(allocBytes + 0x27)));
        if (raw == 0) {
            /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
        }
        newBuf = reinterpret_cast<undefined8 *>(
            (raw + 0x27ULL) & ~static_cast< uintptr_t >(0x1F));
        newBuf[-1] = static_cast<undefined8>(raw);
    }

    /* Ghidra 1357-1359: construct unique_ptr mới tại `newBuf[insertIdx]` bằng
     * move từ `*valPtr` (release nguồn về 0). */
    undefined8 movedVal = *valPtr;
    *valPtr = 0;
    newBuf[insertIdx] = movedVal;

    /* Ghidra 1360-1388: _Uninitialized_move các unique_ptr cũ sang `newBuf`.
     * Nhánh fast-path khi `wherePtr == oldEnd` (push_back), ngược lại chia 2
     * đoạn `[oldBegin, wherePtr)` và `[wherePtr, oldEnd)` tại `insertIdx+1`. */
    undefined8 *oldEnd = reinterpret_cast<undefined8 *>(vec[1]);
    undefined8 *srcIt = reinterpret_cast<undefined8 *>(vec[0]);
    undefined8 *dstIt = newBuf;
    if (wherePtr == oldEnd) {
        for (; srcIt != oldEnd; srcIt = srcIt + 1) {
            movedVal = *srcIt;
            *srcIt = 0;
            *dstIt = movedVal;
            dstIt = dstIt + 1;
        }
    } else {
        for (; srcIt != wherePtr; srcIt = srcIt + 1) {
            movedVal = *srcIt;
            *srcIt = 0;
            *dstIt = movedVal;
            dstIt = dstIt + 1;
        }
        oldEnd = reinterpret_cast<undefined8 *>(vec[1]);
        if (wherePtr != oldEnd) {
            const longlong byteDelta =
                insertIdx * 8 - reinterpret_cast<longlong>(wherePtr);
            undefined8 *tailIt = wherePtr;
            do {
                movedVal = *tailIt;
                *tailIt = 0;
                *reinterpret_cast<undefined8 *>(
                    reinterpret_cast<char *>(newBuf) + byteDelta + 8 +
                    reinterpret_cast<longlong>(tailIt)) = movedVal;
                tailIt = tailIt + 1;
            } while (tailIt != oldEnd);
        }
    }

    /* Ghidra 1389-1408: _Change_array — _Destroy_range trên buffer cũ (mọi
     * slot đã move đều = 0 nên nhánh if (ptr) thực tế không bắn, nhưng MSVC
     * vẫn emit loop dtor cho unique_ptr) + deallocate buffer cũ (big-path
     * guard `(capBytes & ~7) > 0xFFF`, gap `<= 0x1F`). */
    longlong *delIt = reinterpret_cast<longlong *>(vec[0]);
    if (delIt != nullptr) {
        longlong *delEnd = reinterpret_cast<longlong *>(vec[1]);
        for (; delIt != delEnd; delIt = delIt + 1) {
            undefined8 *ptr = reinterpret_cast<undefined8 *>(*delIt);
            if (ptr != nullptr) {
                void (**vft)(undefined8 *, uint32_t) =
                    *reinterpret_cast<void (***)(undefined8 *, uint32_t)>(ptr);
                (*vft)(ptr, 1);
            }
        }
        void *oldBlock = reinterpret_cast<void *>(vec[0]);
        void *rawToFree = oldBlock;
        const ulonglong oldCapBytesAligned =
            static_cast<ulonglong>(vec[2] - reinterpret_cast<longlong>(oldBlock))
            & 0xFFFFFFFFFFFFFFF8ULL;
        if (0xFFFULL < oldCapBytesAligned) {
            rawToFree = *reinterpret_cast<void **>(
                reinterpret_cast<char *>(oldBlock) - 8);
            const ulonglong gap = static_cast<ulonglong>(
                reinterpret_cast<longlong>(oldBlock) +
                (-8 - reinterpret_cast<longlong>(rawToFree)));
            if (0x1FULL < gap) {
                /* WARNING: Subroutine does not return */
                _invalid_parameter_noinfo_noreturn();
            }
        }
        thunk_FUN_140e3676c(rawToFree);
    }

    /* Ghidra 1409-1412: gán `{begin, end, capEnd}` mới và trả iterator. */
    vec[0] = reinterpret_cast<longlong>(newBuf);
    vec[1] = reinterpret_cast<longlong>(newBuf + newSize);
    vec[2] = reinterpret_cast<longlong>(newBuf + newCap);
    return newBuf + insertIdx;
}

/* [VA: 0x140456ef0 | MOBILeditForensic.exe.c:718892 | FUN_140456ef0]
 * Reconstructed: emplaceReallocateUniquePtrVecB
 *                (INFERRED — MSVC `std::vector<std::unique_ptr<T_B>>::
 *                 _Emplace_reallocate<std::unique_ptr<T_B>>`: twin 1:1 của
 *                 FUN_140456ca0 cho vector thứ 2, chỉ khác gọi
 *                 FUN_1404571a0 khi vượt `max_size()`)
 * Original unit: CFullDisk.cpp (INFERRED — §4.2 dải VA COMDAT fold)
 * Evidence:      Caller FUN_140457240 (src/07:1592 — vector tại `this + 0x28`,
 *                được dùng bởi CAndroidDecryptKinibiTee::initialize cho
 *                `m_keymasterTrustlets`, src/04:247/286/1138).
 * Ghidra 1416-1528 (1440-1443: `swi(3)` int3 padding artifact sau noreturn
 *                `FUN_1404571a0()`).
 */
undefined8 *emplaceReallocateUniquePtrVecB(longlong *vec,
                                           undefined8 *wherePtr,
                                           undefined8 *valPtr)
{
    const longlong oldBeginAddr = vec[0];
    const longlong insertIdx =
        (reinterpret_cast<longlong>(wherePtr) - oldBeginAddr) >> 3;
    const longlong oldSize = (vec[1] - oldBeginAddr) >> 3;

    /* Ghidra 1439-1444: max_size() guard → FUN_1404571a0() noreturn. */
    if (oldSize == 0x1FFFFFFFFFFFFFFFLL) {
        throwUniquePtrVecTooLongB();             /* FUN_1404571a0 (noreturn) */
        return nullptr;
    }

    const ulonglong newSize = static_cast<ulonglong>(oldSize + 1);
    const ulonglong oldCap =
        static_cast<ulonglong>((vec[2] - oldBeginAddr) >> 3);

    /* Ghidra 1447-1457: _Calculate_growth 1.5x + overflow guard. */
    if (0x1FFFFFFFFFFFFFFFULL - (oldCap >> 1) < oldCap) {
        /* WARNING: Subroutine does not return */
        FUN_1400eab20();
    }
    const ulonglong grownCap = (oldCap >> 1) + oldCap;
    ulonglong newCap = newSize;
    if (newSize <= grownCap)
        newCap = grownCap;
    if (0x1FFFFFFFFFFFFFFFULL < newCap) {
        /* WARNING: Subroutine does not return */
        FUN_1400eab20();
    }

    /* Ghidra 1458-1471: std::_Allocate<16> cho `newCap * 8` byte. */
    const ulonglong allocBytes = newCap * 8;
    undefined8 *newBuf;
    if (allocBytes == 0) {
        newBuf = nullptr;
    } else if (allocBytes < 0x1000) {
        newBuf = static_cast<undefined8 *>(
            FUN_140e361a4(static_cast<size_t>(allocBytes)));
    } else {
        if (allocBytes + 0x27 <= allocBytes) {
            /* WARNING: Subroutine does not return */
            FUN_1400eab20();
        }
        const uintptr_t raw = reinterpret_cast<uintptr_t>(
            FUN_140e361a4(static_cast<size_t>(allocBytes + 0x27)));
        if (raw == 0) {
            /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
        }
        newBuf = reinterpret_cast<undefined8 *>(
            (raw + 0x27ULL) & ~static_cast< uintptr_t >(0x1F));
        newBuf[-1] = static_cast<undefined8>(raw);
    }

    /* Ghidra 1472-1474: move-construct phần tử mới tại `newBuf[insertIdx]`. */
    undefined8 movedVal = *valPtr;
    *valPtr = 0;
    newBuf[insertIdx] = movedVal;

    /* Ghidra 1475-1503: move các unique_ptr cũ sang `newBuf`. */
    undefined8 *oldEnd = reinterpret_cast<undefined8 *>(vec[1]);
    undefined8 *srcIt = reinterpret_cast<undefined8 *>(vec[0]);
    undefined8 *dstIt = newBuf;
    if (wherePtr == oldEnd) {
        for (; srcIt != oldEnd; srcIt = srcIt + 1) {
            movedVal = *srcIt;
            *srcIt = 0;
            *dstIt = movedVal;
            dstIt = dstIt + 1;
        }
    } else {
        for (; srcIt != wherePtr; srcIt = srcIt + 1) {
            movedVal = *srcIt;
            *srcIt = 0;
            *dstIt = movedVal;
            dstIt = dstIt + 1;
        }
        oldEnd = reinterpret_cast<undefined8 *>(vec[1]);
        if (wherePtr != oldEnd) {
            const longlong byteDelta =
                insertIdx * 8 - reinterpret_cast<longlong>(wherePtr);
            undefined8 *tailIt = wherePtr;
            do {
                movedVal = *tailIt;
                *tailIt = 0;
                *reinterpret_cast<undefined8 *>(
                    reinterpret_cast<char *>(newBuf) + byteDelta + 8 +
                    reinterpret_cast<longlong>(tailIt)) = movedVal;
                tailIt = tailIt + 1;
            } while (tailIt != oldEnd);
        }
    }

    /* Ghidra 1504-1523: _Destroy_range + big-aligned deallocate buffer cũ. */
    longlong *delIt = reinterpret_cast<longlong *>(vec[0]);
    if (delIt != nullptr) {
        longlong *delEnd = reinterpret_cast<longlong *>(vec[1]);
        for (; delIt != delEnd; delIt = delIt + 1) {
            undefined8 *ptr = reinterpret_cast<undefined8 *>(*delIt);
            if (ptr != nullptr) {
                void (**vft)(undefined8 *, uint32_t) =
                    *reinterpret_cast<void (***)(undefined8 *, uint32_t)>(ptr);
                (*vft)(ptr, 1);
            }
        }
        void *oldBlock = reinterpret_cast<void *>(vec[0]);
        void *rawToFree = oldBlock;
        const ulonglong oldCapBytesAligned =
            static_cast<ulonglong>(vec[2] - reinterpret_cast<longlong>(oldBlock))
            & 0xFFFFFFFFFFFFFFF8ULL;
        if (0xFFFULL < oldCapBytesAligned) {
            rawToFree = *reinterpret_cast<void **>(
                reinterpret_cast<char *>(oldBlock) - 8);
            const ulonglong gap = static_cast<ulonglong>(
                reinterpret_cast<longlong>(oldBlock) +
                (-8 - reinterpret_cast<longlong>(rawToFree)));
            if (0x1FULL < gap) {
                /* WARNING: Subroutine does not return */
                _invalid_parameter_noinfo_noreturn();
            }
        }
        thunk_FUN_140e3676c(rawToFree);
    }

    /* Ghidra 1524-1527: cập nhật `{begin, end, capEnd}` và trả về slot. */
    vec[0] = reinterpret_cast<longlong>(newBuf);
    vec[1] = reinterpret_cast<longlong>(newBuf + newSize);
    vec[2] = reinterpret_cast<longlong>(newBuf + newCap);
    return newBuf + insertIdx;
}

/* [VA: 0x140457180 | MOBILeditForensic.exe.c:719008 | FUN_140457180]
 * Reconstructed: throwUniquePtrVecTooLongA
 *                (INFERRED — MSVC `std::vector<std::unique_ptr<T_A>>::_Xlength`:
 *                 static noreturn helper ném `std::_Xlength_error("vector too long")`)
 * Original unit: CFullDisk.cpp (INFERRED — §4.2 dải VA COMDAT fold)
 * Evidence:      Caller FUN_140456ca0 (src/07:1325).
 * Ghidra 1531-1536: std::_Xlength_error("vector too long") (noreturn).
 */
void throwUniquePtrVecTooLongA(void)
{
    /* WARNING: Subroutine does not return */
    std::_Xlength_error("vector too long");
}

/* [VA: 0x1404571a0 | MOBILeditForensic.exe.c:719017 | FUN_1404571a0]
 * Reconstructed: throwUniquePtrVecTooLongB
 *                (INFERRED — MSVC `std::vector<std::unique_ptr<T_B>>::_Xlength`:
 *                 static noreturn helper thứ 2 ném `std::_Xlength_error("vector too long")`)
 * Original unit: CFullDisk.cpp (INFERRED — §4.2 dải VA COMDAT fold)
 * Evidence:      Caller FUN_140456ef0 (src/07:1440).
 * Ghidra 1539-1544: std::_Xlength_error("vector too long") (noreturn).
 */
void throwUniquePtrVecTooLongB(void)
{
    /* WARNING: Subroutine does not return */
    std::_Xlength_error("vector too long");
}

/* [VA: 0x1404571c0 | MOBILeditForensic.exe.c:719026 | FUN_1404571c0]
 * Reconstructed: throwInvalidStringViewPosition
 *                (INFERRED — MSVC `std::basic_string_view<...>::_Xran` /
 *                 `_Check_offset` noreturn throw helper:
 *                 `std::_Xout_of_range("invalid string_view position")`)
 * Original unit: CFullDisk.cpp (INFERRED — §4.2 dải VA COMDAT fold; được gọi
 *                xuyên các TEE unit src/03..06 khi `substr` vượt `size()`)
 * Ghidra 1547-1552: std::_Xout_of_range("invalid string_view position").
 */
void throwInvalidStringViewPosition(void)
{
    /* WARNING: Subroutine does not return */
    std::_Xout_of_range("invalid string_view position");
}

/* [VA: 0x1404571e0 | MOBILeditForensic.exe.c:719035 | FUN_1404571e0]
 * Reconstructed: pushUniquePtrAtOffset40
 *                (INFERRED — wrapper thành viên push_back + hủy tạm rvalue
 *                 `std::unique_ptr<T_A>` vào `std::vector<std::unique_ptr<T_A>>`
 *                 tại `self + 0x40` (`_Myfirst` +0x40, `_Mylast` +0x48,
 *                 `_Myend` +0x50): nếu `_Mylast == _Myend` gọi
 *                 `_Emplace_reallocate` FUN_140456ca0, ngược lại move-construct
 *                 in-place (`*end = *uptr; *uptr = 0; end += 8`), sau đó chạy
 *                 `~unique_ptr` trên `uptr` — nếu `*uptr != nullptr` thì tail-call
 *                 scalar-deleting dtor `(*vft[0])(ptr, 1)`)
 * Original unit: CFullDisk.cpp (INFERRED — §4.2 dải VA COMDAT fold; cross-unit
 *                caller chứng kiến tại src/04:267
 *                `CAndroidDecryptKinibiTee::initialize` cho
 *                `m_gatekeeperTrustlets` @ `+0x40`)
 * Ghidra 1555-1580.
 */
void pushUniquePtrAtOffset40(longlong self, longlong *uptr)
{
    longlong *endPtr = *reinterpret_cast<longlong **>(self + 0x48);
    if (endPtr == *reinterpret_cast<longlong **>(self + 0x50)) {
        emplaceReallocateUniquePtrVecA(
            reinterpret_cast<longlong *>(self + 0x40),
            reinterpret_cast<undefined8 *>(endPtr),
            reinterpret_cast<undefined8 *>(uptr));
    } else {
        const longlong raw = *uptr;
        *uptr = 0;
        *endPtr = raw;
        *reinterpret_cast<longlong *>(self + 0x48) =
            *reinterpret_cast<longlong *>(self + 0x48) + 8;
    }

    /* Ghidra 1572-1579: ~unique_ptr() của tham số tạm (by-value / rvalue slot)
     * — thông thường `*uptr` đã = 0 sau khi move; nếu còn khác null thì hủy
     * qua scalar-deleting dtor slot [0]. */
    undefined8 *rem = reinterpret_cast<undefined8 *>(*uptr);
    if (rem != nullptr) {
        void (**vft)(undefined8 *, uint32_t) =
            *reinterpret_cast<void (***)(undefined8 *, uint32_t)>(rem);
        (*vft)(rem, 1);
    }
}

/* [VA: 0x140457240 | MOBILeditForensic.exe.c:719064 | FUN_140457240]
 * Reconstructed: pushUniquePtrAtOffset28
 *                (INFERRED — wrapper thành viên push_back + hủy tạm rvalue
 *                 `std::unique_ptr<T_B>` vào `std::vector<std::unique_ptr<T_B>>`
 *                 tại `self + 0x28` (`_Myfirst` +0x28, `_Mylast` +0x30,
 *                 `_Myend` +0x38): nếu `_Mylast == _Myend` gọi
 *                 `_Emplace_reallocate` FUN_140456ef0, ngược lại move-construct
 *                 in-place + `~unique_ptr` tail-call scalar-deleting dtor)
 * Original unit: CFullDisk.cpp (INFERRED — §4.2 dải VA COMDAT fold; cross-unit
 *                callers chứng kiến tại src/04:247/286/1138
 *                `CAndroidDecryptKinibiTee` cho `m_keymasterTrustlets` @ `+0x28`)
 * Ghidra 1583-1608.
 */
void pushUniquePtrAtOffset28(longlong self, longlong *uptr)
{
    longlong *endPtr = *reinterpret_cast<longlong **>(self + 0x30);
    if (endPtr == *reinterpret_cast<longlong **>(self + 0x38)) {
        emplaceReallocateUniquePtrVecB(
            reinterpret_cast<longlong *>(self + 0x28),
            reinterpret_cast<undefined8 *>(endPtr),
            reinterpret_cast<undefined8 *>(uptr));
    } else {
        const longlong raw = *uptr;
        *uptr = 0;
        *endPtr = raw;
        *reinterpret_cast<longlong *>(self + 0x30) =
            *reinterpret_cast<longlong *>(self + 0x30) + 8;
    }

    /* Ghidra 1600-1607: ~unique_ptr() cleanup trên slot truyền vào. */
    undefined8 *rem = reinterpret_cast<undefined8 *>(*uptr);
    if (rem != nullptr) {
        void (**vft)(undefined8 *, uint32_t) =
            *reinterpret_cast<void (***)(undefined8 *, uint32_t)>(rem);
        (*vft)(rem, 1);
    }
}

/* [FID Helper | MOBILeditForensic.exe.c:719093]
 * Reconstructed: deallocatePtrArrayA
 *                (INFERRED — Visual Studio 2019 Release FID library match:
 *                 `std::allocator<T*>::deallocate(T* const ptr, size_t count)`
 *                 với stride 8 byte; đặt tên riêng `deallocatePtrArrayA` để
 *                 không đụng độ FID helper thứ 2 tại 719136 trong cùng TU.
 *                 KHÔNG mang marker `[VA: ...]` — không tính vào 20 VA marker)
 * Original unit: CFullDisk.cpp (INFERRED — §4.2 COMDAT fold đuôi unit)
 * Ghidra 1610-1650: nếu `count * 8 > 0xFFF` thì đọc raw pointer tại `ptr - 8`,
 *                   kiểm tra alignment gap `<= 0x1F` (sai →
 *                   `_invalid_parameter_noinfo_noreturn`), rồi `operator delete`.
 */
void deallocatePtrArrayA(undefined8 /*allocThis*/, void *ptr, longlong count)
{
    void *rawToFree = ptr;
    if (0xFFFULL < static_cast<ulonglong>(count * 8)) {
        rawToFree = *reinterpret_cast<void **>(
            reinterpret_cast<char *>(ptr) - 8);
        const ulonglong gap = static_cast<ulonglong>(
            reinterpret_cast<longlong>(ptr) +
            (-8 - reinterpret_cast<longlong>(rawToFree)));
        if (0x1FULL < gap) {
            /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
        }
    }
    thunk_FUN_140e3676c(rawToFree);
}

/* [FID Helper | MOBILeditForensic.exe.c:719136]
 * Reconstructed: deallocatePtrArrayB
 *                (INFERRED — Visual Studio 2019 Release FID library match thứ 2:
 *                 `std::allocator<U*>::deallocate(U* const ptr, size_t count)`
 *                 với stride 8 byte; đặt tên riêng `deallocatePtrArrayB` để
 *                 tránh trùng symbol với `deallocatePtrArrayA` @719093.
 *                 KHÔNG mang marker `[VA: ...]` — không tính vào 20 VA marker)
 * Original unit: CFullDisk.cpp (INFERRED — §4.2 COMDAT fold đuôi unit)
 * Ghidra 1652-1692: cùng thân hàm big-allocation deallocate stride 8 byte.
 */
void deallocatePtrArrayB(undefined8 /*allocThis*/, void *ptr, longlong count)
{
    void *rawToFree = ptr;
    if (0xFFFULL < static_cast<ulonglong>(count * 8)) {
        rawToFree = *reinterpret_cast<void **>(
            reinterpret_cast<char *>(ptr) - 8);
        const ulonglong gap = static_cast<ulonglong>(
            reinterpret_cast<longlong>(ptr) +
            (-8 - reinterpret_cast<longlong>(rawToFree)));
        if (0x1FULL < gap) {
            /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
        }
    }
    thunk_FUN_140e3676c(rawToFree);
}

} // namespace filesystem_library
