/*
 * AndroidDecryptTrustlet.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\AndroidDecryptTrustlet.cpp
 * Nguồn tái tạo: ../src/06_tee_optee_trusty_rpmb_avb.c (4/256 hàm; 252 hàm còn
 *   lại thuộc AndroidDecryptFuchsiaTee / AndroidDecryptAvb /
 *   AndroidDecryptTrustyKeymaster / AndroidDecryptOpTeeRpmb).
 * Subsystem: Trustlet TEE — parse keymaster blob ("pkMblob") và unwrap
 *   HMAC/AES/RSA key material qua danh sách keymaster provider.
 * Style: xem STYLE_GUIDE.md.
 *
 * Mã QtMsgType trong các literal QMessageLogger: 2 = qWarning (toàn bộ 5 lời
 *   gọi tại đây, dòng 0x1b/0x33/0x47/0x51/0x5f = 27/51/71/81/95).
 * Bằng chứng layout: offset param_1/param_2 trong Ghidra pseudocode +
 *   cpp/include/qunlocking/android_decrypt_tee.h (vft slot map [2]+0x10,
 *   [3]+0x18) — tên lớp CAndroidDecryptTrustlet là INFERRED (không có alias
 *   trong structs.h §7).
 */

#include "../include/android_unlocking_structs.h"
#include <stdint.h>
#include <string.h>

/* ---- ext khai báo (hàm ngoài tập carved — MSVC CRT) ---- */
extern "C" __declspec(dllimport) void _invalid_parameter_noinfo_noreturn(void); /* ext: MSVC noreturn assert */
void *FUN_140e361a4(size_t size);             /* ext: operator new thunk */
void  FUN_140e3676c(void *block);             /* ext: operator delete thunk */
void  FUN_1404571c0(void);                    /* ext: MSVC length guard (noreturn) */

namespace qunlocking {

/* ============================================================================
 * Layout INFERRED (offset Ghidra param_1/param_2 — không có alias §7):
 *
 * TrustletBlobView  {data@+0x00, size@+0x08} — view blob, parseKeymasterBlobHeader
 *                    dịch view +8 byte khi magic "pkMblob" khớp.
 * TrustletKeymasterProvider {vftable@+0x00, enabled@+0x08} — phần tử vector
 *                    provider tại self+0x28/+0x30 (AES/RSA) và self+0x40/+0x48
 *                    (HMAC); vtbl slot +0x10 = unwrap HMAC/AES, +0x18 = unwrap
 *                    RSA (tên UNKNOWN — giữ vcall thô theo STYLE_GUIDE §5).
 * TrustletHmacParams / TrustletAesParams / TrustletRsaParams — struct tham số
 *                    của 3 hàm unwrap (offset theo Ghidra param_2).
 * ============================================================================ */

/* Keymaster blob view {data, size} — biến đổi tại chỗ khi header hợp lệ. */
struct TrustletBlobView {
    char    *data;   /* +0x00 */
    int64_t  size;   /* +0x08 */
};

/* INFERRED: keymaster provider handle — Ghidra: `*plVar8` (phần tử vector
 * provider). provider+0x00 = vftable; provider+0x08 = enabled flag (Ghidra:
 * `(char)plVar2[1] != '\0'`); vtbl slots +0x10/+0x18 theo FUN_140457340/590/680. */
struct TrustletKeymasterProvider {
    const void **vftable;   /* +0x00 */
    char         enabled;   /* +0x08 */
};

/* Tham số getGatekeeperHmacKey — Ghidra param_2 của FUN_140457340 (undefined8*):
 *   +0x00 data, +0x08 size (phải = 0x3a), +0x10/+0x30/+0x50 chuyển tiếp vào
 *   provider vcall, +0x70 out MsvcString (HMAC sig material, 32 byte). */
struct TrustletHmacParams {
    char          *data;             /* +0x00 */
    int64_t        size;             /* +0x08 */
    char          *field10;           /* +0x10 */
    char          *field30;           /* +0x30 */
    char          *field50;           /* +0x50 */
    MsvcStdString  hmacSigMaterial;  /* +0x70 */
};

/* Tham số getAesKeyMaterial — Ghidra param_2 của FUN_140457590 (longlong*):
 *   +0x00 blob data, +0x08 blob size, +0x60/+0x68 chuyển tiếp vào vcall. */
struct TrustletAesParams {
    char    *blobData;   /* +0x00 */
    int64_t  blobSize;   /* +0x08 */
    /* +0x10..+0x58 UNKNOWN */
    char    *field60;    /* +0x60 */
    char    *field68;    /* +0x68 */
};

/* Tham số getRsaKeyMaterial — Ghidra param_2 của FUN_140457680 (longlong*):
 *   +0x00 blob data, +0x08 blob size, +0x18 chuyển tiếp vào vcall. */
struct TrustletRsaParams {
    char    *blobData;   /* +0x00 */
    int64_t  blobSize;   /* +0x08 */
    char    *field18;     /* +0x18 */
};

/* INFERRED: lớp chủ của đơn vị này (tên theo unit; không có alias §7).
 * Layout từ Ghidra: param_1+0x28/+0x30 = begin/end vector provider AES/RSA,
 * param_1+0x40/+0x48 = begin/end vector provider HMAC; +0x00..+0x27 và
 * +0x38..+0x3F UNKNOWN (vftable/base subobject — có thể là CAndroidDecryptTee). */
class CAndroidDecryptTrustlet {
public:
    bool getGatekeeperHmacKey(TrustletHmacParams *params);            /* FUN_140457340 */
    bool getAesKeyMaterial(TrustletAesParams *params);                /* FUN_140457590 */
    bool getRsaKeyMaterial(TrustletRsaParams *params);                /* FUN_140457680 */
    static bool parseKeymasterBlobHeader(TrustletBlobView *view);     /* FUN_140457770 */

private:
    TrustletKeymasterProvider **m_keymasterProvidersBegin; /* +0x28 */
    TrustletKeymasterProvider **m_keymasterProvidersEnd;   /* +0x30 */
    /* +0x38..+0x3F UNKNOWN */
    TrustletKeymasterProvider **m_hmacProvidersBegin;       /* +0x40 */
    TrustletKeymasterProvider **m_hmacProvidersEnd;         /* +0x48 */
};

namespace {

/* ext: giải phóng block heap của MsvcString — Ghidra pattern: capacity > 0xF ⇒
 * nếu capacity+1 > 0xFFF thì free header word tại data-8 (kèm sanity check
 * 0x1F → _invalid_parameter_noinfo_noreturn), ngược lại free thẳng data
 * (cùng hình với freeMsvcStringBlock trong AndroidDecryptPlatform.cpp). */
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
            FUN_140e3676c(headerWord);
        }
        else {
            FUN_140e3676c(data);
        }
    }
}

} // namespace

/* ============================================================================
 * [VA: 0x140457340 | MOBILeditForensic.exe.c:719179 | FUN_140457340]
 * Reconstructed: qunlocking::CAndroidDecryptTrustlet::getGatekeeperHmacKey
 *   (slot [3] getGatekeeperHmacKey của CAndroidDecryptTee — INFERRED)
 * Original unit: AndroidDecryptTrustlet.cpp  (QMessageLogger lines 0x5f = 95
 *   "Failed getting HMAC sig material"; 0x51 = 81 "Invalid password_handle_t size: ")
 * Ghidra: size phải = 0x3a → memcpy 58 byte; lặp m_hmacProviders (+0x40..+0x48):
 *   provider enabled (+0x08) → vtbl[+0x10](provider, handle, p2+0x10, p2+0x30,
 *   p2+0x50); thắng → dựng MsvcString 32 byte từ handle[0x20..0x40) (block
 *   0x30, size 0x20, capacity 0x2f, NUL tại data[0x20]) rồi move-assign vào
 *   p2+0x70; hết provider → qWarning; size sai → qWarning + size.
 * ============================================================================ */
bool CAndroidDecryptTrustlet::getGatekeeperHmacKey(TrustletHmacParams *params)
{
    if (params->size == 0x3a) {
        char handle[0x3a];   /* Ghidra: local_48..local_10 — 58-byte handle blob */
        memcpy(handle, params->data, 0x3a);

        for (TrustletKeymasterProvider **it = m_hmacProvidersBegin;
             it != m_hmacProvidersEnd; ++it) {
            TrustletKeymasterProvider *provider = *it;
            if (provider->enabled == '\0')
                continue;

            /* vtbl slot +0x10 = [2] — Ghidra: (**(code **)(*plVar2 + 0x10))(...) */
            char (*slot)(TrustletKeymasterProvider *, const char *,
                         char *, char *, char *) =
                reinterpret_cast<char (*)(TrustletKeymasterProvider *, const char *,
                                          char *, char *, char *)>(
                    const_cast<void *>(provider->vftable[2]));
            if (slot(provider, handle, params->field10, params->field30,
                     params->field50) == '\0')
                continue;

            /* Kết quả = 32 byte handle[0x20..0x40): Ghidra cấp phát block 0x30
             * (FUN_140e361a4), word +0x08 = 0 (uStack_60), size = 0x20
             * (local_58), capacity = 0x2f (uStack_50), NUL tại data[0x20]. */
            MsvcStdString result;
            memset(result.u.inline_buf, 0, sizeof(result.u.inline_buf));
            result.u.heap_ptr = static_cast<char *>(FUN_140e361a4(0x30));
            result.size = 0x20;
            result.capacity = 0x2f;
            memmove(result.u.heap_ptr, handle + 0x20, 0x20);
            result.u.heap_ptr[0x20] = '\0';

            /* Move-assign vào params+0x70 — Ghidra: free block cũ khi
             * out->capacity > 0xF, copy 4 word, nguồn → {data & ~0xFF,
             * cap = 0xF} rồi nhánh free cuối là dead code. */
            MsvcStdString *out = &params->hmacSigMaterial;
            if (out != &result) {
                if (out->capacity > 0xF) {
                    freeMsvcStringHeapBlock(out);
                }
                out->u.heap_ptr = result.u.heap_ptr;
                memset(out->u.inline_buf, 0, 8);   /* +0x08 word = 0 (uStack_60) */
                out->size = result.size;
                out->capacity = result.capacity;
                result.u.heap_ptr = reinterpret_cast<char *>(
                    reinterpret_cast<uintptr_t>(result.u.heap_ptr) &
                    static_cast<uintptr_t>(~0xFF)); /* Ghidra: data &= ~0xff */
                result.capacity = 0xF;
            }
            if (result.capacity > 0xF) {   /* dead sau move (capacity == 0xF) */
                freeMsvcStringHeapBlock(&result);
            }
            return true;   /* Ghidra: CONCAT71(...,1) — bool true trong AL */
        }

        /* QMessageLogger — AndroidDecryptTrustlet.cpp:95 (QtMsgType 2) */
        qWarning() << "Failed getting HMAC sig material";
        return false;
    }

    /* QMessageLogger — AndroidDecryptTrustlet.cpp:81 (QtMsgType 2) */
    qWarning() << "Invalid password_handle_t size: " << params->size;
    return false;
}

/* ============================================================================
 * [VA: 0x140457590 | MOBILeditForensic.exe.c:719287 | FUN_140457590]
 * Reconstructed: qunlocking::CAndroidDecryptTrustlet::getAesKeyMaterial
 *   (slot [4] getAesKeyMaterial của CAndroidDecryptTee — INFERRED)
 * Original unit: AndroidDecryptTrustlet.cpp  (QMessageLogger line 0x33 = 51)
 * Ghidra: copy 16 byte {blob data, size} từ param_2 (local_28/lStack_20);
 *   FUN_140457770 parse header (nếu fail → trả false ngay); lặp
 *   m_keymasterProviders (+0x28..+0x30): provider enabled → vtbl[+0x10]
 *   (provider, &view, p2+0x60, p2+0x68) — view được RE-COPY mỗi vòng lặp
 *   (Ghidra: `local_28 = lVar6, lStack_20 = lVar3` trong điều kiện vòng lặp);
 *   hết provider → qWarning "Failed getting AES key material".
 * ============================================================================ */
bool CAndroidDecryptTrustlet::getAesKeyMaterial(TrustletAesParams *params)
{
    TrustletBlobView view;   /* Ghidra: local_28 / lStack_20 */
    view.data = params->blobData;
    view.size = params->blobSize;

    if (!parseKeymasterBlobHeader(&view))   /* FUN_140457770 */
        return false;

    for (TrustletKeymasterProvider **it = m_keymasterProvidersBegin;
         it != m_keymasterProvidersEnd; ++it) {
        TrustletKeymasterProvider *provider = *it;
        if (provider->enabled == '\0')
            continue;

        /* Ghidra: view được khôi phục về trạng thái sau-parse mỗi vòng lặp. */
        TrustletBlobView providerView = view;

        /* vtbl slot +0x10 = [2] */
        char (*slot)(TrustletKeymasterProvider *, TrustletBlobView *,
                     char *, char *) =
            reinterpret_cast<char (*)(TrustletKeymasterProvider *, TrustletBlobView *,
                                      char *, char *)>(
                const_cast<void *>(provider->vftable[2]));
        if (slot(provider, &providerView, params->field60, params->field68) != '\0')
            return true;   /* Ghidra: CONCAT71(...,1) */
    }

    /* QMessageLogger — AndroidDecryptTrustlet.cpp:51 (QtMsgType 2) */
    qWarning() << "Failed getting AES key material";
    return false;
}

/* ============================================================================
 * [VA: 0x140457680 | MOBILeditForensic.exe.c:719332 | FUN_140457680]
 * Reconstructed: qunlocking::CAndroidDecryptTrustlet::getRsaKeyMaterial
 *   (slot [5] getRsaKeyMaterial của CAndroidDecryptTee — INFERRED)
 * Original unit: AndroidDecryptTrustlet.cpp  (QMessageLogger line 0x47 = 71)
 * Ghidra: giống FUN_140457590 nhưng vtbl slot +0x18 ([3]) và tham số cuối là
 *   param_2+3 (+0x18); hết provider → qWarning "Failed getting RSA key material".
 * ============================================================================ */
bool CAndroidDecryptTrustlet::getRsaKeyMaterial(TrustletRsaParams *params)
{
    TrustletBlobView view;   /* Ghidra: local_28 / lStack_20 */
    view.data = params->blobData;
    view.size = params->blobSize;

    if (!parseKeymasterBlobHeader(&view))   /* FUN_140457770 */
        return false;

    for (TrustletKeymasterProvider **it = m_keymasterProvidersBegin;
         it != m_keymasterProvidersEnd; ++it) {
        TrustletKeymasterProvider *provider = *it;
        if (provider->enabled == '\0')
            continue;

        TrustletBlobView providerView = view;   /* Ghidra: re-copy mỗi vòng lặp */

        /* vtbl slot +0x18 = [3] */
        char (*slot)(TrustletKeymasterProvider *, TrustletBlobView *, char *) =
            reinterpret_cast<char (*)(TrustletKeymasterProvider *, TrustletBlobView *,
                                      char *)>(
                const_cast<void *>(provider->vftable[3]));
        if (slot(provider, &providerView, params->field18) != '\0')
            return true;   /* Ghidra: CONCAT71(...,1) */
    }

    /* QMessageLogger — AndroidDecryptTrustlet.cpp:71 (QtMsgType 2) */
    qWarning() << "Failed getting RSA key material";
    return false;
}

/* ============================================================================
 * [VA: 0x140457770 | MOBILeditForensic.exe.c:719377 | FUN_140457770]
 * Reconstructed: qunlocking::CAndroidDecryptTrustlet::parseKeymasterBlobHeader
 *   (INFERRED name — helper parse keymaster blob header)
 * Original unit: AndroidDecryptTrustlet.cpp  (QMessageLogger line 0x1b = 27)
 * Ghidra: size > 6 → magic int32@+0 == 0x624d4b70 ("pkMb" LE), ushort@+4 ==
 *   0x6f6c ("lo"), byte@+6 == 0x62 ('b') ⇒ "pkMblob"; keyMint byte@+7 > 1 →
 *   qWarning + false; size < 8 → FUN_1404571c0 (noreturn); view += 8 byte
 *   (size -= 8, saturating -1 khi size == 7 — dead sau guard). Return-value
 *   pattern CONCAT71(...,1) / `& 0xff..00` = bool trong AL: nhánh false duy
 *   nhất là keyMint không hợp lệ (các nhánh còn lại trả true — view giữ nguyên
 *   khi magic không khớp).
 * ============================================================================ */
bool CAndroidDecryptTrustlet::parseKeymasterBlobHeader(TrustletBlobView *view)
{
    if (static_cast<uint64_t>(view->size) > 6) {
        const unsigned char *p = reinterpret_cast<const unsigned char *>(view->data);

        /* Magic "pkMblob" — Ghidra: 3 kiểm tra lồng nhau (*piVar2, *(ushort*)(piVar2+1),
         * *(byte*)(piVar2+6)) rồi `if (iVar6 == 0)`. */
        const bool magicOk =
            (*reinterpret_cast<const int32_t *>(p) == 0x624d4b70) &&  /* "pkMb" */
            (*reinterpret_cast<const uint16_t *>(p + 4) == 0x6f6c) && /* "lo"   */
            (p[6] == 0x62);                                           /* 'b'    */

        if (magicOk) {
            if (p[7] > 1) {
                /* QMessageLogger — AndroidDecryptTrustlet.cpp:27 (QtMsgType 2) */
                qWarning() << "Keymaster keyblob has invalid keyMint value";
                return false;
            }
            if (static_cast<uint64_t>(view->size) < 8) {
                /* ext: FUN_1404571c0 — MSVC length guard, subroutine không trả về */
                FUN_1404571c0();
            }
            view->data = const_cast<char *>(reinterpret_cast<const char *>(p + 8));
            view->size -= 8;   /* Ghidra: saturating -1 khi size == 7 (dead sau guard) */
        }
    }
    return true;   /* Ghidra: CONCAT71((in_RAX >> 8), 1) — low byte = 1 */
}

} // namespace qunlocking
