/*
 * AndroidDecryptT6Tee.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\AndroidDecryptT6Tee.cpp
 * Nguồn tái tạo: ../src/05_tee_mtk_unisoc_soter_t6_trustos.c — 17 khối marker
 *   (dải VA 0x14045ec30..0x1404636b0, .c:696..4232):
 *   FUN_14045ec30, FUN_14045ec70, FUN_14045f3a0, FUN_14045f5a0,
 *   FUN_14045f700, FUN_14045f8a0, FUN_14045fb00, FUN_140460000,
 *   FUN_1404603d0, FUN_140461490, FUN_140462440, FUN_140462b70,
 *   FUN_140462bc0, FUN_140463600, FUN_140463630, FUN_140463660,
 *   FUN_1404636b0.
 * Subsystem: ARM TrustKernel T6 (ANDROID_TEE_TRUSTKERNEL_T6 = 4, sizeof
 *   0x70 B) — Keymaster & Gatekeeper FSS/RPMB Unwrapper: derive HMAC key từ
 *   socId (fold 2 nửa 16 B XOR + static blob 0x41cf3000 + HMAC-SHA256),
 *   decrypt OP-TEE keymaster_key_blob (HMAC-SHA256 theo từng candidate key +
 *   join 4 span FUN_1405db0c0), strip FSS header ("\0FSS"), derive candidate
 *   key ("TKCORE" + 12 B input → hash → patch UUIDv5-like + append 0xAB),
 *   load/decrypt tee_fs gatekeeper GSK ("meta."/"TKOSMETA" + "block0.") từ
 *   protect1/protect2/persist, load/decrypt Keymaster KSK từ RPMB
 *   ("8177F79ED57B394E965F20F6F211F46B/4B65796D6173746572204B534B00"), và
 *   các helper serialize QDataStream / deleting-dtor thunks ở đuôi unit.
 * Style: xem STYLE_GUIDE.md. Trung thành control flow + hằng số + literal;
 *   idiom Ghidra (QByteArray temp/copy, detach string, free heap temp,
 *   logger pair FUN_1400e1f80/FUN_140565240, vcall QTextStream) được fold
 *   theo §5 (RAII / qWarning / qCritical / qFatal / helper namespace ẩn).
 *
 * Mã QtMsgType trong các literal QMessageLogger: 2 = qWarning, 3 = qCritical,
 *   5 = QtSystemMsg/qFatal (0x172 = 370 trong FUN_1404603d0 .c:2510).
 * Literal file trong mọi QMessageLogger:
 *   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
 *   ⇒ mọi hàm có logger thuộc unit này (STYLE_GUIDE §4.1). Dòng logger gốc:
 *   41 (0x29), 61 (0x3d), 66 (0x42), 82 (0x52), 88 (0x58), 101 (0x65),
 *   106 (0x6a), 204 (0xcc), 215 (0xd7), 222 (0xde), 231 (0xe7), 250 (0xfa),
 *   264 (0x108), 269 (0x10d), 297 (0x129), 318 (0x13e), 331 (0x14b),
 *   339 (0x153), 344 (0x158), 358 (0x166), 364 (0x16c), 370 (0x172),
 *   377 (0x179), 390 (0x186), 396 (0x18c), 401 (0x191), 406 (0x196),
 *   438 (0x1b6).
 * Gán đơn vị (§4.1-§4.3): ec70/f3a0/f5a0/f8a0/fb00/603d0/61490/62440/62bc0
 *   có literal T6 ngay trong thân hàm; 60000/f700/62b70/ec30 theo call
 *   cluster T6 (INFERRED); 63600/63630/63660/636b0 VA-adjacent ngay sau
 *   62bc0 (trước Teegris 0x140463850 ở file 04), không literal/caller ⇒
 *   INFERRED thuộc T6 (§4.2/§4.3).
 * Bang chứng layout: android_decrypt_tee.h (ANDROID_TEE_TRUSTKERNEL_T6 = 4,
 *   sizeof 0x70 B; vft slot map) + precedent AndroidDecryptSoterTee.cpp
 *   (GkHmacParams +0x10/+0x30/+0x70/+0x90, freeMsvcStringHeapBlock, join
 *   idiom) + AndroidDecryptKinibiTee.cpp/AndroidDecryptTeegrisTee.cpp (ext
 *   decl FUN_1405db0c0) + AndroidDecryptTrustedCoreTee.cpp (FUN_14047ed10 +
 *   PTR_143021428) + AndroidDecryptFuchsiaTee.cpp (FUN_140388140 salt/key).
 *
 * Ghidra: `*(int*)(ba + 4)` / `*(int*)(ba->d + 4)` = QArrayData.size → viết
 *   `.size()` / `.isEmpty()`; QByteArray/QString/QVariant stand-in xem
 *   crypto_engine.h (không biên dịch — reconstruction source-level).
 */

#include "qunlocking/android_decrypt_tee.h"
#include "qunlocking/crypto_engine.h"

#include <stdint.h>
#include <string.h>

/* ---- ext khai báo (hàm ngoài tập carved — MSVC CRT / Qt5 / OpenSSL) ---- */

void _invalid_parameter_noinfo_noreturn(void); /* ext: MSVC noreturn assert */
void  FUN_1404571c0(void);                    /* ext: MSVC length guard (noreturn) — 4571c0 */
void  FUN_140313790(void);                    /* ext: MSVC throw (noreturn) — 313790 */
void  FUN_1400eab20(void);                    /* ext: MSVC length/bad-alloc throw (noreturn) */
void *FUN_140e361a4(size_t size);              /* ext: operator new */
void  thunk_FUN_140e3676c(void *block);        /* ext: operator delete */

/* ext: MsvcStdString ctor từ (data,len) — Ghidra FUN_1400ff800
 * (TrustedCoreTee.cpp:53; call-site unit này .c:795/.c:809/.c:823/.c:1339/
 * .c:1353/.c:1608). */
void *FUN_1400ff800(MsvcStdString *out, const void *data, size_t len);

/* ext: copy n byte → dst (trả dst) — Ghidra FUN_140295800 (TrustedCoreTee.cpp:56). */
longlong *FUN_140295800(longlong *dst, const void *src, size_t n);

/* ext: MsvcStdString copy-assign — Ghidra FUN_14030e920 (TrustedCoreTee.cpp:60). */
void FUN_14030e920(MsvcStdString *dst, const MsvcStdString *src);

/* ext: derive(salt, key) → MsvcStdString out — Ghidra FUN_140388140
 * (FuchsiaTee.cpp:59; call-site unit này .c:1354: (out, ctx=local_res8 noise,
 * salt8, key17)). INFERRED: chữ ký + ctx noise. */
void FUN_140388140(MsvcStdString *out, void *ctx, MsvcStdString *salt8,
                   MsvcStdString *key17);

/* ext: MsvcStdString grow + resize n byte fill ch — Ghidra FUN_14030e3d0
 * (TrustedCoreTee.cpp:64; tham số 3 = register noise). */
void FUN_14030e3d0(MsvcStdString *str, uint64_t n, uint64_t reservedNoise,
                   uint64_t n2, char ch);

/* ext: MsvcStdString reserve/resize n byte fill ch — Ghidra FUN_1403d2fd0
 * (SoterTee.cpp:61). */
void FUN_1403d2fd0(MsvcStdString *str, uint64_t reserveSize, char fill);

/* ext: join/assemble span — Ghidra FUN_1405db0c0 (CryptContext.cpp:89;
 * precedent miui_password_cracker.h:166 + KinibiTee.cpp:508-518: return =
 * số byte ghi, sau đó resize out). */
undefined8 *FUN_1405db0c0(int count, const void *d3, uint64_t n3,
                         const void *d4, uint64_t n4, void *outData,
                         uint64_t outSize, const void *d5, uint64_t n5,
                         const void *d6, uint64_t n6, const void *d7,
                         uint64_t n7);

/* ext: tra tag trong cây keymaster → content string — Ghidra FUN_14047ed10
 * (TrustedCoreTee.cpp:73; INFERRED: (inData, out MsvcStdString, mode tag,
 * vtable)) + hằng vtable. */
void *FUN_14047ed10(longlong *inData, MsvcStdString *out, uint32_t mode,
                   const void *vtable);
extern const void *PTR_143021428;               /* ext: vtable constant */

/* ext: QByteArray::toStdString (sret) — precedent TrustedCoreTee.cpp:68. */
MsvcStdString *QByteArray_toStdString(QByteArray *ba, MsvcStdString *out);

/* ext: vector realloc-push — Ghidra FUN_1403cb970 (call-site 60000 .c:1739/
 * .c:1778, 62b70 .c:3672; INFERRED: (vector header @+0x48, end slot, src MsvcStdString)). */
void FUN_1403cb970(longlong *vectorHeader, longlong *end, longlong *src);

/* ext: MSVC length/overflow guards & STL string/map/filesystem helpers (T6b) */
void FUN_1400e7ad0(void);                    /* ext: MSVC string max_size throw (noreturn) */
void FUN_14010ca90(void);                    /* ext: MSVC map max_size throw (noreturn) */
void FUN_140293c50(void *dst, const void *src); /* ext: MsvcStdString copy-ctor */
void FUN_1400f47c0(void *strObj, void *data, uint64_t cap);
                                             /* ext: MsvcStdString heap dealloc helper */
void FUN_1400f48a0(void *strObj);            /* ext: MsvcStdString dtor/reset */
void FUN_1400f4840(void *strObj);            /* ext: MsvcStdString dtor/reset variant */
MsvcStdString *FUN_140305a70(MsvcStdString *str, uint64_t addSize,
                             uint64_t reservedNoise, const void *src,
                             uint64_t srcSize);
                                             /* ext: MsvcStdString grow+append slow path */
MsvcStdString *FUN_140434dc0(MsvcStdString *out, uint64_t reservedNoise,
                             const void *lhsObj, const void *lhsData,
                             size_t lhsLen, const void *rhsData,
                             size_t rhsLen); /* ext: std::operator+ string concat */
MsvcStdString *FUN_14041d340(MsvcStdString *out, MsvcStdString *lhs,
                             const char *hexCstr);
                                             /* ext: hex-decode/append path segment (.c:3396/3417) */

/* ext: MSVC std::_Tree<std::map<std::string, std::string>> helpers
 * (xem AndroidDecryptFuchsiaTee.cpp:42/584/1040/1293/1568) */
void  FUN_1403386c0(void *map, void *allocRef, void *rootNode);
                                             /* ext: _Tree::_Erase_tree */
void  FUN_140339490(void *pairKeyVal);       /* ext: pair<const string, string> dtor */
uint  FUN_140439ee0(void *map, const void *key, const void *nodeKey);
                                             /* ext: _Tree key_compare helper */
void *FUN_1404590d0(void *allocRef, uint64_t count);
                                             /* ext: alloc 0x60-byte _Tree_node */
void  FUN_140458020(void *map, void *lookupOut, const MsvcStdString *key);
                                             /* ext: _Tree::_Find_lower_bound */
MsvcStdString *FUN_1404588b0(void *map, const MsvcStdString *key);
                                             /* ext: std::map::operator[] */
void *FUN_140458c90(void *map, void *insertHint, void *newNode);
                                             /* ext: _Tree::_Emplace_hint / RB-fixup */

/* ext: VFS / image reader tại *(this + 0x08) (AndroidDecrypt.cpp:3115-3123) */
void *FUN_14041a850(void *fsHandle, void *outVec, void *param3, void *param4);
                                             /* ext: list mount/partition pairs */
void *FUN_14041a3c0(void *fsHandle, void *outVec);
                                             /* ext: list directory entries */
MsvcStdString *FUN_14041bb10(void *fsHandle, MsvcStdString *outContent,
                             const MsvcStdString *fullPath, uint64_t maxBytes);
                                             /* ext: read file content into MsvcStdString */
void  FUN_140313b00(void *vec, void *begin, uint64_t capCount);
                                             /* ext: vector<string> deallocate buffer */
void  FUN_14030de00(void *begin, void *end); /* ext: destroy range [begin, end) of string */

/* ext: OP-TEE RPMB frame parser & AES-ECB FEK unwrapper
 * (src/06:14133..14754; structs.h §7 OpTeeRpmb_decryptFileFrames = FUN_14048ab20) */
void *FUN_14048aa00(void *outRpmbVec, QByteArray *rpmbData);
void *FUN_14048b7b0(const void *rpmbVec, const MsvcStdString *targetPath);
MsvcStdString *FUN_14048ab20(void *rpmbEntry, MsvcStdString *outPlain,
                             const MsvcStdString *keyStr);
MsvcStdString *FUN_14048b470(MsvcStdString *outFek, const MsvcStdString *efek,
                             const MsvcStdString *hmacKeyStr);

/* ext: .rdata constants cho T6 tee_fs & RPMB KSK paths */
extern const char DAT_1418febb0;             /* ext: suffix #0 (1 B, vd. "0"/"1") */
extern const char DAT_141902860;             /* ext: suffix #1 */
extern const char DAT_1419069d8;             /* ext: "/" path separator (1 B, 0x2f) */
extern const char DAT_141cf324c;             /* ext: tee_fs subdir candidate #0 */
extern const char DAT_141cf3250;             /* ext: tee_fs subdir candidate #1 */
extern const char *PTR_DAT_1434e8820;        /* ext: tee_fs parent dir segment */
extern const char *PTR_DAT_1434e8828;        /* ext: tee_fs gatekeeper TA UUID dir */
extern const char *PTR_s_8177F79ED57B394E965F20F6F211F46B_1434e8810;
                                             /* ext: Keymaster TA UUID hex */
extern const char *PTR_s_4B65796D6173746572204B534B00_1434e8818;
                                             /* ext: "Keymaster KSK\0" hex */

/* ext: Qt5 QUuid + QDataStream + QCryptographicHash + logger (provided by qt_ghidra_compat.h) */
QTextStream &qFatal(void);                   /* ext: QtMsgType 5 (.c:2510 line 0x172) */

/* ext: OpenSSL — EVP_sha256 + HMAC (PhysicalCracker.cpp:124-127). */
const void *EVP_sha256();
unsigned char *HMAC(const void *evp_md, const void *key, int keyLen,
                    const unsigned char *data, int dataLen, unsigned char *md,
                    int *mdLen);

/* ext: MSVC STL */
namespace std { void _Xlength_error(const char *what); }

namespace qunlocking {

/* ============================================================================
 * Layout INFERRED (offset Ghidra param_1/param_2 — không có alias §7 riêng;
 * tên lớp CAndroidDecryptT6Tee theo unit, analog CAndroidDecryptSoterTee):
 *
 * CAndroidDecryptT6Tee (0x70 B — android_decrypt_tee.h
 *   ANDROID_TEE_TRUSTKERNEL_T6 = 4):
 *   +0x00 vftable (CAndroidDecryptTee base: [0] dtor, [1] initialize,
 *         [2] transformFscryptKey, [3] getGatekeeperHmacKey,
 *         [4] getAesKeyMaterial, [5] getRsaKeyMaterial,
 *         [6] inspectKeymasterBlobInfo)
 *   +0x08..+0x17 UNKNOWN (16 B)
 *   +0x18 CAndroidDecryptPlatform *m_platform (FUN_140415a30 = getPlatformData
 *         gọi với nó làm this — AndroidDecryptPlatform.cpp:341; request 0 & 6
 *         trong 60000 .c:1683/.c:1686)
 *   +0x28 MsvcStdString m_masterKey (size@+0x38, capacity@+0x40; assign
 *         60000 .c:1698, đọc f8a0 .c:1333-1391)
 *   +0x48 MsvcStdVectorBytes m_candidateKeys — vector<MsvcStdString>, phần
 *         tử 0x20 B (begin@+0x48, end@+0x50, cap_end@+0x58; ec70 iterate
 *         .c:824-826, push 60000 .c:1717/1737-1756/1776-1795)
 *   +0x60..+0x6F UNKNOWN (sizeof class 0x70).
 *
 * T6BlobView {data@+0x00, size@+0x08} — view keymaster blob đưa vào ec70
 *   (param_2) — cùng shape SoterBlobView (SoterTee.cpp:125).
 * T6GkHmacParams — struct tham số f8a0 (vft [3] INFERRED): +0x00 handle
 *   data, +0x08 size (phải = 0x3a), +0x10 std::string OUT = copy m_masterKey
 *   (.c:1386-1391), +0x30 std::string OUT = FUN_140388140(salt8, key17)
 *   (.c:1354-1355), +0x70 OUT hmac material (min(0x20, size-0x19) B tại
 *   handle+0x19), +0x90 dword flags = 0 — cùng layout SoterGkHmacParams
 *   nhưng +0x30 là derivedKey thay header19.
 * T6AesParams — struct tham số fb00 (vft [4] INFERRED, cùng shape
 *   SoterAesParams nhưng không field58): +0x00 data, +0x08 size, +0x60 cây
 *   tag (param_2[0xc] → FUN_14047ed10 .c:1536), +0x68 OUT string
 *   (param_2+0xd .c:1609).
 * ============================================================================ */

/* Keymaster blob view {data, size} — size ≥ 0x5d mới decrypt (.c:771). */
struct T6BlobView {
    const uint8_t *data;   /* +0x00 */
    uint64_t       size;   /* +0x08 */
};

/* Tham số getGatekeeperHmacKey — Ghidra param_2 của FUN_14045f8a0
 * (longlong*). */
struct T6GkHmacParams {
    const uint8_t *data;             /* +0x00 — password_handle_t */
    uint64_t       size;             /* +0x08 — phải = 0x3a (.c:1334) */
    MsvcStdString  masterKeyCopy;    /* +0x10 OUT — copy m_masterKey (.c:1391) */
    char           pad18[0x18];      /* +0x18..+0x2F UNKNOWN */
    MsvcStdString  derivedKey;       /* +0x30 OUT — FUN_140388140(.c:1355) */
    char           pad48[0x20];      /* +0x48..+0x6F UNKNOWN */
    char           hmacMaterial[0x20];/* +0x70 OUT — min(0x20,size-0x19) B */
    uint32_t       flags;            /* +0x90 — = 0 khi thành công (.c:1400) */
};

/* Tham số getAesKeyMaterial — Ghidra param_2 của FUN_14045fb00. */
struct T6AesParams {
    const uint8_t *data;             /* +0x00 — keymaster blob */
    uint64_t       size;             /* +0x08 */
    char           pad10[0x50];      /* +0x10..+0x5F UNKNOWN */
    void          *tagTree;          /* +0x60 — param_2[0xc] → FUN_14047ed10 */
    MsvcStdString  keyMaterialOut;   /* +0x68 OUT — param_2+0xd (.c:1609) */
};

/* INFERRED: node 0x60 B của ec30 — +0x00/+0x08/+0x10 = self (sentinel tự
 * trỏ), word@+0x18 = 0x0101. Danh tính container UNKNOWN (Ghidra render word
 * thô); caller duy nhất @3056 ∈ FUN_140461490 (T6 — loadGatekeeperKeyFiles,
 * qWarning "Failed loading gatekeeper key files" .c:3052) ⇒ INFERRED: alloc
 * node container key-file. */
struct T6NodeBlock {
    T6NodeBlock *self0;      /* +0x00 = self (.c:705) */
    T6NodeBlock *self1;      /* +0x08 = self (.c:706) */
    T6NodeBlock *self2;      /* +0x10 = self (.c:707) */
    uint16_t     flag0101;   /* +0x18 = 0x0101 (.c:708) */
    char         pad1a[0x46];/* +0x1A..+0x5F UNKNOWN (block 0x60 B) */
};

/* ec30 out slot: {node@+0x00, word@+0x08} — ec30 zero cả hai rồi ghi node;
 * caller 603d0 check word[1] (= local_1a0) == 0 sau gọi (.c:1898). */
struct T6NodeSlot {
    T6NodeBlock *node;       /* +0x00 */
    uint64_t     word8;     /* +0x08 — ec30 zero; 603d0 check (.c:1898) */
};

/* ---- ext (T6b — forward decl; định nghĩa append sau trong file này) ---- */

/* Ghidra .c:1822: param_2 = return slot (default-construct trên các return
 * path .c:1907/2170/2236/2247/2568), param_3 = hmacKey, param_4 forwarding
 * FUN_140461490 (.c:1897). */
QByteArray *FUN_1404603d0(longlong self, QByteArray *outSlot,
                         QByteArray *hmacKey, void *param4);
                                                  /* ext: T6b FUN_1404603d0 @1818 */
/* Ghidra .c:3356: param_2 = return slot, param_3 = hmacKey, param_4 =
 * platformData6 INPUT (đọc .c:3458 FUN_14048aa00). */
QByteArray *FUN_140462440(longlong self, QByteArray *outSlot,
                         QByteArray *hmacKey, QByteArray *platformData6);
                                                  /* ext: T6b FUN_140462440 @3354 */
void FUN_140462b70(longlong *vectorHeader, longlong *src);
                                                  /* ext: T6b FUN_140462b70 @3647 —
                                                   * push_back vector@+0x48 */

/* ---- helpers temp MsvcString (Ghidra init rỗng/detach/free heap temp —
 *      fold theo STYLE_GUIDE §5; cùng hình AndroidDecryptSoterTee.cpp:227-267) ---- */
namespace {

/* Ghidra init string rỗng (data=0, size=0, SSO cap 0xF). */
void initEmptyMsvcString(MsvcStdString *s)
{
    s->u.heap_ptr = nullptr;
    s->size = 0;
    s->capacity = 0xF;
    s->u.inline_buf[0] = '\0';
}

/* Ghidra detach idiom (cap > 0xF ⇒ heap ptr, ngược lại inline buf). */
char *stringData(MsvcStdString *s)
{
    return (s->capacity > 0xF) ? s->u.heap_ptr : s->u.inline_buf;
}

/* Ghidra free heap temp idiom — capacity > 0xF ⇒ header word tại data-8 khi
 * capacity+1 > 0xFFF (sanity 0x1F → _invalid_parameter_noinfo_noreturn),
 * ngược lại free thẳng (SoterTee.cpp:248-265). */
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

/* Ghidra .c:846-886: dựng MsvcStdString từ buffer — idiom MSVC
 * std::string(ptr,len): len == 0 ⇒ rỗng SSO; len ≥ 0x10 ⇒ cap =
 * max(len|0xF, 0x16), alloc new(cap+1) khi cap+1 < 0x1000, ngược lại
 * new(cap+0x28) + align 0x20 ((raw+0x27)&~0x1F) + raw word tại data-8;
 * memmove + NUL-terminate. */
void initMsvcStringFromBytes(MsvcStdString *s, const char *src, uint64_t len)
{
    s->u.heap_ptr = nullptr;
    s->size = 0;
    s->capacity = 0xF;                       /* Ghidra 849-855 */
    if (len == 0) {
        s->u.inline_buf[0] = '\0';
        return;
    }
    if (0x10 <= len) {                        /* Ghidra 856 */
        uint64_t cap = len | 0xF;            /* Ghidra 857 */
        if (cap < 0x16) cap = 0x16;           /* Ghidra 858-860 */
        const uint64_t allocBytes = cap + 1;  /* Ghidra 861 */
        if (allocBytes < 0x1000) {            /* Ghidra 862 */
            s->u.heap_ptr = reinterpret_cast<char *>(FUN_140e361a4(allocBytes));
            s->capacity = cap;                /* Ghidra 864 */
        }
        else {
            if (cap + 0x28 <= allocBytes)    /* Ghidra 867 — overflow noise */
                FUN_1400eab20();
            void *raw = FUN_140e361a4(cap + 0x28);   /* Ghidra 871 */
            if (raw == nullptr)               /* Ghidra 872 → LAB_14045f27e */
                _invalid_parameter_noinfo_noreturn();
            s->u.heap_ptr = reinterpret_cast<char *>(
                (reinterpret_cast<uintptr_t>(raw) + 0x27) &
                ~static_cast<uintptr_t>(0x1F));         /* Ghidra 873 */
            reinterpret_cast<void **>(s->u.heap_ptr)[-1] = raw; /* Ghidra 875 */
            s->capacity = cap;                /* Ghidra 876 */
        }
    }
    char *dst = (s->capacity > 0xF) ? s->u.heap_ptr : s->u.inline_buf; /* Ghidra 879-882 */
    memmove(dst, src, len);                   /* Ghidra 883 */
    s->size = len;                            /* Ghidra 884 */
    dst[len] = '\0';                          /* Ghidra 885 */
}

} // namespace

/* ============================================================================
 * CAndroidDecryptT6Tee — ANDROID_TEE_TRUSTKERNEL_T6 (0x70 B,
 * android_decrypt_tee.h). Slot [1]/[3]/[4] INFERRED từ layout param_2 +
 * chữ ký return bool — không có vftable trong vùng carved (caller ở unit
 * detect FUN_1403ecf60). Slot [2]/[5]/[6] + dtor thuộc T6b.
 * ============================================================================ */
class CAndroidDecryptT6Tee : public CAndroidDecryptTee {
public:
    /* vft [1] INFERRED — return = candidate vector khác rỗng (.c:1808-1815);
     * param_2/param_3 không dùng trong thân hàm (Ghidra), param_4 forwarding
     * vào FUN_1404603d0 (.c:1693). */
    bool initialize(void *param2, void *param3, void *param4);

    bool getGatekeeperHmacKey(T6GkHmacParams *params);   /* FUN_14045f8a0 [3] */
    bool getAesKeyMaterial(T6AesParams *params);          /* FUN_14045fb00 [4] */

private:
    /* helper decryptKeymasterBlob — FUN_14045ec70 (analog Soter
     * decryptKeymasterBlob). Return: 1 = candidate hợp lệ, 0 = không. */
    bool decryptKeymasterBlob(const T6BlobView *blob, MsvcStdString *out);

    /* deriveSocIdKey — FUN_14045f3a0 (self param_1 không dùng). */
    QByteArray *deriveSocIdKey(QByteArray *out, const QByteArray *socId);

    /* deriveCandidateKey — FUN_14045f700 (free/static helper — Ghidra 2 param
     * (out=param_1, data=param_2), KHÔNG this; consume param_2 — Ghidra
     * ~QByteArray(param_2) .c:1304). */
    static QByteArray *deriveCandidateKey(QByteArray *out, QByteArray *data);

    /* push_back inline vector@+0x48 — Ghidra 1737-1756 ≡ 1776-1795 (fold
     * 2 block verbatim thành helper). SRC NON-CONST: move-reset khi copy
     * inline (src.size=0, cap=0xF, byte0=0 — Ghidra 1746-1751). */
    void pushCandidateKeyInline(MsvcStdString *src);

    /* stripFssHeader — FUN_14045f5a0: free helper (single param tại cả
     * 2 call-site .c:2444/.c:3558 — không có this). */
public:
    static bool stripFssHeader(QByteArray *ba);

    /* initNodeSlot — FUN_14045ec30: free helper (out slot, không this). */
    static T6NodeSlot *initNodeSlot(T6NodeSlot *out);

private:

    char                    pad08[0x10];    /* +0x08..+0x17 — +0x08 = fs/image reader handle (61490 .c:2734/3012/3064) */
    CAndroidDecryptPlatform *m_platform;     /* +0x18 */
    char                    pad20[0x08];    /* +0x20..+0x27 — EngineRef controlBlock */
    MsvcStdString           m_masterKey;     /* +0x28 — Gatekeeper GSK / master key */
    MsvcStdVectorBytes       m_candidateKeys;/* +0x48 — vector<MsvcStdString> (KSK + derived TKCORE keys) */
    char                    pad60[0x10];    /* +0x60..+0x6F (alloc 0x70 = 0x10 ctrl + 0x60 object) */
};

/* ============================================================================
 * Layout phụ trợ cho T6b (603d0 / 61490 / 62440 / 62bc0 / 63660 / 636b0) —
 * INFERRED từ offset Ghidra & đối chiếu AndroidDecryptFuchsiaTee.cpp /
 * AndroidDecryptTeegrisTee.cpp:
 * ============================================================================ */

/* Node cây std::map<std::string, std::string> (0x60 B — khớp T6NodeBlock 0x60 B
 * của ec30: sentinel head có left=parent=right=self, color=1, isNil=1 → 0x0101
 * tại +0x18; xem FuchsiaTee.cpp:134-143 EntryNode). */
struct T6FileMapNode {
    T6FileMapNode *left;     /* +0x00 (node[0]) */
    T6FileMapNode *parent;   /* +0x08 (node[1] — trên head_node = root) */
    T6FileMapNode *right;    /* +0x10 (node[2]) */
    uint8_t        color;    /* +0x18 */
    uint8_t        isNil;    /* +0x19 — != 0 trên head sentinel */
    char           pad1a[6]; /* +0x1A..+0x1F */
    MsvcStdString  key;      /* +0x20 (node + 4 qwords) */
    MsvcStdString  value;    /* +0x40 (node + 8 qwords) */
};

struct T6TreeLookupResult {  /* OUT của FUN_140458020 (.c:2064) */
    T6FileMapNode *node;     /* +0x00 */
    uint64_t       placeRight;/* +0x08 */
    T6FileMapNode *bound;    /* +0x10 */
};

struct T6TreeInsertHint {    /* IN của FUN_140458c90 (.c:2121-2123 / .c:3202) */
    T6FileMapNode *node;     /* +0x00 */
    uint64_t       placeRight;/* +0x08 */
};

/* Phần tử 0x40 B của vector trả về bởi FUN_14041a850 (.c:2734): cặp
 * {partitionName, mountPath}. */
struct T6MountEntry {
    MsvcStdString name;      /* +0x00 ("protect1" / "protect2" / "persist") */
    MsvcStdString path;      /* +0x20 */
};

struct T6MountVector {
    T6MountEntry *begin;     /* +0x00 */
    T6MountEntry *end;       /* +0x08 */
    T6MountEntry *capEnd;    /* +0x10 */
};

struct T6StringVector {      /* OUT của FUN_14041a3c0 (.c:3012) */
    MsvcStdString *begin;    /* +0x00 */
    MsvcStdString *end;      /* +0x08 */
    MsvcStdString *capEnd;   /* +0x10 */
};

/* Phần tử 0x108 B của vector RPMB trả về bởi FUN_14048aa00 (.c:3458):
 * 0x100 B header/frame + QByteArray tại +0x100 (.c:3472-3478). */
struct T6RpmbFileEntry {
    uint8_t    header[0x100];/* +0x00..+0xFF */
    QByteArray data;         /* +0x100 */
};

struct T6RpmbFileVector {
    T6RpmbFileEntry *begin;  /* +0x00 */
    T6RpmbFileEntry *end;    /* +0x08 */
    T6RpmbFileEntry *capEnd; /* +0x10 */
};

/* Blob 0x20 B của FUN_140463660 / FUN_1404636b0 (mirror TeegrisUuidBlob &
 * TeegrisSpan — AndroidDecryptTeegrisTee.cpp:188-199). */
struct T6UuidTaBlob {
    QUuid uuid;              /* +0x00 (16 B) */
    char  taName[16];        /* +0x10 (16 B, zero-padded C-string) */
};

struct T6RawSpan {
    const char *data;        /* +0x00 */
    uint64_t    size;        /* +0x08 (Ghidra đọc *(int*)(span + 1)) */
};

/* Forward decls nội bộ T6b cho FUN_1404603d0 gọi FUN_140461490 & FUN_140462bc0. */
MsvcStdMapHeader *FUN_140461490(longlong self, MsvcStdMapHeader *outMap,
                                QByteArray *hmacKey, void *param4);
bool FUN_140462bc0(int fileType, const MsvcStdString *encryptedData,
                   const MsvcStdString *hmacKeyStr, MsvcStdString *inoutEfek,
                   MsvcStdString *outPlain);

/* ============================================================================
 * [VA: 0x14045ec30 | MOBILeditForensic.exe.c:725036 | FUN_14045ec30]
 * Reconstructed: CAndroidDecryptT6Tee::initNodeSlot (free helper — Ghidra
 *                param_1 = OUT slot, không dùng this)
 * Original unit: AndroidDecryptT6Tee.cpp
 * Evidence:      caller duy nhất .c:3056 ∈ FUN_140461490 (T6 — loadGatekeeperKeyFiles;
 *                qWarning "Failed loading gatekeeper key files" .c:3052, line
 *                0x1b6 = 438). ec30 không có logger riêng ⇒ gán T6 theo caller
 *                cluster (INFERRED §4.2/§4.3).
 * Ghidra: zero param_1[0..1] (.c:702-703); node = FUN_140e361a4(0x60) (.c:704);
 *   node[0..2] = node (.c:705-707); word@+0x18 = 0x0101 (.c:708); *out = node
 *   (.c:709); return param_1 (.c:710). Danh tính container UNKNOWN — node sentinel
 *   tự trỏ ×3 + flag 0x0101 ⇒ INFERRED alloc node container key-file.
 * ============================================================================ */
T6NodeSlot *CAndroidDecryptT6Tee::initNodeSlot(T6NodeSlot *out)
{
    out->node = nullptr;                              /* Ghidra 702 */
    out->word8 = 0;                                   /* Ghidra 703 */
    T6NodeBlock *node =
        reinterpret_cast<T6NodeBlock *>(FUN_140e361a4(0x60));   /* Ghidra 704 */
    node->self0 = node;                               /* Ghidra 705 */
    node->self1 = node;                               /* Ghidra 706 */
    node->self2 = node;                               /* Ghidra 707 */
    node->flag0101 = 0x0101;                          /* Ghidra 708 */
    out->node = node;                                 /* Ghidra 709 */
    return out;                                       /* Ghidra 710 */
}

/* ============================================================================
 * [VA: 0x14045ec70 | MOBILeditForensic.exe.c:725054 | FUN_14045ec70]
 * Reconstructed: CAndroidDecryptT6Tee::decryptKeymasterBlob (helper riêng —
 *                Ghidra param_1 = this, param_2 = T6BlobView*, param_3 = OUT)
 * Original unit: AndroidDecryptT6Tee.cpp (literal T6 ngay thân hàm .c:774/.c:1059)
 * Evidence:      QMessageLogger line 0x108 = 264 ("keymaster_key_blob too small"),
 *                0x10d = 269 ("Unknown keymaster_key_blob protection"). Caller
 *                FUN_14045fb00 .c:1471 cast (char) return: 0 ⇒ qWarning "Failed
 *                decrypting OP-TEE keymaster_key_blob".
 * Ghidra: size < 0x5d ⇒ qWarning too small (.c:771-777) ⇒ false; data[0] ≥ 2 ⇒
 *   qWarning unknown protection (.c:1057-1062) ⇒ false. Ngược lại: iv = data+1,
 *   ivLen = min(size-1, 0x40) (.c:781-785); str1 = (data+0x41, min(size-0x41,
 *   0xc)) (.c:786-795); str2 = (data+0x4d, min(size-0x4d, 0x10)) (.c:796-809);
 *   str3 = (data+0x5d, size-0x5d) (.c:810-823). Duyệt vector candidate keys
 *   @this+0x48 (end @this+0x50, bước 0x20 B = MsvcStdString) (.c:824-826):
 *   HMAC-SHA256(EVP_sha256, cand, iv, ivLen, buf64, &outLen=0x40) (.c:829-845)
 *   → dựng hmac string từ buf64 (.c:846-886, inline ≡ FUN_1400ff800) → pre-resize
 *   outLocal = str3n byte '\0' (.c:907-925) → join 4 span FUN_1405db0c0(0, str3,
 *   hmac, str1, str2, outLocal, ..., 0, 0) (.c:926-933) → co/duỗi outLocal = len
 *   (.c:934-957) → move outLocal → *out (.c:958-977) → out.size ≠ 0 ⇒ free hmac,
 *   return 1; hết candidate ⇒ return 0 (.c:989-1016); epilogue free str3/str2/str1
 *   (.c:1017-1055). Tail .c:1064-1068 = CONCAT44 + vcall stream (logger epilogue
 *   noise) — caller cast (char) ⇒ 0.
 * ============================================================================ */
bool CAndroidDecryptT6Tee::decryptKeymasterBlob(const T6BlobView *blob,
                                               MsvcStdString *out)
{
    const uint8_t *data = blob->data;                 /* Ghidra *param_2 (.c:779) */
    const uint64_t size = blob->size;                  /* Ghidra param_2[1] (.c:770) */
    const char *iv;                                   /* Ghidra local_c0 (.c:785) */
    uint64_t ivLen;                                    /* Ghidra local_88/uVar16 (.c:781-784) */

    /* str1/str2/str3 dựng MỘT lần trước vòng lặp (Ghidra .c:786-823). */
    MsvcStdString str1;                               /* Ghidra local_e0..local_c8 */
    MsvcStdString str2;                               /* Ghidra local_100..local_e8 */
    MsvcStdString str3;                               /* Ghidra local_120..local_108 */

    if (size < 0x5d) {                                /* Ghidra 771 */
        /* QMessageLogger — AndroidDecryptT6Tee.cpp:264 (0x108), QtMsgType 2 */
        qWarning() << "keymaster_key_blob too small";
        return false;                                  /* Ghidra 1064-1068 noise ⇒ 0 */
    }
    if (data[0] >= 2) {                              /* Ghidra 780 */
        /* QMessageLogger — AndroidDecryptT6Tee.cpp:269 (0x10d), QtMsgType 2 */
        qWarning() << "Unknown keymaster_key_blob protection";
        return false;                                  /* Ghidra 1064-1068 noise ⇒ 0 */
    }

    /* Ghidra 781-785: iv = data+1, ivLen = min(size-1, 0x40). */
    ivLen = (size - 1 < 0x40) ? (size - 1) : 0x40;
    iv = reinterpret_cast<const char *>(data) + 1;

    /* Ghidra 786-795: str1 = (data+0x41, min(size-0x41, 0xc)). */
    uint64_t str1Len = 0xc;
    if (size - 0x41 < 0xc) str1Len = size - 0x41;
    memset(&str1, 0, sizeof(str1));                   /* Ghidra 790-793 pre-zero */
    FUN_1400ff800(&str1, reinterpret_cast<const char *>(data) + 0x41, str1Len);

    /* Ghidra 796-809: str2 = (data+0x4d, min(size-0x4d, 0x10)); guard size<0x4d. */
    if (size < 0x4d) FUN_1404571c0();                 /* Ghidra 796-799 noreturn */
    uint64_t str2Len = 0x10;
    if (size - 0x4d < 0x10) str2Len = size - 0x4d;
    memset(&str2, 0, sizeof(str2));                   /* Ghidra 805-808 pre-zero */
    FUN_1400ff800(&str2, reinterpret_cast<const char *>(data) + 0x4d, str2Len);

    /* Ghidra 810-823: str3 = (data+0x5d, size-0x5d); guard size<0x5d. Ternary
     * len==-1 (.c:815-818) là mid-guard noise — size ≥ 0x5d nên luôn = size-0x5d. */
    if (size < 0x5d) FUN_1404571c0();                 /* Ghidra 810-813 noreturn */
    uint64_t str3Len = size - 0x5d;
    memset(&str3, 0, sizeof(str3));                   /* Ghidra 819-822 pre-zero */
    FUN_1400ff800(&str3, reinterpret_cast<const char *>(data) + 0x5d, str3Len);

    /* Ghidra 824-826: duyệt vector candidate keys @this+0x48 (begin) → this+0x50
     * (end); bước 0x20 B/element = MsvcStdString (Ghidra puVar5 + 4 word .c:1012). */
    MsvcStdString *cand =
        reinterpret_cast<MsvcStdString *>(m_candidateKeys.begin);
    const MsvcStdString *const candEnd =
        reinterpret_cast<const MsvcStdString *>(m_candidateKeys.end);
    bool found = false;

    for (; cand != candEnd; ++cand) {
        MsvcStdString hmac;                           /* Ghidra local_148..local_130 */
        MsvcStdString outLocal;                       /* Ghidra local_168..local_150 */
        unsigned char buf64[64];                       /* Ghidra local_78[8] (.c:829-836) */
        int outLen = 0x40;                            /* Ghidra local_res20[0] (.c:837) */

        /* Ghidra 829-845: zero buf64; HMAC-SHA256(EVP_sha256, cand, iv, ivLen). */
        memset(buf64, 0, sizeof(buf64));
        const char *candData = (cand->capacity > 0xF)
            ? cand->u.heap_ptr : cand->u.inline_buf;   /* Ghidra 839-842 detach */
        const int keyLen = static_cast<int>(cand->size);  /* Ghidra uVar1 = *(int*)(cand+0x10) */
        HMAC(EVP_sha256(), candData, keyLen,
             reinterpret_cast<const unsigned char *>(iv),
             static_cast<int>(ivLen), buf64, &outLen);   /* Ghidra 843-844 */
        const uint64_t written = static_cast<uint64_t>(outLen);   /* Ghidra 845 */

        /* Ghidra 846-886: dựng hmac string từ buf64 — inline ≡ FUN_1400ff800
         * (idiom std::string(ptr,len)); fold qua initMsvcStringFromBytes. */
        initMsvcStringFromBytes(&hmac, reinterpret_cast<const char *>(buf64), written);

        /* Ghidra 887-906: detach 4 span (data, size) cho join. */
        const char *str3d = stringData(&str3);  const uint64_t str3n = str3.size;
        const char *hmacd = stringData(&hmac);  const uint64_t hmacn = hmac.size;
        const char *str1d = stringData(&str1);  const uint64_t str1n = str1.size;
        const char *str2d = stringData(&str2);  const uint64_t str2n = str2.size;

        /* Ghidra 907-925: init outLocal rỗng rồi pre-resize = str3n byte '\0'. */
        initEmptyMsvcString(&outLocal);
        if (str3n == 0) {
            outLocal.size = 0;                         /* Ghidra 913-917 noise */
        }
        else if (0xF < str3n) {
            FUN_14030e3d0(&outLocal, str3n, 0 /* Ghidra bVar3 = 0 — register noise */,
                         str3n, '\0');                  /* Ghidra 919 */
        }
        else {
            outLocal.size = str3n;                     /* Ghidra 922 */
            memset(outLocal.u.inline_buf, 0, static_cast<size_t>(str3n));  /* Ghidra 923 */
            outLocal.u.inline_buf[str3n] = '\0';        /* Ghidra 924 */
        }

        /* Ghidra 926-933: join 4 span (str3, hmac, str1, str2) → outLocal.
         * outData = detach outLocal; outSize = outLocal.size (= str3n). */
        char *outData = stringData(&outLocal);
        const uint64_t len = static_cast<uint64_t>(reinterpret_cast<uintptr_t>(
            FUN_1405db0c0(
                0, str3d, str3n, hmacd, hmacn,
                outData, outLocal.size,
                str1d, str1n, str2d, str2n, nullptr, 0)));

        /* Ghidra 934-957: co/duỗi outLocal = len byte join thật. Nhánh grow
         * (capacity thiếu) → FUN_14030e3d0; ngược lại memset + NUL (outData còn
         * hợp lệ vì không realloc). Idiom ≡ TrustedCoreTee.cpp:598-614. */
        if (len > outLocal.size) {
            const uint64_t extra = len - outLocal.size;
            if (outLocal.capacity - outLocal.size < extra) {
                FUN_14030e3d0(&outLocal, extra, 0 /* Ghidra bVar3 noise */,
                             extra, '\0');             /* Ghidra 937 */
            }
            else {
                memset(outData + outLocal.size, 0, static_cast<size_t>(extra)); /* Ghidra 944-946 */
                outLocal.size = len;                    /* Ghidra 945 */
                outData[len] = '\0';                    /* Ghidra 947 */
            }
        }
        else {
            outLocal.size = len;                        /* Ghidra 955 */
            stringData(&outLocal)[len] = '\0';           /* Ghidra 956 */
        }

        /* Ghidra 958-977: move outLocal → *out (self-assign guard param_3 !=
         * &outLocal; free heap cũ *out; copy 4 word; reset temp size=0/cap=0xF/
         * heap&=~0xFF). Ghidra 978-988: destroy temp — sau move capacity = 0xF
         * ⇒ guard generic không free heap (local_res10 &= ~1 = cờ temp-alive). */
        if (out != &outLocal) {
            freeMsvcStringHeapBlock(out);               /* Ghidra 959-969 */
            *out = outLocal;                            /* Ghidra 970-973 copy 4 word */
            outLocal.size = 0;                          /* Ghidra 974 */
            outLocal.capacity = 0xF;                    /* Ghidra 975 */
            outLocal.u.heap_ptr = reinterpret_cast<char *>(
                reinterpret_cast<uintptr_t>(outLocal.u.heap_ptr) &
                ~static_cast<uintptr_t>(0xFF));        /* Ghidra 976 — noise */
        }

        /* Ghidra 989-1011: out.size ≠ 0 ⇒ free hmac, return 1; ngược lại free
         * hmac rồi next candidate. */
        freeMsvcStringHeapBlock(&hmac);                 /* Ghidra 990-997 / 1001-1011 */
        if (out->size != 0) {
            found = true;                               /* Ghidra 998 */
            break;
        }
    }
    /* Ghidra 1012-1016: hết candidate ⇒ return 0. */

    /* Epilogue .c:1017-1055: free str3/str2/str1 (thứ tự str3, str2, str1 —
     * mỗi cái freeMsvcStringHeapBlock + reset SSO size=0/cap=0xF). */
    freeMsvcStringHeapBlock(&str3);
    freeMsvcStringHeapBlock(&str2);
    freeMsvcStringHeapBlock(&str1);
    return found;
}

/* ============================================================================
 * [VA: 0x14045f3a0 | MOBILeditForensic.exe.c:725413 | FUN_14045f3a0]
 * Reconstructed: CAndroidDecryptT6Tee::deriveSocIdKey (method — Ghidra
 *                param_1 = this KHÔNG dùng, param_2 = out, param_3 = socId)
 * Original unit: AndroidDecryptT6Tee.cpp (literal T6 ngay thân hàm .c:1189)
 * Evidence:      QMessageLogger line 0x129 = 297 ("Bad socId size"). Caller
 *                60000 .c:1690 (hmacKey = deriveSocIdKey(socId)).
 * Ghidra: socId.size() == 0x20 ⇒ copy = socId.mid(0) (.c:1096); fold 2 nửa:
 *   copy[i] ^= socId[i+0x10] với i < 0x10 (.c:1097-1104 — index local_78/
 *   local_90 = i, address noise); blob = fromRawData(0x41cf3000) (.c:1105, size
 *   không recover); data = copy(socId) + blob (.c:1106-1108); HMAC-SHA256(key
 *   = copy 0x20 B, data = socId+blob, out buf64, len 0x40) (.c:1175-1181);
 *   *out = QByteArray(buf64, written) (.c:1182). else ⇒ qWarning "Bad socId
 *   size", *out rỗng (.c:1186-1195). return param_2 (.c:1197).
 * ============================================================================ */
QByteArray *CAndroidDecryptT6Tee::deriveSocIdKey(QByteArray *out,
                                                const QByteArray *socId)
{
    if (socId->size() == 0x20) {                       /* Ghidra 1095 */
        QByteArray copy = socId->mid(0);               /* Ghidra 1096 */
        for (int i = 0; i < 0x10; ++i) {              /* Ghidra 1097-1104 */
            const char b2 = copy[i];                    /* Ghidra 1098-1099 (local_78 = i) */
            const char b3 = (*socId)[i + 0x10];        /* Ghidra 1100: operator[](param_3, i+0x10) */
            copy[i] = static_cast<char>(b2 ^ b3);      /* Ghidra 1101-1102 (local_90 = i) */
        }
        QByteArray blob = QByteArray::fromRawData(
            reinterpret_cast<const char *>(0x41cf3000), 0); /* Ghidra 1105 — size không recover */
        QByteArray hmacData(*socId);                   /* Ghidra 1106: local_90 = copy param_3 */
        hmacData.append(blob);                         /* Ghidra 1107: append → pQVar7 */
        /* Ghidra 1108-1110: local_98 = copy(hmacData) temp; ~QByteArray(local_90,
         * local_78) — RAII. hmacData = socId + blob. */
        unsigned char buf64[64] = {};                  /* Ghidra 1111-1174: zero output */
        int outLen = 0x40;                            /* Ghidra 1175 */
        HMAC(EVP_sha256(),
             copy.data(), static_cast<int>(copy.size()),        /* Ghidra 1178-1179: key = copy */
             reinterpret_cast<const unsigned char *>(hmacData.data()),
             static_cast<int>(hmacData.size()),         /* Ghidra 1176-1177: data = socId+blob */
             buf64, &outLen);                          /* Ghidra 1180-1181 */
        *out = QByteArray(reinterpret_cast<const char *>(buf64), outLen); /* Ghidra 1182 */
        /* Ghidra 1183-1184: ~QByteArray(local_98, local_res20) — RAII. */
    }
    else {
        /* QMessageLogger — AndroidDecryptT6Tee.cpp:297 (0x129), QtMsgType 2 */
        qWarning() << "Bad socId size";                 /* Ghidra 1187-1191 */
        *out = QByteArray();                           /* Ghidra 1195: empty */
    }
    return out;                                        /* Ghidra 1197 */
}

/* ============================================================================
 * [VA: 0x14045f5a0 | MOBILeditForensic.exe.c:725543 | FUN_14045f5a0]
 * Reconstructed: CAndroidDecryptT6Tee::stripFssHeader (free/static helper —
 *                Ghidra single param, KHÔNG this)
 * Original unit: AndroidDecryptT6Tee.cpp (literal T6 .c:1231/.c:1244)
 * Evidence:      QMessageLogger line 0x6a = 106 ("FSS file mad magic " — GIỮ
 *                NGUYÊN typo "mad"), 0x65 = 101 ("FSS file too small"). Caller
 *                61490 .c:2444 & 62440 .c:3558 đọc uint đầu result làm length.
 * Ghidra: size > 3 && size > 7 && word@(data+4) ≤ size && word@data == 0x53534600
 *   (LE "\0FSS") ⇒ *ba = ba.mid(word@(data+4)), return true (.c:1217-1227);
 *   magic sai ⇒ qWarning "FSS file mad magic " << QString::number(first) (.c:
 *   1229-1236); else ⇒ qWarning "FSS file too small" (.c:1242-1246). Tail .c:
 *   1248-1252 = vcall noise ⇒ 0.
 * ============================================================================ */
bool CAndroidDecryptT6Tee::stripFssHeader(QByteArray *ba)
{
    if (ba->size() > 3) {                              /* Ghidra 1217 */
        const int first =
            *reinterpret_cast<const int *>(ba->data());  /* Ghidra 1218-1219 */
        if (ba->size() > 7) {                           /* Ghidra 1220 */
            const char *d = ba->data();                  /* Ghidra 1221 */
            const uint32_t second =
                *reinterpret_cast<const uint32_t *>(d + 4); /* Ghidra 1222 */
            if (second <= ba->size()) {                 /* Ghidra 1222 */
                if (first == 0x53534600) {              /* Ghidra 1223: magic "\0FSS" LE */
                    *ba = ba->mid(static_cast<int>(second)); /* Ghidra 1224-1225 */
                    return true;                        /* Ghidra 1227 */
                }
                /* QMessageLogger — AndroidDecryptT6Tee.cpp:106 (0x6a), QtMsgType 2 */
                qWarning() << "FSS file mad magic " << QString::number(first); /* Ghidra 1229-1236 */
                return false;                           /* Ghidra 1237-1252 noise ⇒ 0 */
            }
        }
    }
    /* QMessageLogger — AndroidDecryptT6Tee.cpp:101 (0x65), QtMsgType 2 */
    qWarning() << "FSS file too small";                /* Ghidra 1242-1246 */
    return false;                                      /* Ghidra 1247-1252 noise ⇒ 0 */
}

/* ============================================================================
 * [VA: 0x14045f700 | MOBILeditForensic.exe.c:725599 | FUN_14045f700]
 * Reconstructed: CAndroidDecryptT6Tee::deriveCandidateKey (free/static helper —
 *                Ghidra 2 param out=param_1/data=param_2, KHÔNG this; consume
 *                param_2)
 * Original unit: AndroidDecryptT6Tee.cpp (f700 KHÔNG literal → INFERRED theo
 *                caller 60000 .c:1732/.c:1771 + marker list + progress map)
 * Evidence:      caller 60000: f700(copy(local_60)) & f700(copy(local_res20)) →
 *                size == 0x20 ⇒ toStdString ⇒ push vector+0x48.
 * Ghidra: data.size() == 0 ⇒ *data = fromRawData(0x41cf2f20) (.c:1273-1276);
 *   buffer stack = "TK" (local_30 = 0x4b54) + "CORE" (local_2e = 0x45524f43)
 *   + 12 byte data[0..12) tại X+6 — tổng 0x12 B, đọc vô điều kiện (local_40 =
 *   index noise) (.c:1278-1288); hashInput = fromRawData(&local_30) (.c:1289);
 *   QCryptographicHash::hash(out, hashInput, algo UNKNOWN) (.c:1290);
 *   hash.size() == 0x20 ⇒ resize(0x10), patch UUID-like p[6..7] &= 0xFFF |
 *   0x5000 (version 5), p[8] &= 0x3F | 0x80 (variant), insert(size, 0x10,
 *   -0x55) → *out = hashOut (.c:1292-1298); else *out rỗng (.c:1300-1301);
 *   ~QByteArray(param_2) consume (.c:1304). return param_1 (.c:1305).
 * ============================================================================ */
QByteArray *CAndroidDecryptT6Tee::deriveCandidateKey(QByteArray *out,
                                                    QByteArray *data)
{
    if (data->size() == 0) {                           /* Ghidra 1273 */
        *data = QByteArray::fromRawData(
            reinterpret_cast<const char *>(0x41cf2f20), 0); /* Ghidra 1274-1275 */
    }
    /* Ghidra 1278-1288: buffer = "TK" + "CORE" + 12 byte data[0..12) — 0x12 B. */
    unsigned char buffer[0x12];
    buffer[0] = 0x54; buffer[1] = 0x4b;               /* "TK" — local_30 = 0x4b54 LE */
    buffer[2] = 0x43; buffer[3] = 0x4f;               /* "CO" */
    buffer[4] = 0x52; buffer[5] = 0x45;               /* "RE" — local_2e = 0x45524f43 LE */
    for (uint32_t i = 0; i < 0xc; ++i)
        buffer[6 + i] = static_cast<unsigned char>((*data)[i]); /* Ghidra 1282-1288 (local_40 = i) */
    QByteArray hashInput = QByteArray::fromRawData(
        reinterpret_cast<const char *>(buffer), 0x12); /* Ghidra 1289: fromRawData(&local_30) */
    QByteArray hashOut;                               /* Ghidra local_res18 */
    QCryptographicHash::hash(&hashOut, &hashInput, 0);/* Ghidra 1290: algo UNKNOWN */
    if (hashOut.size() == 0x20) {                     /* Ghidra 1292 */
        hashOut.resize(0x10);                         /* Ghidra 1293 */
        char *p = hashOut.data();                      /* Ghidra 1294 */
        unsigned short *v67 = reinterpret_cast<unsigned short *>(p + 6);
        *v67 = static_cast<unsigned short>(((*v67) & 0xFFF) | 0x5000); /* Ghidra 1295: version 5 */
        p[8] = static_cast<char>((static_cast<unsigned char>(p[8]) & 0x3F) | 0x80); /* Ghidra 1296: variant */
        /* Ghidra 1297: insert(ba, pos = ba.size(), 0x10, -0x55) — args Ghidra
         * noise; INFERRED nối QByteArray(0x10, -0x55) = 16 byte 0xAB vào cuối.
         * Giữ nguyên hằng. */
        hashOut.append(QByteArray(0x10, static_cast<char>(-0x55)));
        *out = hashOut;                               /* Ghidra 1298 */
    }
    else {
        *out = QByteArray();                         /* Ghidra 1301: empty */
    }
    /* Ghidra 1303-1304: ~QByteArray(local_res18, param_2) — RAII; param_2
     * consumed (caller 60000 passes temp copy). */
    return out;                                       /* Ghidra 1305 */
}

/* ============================================================================
 * [VA: 0x14045f8a0 | MOBILeditForensic.exe.c:725653 | FUN_14045f8a0]
 * Reconstructed: CAndroidDecryptT6Tee::getGatekeeperHmacKey (vft slot [3]
 *                INFERRED — Ghidra param_1 = this, param_2 = T6GkHmacParams*)
 * Original unit: AndroidDecryptT6Tee.cpp (literal T6 .c:1408)
 * Evidence:      QMessageLogger line 0xfa = 250 ("Invalid password_handle_t
 *                size: "). Layout +0x10 masterKeyCopy / +0x30 derivedKey /
 *                +0x70 hmacMaterial / +0x90 flags — KHÁC SoterGkHmacParams tại
 *                +0x30 (Soter = header19 raw copy; T6 = FUN_140388140 derive).
 * Ghidra: m_masterKey.size (@+0x38) != 0 TRƯỚC (.c:1333), rồi params->size ==
 *   0x3a (.c:1334). key17 = string(data, 0x11) (.c:1339); guard size<0x11 ⇒
 *   4571c0 (redundant) (.c:1340-1343); salt8 = string(data+0x11, min(size-0x11,
 *   8)) (.c:1344-1353); derivedKey = FUN_140388140(out, ctx=noise, salt8, key17)
 *   (.c:1354); params+0x30 (derivedKey) = copy (.c:1355); free temps (.c:
 *   1356-1385). params+0x10 (masterKeyCopy) = m_masterKey, guard tự-assign +
 *   detach (.c:1386-1392). size > 0x18 ⇒ params+0x70 (hmacMaterial) = data+0x19
 *   min(size-0x19, 0x20), params+0x90 (flags) = 0, return true (.c:1393-1401);
 *   else 4571c0 noreturn (.c:1403-1404). masterKey rỗng / size≠0x3a ⇒ qWarning
 *   (size) → return false (.c:1406-1417 in_RAX & ~0xFF noise ⇒ 0).
 * ============================================================================ */
bool CAndroidDecryptT6Tee::getGatekeeperHmacKey(T6GkHmacParams *params)
{
    if (m_masterKey.size == 0) {                      /* Ghidra 1333: masterKey rỗng */
        return false;                                 /* Ghidra 1417: in_RAX & ~0xFF ⇒ 0 */
    }
    if (params->size != 0x3a) {                       /* Ghidra 1334 */
        /* QMessageLogger — AndroidDecryptT6Tee.cpp:250 (0xfa), QtMsgType 2 */
        qWarning() << "Invalid password_handle_t size: " << params->size; /* Ghidra 1406-1411 */
        return false;                                /* Ghidra 1412-1417 noise ⇒ 0 */
    }

    /* Ghidra 1335-1339: key17 = string(data, 0x11). */
    MsvcStdString key17;                             /* Ghidra local_48..uStack_30 */
    memset(&key17, 0, sizeof(key17));                 /* Ghidra 1335-1338 pre-zero */
    FUN_1400ff800(&key17, params->data, 0x11);        /* Ghidra 1339 */

    /* Ghidra 1340-1353: salt8 = string(data+0x11, min(size-0x11, 8)). */
    if (params->size < 0x11) FUN_1404571c0();         /* Ghidra 1340-1343 (redundant) */
    uint64_t saltLen = params->size - 0x11;          /* Ghidra 1344 */
    if (saltLen > 8) saltLen = 8;                   /* Ghidra 1345-1348 */
    MsvcStdString salt8;                             /* Ghidra local_68..uStack_50 */
    memset(&salt8, 0, sizeof(salt8));                /* Ghidra 1349-1352 pre-zero */
    FUN_1400ff800(&salt8, params->data + 0x11, saltLen); /* Ghidra 1353 */

    /* Ghidra 1354-1355: derivedKey = FUN_140388140(out, ctx, salt8, key17);
     * params+0x30 (derivedKey) = copy-assign. */
    MsvcStdString derivedKey;                        /* Ghidra local_28[3]+local_10 */
    FUN_140388140(&derivedKey, nullptr /* Ghidra local_res8 ctx — noise */,
                  &salt8, &key17);                    /* Ghidra 1354 */
    FUN_14030e920(&params->derivedKey, &derivedKey); /* Ghidra 1355: params+0x30 */

    /* Ghidra 1356-1385: free heap temp derivedKey / salt8 / key17 — RAII. */
    freeMsvcStringHeapBlock(&derivedKey);
    freeMsvcStringHeapBlock(&salt8);
    freeMsvcStringHeapBlock(&key17);

    /* Ghidra 1386-1392: params+0x10 (masterKeyCopy) = m_masterKey (detach khi
     * cap > 0xF; guard tự-assign &masterKeyCopy != &m_masterKey). */
    if (reinterpret_cast<longlong *>(&params->masterKeyCopy) !=
        reinterpret_cast<longlong *>(&m_masterKey)) { /* Ghidra 1387 */
        const char *keyData = stringData(&m_masterKey); /* Ghidra 1388-1390 detach */
        FUN_140295800(reinterpret_cast<longlong *>(&params->masterKeyCopy),
                      keyData, m_masterKey.size);      /* Ghidra 1391 */
    }

    /* Ghidra 1393-1404: size > 0x18 ⇒ hmacMaterial(+0x70) = data+0x19
     * min(size-0x19, 0x20), flags(+0x90) = 0, return true; else 4571c0. */
    if (params->size > 0x18) {                       /* Ghidra 1393 */
        uint64_t hmacLen = params->size - 0x19;       /* Ghidra 1394 */
        if (hmacLen > 0x20) hmacLen = 0x20;           /* Ghidra 1395-1398 */
        FUN_140295800(reinterpret_cast<longlong *>(&params->hmacMaterial),
                      params->data + 0x19, hmacLen); /* Ghidra 1399: params+0x70 */
        params->flags = 0;                           /* Ghidra 1400: params+0x90 */
        return true;                                /* Ghidra 1401: CONCAT71(…,1) */
    }
    FUN_1404571c0();                                 /* Ghidra 1403-1404 noreturn */
    return false;                                    /* unreachable */
}

/* ============================================================================
 * [VA: 0x14045fb00 | MOBILeditForensic.exe.c:725766 | FUN_14045fb00]
 * Reconstructed: CAndroidDecryptT6Tee::getAesKeyMaterial (vft slot [4]
 *                INFERRED — Ghidra param_1 = this, param_2 = T6AesParams*)
 * Original unit: AndroidDecryptT6Tee.cpp (literal T6 trong path logger
 *                .c:1477/1507/1517/1582)
 * Evidence:      QMessageLogger line 0xcc = 204 ("Failed decrypting OP-TEE
 *                keymaster_key_blob"), 0xd7 = 215 và 0xde = 222 ("Decrypted
 *                keymaster_key_blob too small"), 0xe7 = 231 ("Decrypted
 *                keymaster_key_blob invalid content").
 * Ghidra: size == 0 ⇒ return sớm (.c:1463-1466). decrypted = ec70(this,
 *   params, &decrypted) (.c:1471 — prefix {data,size} của T6AesParams ≡
 *   T6BlobView); fail (cast char .c:1474) ⇒ qWarning 204 → goto free
 *   decrypted (.c:1474-1484 → LAB_14045ff91). Parse 2 string length-prefixed
 *   A/B (.c:1486-1529 — do-loop ×2 trên dst slot array {&A,&B} tại
 *   local_38/local_30): remaining = base+total-src < 4 ⇒ qWarning 215;
 *   len = *(uint32*)src; remaining < len ⇒ qWarning 222;
 *   FUN_1403d2fd0(dst,len,'\0') + memcpy(stringData(dst), src+4, len);
 *   src += 4+len. A.size < 0x10 || B.size < 4 ⇒ invalid (.c:1530-1534).
 *   Ngược lại: treeContent = FUN_14047ed10(params->tagTree, &treeContent,
 *   0x90000259, PTR_143021428) (.c:1536); B.size < treeLen ⇒ invalid;
 *   treeLen ≠ 0 ⇒ memchr(first byte) + memcmp tìm treeContent ⊂ B (found ⇒
 *   valid; `!= -1` .c:1559 = noise — offset ≥ 0); treeLen == 0 ⇒ valid
 *   (.c:1565). Free treeContent (.c:1569-1577 — uVar14 = 1 khi đã build).
 *   invalid ⇒ qWarning 231 (.c:1579-1590). Else extract: keyMaterialOut
 *   (+0x68) = string(A.data+4, A.size-4) (.c:1591-1619 — Ghidra re-init
 *   local_58 .c:1592-1595 = slot reuse sau free; guard A.size<4
 *   .c:1596-1598 redundant; saturating-sub .c:1600-1603 ⇒ luôn A.size-4).
 *   Free B rồi A rồi decrypted (.c:1621-1658 — LAB_14045feda = tooSmall:
 *   skip tree/invalid/extract nhưng vẫn free). Return: unaff_RBX mọi exit
 *   (.c:1465/1659) ⇒ false.
 * ============================================================================ */
bool CAndroidDecryptT6Tee::getAesKeyMaterial(T6AesParams *params)
{
    bool ok = false;                                 /* INFERRED — Ghidra return unaff_RBX (.c:1465/1659) */

    if (params->size == 0) {                         /* Ghidra 1464: param_2[1] (+0x08) */
        return ok;                                   /* Ghidra 1465 — unaff_RBX ⇒ false */
    }

    /* Ghidra .c:1467-1470: init decrypted rỗng (local_78..local_60:
     * heap=0, size=0, cap=0xF). */
    MsvcStdString decrypted;
    initEmptyMsvcString(&decrypted);

    /* Ghidra .c:1471: ec70(this, params, &decrypted) — prefix {data,size}
     * ≡ T6BlobView; caller cast (char) return (.c:1474). */
    if (!decryptKeymasterBlob(reinterpret_cast<const T6BlobView *>(params),
                             &decrypted)) {
        /* QMessageLogger — AndroidDecryptT6Tee.cpp:204 (0xcc), QtMsgType 2 */
        qWarning() << "Failed decrypting OP-TEE keymaster_key_blob"; /* Ghidra 1474-1484 */
        goto freeDecrypted;                          /* Ghidra 1484 → LAB_14045ff91 (.c:1648) */
    }

    /* Ghidra .c:1486-1489: base = detach(decrypted); .c:1472: total = size. */
    const char *base = stringData(&decrypted);
    const uint64_t total = decrypted.size;
    const char *src = base;

    /* Ghidra .c:1490-1499: init A (local_b8..) + B (local_98..) rỗng; dst
     * slot array {&A, &B} tại local_38/local_30 — do-loop ×2 (.c:1502-1529). */
    MsvcStdString strA, strB;                        /* Ghidra local_b8.. / local_98.. */
    initEmptyMsvcString(&strA);
    initEmptyMsvcString(&strB);
    MsvcStdString *dstSlots[2] = { &strA, &strB };  /* Ghidra local_38/local_30 (.c:1498-1499) */

    bool tooSmall = false;                           /* Ghidra goto LAB_14045feda (.c:1510/1520) */
    for (int i = 0; i < 2; ++i) {
        MsvcStdString *dst = dstSlots[i];             /* Ghidra 1503: _Dst = *pppppppuVar10 */
        /* Ghidra 1504: base + total - src < 4 ⇒ qWarning 215. */
        if (static_cast<uint64_t>(base + total - src) < 4) {
            /* QMessageLogger — AndroidDecryptT6Tee.cpp:215 (0xd7), QtMsgType 2 */
            qWarning() << "Decrypted keymaster_key_blob too small"; /* Ghidra 1505-1510 */
            tooSmall = true;
            break;                                   /* goto LAB_14045feda */
        }
        const uint32_t len = *reinterpret_cast<const uint32_t *>(src); /* Ghidra 1512 */
        /* Ghidra 1514: base + total - (src+4) < len ⇒ qWarning 222. */
        if (static_cast<uint64_t>(base + total - (src + 4)) < len) {
            /* QMessageLogger — AndroidDecryptT6Tee.cpp:222 (0xde), QtMsgType 2 */
            qWarning() << "Decrypted keymaster_key_blob too small"; /* Ghidra 1515-1520 */
            tooSmall = true;
            break;                                   /* goto LAB_14045feda */
        }
        FUN_1403d2fd0(dst, len, '\0');                /* Ghidra 1522: reserve/resize len byte '\0' */
        memcpy(stringData(dst), src + 4, len);        /* Ghidra 1523-1526: detach + copy */
        src += 4 + len;                              /* Ghidra 1527 */
    }

    bool invalid = true;                             /* Ghidra bVar2 (.c:1533/1566) */
    MsvcStdString treeContent;                       /* Ghidra local_58..uStack_40 — reuse slot keyMat (.c:1592) */
    if (!tooSmall) {
        if (strA.size < 0x10 || strB.size < 4) {      /* Ghidra 1531: A.size < 0x10 || B.size < 4 */
            invalid = true;                          /* Ghidra 1532-1534 → LAB_14045fd33 */
        }
        else {
            /* Ghidra .c:1536: FUN_14047ed10(tagTree, &out, 0x90000259,
             * vtable). Ghidra render &PTR_143021428 (địa chỉ hằng); precedent
             * TrustedCoreTee.cpp:541-542 truyền PTR trực tiếp. */
            FUN_14047ed10(reinterpret_cast<longlong *>(params->tagTree),
                         &treeContent, 0x90000259, PTR_143021428);
            const char *treeData = stringData(&treeContent); /* Ghidra 1539-1541: detach */
            const uint64_t treeLen = treeContent.size;      /* Ghidra 1542 */
            const char *bData = stringData(&strB);    /* Ghidra 1543-1546: detach B */
            bool found = false;
            if (strB.size < treeLen) {
                invalid = true;                        /* Ghidra 1548 → LAB_14045fd33 */
            }
            else if (treeLen == 0) {
                invalid = false;                       /* Ghidra 1565 LAB_14045fd81 — rỗng ⇒ valid */
            }
            else {
                /* Ghidra 1549-1562: memchr(first byte treeContent) trong B
                 * (slack = B.size - treeLen) + memcmp từng vị trí. */
                const uint64_t slack = strB.size - treeLen; /* Ghidra 1550 */
                const char c = *treeData;                    /* Ghidra 1551 */
                for (const char *p = static_cast<const char *>(memchr(bData, c, slack + 1));
                     p != nullptr;
                     p = static_cast<const char *>(memchr(p + 1, c,
                                                          bData + slack + 1 - (p + 1)))) { /* Ghidra 1552-1555 */
                    if (memcmp(p, treeData, treeLen) == 0) { /* Ghidra 1556-1557 */
                        found = true;                /* Ghidra 1558 — `!= -1` .c:1559 noise (offset ≥ 0) */
                        break;
                    }
                }
                invalid = !found;                     /* Ghidra 1563 → LAB_14045fd33 / 1565 valid */
            }
            /* Ghidra 1569-1577: free heap treeContent — uVar14 = 1 (.c:1547)
             * khi đã build; fold thành free vô điều kiện trong nhánh này. */
            freeMsvcStringHeapBlock(&treeContent);
        }

        if (invalid) {
            /* QMessageLogger — AndroidDecryptT6Tee.cpp:231 (0xe7), QtMsgType 2 */
            qWarning() << "Decrypted keymaster_key_blob invalid content"; /* Ghidra 1579-1590 */
        }
        else {
            /* Ghidra 1591-1609: keyMaterialOut(+0x68) = string(A.data+4,
             * A.size-4). Ghidra 1592-1595: re-init local_58 (slot reuse sau
             * free treeContent); 1596-1598: guard A.size<4 redundant (A.size
             * ≥ 0x10 đã guarantee); 1600-1603: saturating-sub noise ⇒ luôn
             * A.size-4. */
            initEmptyMsvcString(&treeContent);
            if (strA.size < 4) FUN_140313790();       /* Ghidra 1596-1598 (redundant) */
            const uint64_t matLen = strA.size - 4;   /* Ghidra 1600-1603 noise */
            const char *aData = stringData(&strA);   /* Ghidra 1604-1607: detach A */
            FUN_1400ff800(&treeContent, aData + 4, matLen); /* Ghidra 1608 */
            FUN_14030e920(&params->keyMaterialOut, &treeContent); /* Ghidra 1609: param_2+0xd (+0x68) */
            /* Ghidra 1610-1619: free heap temp keyMat — RAII. */
            freeMsvcStringHeapBlock(&treeContent);
        }
    }

    /* Ghidra .c:1621-1646: free B rồi A (reset field ~MsvcStdString
     * .c:1631-1633/1644-1646 = noise; fold freeMsvcStringHeapBlock). */
freeBA:
    freeMsvcStringHeapBlock(&strB);
    freeMsvcStringHeapBlock(&strA);

    /* Ghidra .c:1647-1658 (LAB_14045ff91): free decrypted. */
freeDecrypted:
    freeMsvcStringHeapBlock(&decrypted);
    return ok;                                       /* Ghidra 1659 — unaff_RBX ⇒ false */
}

/* ============================================================================
 * pushCandidateKeyInline — fold Ghidra .c:1737-1756 ≡ .c:1776-1795 (2 block
 * verbatim trong FUN_140460000): push_back MsvcStdString vào vector
 * m_candidateKeys @this+0x48. Ghidra: end = *(this+0x50); end == *(this+0x58)
 * (cap_end) ⇒ FUN_1403cb970(vector, end, src) realloc-push; ngược lại copy
 * 4 word *endEl = *src (zero trước .c:1742-1745 = dead store) + move-reset
 * src (.c:1752-1754: size=0, cap=0xF, byte0=0) + end += 0x20 (.c:1755).
 * SRC non-const vì move-reset. Không có marker [VA] — helper fold, không phải
 * hàm Ghidra riêng.
 * ============================================================================ */
void CAndroidDecryptT6Tee::pushCandidateKeyInline(MsvcStdString *src)
{
    MsvcStdString *end =
        reinterpret_cast<MsvcStdString *>(m_candidateKeys.end);       /* Ghidra 1737 */
    MsvcStdString *capEnd =
        reinterpret_cast<MsvcStdString *>(m_candidateKeys.cap_end);   /* Ghidra 1738 */
    if (end == capEnd) {
        FUN_1403cb970(reinterpret_cast<longlong *>(&m_candidateKeys),
                     reinterpret_cast<longlong *>(end),
                     reinterpret_cast<longlong *>(src));              /* Ghidra 1739 */
    }
    else {
        *end = *src;                          /* Ghidra 1742-1751: zero dst rồi copy 4 word (shuffle lVar1 = noise) */
        src->size = 0;                        /* Ghidra 1752 — move-reset */
        src->capacity = 0xF;                  /* Ghidra 1753 */
        src->u.inline_buf[0] = '\0';          /* Ghidra 1754 */
        m_candidateKeys.end =
            reinterpret_cast<uint8_t *>(end + 1); /* Ghidra 1755: end += 0x20 */
    }
}

/* ============================================================================
 * [VA: 0x140460000 | MOBILeditForensic.exe.c:726009 | FUN_140460000]
 * Reconstructed: CAndroidDecryptT6Tee::initialize (vft slot [1] INFERRED —
 *                return = candidate vector ≠ empty .c:1808-1815)
 * Original unit: AndroidDecryptT6Tee.cpp (60000 không literal/logger riêng —
 *                INFERRED theo caller cluster T6 + marker list + return =
 *                vector≠empty; param_2/param_3 không dùng trong thân hàm)
 * Evidence:      FUN_140415a30 = CAndroidDecryptPlatform::getPlatformData
 *                (crypto_engine.h:196; precedent SoterTee.cpp:740-742) với
 *                this = *(param_1+0x18) = m_platform; request 0 → socId,
 *                request 6 → platformData6. param_4 forwarding vào 603d0
 *                (.c:1693).
 * Ghidra: socId = getPlatformData(0).toByteArray() (.c:1683-1685 →
 *   local_res20); platformData6 = getPlatformData(6).toByteArray() (.c:1686-
 *   1688 → local_68 — sret hidden, INFERRED từ guard .c:1710 + 62440 param_4
 *   đọc .c:3458); hmacKey = deriveSocIdKey(socId) (.c:1689 → local_res18);
 *   masterRes/candRes = QByteArray() (.c:1690-1691). Nếu hmacKey ≠ empty
 *   (.c:1692): r = 603d0(this, retSlot, &hmacKey, param_4) (.c:1693) →
 *   masterRes = *r (.c:1694); masterRes ≠ empty ⇒ toStdString → m_masterKey
 *   (+0x28) = copy (.c:1696-1698) → free temp. platformData6 ≠ empty (.c:1710)
 *   ⇒ r2 = 62440(this, retSlot, &hmacKey, &platformData6) (.c:1711-1712) →
 *   candRes = *r; candRes ≠ empty ⇒ toStdString → FUN_140462b70 vector+0x48
 *   (.c:1715-1717) → free. Sau (unconditional): temp1 = copy(scratch) (.c:1731)
 *   → deriveCandidateKey(&local_50, &temp1) (.c:1732 — f700 consume temp1) →
 *   candRes = *r3 (.c:1733); size == 0x20 ⇒ toStdString → push inline (.c:1735-
 *   1756 fold) → free (.c:1757-1766). Nếu socId ≠ empty (.c:1768): temp2 =
 *   copy(socId) → deriveCandidateKey(&local_60, &temp2) (.c:1769-1771) →
 *   candRes = *r4; size == 0x20 ⇒ push inline (.c:1774-1795 fold) → free.
 *   Return: begin ≠ end của m_candidateKeys (.c:1808-1815 — load TRƯỚC
 *   destructors .c:1810-1814). Ghidra slot-reuse: local_50 = QVariant sret
 *   req 0 → toStdString temp (heap@local_50[0], cap@local_38) → f700#1 out;
 *   local_60 = QVariant sret req 6 → return slot 603d0/62440 → copy source
 *   .c:1731 → f700#2 out .c:1771 — render = biến C++ riêng + comment; khi
 *   hmacKey empty local_60 = garbage QVariant chết ⇒ scratch default-empty
 *   (f700#1 dùng default blob 0x41cf2f20) + note noise.
 * ============================================================================ */
bool CAndroidDecryptT6Tee::initialize(void *param2, void *param3, void *param4)
{
    /* Ghidra .c:1683-1685: socId = m_platform->getPlatformData(out, 0)
     * .toByteArray() (sret QVariant @local_50). */
    QVariant qv0;                                       /* Ghidra local_50 */
    m_platform->getPlatformData(&qv0, 0);                /* Ghidra 1683: FUN_140415a30(*(param_1+0x18), local_50, 0) */
    QByteArray socId = qv0.toByteArray();                /* Ghidra 1684-1685 → local_res20 */

    /* Ghidra .c:1686-1688: platformData6 = getPlatformData(6).toByteArray()
     * (sret QVariant @local_60; result → local_68 — INFERRED từ guard .c:1710
     * + 62440 param_4 đọc .c:3458). */
    QVariant qv6;                                       /* Ghidra local_60 */
    m_platform->getPlatformData(&qv6, 6);                /* Ghidra 1686 */
    QByteArray platformData6 = qv6.toByteArray();        /* Ghidra 1687-1688 → local_68 */

    /* Ghidra .c:1689: hmacKey = deriveSocIdKey(out=local_res18, socId=local_res20). */
    QByteArray hmacKey;                                /* Ghidra local_res18 */
    deriveSocIdKey(&hmacKey, &socId);

    /* Ghidra .c:1690-1691: masterRes/candRes = QByteArray() rỗng
     * (local_res10/local_res8) — default-construct. */
    QByteArray masterRes;                              /* Ghidra local_res10 */
    QByteArray candRes;                                /* Ghidra local_res8 */

    /* Ghidra .c:1692: retSlot = local_60 (slot-reuse: QVariant sret req 6 →
     * 603d0/62440 param_2 → copy source .c:1731 → f700#2 out .c:1771).
     * Khi hmacKey empty: dead QVariant garbage ⇒ default-empty (f700#1 dùng
     * default blob 0x41cf2f20) — noise Ghidra. */
    QByteArray scratch;                               /* Ghidra local_60 */

    if (hmacKey.size() != 0) {                           /* Ghidra 1692: *(int*)(local_res18+4) */
        /* Ghidra .c:1693-1695: r = 603d0(this, &scratch, &hmacKey, param_4);
         * masterRes = *r; ~QByteArray(scratch). */
        QByteArray *r = FUN_1404603d0(reinterpret_cast<longlong>(this),
                                      &scratch, &hmacKey, param4);
        masterRes = *r;                                 /* Ghidra 1694 */

        /* Ghidra .c:1696-1708: masterRes ≠ empty ⇒ toStdString →
         * m_masterKey(+0x28) = copy (FUN_14030e920); free temp (heap
         * @local_50[0], cap @local_38). */
        if (masterRes.size() != 0) {
            MsvcStdString masterText;                    /* Ghidra toStdString sret @local_50 */
            QByteArray_toStdString(&masterRes, &masterText); /* Ghidra 1697 */
            FUN_14030e920(&m_masterKey, &masterText);    /* Ghidra 1698: this+0x28 */
            freeMsvcStringHeapBlock(&masterText);        /* Ghidra 1699-1707 */
        }

        /* Ghidra .c:1710-1728: platformData6 ≠ empty ⇒ r2 =
         * 62440(this, &scratch, &hmacKey, &platformData6) → candRes = *r2;
         * candRes ≠ empty ⇒ toStdString → FUN_140462b70 vector+0x48
         * push_back; free temp. */
        if (platformData6.size() != 0) {                 /* Ghidra 1710: *(int*)(local_68+4) */
            QByteArray *r2 = FUN_140462440(reinterpret_cast<longlong>(this),
                                            &scratch, &hmacKey, &platformData6); /* Ghidra 1711-1712 */
            candRes = *r2;                                /* Ghidra 1713 */
            /* Ghidra 1714: ~QByteArray(local_60) — RAII ~scratch reuse. */
            if (candRes.size() != 0) {                    /* Ghidra 1715 */
                MsvcStdString candText;                  /* Ghidra toStdString sret @local_50 */
                QByteArray_toStdString(&candRes, &candText); /* Ghidra 1716 */
                FUN_140462b70(reinterpret_cast<longlong *>(&m_candidateKeys),
                             reinterpret_cast<longlong *>(&candText)); /* Ghidra 1717 */
                freeMsvcStringHeapBlock(&candText);      /* Ghidra 1718-1726 */
            }
        }
    }

    /* Ghidra .c:1731-1734 (unconditional): temp1 = copy(scratch) →
     * deriveCandidateKey(out=local_50, &temp1) — f700 consume temp1;
     * candRes = *r3; ~QByteArray(local_50). */
    QByteArray temp1(scratch);                         /* Ghidra 1731: copy ctor (source local_60) */
    QByteArray out1;                                 /* Ghidra local_50 — f700#1 out slot */
    QByteArray *r3 = deriveCandidateKey(&out1, &temp1); /* Ghidra 1732: f700 */
    candRes = *r3;                                   /* Ghidra 1733: local_res8 = *r3 */
    /* Ghidra 1734: ~QByteArray(local_50) — RAII ~out1. */

    /* Ghidra .c:1735-1766: candRes.size == 0x20 ⇒ toStdString →
     * pushCandidateKeyInline (fold .c:1737-1756) → free temp (.c:1757-1766). */
    if (candRes.size() == 0x20) {
        MsvcStdString keyText;
        QByteArray_toStdString(&candRes, &keyText);   /* Ghidra 1736 */
        pushCandidateKeyInline(&keyText);               /* Ghidra 1737-1756 */
        freeMsvcStringHeapBlock(&keyText);              /* Ghidra 1757-1766 */
    }

    /* Ghidra .c:1768-1806: socId ≠ empty ⇒ temp2 = copy(socId) →
     * deriveCandidateKey(out=local_60, &temp2) → candRes = *r4; size == 0x20
     * ⇒ push inline (fold .c:1776-1795) → free temp (.c:1796-1805). */
    if (socId.size() != 0) {                           /* Ghidra 1768: *(int*)(local_res20+4) */
        QByteArray temp2(socId);                       /* Ghidra 1769-1770: copy ctor (dst local_50, src local_res20) */
        QByteArray out2;                              /* Ghidra local_60 — f700#2 out slot */
        QByteArray *r4 = deriveCandidateKey(&out2, &temp2); /* Ghidra 1771: f700 */
        candRes = *r4;                                 /* Ghidra 1772 */
        /* Ghidra 1773: ~QByteArray(local_60) — RAII ~out2. */
        if (candRes.size() == 0x20) {                  /* Ghidra 1774 */
            MsvcStdString keyText;
            QByteArray_toStdString(&candRes, &keyText); /* Ghidra 1775 */
            pushCandidateKeyInline(&keyText);          /* Ghidra 1776-1795 */
            freeMsvcStringHeapBlock(&keyText);         /* Ghidra 1796-1805 */
        }
    }

    /* Ghidra .c:1808-1815: return = m_candidateKeys.begin ≠ end — load
     * TRƯỚC destructors ~QByteArray(local_res10/8/18/68/20) (.c:1810-1814;
     * RAII fold). */
    return m_candidateKeys.begin != m_candidateKeys.end;
}

/* ---- Helpers nội bộ cho T6b (map lookup/free, vector block free, string
 *      move/clear — fold theo STYLE_GUIDE §5; đối chiếu FuchsiaTee.cpp:205-243) ---- */
namespace {

/* So sánh từ điển 2 mảng byte (lhsData, lhsLen) vs (rhsData, rhsLen):
 * trả -1 / 0 / +1 — fold khối memcmp + length tie-break lặp lại trong
 * 603d0 (.c:2005-2024 / 2045-2062 / 2080-2098 / 2374-2393 / 2414-2431) và
 * 61490 (.c:3151-3172). */
int compareStringBytes(const char *lhsData, uint64_t lhsLen,
                       const char *rhsData, uint64_t rhsLen)
{
    const uint64_t minLen = (lhsLen < rhsLen) ? lhsLen : rhsLen;
    const int cmp = memcmp(lhsData, rhsData, static_cast<size_t>(minLen));
    if (cmp != 0)
        return (cmp < 0) ? -1 : 1;
    if (lhsLen < rhsLen)
        return -1;
    if (rhsLen < lhsLen)
        return 1;
    return 0;
}

/* const overload cho stringData. */
const char *constStringData(const MsvcStdString *s)
{
    return (s->capacity > 0xF) ? s->u.heap_ptr : s->u.inline_buf;
}

/* Reset MsvcStdString về SSO rỗng (không giải phóng heap — dùng sau move
 * hoặc sau freeMsvcStringHeapBlock). */
void resetMsvcStringSso(MsvcStdString *s)
{
    s->size = 0;
    s->capacity = 0xF;
    s->u.inline_buf[0] = '\0';
}

/* Move 4 word MsvcStdString từ src sang dst rồi reset src về SSO rỗng. */
void moveConstructMsvcString(MsvcStdString *dst, MsvcStdString *src)
{
    *dst = *src;
    resetMsvcStringSso(src);
}

/* Append C-string (data, len) vào MsvcStdString in-place (khớp khối
 * capacity-check + FUN_140305a70 / memmove trong 61490 .c:2792-2807,
 * .c:2850-2865, .c:2909-2924). */
MsvcStdString *appendBytesToMsvcString(MsvcStdString *s, const char *data,
                                       uint64_t len, uint64_t reservedNoise)
{
    if (s->capacity - s->size < len) {
        return FUN_140305a70(s, len, reservedNoise, data, len);
    }
    char *buf = stringData(s);
    char *dst = buf + s->size;
    s->size += len;
    memmove(dst, data, static_cast<size_t>(len));
    dst[len] = '\0';
    return s;
}

/* Append 1 ký tự '/' (0x2f, &DAT_1419069d8) vào MsvcStdString in-place
 * (khớp khối 61490 .c:2820-2833 / 2878-2891 / 2937-2950 và 62440 .c:3399-3409:
 * *(uint16_t*)(buf + oldSize) = 0x002f ghi cả '/' lẫn NUL). */
MsvcStdString *appendSlashToMsvcString(MsvcStdString *s, uint64_t reservedNoise)
{
    if (s->capacity == s->size) {
        return FUN_140305a70(s, 1, reservedNoise, &DAT_1419069d8, 1);
    }
    const uint64_t oldSize = s->size;
    s->size = oldSize + 1;
    char *buf = stringData(s);
    *reinterpret_cast<uint16_t *>(buf + oldSize) = 0x002f;
    return s;
}

/* Dựng MsvcStdString = prefix + suffix (khớp khối 603d0 .c:1928-1983 cho
 * "meta." + suffix và .c:2294-2353 cho "block0." + suffix, cùng 61490
 * .c:3067-3125 cho dirPrefix + entryName). */
void buildConcatMsvcString(MsvcStdString *out,
                           const char *prefix, uint64_t prefixLen,
                           const char *suffix, uint64_t suffixLen)
{
    if (0x7fffffffffffffffULL - suffixLen < prefixLen) {
        // WARNING: Subroutine does not return
        FUN_1400e7ad0();
    }
    const uint64_t totalLen = prefixLen + suffixLen;
    out->u.heap_ptr = nullptr;
    out->size = 0;
    out->capacity = 0xF;
    char *dst = out->u.inline_buf;
    if (0xF < totalLen) {
        uint64_t cap = totalLen | 0xF;
        if (cap < 0x8000000000000000ULL) {
            if (cap < 0x16)
                cap = 0x16;
            const uint64_t allocBytes = cap + 1;
            dst = nullptr;
            if (allocBytes != 0) {
                if (0xFFF < allocBytes) {
                    const uint64_t rawBytes = cap + 0x28;
                    if (rawBytes <= allocBytes) {
                        // WARNING: Subroutine does not return
                        FUN_1400eab20();
                    }
                    void *raw = FUN_140e361a4(rawBytes);
                    if (raw == nullptr) {
                        // WARNING: Subroutine does not return
                        _invalid_parameter_noinfo_noreturn();
                    }
                    dst = reinterpret_cast<char *>(
                        (reinterpret_cast<uintptr_t>(raw) + 0x27U) &
                        ~static_cast<uintptr_t>(0x1F));
                    reinterpret_cast<void **>(dst)[-1] = raw;
                }
                else {
                    dst = reinterpret_cast<char *>(FUN_140e361a4(allocBytes));
                }
            }
        }
        else {
            cap = 0x7fffffffffffffffULL;
            void *raw = FUN_140e361a4(0x8000000000000027ULL);
            if (raw == nullptr) {
                // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
            }
            dst = reinterpret_cast<char *>(
                (reinterpret_cast<uintptr_t>(raw) + 0x27U) &
                ~static_cast<uintptr_t>(0x1F));
            reinterpret_cast<void **>(dst)[-1] = raw;
        }
        out->u.heap_ptr = dst;
        out->capacity = cap;
    }
    out->size = totalLen;
    memcpy(dst, prefix, static_cast<size_t>(prefixLen));
    memcpy(dst + prefixLen, suffix, static_cast<size_t>(suffixLen));
    dst[totalLen] = '\0';
}

/* Tra lower_bound + exact-match key trên cây std::map<string, string>
 * (khớp khối lặp 603d0 .c:1987-2063 và .c:2357-2432): trả true nếu key tồn tại
 * trong map (key >= bound->key khi bound != head). */
bool mapContainsKey(const MsvcStdMapHeader *map, const MsvcStdString *key)
{
    const T6FileMapNode *head =
        reinterpret_cast<const T6FileMapNode *>(map->head_node);
    const T6FileMapNode *cur = head->parent;             /* root = head[1] */
    const T6FileMapNode *bound = head;
    const char *keyData = constStringData(key);
    const uint64_t keyLen = key->size;

    while (cur->isNil == 0) {
        const char *nodeKeyData = constStringData(&cur->key);
        const int cmp = compareStringBytes(nodeKeyData, cur->key.size,
                                           keyData, keyLen);
        if (cmp >= 0) {
            bound = cur;
            cur = cur->left;
        }
        else {
            cur = cur->right;
        }
    }
    if (bound->isNil != 0)
        return false;
    const char *boundKeyData = constStringData(&bound->key);
    return compareStringBytes(keyData, keyLen,
                              boundKeyData, bound->key.size) >= 0;
}

/* Giải phóng toàn bộ cây std::map<string, string> bao gồm head_node 0x60 B
 * (khớp khối 603d0 .c:2178-2189 / 2610-2622 và 61490 .c:3339-3351). */
void destroyFileMap(MsvcStdMapHeader *map)
{
    T6FileMapNode *head = reinterpret_cast<T6FileMapNode *>(map->head_node);
    T6FileMapNode *cur = head->parent;                   /* root = head[1] */
    while (cur->isNil == 0) {
        FUN_1403386c0(map, map, cur->right);
        T6FileMapNode *left = cur->left;
        FUN_140339490(&cur->key);
        thunk_FUN_140e3676c(cur);
        cur = left;
    }
    thunk_FUN_140e3676c(head);
}

/* Giải phóng buffer aligned-new của vector (khớp FuchsiaTee.cpp:208-219). */
void freeAlignedVectorBuffer(void *begin, uint64_t capBytes)
{
    void *raw = begin;
    if (0xFFF < capBytes) {
        raw = *reinterpret_cast<void **>(reinterpret_cast<char *>(begin) - 8);
        const uint64_t gap = static_cast<uint64_t>(
            reinterpret_cast<uintptr_t>(begin) - 8 -
            reinterpret_cast<uintptr_t>(raw));
        if (0x1F < gap) {
            // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
        }
    }
    thunk_FUN_140e3676c(raw);
}

/* Giải phóng T6RpmbFileVector (stride 0x108 B, QByteArray dtor tại +0x100 —
 * khớp 4 khối lặp trong 62440 .c:3470-3493 / 3544-3555 / 3571-3582 / 3612-3630). */
void destroyRpmbFileVector(T6RpmbFileVector *vec)
{
    if (vec->begin != nullptr) {
        for (T6RpmbFileEntry *it = vec->begin; it != vec->end; ++it) {
            it->data.~QByteArray();
        }
        const uint64_t capBytes =
            (static_cast<uint64_t>(
                 reinterpret_cast<uintptr_t>(vec->capEnd) -
                 reinterpret_cast<uintptr_t>(vec->begin)) /
             0x108ULL) * 0x108ULL;
        freeAlignedVectorBuffer(vec->begin, capBytes);
        vec->begin = nullptr;
        vec->end = nullptr;
        vec->capEnd = nullptr;
    }
}

} // namespace

/* ============================================================================
 * [VA: 0x1404603d0 | MOBILeditForensic.exe.c:726166 | FUN_1404603d0]
 * Reconstructed: qunlocking::FUN_1404603d0 (CAndroidDecryptT6Tee::loadGatekeeperGsk
 *                — giữ symbol FUN_1404603d0 khớp forward decl T6a @322 & call
 *                trong initialize .c:1693)
 * Original unit: AndroidDecryptT6Tee.cpp (literal T6 tại 7 QMessageLogger trong
 *                thân hàm: lines 0x13e=318, 0x14b=331, 0x153=339, 0x158=344,
 *                0x166=358, 0x16c=364, 0x172=370, 0x179=377 — tổng 8 logger)
 * Evidence:      QMessageLogger lines:
 *                  318 (0x13e, type 2): "Empty gatekeeper key files"
 *                  331 (0x14b, type 2): "Gatekeeper key meta file not found"
 *                  339 (0x153, type 2): "Failed decrypting meta file"
 *                  344 (0x158, type 2): "Unknown meta file magic"
 *                  358 (0x166, type 3): "Failed decrypting block file " << name
 *                  364 (0x16c, type 3): "Gatekeeper GSK failed getting FSS file content"
 *                  370 (0x172, type 5): "Gatekeeper GSK invalid key size"
 *                  377 (0x179, type 2): "Failed loading gatekeeper GSK"
 * Ghidra:
 *   1) FUN_140461490(self, &keyFilesMap, hmacKey, param4) (.c:1897). Nếu
 *      map.size == 0 (.c:1898) ⇒ qWarning 318, *outSlot = QByteArray(),
 *      erase+free map, return outSlot (.c:1899-1911; Ghidra render return
 *      0x60 = RAX artifact từ operator delete(0x60) — ABI sret thật trả
 *      outSlot = param_2, đã ghi dữ liệu vào *outSlot tại .c:1907/2170/
 *      2236/2247/2464/2568).
 *   2) Thử 2 hậu tố {&DAT_1418febb0, &DAT_141902860} (.c:1917-2160): dựng tên
 *      "meta." + suffix (0x6174656d + '.' = "meta."), nếu mapContainsKey ⇒
 *      map[metaName] copy vào metaEncrypted (.c:2064-2135, inline operator[]
 *      FUN_140458020 + FUN_1404590d0 + FUN_140458c90 + FUN_140295800).
 *      Sau 2 hậu tố nếu metaEncrypted.size == 0 (.c:2161) ⇒ qWarning 331,
 *      *outSlot = QByteArray(), return outSlot.
 *   3) Giải mã meta file: FUN_140462bc0(0, &metaEncrypted, hmacKey.toStdString(),
 *      &efek, &metaPlain) (.c:2198-2199). Thất bại ⇒ qWarning 339, *outSlot =
 *      QByteArray(), return outSlot (.c:2239-2279). Thành công ⇒ kiểm tra
 *      metaPlain.size > 7 && *(uint64_t*)metaPlain.data == 0x4154454d534f4b54ULL
 *      ("TKOSMETA" LE) (.c:2215); sai magic ⇒ qWarning 344, *outSlot =
 *      QByteArray(), return outSlot (.c:2228-2237).
 *   4) Thử 2 hậu tố {&DAT_1418febb0, &DAT_141902860} cho "block0." + suffix
 *      (0x636f6c62 + 0x306b + '.' = "block0.") (.c:2216-2559): nếu tồn tại
 *      trong map ⇒ blockEncrypted = map[blockName] (FUN_1404588b0 .c:2433);
 *      giải mã block: FUN_140462bc0(1, &blockEncrypted, hmacKey.toStdString(),
 *      &efek, &blockPlain) (.c:2439-2440). Thất bại ⇒ qCritical 358 ("Failed
 *      decrypting block file " << blockEncrypted/Name; lưu ý Ghidra in
 *      local_c0 = nội dung map[blockName] tại .c:2526-2530 — giữ nguyên!).
 *      Thành công ⇒ fssBa = QByteArray::fromStdString(blockPlain) (.c:2443);
 *      stripFssHeader(&fssBa) (FUN_14045f5a0 .c:2444): false ⇒ qCritical 364;
 *      true ⇒ kiểm tra fssBa.size() > 3, keyLen = *(uint32_t*)fssBa.data(),
 *      keyLen <= (uint64_t)(fssBa.size() - 4) && (keyLen & 0xF) == 0 (.c:2458-
 *      2463): đạt ⇒ *outSlot = fssBa.mid(4) (.c:2464; Ghidra mất arg len=uVar8
 *      do decompiler truncation, giữ mid(4, keyLen) INFERRED + comment),
 *      cleanup & return outSlot! Không đạt ⇒ QtMsgType 5 (qFatal) line 370
 *      "Gatekeeper GSK invalid key size" (.c:2509-2517), tiếp tục vòng lặp.
 *   5) Hết 2 hậu tố không tìm được GSK hợp lệ ⇒ qWarning 377 ("Failed loading
 *      gatekeeper GSK"), *outSlot = QByteArray(), cleanup & return outSlot.
 * ============================================================================ */
QByteArray *FUN_1404603d0(longlong self, QByteArray *outSlot,
                          QByteArray *hmacKey, void *param4)
{
    MsvcStdMapHeader keyFilesMap;                        /* Ghidra local_1a8 / local_1a0 */
    FUN_140461490(self, &keyFilesMap, hmacKey, param4);  /* Ghidra 1897 */

    if (keyFilesMap.size == 0) {                         /* Ghidra 1898: local_1a0 == 0 */
        /* QMessageLogger — AndroidDecryptT6Tee.cpp:318 (0x13e), QtMsgType 2 */
        qWarning() << "Empty gatekeeper key files";      /* Ghidra 1899-1906 */
        *outSlot = QByteArray();                         /* Ghidra 1907 */
        T6FileMapNode *head =
            reinterpret_cast<T6FileMapNode *>(keyFilesMap.head_node);
        FUN_1403386c0(&keyFilesMap, &keyFilesMap, head->parent); /* Ghidra 1908 */
        thunk_FUN_140e3676c(head);                       /* Ghidra 1910 */
        return outSlot;                                  /* Ghidra 1911 (sret param_2; RAX 0x60 noise) */
    }

    /* Ghidra .c:1913-1925: metaEncrypted rỗng; duyệt 2 suffix {DAT_1418febb0,
     * DAT_141902860} tìm "meta.<suffix>" trong keyFilesMap. */
    MsvcStdString metaEncrypted;                         /* Ghidra local_f0..local_d8 */
    initEmptyMsvcString(&metaEncrypted);

    const char *const metaSuffixes[2] = { &DAT_1418febb0, &DAT_141902860 }; /* Ghidra local_78/local_70 */
    for (int idx = 0; idx < 2; ++idx) {
        MsvcStdString suffixStr;                         /* Ghidra local_178..local_160 */
        memset(&suffixStr, 0, sizeof(suffixStr));
        if (idx == 0) {
            FUN_1400ff800(&suffixStr, metaSuffixes[0], 1); /* Ghidra 1924 */
        }
        else {
            size_t slen = 0;
            while (metaSuffixes[idx][slen] != '\0') {    /* Ghidra 2285-2288 */
                ++slen;
            }
            FUN_1400ff800(&suffixStr, metaSuffixes[idx], slen); /* Ghidra 2289 */
        }

        /* Ghidra .c:1926-1983: metaName = "meta." + suffixStr
         * (0x6174656d = "meta" LE, +4 = 0x2e '.'). */
        MsvcStdString metaName;                          /* Ghidra local_158..local_140 */
        buildConcatMsvcString(&metaName, "meta.", 5,
                              constStringData(&suffixStr), suffixStr.size);

        /* Ghidra .c:1987-2136: nếu metaName có trong keyFilesMap ⇒ lấy node
         * qua lower_bound / emplace-if-missing rồi copy value vào metaEncrypted. */
        if (mapContainsKey(&keyFilesMap, &metaName)) {
            T6TreeLookupResult lookup;                   /* Ghidra local_198/uStack_190/local_188 */
            FUN_140458020(&keyFilesMap, &lookup, &metaName); /* Ghidra 2064 */
            T6FileMapNode *targetNode = lookup.bound;    /* Ghidra 2065: local_188 */
            bool needInsert = (targetNode->isNil != 0);  /* Ghidra 2066 */
            if (!needInsert) {
                const int cmp = compareStringBytes(
                    constStringData(&metaName), metaName.size,
                    constStringData(&targetNode->key), targetNode->key.size); /* Ghidra 2067-2098 */
                if (cmp < 0)
                    needInsert = true;
            }
            if (needInsert) {                            /* Ghidra 2101-2126 */
                if (keyFilesMap.size == 0x2aaaaaaaaaaaaaaULL) {
                    // WARNING: Subroutine does not return
                    FUN_14010ca90();                     /* Ghidra 2104 */
                }
                T6FileMapNode *head =
                    reinterpret_cast<T6FileMapNode *>(keyFilesMap.head_node);
                T6FileMapNode *newNode = reinterpret_cast<T6FileMapNode *>(
                    FUN_1404590d0(&keyFilesMap, 1));     /* Ghidra 2108 */
                FUN_140293c50(&newNode->key, &metaName); /* Ghidra 2110 */
                initEmptyMsvcString(&newNode->value);    /* Ghidra 2111-2115 */
                newNode->left = head;                    /* Ghidra 2116 */
                newNode->parent = head;                  /* Ghidra 2117 */
                newNode->right = head;                   /* Ghidra 2118 */
                newNode->color = 0;                      /* Ghidra 2119: *(uint16_t*)(+0x18) = 0 */
                newNode->isNil = 0;
                T6TreeInsertHint hint = { lookup.node, lookup.placeRight }; /* Ghidra 2121-2122 */
                targetNode = reinterpret_cast<T6FileMapNode *>(
                    FUN_140458c90(&keyFilesMap, &hint, newNode)); /* Ghidra 2123 */
            }
            if (&metaEncrypted != &targetNode->value) {  /* Ghidra 2128 */
                FUN_140295800(reinterpret_cast<longlong *>(&metaEncrypted),
                              constStringData(&targetNode->value),
                              static_cast<size_t>(targetNode->value.size)); /* Ghidra 2132 */
            }
        }

        freeMsvcStringHeapBlock(&metaName);              /* Ghidra 2138-2148 */
        freeMsvcStringHeapBlock(&suffixStr);             /* Ghidra 2149-2158 */
    }

    /* Ghidra .c:2161-2189: không tìm thấy meta file hoặc rỗng. */
    if (metaEncrypted.size == 0) {
        /* QMessageLogger — AndroidDecryptT6Tee.cpp:331 (0x14b), QtMsgType 2 */
        qWarning() << "Gatekeeper key meta file not found"; /* Ghidra 2162-2169 */
        *outSlot = QByteArray();                         /* Ghidra 2170 */
        freeMsvcStringHeapBlock(&metaEncrypted);         /* Ghidra 2171-2177 */
        destroyFileMap(&keyFilesMap);                    /* Ghidra 2178-2189 */
        return outSlot;
    }

    /* Ghidra .c:2190-2210: giải mã meta file (type 0) → lấy efek + metaPlain. */
    MsvcStdString efek;                                  /* Ghidra local_118..uStack_100 */
    MsvcStdString metaPlain;                             /* Ghidra local_138..local_120 */
    initEmptyMsvcString(&efek);
    initEmptyMsvcString(&metaPlain);

    MsvcStdString hmacKeyStr;                            /* Ghidra local_c0..local_a8 */
    QByteArray_toStdString(hmacKey, &hmacKeyStr);        /* Ghidra 2198 */
    const bool metaOk = FUN_140462bc0(0, &metaEncrypted, &hmacKeyStr,
                                      &efek, &metaPlain); /* Ghidra 2199 */
    freeMsvcStringHeapBlock(&hmacKeyStr);                /* Ghidra 2200-2209 */

    if (!metaOk) {
        /* QMessageLogger — AndroidDecryptT6Tee.cpp:339 (0x153), QtMsgType 2 */
        qWarning() << "Failed decrypting meta file";     /* Ghidra 2239-2246 */
        *outSlot = QByteArray();                         /* Ghidra 2247 */
        freeMsvcStringHeapBlock(&metaPlain);             /* Ghidra 2248-2258 */
        freeMsvcStringHeapBlock(&efek);                  /* Ghidra 2259-2268 */
        freeMsvcStringHeapBlock(&metaEncrypted);         /* Ghidra 2271-2279 */
        T6FileMapNode *head =
            reinterpret_cast<T6FileMapNode *>(keyFilesMap.head_node);
        FUN_1403386c0(&keyFilesMap, &keyFilesMap, head->parent); /* Ghidra 2505 */
        thunk_FUN_140e3676c(head);                       /* Ghidra 2622 */
        return outSlot;
    }

    /* Ghidra .c:2211-2237: kiểm tra magic 8 byte đầu == "TKOSMETA"
     * (0x4154454d534f4b54 LE). */
    const char *metaData = constStringData(&metaPlain);
    if (metaPlain.size <= 7 ||
        *reinterpret_cast<const uint64_t *>(metaData) != 0x4154454d534f4b54ULL) {
        /* QMessageLogger — AndroidDecryptT6Tee.cpp:344 (0x158), QtMsgType 2 */
        qWarning() << "Unknown meta file magic";         /* Ghidra 2228-2235 */
        *outSlot = QByteArray();                         /* Ghidra 2236 */
        freeMsvcStringHeapBlock(&metaPlain);             /* Ghidra 2483-2488 */
        freeMsvcStringHeapBlock(&efek);                  /* Ghidra 2489-2494 */
        freeMsvcStringHeapBlock(&metaEncrypted);         /* Ghidra 2497-2501 */
        T6FileMapNode *head =
            reinterpret_cast<T6FileMapNode *>(keyFilesMap.head_node);
        FUN_1403386c0(&keyFilesMap, &keyFilesMap, head->parent); /* Ghidra 2505 */
        thunk_FUN_140e3676c(head);                       /* Ghidra 2622 */
        return outSlot;
    }

    /* Ghidra .c:2216-2559: duyệt 2 suffix {DAT_1418febb0, DAT_141902860} tìm
     * "block0.<suffix>" (0x636f6c62 = "bloc", 0x306b = "k0", 0x2e = '.'). */
    const char *const blockSuffixes[2] = { &DAT_1418febb0, &DAT_141902860 }; /* Ghidra local_68/local_60 */
    for (int idx = 0; idx < 2; ++idx) {
        MsvcStdString suffixStr;                         /* Ghidra local_158..local_140 */
        memset(&suffixStr, 0, sizeof(suffixStr));
        if (idx == 0) {
            FUN_1400ff800(&suffixStr, blockSuffixes[0], 1); /* Ghidra 2223 */
        }
        else {
            size_t slen = 0;
            while (blockSuffixes[idx][slen] != '\0') {   /* Ghidra 2629-2632 */
                ++slen;
            }
            FUN_1400ff800(&suffixStr, blockSuffixes[idx], slen); /* Ghidra 2633 */
        }

        MsvcStdString blockName;                         /* Ghidra local_198..local_180 */
        buildConcatMsvcString(&blockName, "block0.", 7,
                              constStringData(&suffixStr), suffixStr.size); /* Ghidra 2294-2353 */

        if (mapContainsKey(&keyFilesMap, &blockName)) {  /* Ghidra 2357-2432 */
            MsvcStdString *mappedVal =
                FUN_1404588b0(&keyFilesMap, &blockName); /* Ghidra 2433 */
            MsvcStdString blockEncrypted;                /* Ghidra local_c0..local_a8 */
            FUN_140293c50(&blockEncrypted, mappedVal);   /* Ghidra 2434 */

            MsvcStdString blockPlain;                    /* Ghidra local_178..local_160 */
            initEmptyMsvcString(&blockPlain);

            MsvcStdString hmacKeyTemp;                   /* Ghidra local_58 */
            QByteArray_toStdString(hmacKey, &hmacKeyTemp); /* Ghidra 2439 */
            const bool blockOk = FUN_140462bc0(1, &blockEncrypted, &hmacKeyTemp,
                                               &efek, &blockPlain); /* Ghidra 2440 */
            FUN_1400f4840(&hmacKeyTemp);                 /* Ghidra 2441 */

            if (blockOk) {
                /* Ghidra .c:2443-2465: fssBa = QByteArray::fromStdString(blockPlain);
                 * stripFssHeader(&fssBa) → kiểm tra u32 keyLen đầu (multiple of 16,
                 * <= size - 4) → *outSlot = fssBa.mid(4, keyLen). */
                QByteArray fssBa = QByteArray::fromStdString(blockPlain); /* Ghidra 2443 */
                if (!CAndroidDecryptT6Tee::stripFssHeader(&fssBa)) { /* Ghidra 2444-2445 */
                    /* QMessageLogger — AndroidDecryptT6Tee.cpp:364 (0x16c), QtMsgType 3 */
                    qCritical() << "Gatekeeper GSK failed getting FSS file content"; /* Ghidra 2446-2454 */
                }
                else {
                    const uint32_t totalSize =
                        static_cast<uint32_t>(fssBa.size()); /* Ghidra 2458 */
                    if (3 < totalSize) {                 /* Ghidra 2459 */
                        const uint32_t keyLen =
                            *reinterpret_cast<const uint32_t *>(fssBa.data()); /* Ghidra 2460-2461 */
                        const int signedSize = fssBa.size(); /* Ghidra 2462 */
                        if (static_cast<uint64_t>(keyLen) <=
                                static_cast<uint64_t>(static_cast<int64_t>(signedSize) - 4) &&
                            (keyLen & 0xFU) == 0) {      /* Ghidra 2463 */
                            /* Ghidra 2464: QByteArray::mid(&fssBa, (int)param_2, 4) —
                             * sret = param_2 (outSlot), pos = 4, len = keyLen (uVar8
                             * trong R9 bị Ghidra ẩn). */
                            *outSlot = fssBa.mid(4, static_cast<int>(keyLen));
                            if (0xF < blockPlain.capacity) {
                                FUN_1400f47c0(&blockPlain, blockPlain.u.heap_ptr,
                                              blockPlain.capacity); /* Ghidra 2466-2468 */
                            }
                            FUN_1400f48a0(&blockEncrypted); /* Ghidra 2472 */
                            if (0xF < blockName.capacity) {
                                FUN_1400f47c0(&blockName, blockName.u.heap_ptr,
                                              blockName.capacity); /* Ghidra 2473-2475 */
                            }
                            if (0xF < suffixStr.capacity) {
                                FUN_1400f47c0(&suffixStr, suffixStr.u.heap_ptr,
                                              suffixStr.capacity); /* Ghidra 2479-2481 */
                            }
                            if (0xF < metaPlain.capacity) {
                                FUN_1400f47c0(&metaPlain, metaPlain.u.heap_ptr,
                                              metaPlain.capacity); /* Ghidra 2483-2485 */
                            }
                            if (0xF < efek.capacity) {
                                FUN_1400f47c0(&efek, efek.u.heap_ptr,
                                              efek.capacity); /* Ghidra 2489-2491 */
                            }
                            if (0xF < metaEncrypted.capacity) {
                                FUN_1400f47c0(&metaEncrypted, metaEncrypted.u.heap_ptr,
                                              metaEncrypted.capacity); /* Ghidra 2497-2499 */
                            }
                            T6FileMapNode *head =
                                reinterpret_cast<T6FileMapNode *>(keyFilesMap.head_node);
                            FUN_1403386c0(&keyFilesMap, &keyFilesMap, head->parent); /* Ghidra 2505 */
                            thunk_FUN_140e3676c(head);   /* Ghidra 2622 */
                            return outSlot;
                        }
                    }
                    /* QMessageLogger — AndroidDecryptT6Tee.cpp:370 (0x172), QtMsgType 5 */
                    qFatal() << "Gatekeeper GSK invalid key size"; /* Ghidra 2509-2516 */
                }
            }
            else {
                /* QMessageLogger — AndroidDecryptT6Tee.cpp:358 (0x166), QtMsgType 3 */
                /* Ghidra .c:2525-2530: stream << "Failed decrypting block file "
                 * << c_str(local_c0 = blockEncrypted). */
                qCritical() << "Failed decrypting block file "
                            << constStringData(&blockEncrypted); /* Ghidra 2521-2533 */
            }

            if (0xF < blockPlain.capacity) {
                FUN_1400f47c0(&blockPlain, blockPlain.u.heap_ptr,
                              blockPlain.capacity);      /* Ghidra 2535-2537 */
            }
            FUN_1400f4840(&blockEncrypted);              /* Ghidra 2541 */
        }

        if (0xF < blockName.capacity) {
            FUN_1400f47c0(&blockName, blockName.u.heap_ptr,
                          blockName.capacity);           /* Ghidra 2542-2550 */
        }
        if (0xF < suffixStr.capacity) {
            FUN_1400f47c0(&suffixStr, suffixStr.u.heap_ptr,
                          suffixStr.capacity);           /* Ghidra 2555-2557 */
        }
    }

    /* Ghidra .c:2560-2623: hết cả 2 suffix đều thất bại. */
    /* QMessageLogger — AndroidDecryptT6Tee.cpp:377 (0x179), QtMsgType 2 */
    qWarning() << "Failed loading gatekeeper GSK";       /* Ghidra 2560-2567 */
    *outSlot = QByteArray();                             /* Ghidra 2568 */
    freeMsvcStringHeapBlock(&metaPlain);                 /* Ghidra 2569-2582 */
    freeMsvcStringHeapBlock(&efek);                      /* Ghidra 2583-2598 */
    freeMsvcStringHeapBlock(&metaEncrypted);             /* Ghidra 2599-2609 */
    destroyFileMap(&keyFilesMap);                        /* Ghidra 2610-2622 */
    return outSlot;
}

/* ============================================================================
 * [VA: 0x140461490 | MOBILeditForensic.exe.c:726988 | FUN_140461490]
 * Reconstructed: qunlocking::FUN_140461490 (CAndroidDecryptT6Tee::loadGatekeeperKeyFiles
 *                — quét thư mục tee_fs Gatekeeper TA trên protect1 / protect2 /
 *                persist và nạp map<filename, content>)
 * Original unit: AndroidDecryptT6Tee.cpp (literal T6 tại .c:3050, line 0x1b6 = 438)
 * Evidence:      QMessageLogger line 438 (0x1b6, QtMsgType 2):
 *                  "Failed loading gatekeeper key files"
 *                Caller duy nhất: FUN_1404603d0 (.c:1897). Gọi FUN_14045ec30
 *                (initNodeSlot) tại .c:3056 trên nhánh thất bại.
 * Ghidra:
 *   1) Cấp phát map cục bộ resultMap (head_node 0x60 B, flag 0x0101, size 0)
 *      (.c:2727-2733).
 *   2) Gọi FUN_14041a850(*(void**)(self + 0x08), &mounts, param3, param4) lấy
 *      vector<T6MountEntry> các phân vùng (.c:2734).
 *   3) Duyệt từng mount entry (.c:2738-3031): kiểm tra tiền tố tên phân vùng:
 *      - size >= 8 && *(uint64_t*)name == 0x31746365746f7270ULL ("protect1")
 *      - hoặc size >= 8 && *(uint64_t*)name == 0x32746365746f7270ULL ("protect2")
 *      - hoặc size >= 7 && memcmp(name, "persist", 7) == 0
 *        (0x73726570 = "pers", 0x7369 = "is", 0x74 = 't') (.c:2748-2766).
 *   4) Với phân vùng khớp, thử 2 subdir candidate {&DAT_141cf324c, &DAT_141cf3250}
 *      (.c:2770-3026): ghép đường dẫn thư mục TA:
 *        dirPrefix = entry.path + "/" + subdir + "/" + PTR_DAT_1434e8820
 *                    + "/" + PTR_DAT_1434e8828 + "/"   (.c:2774-3011)
 *      rồi gọi FUN_14041a3c0(fsHandle, &dirEntries) liệt kê file (.c:3012;
 *      dirPrefix ở local_d8 được truyền qua R8 ẩn bởi Ghidra). Nếu dirEntries
 *      khác rỗng (.c:3015 → LAB_140461d59):
 *      - Với mỗi fileName trong dirEntries (.c:3061-3254): ghép
 *        fullPath = dirPrefix + fileName (.c:3067-3125), đọc nội dung qua
 *        FUN_14041bb10(fsHandle, &fileContent, &fullPath, 0x7fffffffffffffff)
 *        (.c:3126), rồi move-assign vào resultMap[fileName] (.c:3128-3229),
 *        giải phóng temps (.c:3230-3253).
 *      - Swap resultMap sang *outMap (cấp phát head sentinel rỗng mới cho
 *        resultMap rồi dọn dirEntries / dirPrefix / mounts / sentinel cũ) và
 *        return outMap (.c:3255-3351).
 *   5) Nếu không phân vùng/subdir nào có file: giải phóng mounts (.c:3033-3047),
 *      qWarning 438 ("Failed loading gatekeeper key files"), khởi tạo *outMap
 *      rỗng qua FUN_14045ec30 (CAndroidDecryptT6Tee::initNodeSlot), giải phóng
 *      resultMap và return outMap (.c:3048-3060).
 * ============================================================================ */
MsvcStdMapHeader *FUN_140461490(longlong self, MsvcStdMapHeader *outMap,
                                QByteArray *hmacKey, void *param4)
{
    /* Ghidra .c:2727-2733: khởi tạo resultMap rỗng (head sentinel 0x60 B). */
    MsvcStdMapHeader resultMap;                          /* Ghidra local_1d0 / local_1c8 */
    resultMap.head_node = nullptr;
    resultMap.size = 0;
    T6FileMapNode *initHead =
        reinterpret_cast<T6FileMapNode *>(FUN_140e361a4(0x60));
    initHead->left = initHead;
    initHead->parent = initHead;
    initHead->right = initHead;
    initHead->color = 1;                                 /* 0x0101 @+0x18 */
    initHead->isNil = 1;
    resultMap.head_node = initHead;

    void *fsHandle = *reinterpret_cast<void **>(self + 8); /* Ghidra *(param_1 + 8) */
    T6MountVector mounts = { nullptr, nullptr, nullptr }; /* Ghidra local_b8..local_a8 */
    FUN_14041a850(fsHandle, &mounts, hmacKey, param4);   /* Ghidra 2734 */

    const uint64_t noiseByte =
        reinterpret_cast<uintptr_t>(mounts.begin) & 0xFFU; /* Ghidra (ulonglong)ppppuVar26 & 0xff */

    for (T6MountEntry *entry = mounts.begin; entry != mounts.end; ++entry) { /* Ghidra 2738-3031 */
        const char *partName = constStringData(&entry->name);
        const uint64_t partLen = entry->name.size;

        /* Ghidra .c:2748-2766: khớp "protect1", "protect2", hoặc "persist" (tiền tố). */
        bool matchPartition = false;
        if (partLen >= 8 &&
            *reinterpret_cast<const uint64_t *>(partName) == 0x31746365746f7270ULL) {
            matchPartition = true;                       /* "protect1" */
        }
        else if (partLen >= 8 &&
                 *reinterpret_cast<const uint64_t *>(partName) == 0x32746365746f7270ULL) {
            matchPartition = true;                       /* "protect2" */
        }
        else if (partLen >= 7 &&
                 *reinterpret_cast<const uint32_t *>(partName) == 0x73726570U &&
                 *reinterpret_cast<const uint16_t *>(partName + 4) == 0x7369U &&
                 static_cast<uint8_t>(partName[6]) == 0x74U) {
            matchPartition = true;                       /* "persist" */
        }

        if (!matchPartition)
            continue;

        /* Ghidra .c:2770-3026: thử 2 subdir candidate {DAT_141cf324c, DAT_141cf3250}. */
        const char *const subdirs[2] = { &DAT_141cf324c, &DAT_141cf3250 };
        for (int subIdx = 0; subIdx < 2; ++subIdx) {
            const char *segTaUuid = PTR_DAT_1434e8828;   /* Ghidra 2774: local_1b8 */
            const char *segParent = PTR_DAT_1434e8820;   /* Ghidra 2775: local_158 */
            const char *segSubdir = subdirs[subIdx];     /* Ghidra 2776: local_1c0 */

            if (entry->path.size == 0x7fffffffffffffffULL) {
                // WARNING: Subroutine does not return
                FUN_1400e7ad0();                         /* Ghidra 2777-2779 */
            }

            /* Bước 1 (.c:2785-2786): s1 = entry.path + "/" */
            MsvcStdString s1;                            /* Ghidra local_1b0..uStack_198 */
            FUN_140434dc0(&s1, noiseByte, &entry->path,
                          constStringData(&entry->path),
                          static_cast<size_t>(entry->path.size),
                          &DAT_1419069d8, 1);

            /* Bước 2 (.c:2788-2818): s2 = move(s1 += segSubdir) */
            MsvcStdString *p1 = appendBytesToMsvcString(
                &s1, segSubdir, strlen(segSubdir), noiseByte);
            MsvcStdString s2;                            /* Ghidra local_f8..ppppppuStack_e0 */
            moveConstructMsvcString(&s2, p1);

            /* Bước 3 (.c:2820-2845): s3 = move(s2 += "/") */
            MsvcStdString *p2 = appendSlashToMsvcString(&s2, noiseByte);
            MsvcStdString s3;                            /* Ghidra local_190..ppppppuStack_178 */
            moveConstructMsvcString(&s3, p2);

            /* Bước 4 (.c:2847-2876): s4 = move(s3 += segParent) */
            MsvcStdString *p3 = appendBytesToMsvcString(
                &s3, segParent, strlen(segParent), noiseByte);
            MsvcStdString s4;                            /* Ghidra local_118..ppppppuStack_100 */
            moveConstructMsvcString(&s4, p3);

            /* Bước 5 (.c:2878-2903): s5 = move(s4 += "/") */
            MsvcStdString *p4 = appendSlashToMsvcString(&s4, noiseByte);
            MsvcStdString s5;                            /* Ghidra local_138..pppppplStack_120 */
            moveConstructMsvcString(&s5, p4);

            /* Bước 6 (.c:2904-2935): s6 = move(s5 += segTaUuid) */
            MsvcStdString *p5 = appendBytesToMsvcString(
                &s5, segTaUuid, strlen(segTaUuid), noiseByte);
            MsvcStdString s6;                            /* Ghidra local_a0..ppppppuStack_88 */
            moveConstructMsvcString(&s6, p5);

            /* Bước 7 (.c:2937-2961): dirPrefix = move(s6 += "/") */
            MsvcStdString *p6 = appendSlashToMsvcString(&s6, noiseByte);
            MsvcStdString dirPrefix;                     /* Ghidra local_d8..ppppppuStack_c0 */
            moveConstructMsvcString(&dirPrefix, p6);

            /* Giải phóng chuỗi tạm s6..s1 (.c:2962-3011 — đã SSO sau move, giữ
             * đúng thứ tự cleanup Ghidra phòng trường hợp p_i != &s_i). */
            freeMsvcStringHeapBlock(&s6);
            if (0xF < s5.capacity) FUN_1400f47c0(&s5, s5.u.heap_ptr, s5.capacity);
            if (0xF < s4.capacity) FUN_1400f47c0(&s4, s4.u.heap_ptr, s4.capacity);
            freeMsvcStringHeapBlock(&s3);
            if (0xF < s2.capacity) FUN_1400f47c0(&s2, s2.u.heap_ptr, s2.capacity);
            if (0xF < s1.capacity) FUN_1400f47c0(&s1, s1.u.heap_ptr, s1.capacity);

            /* Ghidra .c:3012-3015: liệt kê thư mục dirPrefix (Ghidra ẩn arg3 =
             * &dirPrefix trên R8; xem đối chiếu FuchsiaTee .c:3195). */
            T6StringVector dirEntries = { nullptr, nullptr, nullptr }; /* Ghidra local_170..local_160 */
            FUN_14041a3c0(fsHandle, &dirEntries);

            if (dirEntries.begin != dirEntries.end) {    /* Ghidra 3015 → LAB_140461d59 */
                /* Ghidra .c:3061-3254: đọc từng file trong dirEntries vào resultMap. */
                for (MsvcStdString *fileStr = dirEntries.begin;
                     fileStr != dirEntries.end; ++fileStr) {
                    void *curFsHandle = *reinterpret_cast<void **>(self + 8); /* Ghidra 3064 */
                    MsvcStdString fullPath;              /* Ghidra local_1b0..uStack_198 */
                    buildConcatMsvcString(&fullPath,
                                          constStringData(&dirPrefix), dirPrefix.size,
                                          constStringData(fileStr), fileStr->size); /* Ghidra 3067-3125 */

                    MsvcStdString fileContent;           /* Ghidra local_190..ppppppuStack_178 */
                    initEmptyMsvcString(&fileContent);
                    MsvcStdString *readRes = FUN_14041bb10(
                        curFsHandle, &fileContent, &fullPath,
                        0x7fffffffffffffffULL);          /* Ghidra 3126 */

                    /* Ghidra .c:3128-3203: tìm/chèn node fileStr trong resultMap. */
                    T6FileMapNode *head =
                        reinterpret_cast<T6FileMapNode *>(resultMap.head_node);
                    T6TreeInsertHint hint = { head->parent, 0 }; /* Ghidra local_158/uStack_150 */
                    T6FileMapNode *bound = head;         /* Ghidra pppplVar18 */
                    if (hint.node->isNil == 0) {
                        T6FileMapNode *cur = hint.node;
                        const char *kData = constStringData(fileStr);
                        const uint64_t kLen = fileStr->size;
                        do {
                            hint.node = cur;
                            const int cmp = compareStringBytes(
                                constStringData(&cur->key), cur->key.size,
                                kData, kLen);            /* Ghidra 3137-3172 */
                            if (cmp >= 0) {
                                hint.placeRight = 1;     /* Ghidra 3159 */
                                bound = cur;
                                cur = cur->left;
                            }
                            else {
                                hint.placeRight = 0;     /* Ghidra 3173 */
                                cur = cur->right;
                            }
                        } while (cur->isNil == 0);
                    }

                    if (bound->isNil != 0 ||
                        static_cast<char>(FUN_140439ee0(&resultMap, fileStr,
                                                        &bound->key)) != '\0') { /* Ghidra 3180-3181 */
                        if (resultMap.size == 0x2aaaaaaaaaaaaaaULL) {
                            // WARNING: Subroutine does not return
                            FUN_14010ca90();             /* Ghidra 3182-3184 */
                        }
                        T6FileMapNode *newNode =
                            reinterpret_cast<T6FileMapNode *>(FUN_140e361a4(0x60)); /* Ghidra 3188 */
                        FUN_140293c50(&newNode->key, fileStr); /* Ghidra 3190 */
                        initEmptyMsvcString(&newNode->value);  /* Ghidra 3191-3195 */
                        newNode->left = head;            /* Ghidra 3196 */
                        newNode->parent = head;          /* Ghidra 3197 */
                        newNode->right = head;           /* Ghidra 3198 */
                        newNode->color = 0;              /* Ghidra 3199 */
                        newNode->isNil = 0;
                        bound = reinterpret_cast<T6FileMapNode *>(
                            FUN_140458c90(&resultMap, &hint, newNode)); /* Ghidra 3202 */
                    }

                    /* Ghidra .c:3204-3229: move-assign *readRes → bound->value. */
                    if (&bound->value != readRes) {
                        freeMsvcStringHeapBlock(&bound->value); /* Ghidra 3206-3216 */
                        moveConstructMsvcString(&bound->value, readRes); /* Ghidra 3217-3228 */
                    }

                    freeMsvcStringHeapBlock(&fileContent); /* Ghidra 3230-3242 */
                    freeMsvcStringHeapBlock(&fullPath);    /* Ghidra 3243-3253 */
                }

                /* Ghidra .c:3255-3266: move-construct *outMap từ resultMap
                 * (cấp phát sentinel rỗng mới cho resultMap rồi swap). */
                outMap->head_node = nullptr;
                outMap->size = 0;
                T6FileMapNode *emptyHead =
                    reinterpret_cast<T6FileMapNode *>(FUN_140e361a4(0x60)); /* Ghidra 3257 */
                emptyHead->left = emptyHead;
                emptyHead->parent = emptyHead;
                emptyHead->right = emptyHead;
                emptyHead->color = 1;
                emptyHead->isNil = 1;
                outMap->head_node = resultMap.head_node; /* Ghidra 3262 */
                outMap->size = resultMap.size;           /* Ghidra 3264 */
                resultMap.head_node = emptyHead;         /* Ghidra 3265 */
                resultMap.size = 0;                      /* Ghidra 3266 */

                /* Ghidra .c:3267-3280: giải phóng dirEntries. */
                if (dirEntries.begin != nullptr) {
                    FUN_14030de00(dirEntries.begin, dirEntries.end); /* Ghidra 3268 */
                    const uint64_t capBytes =
                        static_cast<uint64_t>(
                            reinterpret_cast<uintptr_t>(dirEntries.capEnd) -
                            reinterpret_cast<uintptr_t>(dirEntries.begin)) &
                        ~static_cast<uint64_t>(0x1F);
                    freeAlignedVectorBuffer(dirEntries.begin, capBytes); /* Ghidra 3269-3276 */
                }

                /* Ghidra .c:3281-3293: giải phóng dirPrefix. */
                freeMsvcStringHeapBlock(&dirPrefix);

                /* Ghidra .c:3294-3338: giải phóng mounts. */
                if (mounts.begin != nullptr) {
                    for (T6MountEntry *it = mounts.begin; it != mounts.end; ++it) {
                        freeMsvcStringHeapBlock(&it->path);
                        resetMsvcStringSso(&it->path);
                        freeMsvcStringHeapBlock(&it->name);
                        resetMsvcStringSso(&it->name);
                    }
                    const uint64_t mountCapBytes =
                        static_cast<uint64_t>(
                            reinterpret_cast<uintptr_t>(mounts.capEnd) -
                            reinterpret_cast<uintptr_t>(mounts.begin)) &
                        ~static_cast<uint64_t>(0x3F);
                    freeAlignedVectorBuffer(mounts.begin, mountCapBytes);
                }

                /* Ghidra .c:3339-3351: giải phóng resultMap (nay chỉ còn emptyHead). */
                destroyFileMap(&resultMap);
                return outMap;
            }

            /* Ghidra .c:3016-3024: dirEntries rỗng ⇒ giải phóng buffer (nếu có) + dirPrefix. */
            if (dirEntries.begin != nullptr) {
                const uint64_t capCount = static_cast<uint64_t>(
                    reinterpret_cast<uintptr_t>(dirEntries.capEnd) -
                    reinterpret_cast<uintptr_t>(dirEntries.begin)) >> 5;
                FUN_140313b00(&dirEntries, dirEntries.begin, capCount); /* Ghidra 3017 */
            }
            if (0xF < dirPrefix.capacity) {
                FUN_1400f47c0(&dirPrefix, dirPrefix.u.heap_ptr,
                              dirPrefix.capacity);       /* Ghidra 3022-3024 */
            }
        }
    }

    /* Ghidra .c:3033-3047: không tìm được thư mục key files ⇒ giải phóng mounts. */
    if (mounts.begin != nullptr) {
        for (T6MountEntry *it = mounts.begin; it != mounts.end; ++it) {
            FUN_1400f48a0(&it->path);                    /* Ghidra 3036 */
            FUN_1400f48a0(&it->name);                    /* Ghidra 3037 */
        }
        const uint64_t mountCapBytes =
            static_cast<uint64_t>(
                reinterpret_cast<uintptr_t>(mounts.capEnd) -
                reinterpret_cast<uintptr_t>(mounts.begin)) &
            ~static_cast<uint64_t>(0x3F);
        freeAlignedVectorBuffer(mounts.begin, mountCapBytes); /* Ghidra 3039-3046 */
    }

    /* QMessageLogger — AndroidDecryptT6Tee.cpp:438 (0x1b6), QtMsgType 2 */
    qWarning() << "Failed loading gatekeeper key files"; /* Ghidra 3048-3055 */

    /* Ghidra .c:3056: FUN_14045ec30(param_2) — khởi tạo *outMap rỗng. */
    CAndroidDecryptT6Tee::initNodeSlot(reinterpret_cast<T6NodeSlot *>(outMap));

    /* Ghidra .c:3057-3060: dọn resultMap rỗng & return outMap. */
    T6FileMapNode *head = reinterpret_cast<T6FileMapNode *>(resultMap.head_node);
    FUN_1403386c0(&resultMap, &resultMap, head->parent);
    thunk_FUN_140e3676c(head);
    return outMap;
}

/* ============================================================================
 * [VA: 0x140462440 | MOBILeditForensic.exe.c:727704 | FUN_140462440]
 * Reconstructed: qunlocking::FUN_140462440 (CAndroidDecryptT6Tee::loadKeymasterKskFromRpmb
 *                — giữ symbol FUN_140462440 khớp forward decl T6a @327 & call
 *                trong initialize .c:1711; param_1 = this không dùng)
 * Original unit: AndroidDecryptT6Tee.cpp (literal T6 tại 4 QMessageLogger trong
 *                thân hàm: lines 0x186=390, 0x18c=396, 0x191=401, 0x196=406)
 * Evidence:      QMessageLogger lines:
 *                  390 (0x186, type 2): "Failed finding Keymaster KSK file"
 *                  396 (0x18c, type 2): "Keymaster KSK file is empty"
 *                  401 (0x191, type 2): "Keymaster KSK failed getting FSS file content"
 *                  406 (0x196, type 2): "Invalid KSK length"
 *                Đối chiếu structs.h §7 OpTeeRpmb_decryptFileFrames = FUN_14048ab20
 *                (ev_cc9b7926...) và FuchsiaTee FUN_14045acc0 (src/06:2820-3066).
 * Ghidra:
 *   1) Dựng đường dẫn file KSK trong RPMB (.c:3391-3457):
 *      - emptyBase = "" → s1 = FUN_14041d340(&s1, &emptyBase,
 *        "8177F79ED57B394E965F20F6F211F46B") (UUID Keymaster TA dạng hex)
 *      - s1 += "/" → s2 = move(s1)
 *      - kskPath = FUN_14041d340(&kskPath, &s2, "4B65796D6173746572204B534B00")
 *        (= "Keymaster KSK\0" dạng hex). Giải phóng s2, s1, emptyBase.
 *   2) Parse RPMB image: FUN_14048aa00(&rpmbFiles, platformData6) (.c:3458);
 *      tìm entry: kskEntry = FUN_14048b7b0(&rpmbFiles, &kskPath) (.c:3459).
 *   3) kskEntry == nullptr (.c:3460) ⇒ qWarning 390, *outSlot = QByteArray(),
 *      cleanup & return outSlot.
 *   4) Ngược lại: giải mã RPMB frames qua FUN_14048ab20(kskEntry, &kskPlainStr,
 *      hmacKey.toStdString()) (.c:3503-3504) → kskBa = QByteArray::fromStdString
 *      (kskPlainStr) (.c:3505), giải phóng temps (.c:3506-3532).
 *   5) Kiểm tra tuần tự:
 *      - kskBa.size() == 0 (.c:3533) ⇒ qWarning 396, *outSlot = QByteArray()
 *      - !stripFssHeader(&kskBa) (FUN_14045f5a0 .c:3558) ⇒ qWarning 401,
 *        *outSlot = QByteArray()
 *      - kskBa.size() != 0x20 (.c:3585) ⇒ qWarning 406, *outSlot = QByteArray()
 *      - Đạt: *outSlot = QByteArray(kskBa) (32-byte KSK, .c:3610).
 *   6) Giải phóng rpmbFiles + kskPath, return outSlot (.c:3612-3644).
 * ============================================================================ */
QByteArray *FUN_140462440(longlong self, QByteArray *outSlot,
                          QByteArray *hmacKey, QByteArray *platformData6)
{
    (void)self;                                          /* Ghidra param_1 không dùng */

    /* Ghidra .c:3391-3457: dựng kskPath =
     * hex("8177F79ED57B394E965F20F6F211F46B") + "/" + hex("4B65796D6173746572204B534B00"). */
    const char *kskFileHex = PTR_s_4B65796D6173746572204B534B00_1434e8818;
    const char *kmUuidHex = PTR_s_8177F79ED57B394E965F20F6F211F46B_1434e8810;

    MsvcStdString emptyBase;                             /* Ghidra local_b8..uStack_a0 */
    initEmptyMsvcString(&emptyBase);

    MsvcStdString uuidPart;                              /* Ghidra local_78..uStack_60 */
    MsvcStdString *withUuid = FUN_14041d340(&uuidPart, &emptyBase, kmUuidHex); /* Ghidra 3396-3397 */
    withUuid = appendSlashToMsvcString(withUuid, 0);     /* Ghidra 3398-3409 */

    MsvcStdString prefixWithSlash;                       /* Ghidra local_58..uStack_40 */
    moveConstructMsvcString(&prefixWithSlash, withUuid); /* Ghidra 3410-3416 */

    MsvcStdString kskPath;                               /* Ghidra local_98..local_80 */
    FUN_14041d340(&kskPath, &prefixWithSlash, kskFileHex); /* Ghidra 3417 */

    freeMsvcStringHeapBlock(&prefixWithSlash);           /* Ghidra 3418-3430 */
    resetMsvcStringSso(&prefixWithSlash);
    freeMsvcStringHeapBlock(&uuidPart);                  /* Ghidra 3431-3444 */
    resetMsvcStringSso(&uuidPart);
    freeMsvcStringHeapBlock(&emptyBase);                 /* Ghidra 3445-3457 */
    resetMsvcStringSso(&emptyBase);

    /* Ghidra .c:3458-3459: parse RPMB partition & tra kskPath. */
    T6RpmbFileVector rpmbFiles = { nullptr, nullptr, nullptr }; /* Ghidra local_e8..lStack_d8 */
    FUN_14048aa00(&rpmbFiles, platformData6);            /* Ghidra 3458 */
    void *kskEntry = FUN_14048b7b0(&rpmbFiles, &kskPath); /* Ghidra 3459 */

    if (kskEntry == nullptr) {                           /* Ghidra 3460 */
        /* QMessageLogger — AndroidDecryptT6Tee.cpp:390 (0x186), QtMsgType 2 */
        qWarning() << "Failed finding Keymaster KSK file"; /* Ghidra 3461-3468 */
        *outSlot = QByteArray();                         /* Ghidra 3469 */
    }
    else {
        /* Ghidra .c:3503-3532: giải mã RPMB file frames bằng hmacKey. */
        MsvcStdString hmacKeyStr;                        /* Ghidra reuse slot local_b8..uStack_a0 */
        QByteArray_toStdString(hmacKey, &hmacKeyStr);    /* Ghidra 3503 */

        MsvcStdString kskPlainStr;                       /* Ghidra reuse slot local_78..uStack_60 */
        FUN_14048ab20(kskEntry, &kskPlainStr, &hmacKeyStr); /* Ghidra 3504 */
        QByteArray kskBa = QByteArray::fromStdString(kskPlainStr); /* Ghidra 3505 → local_d0 */

        freeMsvcStringHeapBlock(&kskPlainStr);           /* Ghidra 3506-3519 */
        freeMsvcStringHeapBlock(&hmacKeyStr);            /* Ghidra 3520-3532 */

        if (kskBa.size() == 0) {                         /* Ghidra 3533: *(int*)(local_d0+4) == 0 */
            /* QMessageLogger — AndroidDecryptT6Tee.cpp:396 (0x18c), QtMsgType 2 */
            qWarning() << "Keymaster KSK file is empty"; /* Ghidra 3534-3541 */
            *outSlot = QByteArray();                     /* Ghidra 3542 */
        }
        else if (!CAndroidDecryptT6Tee::stripFssHeader(&kskBa)) { /* Ghidra 3558-3559 */
            /* QMessageLogger — AndroidDecryptT6Tee.cpp:401 (0x191), QtMsgType 2 */
            qWarning() << "Keymaster KSK failed getting FSS file content"; /* Ghidra 3560-3568 */
            *outSlot = QByteArray();                     /* Ghidra 3569 */
        }
        else if (kskBa.size() != 0x20) {                 /* Ghidra 3585 */
            /* QMessageLogger — AndroidDecryptT6Tee.cpp:406 (0x196), QtMsgType 2 */
            qWarning() << "Invalid KSK length";          /* Ghidra 3586-3593 */
            *outSlot = QByteArray();                     /* Ghidra 3594 */
        }
        else {
            *outSlot = QByteArray(kskBa);                /* Ghidra 3610 */
        }
    }

    destroyRpmbFileVector(&rpmbFiles);                   /* Ghidra 3470-3493 / 3612-3630 */
    freeMsvcStringHeapBlock(&kskPath);                   /* Ghidra 3495-3500 / 3631-3643 */
    return outSlot;                                      /* Ghidra 3644 */
}

/* ============================================================================
 * [VA: 0x140462b70 | MOBILeditForensic.exe.c:727998 | FUN_140462b70]
 * Reconstructed: qunlocking::FUN_140462b70 (std::vector<std::string>::push_back
 *                (std::string&&) — giữ symbol FUN_140462b70 khớp forward decl
 *                T6a @330 & call trong initialize .c:1717; thân hàm идентичный
 *                pushCandidateKeyInline .c:1737-1756)
 * Original unit: AndroidDecryptT6Tee.cpp (không logger — INFERRED theo caller
 *                duy nhất FUN_140460000 .c:1717 + dải VA xen giữa 62440 & 62bc0,
 *                STYLE_GUIDE §4.2/§4.3)
 * Ghidra: end = vectorHeader[1]; nếu end != capEnd (vectorHeader[2]) ⇒ zero
 *   4 word tại *end, move 4 word từ *src sang *end, reset src (size=0, cap=0xF,
 *   byte0=0), vectorHeader[1] += 0x20; ngược lại gọi FUN_1403cb970(vectorHeader,
 *   end, src) realloc-push (.c:3654-3673).
 * ============================================================================ */
void FUN_140462b70(longlong *vectorHeader, longlong *src)
{
    MsvcStdVectorBytes *vec =
        reinterpret_cast<MsvcStdVectorBytes *>(vectorHeader);
    MsvcStdString *srcStr = reinterpret_cast<MsvcStdString *>(src);
    MsvcStdString *end = reinterpret_cast<MsvcStdString *>(vec->end);
    MsvcStdString *capEnd = reinterpret_cast<MsvcStdString *>(vec->cap_end);

    if (end != capEnd) {                                 /* Ghidra 3655 */
        *end = *srcStr;                                  /* Ghidra 3656-3665: zero + copy 4 word */
        srcStr->size = 0;                                /* Ghidra 3666 */
        srcStr->capacity = 0xF;                          /* Ghidra 3667 */
        srcStr->u.inline_buf[0] = '\0';                  /* Ghidra 3668 */
        vec->end = reinterpret_cast<uint8_t *>(end + 1); /* Ghidra 3669: +0x20 */
        return;
    }
    FUN_1403cb970(vectorHeader, reinterpret_cast<longlong *>(end), src); /* Ghidra 3672 */
}

/* ============================================================================
 * [VA: 0x140462bc0 | MOBILeditForensic.exe.c:728028 | FUN_140462bc0]
 * Reconstructed: qunlocking::FUN_140462bc0 (decryptT6TeeFsFile — giải mã file
 *                tee_fs của TrustKernel T6: type 0 = meta file, type 1 = block
 *                file, dùng AES-GCM/AEAD join FUN_1405db0c0 + FEK unwrap
 *                FUN_14048b470)
 * Original unit: AndroidDecryptT6Tee.cpp (literal T6 tại 5 QMessageLogger trong
 *                thân hàm: lines 0x29=41, 0x3d=61, 0x42=66, 0x52=82, 0x58=88)
 * Evidence:      QMessageLogger lines:
 *                  41 (0x29, type 2): "Invalid meta file size " << size
 *                  61 (0x3d, type 2): "Invalid efek size while decrypting block " << efekSize
 *                  66 (0x42, type 2): "Invalid block file size " << size
 *                  82 (0x52, type 2): "Unknown tee_fs file type"
 *                  88 (0x58, type 2): "Failed decrypting file fek"
 *                Caller: FUN_1404603d0 (.c:2199 với fileType=0, .c:2440 với fileType=1).
 * Ghidra:
 *   1) Khởi tạo nonce12 (local_c0), tag16 (local_80), ciphertext (local_a0) rỗng
 *      (.c:3726-3737).
 *   2) Nhánh theo fileType (param_1):
 *      - fileType == 0 (meta file, .c:3738-3832 & .c:3989-3998):
 *        + encryptedData->size <= 0x2B (43) ⇒ qWarning 41 ("Invalid meta file
 *          size " << size), return false.
 *        + Ngược lại (> 0x2B, tức >= 0x2C = 44 B):
 *          * *inoutEfek = encryptedData[0x00..0x10) (16 B encrypted FEK, .c:3748-3749)
 *          * nonce12    = encryptedData[0x10..0x1C) (12 B IV/nonce, .c:3780)
 *          * tag16      = encryptedData[0x1C..0x2C) (16 B GCM tag, .c:3806)
 *          * ciphertext = encryptedData[0x2C..size) (phần còn lại, .c:3831)
 *      - fileType == 1 (block file, .c:4000-4084):
 *        + inoutEfek->size != 0x10 ⇒ qWarning 61 ("Invalid efek size while
 *          decrypting block " << inoutEfek->size), return false.
 *        + encryptedData->size <= 0x1B (27) ⇒ qWarning 66 ("Invalid block file
 *          size " << size), return false.
 *        + Ngược lại (> 0x1B, tức >= 0x1C = 28 B; dùng lại *inoutEfek từ meta):
 *          * nonce12    = encryptedData[0x00..0x0C) (12 B IV/nonce, .c:4011)
 *          * tag16      = encryptedData[0x0C..0x1C) (16 B GCM tag, .c:4038)
 *          * ciphertext = encryptedData[0x1C..size) (phần còn lại, .c:4064)
 *      - Khác (.c:4085-4091): qWarning 82 ("Unknown tee_fs file type"), return false.
 *   3) Giải mã FEK (.c:3845-3856): FUN_14048b470(&fek, inoutEfek, hmacKeyStr);
 *      fek.size == 0 ⇒ qWarning 88 ("Failed decrypting file fek"), return false.
 *   4) Dựng AAD = *inoutEfek + nonce12 qua FUN_140434dc0 (.c:3858-3870);
 *      cấp phát outLocal = ciphertext.size byte '\0' (.c:3896-3913);
 *      gọi AES-GCM decrypt FUN_1405db0c0(0, ciphertext, fek, outLocal, nonce12,
 *      tag16, aad) (.c:3918-3921); co/duỗi outLocal theo số byte thực tế trả về
 *      (.c:3922-3945); copy-assign *outPlain = outLocal (.c:3946);
 *      return (outPlain->size != 0) (.c:3970).
 * ============================================================================ */
bool FUN_140462bc0(int fileType, const MsvcStdString *encryptedData,
                   const MsvcStdString *hmacKeyStr, MsvcStdString *inoutEfek,
                   MsvcStdString *outPlain)
{
    MsvcStdString nonce12;                               /* Ghidra local_c0..uStack_a8 */
    MsvcStdString tag16;                                 /* Ghidra local_80..uStack_68 */
    MsvcStdString ciphertext;                            /* Ghidra local_a0..uStack_88 */
    initEmptyMsvcString(&nonce12);
    initEmptyMsvcString(&tag16);
    initEmptyMsvcString(&ciphertext);

    bool ok = false;
    uint8_t reserveNoise = 0;                            /* Ghidra local_res8 (0x0f / 0xc0) */

    if (fileType == 0) {                                 /* Ghidra 3738: meta file */
        if (encryptedData->size <= 0x2B) {               /* Ghidra 3739 / 3989 */
            /* QMessageLogger — AndroidDecryptT6Tee.cpp:41 (0x29), QtMsgType 2 */
            qWarning() << "Invalid meta file size " << encryptedData->size; /* Ghidra 3989-3997 */
            goto cleanupSlices;
        }

        const char *raw = constStringData(encryptedData);

        /* Ghidra .c:3740-3757: *inoutEfek = string(raw, 0x10). */
        {
            MsvcStdString tmpEfek;
            memset(&tmpEfek, 0, sizeof(tmpEfek));
            FUN_1400ff800(&tmpEfek, raw, 0x10);
            FUN_14030e920(inoutEfek, &tmpEfek);
            freeMsvcStringHeapBlock(&tmpEfek);
        }

        /* Ghidra .c:3762-3791: nonce12 = string(raw + 0x10, min(size - 0x10, 0x0C)). */
        if (encryptedData->size < 0x10) {
            // WARNING: Subroutine does not return
            FUN_140313790();
        }
        {
            uint64_t n12 = encryptedData->size - 0x10;
            if (0x0C < n12) n12 = 0x0C;
            MsvcStdString tmpNonce;
            memset(&tmpNonce, 0, sizeof(tmpNonce));
            FUN_1400ff800(&tmpNonce, raw + 0x10, static_cast<size_t>(n12));
            freeMsvcStringHeapBlock(&nonce12);
            nonce12 = tmpNonce;
        }

        /* Ghidra .c:3796-3817: tag16 = string(raw + 0x1C, min(size - 0x1C, 0x10)). */
        if (encryptedData->size < 0x1C) {
            // WARNING: Subroutine does not return
            FUN_140313790();
        }
        {
            uint64_t n16 = encryptedData->size - 0x1C;
            if (0x10 < n16) n16 = 0x10;
            MsvcStdString tmpTag;
            memset(&tmpTag, 0, sizeof(tmpTag));
            FUN_1400ff800(&tmpTag, raw + 0x1C, static_cast<size_t>(n16));
            freeMsvcStringHeapBlock(&tag16);
            tag16 = tmpTag;
        }

        /* Ghidra .c:3822-3844: ciphertext = string(raw + 0x2C, size - 0x2C). */
        if (encryptedData->size < 0x2C) {
            // WARNING: Subroutine does not return
            FUN_140313790();
        }
        {
            const size_t ctLen = static_cast<size_t>(encryptedData->size - 0x2C);
            MsvcStdString tmpCt;
            memset(&tmpCt, 0, sizeof(tmpCt));
            FUN_1400ff800(&tmpCt, raw + 0x2C, ctLen);
            freeMsvcStringHeapBlock(&ciphertext);
            ciphertext = tmpCt;
        }
        reserveNoise = 0x0F;                             /* Ghidra 3832 */
    }
    else if (fileType == 1) {                            /* Ghidra 4000: block file */
        if (inoutEfek->size != 0x10) {                   /* Ghidra 4001 / 4076 */
            /* QMessageLogger — AndroidDecryptT6Tee.cpp:61 (0x3d), QtMsgType 2 */
            qWarning() << "Invalid efek size while decrypting block "
                       << inoutEfek->size;               /* Ghidra 4076-4083 */
            goto cleanupSlices;
        }
        if (encryptedData->size <= 0x1B) {               /* Ghidra 4002 / 4068 */
            /* QMessageLogger — AndroidDecryptT6Tee.cpp:66 (0x42), QtMsgType 2 */
            qWarning() << "Invalid block file size " << encryptedData->size; /* Ghidra 4068-4073 */
            goto cleanupSlices;
        }

        const char *raw = constStringData(encryptedData);

        /* Ghidra .c:4003-4023: nonce12 = string(raw, 0x0C). */
        {
            MsvcStdString tmpNonce;
            memset(&tmpNonce, 0, sizeof(tmpNonce));
            FUN_1400ff800(&tmpNonce, raw, 0x0C);
            freeMsvcStringHeapBlock(&nonce12);
            nonce12 = tmpNonce;
        }

        /* Ghidra .c:4028-4050: tag16 = string(raw + 0x0C, min(size - 0x0C, 0x10)). */
        if (encryptedData->size < 0x0C) {
            // WARNING: Subroutine does not return
            FUN_140313790();
        }
        {
            uint64_t n16 = encryptedData->size - 0x0C;
            if (0x10 < n16) n16 = 0x10;
            MsvcStdString tmpTag;
            memset(&tmpTag, 0, sizeof(tmpTag));
            FUN_1400ff800(&tmpTag, raw + 0x0C, static_cast<size_t>(n16));
            freeMsvcStringHeapBlock(&tag16);
            tag16 = tmpTag;
        }

        /* Ghidra .c:4055-4066 & 3834-3844: ciphertext = string(raw + 0x1C, size - 0x1C). */
        if (encryptedData->size < 0x1C) {
            // WARNING: Subroutine does not return
            FUN_140313790();
        }
        {
            const size_t ctLen = static_cast<size_t>(encryptedData->size - 0x1C);
            MsvcStdString tmpCt;
            memset(&tmpCt, 0, sizeof(tmpCt));
            FUN_1400ff800(&tmpCt, raw + 0x1C, ctLen);
            freeMsvcStringHeapBlock(&ciphertext);
            ciphertext = tmpCt;
        }
        reserveNoise = 0xC0;                             /* Ghidra 4065 */
    }
    else {
        /* QMessageLogger — AndroidDecryptT6Tee.cpp:82 (0x52), QtMsgType 2 */
        qWarning() << "Unknown tee_fs file type";        /* Ghidra 4086-4095 */
        goto cleanupSlices;
    }

    /* Ghidra .c:3845-3987 (LAB_140463118): unwrap FEK bằng hmacKeyStr rồi
     * AES-GCM decrypt ciphertext với AAD = efek + nonce12. */
    {
        MsvcStdString fek;                               /* Ghidra local_60..local_48 */
        FUN_14048b470(&fek, inoutEfek, hmacKeyStr);      /* Ghidra 3845 */

        if (fek.size == 0) {                             /* Ghidra 3846 */
            /* QMessageLogger — AndroidDecryptT6Tee.cpp:88 (0x58), QtMsgType 2 */
            qWarning() << "Failed decrypting file fek";  /* Ghidra 3847-3854 */
            ok = false;
        }
        else {
            if (0x7fffffffffffffffULL - inoutEfek->size < nonce12.size) {
                // WARNING: Subroutine does not return
                FUN_1400e7ad0();                         /* Ghidra 3858-3860 */
            }

            /* Ghidra .c:3862-3870: aad = *inoutEfek + nonce12. */
            MsvcStdString aad;                           /* Ghidra local_100..uStack_e8 */
            FUN_140434dc0(&aad, 0, inoutEfek,
                          constStringData(inoutEfek),
                          static_cast<size_t>(inoutEfek->size),
                          constStringData(&nonce12),
                          static_cast<size_t>(nonce12.size));

            const char *ctData    = constStringData(&ciphertext);
            const uint64_t ctLen  = ciphertext.size;
            const char *fekData   = constStringData(&fek);
            const uint64_t fekLen = fek.size;
            const char *ivData    = constStringData(&nonce12);
            const uint64_t ivLen  = nonce12.size;
            const char *tagData   = constStringData(&tag16);
            const uint64_t tagLen = tag16.size;
            const char *aadData   = constStringData(&aad);
            const uint64_t aadLen = aad.size;

            /* Ghidra .c:3896-3913: pre-resize outLocal = ctLen byte '\0'. */
            MsvcStdString outLocal;                      /* Ghidra local_e0..local_c8 */
            initEmptyMsvcString(&outLocal);
            const uint64_t noiseArg = static_cast<uint64_t>(reserveNoise | 0x30U); /* Ghidra 3900 */
            if (ctLen == 0) {
                outLocal.size = 0;
                outLocal.u.inline_buf[0] = '\0';
            }
            else if (0xF < ctLen) {
                FUN_14030e3d0(&outLocal, ctLen, noiseArg, ctLen, '\0'); /* Ghidra 3907 */
            }
            else {
                outLocal.size = ctLen;
                memset(outLocal.u.inline_buf, 0, static_cast<size_t>(ctLen));
                outLocal.u.inline_buf[ctLen] = '\0';
            }

            /* Ghidra .c:3914-3921: AES-GCM decrypt + auth check. */
            char *outBuf = stringData(&outLocal);
            const uint64_t written = reinterpret_cast<uint64_t>(FUN_1405db0c0(
                0, ctData, ctLen, fekData, fekLen,
                outBuf, outLocal.size,
                ivData, ivLen, tagData, tagLen, aadData, aadLen));

            /* Ghidra .c:3922-3945: co/duỗi outLocal theo written. */
            if (outLocal.size < written) {
                const uint64_t extra = written - outLocal.size;
                if (outLocal.capacity - outLocal.size < extra) {
                    FUN_14030e3d0(&outLocal, extra, noiseArg, extra, '\0'); /* Ghidra 3925 */
                }
                else {
                    char *growPtr = stringData(&outLocal) + outLocal.size;
                    outLocal.size = written;
                    memset(growPtr, 0, static_cast<size_t>(extra));
                    growPtr[extra] = '\0';
                }
            }
            else {
                outLocal.size = written;
                stringData(&outLocal)[written] = '\0';
            }

            /* Ghidra .c:3946-3970: copy sang *outPlain, dọn outLocal & aad. */
            FUN_14030e920(outPlain, &outLocal);
            freeMsvcStringHeapBlock(&outLocal);
            freeMsvcStringHeapBlock(&aad);
            ok = (outPlain->size != 0);                  /* Ghidra 3970 */
        }

        freeMsvcStringHeapBlock(&fek);                   /* Ghidra 3972-3986 */
    }

cleanupSlices:
    freeMsvcStringHeapBlock(&ciphertext);                /* Ghidra 4100-4112 */
    freeMsvcStringHeapBlock(&tag16);                     /* Ghidra 4113-4125 */
    freeMsvcStringHeapBlock(&nonce12);                   /* Ghidra 4126-4135 */
    return ok;                                           /* Ghidra 4136 */
}

/* ============================================================================
 * [VA: 0x140463600 | MOBILeditForensic.exe.c:728492 | FUN_140463600]
 * Reconstructed: qunlocking::t6ScalarDeletingDtorThunk1 (FUN_140463600 —
 *                INFERRED scalar deleting destructor thunk: không có 멤버
 *                nào cần hủy riêng, chỉ gọi operator delete khi bit 0 bật)
 * Original unit: AndroidDecryptT6Tee.cpp (không logger / không caller trực tiếp
 *                trong tập carved — INFERRED thuộc T6 theo dải VA ngay sau
 *                FUN_140462bc0 và trước Teegris 0x140463850, STYLE_GUIDE §4.2/§4.3;
 *                xem precedent FuchsiaTee.cpp:1091-1132 scalarDeletingDtorThunk1..3)
 * Ghidra: if ((param_2 & 1) != 0) thunk_FUN_140e3676c(param_1); return param_1.
 * ============================================================================ */
void *t6ScalarDeletingDtorThunk1(void *self, uint64_t deletingFlags)
{
    if ((deletingFlags & 1) != 0) {                      /* Ghidra 4143 */
        thunk_FUN_140e3676c(self);                       /* Ghidra 4144 */
    }
    return self;                                         /* Ghidra 4146 */
}

/* ============================================================================
 * [VA: 0x140463630 | MOBILeditForensic.exe.c:728503 | FUN_140463630]
 * Reconstructed: qunlocking::t6ScalarDeletingDtorThunk2 (FUN_140463630 —
 *                INFERRED scalar deleting destructor thunk #2, cùng thân hàm
 *                với FUN_140463600 cho lớp helper/trustlet thứ hai)
 * Original unit: AndroidDecryptT6Tee.cpp (INFERRED — VA-adjacent 0x140463600..636b0,
 *                STYLE_GUIDE §4.2/§4.3)
 * Ghidra: if ((param_2 & 1) != 0) thunk_FUN_140e3676c(param_1); return param_1.
 * ============================================================================ */
void *t6ScalarDeletingDtorThunk2(void *self, uint64_t deletingFlags)
{
    if ((deletingFlags & 1) != 0) {                      /* Ghidra 4153 */
        thunk_FUN_140e3676c(self);                       /* Ghidra 4154 */
    }
    return self;                                         /* Ghidra 4156 */
}

/* ============================================================================
 * [VA: 0x140463660 | MOBILeditForensic.exe.c:728514 | FUN_140463660]
 * Reconstructed: qunlocking::packT6UuidTaBlob (FUN_140463660 — INFERRED: đóng
 *                gói cặp {QUuid 16 B, char taName[16]} 32 B dùng làm định danh
 *                TA cho FUN_1404636b0 / Teegris writeDerivationBlob)
 * Original unit: AndroidDecryptT6Tee.cpp (INFERRED — VA-adjacent 0x140463600..636b0,
 *                không logger / không caller trực tiếp trong tập carved;
 *                layout output 0x20 B khớp chính xác tham số `param_3` của
 *                FUN_1404636b0 ngay bên dưới và `TeegrisUuidBlob` tại
 *                AndroidDecryptTeegrisTee.cpp:196-199)
 * Ghidra: param_1 không dùng (this); copy 16 B QUuid từ param_3 sang param_2[0..1]
 *   (.c:4166-4168); zero 16 B tại param_2[2..3] (.c:4169-4170); nếu param_4 !=
 *   nullptr ⇒ đo strlen(param_4), kẹp tối đa 0x10, memcpy vào param_2 + 2
 *   (.c:4171-4180); return param_2 (.c:4181).
 * ============================================================================ */
T6UuidTaBlob *packT6UuidTaBlob(void *unusedSelf, T6UuidTaBlob *outBlob,
                               const QUuid *uuid, const char *taName)
{
    (void)unusedSelf;                                    /* Ghidra param_1 không dùng */
    outBlob->uuid = *uuid;                               /* Ghidra 4166-4168: 2 qword */
    memset(outBlob->taName, 0, sizeof(outBlob->taName)); /* Ghidra 4169-4170: param_2[2..3] = 0 */
    if (taName != nullptr) {                             /* Ghidra 4171 */
        size_t len = 0;
        while (taName[len] != '\0') {                    /* Ghidra 4172-4175 */
            ++len;
        }
        if (0x10 < len) {                                /* Ghidra 4176-4178 */
            len = 0x10;
        }
        memcpy(outBlob->taName, taName, len);            /* Ghidra 4179 */
    }
    return outBlob;                                      /* Ghidra 4181 */
}

/* ============================================================================
 * [VA: 0x1404636b0 | MOBILeditForensic.exe.c:728540 | FUN_1404636b0]
 * Reconstructed: qunlocking::serializeT6DerivationInput (FUN_1404636b0 —
 *                INFERRED: tuần tự hóa input KDF NIST SP 800-108 Counter Mode
 *                qua QDataStream LittleEndian: u32(0) || label || '\0' ||
 *                uuid.toRfc4122() || taName[16] || context || i32(keyBytes*8))
 * Original unit: AndroidDecryptT6Tee.cpp (INFERRED — VA-adjacent 0x140463600..636b0
 *                cuối vùng T6 trong file 05 trước Teegris 0x140463850 ở file 04;
 *                đối chiếu hàm anh em FUN_140463c70 =
 *                CAndroidDecryptTeegrisTee::writeDerivationBlob tại
 *                AndroidDecryptTeegrisTee.cpp:344-370 — phần serialize
 *                QDataStream trùng khớp từng byte!)
 * Ghidra: param_1 không dùng (this); mở QDataStream(&buf, WriteOnly=2),
 *   setByteOrder(LittleEndian=1) (.c:4201-4203); bitLen = keyBytes * 8 (.c:4204);
 *   uuidRfc = QUuid::toRfc4122(&uuidBlob->uuid) (.c:4205, sret vào slot
 *   local_res10); ghi tuần tự:
 *     ds << (int)0;                                     (.c:4206 — counter slot)
 *     ds.writeRawData(labelSpan->data, labelSpan->size);(.c:4207)
 *     ds << '\0';                                       (.c:4208)
 *     ds.writeRawData(uuidRfc.data(), uuidRfc.size());  (.c:4209-4211)
 *     ds.writeRawData(uuidBlob->taName, 0x10);          (.c:4212: param_3 + 0x10)
 *     ds.writeRawData(ctxSpan->data, ctxSpan->size);    (.c:4213)
 *     ds << bitLen;                                     (.c:4214)
 *   Nếu ds.status() == 0 (QDataStream::Ok) ⇒ *out = QByteArray(buf); ngược lại
 *   *out = QByteArray() rỗng (.c:4215-4225). RAII hủy uuidRfc, ds, buf;
 *   return out (.c:4226-4230).
 * ============================================================================ */
QByteArray *serializeT6DerivationInput(void *unusedSelf, QByteArray *out,
                                       const T6UuidTaBlob *uuidBlob,
                                       const T6RawSpan *labelSpan,
                                       const T6RawSpan *contextSpan,
                                       int keyBytes)
{
    (void)unusedSelf;                                    /* Ghidra param_1 không dùng */

    QByteArray buf;                                      /* Ghidra local_res18 */
    QDataStream ds(&buf, 2);                             /* Ghidra 4202: QIODevice::WriteOnly */
    ds.setByteOrder(1);                                  /* Ghidra 4203: QDataStream::LittleEndian */

    const int bitLen = keyBytes * 8;                     /* Ghidra 4204 */
    QByteArray uuidRfc = uuidBlob->uuid.toRfc4122();     /* Ghidra 4205 (sret local_res10) */

    ds << 0;                                             /* Ghidra 4206: counter placeholder */
    ds.writeRawData(labelSpan->data,
                    static_cast<int>(labelSpan->size));  /* Ghidra 4207 */
    ds << '\0';                                          /* Ghidra 4208 */
    ds.writeRawData(uuidRfc.data(), uuidRfc.size());     /* Ghidra 4209-4211 */
    ds.writeRawData(uuidBlob->taName, 0x10);             /* Ghidra 4212: param_3 + 0x10 */
    ds.writeRawData(contextSpan->data,
                    static_cast<int>(contextSpan->size));/* Ghidra 4213 */
    ds << bitLen;                                        /* Ghidra 4214 */

    if (ds.status() == 0) {                              /* Ghidra 4215-4220: QDataStream::Ok */
        *out = QByteArray(buf);
    }
    else {                                               /* Ghidra 4221-4225 */
        *out = QByteArray();
    }
    return out;                                          /* Ghidra 4230 */
}

} // namespace qunlocking
