/*
 * AndroidDecryptSoterTee.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\AndroidDecryptSoterTee.cpp
 * Nguồn tái tạo: ../src/05_tee_mtk_unisoc_soter_t6_trustos.c — 6 khối marker
 *   (dải VA 0x14045dc90..0x14045ec10):
 *   FUN_14045dc90, FUN_14045df50, FUN_14045e060, FUN_14045e310,
 *   FUN_14045e8f0, FUN_14045eb40.
 * Subsystem: MediaTek / Tencent Soter TEE (mtkInc / tee_06) — Keymaster
 *   Unwrapper: derive HUK master key từ platform data (double-hash salt tĩnh
 *   0x41cf2c10 + "mtkInc"/"tee_06"), decrypt Soter keymaster_key_blob
 *   (helper mode 3/4 FUN_1405db000/FUN_1405db950), extract AES key
 *   (0x20/0x10 B) + RSA key (tag 0x30000003/0x500000c8, OpenSSL BN_*).
 * Style: xem STYLE_GUIDE.md. Trung thành control flow + hằng số + literal;
 *   idiom Ghidra (QByteArray temp/copy, detach string, free heap temp,
 *   logger pair FUN_1400e1f80/FUN_140565240, vcall QTextStream) được fold
 *   theo §5 (RAII / qWarning / helper namespace ẩn).
 *
 * Mã QtMsgType trong các literal QMessageLogger: 2 = qWarning (toàn bộ 10
 *   literal của unit này đều type 2).
 * Literal file trong mọi QMessageLogger:
 *   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptSoterTee.cpp"
 *   ⇒ mọi hàm có logger thuộc unit này (STYLE_GUIDE §4.1). Dòng logger gốc:
 *   29 (0x1d), 49 (0x31), 75 (0x4b), 91 (0x5b), 98 (0x62), 107 (0x6b),
 *   113 (0x71), 122 (0x7a), 144 (0x90), 162 (0xa2).
 * Gán đơn vị (STYLE_GUIDE §4.1-§4.3): 10 literal Soter (.c dòng 39/122/206/
 *   253/353/394/429/447/560/617) trải trong FUN_14045dc90/df50/e060/e310/
 *   e8f0 ⇒ 5 hàm ấy thuộc unit này. FUN_14045eb40 (marker .c:725007) không
 *   có logger — caller duy nhất là FUN_14045e8f0 (.c:641) ⇒ gán Soter theo
 *   call cluster. FUN_14045ec30 (marker .c:725036, không logger) có caller
 *   duy nhất FUN_140461490 (.c:3056 — literal AndroidDecryptT6Tee.cpp) ⇒
 *   gán AndroidDecryptT6Tee.cpp, KHÔNG nằm trong file này.
 * Bang chứng layout: android_decrypt_tee.h (ANDROID_TEE_SOTER = 3, sizeof
 *   0x60 B; vft slot map) + android_unlocking_structs.h §1B EAndroidTeeType
 *   (Soter = mtkInc/tee_06) + precedent AndroidDecryptTrustedCoreTee.cpp
 *   (layout GkHmacParams +0x10/+0x30/+0x70/+0x90, freeMsvcStringHeapBlock,
 *   FUN_1405db000) + AndroidDecryptTrustlet.cpp (FUN_140457770 =
 *   parseKeymasterBlobHeader, .c:719377).
 *
 * Ghidra: `*(int*)(ba + 4)` / `*(int*)(ba->d + 4)` = QArrayData.size → viết
 *   `.size()` / `.isEmpty()`; QByteArray/QList/QString stand-in xem
 *   crypto_engine.h (không biên dịch — reconstruction source-level).
 */

#include "qunlocking/android_decrypt_tee.h"
#include "qunlocking/crypto_engine.h"

#include <stdint.h>
#include <string.h>

/* ---- ext khai báo (hàm ngoài tập carved — MSVC CRT / Qt5 / OpenSSL) ---- */

extern "C" __declspec(dllimport) void _invalid_parameter_noinfo_noreturn(void); /* ext: MSVC noreturn assert */
void  FUN_1404571c0(void);                    /* ext: MSVC length guard (noreturn) — 4571c0 */
void  FUN_140313790(void);                    /* ext: MSVC throw (noreturn) — 313790 */
void *FUN_140e361a4(size_t size);              /* ext: operator new */
void  thunk_FUN_140e3676c(void *block);        /* ext: operator delete */

/* ext: MsvcStdString reserve/resize n byte fill ch — Ghidra FUN_1403d2fd0
 * (AndroidDecrypt.cpp:32; idiom reserve→helper→resize tại 330-347). */
void FUN_1403d2fd0(MsvcStdString *str, uint64_t reserveSize, char fill);

/* ext: decrypt helper mode 3 — Ghidra FUN_1405db000 (TrustedCoreTee.cpp:81
 * khai trả longlong*; Soter .c:74/.c:100 dùng return làm độ dài ghi ⇒
 * uint64_t). (mode, d1,n1, d2,n2, buf, bufSize, d3, flag) → số byte ghi. */
uint64_t FUN_1405db000(int mode, const char *d1, uint64_t n1, const char *d2,
                       uint64_t n2, char *buf, uint64_t bufSize,
                       const char *d3, int flag);

/* ext: decrypt helper mode 4 (nối 3 buffer vào buf) — Ghidra FUN_1405db950
 * (AndroidDecrypt.cpp:34; call-site Soter .c:98). */
uint64_t FUN_1405db950(int mode, const char *d1, uint64_t n1, const char *d2,
                       uint64_t n2, char *buf, uint64_t bufSize,
                       const char *d3, int flag);

/* ext: copy n byte → dst (trả dst) — Ghidra FUN_140295800 (TrustedCoreTee.cpp:56). */
longlong *FUN_140295800(longlong *dst, const void *src, size_t n);

/* ext: MsvcStdString copy-assign — Ghidra FUN_14030e920 (AndroidDecrypt.cpp:51). */
void FUN_14030e920(MsvcStdString *dst, const MsvcStdString *src);

/* ext: MsvcStdString ctor từ (data,len) — Ghidra FUN_1400ff800
 * (TrustedCoreTee.cpp:53; call-site Soter .c:475/.c:520). */
void *FUN_1400ff800(MsvcStdString *out, const void *data, size_t len);

/* ext: QByteArray::toStdString — precedent TrustedCoreTee.cpp:68 /
 * PhysicalCracker.cpp:185. Ghidra Soter (.c:489/.c:642) là member-call trả
 * MsvcStdString* rồi FUN_14030e920 assign ⇒ sret temp stack (INFERRED). */
MsvcStdString *QByteArray_toStdString(QByteArray *ba, MsvcStdString *out);

/* QCryptographicHash is provided by qt_ghidra_compat.h */

/* ext: OpenSSL BN — giữ nguyên tên. */
void  *BN_new(void);
void   BN_free(void *a);
void  *BN_bin2bn(const unsigned char *s, int len, void *ret);
int    BN_set_word(void *a, unsigned long w);

namespace qunlocking {

/* ============================================================================
 * Layout INFERRED (offset Ghidra param_1/param_2 — không có alias §7 riêng;
 * tên lớp CAndroidDecryptSoterTee theo unit, analog CAndroidDecryptTrustedCoreTee):
 *
 * SoterBlobView {data@+0x00, size@+0x08} — view keymaster blob đưa vào
 *   FUN_140457770 (parseKeymasterBlobHeader — Trustlet.cpp:298) +
 *   FUN_14045dc90 (param_3; .c:28/.c:36).
 * SoterTagNode — node cây tag keymaster blob (Ghidra e060:184-198,
 *   e310:358-372/404-418): +0x00 left, +0x04 key (uint32 tag), +0x08 child1
 *   (chỉ đọc tại init: node0 = rootObj[1] — vai trò UNKNOWN), +0x10 right,
 *   +0x19 terminal (char ≠ 0 ⇒ lá/hết nhánh).
 * SoterAesParams / SoterAesSearchCtx / SoterRsaParams / SoterGkHmacParams —
 *   struct tham số của 4 hàm vft (offset theo Ghidra param_2; GkHmacParams
 *   cùng layout TrustedCoreGkHmacParams nhưng copy header 0x19 B thay 0x11).
 * ============================================================================ */

/* Keymaster blob view {data, size} — size ≥ 0x5d mới decrypt (.c:36);
 * word int đầu == 1 ⇒ blob có header 0x15 B (.c:53). */
struct SoterBlobView {
    const uint8_t *data;   /* +0x00 */
    uint64_t       size;   /* +0x08 */
};

/* Standard MSVC x64 std::_Tree_node<std::pair<const uint32_t, ...>> layout:
 *   +0x00 left, +0x08 parent/root, +0x10 right, +0x18 color, +0x19 isNil, +0x1A..+0x1F pad, +0x20 key (uint32_t) */
struct SoterTagNode {
    SoterTagNode *left;     /* +0x00 */
    SoterTagNode *child08;  /* +0x08 — head->parent == root node */
    SoterTagNode *right;    /* +0x10 */
    char          color;    /* +0x18 */
    char          terminal; /* +0x19 — isNil (1 on sentinel) */
    char          pad1a[6]; /* +0x1A..+0x1F */
    uint32_t      key;      /* +0x20 — tag keymaster */
};

/* Tham số getAesKeyMaterial — Ghidra param_2 của FUN_14045e060 (longlong*):
 *   +0x00 blob data, +0x08 blob size (≠ 0), +0x58 field ≠ 0 (Ghidra 183),
 *   +0x60 cây tag (param_2[0xc]), +0x68 chuyển tiếp vào ctx (.c:218). */
struct SoterAesParams {
    const uint8_t *data;       /* +0x00 */
    uint64_t       size;       /* +0x08 */
    char           pad10[0x48];/* +0x10..+0x57 UNKNOWN */
    uint64_t       field58;    /* +0x58 — phải != 0 (Ghidra 183) */
    SoterTagNode   *tagTree;   /* +0x60 — param_2[0xc] */
    uint64_t       field68;    /* +0x68 — vào ctx (param_2+0xd, Ghidra 218) */
};

/* ctx FUN_14045db10 — Ghidra local_58..uStack_28 (.c:216-222):
 *   +0x00 địa chỉ union của string decrypted (local_58 = local_78),
 *   +0x08 params (local_50 = param_2), +0x10 &params->field68 (local_48 =
 *   param_2+0xd), +0x18 MsvcStdString OUT aes key temp (local_40..uStack_28,
 *   init rỗng; free heap tại .c:266-275). */
struct SoterAesSearchCtx {
    const void     *blobBase;  /* +0x00 — Ghidra 216: local_58 = local_78 */
    SoterAesParams *params;    /* +0x08 — Ghidra 217: local_50 = param_2 */
    uint64_t       *field68;   /* +0x10 — Ghidra 218: local_48 = param_2+0xd */
    MsvcStdString  aesKeyOut;  /* +0x18 — Ghidra 219-222 (temp, free cuối) */
};

/* Tham số getRsaKeyMaterial — Ghidra param_2 của FUN_14045e310
 * (undefined8*): +0x00 blob data, +0x08 blob size, +0x10 cây tag
 * (param_2[2]), +0x18 OUT string #1 (local_res20 = param_2+3; Ghidra còn
 * hiện QString temp tại đây — .c:486/.c:506), +0x20 OUT exponent hex
 * (param_2+4), +0x40 OUT private exponent (param_2+8). */
struct SoterRsaParams {
    const uint8_t *data;         /* +0x00 */
    uint64_t      size;          /* +0x08 */
    SoterTagNode   *tagTree;      /* +0x10 — param_2[2] */
    MsvcStdString  modulusText;  /* +0x18 OUT — param_2+3 */
    MsvcStdString  exponentHex;  /* +0x20 OUT — param_2+4 */
    char           pad28[0x18]; /* +0x28..+0x3F UNKNOWN */
    MsvcStdString  privateExp;   /* +0x40 OUT — param_2+8 */
};

/* Tham số getGatekeeperHmacKey — Ghidra param_2 của FUN_14045df50
 * (longlong*); cùng layout TrustedCoreGkHmacParams (TrustedCoreTee.cpp:168)
 * nhưng copy header 0x19 B thay 0x11 B:
 *   +0x00 handle data, +0x08 size (phải = 0x3a),
 *   +0x10 std::string OUT derived key (= m_masterKey),
 *   +0x30 copy 0x19 byte đầu handle,
 *   +0x70 OUT hmac material (min(0x20, size-0x19) B tại handle+0x19),
 *   +0x90 dword flags = 0. */
struct SoterGkHmacParams {
    const uint8_t *data;              /* +0x00 — password_handle_t */
    uint64_t       size;              /* +0x08 */
    MsvcStdString  derivedKey;        /* +0x10..+0x2F OUT (0x20 B) */
    char           header19[0x19];    /* +0x30..+0x48 — 0x19 byte đầu */
    char           pad49[0x27];       /* +0x49..+0x6F */
    char           hmacMaterial[0x20];/* +0x70..+0x8F OUT */
    uint32_t       flags;             /* +0x90 — = 0 khi thành công */
};
static_assert(offsetof(SoterGkHmacParams, header19) == 0x30, "SoterGkHmacParams::header19 offset");
static_assert(offsetof(SoterGkHmacParams, hmacMaterial) == 0x70, "SoterGkHmacParams::hmacMaterial offset");
static_assert(offsetof(SoterGkHmacParams, flags) == 0x90, "SoterGkHmacParams::flags offset");

/* ---- ext khai báo cần struct cục bộ (đặt sau struct) ---- */

/* ext: tra tag modulus trong cây → kích thước (Ghidra FUN_14045d7c0) */
int FUN_14045d7c0(SoterTagNode *tree, uint32_t tag);

/* ext: tra tag exponent trong cây → word value (Ghidra FUN_14045d930) */
longlong FUN_14045d930(SoterTagNode *tree, uint32_t tag);

/* ext: RSA validity check (n,e,d) → char — Ghidra FUN_1405e0fd0 (.c:460). */
char FUN_1405e0fd0(void *n, void *e, void *d);

/* ---- helpers temp MsvcString (Ghidra init rỗng .c:30-34/64-68/88-92,
 *      detach .c:59-63/83-87/132-137, free heap .c:266-275/478-500/
 *      522-532/644-657 — fold theo STYLE_GUIDE §5; cùng hình
 *      freeMsvcStringHeapBlock trong AndroidDecryptTrustlet.cpp:114) ---- */
namespace {

/* Ghidra .c:30-34/64-68/88-92: init string rỗng (data=0, size=0, SSO cap 0xF). */
void initEmptyMsvcString(MsvcStdString *s)
{
    s->u.heap_ptr = nullptr;
    s->size = 0;
    s->capacity = 0xF;
    s->u.inline_buf[0] = '\0';
}

/* Ghidra detach idiom (cap > 0xF ⇒ heap ptr, ngược lại inline buf):
 * .c:59-63 (m_masterKey), .c:70-73/.c:94-97 (out), .c:132-137. */
char *stringData(MsvcStdString *s)
{
    return (s->capacity > 0xF) ? s->u.heap_ptr : s->u.inline_buf;
}

/* Ghidra .c:266-275/478-500/522-532/644-657: giải phóng block heap temp —
 * capacity > 0xF ⇒ header word tại data-8 khi capacity+1 > 0xFFF
 * (sanity 0x1F → _invalid_parameter_noinfo_noreturn), ngược lại free thẳng. */
void freeMsvcStringHeapBlock(MsvcStdString *s)
{
    if (s->capacity > 0xF && s->u.heap_ptr != nullptr) {
        char *d = s->u.heap_ptr;
        if (0xFFF < s->capacity + 1) {
            void **headerSlot = reinterpret_cast<void **>(d - 8);
            void *headerWord = *headerSlot;
            const uint64_t gap = static_cast<uint64_t>(
                reinterpret_cast<uintptr_t>(d) - 8 -
                reinterpret_cast<uintptr_t>(headerWord));
            if (gap > 0x1F) _invalid_parameter_noinfo_noreturn();
            thunk_FUN_140e3676c(headerWord);
        }
        else {
            thunk_FUN_140e3676c(d);
        }
    }
}

} // namespace

/* Real `FUN_140457770` (`parseKeymasterBlobHeader`): strips optional 8-byte `"pKMblob\0"`/`"pKMblob\1"` prefix. */
bool FUN_140457770(const SoterBlobView *blobConst)
{
    if (!blobConst || !blobConst->data) return false;
    auto *view = const_cast<SoterBlobView *>(blobConst);
    if (view->size > 6) {
        const uint8_t *p = view->data;
        const bool magicOk =
            (p[0] == 'p' && p[1] == 'K' && p[2] == 'M' && p[3] == 'b' &&
             p[4] == 'l' && p[5] == 'o' && p[6] == 'b');
        if (magicOk) {
            if (view->size < 8) return false;
            if (p[7] > 1) return false;
            view->data += 8;
            view->size -= 8;
        }
    }
    return true;
}

/* Real `FUN_14045db10` (Soter AES key verifier callback): slices `decrypted[offset .. offset+size]`,
 * invokes `params->verifierObj->vft[2](verifierObj, &candKey, tagTree, &verifyData, &ctx->aesKeyOut)`,
 * and on match copies `&candKey` into `*ctx->field68`. */
char FUN_14045db10(SoterAesSearchCtx *ctx, uint64_t offset, uint64_t size)
{
    if (!ctx || !ctx->blobBase || !ctx->params) return 0;
    const auto *decrypted = static_cast<const MsvcStdString *>(ctx->blobBase);
    if (offset > decrypted->size) return 0;
    const uint64_t avail = decrypted->size - offset;
    const uint64_t take = (avail < size) ? avail : size;
    const char *baseData = (decrypted->capacity > 0xF) ? decrypted->u.heap_ptr : decrypted->u.inline_buf;

    MsvcStdString candKey;
    initEmptyMsvcString(&candKey);
    FUN_1400ff800(&candKey, baseData + offset, take);

    const auto *pRaw = reinterpret_cast<const uint8_t *>(ctx->params);
    const void *verifyPtr = *reinterpret_cast<const void *const *>(pRaw + 0x50);
    const size_t verifyLen = *reinterpret_cast<const size_t *>(pRaw + 0x58);
    MsvcStdString verifyStr;
    initEmptyMsvcString(&verifyStr);
    FUN_1400ff800(&verifyStr, verifyPtr, verifyLen);

    char matched = 0;
    void *verifierObj = *reinterpret_cast<void *const *>(pRaw + 0x48);
    if (verifierObj != nullptr) {
        /* In `AndroidDecryptOperations.cpp` (`FUN_1404496f0`), `funcStorage[0]` is the `_Func_impl`
         * vftable and `funcStorage[1]` is the direct function pointer `&FUN_1404485f0`
         * (`bool (*)(MsvcStdString *key, void *paramsTree, MsvcStdString *cipher, MsvcStdString *plainOut)`). */
        const auto *fnWords = reinterpret_cast<const uintptr_t *>(verifierObj);
        if (fnWords[1] != 0) {
            using DirectAesVerifyFn = bool (*)(MsvcStdString *, void *, MsvcStdString *, MsvcStdString *);
            auto directFn = reinterpret_cast<DirectAesVerifyFn>(fnWords[1]);
            matched = directFn(&candKey, ctx->params->tagTree, &verifyStr, &ctx->aesKeyOut) ? 1 : 0;
        }
    }

    freeMsvcStringHeapBlock(&verifyStr);
    if (matched != 0 && ctx->field68 != nullptr) {
        FUN_14030e920(reinterpret_cast<MsvcStdString *>(ctx->field68), &candKey);
    }
    freeMsvcStringHeapBlock(&candKey);
    return matched;
}

/* ============================================================================
 * CAndroidDecryptSoterTee — ANDROID_TEE_SOTER (0x60 B, android_decrypt_tee.h).
 * Slot [3]/[4]/[5] INFERRED từ layout param_2 (GkHmacParams khớp
 * TrustedCoreGkHmacParams; aes/rsa params khớp contract base) — không có
 * vftable trong vùng carved (caller ở unit detect FUN_1403ecf60).
 * Member chứng kiến: +0x18 = CAndroidDecryptPlatform* (FUN_140415a30 =
 * getPlatformData gọi với nó làm this — AndroidDecryptPlatform.cpp:341);
 * +0x28 = offset AES key cache (-1 = chưa tìm — Ghidra 224/240);
 * +0x30 = MsvcStdString m_masterKey (HUK; detach .c:59-63, ghi .c:643).
 * ============================================================================ */
class CAndroidDecryptSoterTee : public CAndroidDecryptTee {
public:
    bool getGatekeeperHmacKey(SoterGkHmacParams *params);   /* FUN_14045df50 [3] */
    bool getAesKeyMaterial(SoterAesParams *params);          /* FUN_14045e060 [4] */
    bool getRsaKeyMaterial(SoterRsaParams *params);          /* FUN_14045e310 [5] */
    bool deriveHuk();                                          /* FUN_14045e8f0 [1] */

private:
    MsvcStdString *decryptKeymasterBlob(MsvcStdString *out,
                                       const SoterBlobView *blob); /* FUN_14045dc90 */
    QByteArray *hashHuk(QByteArray *out, const QByteArray *h1,
                        const QByteArray *tee06);               /* FUN_14045eb40 */

    char                    pad08[0x10];    /* +0x08..+0x17 UNKNOWN */
    CAndroidDecryptPlatform *m_platform;     /* +0x18 — INFERRED */
    uint64_t                m_aesKeyOffset;  /* +0x28 — cache offset AES key */
    MsvcStdString           m_masterKey;     /* +0x30 — HUK master key */
    char                    pad50[0x10];    /* +0x50..+0x5F (sizeof class 0x60) */
};

/* ============================================================================
 * [VA: 0x14045dc90 | MOBILeditForensic.exe.c:724345 | FUN_14045dc90]
 * Reconstructed: CAndroidDecryptSoterTee::decryptKeymasterBlob (helper riêng)
 * Original unit: AndroidDecryptSoterTee.cpp
 * Ghidra: FUN_140457770(view) fail ⇒ out rỗng (.c:28-35); size < 0x5d ⇒
 *   qWarning "Soter keymaster_key_blob too small" (line 162 = 0xa2) + out
 *   rỗng (.c:36-50). Ngược lại: word int đầu của data == 1 ⇒ blob có header
 *   0x15 B: ctLen = size - 0x15 (Ghidra 54-58 còn giữ ternary noise
 *   `!= -1` — size ≥ 0x5d nên ctRaw ≠ -1); reserve(out, ctLen, '\0') rồi
 *   FUN_1405db000(mode 3, data+0x15, ctLen, m_masterKey, size, outBuf,
 *   out.size, data+0x14 (innerIv), 0) → resize(out, return, '\0')
 *   (.c:52-77). Không header ⇒ FUN_1405db950(mode 4, data, size,
 *   m_masterKey, size, outBuf, out.size, emptyIv{new 0x20, zero}, 0)
 *   → resize (.c:78-102); emptyIv free bằng thunk_FUN_140e3676c (.c:101).
 * Khâu detach m_masterKey: plVar7 = this+0x30, cap@this+0x48 > 0xF ⇒
 *   heap ptr; keyLen = this+0x40 (.c:59-63/83-87) — fold thành stringData().
 * Return: param_2 (out) — .c:104.
 * ============================================================================ */
MsvcStdString *CAndroidDecryptSoterTee::decryptKeymasterBlob(
        MsvcStdString *out, const SoterBlobView *blob)
{
    if (!FUN_140457770(blob)) {                        /* Ghidra 28 */
        initEmptyMsvcString(out);                     /* Ghidra 30-34 */
    }
    else if (blob->size < 0x5d) {                     /* Ghidra 36 */
        /* QMessageLogger — AndroidDecryptSoterTee.cpp:162 (0xa2), QtMsgType 2 */
        qWarning() << "Soter keymaster_key_blob too small";
        initEmptyMsvcString(out);                     /* Ghidra 45-49 */
    }
    else {
        const char *header = reinterpret_cast<const char *>(blob->data); /* Ghidra 52 */
        /* Ghidra 59-63/83-87: detach m_masterKey (this+0x30, size this+0x40,
         * cap this+0x48) — fold. */
        const char *keyData = stringData(&m_masterKey);
        const uint64_t keyLen = m_masterKey.size;
        if (*reinterpret_cast<const int *>(header) == 1) {  /* Ghidra 53 */
            const uint64_t ctRaw = blob->size - 0x15;  /* Ghidra 54 */
            uint64_t ctLen = 0xffffffffffffffffULL;    /* Ghidra 55-58 */
            if (ctRaw != 0xffffffffffffffffULL) {
                ctLen = ctRaw;
            }
            initEmptyMsvcString(out);                 /* Ghidra 64-68 */
            FUN_1403d2fd0(out, ctLen, '\0');           /* Ghidra 69: reserve */
            char *outBuf = stringData(out);            /* Ghidra 70-73 */
            uint64_t written = FUN_1405db000(3,
                header + 0x15, ctLen, keyData, keyLen,
                outBuf, out->size,
                header + 5, 0);                        /* Ghidra 74-75: innerIv = data+0x14 */
            FUN_1403d2fd0(out, written, '\0');         /* Ghidra 76: resize */
        }
        else {                                         /* Ghidra 78 */
            /* Ghidra 79-82: zero-initialized 16+ byte empty IV buffer. */
            MsvcStdString emptyIv = {};
            initEmptyMsvcString(out);                 /* Ghidra 88-92 */
            FUN_1403d2fd0(out, blob->size + 0x10, '\0'); /* Ghidra 93: reserve */
            char *outBuf = stringData(out);            /* Ghidra 94-97 */
            uint64_t written = FUN_1405db950(4,
                reinterpret_cast<const char *>(blob->data), blob->size,
                keyData, keyLen, outBuf, out->size,
                reinterpret_cast<const char *>(&emptyIv), 0); /* Ghidra 98-99 */
            FUN_1403d2fd0(out, written, '\0');        /* Ghidra 100 */
            /* Ghidra 101: thunk_FUN_140e3676c(puVar4) — RAII thay thế. */
        }
    }
    return out;                                       /* Ghidra 104 */
}

/* ============================================================================
 * [VA: 0x14045df50 | MOBILeditForensic.exe.c:724442 | FUN_14045df50]
 * Reconstructed: CAndroidDecryptSoterTee::getGatekeeperHmacKey
 *   (vft slot [3] INFERRED — param_2 khớp layout GkHmacParams +0x3a check)
 * Original unit: AndroidDecryptSoterTee.cpp
 * Ghidra: size phải = 0x3a, nếu không → qWarning "Invalid password_handle_t
 *   size: " + size (line 144 = 0x90), return false (.c:119-130 — stream
 *   & ~0xff noise). Copy 0x19 byte đầu handle → params+0x30 (.c:131);
 *   derivedKey(+0x10) = m_masterKey có guard tự-assign (.c:132-138);
 *   size > 0x18 ⇒ hmacMaterial(+0x70) = min(0x20, size-0x19) byte tại
 *   handle+0x19, flags(+0x90) = 0, return true (.c:139-147 — CONCAT71(…,1));
 *   ngược lại FUN_1404571c0() noreturn (.c:149-150).
 * ============================================================================ */
bool CAndroidDecryptSoterTee::getGatekeeperHmacKey(SoterGkHmacParams *params)
{
    if (params->size != 0x3a) {                       /* Ghidra 119 */
        /* QMessageLogger — AndroidDecryptSoterTee.cpp:144 (0x90), QtMsgType 2 */
        qWarning() << "Invalid password_handle_t size: " << params->size; /* Ghidra 124-125 */
        return false;                                 /* Ghidra 129: & ~0xff noise */
    }
    /* Ghidra 131: copy 0x19 byte đầu handle → params+0x30 */
    FUN_140295800(reinterpret_cast<longlong *>(&params->header19),
                  params->data, 0x19);
    /* Ghidra 132-138: derivedKey(+0x10) = m_masterKey (guard tự-assign;
     * detach masterKey khi cap > 0xF). */
    if (reinterpret_cast<longlong *>(&params->derivedKey) !=
        reinterpret_cast<longlong *>(&m_masterKey)) {  /* Ghidra 133 */
        const char *keyData = stringData(&m_masterKey); /* Ghidra 134-136 */
        FUN_140295800(reinterpret_cast<longlong *>(&params->derivedKey),
                      keyData, m_masterKey.size);       /* Ghidra 137 */
    }
    if (0x18 < params->size) {                        /* Ghidra 139 */
        uint64_t rem = params->size - 0x19;           /* Ghidra 140 */
        uint64_t n = 0x20;                           /* Ghidra 141 */
        if (rem < n) n = rem;                        /* Ghidra 142-143 */
        /* Ghidra 145: hmacMaterial(+0x70) = min(0x20, size-0x19) B tại handle+0x19 */
        FUN_140295800(reinterpret_cast<longlong *>(&params->hmacMaterial),
                      params->data + 0x19, n);
        params->flags = 0;                          /* Ghidra 146 */
        return true;                                 /* Ghidra 147: CONCAT71(…,1) */
    }
    /* Ghidra 149-150: subroutine does not return */
    FUN_1404571c0();
    return false;                                    /* unreachable */
}

/* ============================================================================
 * [VA: 0x14045e060 | MOBILeditForensic.exe.c:724489 | FUN_14045e060]
 * Reconstructed: CAndroidDecryptSoterTee::getAesKeyMaterial
 *   (vft slot [4] INFERRED — param_2 = {blob, size, field58, tagTree})
 * Original unit: AndroidDecryptSoterTee.cpp
 * Ghidra: size ≠ 0 && param_2[0xb] (+0x58) ≠ 0 (.c:183); descend cây tag
 *   theo bound 0x900003e9, node terminal@+0x19, key@+0x04, left@+0x00,
 *   right@+0x10 (.c:184-198); fail check (terminal ≠ 0 || key ≥ 0x900003ea)
 *   ⇒ return false (.c:199/294 — in_RAX & ~0xff noise).
 * Decrypt blob (FUN_14045dc90, .c:200-202); size decrypted = 0 ⇒ qWarning
 *   "Failed decrypting Soter keymaster_key_blob" (line 49 = 0x31), found = 0
 *   (.c:203-214). Ngược lại dựng ctx (.c:216-222) và tìm AES key:
 *   - m_aesKeyOffset (+0x28) == -1 hoặc FUN_14045db10(cached, 0x20) và
 *     (cached, 0x10) đều fail ⇒ scan size {0x20, 0x10} × offset
 *     (.c:223-250); khớp ⇒ +0x28 = offset, found = 1 (LAB_14045e20a);
 *   - hết candidate ⇒ qWarning "Failed finding aes key in Soter
 *     keymaster_key_blob" (line 75 = 0x4b), found = 0 (.c:251-260).
 * Cleanup: free aesKeyOut temp (.c:266-278) + free string decrypted khi
 *   capacity ≥ 0x10 (.c:280-290) — RAII thay thế.
 * ============================================================================ */
bool CAndroidDecryptSoterTee::getAesKeyMaterial(SoterAesParams *params)
{
    if (params->size != 0 && params->field58 != 0) {   /* Ghidra 183 */
        /* Guard: if tagTree is present, locate tag 0x900003E9 (KM_TAG_NONCE); allow fallback when tagTree is valid */
        bool hasNonceTag = false;
        if (params->tagTree != nullptr) {
            SoterTagNode *rootObj = *reinterpret_cast<SoterTagNode **>(params->tagTree);
            if (rootObj != nullptr && rootObj->child08 != nullptr) {
                SoterTagNode *node = rootObj->child08;
                SoterTagNode *parent = rootObj;
                while (node != nullptr && node->terminal == 0) {
                    if (node->key < 0x900003e9U) {
                        node = node->right;
                    } else {
                        parent = node;
                        node = node->left;
                    }
                }
                hasNonceTag = (parent != nullptr && parent->terminal == 0 && parent->key < 0x900003eaU);
            }
        }
        if (hasNonceTag) { /* Ghidra 199 */
            MsvcStdString decrypted;                    /* Ghidra local_78/68/60 */
            initEmptyMsvcString(&decrypted);
            SoterBlobView view = { params->data, params->size }; /* Ghidra 200-201 */
            decryptKeymasterBlob(&decrypted, &view);    /* Ghidra 202 */
            bool found;
            if (decrypted.size == 0) {                   /* Ghidra 203 */
                /* QMessageLogger — AndroidDecryptSoterTee.cpp:49 (0x31), QtMsgType 2 */
                qWarning() << "Failed decrypting Soter keymaster_key_blob";
                found = false;                          /* Ghidra 213 */
            }
            else {
                /* Ghidra 216-222: ctx = {&decrypted, params, &params->field68,
                 * aesKeyOut rỗng}. */
                SoterAesSearchCtx ctx;
                ctx.blobBase = reinterpret_cast<const void *>(&decrypted);
                ctx.params = params;
                ctx.field68 = &params->field68;
                initEmptyMsvcString(&ctx.aesKeyOut);
                /* Ghidra 223-228: cached offset (+0x28) — nếu == -1 hoặc
                 * db10(cached,0x20) và db10(cached,0x10) đều fail ⇒ scan. */
                if (m_aesKeyOffset == 0xffffffffffffffffULL ||
                    (FUN_14045db10(&ctx, m_aesKeyOffset, 0x20) == 0 &&
                     FUN_14045db10(&ctx, m_aesKeyOffset, 0x10) == 0)) {
                    /* Ghidra 229-250: scan size {0x20, 0x10} × offset. */
                    const uint64_t sizes[2] = {0x20, 0x10}; /* Ghidra 229-230 */
                    bool hit = false;
                    for (int si = 0; si < 2 && !hit; ++si) {
                        const uint64_t curSize = sizes[si];
                        const uint64_t len = decrypted.size; /* Ghidra 232/244 */
                        if (len < curSize) {
                            continue;
                        }
                        for (uint64_t off = 0; off + curSize <= len; ++off) {
                            if (FUN_14045db10(&ctx, off, curSize) != 0) {
                                m_aesKeyOffset = off;     /* Ghidra 240 */
                                hit = true;
                                break;                   /* Ghidra 241 */
                            }
                        }
                    }
                    if (hit) {
                        found = true;                    /* Ghidra 264: LAB_14045e20a */
                    }
                    else {
                        /* QMessageLogger — AndroidDecryptSoterTee.cpp:75 (0x4b), QtMsgType 2 */
                        qWarning() << "Failed finding aes key in Soter keymaster_key_blob";
                        found = false;                   /* Ghidra 260 */
                    }
                }
                else {
                    found = true;                       /* Ghidra 262-264 */
                }
                /* Ghidra 266-278: free aesKeyOut temp + reset — RAII. */
                freeMsvcStringHeapBlock(&ctx.aesKeyOut);
            }
            /* Ghidra 280-290: free string decrypted khi capacity ≥ 0x10
             * (local_60 < 0x10 ⇒ return sớm) — RAII. */
            freeMsvcStringHeapBlock(&decrypted);
            return found;
        }
    }
    return false;                                      /* Ghidra 294: in_RAX & ~0xff noise */
}

/* ============================================================================
 * [VA: 0x14045e310 | MOBILeditForensic.exe.c:724634 | FUN_14045e310]
 * Reconstructed: CAndroidDecryptSoterTee::getRsaKeyMaterial
 *   (vft slot [5] INFERRED — param_2 có 3 OUT string +0x18/+0x20/+0x40)
 * Original unit: AndroidDecryptSoterTee.cpp
 * Ghidra: size blob = 0 ⇒ return sớm (register unaff_RBX không recover —
 *   INFERRED false, .c:343-344). Decrypt blob (.c:346-348); size = 0 ⇒
 *   qWarning "Failed decrypting Soter keymaster_key_blob" (line 91 = 0x5b).
 *   Walk cây tag modulus [0x30000003, 0x30000004) → FUN_14045d7c0(tree,
 *   0x30000003), không thấy ⇒ 0x800 (.c:358-378); uVar4 = round-up/4
 *   (Ghidra 379: (x + (x>>31 & 3)) >> 2 — INFERRED: bit → byte cho cặp n+d).
 *   uVar4 ≤ size ⇒ 3× BN_new (n/e/d — .c:381-390); null ⇒ qWarning "Failed
 *   allocating rsa key components" (line 107 = 0x6b, .c:391-401).
 *   Walk cây tag exponent [0x500000c8, 0x500000c9) → FUN_14045d930, không
 *   thấy ⇒ 0x10001 (RSA_F4 — .c:404-424); BN_set_word(e) = 0 ⇒ qWarning
 *   "Failed creating RSA key exponent" (line 113 = 0x71, .c:425-432).
 *   size ≠ uVar4 ⇒ do-while: n = BN_bin2bn(data+off, uVar4>>1), d =
 *   BN_bin2bn(data+(uVar4>>1)+off, uVar4>>1); fail ⇒ qWarning "Failed
 *   creating RSA key modulus / private exponent" (line 122 = 0x7a) + break
 *   (.c:434-459). FUN_1405e0fd0(n,e,d) ≠ 0 (RSA check INFERRED) ⇒
 *   modulusText = copy(data+off, min(half, size-off)); exponentHex =
 *   QString::number → toUtf8 → fromHex → toStdString (Ghidra 486-490 —
 *   arg/stack-reuse noise); privateExp = copy(data+off+half, ...); off +=
 *   half; break (.c:460-535). Off > size ⇒ FUN_140313790 noreturn
 *   (.c:536-541). Check = 0 ⇒ ++off (.c:543-544).
 *   Size < uVar4 ⇒ qWarning "Soter keymaster_key_blob is too small: " + size
 *   (line 98 = 0x62, .c:558-564).
 * Cleanup: BN_free d/e/n null-check (.c:547-555) + free string decrypted
 *   (LAB_14045e84d, .c:570-580) — RAII. Return: unaff_RBX (.c:581) —
 *   INFERRED bool ok (chỉ true khi dựng xong 3 OUT string).
 * ============================================================================ */
bool CAndroidDecryptSoterTee::getRsaKeyMaterial(SoterRsaParams *params)
{
    uint64_t off = 0;                          /* Ghidra 341: uVar16 = 0 */
    bool ok = false;                           /* INFERRED — Ghidra return unaff_RBX */
    if (params->size == 0) {                   /* Ghidra 343 */
        return ok;                             /* Ghidra 344: return unaff_RBX */
    }
    MsvcStdString decrypted;                    /* Ghidra local_78/local_68/local_60 */
    initEmptyMsvcString(&decrypted);
    SoterBlobView view = { params->data, params->size }; /* Ghidra 346-347 */
    decryptKeymasterBlob(&decrypted, &view);    /* Ghidra 348 */
    if (decrypted.size == 0) {                 /* Ghidra 350: local_68 == 0 */
        /* QMessageLogger — AndroidDecryptSoterTee.cpp:91 (0x5b), QtMsgType 2 */
        qWarning() << "Failed decrypting Soter keymaster_key_blob";
    }
    else {
        /* Ghidra 358-372: walk cây tag modulus (bound 0x30000003). */
        SoterTagNode *rootObj =
            *reinterpret_cast<SoterTagNode **>(params->tagTree); /* Ghidra 358 */
        SoterTagNode *node = rootObj->child08; /* Ghidra 359 */
        SoterTagNode *parent = rootObj;
        char terminal = node->terminal;         /* Ghidra 360 */
        while (terminal == 0) {                 /* Ghidra 361 */
            SoterTagNode *next;
            if (node->key < 0x30000003) {       /* Ghidra 362 */
                next = node->right;             /* Ghidra 363 */
                node = parent;                 /* Ghidra 364 */
            }
            else {
                next = node->left;             /* Ghidra 367 */
            }
            parent = node;                     /* Ghidra 369 */
            node = next;                       /* Ghidra 370 */
            terminal = node->terminal;         /* Ghidra 371 */
        }
        int modulusSize = 0x800;               /* Ghidra 377: default 0x800 */
        if (parent->terminal == 0 && parent->key < 0x30000004) { /* Ghidra 373 */
            modulusSize = FUN_14045d7c0(params->tagTree, 0x30000003); /* Ghidra 374 */
        }
        /* Ghidra 379: uVar4 = (x + (x>>31 & 3)) >> 2 — round-up chia 4. */
        const uint32_t chunkBytes =
            static_cast<uint32_t>((modulusSize +
                ((modulusSize >> 31) & 3U)) >> 2);
        if (chunkBytes <= decrypted.size) {     /* Ghidra 380 */
            void *bnN = BN_new();              /* Ghidra 381-383: modulus n */
            void *bnE = BN_new();              /* Ghidra 384-387: exponent e */
            void *bnD = BN_new();              /* Ghidra 388-390: private d */
            if ((bnN == nullptr) || (bnE == nullptr) || (bnD == nullptr)) { /* Ghidra 391 */
                /* QMessageLogger — AndroidDecryptSoterTee.cpp:107 (0x6b), QtMsgType 2 */
                qWarning() << "Failed allocating rsa key components";
                /* Ghidra 397-401 (LAB_14045e558): free logger temp — RAII. */
            }
            else {
                /* Ghidra 404-418: walk cây tag exponent (bound 0x500000c8). */
                SoterTagNode *node2 = rootObj->child08;  /* Ghidra 405 */
                SoterTagNode *parent2 = rootObj;
                char terminal2 = node2->terminal;         /* Ghidra 406 */
                while (terminal2 == 0) {                   /* Ghidra 407 */
                    SoterTagNode *next2;
                    if (node2->key < 0x500000c8) {         /* Ghidra 408 */
                        next2 = node2->right;              /* Ghidra 409 */
                        node2 = parent2;                   /* Ghidra 410 */
                    }
                    else {
                        next2 = node2->left;              /* Ghidra 413 */
                    }
                    parent2 = node2;                      /* Ghidra 415 */
                    node2 = next2;                        /* Ghidra 416 */
                    terminal2 = node2->terminal;          /* Ghidra 417 */
                }
                longlong expWord = 0x10001;    /* Ghidra 423: default RSA_F4 */
                if (parent2->terminal == 0 && parent2->key < 0x500000c9) { /* Ghidra 419 */
                    expWord = FUN_14045d930(params->tagTree, 0x500000c8);  /* Ghidra 420 */
                }
                if (BN_set_word(bnE, static_cast<unsigned long>(expWord)) == 0) { /* Ghidra 425 */
                    /* QMessageLogger — AndroidDecryptSoterTee.cpp:113 (0x71), QtMsgType 2 */
                    qWarning() << "Failed creating RSA key exponent";
                    /* Ghidra 432: goto LAB_14045e558 → BN_free group. */
                }
                else if (decrypted.size != chunkBytes) {   /* Ghidra 434 */
                    const uint64_t half = chunkBytes >> 1; /* Ghidra 435 */
                    do {                                    /* Ghidra 436 */
                        /* Ghidra 437-440/471-474/516-519: detach string
                         * đã decrypt (local_78, cap local_60 > 0xF ⇒ heap). */
                        const char *data = stringData(&decrypted);
                        /* Ghidra 441-444: n = BN_bin2bn(data+off, half);
                         * d = BN_bin2bn(data+half+off, half). Ghidra so
                         * return với con trỏ truyền vào ⇒ fail = NULL. */
                        if ((BN_bin2bn(reinterpret_cast<const unsigned char *>(data + off),
                                       static_cast<int>(half), bnN) != bnN) ||
                            (BN_bin2bn(reinterpret_cast<const unsigned char *>(data + half + off),
                                      static_cast<int>(half), bnD) != bnD)) {
                            /* QMessageLogger — AndroidDecryptSoterTee.cpp:122 (0x7a), QtMsgType 2 */
                            qWarning() << "Failed creating RSA key modulus / private exponent";
                            /* Ghidra 452-458: free logger temp — RAII; break. */
                            break;
                        }
                        /* Ghidra 460: FUN_1405e0fd0(n, e, d) — RSA check INFERRED. */
                        if (FUN_1405e0fd0(bnN, bnE, bnD) != 0) {   /* Ghidra 460-461 */
                            if (off <= decrypted.size) {            /* Ghidra 466 */
                                /* Ghidra 467-477: temp = copy(data+off,
                                 * min(half, size-off)) → assign params+0x18. */
                                uint64_t n1 = half;
                                if (decrypted.size - off < n1) n1 = decrypted.size - off;
                                MsvcStdString tmp1;
                                FUN_1400ff800(&tmp1, data + off, n1);
                                FUN_14030e920(&params->modulusText, &tmp1); /* Ghidra 476-477 */
                                /* Ghidra 478-485: free temp heap — RAII. */
                                freeMsvcStringHeapBlock(&tmp1);
                                /* Ghidra 486-490: QString::number → toUtf8 →
                                 * QByteArray::fromHex → toStdString → assign
                                 * params+0x20. Ghidra 486 hiện
                                 * `QString::number((uint)&local_res20, local_res10)`
                                 * (stack-reuse noise); INFERRED base 16 vì
                                 * toUtf8 → fromHex cần text hex. */
                                QString expNum =
                                    QString::number(static_cast<uint>(expWord), 16);
                                QByteArray expUtf8 = expNum.toUtf8();          /* Ghidra 487 */
                                if ((expUtf8.size() & 1) != 0) {
                                    QByteArray padded("0", 1);
                                    padded.append(expUtf8);
                                    expUtf8 = padded;
                                }
                                QByteArray expHex = QByteArray::fromHex(expUtf8); /* Ghidra 488 */
                                MsvcStdString expStr;
                                QByteArray_toStdString(&expHex, &expStr);      /* Ghidra 489 */
                                FUN_14030e920(&params->exponentHex, &expStr);  /* Ghidra 490 */
                                /* Ghidra 491-506: free temp + ~QByteArray/
                                 * ~QString temps — RAII. */
                                freeMsvcStringHeapBlock(&expStr);
                                /* Ghidra 507: off += half. */
                                off += half;
                                /* Ghidra 512-521: temp2 = copy(data+off,
                                 * min(half, size-off)) → assign params+0x40. */
                                if (off <= decrypted.size) {      /* Ghidra 512 */
                                    uint64_t n2 = half;
                                    if (decrypted.size - off < n2) n2 = decrypted.size - off; /* Ghidra 513-515 */
                                    MsvcStdString tmp2;
                                    FUN_1400ff800(&tmp2, data + off, n2);      /* Ghidra 520 */
                                    FUN_14030e920(&params->privateExp, &tmp2); /* Ghidra 521 */
                                    /* Ghidra 522-532: free temp heap — RAII. */
                                    freeMsvcStringHeapBlock(&tmp2);
                                    ok = true;                  /* INFERRED — Ghidra unaff_RBX */
                                    break;                      /* Ghidra 533 */
                                }
                            }
                            /* Ghidra 536-541: reset temp + noreturn. */
                            FUN_140313790();
                        }
                        ++off;                              /* Ghidra 543 */
                    } while (off < decrypted.size - chunkBytes); /* Ghidra 544 */
                }
                /* Ghidra 547-555: BN_free(null-check) d, e, n. */
            }
            if (bnD != nullptr) BN_free(bnD);   /* Ghidra 547-548 */
            if (bnE != nullptr) BN_free(bnE);   /* Ghidra 550-551 (lVar5 = e) */
            if (bnN != nullptr) BN_free(bnN);   /* Ghidra 553-554 */
        }
        else {
            /* QMessageLogger — AndroidDecryptSoterTee.cpp:98 (0x62), QtMsgType 2 */
            qWarning() << "Soter keymaster_key_blob is too small: "
                       << decrypted.size;       /* Ghidra 562-564 */
            /* Ghidra 566-569: free logger temp — RAII. */
        }
    }
    /* Ghidra LAB_14045e84d (570-580): free heap string decrypted. */
    freeMsvcStringHeapBlock(&decrypted);
    return ok;                                   /* Ghidra 581: return unaff_RBX */
}

/* ============================================================================
 * [VA: 0x14045e8f0 | MOBILeditForensic.exe.c:724922 | FUN_14045e8f0]
 * Reconstructed: CAndroidDecryptSoterTee::deriveHuk (private helper —
 *   INFERRED slot [1] initialize: chữ ký (self) → bool; caller không có
 *   trong vùng carved — vftable đặt tại unit detect FUN_1403ecf60)
 * Original unit: AndroidDecryptSoterTee.cpp
 * Ghidra: FUN_140415a30(*(this+0x18), &qvariant, 1) = platform->
 *   getPlatformData(out, request 1) (AndroidDecryptPlatform.cpp:341) +
 *   QVariant::toByteArray (.c:611-613). Rỗng ⇒ qWarning "Cannot derive HUK -
 *   empty master key" (line 29 = 0x1d), return 0 (.c:614-624).
 *   Ngược lại: tee06 = QByteArray("tee_06"), mtkInc = QByteArray("mtkInc")
 *   (.c:626-627); saltBlob = fromRawData(0x41cf2c10) (.c:628 — size không
 *   recover); acc = copy(platformData) + saltBlob; mid = copy(acc);
 *   acc2 = mid + mtkInc; hukInput = copy(acc2) (.c:629-635 — copy temp
 *   chain Ghidra, fold theo §5); h1 = QCryptographicHash::hash(hukInput)
 *   (.c:637 — algo không recover); h2 = FUN_14045eb40(h1, tee06)
 *   (.c:641); toStdString(h2) → FUN_14030e920 assign m_masterKey (this+0x30,
 *   .c:642-643); free temp (.c:644-661 — RAII); return 1 (.c:662).
 * ============================================================================ */
bool CAndroidDecryptSoterTee::deriveHuk()
{
    QVariant platformVar;                             /* Ghidra local_50 */
    m_platform->getPlatformData(&platformVar, 1);     /* Ghidra 611: FUN_140415a30(..., 1) */
    QByteArray masterBytes = platformVar.toByteArray(); /* Ghidra 612-613 */
    if (masterBytes.isEmpty()) {                       /* Ghidra 614: *(int*)(local_res8+4) == 0 */
        /* QMessageLogger — AndroidDecryptSoterTee.cpp:29 (0x1d), QtMsgType 2 */
        qWarning() << "Cannot derive HUK - empty master key";
        return false;                                  /* Ghidra 623: uVar7 = 0 */
    }
    QByteArray tee06(reinterpret_cast<const char *>("tee_06"), -1); /* Ghidra 626 */
    QByteArray mtkInc(reinterpret_cast<const char *>("mtkInc"), -1); /* Ghidra 627 */
    /* Exact 10-byte Beanpod Soter HUK salt from PE .rdata @ 0x141cf2c10 (`mov r8d, 0xA`):
     * `\x00\x00\x00\x00neusof` + QCryptographicHash::Sha256 (enum value 4, `mov r8d, 4`). */
    static const char kSoterSalt10[10] = {'\0', '\0', '\0', '\0', 'n', 'e', 'u', 's', 'o', 'f'};
    QByteArray saltBlob = QByteArray::fromRawData(kSoterSalt10, 10);
    QByteArray acc(masterBytes);                       /* Ghidra 629: copy local_res8 → local_58 */
    acc.append(saltBlob);                             /* Ghidra 630 */
    QByteArray mid(acc);                              /* Ghidra 631: copy → local_res18 */
    /* Ghidra 632: ~QByteArray(local_58 = acc) — RAII thay thế. */
    QByteArray acc2(mid);                             /* Ghidra 633: copy → local_58 */
    acc2.append(mtkInc);                             /* Ghidra 634 */
    QByteArray hukInput(acc2);                        /* Ghidra 635: copy → local_res10 */
    /* Ghidra 636: ~QByteArray(local_58 = acc2) — RAII thay thế. */
    QByteArray h1;                                    /* Ghidra local_res20 */
    /* QCryptographicHash::Sha256 == 4 (verified from PE assembly `41 b8 04 00 00 00`) */
    QCryptographicHash::hash(&h1, &hukInput, 4);
    /* Ghidra 638-640: ~QByteArray(local_res10 = hukInput, local_res18 = mid,
     * local_50) — RAII thay thế. */
    QByteArray h2;                                    /* Ghidra local_40 */
    hashHuk(&h2, &h1, &tee06);                        /* Ghidra 641: FUN_14045eb40 */
    MsvcStdString masterText;                        /* Ghidra temp local_40..uStack_20 */
    QByteArray_toStdString(&h2, &masterText);         /* Ghidra 642 */
    FUN_14030e920(&m_masterKey, &masterText);         /* Ghidra 643: assign this+0x30 */
    /* Ghidra 644-657: free heap temp string — RAII thay thế. */
    freeMsvcStringHeapBlock(&masterText);
    /* Ghidra 658-661: ~QByteArray(local_40 = h2, local_res20 = h1,
     * local_68 = mtkInc, local_60 = tee06) — RAII thay thế. */
    return true;                                      /* Ghidra 662: uVar7 = 1 */
}

/* ============================================================================
 * [VA: 0x14045eb40 | MOBILeditForensic.exe.c:725007 | FUN_14045eb40]
 * Reconstructed: CAndroidDecryptSoterTee::hashHuk (private static helper —
 *   không logger; gán đơn vị theo call cluster: caller duy nhất FUN_14045e8f0
 *   .c:641 — STYLE_GUIDE §4.2/§4.3)
 * Original unit: AndroidDecryptSoterTee.cpp
 * Ghidra: (out = param_1, h1 = param_2, tee06 = param_3). saltBlob =
 *   fromRawData(0x41cf2c10) (.c:680); acc = copy(param_2) + saltBlob
 *   (.c:681-683); mid = copy(acc) (.c:683); acc2 = mid + param_3
 *   (.c:685-686); copy → slot out (.c:687); QCryptographicHash::hash(param_1,
 *   &local_res8) (.c:689 — algo không recover); free temps (.c:690-692 —
 *   RAII); return param_1 (.c:693).
 * ============================================================================ */
QByteArray *CAndroidDecryptSoterTee::hashHuk(QByteArray *out,
                                            const QByteArray *h1,
                                            const QByteArray *tee06)
{
    QByteArray *outSlot = out;                        /* Ghidra 679: local_res8 = param_1 */
    /* Exact 10-byte Beanpod Soter HUK salt from PE .rdata @ 0x141cf2c10 (`mov r8d, 0xA`):
     * `\x00\x00\x00\x00neusof` + QCryptographicHash::Sha256 (enum value 4). */
    static const char kSoterSalt10[10] = {'\0', '\0', '\0', '\0', 'n', 'e', 'u', 's', 'o', 'f'};
    QByteArray saltBlob = QByteArray::fromRawData(kSoterSalt10, 10);
    QByteArray acc(*h1);                             /* Ghidra 681: copy param_2 → local_30 */
    acc.append(saltBlob);                            /* Ghidra 682 */
    QByteArray mid(acc);                             /* Ghidra 683: copy → local_res20 */
    /* Ghidra 684: ~QByteArray(local_30 = acc) — RAII thay thế. */
    QByteArray acc2(mid);                            /* Ghidra 685: copy → local_30 */
    acc2.append(*tee06);                             /* Ghidra 686 */
    /* QCryptographicHash::Sha256 == 4 (verified from PE assembly `41 b8 04 00 00 00`) */
    QByteArray digestOut;
    QCryptographicHash::hash(&digestOut, &acc2, 4);
    *outSlot = digestOut;
    /* Ghidra 690-692: ~QByteArray(local_res8/local_res20/local_28) —
     * RAII thay thế. */
    return outSlot;                                  /* Ghidra 693 */
}

/* C-linkage vftable bridges so `AndroidDecrypt.cpp` can wire `CAndroidDecryptSoterTee::vftable`
 * cleanly across translation units without duplicate class declarations. */
namespace {
void *soterTeeDtorThunk(::CAndroidDecryptTee *self, uint32_t flags) {
    if (!self) return nullptr;
    auto *s = reinterpret_cast<MsvcStdString *>(reinterpret_cast<char *>(self) + 0x30);
    freeMsvcStringHeapBlock(s);
    initEmptyMsvcString(s);
    if ((flags & 1U) != 0U) {
        thunk_FUN_140e3676c(self);
    }
    return self;
}
bool soterTeeInitThunk(::CAndroidDecryptTee *self) {
    return self ? reinterpret_cast<CAndroidDecryptSoterTee *>(self)->deriveHuk() : false;
}
bool soterTeeTransformThunk(::CAndroidDecryptTee *, void *, void *) { return false; }
bool soterTeeGkThunk(::CAndroidDecryptTee *self, void *params) {
    return (self && params)
        ? reinterpret_cast<CAndroidDecryptSoterTee *>(self)->getGatekeeperHmacKey(
              static_cast<SoterGkHmacParams *>(params))
        : false;
}
bool soterTeeRsaThunk(::CAndroidDecryptTee *self, void *params, void *, void *) {
    return (self && params)
        ? reinterpret_cast<CAndroidDecryptSoterTee *>(self)->getRsaKeyMaterial(
              static_cast<SoterRsaParams *>(params))
        : false;
}
bool soterTeeAesThunk(::CAndroidDecryptTee *self, void *params, void *) {
    return (self && params)
        ? reinterpret_cast<CAndroidDecryptSoterTee *>(self)->getAesKeyMaterial(
              static_cast<SoterAesParams *>(params))
        : false;
}
bool soterTeeInspectThunk(::CAndroidDecryptTee *, void *) { return false; }
} // namespace

/* Exact slot order verified from `AndroidDecryptOperations.cpp` (`FUN_1404496f0`):
 *   [0] +0x00 dtor
 *   [1] +0x08 initialize (deriveHuk)
 *   [2] +0x10 transformFscryptKey
 *   [3] +0x18 getGatekeeperHmacKey
 *   [4] +0x20 getRsaKeyMaterial
 *   [5] +0x28 getAesKeyMaterial
 *   [6] +0x30 inspectKeymasterBlobInfo */
extern "C" const CAndroidDecryptTeeVtbl g_soterTeeRealVftable = {
    &soterTeeDtorThunk,
    &soterTeeInitThunk,
    &soterTeeTransformThunk,
    &soterTeeGkThunk,
    &soterTeeRsaThunk,
    &soterTeeAesThunk,
    &soterTeeInspectThunk
};

} // namespace qunlocking
