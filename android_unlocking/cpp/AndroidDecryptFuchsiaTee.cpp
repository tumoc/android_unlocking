/*
 * AndroidDecryptFuchsiaTee.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\AndroidDecryptFuchsiaTee.cpp
 * Nguồn tái tạo: ../src/06_tee_optee_trusty_rpmb_avb.c — 61/256 hàm
 *   (markers 5–65, source L258–4161). Markers 1–4 → AndroidDecryptTrustlet.cpp;
 *   markers 66–71 → AndroidDecryptAvb.cpp; 72–234 → AndroidDecryptTrustyKeymaster.cpp;
 *   235–256 + REA banner → AndroidDecryptOpTeeRpmb.cpp.
 * Subsystem: OP-TEE / Fuchsia Keymaster TEE (CFuchsiaKeymaster) — band A:
 *   container/vector machinery (idiom MSVC std::vector/std::map), band B/C:
 *   keymaster provider, SSK/master-key derivation, secure storage dirf.db,
 *   gatekeeper/KSK key files.
 * Style: xem STYLE_GUIDE.md.
 *
 * Mã QtMsgType trong literal QMessageLogger: 2 = qWarning, 3 = qCritical.
 * Logger calls của unit này (logger_full.txt): source lines 1638, 1752, 1831,
 *   1868, 1903, 1968/1983/2013/2024/2053/2065/2095, 2367/2512/2569/2719,
 *   2945, 3262 — tất cả nằm trong markers 40, 43–46, 48–50 (band B/C).
 * Evidence: Ghidra symbol qunlocking::_anon_7173DCB9::CFuchsiaKeymaster::vftable
 *   (L738, trong FUN_140458270) ⇒ lớp CFuchsiaKeymaster (namespace qunlocking).
 * Lưu ý: source có thêm block `[FID Helper] thunk_FUN_140458ef0` (L895) — duplicate
 *   thân hàm của FUN_140458ef0, KHÔNG nằm trong 256 marker VA (sigmap 257 dòng
 *   = 256 VA + 1 REA); tái tạo tại vị trí nguồn kèm comment.
 */

#include "../include/android_unlocking_structs.h"
#include <stdint.h>
#include <string.h>

/* ---- Forward declare VectorHeader in namespace qunlocking for ext prototypes ---- */
namespace qunlocking { struct VectorHeader; }

/* ---- ext khai báo (hàm ngoài tập carved — MSVC CRT/STL/Qt) ---- */
void _invalid_parameter_noinfo_noreturn(void);   /* ext: MSVC noreturn assert */
void *FUN_140e361a4(size_t size);                /* ext: operator new thunk */
void  FUN_140e3676c(void *block);                /* ext: operator delete thunk */
void  thunk_FUN_140e3676c(void *block);          /* ext: operator delete thunk */
void  FUN_1400eab20(void);                       /* ext: MSVC length guard (noreturn) */
void  FUN_14010ca90(void);                       /* ext: MSVC noreturn (map overflow) */
void  FUN_140293c50(void *dst, const void *src); /* ext: MsvcString copy-assign (full) */
void  FUN_140295800(void *dst, const char *data, uint64_t size);
                                                 /* ext: MsvcString assign (data,size) */
void  FUN_1403ea740(void *elem);                 /* ext: Entry30 element destructor */
uint  FUN_140439ee0(void *map, const void *key, void *hint);
                                                 /* ext: _Tree emplace helper (trả char) */
void  FUN_1403386c0(void *a, void *b, void *c);  /* ext: vector dispose helper (UNKNOWN) */
void  _eh_vector_destructor_iterator_(void *first, size_t elemSize, size_t count,
                                     void (*dtor)(void *));
                                                 /* ext: EH cleanup helper */
void  FUN_1400e1f80(void);                       /* ext: QMessageLogger ctor */
void  *FUN_140565240(void *logger, void *stream, int type, const char *file,
                      int line);                 /* ext: qWarning(2)/qCritical(3) stream */
void  FUN_1405e0e10(QByteArray *out, const QByteArray *key, const QByteArray *salt);
                                                 /* ext: UNKNOWN — derive KDF/hash
                                                  * 3-QByteArray (call L1632/1661/
                                                  * 2007/2608: (out, key, salt)) */
void  *FUN_1400ff800(MsvcStdString *out, const void *data, size_t len);
                                                 /* ext: MsvcString ctor (data,len) */
void  FUN_140313790(void);                       /* ext: MSVC throw (noreturn) */
void  FUN_1404571c0(void);                       /* ext: MSVC length guard (noreturn) */
void  FUN_14030e920(MsvcStdString *dst, const MsvcStdString *src);
                                                 /* ext: MsvcString copy-assign */
void  FUN_140388140(MsvcStdString *out, void *ctx, MsvcStdString *salt8,
                    MsvcStdString *key17);      /* ext: UNKNOWN — derive(salt, key) */
QVariant *FUN_140415a30(void *platformB, QVariant *sretOut, uint requestType);
                                                 /* ext: platform requestType lookup
                                                  * (Kinibi precedent: 2/3 = masterKey,
                                                  * 5 = hwCode, 6 = rpmb) */
uint32_t FUN_140416ba0(void *platformB);          /* ext: teeType -> platform id */
void    *FUN_14041b2b0(void *blobPlatformA, void *scratch, void *seedTagStr,
                       void *arg4);                /* ext: seed builder (Kinibi L45) */
QByteArray *FUN_140415bc0(QByteArray *sret, int n, void *seed);
                                                 /* ext: Root-of-Trust builder
                                                  * (Kinibi L47 / file 02 L738) */
void  FUN_140e3681c(int *guard);                  /* ext: _Init_thread_header */
void  _Init_thread_footer(int *guard);            /* ext: MSVC thread-safe static init */
void  FUN_1418c4a20(void);                        /* ext: atexit dtor static gkTaUuid */
void  FUN_1418c4a10(void);                        /* ext: atexit dtor static gkKeyMagic */
void  FUN_140339490(void *pair);                  /* ext: EntryNode pair<string,string> dtor */
void  FUN_1400f48a0(void *str);                   /* ext: MsvcString::~MsvcString */
void  FUN_1400f47c0(void *alloc, void *buf, uint64_t cap);
                                                 /* ext: std::allocator<char>::deallocate */
char *FUN_1400ff730(void *str, uint64_t *newCap); /* ext: MsvcString::_Allocate_for_capacity */
uint64_t FUN_140348ef0(const QByteArray *haystack, const QByteArray *needle);
                                                 /* ext: QByteArray::startsWith / contains */
MsvcStdString *FUN_1403137b0(MsvcStdString *s, const char *data, size_t len);
                                                 /* ext: MsvcString::append(data, len) */
MsvcStdString *FUN_140305a70(MsvcStdString *s, uint64_t grow, uint64_t unused,
                             const void *src, size_t len);
                                                 /* ext: MsvcString::_Reallocate_grow_by */
void  FUN_1400e7ad0(void);                        /* ext: MSVC string too long (noreturn) */
char *FUN_1400ea8f0(size_t bytes);                /* ext: MsvcString::_Allocate<16> */
void  FUN_14041a850(void *blobPlatform, qunlocking::VectorHeader *outVec, void *arg3,
                    uint64_t arg4);               /* ext: list platform mounts/partitions */
void  FUN_14041a3c0(void *blobPlatform, qunlocking::VectorHeader *outFiles);
                                                 /* ext: list directory entries */
void  FUN_14041bb10(void *blobPlatform, MsvcStdString *outContent,
                    const MsvcStdString *filePath, uint64_t arg4);
                                                 /* ext: read file content from platform */
MsvcStdString *FUN_14041fba0(MsvcStdString *out, const void *first,
                             const void *last, size_t hintLen);
                                                 /* ext: MsvcString range ctor [first,last) */
void  FUN_1403d2fd0(MsvcStdString *s, uint64_t newSize, char fill);
                                                 /* ext: MsvcString::resize(n, ch) */
uint64_t FUN_1405db0c0(int mode, const void *in, uint64_t inLen,
                       const void *key, uint64_t keyLen, void *out,
                       uint64_t outLen, const void *iv, uint64_t ivLen,
                       const void *tag, uint64_t tagLen,
                       const void *aad, uint64_t aadLen);
                                                 /* ext: AES-GCM decrypt/encrypt */
void  FUN_14045d330(longlong ctxField10, QByteArray *sret, void *self,
                    QByteArray *in, int param4, int mode);
                                                 /* ext: keymaster op dispatch (mode 0/2) */
qunlocking::VectorHeader *FUN_14048aa00(qunlocking::VectorHeader *outVec, QByteArray *rpmb);
                                                 /* OpTeeRpmb: parse RPMB FS frames */
void *FUN_14048b7b0(qunlocking::VectorHeader *rpmbFiles, const MsvcStdString *path);
                                                 /* OpTeeRpmb: find RPMB file by path */
MsvcStdString *FUN_14048ab20(void *rpmbEntry, MsvcStdString *sret,
                             MsvcStdString *fekKey);
                                                 /* OpTeeRpmb::decryptFileFrames */
MsvcStdString *FUN_14048b470(MsvcStdString *sret, const MsvcStdString *in,
                             const MsvcStdString *key);
                                                 /* OpTeeRpmb: AES-ECB unwrap FEK */

/* ---- extern globals / TLS (markers 48–49) ---- */
extern uint32_t    _tls_index;
extern void       *ThreadLocalStoragePointer;
extern int32_t     DAT_143665fe0;                 /* static init guard #1 */
extern QByteArray  DAT_143665fd8;                 /* static gkTaUuid ("4334574D...") */
extern int32_t     DAT_143665ff0;                 /* static init guard #2 */
extern QByteArray  DAT_143665fe8;                 /* static gkKeyMagic ("B16B00B5") */
extern const char *PTR_DAT_1434e8800;             /* Keymaster TA UUID hex C-string */
extern const char *PTR_DAT_1434e8808;             /* Keymaster KSK filename C-string */
extern const char  DAT_1419069d8;                 /* "/" literal */
typedef struct QUuid QUuid;                      /* ext: Qt5 QUuid — opaque */
typedef struct QVariant QVariant;                 /* ext: Qt5 QVariant — opaque */

namespace std { void _Xlength_error(const char *what); } /* ext: MSVC STL */

namespace qunlocking {

/* ============================================================================
 * Layout Band A (INFERRED từ offset Ghidra param_1/param_2 — không có alias §7):
 *
 * VectorHeader — header vector MSVC x64: {begin@+0x00, end@+0x08, cap_end@+0x10}.
 * OwnedVariant60 — sub-object variant của Entry60 (element+0x20, 0x40 byte).
 *   w0..w3/result (+0x00..+0x20) = data words (chỉ dùng khi tag 0/3 — POD copy);
 *   payload@+0x28, managerVtable@+0x30, tag@+0x38 (low-2-bit discriminator).
 *   Manager vtable slots (element+0x50): [0] destroy(arg = payload | base),
 *   [1] clone (case 1: vtbl[1](payload) → ghi kết quả vào payload slot;
 *   case 2: vtbl[1]() không arg, kết quả bỏ), [2] moveClone(dst, src).
 *   Tag: 0/3 = POD, 1 = owned payload, 2 = inline clone (FUN_140458460/a90/7e0).
 * Entry60 (0x60) — phần tử vector#1: {MsvcString key@+0x00, OwnedVariant60@+0x20}.
 * Entry30 (0x30) — phần tử vector#2: {int32@+0x00, MsvcString@+0x08, byte@+0x28}.
 * Entry18 (0x18) — {QByteArray@+0x00, QByteArray@+0x08, int32@+0x10}
 *   (Qt5 QByteArray = 1 con trỏ QArrayData*).
 * EntryNode (0x60) — MSVC _Tree_node: {left@+0x00, parent@+0x08, right@+0x10,
 *   color@+0x18, isNil@+0x19, key MsvcString@+0x20, value MsvcString@+0x40}.
 *   Bằng chứng field order: FUN_140458020 khởi động descent tại *(head+8)
 *   (head->_Parent = root — MSVC idiom); descend-left đọc node[0], descend-right
 *   đọc node[0x10]; FUN_140458c90 đặt newNode->parent = hint (param_3[1]).
 * ============================================================================ */

struct VectorHeader {
    char *begin;    /* +0x00 */
    char *end;      /* +0x08 */
    char *capEnd;   /* +0x10 */
};

struct OwnedVariant60 {
    uint64_t w0, w1, w2, w3;    /* +0x00..+0x20: data words (case 0 copy) */
    uint64_t result;            /* +0x20: case 1 = vtbl[1](payload) result */
    uint64_t payload;           /* +0x28: case 1 argument */
    const void **managerVtable; /* +0x30: [0] destroy, [1] copy, [2] move-ctor */
    uint64_t tag;                /* +0x38: low 2 bits = discriminator */
};

struct Entry60 {
    MsvcStdString  key;      /* +0x00 */
    OwnedVariant60 variant;  /* +0x20 */
};                            /* sizeof = 0x60 */

struct Entry30 {
    int32_t       code;     /* +0x00 */
    int32_t       pad04;    /* +0x04 */
    MsvcStdString text;     /* +0x08 */
    char          flag;     /* +0x28 */
    char          pad29[7]; /* +0x29..+0x2F */
};                           /* sizeof = 0x30 */

struct Entry18 {
    QByteArray first;   /* +0x00 */
    QByteArray second;  /* +0x08 */
    int32_t    code;    /* +0x10 */
    int32_t    pad14;   /* +0x14 */
};                           /* sizeof = 0x18 */

struct EntryNode {
    EntryNode    *left;   /* +0x00 — descend-left (FUN_140458020 L640: node[0]) */
    EntryNode    *parent; /* +0x08 — newNode->parent = hint (FUN_140458c90 L1281) */
    EntryNode    *right;  /* +0x10 — descend-right (FUN_140458020 L652: node[2]) */
    char          color;  /* +0x18 — 0 = đỏ, 1 = đen (root = 1, L1286/L1305) */
    char          isNil;  /* +0x19 */
    char          pad1A[6];
    MsvcStdString key;    /* +0x20 */
    MsvcStdString value;  /* +0x40 */
};                        /* sizeof = 0x60 */

struct TreeLookupResult {   /* Ghidra FUN_140458020 param_2 */
    EntryNode *node;    /* +0x00 */
    int        found;   /* +0x08 */
    EntryNode *hint;    /* +0x10 */
};

struct InsertHint {         /* Ghidra FUN_140458c90 param_2 = {node, found} */
    EntryNode *node;    /* +0x00 */
    int        found;   /* +0x08 */
};

/* ---- Layout Band B/C (INFERRED — offset Ghidra markers 43–46; không có
 *      alias §7). ----
 *
 * FuchsiaPasswordHandle — Ghidra param_2 của FUN_1404594f0 (longlong*):
 *   +0x00 data (password blob), +0x08 size (phải = 0x3a),
 *   +0x10 MsvcString field10 (← copy gatekeeper key),
 *   +0x30 MsvcString field30 (← FUN_140388140(salt8, key17)),
 *   +0x70 MsvcString field70 (← tail data+0x19, min(size-25, 32) byte),
 *   +0x90 uint32 field90 (= 0 sau khi populate).
 * FuchsiaKeyContext — Ghidra param_1 của FUN_1404594f0/790/820/8a0 (khung
 *   CAndroidDecryptTee-like — so với AndroidDecryptKinibiTee.cpp L105-125):
 *   +0x08 blobPlatform (arg0 FUN_14041b2b0 — Kinibi m_blobPlatform),
 *   +0x18 platformB (FUN_140415a30/140416ba0 — Kinibi m_platformB),
 *   +0x28 provider = CFuchsiaKeymaster* member (marker 46: swap + vcall dtor
 *         old; markers 44/45: view provider vtbl[2]/[3] AES/RSA material),
 *   +0x30 MsvcString gatekeeperKey (u@+0x30, size@+0x40, cap@+0x48) — marker 46
 *         ghi kết quả FUN_14045a100 (gatekeeper key file) vào đây.
 * FuchsiaKeymasterProvider — cùng hình TrustletKeymasterProvider
 *   (AndroidDecryptTrustlet.cpp): vftable@+0x00, enabled@+0x08;
 *   vtbl[2] (+0x10) = getAesKeyMaterial, vtbl[3] (+0x18) = getRsaKeyMaterial.
 */
struct FuchsiaPasswordHandle {
    char          *data;           /* +0x00 */
    uint64_t       size;           /* +0x08 — phải = 0x3a (L1757) */
    MsvcStdString  field10;        /* +0x10 (ph[2]) — ends +0x30 */
    MsvcStdString  field30;        /* +0x30 (ph[6]) — ends +0x50 */
    char           pad50[0x20];    /* +0x50..+0x6F — UNKNOWN */
    MsvcStdString  field70;        /* +0x70 (ph[0xe]) — ends +0x90 */
    uint32_t       field90;        /* +0x90 (ph[0x12]) */
    uint32_t       pad94[2];       /* +0x94..+0x9B */
};

struct FuchsiaKeyContext {
    char           pad00[8];       /* +0x00..+0x07 — vftable/base (UNKNOWN) */
    void          *blobPlatform;   /* +0x08 — FUN_14041b2b0 arg0 (Kinibi m_blobPlatform) */
    char           pad10[8];       /* +0x10..+0x17 — UNKNOWN */
    char          *platformB;     /* +0x18 — FUN_140415a30/140416ba0 arg (Kinibi m_platformB) */
    char          *pad20;          /* +0x20 — UNKNOWN */
    void          *provider;        /* +0x28 — CFuchsiaKeymaster* member (marker 46 swap) */
    MsvcStdString  gatekeeperKey;  /* +0x30: size@+0x40, cap@+0x48 — ends +0x50 */
};

struct FuchsiaKeymasterProvider {
    const void **vftable;   /* +0x00 */
    char         enabled;   /* +0x08 */
};

namespace {

/* ext idiom: giải phóng buffer vector cấp phát theo kiểu aligned-new của MSVC
 * (Ghidra: capBytes > 0xFFF ⇒ raw pointer tại begin-8, sanity gap ≤ 0x1F
 * → _invalid_parameter_noinfo_noreturn; ngược lại delete thẳng begin). */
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
    FUN_140e3676c(raw);
}

/* ext idiom: giải phóng block heap của MsvcString — Ghidra pattern:
 * capacity > 0xF ⇒ nếu capacity+1 > 0xFFF thì free header word tại data-8
 * (kèm sanity check 0x1F → _invalid_parameter_noinfo_noreturn), ngược lại
 * free thẳng data (cùng hình freeMsvcStringHeapBlock trong
 * AndroidDecryptTrustlet.cpp). */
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

/* ---- forward declarations trong tệp (nguyên bản C++ có prototype; Ghidra
 *      emit theo thứ tự VA nên một số hàm được dùng trước khi định nghĩa) ---- */
Entry60 *copyRange60(const Entry60 *src, uint64_t count, Entry60 *dst);
                                                 /* FUN_140458100 */
Entry30 *copyRange30(const char *src, uint64_t count, Entry30 *dst);
                                                 /* FUN_140458180 */
Entry18 *copyRange18(const Entry18 *src, const Entry18 *end, Entry18 *dst);
                                                 /* FUN_1404581f0 */
OwnedVariant60 *variant60CopyConstruct(OwnedVariant60 *dst, const OwnedVariant60 *src);
                                                 /* FUN_140458460 */
void destroyEntry60(Entry60 *entry);              /* FUN_1404587e0 */
void variant60MoveAssign(OwnedVariant60 *dst, OwnedVariant60 *src);
                                                 /* FUN_140458a90 */
void allocEntry60Buffer(VectorHeader *vec, uint64_t count); /* FUN_140458b70 */
void allocEntry30Buffer(VectorHeader *vec, uint64_t count); /* FUN_140458c00 */
EntryNode *treeInsertFixup(MsvcStdMapHeader *map, InsertHint *hint,
                          EntryNode *node);       /* FUN_140458c90 */
void clearVector60(VectorHeader *vec);             /* FUN_140458ef0 */
void clearVector30(VectorHeader *vec);             /* FUN_140458fb0 */
void throwVectorTooLong60(void);                    /* FUN_140459070 */
void throwVectorTooLong18(void);                    /* FUN_140459090 */
void throwVectorTooLong30(void);                    /* FUN_1404590b0 */
QByteArray *loadFuchsiaGatekeeperKey(FuchsiaKeyContext *self,
                                     QByteArray *outKey,
                                     QByteArray *ssk);
                                                 /* FUN_14045a100 — marker 48
                                                  * (load secure storage dirf
                                                  * database → gatekeeper key
                                                  * file; arg2 = sret slot
                                                  * local_f8, return = sret) */
QByteArray *loadFuchsiaKeymasterKsk(FuchsiaKeyContext *self,
                                    QByteArray *kskOut,
                                    QByteArray *ssk,
                                    QByteArray *rpmb);
                                                 /* FUN_14045acc0 — marker 49
                                                  * (find Keymaster KSK file in
                                                  * RPMB; return = kskOut) */
MsvcStdMapHeader *loadFuchsiaSecureStorageFiles(FuchsiaKeyContext *self,
                                                MsvcStdMapHeader *outMap,
                                                void *unused3,
                                                uint64_t unused4);
                                                 /* FUN_14045b3c0 — marker 50 */
MsvcStdString *decryptOpteeSecureStorageFile(MsvcStdString *outPlain,
                                             MsvcStdString *encBlob,
                                             MsvcStdString *tskKey);
                                                 /* FUN_14045bf20 — marker 52 */

/* ============================================================================
 * [VA: 0x140457860 | MOBILeditForensic.exe.c:719430 | FUN_140457860]
 * Reconstructed: qunlocking::quuidCopyConstructThunk (INFERRED — thunk copy ctor)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: param_1 không dùng; QUuid::QUuid(param_2) → return param_2.
 * ============================================================================ */
QUuid *quuidCopyConstructThunk(undefined8 /*param_1*/, QUuid *param_2)
{
    new (param_2) QUuid();
    return param_2;
}

/* ============================================================================
 * [VA: 0x140457880 | MOBILeditForensic.exe.c:719439 | FUN_140457880]
 * Reconstructed: qunlocking::vector60AssignFromRange
 *   (INFERRED — std::vector<Entry60>::assign(first, last))
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: param_1 = vector header, param_2 = src begin, param_3 = count.
 *   - cap < count: max_size guard 0x2aaaaaaaaaaaaaa (→ throwVectorTooLong60
 *     noreturn); newCap = max(cap + cap/2, count) [MSVC growth 1.5x]; destroy
 *     toàn bộ phần tử cũ (destroyEntry60) + free buffer (freeVectorBlock idiom
 *     data-8); allocEntry60Buffer(newCap); copyRange60(src, count, begin).
 *     Nội dung cũ mất (assign semantics — destroy trước khi realloc).
 *   - cap >= count, size < count: copy-assign [begin,end) từ src — string qua
 *     FUN_140295800(data,size), variant qua temp (FUN_140458460 copy-construct
 *     vào local_68 rồi FUN_140458a90 move-assign); self-checkdst!=src mỗi phần
 *     tử; còn lại (count-size) → copyRange60(src+size, ..., end).
 *   - size >= count: copy-assign count phần tử, destroy [begin+count, end),
 *     end = begin + count*0x60.
 * ============================================================================ */
void vector60AssignFromRange(VectorHeader *vec, const Entry60 *src, uint64_t count)
{
    Entry60 *begin = reinterpret_cast<Entry60 *>(vec->begin);
    uint64_t cap = static_cast<uint64_t>(vec->capEnd - vec->begin) / 0x60;

    if (cap < count) {
        if (0x2aaaaaaaaaaaaaaULL < count)
            throwVectorTooLong60();               /* FUN_140459070 — noreturn */

        uint64_t newCap = 0x2aaaaaaaaaaaaaaULL;
        if (cap <= 0x2aaaaaaaaaaaaaaULL - (cap >> 1)) {
            newCap = (cap >> 1) + cap;            /* MSVC growth: cap + cap/2 */
            if (newCap < count)
                newCap = count;
        }
        if (begin != nullptr) {
            for (Entry60 *it = begin; it != reinterpret_cast<Entry60 *>(vec->end); it++)
                destroyEntry60(it);                /* FUN_1404587e0 */
            freeVectorBlock(vec->begin,
                            static_cast<uint64_t>(vec->capEnd - vec->begin));
            vec->begin = vec->end = vec->capEnd = nullptr;
        }
        allocEntry60Buffer(vec, newCap);           /* FUN_140458b70 */
        vec->end = reinterpret_cast<char *>(
            copyRange60(src, count, reinterpret_cast<Entry60 *>(vec->begin)));
        return;
    }

    const Entry60 *endPtr = reinterpret_cast<const Entry60 *>(vec->end);
    uint64_t size = static_cast<uint64_t>(vec->end - vec->begin) / 0x60;
    if (size < count) {
        Entry60 *dst = begin;
        const Entry60 *s = src;
        if (dst != endPtr) {
            do {
                if (dst != s) {
                    const char *data = (s->key.capacity > 0xF)
                        ? s->key.u.heap_ptr : s->key.u.inline_buf;
                    FUN_140295800(&dst->key, data, s->key.size);
                    OwnedVariant60 tmp;                        /* local_68 */
                    variant60CopyConstruct(&tmp, &s->variant); /* FUN_140458460 */
                    variant60MoveAssign(&dst->variant, &tmp); /* FUN_140458a90 */
                }
                dst++;
                s++;
            } while (dst != reinterpret_cast<Entry60 *>(vec->end));
        }
        vec->end = reinterpret_cast<char *>(
            copyRange60(s, count - size, reinterpret_cast<Entry60 *>(vec->end)));
        return;
    }

    /* Shrink: copy-assign count phần tử + erase đuôi. */
    Entry60 *newEnd = begin + count;
    for (uint64_t i = 0; i < count; i++) {
        Entry60 *dst = begin + i;
        const Entry60 *s = src + i;
        if (dst != s) {
            const char *data = (s->key.capacity > 0xF)
                ? s->key.u.heap_ptr : s->key.u.inline_buf;
            FUN_140295800(&dst->key, data, s->key.size);
            OwnedVariant60 tmp;
            variant60CopyConstruct(&tmp, &s->variant);
            variant60MoveAssign(&dst->variant, &tmp);
        }
    }
    for (Entry60 *it = newEnd; it != endPtr; it++)
        destroyEntry60(it);
    vec->end = reinterpret_cast<char *>(newEnd);
}

/* ============================================================================
 * [VA: 0x140457ad0 | MOBILeditForensic.exe.c:719539 | FUN_140457ad0]
 * Reconstructed: qunlocking::vector30AssignFromRange
 *   (INFERRED — std::vector<Entry30>::assign(first, last))
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: giống FUN_140457880 nhưng phần tử 0x30 byte:
 *   - max_size guard 0x555555555555555 (→ throwVectorTooLong30);
 *   - realloc path: destroy phần tử cũ qua FUN_1403ea740 (ext), free buffer,
 *     allocEntry30Buffer, copyRange30(src, count, begin);
 *   - grow-in-place: copy-assign [begin,end) — code = `*dst = *src` dword,
 *     string self-check rồi FUN_140295800(data,size), flag byte@+0x28 copy
 *     sau; rồi construct (count-size) phần tử mới: code copy, string qua
 *     FUN_140293c50 (full copy), flag copy; end tiến tới;
 *   - shrink: copy-assign count + destroy [begin+count, end) + co end.
 * ============================================================================ */
void vector30AssignFromRange(VectorHeader *vec, const Entry30 *src, uint64_t count)
{
    Entry30 *begin = reinterpret_cast<Entry30 *>(vec->begin);
    uint64_t cap = static_cast<uint64_t>(vec->capEnd - vec->begin) / 0x30;

    if (cap < count) {
        if (0x555555555555555ULL < count)
            throwVectorTooLong30();               /* FUN_1404590b0 — noreturn */

        uint64_t newCap = 0x555555555555555ULL;
        if (cap <= 0x555555555555555ULL - (cap >> 1)) {
            newCap = (cap >> 1) + cap;
            if (newCap < count)
                newCap = count;
        }
        if (begin != nullptr) {
            for (Entry30 *it = begin; it != reinterpret_cast<Entry30 *>(vec->end); it++)
                FUN_1403ea740(it);                 /* ext: Entry30 dtor */
            freeVectorBlock(vec->begin,
                            static_cast<uint64_t>(vec->capEnd - vec->begin));
            vec->begin = vec->end = vec->capEnd = nullptr;
        }
        allocEntry30Buffer(vec, newCap);           /* FUN_140458c00 */
        vec->end = reinterpret_cast<char *>(
            copyRange30(reinterpret_cast<const char *>(src), count,
                       reinterpret_cast<Entry30 *>(vec->begin)));
        return;
    }

    const Entry30 *endPtr = reinterpret_cast<const Entry30 *>(vec->end);
    uint64_t size = static_cast<uint64_t>(vec->end - vec->begin) / 0x30;
    if (size < count) {
        Entry30 *dst = begin;
        const Entry30 *s = src;
        if (dst != endPtr) {
            do {
                dst->code = s->code;                /* Ghidra 425 */
                if (&dst->text != &s->text) {       /* self-check string */
                    const char *data = (s->text.capacity > 0xF)
                        ? s->text.u.heap_ptr : s->text.u.inline_buf;
                    FUN_140295800(&dst->text, data, s->text.size);
                }
                dst->flag = s->flag;
                dst++;
                s++;
            } while (dst != reinterpret_cast<Entry30 *>(vec->end));
        }
        /* Construct (count - size) phần tử mới từ src[size..count). */
        for (uint64_t i = size; i < count; i++) {
            Entry30 *d = reinterpret_cast<Entry30 *>(vec->end) + (i - size);
            d->code = src[i].code;
            FUN_140293c50(&d->text, &src[i].text);  /* full copy */
            d->flag = src[i].flag;
        }
        vec->end = reinterpret_cast<char *>(
            reinterpret_cast<Entry30 *>(vec->end) + (count - size));
        return;
    }

    Entry30 *newEnd = begin + count;
    for (uint64_t i = 0; i < count; i++) {
        Entry30 *dst = begin + i;
        const Entry30 *s = src + i;
        dst->code = s->code;
        if (&dst->text != &s->text) {
            const char *data = (s->text.capacity > 0xF)
                ? s->text.u.heap_ptr : s->text.u.inline_buf;
            FUN_140295800(&dst->text, data, s->text.size);
        }
        dst->flag = s->flag;
    }
    for (Entry30 *it = newEnd; it != endPtr; it++)
        FUN_1403ea740(it);
    vec->end = reinterpret_cast<char *>(newEnd);
}

/* ============================================================================
 * [VA: 0x140457d70 | MOBILeditForensic.exe.c:719661 | FUN_140457d70]
 * Reconstructed: qunlocking::destroyRange18 (INFERRED — vector<Entry18> dtor range)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: destroy [param_1, param_2) stride 0x18: ~QByteArray(elem+8) rồi
 *   ~QByteArray(elem) (thứ tự ngược chiều tạo).
 * ============================================================================ */
void destroyRange18(Entry18 *first, Entry18 *last)
{
    for (; first != last; first++) {
        first->second.~QByteArray();
        first->first.~QByteArray();
    }
}

/* ============================================================================
 * [VA: 0x140457db0 | MOBILeditForensic.exe.c:719673 | FUN_140457db0]
 * Reconstructed: qunlocking::vector18InsertAt
 *   (INFERRED — std::vector<Entry18>::insert(pos, value))
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: param_1 = vector header, param_2 = pos, param_3 = value.
 *   - index = (pos-begin)/0x18 (Ghidra: idiom /6+sign rồi >>2-sign);
 *     size == 0xaaaaaaaaaaaaaaa → throwVectorTooLong18 (noreturn).
 *   - newCap = max(size+1, cap + cap/2) [growth 1.5x]; overflow → FUN_1400eab20;
 *     buffer mới theo idiom MSVC: 0 → null; < 0x1000 → operator new thẳng;
 *     ngược lại new(bytes+0x27) rồi align 0x20 ((p+0x27) & ~0x1F), raw ptr lưu
 *     tại (aligned-8); alloc null → _invalid_parameter_noinfo_noreturn.
 *   - Construct value tại newBuf + index*0x18: 2 QByteArray copy-ctor + dword.
 *   - copyRange18 hai dải: [begin,pos) → newBuf; [pos,end) → this+0x18.
 *   - Destroy toàn bộ phần tử cũ + free buffer cũ (freeVectorBlock idiom).
 *   - Header mới {newBuf, newBuf+(size+1)*0x18, newBuf+newCapBytes};
 *     return this (phần tử vừa chèn).
 * ============================================================================ */
Entry18 *vector18InsertAt(VectorHeader *vec, Entry18 *pos, const Entry18 *value)
{
    Entry18 *begin = reinterpret_cast<Entry18 *>(vec->begin);
    const Entry18 *srcEnd = reinterpret_cast<const Entry18 *>(vec->end);
    const int64_t byteDiff = static_cast<int64_t>(
        reinterpret_cast<const char *>(pos) - vec->begin);
    const int64_t lVar10 = byteDiff / 6 + (byteDiff >> 63);        /* Ghidra 518 */
    const uint64_t index =
        static_cast<uint64_t>((lVar10 >> 2) - (lVar10 >> 63));      /* Ghidra 553 */
    const uint64_t size =
        static_cast<uint64_t>(srcEnd - begin);                      /* Ghidra 519 */

    if (size == 0xaaaaaaaaaaaaaaaULL)
        throwVectorTooLong18();               /* FUN_140459090 — noreturn */

    const uint64_t newSize = size + 1;
    uint64_t cap = static_cast<uint64_t>(vec->capEnd - vec->begin) / 0x18;
    if (0xaaaaaaaaaaaaaaaULL - (cap >> 1) < cap)
        FUN_1400eab20();                     /* ext: length guard, noreturn */
    cap = (cap >> 1) + cap;                 /* cap * 1.5 — Ghidra 533 */
    uint64_t newCapElems = newSize;
    if (newSize <= cap)
        newCapElems = cap;                   /* Ghidra 534-537 */
    if (0xaaaaaaaaaaaaaaaULL < newCapElems)
        FUN_1400eab20();                     /* Ghidra 538 */
    const uint64_t newCapBytes = newCapElems * 0x18;

    /* Cấp phát buffer mới — idiom MSVC aligned-new (Ghidra 540-552). */
    char *newBuf = nullptr;
    if (newCapBytes != 0) {
        if (newCapBytes < 0x1000) {
            newBuf = static_cast<char *>(FUN_140e361a4(newCapBytes));
        } else {
            if (newCapBytes + 0x27 <= newCapBytes)
                FUN_1400eab20();
            void *rawBlock = FUN_140e361a4(newCapBytes + 0x27);
            if (rawBlock == nullptr)
                _invalid_parameter_noinfo_noreturn();   /* Ghidra LAB_14045800c */
            newBuf = reinterpret_cast<char *>(
                (reinterpret_cast<uintptr_t>(rawBlock) + 0x27) &
                static_cast<uintptr_t>(~0x1FULL));
            *reinterpret_cast<void **>(newBuf - 8) = rawBlock;
        }
    }

    Entry18 *inserted = reinterpret_cast<Entry18 *>(newBuf + index * 0x18);
    QByteArray::QByteArray(&inserted->first, &value->first);   /* Ghidra 554 */
    QByteArray::QByteArray(&inserted->second, &value->second); /* Ghidra 555 */
    inserted->code = value->code;                              /* Ghidra 556 */

    /* Copy hai dải [begin,pos) và [pos,end) sang buffer mới (Ghidra 557-566). */
    const Entry18 *copySrc = begin;
    Entry18 *copyDst = reinterpret_cast<Entry18 *>(newBuf);
    if (pos != srcEnd) {
        copyRange18(copySrc, pos, copyDst);
        copySrc = pos;
        copyDst = inserted + 1;            /* Ghidra: pQVar12 = this + 0x18 */
    }
    copyRange18(copySrc, srcEnd, copyDst);

    /* Destroy phần tử cũ + free buffer cũ (Ghidra 567-584). */
    if (begin != nullptr) {
        for (Entry18 *it = begin; it != srcEnd; it++) {
            it->second.~QByteArray();
            it->first.~QByteArray();
        }
        freeVectorBlock(vec->begin,
                        static_cast<uint64_t>(vec->capEnd - vec->begin));
    }

    vec->begin = newBuf;
    vec->end = newBuf + newSize * 0x18;
    vec->capEnd = newBuf + newCapBytes;
    return inserted;
}

/* ============================================================================
 * [VA: 0x140458020 | MOBILeditForensic.exe.c:719768 | FUN_140458020]
 * Reconstructed: qunlocking::treeLowerBoundFind
 *   (INFERRED — std::_Tree descent + found flag)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: param_1 = map header (_Myhead = *param_1), param_2 = TreeLookupResult
 *   out, param_3 = key truy vấn (MsvcString).
 *   - out->found = 0; out->hint = head; node = *(head+8); out->node = node.
 *   - Lặp khi node không nil (+0x19): memcmp(node->key, query, min size) rồi
 *     so độ dài → {-1: key<query, 0: bằng, +1: key>query}; cmp >= 0 →
 *     hint = node, found = 1, đi LEFT; cmp < 0 → found = 0, đi RIGHT.
 *   Return param_2.
 * ============================================================================ */
TreeLookupResult *treeLowerBoundFind(MsvcStdMapHeader *map, TreeLookupResult *out,
                                    const MsvcStdString *query)
{
    EntryNode *head = reinterpret_cast<EntryNode *>(map->head_node);
    out->found = 0;
    out->hint = head;
    EntryNode *node = *reinterpret_cast<EntryNode **>(
        reinterpret_cast<char *>(head) + 8);       /* Ghidra 610 — head->_Parent = root */
    out->node = node;

    while (node->isNil == '\0') {
        out->node = node;

        const char *keyData = (node->key.capacity > 0xF)
            ? node->key.u.heap_ptr : node->key.u.inline_buf;
        const char *queryData = (query->capacity > 0xF)
            ? query->u.heap_ptr : query->u.inline_buf;
        const uint64_t keySize = node->key.size;
        const uint64_t cmpLen = (query->size < keySize) ? query->size : keySize;
        const int cmp = memcmp(keyData, queryData, cmpLen);

        int goLeft;
        if (cmp == 0) {
            goLeft = (keySize < query->size) ? -1 : 1;  /* Ghidra 632-636 */
        } else {
            goLeft = (cmp < 0) ? -1 : 1;                 /* Ghidra 643-649 */
        }

        if (goLeft > 0) {
            out->hint = node;                            /* Ghidra 638 */
            out->found = 1;
            node = node->left;                           /* Ghidra 640 */
        } else {
            out->found = 0;
            node = node->right;                          /* Ghidra 652 */
        }
    }
    return out;
}

/* ============================================================================
 * [VA: 0x140458100 | MOBILeditForensic.exe.c:719839 | FUN_140458100]
 * Reconstructed: qunlocking::copyRange60 (INFERRED — copy_range Entry60)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: copy count phần tử: FUN_140293c50(dst,src) = MsvcString copy-assign
 *   (full), FUN_140458460(dst+0x20, src+0x20) = variant copy-construct;
 *   stride 0x60; return dst mới (end).
 * ============================================================================ */
Entry60 *copyRange60(const Entry60 *src, uint64_t count, Entry60 *dst)
{
    for (; count != 0; count--) {
        FUN_140293c50(dst, src);                            /* ext: string copy */
        variant60CopyConstruct(&dst->variant, &src->variant);
        dst++;
        src++;
    }
    return dst;
}

/* ============================================================================
 * [VA: 0x140458180 | MOBILeditForensic.exe.c:719853 | FUN_140458180]
 * Reconstructed: qunlocking::copyRange30 (INFERRED — copy_range Entry30)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: param_1 = địa chỉ byte đầu src (longlong, không phải con trỏ typed);
 *   Ghidra dùng puVar1 = src+0x28 rồi đọc code tại puVar1-0x28, string tại
 *   puVar1-0x20 (FUN_140293c50 full copy), flag tại puVar1; stride 0x30;
 *   return dst mới (end). guard `if (param_2 != 0)`.
 * ============================================================================ */
Entry30 *copyRange30(const char *srcStart, uint64_t count, Entry30 *dst)
{
    const Entry30 *src = reinterpret_cast<const Entry30 *>(srcStart);
    if (count != 0) {
        do {
            dst->code = src->code;                         /* Ghidra 683 */
            FUN_140293c50(&dst->text, &src->text);         /* Ghidra 684 */
            dst->flag = src->flag;                        /* Ghidra 685 */
            dst++;
            src++;
        } while (--count != 0);
    }
    return dst;
}

/* ============================================================================
 * [VA: 0x1404581f0 | MOBILeditForensic.exe.c:719874 | FUN_1404581f0]
 * Reconstructed: qunlocking::copyRange18 (INFERRED — copy_range Entry18)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: copy-construct [src, end): 2 QByteArray copy-ctor + dword int;
 *   return dst (Ghidra trả param_3 — giữ nguyên con trỏ đầu).
 * ============================================================================ */
Entry18 *copyRange18(const Entry18 *src, const Entry18 *end, Entry18 *dst)
{
    if (src != end) {
        do {
            QByteArray::QByteArray(&dst->first, &src->first);   /* Ghidra 706 */
            QByteArray::QByteArray(&dst->second, &src->second); /* Ghidra 707-708 */
            dst->code = src->code;                             /* Ghidra 710 */
            dst++;
            src++;
        } while (src != end);
    }
    return dst;
}

/* ---- extern: Ghidra vftable symbol (L738) — bằng chứng tên lớp CFuchsiaKeymaster
 * (Ghidra: qunlocking::_anon_7173DCB9::CFuchsiaKeymaster::vftable). ---- */
extern const void *const CFuchsiaKeymaster_vftable;

/* ---- CFuchsiaKeymaster (0x40 byte) — layout từ FUN_140458270 (ctor) +
 *      FUN_140458a40 (dtor, marker 27). INFERRED từ offset Ghidra param_1. ---- */
struct CFuchsiaKeymaster {
    const void **vftable;   /* +0x00 */
    uint8_t      flag08;    /* +0x08: Ghidra ghi byte = 1 (L737) */
    char         pad09[7];  /* +0x09..+0x0F */
    VectorHeader vec60;      /* +0x10: vector<Entry60> — ctor push 1 phần tử */
    VectorHeader vec30;      /* +0x28: vector<Entry30> — ctor push 2 phần tử */
};                           /* sizeof = 0x40 */

namespace {

/* MSVC string release idiom: capacity > 0xF ⇒ heap buffer tại u.heap_ptr;
 * raw = *(data-8) khi capBytes > 0xFFF (gap ≤ 0x1F), delete(raw). */
void releaseStringHeap(MsvcStdString *s)
{
    if (0xF < s->capacity)
        freeVectorBlock(s->u.heap_ptr, s->capacity + 1);
}

/* MSVC clear-string: size=0, cap=0xF, byte0=0 → empty SSO. */
void clearString(MsvcStdString *s)
{
    s->size = 0;
    s->capacity = 0xF;
    reinterpret_cast<char *>(s)[0] = 0;
}

/* Copy 4 word MsvcString (union×2 + size + capacity) — bước đầu move-idiom
 * trong ctor (source clear param ngay sau khi copy word). */
void copyStringWords(MsvcStdString *dst, const MsvcStdString *src)
{
    uint64_t *dw = reinterpret_cast<uint64_t *>(dst);
    const uint64_t *sw = reinterpret_cast<const uint64_t *>(src);
    dw[0] = sw[0];
    dw[1] = sw[1];
    dw[2] = sw[2];
    dw[3] = sw[3];
}

} // namespace

/* ============================================================================
 * [VA: 0x140458270 | MOBILeditForensic.exe.c:719899 | FUN_140458270]
 * Reconstructed: qunlocking::CFuchsiaKeymaster::CFuchsiaKeymaster
 *   (INFERRED — ctor; tên lớp từ vftable symbol L738)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: self = {vftable@+0x00 (L738), byte@+0x08 = 1 (L737), zero
 *   +0x10..+0x3F (L739-744) = 2 vector header rỗng}.
 *   - param_2 (MsvcString): copy 4 word vào temp Entry60 (local_88..uStack_70,
 *     L745-748), clear param_2 (L749-751), zero variant temp (L752-759),
 *     FUN_140457880(self+0x10, &temp, 1) push 1 Entry60 {key = copy(param_2),
 *     variant = empty} (L760); _eh_vector_destructor_iterator_(&temp, 0x60, 1,
 *     FUN_1404587e0) dọn temp (L761).
 *   - param_3: copy 4 word (L762-765), clear param_3 (L766-768); dựng template
 *     2×Entry30 trên cùng block temp (L769-776):
 *       elem0 = {code = 0 (L769: local_88 &= 0xFFFFFFFF00000000 — dword trên
 *               là padding giữ nguyên, low dword = code = 0), text = copy(param_3),
 *               flag = 1 (L770: CONCAT71(uStack_60._1_7_, 1))},
 *       elem1 = {code = 2 (L771: CONCAT44 — low dword = 2), text = ""
 *               (L772-775: words/size = 0, cap = 0xF), flag = 0 (L776:
 *               uStack_30 &= 0xFFFFFFFFFFFFFF00)};
 *     FUN_140457ad0(self+0x28, &tmpl, 2) (L777); _eh_vector_destructor_iterator_
 *     (&tmpl, 0x30, 2, FUN_1403ea740) (L778).
 *   - Release buffer param_2 (L779-789) + clear (L790-792); release param_3
 *     (L793-803) + clear (L804-806). Return self (L807).
 * ============================================================================ */
CFuchsiaKeymaster *CFuchsiaKeymaster_ctor(CFuchsiaKeymaster *self,
                                         MsvcStdString *arg2,
                                         MsvcStdString *arg3)
{
    self->vftable = const_cast<const void **>(&CFuchsiaKeymaster_vftable);   /* L738 */
    self->flag08 = 1;                            /* L737 — byte@+0x08 */
    self->vec60.begin = self->vec60.end = self->vec60.capEnd = nullptr;
    self->vec30.begin = self->vec30.end = self->vec30.capEnd = nullptr;
                                                 /* L739-744 */

    /* ---- push vector#1 (self+0x10): 1 Entry60 {key = copy(arg2)} ---- */
    Entry60 tmp60;                               /* local_88..uStack_30 */
    copyStringWords(&tmp60.key, arg2);           /* L745-748 */
    clearString(arg2);                           /* L749-751 */
    memset(&tmp60.variant, 0, sizeof tmp60.variant);   /* L752-759 */
    vector60AssignFromRange(&self->vec60, &tmp60, 1);  /* FUN_140457880, L760 */
    _eh_vector_destructor_iterator_(&tmp60, 0x60, 1,
        reinterpret_cast<void (*)(void *)>(destroyEntry60));   /* L761 */

    /* ---- push vector#2 (self+0x28): template 2 Entry30 ---- */
    Entry30 tmpl[2];                             /* reuse block local_88.. */
    memset(tmpl, 0, sizeof tmpl);               /* L772-775: elem1 text = "" */
    copyStringWords(&tmpl[0].text, arg3);       /* L762-765 */
    clearString(arg3);                          /* L766-768 */
    tmpl[0].code = 0;                           /* L769 — code = 0 */
    tmpl[0].flag = 1;                           /* L770 — CONCAT71(...,1) */
    tmpl[1].code = 2;                           /* L771 — CONCAT44, low = 2 */
    tmpl[1].text.capacity = 0xF;                /* L775 — local_38 = 0xf */
    tmpl[1].flag = 0;                           /* L776 — uStack_30 &= ...FF00 */
    vector30AssignFromRange(&self->vec30, tmpl, 2);  /* FUN_140457ad0, L777 */
    _eh_vector_destructor_iterator_(tmpl, 0x30, 2, FUN_1403ea740);  /* L778 */

    /* ---- release + clear param_2 (L779-792), param_3 (L793-806) ---- */
    releaseStringHeap(arg2);
    clearString(arg2);
    releaseStringHeap(arg3);
    clearString(arg3);
    return self;                                /* L807 */
}

/* ============================================================================
 * [VA: 0x140458460 | MOBILeditForensic.exe.c:719992 | FUN_140458460]
 * Reconstructed: qunlocking::variant60CopyConstruct (INFERRED — copy-ctor
 *   OwnedVariant60 theo tag low-2-bit)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: dst zero 7 word (L819-826); copy tag (L827-828); disc = tag & 3:
 *   - disc 1 (L831-836): dst.managerVtable = src.managerVtable;
 *     dst.payload = vtbl[1](src.payload) — kết quả clone ghi vào payload slot.
 *   - disc 2 (L838-842): dst.managerVtable = src.managerVtable; vtbl[1]()
 *     không arg, kết quả bỏ.
 *   - disc 0/3 (L845-854): POD copy w0..w6 (7 word).
 *   Return dst.
 * ============================================================================ */
OwnedVariant60 *variant60CopyConstruct(OwnedVariant60 *dst, const OwnedVariant60 *src)
{
    dst->w0 = 0; dst->w1 = 0; dst->w2 = 0; dst->w3 = 0;      /* L819-822 */
    dst->result = 0; dst->payload = 0; dst->managerVtable = 0; /* L823-826 */
    dst->tag = src->tag;                                     /* L827-828 */

    const uint disc = static_cast<uint>(src->tag) & 3;       /* L829 */
    if (disc != 0) {
        if (disc == 1) {
            dst->managerVtable = src->managerVtable;         /* L832-833 */
            dst->payload = reinterpret_cast<uint64_t>(
                reinterpret_cast<void *(*const *)(void *)>(
                    src->managerVtable)[1](                  /* vtbl[1](payload) */
                    reinterpret_cast<void *>(src->payload))); /* L834 */
            return dst;                                      /* L836 */
        }
        if (disc == 2) {
            dst->managerVtable = src->managerVtable;         /* L839-840 */
            reinterpret_cast<void *(*const *)()>(
                src->managerVtable)[1]();                    /* vtbl[1]() — L841 */
            return dst;                                      /* L842 */
        }
    }
    /* disc 0/3: POD copy w0..w6. */
    dst->w0 = src->w0;           dst->w1 = src->w1;          /* L845-847 */
    dst->w2 = src->w2;          dst->w3 = src->w3;           /* L848-850 */
    dst->result = src->result;  dst->payload = src->payload;  /* L851-853 */
    dst->managerVtable = src->managerVtable;                  /* L854 */
    return dst;
}

/* ============================================================================
 * [VA: 0x140458560 | MOBILeditForensic.exe.c:720041 | FUN_140458560]
 * Reconstructed: qunlocking::destroyRange60 (INFERRED — destroy [begin,end)
 *   các Entry60; KHÔNG free buffer — dealloc ở FUN_1404585e0 / FUN_140458ef0)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: param_1 = vector header {begin@0, end@8}; stride 0xc qword = 0x60
 *   byte; FUN_1404587e0(elem).
 * ============================================================================ */
void destroyRange60(VectorHeader *vec)
{
    Entry60 *it = reinterpret_cast<Entry60 *>(vec->begin);
    const Entry60 *end = reinterpret_cast<const Entry60 *>(vec->end);
    for (; it != end; it++)
        destroyEntry60(it);                     /* FUN_1404587e0 */
}

/* ============================================================================
 * [VA: 0x1404585a0 | MOBILeditForensic.exe.c:720056 | FUN_1404585a0]
 * Reconstructed: qunlocking::destroyRange30 (INFERRED — destroy [begin,end)
 *   các Entry30 qua ext dtor FUN_1403ea740; không free buffer)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: stride 0x30 byte (lVar2 += 0x30 trên longlong*... Ghidra: lVar2 là
 *   longlong*, bước 0x30 byte qua con trỏ byte — idiom /6+sign ở chỗ khác);
 *   FUN_1403ea740(elem).
 * ============================================================================ */
void destroyRange30(VectorHeader *vec)
{
    Entry30 *it = reinterpret_cast<Entry30 *>(vec->begin);
    const Entry30 *end = reinterpret_cast<const Entry30 *>(vec->end);
    for (; it != end; it++)
        FUN_1403ea740(it);                      /* ext: Entry30 element dtor */
}

/* ============================================================================
 * [VA: 0x1404585e0 | MOBILeditForensic.exe.c:720071 | FUN_1404585e0]
 * Reconstructed: qunlocking::vectorDeallocThunk (INFERRED — dealloc helper;
 *   semantics FUN_1403386c0 UNKNOWN)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: FUN_1403386c0(param_1, param_1, *(longlong **)(*param_1 + 8)) —
 *   arg3 = word tại (char*)begin + 8; rồi thunk_FUN_140e3676c(begin)
 *   (operator delete).
 * ============================================================================ */
void vectorDeallocThunk(longlong *vec)
{
    longlong *begin = reinterpret_cast<longlong *>(*vec);   /* *param_1 */
    FUN_1403386c0(reinterpret_cast<void *>(vec),
                  reinterpret_cast<void *>(vec),
                  reinterpret_cast<void *>(
                      *reinterpret_cast<longlong **>(
                          reinterpret_cast<char *>(begin) + 8)));
    thunk_FUN_140e3676c(reinterpret_cast<void *>(begin));
}

/* ============================================================================
 * [FID Helper | MOBILeditForensic.exe.c:720081 | thunk_FUN_140458ef0]
 * Reconstructed: thunk_FUN_140458ef0 — duplicate rendering của FUN_140458ef0
 *   (clearVector60, marker 32 bên dưới). KHÔNG tính trong 256 marker VA
 *   (sigmap = 256 VA + 1 REA); giữ nguyên vị trí nguồn L895-924.
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: giống FUN_140458ef0 — destroy [begin,end) stride 0x60 qua
 *   FUN_1404587e0 + free idiom capBytes = ((capEnd-begin)/0x60)*0x60
 *   (raw = *(begin-8) khi > 0xFFF, gap ≤ 0x1F) + reset header về 0.
 * ============================================================================ */
void thunk_FUN_140458ef0(longlong *vec)
{
    longlong *it = reinterpret_cast<longlong *>(*vec);   /* plVar3 */
    if (it != nullptr) {
        longlong *end = reinterpret_cast<longlong *>(vec[1]);
        for (; it != end; it = it + 0xc)                 /* stride 0x60 byte */
            destroyEntry60(reinterpret_cast<Entry60 *>(it));
        char *b = reinterpret_cast<char *>(*vec);       /* pvVar2 = *param_1 */
        freeVectorBlock(b,
            (static_cast<uint64_t>(reinterpret_cast<char *>(vec[2]) - b)
             / 0x60) * 0x60);
        vec[0] = 0; vec[1] = 0; vec[2] = 0;             /* reset header */
    }
}

/* ============================================================================
 * [VA: 0x140458620 | MOBILeditForensic.exe.c:720113 | FUN_140458620]
 * Reconstructed: qunlocking::clearVector18 (INFERRED — vector<Entry18> clear:
 *   destroy từng phần tử rồi free buffer + reset header)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: param_1 = vector header. Nếu begin != 0: destroy [begin,end) stride
 *   0x18 (~QByteArray(elem+8) rồi ~QByteArray(elem)); free idiom
 *   capBytes = ((capEnd-begin)/0x18)*0x18 (raw = *(begin-8) khi > 0xFFF,
 *   gap ≤ 0x1F); reset begin=end=capEnd = 0.
 * ============================================================================ */
void clearVector18(VectorHeader *vec)
{
    Entry18 *it = reinterpret_cast<Entry18 *>(vec->begin);
    if (it != nullptr) {
        const Entry18 *end = reinterpret_cast<const Entry18 *>(vec->end);
        for (; it != end; it++) {
            it->second.~QByteArray();  /* Ghidra: ~QByteArray(this+8) */
            it->first.~QByteArray();   /* Ghidra: ~QByteArray(this) */
        }
        freeVectorBlock(vec->begin,
            (static_cast<uint64_t>(vec->capEnd - vec->begin) / 0x18) * 0x18);
        vec->begin = vec->end = vec->capEnd = nullptr;
    }
}

/* ---- Entry108 — phần tử vector frame 0x108 byte (stride giống RPMB frame
 * idioms §7): QByteArray duy nhất tại +0x100 (FUN_140458700, L972). ---- */
struct Entry108 {
    char       pad[0x100];   /* +0x00..+0xFF */
    QByteArray trailing;     /* +0x100 */
};                           /* sizeof ≈ 0x108 */

/* ============================================================================
 * [VA: 0x140458700 | MOBILeditForensic.exe.c:720146 | FUN_140458700]
 * Reconstructed: qunlocking::clearVector108 (INFERRED — vector<Entry108>
 *   clear: destroy QByteArray tại elem+0x100 rồi free buffer + reset header)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: begin != 0 ⇒ destroy [begin,end) stride 0x108 (lVar3 += 0x108,
 *   QByteArray dtor tại this = elem+0x100); free idiom
 *   capBytes = ((capEnd-begin)/0x108)*0x108 (raw = *(begin-8) khi > 0xFFF,
 *   gap ≤ 0x1F); reset header.
 * ============================================================================ */
void clearVector108(VectorHeader *vec)
{
    Entry108 *it = reinterpret_cast<Entry108 *>(vec->begin);
    if (it != nullptr) {
        Entry108 *end = reinterpret_cast<Entry108 *>(vec->end);
        for (; it != end; it++)
            it->trailing.~QByteArray();  /* Ghidra: ~QByteArray(elem+0x100) */
        freeVectorBlock(vec->begin,
            (static_cast<uint64_t>(vec->capEnd - vec->begin) / 0x108) * 0x108);
        vec->begin = vec->end = vec->capEnd = nullptr;
    }
}

/* ============================================================================
 * [VA: 0x1404587e0 | MOBILeditForensic.exe.c:720184 | FUN_1404587e0]
 * Reconstructed: qunlocking::destroyEntry60 (Entry60 element destructor —
 *   vtbl[0] destroy theo tag, release key string, reset)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: tag = *(uint*)(elem+0x58) & 3:
 *   - tag 1 (L1004-1007): vtbl[0](payload @ elem+0x48);
 *   - tag 2 (L1009-1011): vtbl[0](base @ elem+0x20);
 *   - tag 0/3: không destroy.
 *   vtbl = *(elem+0x50) (L1005/L1010); call (*vtbl)(arg) L1013.
 *   elem.tag = 0 (L1015); key: cap > 0xF ⇒ free idiom (L1016-1026);
 *   key.size = 0, key.cap = 0xF, byte0 = 0 (L1027-1029).
 * ============================================================================ */
void destroyEntry60(Entry60 *entry)
{
    const uint disc = static_cast<uint>(entry->variant.tag) & 3;  /* elem+0x58 */
    if (disc == 1) {
        /* vtbl[0](payload) — puVar2 = elem[10], plVar3 = elem[9] (L1005-1006) */
        reinterpret_cast<void (*const *)(void *)>(entry->variant.managerVtable)[0](
            reinterpret_cast<void *>(entry->variant.payload));
    } else if (disc == 2) {
        /* vtbl[0](base) — plVar3 = param_1 + 4 = elem+0x20 (L1010-1011) */
        reinterpret_cast<void (*const *)(void *)>(entry->variant.managerVtable)[0](
            &entry->variant);
    }
    entry->variant.tag = 0;                     /* param_1[0xb] = 0, L1015 */
    releaseStringHeap(&entry->key);             /* cap > 0xF ⇒ free idiom */
    clearString(&entry->key);                   /* size=0, cap=0xF, byte0=0 */
}

/* ============================================================================
 * [VA: 0x140458880 | MOBILeditForensic.exe.c:720223 | FUN_140458880]
 * Reconstructed: qunlocking::destroyQBytePair (INFERRED — destroy cặp
 *   QByteArray {+0x00, +0x08}; cùng idiom destroyHmacKeyBlockPair bên
 *   PhysicalCracker.cpp:363)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: ~QByteArray(param_1 + 8) rồi ~QByteArray(param_1) — thứ tự second
 *   rồi first; WARNING: Could not recover jumptable at 0x00014045889b.
 * ============================================================================ */
void destroyQBytePair(void *pair)
{
    QByteArray *second = reinterpret_cast<QByteArray *>(
        reinterpret_cast<char *>(pair) + 8);    /* param_1 + 8 */
    QByteArray *first = reinterpret_cast<QByteArray *>(pair);

    second->~QByteArray();                      /* L1037 */
    // WARNING: Could not recover jumptable at 0x00014045889b. Too many branches
    // WARNING: Treating indirect jump as call
    first->~QByteArray();                       /* L1040 */
}

/* ============================================================================
 * [VA: 0x1404588b0 | MOBILeditForensic.exe.c:720235 | FUN_1404588b0]
 * Reconstructed: qunlocking::mapFindOrInsert (INFERRED — std::map FindOrInsert:
 *   lower-bound descent → emplace hint → allocate node + RB-insert)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: param_1 = MsvcStdMapHeader {head_node, size}, param_2 = key.
 *   - FUN_140458020(map, &out, key) (L1057) — out {node, found, hint} tại
 *     local_28/uStack_20/local_18.
 *   - out.hint không nil (node+0x19 == 0, L1058) ⇒ FUN_140439ee0(map, key,
 *     hint+0x20 = &hint->key) (L1059); trả 0 ⇒ return &hint->value
 *     (LAB_14045898b: local_18 + 8, L1085). INFERRED: ext helper so sánh/
 *     emplace theo hint.
 *   - max_size guard: map.size == 0x2aaaaaaaaaaaaaa ⇒ FUN_14010ca90 noreturn
 *     (L1062-1064).
 *   - Node mới = operator new(0x60) (L1069); key copy qua FUN_140293c50
 *     (node+0x20, L1071); value = empty SSO (words 0, size 0, cap 0xF,
 *     byte0 = 0 — L1072-1076); links = head sentinel (L1077-1079);
 *     color = 0, isNil = 0 (L1080: *(undefined2*)(node+3) = 0).
 *   - insertHint = {out.node, out.found} (L1081-1082; local_38/plStack_30 ban
 *     đầu = {param_1, 0} tại L1067-1068 là dead store); FUN_140458c90(map,
 *     &insertHint, node) (L1083) → return &res->value (L1085).
 * ============================================================================ */
MsvcStdString *mapFindOrInsert(MsvcStdMapHeader *map, MsvcStdString *key)
{
    TreeLookupResult out;                        /* local_28/uStack_20/local_18 */
    treeLowerBoundFind(map, &out, key);         /* FUN_140458020, L1057 */

    EntryNode *hint = out.hint;                 /* local_18 */
    if (hint->isNil == '\0') {                  /* node+0x19, L1058 */
        if ((char)FUN_140439ee0(map, key, &hint->key) == '\0')
            return &hint->value;                /* LAB_14045898b: local_18 + 8 */
    }
    if (map->size == 0x2aaaaaaaaaaaaaaULL)      /* max_size guard, L1062 */
        FUN_14010ca90();                        /* noreturn */

    EntryNode *head = reinterpret_cast<EntryNode *>(map->head_node);  /* lVar1 */
    EntryNode *node = reinterpret_cast<EntryNode *>(FUN_140e361a4(0x60)); /* L1069 */
    FUN_140293c50(&node->key, key);             /* node+4 = key copy, L1071 */
    uint64_t *vw = reinterpret_cast<uint64_t *>(&node->value);
    vw[0] = 0; vw[1] = 0; vw[2] = 0; vw[3] = 0xF;    /* L1072-1075: value empty */
    reinterpret_cast<char *>(&node->value)[0] = 0;    /* L1076 */
    node->left = node->right = node->parent = head;  /* L1077-1079 */
    node->color = 0; node->isNil = 0;           /* L1080 */

    InsertHint insertHint;
    insertHint.node = out.node;                 /* local_38 = local_28, L1081 */
    insertHint.found = out.found;               /* plStack_30 = uStack_20, L1082 */
    EntryNode *res = treeInsertFixup(map, &insertHint, node);  /* L1083 */
    return &res->value;                         /* local_18 + 8, L1085 */
}

/* ============================================================================
 * [VA: 0x1404589b0 | MOBILeditForensic.exe.c:720280 | FUN_1404589b0]
 * Reconstructed: qunlocking::scalarDeletingDtorThunk1 (INFERRED — vtable-slot
 *   thunk: if (flag & 1) operator delete(ptr); return ptr)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: if ((param_2 & 1) != 0) thunk_FUN_140e3676c(param_1); return param_1.
 *   FUN_1404589e0 / FUN_140458a10 (markers 25/26) = body giống hệt (3 thunk
 *   cho 3 class khác nhau — callerscan ngoài tập carved).
 * ============================================================================ */
void *scalarDeletingDtorThunk1(void *ptr, uint64_t flag)
{
    if ((flag & 1) != 0)
        thunk_FUN_140e3676c(ptr);
    return ptr;
}

/* ============================================================================
 * [VA: 0x1404589e0 | MOBILeditForensic.exe.c:720291 | FUN_1404589e0]
 * Reconstructed: qunlocking::scalarDeletingDtorThunk2 (INFERRED — giống
 *   scalarDeletingDtorThunk1)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: body giống FUN_1404589b0 (L1098-1106).
 * ============================================================================ */
void *scalarDeletingDtorThunk2(void *ptr, uint64_t flag)
{
    if ((flag & 1) != 0)
        thunk_FUN_140e3676c(ptr);
    return ptr;
}

/* ============================================================================
 * [VA: 0x140458a10 | MOBILeditForensic.exe.c:720302 | FUN_140458a10]
 * Reconstructed: qunlocking::scalarDeletingDtorThunk3 (INFERRED — giống
 *   scalarDeletingDtorThunk1)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: body giống FUN_1404589b0 (L1108-1116).
 * ============================================================================ */
void *scalarDeletingDtorThunk3(void *ptr, uint64_t flag)
{
    if ((flag & 1) != 0)
        thunk_FUN_140e3676c(ptr);
    return ptr;
}

/* ============================================================================
 * [VA: 0x140458a40 | MOBILeditForensic.exe.c:720313 | FUN_140458a40]
 * Reconstructed: qunlocking::CFuchsiaKeymaster::~CFuchsiaKeymaster
 *   (INFERRED — scalar deleting dtor; thứ tự clear ngược construction:
 *   vec30 (self+0x28) trước, vec60 (self+0x10) sau)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: FUN_140458fb0(self+0x28) (L1122); FUN_140458ef0(self+0x10) (L1123);
 *   if (param_2 & 1) thunk_FUN_140e3676c(self) (L1124-1126); return self.
 * ============================================================================ */
void *CFuchsiaKeymaster_dtor(void *self, uint deleting)
{
    clearVector30(reinterpret_cast<VectorHeader *>(
        reinterpret_cast<char *>(self) + 0x28));    /* FUN_140458fb0, L1122 */
    clearVector60(reinterpret_cast<VectorHeader *>(
        reinterpret_cast<char *>(self) + 0x10));    /* FUN_140458ef0, L1123 */
    if ((deleting & 1) != 0)
        thunk_FUN_140e3676c(self);                   /* L1124-1126 */
    return self;
}

/* ============================================================================
 * [VA: 0x140458a90 | MOBILeditForensic.exe.c:720326 | FUN_140458a90]
 * Reconstructed: qunlocking::variant60MoveAssign (INFERRED — move-assign
 *   OwnedVariant60: destroy dst theo tag, copy tag, steal/POD/moveClone,
 *   destroy src)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: dst = param_1, src = param_2 (undefined8*, word i = +0x08*i).
 *   - Destroy dst theo dst.tag&3 (L1141-1151): 1 → vtbl[0](dst.payload
 *     @+0x28); 2 → vtbl[0](dst base); rồi dst.tag = 0 (L1152).
 *   - dst.tag = src.tag (L1153-1154); switch src.tag&3 (L1155-1179):
 *     0/3 → POD copy w0..w6 (L1158-1167, goto LAB_140458b16 từ L1175);
 *     1 → steal: dst.managerVtable/payload = src's, src.tag = 0 (L1169-1172);
 *     2 → dst.managerVtable = src's; vtbl[2](dst, src) — slot +0x10 (L1176-1178).
 *   - Destroy src theo src.tag&3 (L1180-1187): 1 → vtbl[0](src.payload);
 *     2 → vtbl[0](src base); src.tag = 0 (L1188-1189).
 * ============================================================================ */
void variant60MoveAssign(OwnedVariant60 *dst, OwnedVariant60 *src)
{
    const uint d = static_cast<uint>(dst->tag) & 3;   /* L1141/L1147 */
    if (d == 1) {
        reinterpret_cast<void (*const *)(void *)>(dst->managerVtable)[0](
            reinterpret_cast<void *>(dst->payload));   /* vtbl[0](payload), L1145 */
    } else if (d == 2) {
        reinterpret_cast<void (*const *)(void *)>(dst->managerVtable)[0](dst);  /* L1149-1150 */
    }
    dst->tag = 0;                                     /* L1152 */
    dst->tag = src->tag;                            /* L1153-1154 */

    const uint s = static_cast<uint>(src->tag) & 3;  /* L1155 */
    if (s == 0 || s == 3) {                         /* POD copy, L1156-1167 */
        dst->w0 = src->w0;             dst->w1 = src->w1;
        dst->w2 = src->w2;             dst->w3 = src->w3;
        dst->result = src->result;     dst->payload = src->payload;
        dst->managerVtable = src->managerVtable;
    } else if (s == 1) {                            /* steal, L1169-1172 */
        dst->managerVtable = src->managerVtable;
        dst->payload = src->payload;
        src->tag = 0;
    } else {                                        /* s == 2: moveClone, L1175-1178 */
        dst->managerVtable = src->managerVtable;
        reinterpret_cast<void *(*const *)(OwnedVariant60 *, OwnedVariant60 *)>(
            src->managerVtable)[2](dst, src);        /* vtbl[2](dst, src), L1178 */
    }

    const uint s2 = static_cast<uint>(src->tag) & 3; /* L1180/L1185 */
    if (s2 == 1) {
        reinterpret_cast<void (*const *)(void *)>(src->managerVtable)[0](
            reinterpret_cast<void *>(src->payload));  /* L1181-1187 */
    } else if (s2 == 2) {
        reinterpret_cast<void (*const *)(void *)>(src->managerVtable)[0](src);
    }
    src->tag = 0;                                    /* L1188-1189 */
}

/* ============================================================================
 * [VA: 0x140458b70 | MOBILeditForensic.exe.c:720390 | FUN_140458b70]
 * Reconstructed: qunlocking::allocEntry60Buffer (INFERRED — cấp phát buffer
 *   vector<Entry60>: count < 0x2aaaaaaaaaaaaab (= 2^64/0x60); bytes =
 *   count*0x60; idiom aligned-new MSVC)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: bytes = param_2 * 0x60 (L1202). bytes == 0 → null (L1203-1204);
 *   bytes < 0x1000 → operator new thẳng (L1206-1207); ngược lại: overflow
 *   check bytes+0x27 (L1210 → FUN_1400eab20 noreturn), new(bytes+0x27)
 *   (L1211), null → _invalid_parameter_noinfo_noreturn (L1212-1215),
 *   align (raw+0x27) & ~0x1F (L1216), raw lưu tại buf-8 (L1217).
 *   Header: begin = end = buf, capEnd = buf + bytes (L1219-1221).
 *   Guard fail (count ≥ 0x2aaaaaaaaaaaaab) → FUN_1400eab20 noreturn (L1224-1226).
 * ============================================================================ */
void allocEntry60Buffer(VectorHeader *vec, uint64_t count)
{
    if (count < 0x2aaaaaaaaaaaaabULL) {              /* L1201 */
        const uint64_t bytes = count * 0x60;          /* L1202 */
        char *buf;
        if (bytes == 0) {
            buf = nullptr;                            /* L1204 */
        } else if (bytes < 0x1000) {
            buf = static_cast<char *>(FUN_140e361a4(bytes));  /* L1207 */
        } else {
            if (bytes + 0x27 <= bytes)               /* overflow, L1210 */
                FUN_1400eab20();                       /* noreturn */
            longlong *raw = static_cast<longlong *>(
                FUN_140e361a4(bytes + 0x27));          /* L1211 */
            if (raw == nullptr)
                _invalid_parameter_noinfo_noreturn(); /* L1212-1215 */
            buf = reinterpret_cast<char *>(
                (reinterpret_cast<uintptr_t>(raw) + 0x27) &
                ~static_cast<uintptr_t>(0x1F));        /* align 32, L1216 */
            *reinterpret_cast<longlong *>(buf - 8) =
                reinterpret_cast<longlong>(raw);       /* L1217 */
        }
        vec->begin = buf;                             /* L1219 */
        vec->end = buf;                               /* L1220 */
        vec->capEnd = buf + bytes;                     /* L1221 */
        return;
    }
    FUN_1400eab20();                                 /* noreturn, L1224-1226 */
}

/* ============================================================================
 * [VA: 0x140458c00 | MOBILeditForensic.exe.c:720427 | FUN_140458c00]
 * Reconstructed: qunlocking::allocEntry30Buffer (INFERRED — giống
 *   allocEntry60Buffer nhưng stride 0x30, guard 0x555555555555556
 *   (= 2^64/0x30 làm tròn lên))
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: body giống FUN_140458b70 — bytes = param_2 * 0x30 (L1238),
 *   guard param_2 < 0x555555555555556 (L1237), overflow → LAB_140458c82 →
 *   FUN_1400eab20 (L1246/L1260-1262).
 * ============================================================================ */
void allocEntry30Buffer(VectorHeader *vec, uint64_t count)
{
    if (count < 0x555555555555556ULL) {              /* L1237 */
        const uint64_t bytes = count * 0x30;          /* L1238 */
        char *buf;
        if (bytes == 0) {
            buf = nullptr;                            /* L1240 */
        } else if (bytes < 0x1000) {
            buf = static_cast<char *>(FUN_140e361a4(bytes));  /* L1243 */
        } else {
            if (bytes + 0x27 <= bytes)               /* overflow, L1246 */
                FUN_1400eab20();                       /* noreturn */
            longlong *raw = static_cast<longlong *>(
                FUN_140e361a4(bytes + 0x27));          /* L1247 */
            if (raw == nullptr)
                _invalid_parameter_noinfo_noreturn(); /* L1248-1251 */
            buf = reinterpret_cast<char *>(
                (reinterpret_cast<uintptr_t>(raw) + 0x27) &
                ~static_cast<uintptr_t>(0x1F));        /* align 32, L1252 */
            *reinterpret_cast<longlong *>(buf - 8) =
                reinterpret_cast<longlong>(raw);       /* L1253 */
        }
        vec->begin = buf;                             /* L1255 */
        vec->end = buf;                               /* L1256 */
        vec->capEnd = buf + bytes;                     /* L1257 */
        return;
    }
    FUN_1400eab20();                                 /* noreturn, L1260-1262 */
}

/* ============================================================================
 * [VA: 0x140458c90 | MOBILeditForensic.exe.c:720464 | FUN_140458c90]
 * Reconstructed: qunlocking::treeInsertFixup (INFERRED — MSVC _Tree RB
 *   insert + rebalance: size++, nối node vào cây quanh hint, sau đó
 *   do-while rebalance màu)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: param_1 = map {head_node@0, size@8}, param_2 = InsertHint
 *   {node@0, found@8}, param_3 = node mới.
 *   - map.size++ (L1278); head = *param_1 (L1279); hintNode = *param_2
 *     (L1280); node->parent(+0x08) = hintNode (L1281).
 *   - Cây rỗng (hintNode == head, L1282): head.left/parent/right = node
 *     (L1283-1285); node.color = 1 — root đen (L1286); return.
 *   - found == 0 (L1289): hintNode->right = node (L1290); nếu hintNode ==
 *     head->right (rightmost, L1291) → head->right = node (L1292).
 *     found != 0 (L1295): hintNode->left = node (L1296); nếu hintNode ==
 *     head->left (leftmost, L1297) → head->left = node (L1298).
 *   - RB rebalance do-while (L1301-1425): cVar1 = parent->color; vòng lặp
 *     while parent đỏ. Guard L1310 `plVar7 == lVar3` (parent == grandparent)
 *     tách 2 hình thái — giữ nguyên semantics Ghidra (INFERRED: do编译器
 *     specialize nhánh theo hình thái cây; không suy ra được alias đẹp hơn).
 *       + Guard true: uncle = gp->right (L1311); uncle đỏ → recolor
 *         parent/uncle đen, gp đỏ, x = gp (L1312-1316); uncle đen → rotate
 *         left tại parent nếu x == parent->right (L1318-1341), recolor
 *         (L1342-1343), rotate right tại gp nâng gp->left (L1344-1367).
 *       + Guard false: gp đen → rotate right tại parent nếu x == parent->left
 *         (L1371-1394), recolor (L1395-1396), rotate left tại gp nâng
 *         gp->right (L1397-1417); gp đỏ → parent đen, gp đỏ, x = gp
 *         (L1419-1422 — L1420 set 1 rồi L1421 set 0, net đỏ).
 *   - Exit: parent đen → root.color = 1, return node (L1304-1306).
 * ============================================================================ */
EntryNode *treeInsertFixup(MsvcStdMapHeader *map, InsertHint *hint, EntryNode *node)
{
    EntryNode *head = reinterpret_cast<EntryNode *>(map->head_node);  /* plVar2, L1279 */
    map->size++;                                      /* L1278 */
    EntryNode *hintNode = hint->node;                 /* plVar6 = *param_2, L1280 */
    node->parent = hintNode;                        /* param_3[1] = plVar6, L1281 */

    if (hintNode == head) {                          /* cây rỗng, L1282 */
        head->left = node;                           /* L1283 */
        head->parent = node;                          /* L1284 — head+8 = root */
        head->right = node;                           /* L1285 */
        node->color = 1;                            /* root đen, L1286 */
        return node;
    }
    if (hint->found == 0) {                         /* chèn phải hint, L1289 */
        hintNode->right = node;                     /* L1290 */
        if (hintNode == head->right)                /* rightmost, L1291 */
            head->right = node;                       /* L1292 */
    } else {                                       /* chèn trái hint, L1295 */
        hintNode->left = node;                      /* L1296 */
        if (hintNode == head->left)                /* leftmost, L1297 */
            head->left = node;                       /* L1298 */
    }

    char parentColor = static_cast<char>(node->parent->color);  /* L1301 */
    EntryNode *x = node;                             /* plVar6 = param_3, L1302 */
    for (;;) {
        if (parentColor != '\0') {                  /* parent đen, L1304 */
            head->parent->color = 1;                /* root đen, L1305 */
            return node;
        }
        EntryNode *parent = x->parent;               /* plVar7, L1308 */
        EntryNode *grandparent = parent->parent;     /* lVar3, L1309 */
        if (parent == grandparent) {                 /* L1310 — INFERRED guard */
            EntryNode *uncle = grandparent->right;   /* L1311 */
            if (uncle->color == '\0') {             /* uncle đỏ, L1312 */
                parent->color = 1;                    /* L1313 */
                uncle->color = 1;                      /* L1314 */
                grandparent->color = 0;                /* L1315 */
                x = grandparent;                        /* L1316 */
            } else {                               /* uncle đen → rotate, L1318 */
                EntryNode *sib = parent->right;      /* plVar8 = parent[2], L1319 */
                if (x == sib) {                      /* x == parent->right, L1320 */
                    parent->right = x->left;         /* L1321 */
                    if (x->left->isNil == '\0')      /* L1322 */
                        x->left->parent = parent;    /* L1323 */
                    x->parent = grandparent;         /* L1325 */
                    if (parent == head->parent) {   /* parent == root, L1326 */
                        head->parent = x;             /* L1327 */
                    } else {
                        EntryNode *gp = parent->parent;   /* plVar6 = gp, L1330 */
                        if (parent == gp->left)      /* L1331 */
                            gp->left = x;             /* L1332 */
                        else
                            gp->right = x;            /* L1335 */
                    }
                    x->left = parent;                 /* L1338 */
                    parent->parent = x;                /* L1339 */
                    x = parent;                         /* plVar6 = plVar7, L1340 */
                }
                x->parent->color = 1;               /* L1342 */
                EntryNode *gg = x->parent->parent;   /* L1343-1344 */
                gg->color = 0;                         /* L1343 */
                EntryNode *neph = gg->left;           /* plVar8 = *plVar7, L1345 */
                gg->left = neph->right;               /* L1346 */
                if (neph->right->isNil == '\0')      /* L1347 */
                    neph->right->parent = gg;         /* L1348 */
                neph->parent = gg->parent;            /* L1350 */
                if (gg == head->parent) {            /* gg == root, L1351 */
                    head->parent = neph;               /* L1352 */
                    neph->right = gg;                  /* L1353 */
                } else {
                    EntryNode *ggp = gg->parent;     /* plVar4, L1356 */
                    if (gg == ggp->right) {          /* L1357 */
                        ggp->right = neph;            /* L1358 */
                        neph->right = gg;             /* L1359 */
                    } else {
                        ggp->left = neph;             /* L1362 */
                        neph->right = gg;             /* L1363 */
                    }
                }
                gg->parent = neph;                   /* LAB_140458ecd, L1367 */
            }
        } else {                                   /* guard false, L1370 */
            if (grandparent->color != '\0') {       /* gp đen, L1371 */
                EntryNode *sib = parent->left;      /* plVar8 = *plVar7, L1372 */
                if (x == sib) {                      /* x == parent->left, L1373 */
                    parent->left = x->right;        /* L1374 */
                    if (x->right->isNil == '\0')     /* L1375 */
                        x->right->parent = parent;   /* L1376 */
                    x->parent = grandparent;         /* L1378 */
                    if (parent == head->parent) {   /* L1379 */
                        head->parent = x;            /* L1380 */
                    } else {
                        EntryNode *gp = parent->parent;   /* puVar5, L1383 */
                        if (parent == gp->right)     /* L1384 */
                            gp->right = x;           /* L1385 */
                        else
                            gp->left = x;            /* L1388 */
                    }
                    x->right = parent;               /* L1391 */
                    parent->parent = x;              /* L1392 */
                    x = parent;                       /* L1393 */
                }
                x->parent->color = 1;               /* L1395 */
                EntryNode *gg = x->parent->parent;   /* L1396-1397 */
                gg->color = 0;                         /* L1396 */
                EntryNode *neph = gg->right;         /* plVar8 = plVar7[2], L1398 */
                gg->right = neph->left;              /* L1399 */
                if (neph->left->isNil == '\0')      /* L1400 */
                    neph->left->parent = gg;          /* L1401 */
                neph->parent = gg->parent;            /* L1403 */
                if (gg == head->parent) {            /* L1404 */
                    head->parent = neph;             /* L1405 */
                } else {
                    EntryNode *ggp = gg->parent;     /* puVar5, L1408 */
                    if (gg == ggp->left)             /* L1409 */
                        ggp->left = neph;            /* L1410 */
                    else
                        ggp->right = neph;           /* L1413 */
                }
                neph->left = gg;                      /* L1416 */
                gg->parent = neph;                   /* LAB_140458ecd, L1367 */
            } else {                               /* gp đỏ, L1419 */
                parent->color = 1;                   /* L1419 */
                grandparent->color = 1;              /* L1420 */
                grandparent->color = 0;              /* L1421 — net đỏ */
                x = grandparent;                     /* L1422 */
            }
        }
        parentColor = static_cast<char>(x->parent->color);   /* L1424 */
    }
}

/* ============================================================================
 * [VA: 0x140458ef0 | MOBILeditForensic.exe.c:720628 | FUN_140458ef0]
 * Reconstructed: qunlocking::clearVector60 (INFERRED — vector<Entry60> clear:
 *   destroy từng phần tử stride 0x60 rồi free buffer + reset header)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: begin = *param_1; nếu != 0: destroy [begin,end) stride 0x60 qua
 *   FUN_1404587e0 = destroyEntry60 (L1440-1442); free idiom capBytes =
 *   ((capEnd-begin)/0x60)*0x60 (L1445-1451 — freeVectorBlock); reset
 *   begin=end=capEnd = 0 (L1452-1454). Lưu ý: [FID Helper] thunk_FUN_140458ef0
 *   (L895) = duplicate rendering của thân hàm này.
 * ============================================================================ */
void clearVector60(VectorHeader *vec)
{
    Entry60 *it = reinterpret_cast<Entry60 *>(vec->begin);
    if (it != nullptr) {
        Entry60 *end = reinterpret_cast<Entry60 *>(vec->end);
        for (; it != end; it++)
            destroyEntry60(it);                      /* stride 0x60, L1440-1442 */
        freeVectorBlock(vec->begin,
            (static_cast<uint64_t>(vec->capEnd - vec->begin) / 0x60) * 0x60);
        vec->begin = vec->end = vec->capEnd = nullptr;  /* L1452-1454 */
    }
}

/* ============================================================================
 * [VA: 0x140458fb0 | MOBILeditForensic.exe.c:720660 | FUN_140458fb0]
 * Reconstructed: qunlocking::clearVector30 (INFERRED — vector<Entry30> clear:
 *   destroy từng phần tử stride 0x30 qua ext dtor FUN_1403ea740 rồi free
 *   buffer + reset header)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: giống clearVector60 — stride 0x30 (lVar3 += 0x30, L1471),
 *   dtor FUN_1403ea740 (L1472); free idiom ((capEnd-begin)/0x30)*0x30
 *   (L1476-1482); reset header (L1483-1485).
 * ============================================================================ */
void clearVector30(VectorHeader *vec)
{
    Entry30 *it = reinterpret_cast<Entry30 *>(vec->begin);
    if (it != nullptr) {
        Entry30 *end = reinterpret_cast<Entry30 *>(vec->end);
        for (; it != end; it++)
            FUN_1403ea740(it);                      /* stride 0x30, L1471-1472 */
        freeVectorBlock(vec->begin,
            (static_cast<uint64_t>(vec->capEnd - vec->begin) / 0x30) * 0x30);
        vec->begin = vec->end = vec->capEnd = nullptr;  /* L1483-1485 */
    }
}

/* ============================================================================
 * [VA: 0x140459070 | MOBILeditForensic.exe.c:720692 | FUN_140459070]
 * Reconstructed: qunlocking::throwVectorTooLong60 (INFERRED — thunk
 *   std::_Xlength_error("vector too long") cho vector<Entry60>)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: noreturn — std::_Xlength_error("vector too long") (L1494-1495).
 *   Caller: vector60AssignFromRange max_size guard (L210).
 * ============================================================================ */
void throwVectorTooLong60(void)
{
    std::_Xlength_error("vector too long");          /* noreturn */
}

/* ============================================================================
 * [VA: 0x140459090 | MOBILeditForensic.exe.c:720701 | FUN_140459090]
 * Reconstructed: qunlocking::throwVectorTooLong18 (INFERRED — thunk
 *   std::_Xlength_error("vector too long") cho vector<Entry18>)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: body giống FUN_140459070 (L1502-1503). Caller: vector18InsertAt
 *   max_size guard (L411).
 * ============================================================================ */
void throwVectorTooLong18(void)
{
    std::_Xlength_error("vector too long");          /* noreturn */
}

/* ============================================================================
 * [VA: 0x1404590b0 | MOBILeditForensic.exe.c:720710 | FUN_1404590b0]
 * Reconstructed: qunlocking::throwVectorTooLong30 (INFERRED — thunk
 *   std::_Xlength_error("vector too long") cho vector<Entry30>)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: body giống FUN_140459070 (L1510-1511). Caller: vector30AssignFromRange
 *   max_size guard (L296).
 * ============================================================================ */
void throwVectorTooLong30(void)
{
    std::_Xlength_error("vector too long");          /* noreturn */
}

/* ============================================================================
 * [FID Helper | MOBILeditForensic.exe.c:720760 | deallocate]
 * Reconstructed: deallocate — library function, multiple matches cùng base name:
 *   std::allocator<GSI1::readHash(...)::__ptr64'::`2'::FileSymbolInfo>::deallocate
 *   std::allocator<GSISymbolEntry>::deallocate
 * KHÔNG tính trong 256 marker VA (sigmap = 256 VA + 1 REA); giữ vị trí nguồn
 *   L1553-1578. Element size = 0x18 (GSISymbolEntry/FileSymbolInfo).
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: capBytes = param_3 * 0x18; nếu > 0xFFF ⇒ raw = *(param_2 - 8),
 *   sanity gap ≤ 0x1F → _invalid_parameter_noinfo_noreturn; delete(pvVar1)
 *   (Ghidra: thunk_FUN_140e3676c — cùng idiom freeVectorBlock).
 * ============================================================================ */
void deallocate(void *param_1 /* this — unused */, char *param_2, longlong param_3)
{
    void *pvVar1 = param_2;
    if (0xFFF < static_cast<uint64_t>(param_3) * 0x18) {
        pvVar1 = *reinterpret_cast<void **>(param_2 - 8);
        const uint64_t gap = reinterpret_cast<uintptr_t>(param_2) - 8 -
                            reinterpret_cast<uintptr_t>(pvVar1);
        if (0x1F < gap)
            _invalid_parameter_noinfo_noreturn();
    }
    FUN_140e3676c(pvVar1);
}

/* ============================================================================
 * [VA: 0x1404590d0 | MOBILeditForensic.exe.c:720719 | FUN_1404590d0]
 * Reconstructed: qunlocking::allocEntry60BufferRaw (INFERRED — cấp phát buffer
 *   thô vector<Entry60>, trả con trỏ buf thay vì ghi header; cùng idiom
 *   allocEntry60Buffer nhưng không có VectorHeader)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: param_1 không dùng (this/UNKNOWN); param_2 = count.
 *   Guard param_2 < 0x2aaaaaaaaaaaaab (L1522); bytes = param_2 * 0x60 (L1523);
 *   bytes == 0 → null (L1524-1526); < 0x1000 → operator new thẳng (L1527-1530);
 *   ngược lại overflow check bytes < bytes+0x27 (L1531), new(bytes+0x27),
 *   null → _invalid_parameter_noinfo_noreturn (L1533-1539), align
 *   (raw+0x27) & ~0x1F (L1534), raw tại buf-8 (L1535), trả buf (L1536).
 *   Guard fail → FUN_1400eab20 noreturn (L1542-1543).
 *   Callers: L3270/L3479 — FUN_1404590d0(param_2, 1): cấp phát 1 Entry60.
 * ============================================================================ */
ulonglong allocEntry60BufferRaw(uint64_t count)
{
    if (count < 0x2aaaaaaaaaaaaabULL) {              /* L1522 */
        const uint64_t bytes = count * 0x60;          /* L1523 */
        if (bytes == 0)
            return 0;                                 /* L1524-1526 */
        if (bytes < 0x1000)
            return static_cast<ulonglong>(
                reinterpret_cast<uintptr_t>(FUN_140e361a4(bytes)));  /* L1527-1530 */
        if (bytes < bytes + 0x27) {                   /* overflow check, L1531 */
            longlong *raw = static_cast<longlong *>(
                FUN_140e361a4(bytes + 0x27));          /* L1532 */
            if (raw != nullptr) {
                ulonglong buf = static_cast<ulonglong>(
                    (reinterpret_cast<uintptr_t>(raw) + 0x27) &
                    ~static_cast<uintptr_t>(0x1F));    /* align 32, L1534 */
                *reinterpret_cast<longlong *>(
                    reinterpret_cast<char *>(buf) - 8) =
                    reinterpret_cast<longlong>(raw);   /* L1535 */
                return buf;                           /* L1536 */
            }
            _invalid_parameter_noinfo_noreturn();      /* L1538-1539 */
        }
    }
    FUN_1400eab20();                                 /* noreturn, L1542-1543 */
    return 0;
}

/* ============================================================================
 * [VA: 0x140459140 | MOBILeditForensic.exe.c:720752 | FUN_140459140]
 * Reconstructed: qunlocking::noopVoidThunk (INFERRED — hàm rỗng; không có
 *   caller trong tập carved ⇒ vtable slot / EH stub)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: body rỗng — `return;` (L1549-1550).
 * ============================================================================ */
void noopVoidThunk(void)
{
    /* Ghidra verbatim: void FUN_140459140(void) { return; } */
}

/* ============================================================================
 * [VA: 0x1404591a0 | MOBILeditForensic.exe.c:720788 | FUN_1404591a0]
 * Reconstructed: qunlocking::vector60AssignFromVector (INFERRED — assign vector
 *   Entry60 từ vector nguồn: đếm phần tử, guard max_size, cấp phát buffer,
 *   deep-copy từng phần tử key + variant)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: param_1 = src VectorHeader (+0x10 begin, +0x18 end), param_2 = dst
 *   VectorHeader. Zero dst header (L1589-1591); count = (end-begin)/0x60
 *   (L1592); count == 0 → return (L1593); count > 0x2aaaaaaaaaaaaaa →
 *   throwVectorTooLong60 = FUN_140459070 (L1594-1597); allocEntry60Buffer =
 *   FUN_140458b70 (L1598); loop copy từng Entry60 (stride 0xc word = 0x60):
 *   FUN_140293c50(dst,src) = key MsvcString copy (L1602), FUN_140458460 =
 *   variant60CopyConstruct tại +0x20 (L1603); end dst = sau phần tử cuối (L1606).
 *   Thân loop ≡ copyRange60 (marker 8) — Ghidra inline.
 * ============================================================================ */
VectorHeader *vector60AssignFromVector(VectorHeader *src, VectorHeader *dst)
{
    dst->begin = nullptr;                            /* L1589 */
    dst->end = nullptr;                             /* L1590 */
    dst->capEnd = nullptr;                          /* L1591 */
    const uint64_t count =
        static_cast<uint64_t>(src->capEnd - src->begin) / 0x60;  /* L1592 */
    if (count != 0) {
        if (0x2aaaaaaaaaaaaaaULL < count)
            throwVectorTooLong60();                  /* L1594-1597, noreturn */
        allocEntry60Buffer(dst, count);               /* L1598 */
        Entry60 *to = reinterpret_cast<Entry60 *>(dst->begin);
        const Entry60 *from = reinterpret_cast<const Entry60 *>(src->begin);
        const Entry60 *srcEnd = reinterpret_cast<const Entry60 *>(src->end);
        for (; from != srcEnd; from++, to++) {
            FUN_140293c50(to, from);                  /* key copy, L1602 */
            variant60CopyConstruct(&to->variant, &from->variant);  /* L1603 */
        }
        dst->end = reinterpret_cast<char *>(to);      /* L1606 */
    }
    return dst;
}

/* ============================================================================
 * [VA: 0x140459280 | MOBILeditForensic.exe.c:720820 | FUN_140459280]
 * Reconstructed: qunlocking::deriveSskSaltFromHuk (INFERRED — derive SSK salt:
 *   huk.size phải = 0x10; blob = "BEEF"×4 qword + "ONLY_FOR_tee_fs_ssk";
 *   FUN_1405e0e10(out, huk, blob); size sai → qWarning "Bad huk size" +
 *   out = QByteArray())
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: param_1 không dùng (this/UNKNOWN); param_2 = out, param_3 = huk.
 *   - huk.size == 0x10 (L1625): 4 qword 0x4645454246454542 ("BEEFBEEF", L1626-
 *     1629) + strncpy(local_20, "ONLY_FOR_tee_fs_ssk", 0x14) (L1630);
 *     fromRawData((char*)local_res18, (int)&local_40) (L1631) — Ghidra arg
 *     noise: sret slot + địa chỉ blob; blob = 32B BEEF + 20B string = 0x34
 *     (INFERRED); FUN_1405e0e10(param_2, param_3, blob) (L1632);
 *     ~QByteArray(local_res18) (L1633).
 *   - else (L1635-1645): QMessageLogger ...:281 (0x119), QtMsgType 2 →
 *     qWarning "Bad huk size"; QByteArray::QByteArray(param_2) = out rỗng.
 * ============================================================================ */
QByteArray *deriveSskSaltFromHuk(QByteArray *out, QByteArray *huk)
{
    if (*(int *)(*reinterpret_cast<longlong *>(huk) + 4) == 0x10) {  /* L1625 */
        uint64_t local_40  = 0x4645454246454542ULL;   /* "BEEFBEEF", L1626 */
        uint64_t uStack_38 = 0x4645454246454542ULL;   /* L1627 */
        uint64_t local_30  = 0x4645454246454542ULL;   /* L1628 */
        uint64_t uStack_28 = 0x4645454246454542ULL;   /* L1629 */
        char     local_20[24];                          /* L1623 */
        strncpy(local_20, "ONLY_FOR_tee_fs_ssk", 0x14);/* L1630 */
        QByteArray blob = QByteArray::fromRawData(
            reinterpret_cast<const char *>(&local_40), 0x34);  /* L1631, size INFERRED */
        FUN_1405e0e10(out, huk, &blob);                  /* L1632 */
        blob.~QByteArray();                              /* L1633: ~QByteArray */
    } else {
        /* QMessageLogger — AndroidDecryptFuchsiaTee.cpp:281 (0x119), QtMsgType 2 */
        qWarning() << "Bad huk size";                     /* L1636-1643 */
        QByteArray::QByteArray(out);                       /* L1644: out rỗng */
    }
    return out;
}

/* ============================================================================
 * [VA: 0x1404593b0 | MOBILeditForensic.exe.c:720859 | FUN_1404593b0]
 * Reconstructed: qunlocking::deriveWithSaltCopy (INFERRED — copy salt sang
 *   temp (append '\0' nếu rỗng), derive(out, key, saltCopy), destroy temp)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: param_1 = this/UNKNOWN; param_2 = out, param_3 = key, param_4 = salt.
 *   local_res10[0] = param_2 (L1656 — dead store, ghi đè bởi copy-ctor);
 *   QByteArray::QByteArray(local_res10, param_4) = copy-ctor temp (L1657);
 *   temp.size == 0 → append '\0' (L1658-1660); FUN_1405e0e10(param_2, param_3,
 *   temp) (L1661); ~QByteArray(temp) (L1662); trả param_2.
 * ============================================================================ */
QByteArray *deriveWithSaltCopy(QByteArray *out, QByteArray *key, QByteArray *salt)
{
    QByteArray *local_res10[3];                       /* Ghidra L1654 */
    local_res10[0] = out;                              /* L1656 — dead store */
    QByteArray::QByteArray(reinterpret_cast<QByteArray *>(local_res10), salt);
                                                      /* L1657: copy-ctor temp */
    if (*(int *)(*reinterpret_cast<longlong *>(local_res10) + 4) == 0)
        QByteArray::append(reinterpret_cast<QByteArray *>(local_res10), '\0');
                                                      /* L1658-1660 */
    FUN_1405e0e10(out, key, reinterpret_cast<QByteArray *>(local_res10));
                                                      /* L1661 */
    reinterpret_cast<QByteArray *>(local_res10)->~QByteArray();
                                                      /* L1662 */
    return out;
}

/* ============================================================================
 * [VA: 0x140459420 | MOBILeditForensic.exe.c:720877 | FUN_140459420]
 * Reconstructed: qunlocking::extractStringTail (INFERRED — lấy substring từ
 *   offset 0x18 của MsvcString; điều kiện: size ≥ n+0x18 và 4 byte đầu == 0;
 *   fail → string rỗng inline)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: param_1 = out MsvcString, param_2 = str, param_3 = n.
 *   Guard param_3+0x18 ≤ str.size (L1673); data-select SSO: cap > 0xF ⇒
 *   heap_ptr (L1674-1678 — Ghidra lặp lại selection tại mỗi byte check
 *   [0],[1],[2],[3] == 0, L1679-1694 — idiom accessor); success: reset out
 *   4 word = 0 (L1695-1698), avail = size-0x18, n = min(avail, param_3)
 *   (L1699-1703), re-select data (L1704-1706), FUN_1400ff800(out, data+0x18,
 *   n) (L1707) — MsvcString ctor (data,len); len ≤ 0x17 → FUN_140313790
 *   noreturn (L1710-1711). Fail: out = {0,0,0,0xf} + byte0 = 0 (L1717-1721)
 *   — string rỗng SSO.
 *   Callers: L2612 (n=0x20), L2990 (n=0x10) — extract tail 32/16 byte.
 * ============================================================================ */
MsvcStdString *extractStringTail(MsvcStdString *out, MsvcStdString *str,
                                uint64_t n)
{
    if (n + 0x18 <= str->size) {                      /* L1673 */
        const uint64_t cap = str->capacity;           /* L1674 */
        char *data = (cap > 0xF) ? str->u.heap_ptr
                                 : str->u.inline_buf;  /* L1675-1678 */
        if (data[0] == '\0' && data[1] == '\0' &&     /* L1679-1694: 4 byte đầu */
            data[2] == '\0' && data[3] == '\0') {
            uint64_t *w = reinterpret_cast<uint64_t *>(out);
            w[0] = 0; w[1] = 0; w[2] = 0; w[3] = 0;    /* L1695-1698: 4 word = 0 */
            if (0x17 < str->size) {                    /* L1699 */
                uint64_t avail = str->size - 0x18;     /* L1700 */
                if (avail < n)
                    n = avail;                          /* L1701-1703 */
                data = (str->capacity > 0xF) ? str->u.heap_ptr
                                             : str->u.inline_buf;  /* L1704-1706 */
                FUN_1400ff800(out, data + 0x18, n);    /* L1707 */
                return out;
            }
            FUN_140313790();                           /* L1710-1711, noreturn */
        }
    }
    uint64_t *w = reinterpret_cast<uint64_t *>(out);
    w[0] = 0; w[1] = 0; w[2] = 0; w[3] = 0xF;          /* L1717-1720 */
    *reinterpret_cast<char *>(out) = 0;                /* byte0 = 0 (L1721) */
    return out;
}

/* ============================================================================
 * [VA: 0x1404594f0 | MOBILeditForensic.exe.c:720937 | FUN_1404594f0]
 * Reconstructed: qunlocking::initFuchsiaPasswordHandle (INFERRED — populate
 *   password_handle_t: copy gatekeeper key, derive field30 từ key17+salt8,
 *   copy tail 32 byte từ data+0x19)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: param_1 = FuchsiaKeyContext (gatekeeperKey MsvcString tại +0x30,
 *   size@+0x40), param_2 = FuchsiaPasswordHandle.
 *   - gatekeeperKey.size == 0 (L1749) → qWarning "Fuchsia gatekeeper key is
 *     empty" (line 0x102 = 258, QtMsgType 2, L1750-1754).
 *   - size == 0x3a (L1757): key17 = MsvcString(ph->data, 0x11) (L1758-1762);
 *     guard size < 0x11 → FUN_1404571c0 noreturn (L1763-1766);
 *     salt8 = MsvcString(ph->data+0x11, min(size-0x11, 8)) (L1767-1776);
 *     FUN_140388140(&derived, ctx=local_res8, &salt8, &key17) (L1777 — ctx là
 *     slot uninitialized, Ghidra noise); FUN_14030e920(&ph->field30, &derived)
 *     (L1778); free heap blocks derived/salt8/key17 (L1779-1808 — 3 idiom
 *     freeMsvcStringHeapBlock).
 *   - Self-check &ph->field10 != &gatekeeperKey (L1809-1810) rồi
 *     FUN_140295800(&ph->field10, gkData, gkSize) (L1811-1814 — data-select
 *     SSO cap@+0x48).
 *   - size > 0x18 (L1816): n = min(size-0x19, 0x20); FUN_140295800(&ph->field70,
 *     ph->data+0x19, n) (L1817-1822); ph->field90 = 0 (L1823); return 1
 *     (CONCAT71(...,1), L1824). Size ≤ 0x18 → FUN_1404571c0 (L1826-1827).
 *   - Nhánh size ≠ 0x3a (L1829-1835): qWarning "Invalid Fuchsia
 *     password_handle_t size: " << size (line 0x107 = 263, QtMsgType 2).
 *   - Flush tail L1837-1841: trả stream-ptr & ~0xFF (noise — INFERRED:
 *     nguyên bản trả 0 trên 2 nhánh logger).
 * ============================================================================ */
ulonglong initFuchsiaPasswordHandle(FuchsiaKeyContext *self,
                                   FuchsiaPasswordHandle *ph)
{
    if (self->gatekeeperKey.size == 0) {                 /* L1749 */
        /* QMessageLogger — AndroidDecryptFuchsiaTee.cpp:258 (0x102), QtMsgType 2 */
        qWarning() << "Fuchsia gatekeeper key is empty";  /* L1750-1754 */
    } else if (ph->size == 0x3a) {                        /* L1757 */
        MsvcStdString key17;                              /* Ghidra: local_48 */
        memset(&key17, 0, sizeof(key17));                 /* L1758-1761: 4 word = 0 */
        FUN_1400ff800(&key17, ph->data, 0x11);            /* L1762 */
        if (ph->size < 0x11)
            FUN_1404571c0();                             /* L1763-1766, noreturn */
        uint64_t n8 = ph->size - 0x11;                    /* L1767 */
        uint64_t s8 = 8;                                  /* L1768 */
        if (n8 < 8) s8 = n8;                              /* L1769-1771 */
        MsvcStdString salt8;                              /* Ghidra: local_68 */
        memset(&salt8, 0, sizeof(salt8));                 /* L1772-1775 */
        FUN_1400ff800(&salt8, ph->data + 0x11, s8);       /* L1776 */
        MsvcStdString derived;                            /* Ghidra: local_28[3]+local_10 */
        FUN_140388140(&derived, nullptr, &salt8, &key17); /* L1777 — ctx = noise */
        FUN_14030e920(&ph->field30, &derived);             /* L1778 */
        freeMsvcStringHeapBlock(&derived);                 /* L1779-1788 */
        freeMsvcStringHeapBlock(&salt8);                    /* L1789-1798 */
        freeMsvcStringHeapBlock(&key17);                     /* L1799-1808 */
        MsvcStdString *gk = &self->gatekeeperKey;
        if (&ph->field10 != gk) {                          /* L1809-1810 self-check */
            char *gkData = (gk->capacity > 0xF) ? gk->u.heap_ptr
                                                : gk->u.inline_buf;  /* L1811-1813 */
            FUN_140295800(&ph->field10, gkData, gk->size); /* L1814 */
        }
        if (0x18 < ph->size) {                             /* L1816 */
            uint64_t avail = ph->size - 0x19;              /* L1817 */
            uint64_t nTail = 0x20;                         /* L1818 */
            if (avail < 0x20) nTail = avail;                /* L1819-1821 */
            FUN_140295800(&ph->field70, ph->data + 0x19, nTail);  /* L1822 */
            ph->field90 = 0;                               /* L1823 */
            return 1;                                     /* L1824: CONCAT71(...,1) */
        }
        FUN_1404571c0();                                   /* L1826-1827, noreturn */
    } else {
        /* QMessageLogger — AndroidDecryptFuchsiaTee.cpp:263 (0x107), QtMsgType 2 */
        qWarning() << "Invalid Fuchsia password_handle_t size: " << ph->size;
                                                         /* L1829-1835 */
    }
    return 0;   /* Ghidra 1837-1841: stream-ptr noise & ~0xFF — INFERRED: 0 */
}

/* ============================================================================
 * [VA: 0x140459790 | MOBILeditForensic.exe.c:721057 | FUN_140459790]
 * Reconstructed: qunlocking::getFuchsiaAesKeyMaterial (INFERRED — vcall
 *   provider vtbl[2] (+0x10); fail → qWarning "Failed getting Fuchsia AES
 *   key material")
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: param_1 = FuchsiaKeyContext (+0x28 = provider); param_2 = params
 *   (undefined4*). Copy 16 byte params[0..3] → local_18..uStack_c (L1858-1861);
 *   vcall vtbl[2](provider, &view, *(uint64*)(params+0x60), params+0x68)
 *   (L1862-1864); char result == 0 → qWarning (line 0xe9 = 233, QtMsgType 2,
 *   L1866-1875, trả stream-ptr noise) ; else return 1 (CONCAT71, L1877).
 *   KHÔNG lặp provider / check enabled (khác Trustlet getAesKeyMaterial).
 * ============================================================================ */
ulonglong getFuchsiaAesKeyMaterial(FuchsiaKeyContext *self, uint32_t *params)
{
    uint32_t view[4];                          /* Ghidra: local_18..uStack_c */
    view[0] = params[0]; view[1] = params[1];  /* L1858-1861 */
    view[2] = params[2]; view[3] = params[3];
    FuchsiaKeymasterProvider *provider =
        reinterpret_cast<FuchsiaKeymasterProvider *>(self->provider);  /* L1862 */
    /* vtbl slot +0x10 = [2] */
    char (*slot)(FuchsiaKeymasterProvider *, uint32_t *, uint64_t, uint32_t *) =
        reinterpret_cast<char (*)(FuchsiaKeymasterProvider *, uint32_t *,
                                  uint64_t, uint32_t *)>(provider->vftable[2]);
    if (slot(provider, view,
             *reinterpret_cast<uint64_t *>(reinterpret_cast<char *>(params) + 0x60),
             params + 0x1a) == '\0') {                       /* L1865 */
        /* QMessageLogger — AndroidDecryptFuchsiaTee.cpp:233 (0xe9), QtMsgType 2 */
        qWarning() << "Failed getting Fuchsia AES key material";  /* L1866-1874 */
        return 0;   /* Ghidra 1875: stream-ptr noise & ~0xFF — INFERRED: 0 */
    }
    return 1;   /* Ghidra 1877: CONCAT71(...,1) = true */
}

/* ============================================================================
 * [VA: 0x140459820 | MOBILeditForensic.exe.c:721094 | FUN_140459820]
 * Reconstructed: qunlocking::getFuchsiaRsaKeyMaterial (INFERRED — vcall
 *   provider vtbl[3] (+0x18); fail → qWarning "Failed getting Fuchsia RSA
 *   key material")
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: giống FUN_140459790 nhưng vtbl slot +0x18 ([3]) và tham số cuối là
 *   param_2+6 (+0x18, pointer); qWarning line 0xf5 = 245 (L1898-1910).
 * ============================================================================ */
ulonglong getFuchsiaRsaKeyMaterial(FuchsiaKeyContext *self, uint32_t *params)
{
    uint32_t view[4];                          /* Ghidra: local_18..uStack_c */
    view[0] = params[0]; view[1] = params[1];  /* L1894-1897 */
    view[2] = params[2]; view[3] = params[3];
    FuchsiaKeymasterProvider *provider =
        reinterpret_cast<FuchsiaKeymasterProvider *>(self->provider);  /* L1898 */
    /* vtbl slot +0x18 = [3] */
    char (*slot)(FuchsiaKeymasterProvider *, uint32_t *, uint32_t *) =
        reinterpret_cast<char (*)(FuchsiaKeymasterProvider *, uint32_t *,
                                  uint32_t *)>(provider->vftable[3]);
    if (slot(provider, view, params + 6) == '\0') {         /* L1900 */
        /* QMessageLogger — AndroidDecryptFuchsiaTee.cpp:245 (0xf5), QtMsgType 2 */
        qWarning() << "Failed getting Fuchsia RSA key material";  /* L1901-1909 */
        return 0;   /* Ghidra 1910: stream-ptr noise & ~0xFF — INFERRED: 0 */
    }
    return 1;   /* Ghidra 1912: CONCAT71(...,1) = true */
}

/* ============================================================================
 * [VA: 0x1404598a0 | MOBILeditForensic.exe.c:721130 | FUN_1404598a0]
 * Reconstructed: qunlocking::fuchsiaTeeLoadKeys (FUN_1404598a0 — INFERRED tên
 *   "loadKeys": đọc masterKey+rpmb từ platform map, derive SSK, load
 *   gatekeeper files, build root-of-Trust, thay provider CFuchsiaKeymaster)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: FUN_1404598a0(longlong param_1); param_1 = FuchsiaKeyContext*:
 *   +0x08 blobPlatform, +0x18 platformB, +0x28 provider, +0x30 gatekeeperKey.
 * Luồng (src 1915-2161):
 *   1) masterKey = lookup(platformB, 3) (sret slot local_f0); rỗng → qWarning
 *      0xbf "Failed getting Fuchsia master key", uVar8 = 0.
 *   2) rpmb = lookup(platformB, 6) (sret slot local_d0 → QByteArray local_b0);
 *      rỗng → qWarning 0xc5 "Failed getting Fuchsia RPMB", uVar8 = 0.
 *   3) masterKey.size == 0x10 → blob BEEF (8 dword 0x46454542 tại local_f0..d4
 *      ghi đè slot QVariant sret #1 + 4 qword 0x4645454246454542 tại local_a8..90
 *      + strncpy "ONLY_FOR_tee_fs_ssk" tại local_88); fromRawData sret=&local_f8
 *      data=&local_a8 (noise); FUN_1405e0e10(&ssk, &masterKey, &blob);
 *      ~QByteArray(local_f8). else → qWarning 0x119 "Bad huk size" + ssk rỗng.
 *      ssk rỗng → qWarning 0xcb "Failed deriving Fuchsia SSK", uVar8 = 0.
 *   4) files = FUN_14045a100(ctx, sret=&local_f8, &ssk); gatekeeperKey =
 *      FUN_14030e920(ctx+0x30, toStdString(files)); destroy temp;
 *      ~QByteArray(local_f8); size == 0 → qCritical 0xd1 "Failed deriving
 *      Fuchsia keymaster key" (KHÔNG return).
 *   5) FUN_14045acc0(ctx, &ksk, &ssk, &rpmb); ksk rỗng → qWarning 0xd6
 *      "Failed deriving Fuchsia keymaster key", uVar8 = 0.
 *   6) seedTag "vbmeta" (MsvcString tại slot local_d0); seed =
 *      FUN_14041b2b0(blobPlatform, &local_a8, &seedTag, &rpmb); rot =
 *      FUN_140415bc0(&local_res18, FUN_140416ba0(platformB), seed); destroy
 *      seedTag temp. rot rỗng → qCritical 0xdc "Fuchsia root_of_trust is
 *      empty" (KHÔNG return).
 *   7) rotTemp/kskTemp = toStdString(rot/ksk); pNew = FUN_140e361a4(0x40);
 *      move rot→local_70 blk, ksk→local_50 blk (4 word + clear src);
 *      CFuchsiaKeymaster_ctor(pNew, &local_50, &local_70); providerOld =
 *      ctx->provider; ctx->provider = puVar3; vcall vft[0](providerOld, 1);
 *      destroy temps (dead sau move).
 *   8) uVar8 = 1; ~QByteArray(rot/ksk/ssk/rpmb/masterKey); return uVar8.
 * NOTE: các check size render idiom .size() (Ghidra literal: *(int*)(slot+4),
 *   *(longlong*)(param_1+0x40) cho gatekeeperKey.size) — INFERRED.
 * ============================================================================ */
int fuchsiaTeeLoadKeys(FuchsiaKeyContext *self)
{
    /* ---- Ghidra stack slots (src L1929-1959) — render theo slot ---- */
    QByteArray masterKey;   /* Ghidra slot local_res10 */
    QByteArray rpmb;        /* Ghidra slot local_b0 */
    QByteArray ssk;         /* Ghidra slot local_res8 */
    QByteArray ksk;         /* Ghidra slot local_res20 */
    QByteArray rot;         /* Ghidra slot local_res18 */
    void    *local_f8;                                   /* L1933 */
    uint32_t local_f0, uStack_ec, uStack_e8, uStack_e4;  /* L1934-1937 */
    uint32_t local_e0, uStack_dc, uStack_d8, uStack_d4;  /* L1938-1941 */
    void    *local_d0;                                   /* L1942 */
    uint64_t uStack_c8, local_c0, uStack_b8;              /* L1943-1945 */
    void    *local_a8;                                   /* L1947 */
    uint64_t uStack_a0, local_98, uStack_90;              /* L1948-1950 */
    char     local_88[24];                               /* L1951 */
    longlong local_70, lStack_68, local_60, lStack_58;   /* L1952-1955 */
    uint64_t local_50, uStack_48, local_40, uStack_38;   /* L1956-1959 */

    /* (1) masterKey — lookup requestType 3 (src 1962-1975) */
    QVariant qv;   /* Ghidra sret slot local_f0 (lookup 3) / local_d0 (lookup 6) */
    FUN_140415a30(self->platformB, &qv, 3);   /* L1962 — requestType 3 = masterKey */
    masterKey = qv.toByteArray();             /* L1963 — result → local_res10 */
    qv.~QVariant();                           /* L1964 */
    if (masterKey.size() == 0) {             /* L1965: Ghidra *(int*)(local_res10+4)==0 */
        /* QMessageLogger — AndroidDecryptFuchsiaTee.cpp:191 (0xbf), QtMsgType 2 */
        qWarning() << "Failed getting Fuchsia master key";   /* L1966-1973 */
        return 0;   /* L1974: uVar8 = 0 — epilogue dtors L2151-2159 */
    }

    /* (2) rpmb — lookup requestType 6 (src 1977-1990) */
    FUN_140415a30(self->platformB, &qv, 6);   /* L1977 — requestType 6 = rpmb */
    rpmb = qv.toByteArray();                  /* L1978 — result → local_b0 */
    qv.~QVariant();                           /* L1979 */
    if (rpmb.size() == 0) {                 /* L1980: Ghidra *(int*)(local_b0+4)==0 */
        /* QMessageLogger — AndroidDecryptFuchsiaTee.cpp:197 (0xc5), QtMsgType 2 */
        qWarning() << "Failed getting Fuchsia RPMB";   /* L1981-1988 */
        return 0;   /* L1989: uVar8 = 0 */
    }

    /* (3) BEEF blob + derive SSK (src 1992-2031) */
    if (masterKey.size() == 0x10) {   /* L1992: *(int*)(local_res10+4) == 0x10 */
        /* L1993-2000: 8 dword 0x46454542 ("BEEF") tại local_f0..uStack_d4 —
         * ghi đè slot QVariant sret #1 (đã ~QVariant L1964). */
        local_f0 = 0x46454542;   uStack_ec = 0x46454542;
        uStack_e8 = 0x46454542;  uStack_e4 = 0x46454542;
        local_e0 = 0x46454542;   uStack_dc = 0x46454542;
        uStack_d8 = 0x46454542;  uStack_d4 = 0x46454542;
        /* L2001-2004: 4 qword 0x4645454246454542 tại local_a8..uStack_90 */
        local_a8 = reinterpret_cast<void *>(0x4645454246454542ULL);
        uStack_a0 = 0x4645454246454542ULL;
        local_98  = 0x4645454246454542ULL;
        uStack_90  = 0x4645454246454542ULL;
        strncpy(local_88, "ONLY_FOR_tee_fs_ssk", 0x14);   /* L2005 */
        QByteArray blob = QByteArray::fromRawData(
            reinterpret_cast<const char *>(&local_a8), 0x34);
        /* L2006: fromRawData((char*)&local_f8, (int)&local_a8) — Ghidra arg
         * noise: sret = &local_f8 (~QByteArray L2008), data = &local_a8 (vùng
         * qword BEEF), size 0x34 INFERRED (0x20 qword + 0x14 string — idiom
         * marker 40 L1631). Vùng dword local_f0..d4 render verbatim (INFERRED:
         * tag "BEEF" ngoài blob contiguous — slot reuse). */
        FUN_1405e0e10(&ssk, &masterKey, &blob);   /* L2007: (out, key, blob) */
        blob.~QByteArray();                        /* L2008: ~QByteArray(local_f8) */
    } else {
        /* QMessageLogger — AndroidDecryptFuchsiaTee.cpp:281 (0x119), QtMsgType 2 */
        qWarning() << "Bad huk size";              /* L2011-2018 */
        QByteArray::QByteArray(&ssk);              /* L2019: ssk rỗng */
    }
    if (ssk.size() == 0) {   /* L2021: *(int*)(local_res8+4) == 0 */
        /* QMessageLogger — AndroidDecryptFuchsiaTee.cpp:203 (0xcb), QtMsgType 2 */
        qWarning() << "Failed deriving Fuchsia SSK";   /* L2022-2029 */
        return 0;   /* L2030: uVar8 = 0 */
    }

    /* (4) load gatekeeper key files (src 2033-2059) */
    {
        QByteArray filesSlot;   /* Ghidra local_f8 — sret slot */
        QByteArray *files = loadFuchsiaGatekeeperKey(self, &filesSlot, &ssk);   /* L2033: FUN_14045a100 */
        MsvcStdString gateTemp = files->toStdString();   /* L2034 — Ghidra plVar6 */
        FUN_14030e920(&self->gatekeeperKey, &gateTemp);  /* L2035: dst = ctx+0x30 */
        freeMsvcStringHeapBlock(&gateTemp);   /* L2036-2045: destroy temp */
        clearString(&gateTemp);               /* L2046-2048 */
        filesSlot.~QByteArray();              /* L2049: ~QByteArray(local_f8) */
        if (self->gatekeeperKey.size == 0) {  /* L2050: *(longlong*)(ctx+0x40)==0 */
            /* QMessageLogger — AndroidDecryptFuchsiaTee.cpp:209 (0xd1), QtMsgType 3 */
            qCritical() << "Failed deriving Fuchsia keymaster key";  /* L2051-2058 */
            /* NOTE: KHÔNG return (src 2059 fallthrough). */
        }
    }

    /* (5) find Keymaster KSK file (src 2060-2072) */
    loadFuchsiaKeymasterKsk(self, &ksk, &ssk, &rpmb);   /* L2061: FUN_14045acc0(ctx, ksk, ssk, rpmb) */
    if (ksk.size() == 0) {   /* L2062: *(int*)(local_res20+4) == 0 */
        /* QMessageLogger — AndroidDecryptFuchsiaTee.cpp:214 (0xd6), QtMsgType 2 */
        qWarning() << "Failed deriving Fuchsia keymaster key";  /* L2063-2070 */
        return 0;   /* L2071: uVar8 = 0 */
    }
    /* (6) seedTag "vbmeta" + seed + root-of-Trust (src 2074-2101) */
    {
        /* L2074: local_f8 = &local_a8 — dead store (local_f8 ghi đè bởi Logger
         * scratch / new(0x40) L2104). */
        local_f8 = reinterpret_cast<void *>(&local_a8);
        /* L2075-2078: seedTag MsvcString tại slot local_d0..uStack_b8 (reuse
         * QVariant sret #2): u qword0 = 0x6174656d6276 ("vbmeta"), qword1 = 0,
         * size = 6, capacity = 0xF (SSO). */
        uStack_c8 = 0;
        local_c0 = 6;
        uStack_b8 = 0xF;
        local_d0 = reinterpret_cast<void *>(0x6174656D6276ULL);   /* "vbmeta" */
        MsvcStdString *seedTag = reinterpret_cast<MsvcStdString *>(&local_d0);
        void *scratch = reinterpret_cast<void *>(&local_a8);   /* L2079 arg2 */
        void *seed = FUN_14041b2b0(self->blobPlatform, scratch, seedTag, &rpmb);
        /* L2079: (blobPlatform, scratch, seedTag, rpmb=&local_b0) */
        int platformId = static_cast<int>(FUN_140416ba0(self->platformB));  /* L2080 */
        FUN_140415bc0(&rot, platformId, seed);   /* L2081: sret=&local_res18 */
        freeMsvcStringHeapBlock(seedTag);   /* L2082-2091: destroy seedTag temp */
        clearString(seedTag);               /* — DEAD (capacity = 0xF SSO) */
        if (rot.size() == 0) {   /* L2092: *(int*)(local_res18+4) == 0 */
            /* QMessageLogger — AndroidDecryptFuchsiaTee.cpp:220 (0xdc), QtMsgType 3 */
            qCritical() << "Fuchsia root_of_trust is empty";  /* L2093-2100 */
            /* NOTE: KHÔNG return (fallthrough). */
        }
    }

    /* (7) toStdString temps + CFuchsiaKeymaster ctor (src 2102-2120) */
    MsvcStdString rotTemp = rot.toStdString();   /* L2102 — Ghidra plVar6 */
    MsvcStdString kskTemp = ksk.toStdString();   /* L2103 — Ghidra puVar9 */
    MsvcStdString *blkRot = reinterpret_cast<MsvcStdString *>(&local_70);
    MsvcStdString *blkKsk = reinterpret_cast<MsvcStdString *>(&local_50);
    CFuchsiaKeymaster *puVar3 = nullptr;         /* L1961: puVar3 = 0 */
    CFuchsiaKeymaster *pNew = reinterpret_cast<CFuchsiaKeymaster *>(
        FUN_140e361a4(0x40));                    /* L2104: local_f8 = new(0x40) */
    if (pNew) {                                  /* L2105 */
        copyStringWords(blkRot, &rotTemp);   /* L2106-2109: move *plVar6 → local_70 blk */
        clearString(&rotTemp);               /* L2110-2112: size=0, cap=0xF, byte0=0 */
        copyStringWords(blkKsk, &kskTemp);   /* L2113-2116: move *puVar9 → local_50 blk */
        clearString(&kskTemp);               /* L2117-2119 */
        puVar3 = CFuchsiaKeymaster_ctor(pNew, blkKsk, blkRot);   /* L2120 */
        /* ctor arg2 = &local_50 (ksk), arg3 = &local_70 (rot) — marker 11:
         * arg2 → vec60 entry key, arg3 → tmpl[0] text. */
    }

    /* (8) swap provider + vcall dtor old (src 2122-2126) */
    CFuchsiaKeymaster *providerOld =
        reinterpret_cast<CFuchsiaKeymaster *>(self->provider);   /* L2122 */
    self->provider = puVar3;                                  /* L2123 */
    if (providerOld) {                                        /* L2124 */
        void ***vftSlot = reinterpret_cast<void ***>(providerOld);
        void (*vt0)(void *, uint32_t) =
            reinterpret_cast<void (*)(void *, uint32_t)>((*vftSlot)[0]);
        vt0(providerOld, 1);   /* L2125: (**(code**)*puVar4)(puVar4,1) — vft[0] */
    }

    /* destroy 2 temps — DEAD sau move (capacity = 0xF); chỉ live nếu new(0x40)
     * thất bại (src 2127-2149). */
    freeMsvcStringHeapBlock(&rotTemp);   /* L2127-2136 */
    clearString(&rotTemp);               /* L2137-2139 */
    freeMsvcStringHeapBlock(&kskTemp);   /* L2140-2149 */

    return 1;   /* L2150: uVar8 = 1; ~QByteArray rot/ksk/ssk/rpmb/masterKey
                 * L2151-2159 (RAII) — return uVar8 (L2160) */
}

/* ============================================================================
 * [VA: 0x140459ee0 | MOBILeditForensic.exe.c:721379 | FUN_140459ee0]
 * Reconstructed: qunlocking::parseDirfRecordBlob (INFERRED — parse blob record
 *   thành vector<Entry18> {key, value, tag})
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * Ghidra: FUN_140459ee0(undefined8 *param_1, undefined8 *param_2);
 *   param_1 = out VectorHeader {begin, end, capEnd} (vector<Entry18>);
 *   param_2 = blob MsvcStdString* (u@+0x00, size@+0x10, capacity@+0x18).
 *   Call site: marker 48 (FUN_14045a100) L2575 — FUN_140459ee0(&local_e8,
 *   &local_158); local_158 = MsvcString được move-ctor từ ppvVar11 (L2554-2560).
 *   Record layout — stride 0x78 (src L2210-2227):
 *     key[0x10]@+0x00 | value bytes@+0x10 (vùng 0x40) | len u32@+0x50 |
 *     unused +0x54..+0x6F | tag u32@+0x74 (local_28._4_4_ = dword cao).
 * Luồng (src 2163-2276):
 *   - SSO data-select (L2206-2209): capacity > 0xF ⇒ heap_ptr, ngược lại
 *     inline buffer — Ghidra tính lại mỗi vòng (bất biến, hoist ra ngoài).
 *   - guard (L2203): size > 0x78 mới vào do/while.
 *   - copy record hiện hành (0x78 B) → temps local_98..local_28 (L2210-2227);
 *     len == 0 → skip (L2228); len > 0x40 → LỖI (L2229-2250): out = {0,0,0},
 *     destroyRange18(begin, end), freeVectorBlock idiom (capBytes =
 *     ((capEnd−begin)/0x18)*0x18 — /0x18*0x18 là Ghidra noise, buffer luôn bội
 *     số 0x18), return.
 *   - len ≤ 0x40 → dựng Entry18 temp contiguous tại local_c0 (key@−0xc0,
 *     value@−0xb8, tag@−0xb0; L2251-2253); end == capEnd → vector18InsertAt
 *     (L2254-2256: header mới ghi vào local_d8/pQStack_d0/local_c8 = vec;
 *     pQVar6 = local_c8 là capEnd refresh — vec.capEnd đã được cập nhật);
 *     else copy-ctor in-place 3 field + end += 0x18 (L2258-2263; L2262 → L2264
 *     round-trip qua slot pQStack_d0 — identity);
 *     ~QByteArray(temp.second) rồi ~QByteArray(temp.first) (L2265-2266).
 *   - điều kiện dừng (L2268-2270): (cursor cũ + 0xF0) < size — tương đương
 *     recordEnd < size: record cuối kết thúc đúng tại size bị bỏ (INFERRED:
 *     footer/trailing hoặc off-by-one parser gốc).
 *   - *param_1 = {begin, end, capEnd}; return param_1 (L2272-2275).
 * NOTE: pQVar1 (Ghidra) có 2 vai trò — L2205 = saved begin (error path),
 *   L2268 = cursor cũ + 0xF0 (loop condition): render thành 2 biến riêng.
 * ============================================================================ */
VectorHeader *parseDirfRecordBlob(VectorHeader *out, MsvcStdString *blob)
{
    /* ---- Ghidra stack vector header (src L2173-2175) — 3 slot liên tiếp:
     * local_d8 = begin@−0xd8, pQStack_d0 = end@−0xd0, local_c8 = capEnd@−0xc8 */
    VectorHeader vec;
    vec.begin = nullptr;    /* L2198: local_d8 = 0 */
    vec.end = nullptr;      /* L2199: pQStack_d0 = 0 */
    vec.capEnd = nullptr;   /* L2200: local_c8 = 0 */
    uint64_t cursor = 0;    /* pQVar4 — L2197/L2202: pQVar4 = pQVar6 = 0 */
    uint64_t nextCheck = 0; /* pQVar1 vai trò #2 (L2268) — khai báo trước do */

    /* ---- temps copy record (src L2179-2195) — map 1-1 offset record ---- */
    uint64_t local_98, uStack_90;   /* +0x00..+0x0F — key (16 B) */
    uint64_t local_88, uStack_80;   /* +0x10..+0x1F — value region */
    uint64_t local_78, uStack_70;   /* +0x20..+0x2F */
    uint64_t local_68, uStack_60;   /* +0x30..+0x3F */
    uint64_t local_58, uStack_50;   /* +0x40..+0x4F — hết vùng value (0x40) */
    uint32_t local_48, uStack_44;   /* +0x50 = value len / +0x54 */
    uint32_t uStack_40, uStack_3c;  /* +0x58, +0x5C — unused */
    uint64_t local_38, uStack_30;   /* +0x60..+0x6F — unused */
    uint64_t local_28;               /* +0x70..+0x77 — tag = dword @+0x74 */

    /* ---- Entry18 temp trên stack (src L2176-2178) — contiguous:
     * local_c0 (key, −0xc0), local_b8 (value, −0xb8), local_b0 (tag, −0xb0) */
    QByteArray local_c0;
    QByteArray local_b8;
    int32_t  local_b0;

    /* L2206-2209: data-select SSO (puVar3) — capacity > 0xF ⇒ heap_ptr, ngược
     * lại inline buffer. Ghidra tính lại trong mỗi vòng (kết quả bất biến). */
    const char *recBase = (blob->capacity > 0xF)
        ? blob->u.heap_ptr
        : blob->u.inline_buf;

    if (blob->size > 0x78) {               /* L2203: guard — size > 0x78 */
        do {
            char *savedBegin = vec.begin;  /* L2205: pQVar1 = local_d8 — begin
                                            * tại đầu vòng (error path) */
            const char *rec = recBase + cursor;   /* L2206-2209 */

            /* L2210-2227: copy record 0x78 B → temps (15 load verbatim) */
            local_98  = *reinterpret_cast<const uint64_t *>(rec + 0x00);
            uStack_90 = *reinterpret_cast<const uint64_t *>(rec + 0x08);
            local_88  = *reinterpret_cast<const uint64_t *>(rec + 0x10);
            uStack_80 = *reinterpret_cast<const uint64_t *>(rec + 0x18);
            local_78  = *reinterpret_cast<const uint64_t *>(rec + 0x20);
            uStack_70 = *reinterpret_cast<const uint64_t *>(rec + 0x28);
            local_68  = *reinterpret_cast<const uint64_t *>(rec + 0x30);
            uStack_60 = *reinterpret_cast<const uint64_t *>(rec + 0x38);
            local_58  = *reinterpret_cast<const uint64_t *>(rec + 0x40);
            uStack_50 = *reinterpret_cast<const uint64_t *>(rec + 0x48);
            const char *lenPtr = rec + 0x50;         /* L2220: pQVar2 */
            local_48 = *reinterpret_cast<const uint32_t *>(lenPtr);       /* L2221 */
            uStack_44 = *reinterpret_cast<const uint32_t *>(lenPtr + 4);   /* L2222 */
            uStack_40 = *reinterpret_cast<const uint32_t *>(lenPtr + 8);   /* L2223 */
            uStack_3c = *reinterpret_cast<const uint32_t *>(lenPtr + 0xc); /* L2224 */
            local_38 = *reinterpret_cast<const uint64_t *>(rec + 0x60);    /* L2225 */
            uStack_30 = *reinterpret_cast<const uint64_t *>(rec + 0x68);    /* L2226 */
            local_28 = *reinterpret_cast<const uint64_t *>(rec + 0x70);    /* L2227 */

            if (local_48 != 0) {            /* L2228: len == 0 → skip record */
                if (local_48 > 0x40) {      /* L2229: value len > 0x40 → lỗi */
                    out->begin = nullptr;   /* L2230: *param_1 = 0 */
                    out->end = nullptr;     /* L2231 */
                    out->capEnd = nullptr;  /* L2232 */
                    if (vec.begin == nullptr)   /* L2233-2234: pQVar4 = local_d8 */
                        return out;         /* L2235-2236: rỗng → return */
                    destroyRange18(         /* L2237-2240: ~second, ~first */
                        reinterpret_cast<Entry18 *>(vec.begin),
                        reinterpret_cast<Entry18 *>(vec.end));
                    /* L2241-2248: free buffer cũ — freeVectorBlock idiom:
                     * capBytes = ((capEnd − begin)/0x18)*0x18 (Ghidra noise
                     * /0x18*0x18); > 0xFFF ⇒ raw ptr tại begin−8, sanity gap
                     * 0x1F → _invalid_parameter_noinfo_noreturn;
                     * FUN_140e3676c(raw). */
                    freeVectorBlock(savedBegin,
                        static_cast<uint64_t>(vec.capEnd - savedBegin) /
                        0x18 * 0x18);
                    return out;             /* L2249 */
                }
                /* ---- build Entry18 temp (L2251-2253) ---- */
                QByteArray::QByteArray(&local_c0,
                    reinterpret_cast<const char *>(&local_98), 0x10);  /* L2251 */
                QByteArray::QByteArray(&local_b8,
                    reinterpret_cast<const char *>(&local_88),
                    static_cast<int>(local_48));                        /* L2252 */
                local_b0 = static_cast<int32_t>(local_28 >> 32);
                /* L2253: local_28._4_4_ — dword @ rec+0x74 (tag) */
                Entry18 *entryTemp = reinterpret_cast<Entry18 *>(&local_c0);
                /* local_c0..local_b0 = Entry18 {key, value, tag} contiguous */

                if (vec.end == vec.capEnd) {   /* L2254: end == capEnd → grow */
                    vector18InsertAt(&vec,
                        reinterpret_cast<Entry18 *>(vec.end), entryTemp);
                    /* L2255: FUN_140457db0(&local_d8, pQVar5, local_c0) —
                     * vector18InsertAt(vec, pos = end, value = &temp); header
                     * mới ghi vào local_d8/pQStack_d0/local_c8 (= vec). */
                    /* L2256: pQVar6 = local_c8 — capEnd refresh: vec.capEnd đã
                     * được vector18InsertAt cập nhật qua &vec. */
                } else {                   /* L2258: in-place copy-construct */
                    Entry18 *dst = reinterpret_cast<Entry18 *>(vec.end);
                    QByteArray::QByteArray(&dst->first, &local_c0);   /* L2259 */
                    QByteArray::QByteArray(&dst->second, &local_b8);   /* L2260 */
                    dst->code = local_b0;                                /* L2261 */
                    vec.end = reinterpret_cast<char *>(dst) + 0x18;
                    /* L2262: pQStack_d0 = pQVar5 + 0x18; L2264: pQVar5 =
                     * pQStack_d0 — round-trip qua slot end (identity). */
                }
                local_b8.~QByteArray();   /* L2265: ~QByteArray(temp.second) */
                local_c0.~QByteArray();   /* L2266: ~QByteArray(temp.first) */
            }

            /* ---- advance + loop condition ---- */
            nextCheck = cursor + 0xF0;     /* L2268: pQVar1 = pQVar4 + 0xF0 */
            cursor += 0x78;                /* L2269: pQVar4 += 0x78 */
        } while (nextCheck < blob->size);  /* L2270: pQVar1 < param_2[2] */
        /* NOTE: tương đương recordEnd < size — record cuối kết thúc đúng tại
         * size bị bỏ (INFERRED — xem header). */
    }

    out->begin = vec.begin;    /* L2272: *param_1 = local_d8 */
    out->end = vec.end;       /* L2273: param_1[1] = pQVar5 */
    out->capEnd = vec.capEnd; /* L2274: param_1[2] = pQVar6 */
    return out;               /* L2275: return param_1 */
}


/* ============================================================================
 * [VA: 0x14045a100 | MOBILeditForensic.exe.c:721495 | FUN_14045a100]
 * Reconstructed: qunlocking::loadFuchsiaGatekeeperKey (INFERRED — load OP-TEE
 *   secure storage dirf.db, locate gatekeeper TA entry, read & decrypt key
 *   record file; reject all-zero 32-byte key)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 *   (QMessageLogger lines: 0x14f=335, 0x155=341, 0x15b=347, 0x16c=364)
 * ============================================================================ */
// WARNING: Removing unreachable block (ram,0x00014045a9c2)
QByteArray *loadFuchsiaGatekeeperKey(FuchsiaKeyContext *self,
                                     QByteArray *outKey,
                                     QByteArray *ssk)
{
    uint64_t tlsIdx = static_cast<uint64_t>(_tls_index);            /* L2343 */
    int32_t *tlsEpoch = reinterpret_cast<int32_t *>(
        *reinterpret_cast<char **>(
            reinterpret_cast<char *>(ThreadLocalStoragePointer) +
            tlsIdx * 8) + 0x74);                                    /* L2344 */
    QByteArray *sskArg = ssk;                                       /* L2345 */

    /* Thread-safe static init #1: Gatekeeper TA UUID (src L2346-2353) */
    if (*tlsEpoch < DAT_143665fe0) {
        FUN_140e3681c(&DAT_143665fe0);
        if (DAT_143665fe0 == -1) {
            QByteArray hexUuid;
            QByteArray::QByteArray(&hexUuid,
                "4334574D566A7242AC6F2425AF9EF9BB", -1);            /* L2348 */
            DAT_143665fd8 = QByteArray::fromHex(hexUuid);           /* L2349 */
            hexUuid.~QByteArray();                                  /* L2350 */
            atexit(FUN_1418c4a20);                                  /* L2351 */
            _Init_thread_footer(&DAT_143665fe0);                    /* L2352 */
        }
    }

    /* Thread-safe static init #2: Gatekeeper entry prefix (src L2354-2361) */
    if (*tlsEpoch < DAT_143665ff0) {
        FUN_140e3681c(&DAT_143665ff0);
        if (DAT_143665ff0 == -1) {
            QByteArray hexPrefix;
            QByteArray::QByteArray(&hexPrefix, "B16B00B5", -1);     /* L2356 */
            DAT_143665fe8 = QByteArray::fromHex(hexPrefix);         /* L2357 */
            hexPrefix.~QByteArray();                                /* L2358 */
            atexit(FUN_1418c4a10);                                  /* L2359 */
            _Init_thread_footer(&DAT_143665ff0);                    /* L2360 */
        }
    }

    /* (1) Load secure storage files map<string, string> (src L2362-2385) */
    MsvcStdMapHeader storageMap;                                    /* local_168/160 */
    loadFuchsiaSecureStorageFiles(self, &storageMap, sskArg, tlsIdx);
    EntryNode *mapHead = reinterpret_cast<EntryNode *>(storageMap.head_node);

    auto destroyMapNodes = [&](EntryNode *root) {
        EntryNode *cur = root;
        while (cur->isNil == '\0') {
            FUN_1403386c0(&storageMap, &storageMap, cur->right);
            EntryNode *nextLeft = cur->left;
            FUN_140339490(&cur->key);
            FUN_140e3676c(cur);
            cur = nextLeft;
        }
    };

    if (storageMap.size == 0) {                                     /* L2364 */
        /* QMessageLogger — AndroidDecryptFuchsiaTee.cpp:335 (0x14f), QtMsgType 2 */
        qWarning() << "Failed loading secure storage files";        /* L2365-2372 */
        QByteArray::QByteArray(outKey);                             /* L2373 */
        destroyMapNodes(mapHead->parent);                           /* L2374-2383 */
        FUN_140e3676c(storageMap.head_node);                        /* L2769 */
        return outKey;
    }

    /* (2) Lookup / insert storageMap["dirf.db"] (src L2386-2508) */
    MsvcStdString dirfKey;                                          /* local_138..120 */
    memset(&dirfKey, 0, sizeof(dirfKey));
    *reinterpret_cast<uint64_t *>(dirfKey.u.inline_buf) =
        0x0062642E66726964ULL;                                      /* "dirf.db", L2390 */
    dirfKey.size = 7;                                               /* L2387 */
    dirfKey.capacity = 0xF;                                         /* L2388 */

    EntryNode *parentNode = mapHead->parent;                        /* local_e8, L2390 */
    int goLeftFlag = 0;                                             /* uStack_e0, L2391 */
    EntryNode *cur = parentNode;
    EntryNode *cand = mapHead;                                      /* pQVar10, L2394 */
    while (cur->isNil == '\0') {                                    /* L2395 */
        const char *kData = (cur->key.capacity > 0xF)
            ? cur->key.u.heap_ptr : cur->key.u.inline_buf;          /* L2396-2400 */
        const uint64_t kLen = cur->key.size;
        const size_t cmpLen = (kLen > 7) ? 7 : static_cast<size_t>(kLen);
        parentNode = cur;                                           /* L2405 */
        const int cmp = memcmp(kData, dirfKey.u.inline_buf, cmpLen);/* L2406 */
        int dir;
        if (cmp == 0)
            dir = (kLen < 7) ? -1 : 1;                              /* L2408-2413 */
        else
            dir = (cmp < 0) ? -1 : 1;                               /* L2418-2424 */
        if (dir >= 0) {
            goLeftFlag = 1;                                         /* L2414 */
            cand = cur;
            cur = cur->left;                                        /* L2415 */
        } else {
            goLeftFlag = 0;                                         /* L2427 */
            cur = cur->right;                                       /* L2428 */
        }
    }

    bool needInsert = true;
    if (cand->isNil == '\0') {                                      /* L2434 */
        const char *kData = (cand->key.capacity > 0xF)
            ? cand->key.u.heap_ptr : cand->key.u.inline_buf;        /* L2435-2439 */
        const uint64_t kLen = cand->key.size;
        const size_t cmpLen = (kLen < 7) ? static_cast<size_t>(kLen) : 7;
        const int cmp = memcmp(dirfKey.u.inline_buf, kData, cmpLen);/* L2444 */
        int dir;
        if (cmp == 0)
            dir = (7 < kLen) ? -1 : ((kLen < 7) ? 1 : 0);           /* L2445-2450 */
        else
            dir = (cmp < 0) ? -1 : 1;                               /* L2453-2459 */
        if (dir >= 0)
            needInsert = false;                                     /* L2461 */
    }
    if (needInsert) {                                               /* L2465 */
        if (storageMap.size == 0x2aaaaaaaaaaaaaaULL)
            FUN_14010ca90();                                        /* L2466-2468, noreturn */
        EntryNode *newNode = reinterpret_cast<EntryNode *>(
            FUN_140e361a4(0x60));                                   /* L2472 */
        copyStringWords(&newNode->key, &dirfKey);                   /* L2475-2478 */
        clearString(&dirfKey);                                      /* L2479-2481 */
        memset(&newNode->value, 0, sizeof(newNode->value));
        newNode->value.capacity = 0xF;                              /* L2482-2486 */
        newNode->left = newNode->parent = newNode->right = mapHead; /* L2487-2489 */
        newNode->color = 0;
        newNode->isNil = 0;                                         /* L2490 */
        InsertHint hint = { parentNode, goLeftFlag };               /* L2491-2492 */
        cand = treeInsertFixup(&storageMap, &hint, newNode);        /* L2493 */
    }

    MsvcStdString dirfData;                                         /* local_158..140 */
    FUN_140293c50(&dirfData, &cand->value);                         /* L2495 */
    freeMsvcStringHeapBlock(&dirfKey);                              /* L2496-2505 */
    clearString(&dirfKey);                                          /* L2506-2508 */

    if (dirfData.size == 0) {                                       /* L2509 */
        /* QMessageLogger — AndroidDecryptFuchsiaTee.cpp:341 (0x155), QtMsgType 2 */
        qWarning() << "Missing secure storage dirf database";       /* L2510-2518 */
        QByteArray::QByteArray(outKey);                             /* L2519 */
        freeMsvcStringHeapBlock(&dirfData);                         /* L2520-2530 */
        clearString(&dirfData);                                     /* L2764-2766 */
        FUN_1403386c0(&storageMap, &storageMap, mapHead->parent);   /* L2767 */
        FUN_140e3676c(storageMap.head_node);                        /* L2769 */
        return outKey;
    }

    /* (3) Derive empty-TA TSK & decrypt dirf.db (src L2533-2574) */
    {
        QByteArray emptyTa;                                         /* local_118 */
        QByteArray::QByteArray(&emptyTa);                           /* L2533 */
        QByteArray saltCopy;                                        /* local_res20 */
        QByteArray::QByteArray(&saltCopy, &emptyTa);                /* L2534 */
        if (saltCopy.isEmpty())
            saltCopy.append('\0');                                  /* L2535-2538 */
        QByteArray dirfTsk;                                         /* local_a8 */
        FUN_1405e0e10(&dirfTsk, ssk, &saltCopy);                    /* L2539 */
        saltCopy.~QByteArray();                                     /* L2540 */

        MsvcStdString tskStr = dirfTsk.toStdString();               /* L2541: local_78 */
        MsvcStdString decDirf;                                      /* local_e8 */
        MsvcStdString *decPtr = decryptOpteeSecureStorageFile(
            &decDirf, &dirfData, &tskStr);                          /* L2542: FUN_14045bf20 */
        if (&dirfData != decPtr) {                                  /* L2543 */
            freeMsvcStringHeapBlock(&dirfData);                     /* L2544-2553 */
            copyStringWords(&dirfData, decPtr);                     /* L2554-2557 */
            clearString(decPtr);                                    /* L2558-2560 */
        }
        FUN_1400f48a0(&decDirf);                                    /* L2562 */
        FUN_1400f48a0(&tskStr);                                     /* L2563 */
        dirfTsk.~QByteArray();                                      /* L2564 */
        emptyTa.~QByteArray();                                      /* L2565 */
    }

    if (dirfData.size == 0) {                                       /* L2566 */
        /* QMessageLogger — AndroidDecryptFuchsiaTee.cpp:347 (0x15b), QtMsgType 2 */
        qWarning() << "Failed decrypting secure storage dirf database"; /* L2567-2573 */
        QByteArray::QByteArray(outKey);                             /* L2519 */
        freeMsvcStringHeapBlock(&dirfData);                         /* L2520-2530 */
        clearString(&dirfData);                                     /* L2764-2766 */
        FUN_1403386c0(&storageMap, &storageMap, mapHead->parent);   /* L2767 */
        FUN_140e3676c(storageMap.head_node);                        /* L2769 */
        return outKey;
    }

    /* (4) Parse dirf records & find Gatekeeper key file index (src L2575-2602) */
    VectorHeader dirfRecords;                                       /* local_e8..dc */
    parseDirfRecordBlob(&dirfRecords, &dirfData);                   /* L2575: FUN_140459ee0 */
    int32_t foundFileIdx = -1;                                      /* L2596 */
    const int uuidLen = DAT_143665fd8.size();
    const char *uuidBytes = DAT_143665fd8.constData();
    for (Entry18 *it = reinterpret_cast<Entry18 *>(dirfRecords.begin),
                 *end = reinterpret_cast<Entry18 *>(dirfRecords.end);
         it != end; ++it) {                                         /* L2577 */
        bool uuidMatch = false;
        if (it->first.size() == uuidLen &&
            memcmp(it->first.constData(), uuidBytes,
                   static_cast<size_t>(uuidLen)) == 0) {            /* L2578-2585 */
            uuidMatch = true;
        }
        if (uuidMatch &&
            static_cast<char>(FUN_140348ef0(&it->second, &DAT_143665fe8)) != '\0') {
            foundFileIdx = it->code;                                /* L2590-2593 */
            break;
        }
    }

    QString idxQStr = QString::number(foundFileIdx);                /* L2598 */
    MsvcStdString idxKeyStr = idxQStr.toStdString();                /* L2599: local_a0 */
    idxQStr.~QString();                                             /* L2600 */

    MsvcStdString *foundVal = mapFindOrInsert(&storageMap, &idxKeyStr); /* L2601: FUN_1404588b0 */
    MsvcStdString encKeyFile;                                       /* local_c8..b0 */
    FUN_140293c50(&encKeyFile, foundVal);                           /* L2602 */

    if (encKeyFile.size != 0) {                                     /* L2603 */
        /* (5) Derive Gatekeeper TA TSK, decrypt key file, extract 32-byte key (src L2604-2715) */
        QByteArray uuidSalt;
        QByteArray::QByteArray(&uuidSalt, &DAT_143665fd8);          /* L2604 */
        if (uuidSalt.size() == 0)
            uuidSalt.append('\0');                                  /* L2605-2607 */
        QByteArray gkTsk;                                           /* local_118 */
        FUN_1405e0e10(&gkTsk, ssk, &uuidSalt);                      /* L2608 */
        uuidSalt.~QByteArray();                                     /* L2609 */

        MsvcStdString gkTskStr = gkTsk.toStdString();               /* L2610: local_58 */
        MsvcStdString decKeyFile;                                   /* local_78 */
        MsvcStdString *decPtr = decryptOpteeSecureStorageFile(
            &decKeyFile, &encKeyFile, &gkTskStr);                   /* L2611: FUN_14045bf20 */
        MsvcStdString rawKey32;                                     /* local_108..f0 */
        extractStringTail(&rawKey32, decPtr, 0x20);                 /* L2612: FUN_140459420 */
        FUN_1400f48a0(&decKeyFile);                                 /* L2613 */
        FUN_1400f48a0(&gkTskStr);                                   /* L2614 */
        gkTsk.~QByteArray();                                        /* L2615 */

        /* Check against 32 zero bytes; if all-zero, clear rawKey32 (src L2616-2664) */
        MsvcStdString zero32;                                       /* local_138..120 */
        memset(&zero32, 0, sizeof(zero32));
        uint64_t zeroCap = 0x2F;                                    /* L2617 */
        char *zeroBuf = FUN_1400ff730(&zero32, &zeroCap);           /* L2618 */
        zero32.u.heap_ptr = zeroBuf;
        zero32.size = 0x20;                                         /* L2621 */
        zero32.capacity = zeroCap;                                  /* L2622 */
        memset(zeroBuf, 0, 0x21);                                   /* L2623-2627 */
        const char *zData = (zeroCap > 0xF) ? zeroBuf : zero32.u.inline_buf;
        char *kData = (rawKey32.capacity > 0xF)
            ? rawKey32.u.heap_ptr : rawKey32.u.inline_buf;          /* L2632-2636 */
        const bool isAllZero = (rawKey32.size == 0x20) &&
                               (memcmp(kData, zData, 0x20) == 0);   /* L2638-2644 */
        freeMsvcStringHeapBlock(&zero32);                           /* L2645-2656 */
        if (isAllZero) {                                            /* L2657 */
            rawKey32.size = 0;                                      /* L2658 */
            kData = (rawKey32.capacity > 0xF)
                ? rawKey32.u.heap_ptr : rawKey32.u.inline_buf;
            kData[0] = '\0';                                        /* L2663 */
        }

        *outKey = QByteArray::fromStdString(rawKey32);              /* L2665 */
        if (0xF < rawKey32.capacity)
            FUN_1400f47c0(&rawKey32, rawKey32.u.heap_ptr, rawKey32.capacity); /* L2666-2668 */
        clearString(&rawKey32);                                     /* L2669-2671 */
        freeMsvcStringHeapBlock(&encKeyFile);                       /* L2672-2679 */
        clearString(&encKeyFile);                                   /* L2680-2682 */
        freeMsvcStringHeapBlock(&idxKeyStr);                        /* L2683-2690 */
        clearString(&idxKeyStr);                                    /* L2691-2693 */
        clearVector18(&dirfRecords);                                /* L2694: FUN_140458620 */
        freeMsvcStringHeapBlock(&dirfData);                         /* L2695-2701 */
        clearString(&dirfData);                                     /* L2702-2704 */
        destroyMapNodes(mapHead->parent);                           /* L2705-2714 */
        FUN_140e3676c(storageMap.head_node);                        /* L2769 */
        return outKey;
    }

    /* QMessageLogger — AndroidDecryptFuchsiaTee.cpp:364 (0x16c), QtMsgType 2 */
    qWarning() << "Failed finding gatekeeper key file";             /* L2717-2724 */
    QByteArray::QByteArray(outKey);                                 /* L2725 */
    freeMsvcStringHeapBlock(&encKeyFile);                           /* L2726-2737 */
    clearString(&encKeyFile);                                       /* L2738-2740 */
    freeMsvcStringHeapBlock(&idxKeyStr);                            /* L2741-2755 */
    clearString(&idxKeyStr);                                        /* L2756-2758 */
    clearVector18(&dirfRecords);                                    /* L2759: FUN_140458620 */
    if (0xF < dirfData.capacity)
        FUN_1400f47c0(&dirfData, dirfData.u.heap_ptr, dirfData.capacity); /* L2760-2762 */
    clearString(&dirfData);                                         /* L2764-2766 */
    FUN_1403386c0(&storageMap, &storageMap, mapHead->parent);       /* L2767 */
    FUN_140e3676c(storageMap.head_node);                            /* L2769 */
    return outKey;
}

/* ============================================================================
 * [VA: 0x14045acc0 | MOBILeditForensic.exe.c:721991 | FUN_14045acc0]
 * Reconstructed: qunlocking::loadFuchsiaKeymasterKsk (INFERRED — build RPMB
 *   path "/<kmTaUuid>/<kskName>", derive TSK from Keymaster TA UUID + SSK,
 *   parse RPMB FS frames, decrypt KSK file frames, extract 16-byte KSK)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 *   (QMessageLogger line: 0x140=320)
 * ============================================================================ */
QByteArray *loadFuchsiaKeymasterKsk(FuchsiaKeyContext * /*self*/,
                                    QByteArray *kskOut,
                                    QByteArray *ssk,
                                    QByteArray *rpmb)
{
    const char *kmUuidHex = PTR_DAT_1434e8800;                      /* L2832 */
    const char *kskName   = PTR_DAT_1434e8808;                      /* L2820 */

    /* (1) Build path = "/" + kmUuidHex + "/" + kskName (src L2821-2929) */
    MsvcStdString unusedStr;                                        /* local_108..f0 */
    memset(&unusedStr, 0, sizeof(unusedStr));
    unusedStr.capacity = 0xF;                                       /* L2826-2828 */

    MsvcStdString slashBase;                                        /* local_78..60 */
    memset(&slashBase, 0, sizeof(slashBase));
    slashBase.u.inline_buf[0] = '/';                                /* L2822: 0x2f */
    slashBase.size = 1;                                             /* L2824 */
    slashBase.capacity = 0xF;                                       /* L2825 */

    MsvcStdString *appended1 =
        FUN_1403137b0(&slashBase, kmUuidHex, strlen(kmUuidHex));    /* L2829-2833 */
    MsvcStdString withUuid;                                         /* local_c0..a8 */
    copyStringWords(&withUuid, appended1);                          /* L2834-2837 */
    clearString(appended1);                                         /* L2838-2840 */

    MsvcStdString *withSlash2;
    if (withUuid.capacity == withUuid.size) {                       /* L2841 */
        withSlash2 = FUN_140305a70(&withUuid, 1, 0, &DAT_1419069d8, 1); /* L2844 */
    } else {
        char *buf = (withUuid.capacity > 0xF)
            ? withUuid.u.heap_ptr : withUuid.u.inline_buf;          /* L2848-2851 */
        *reinterpret_cast<uint16_t *>(buf + withUuid.size) = 0x002F;/* L2852: "/\0" */
        withUuid.size += 1;                                         /* L2847 */
        withSlash2 = &withUuid;                                     /* L2853 */
    }

    MsvcStdString prefixPath;                                       /* local_a0..88 */
    copyStringWords(&prefixPath, withSlash2);                       /* L2859-2862 */
    clearString(withSlash2);                                        /* L2863-2865 */

    MsvcStdString *appended2 =
        FUN_1403137b0(&prefixPath, kskName, strlen(kskName));       /* L2866-2870 */
    MsvcStdString fullPath;                                         /* local_58..40 */
    copyStringWords(&fullPath, appended2);                          /* L2871-2874 */
    clearString(appended2);                                         /* L2875-2877 */

    freeMsvcStringHeapBlock(&prefixPath);                           /* L2878-2887 */
    clearString(&prefixPath);                                       /* L2888-2890 */
    freeMsvcStringHeapBlock(&withUuid);                             /* L2891-2900 */
    clearString(&withUuid);                                         /* L2901-2903 */
    freeMsvcStringHeapBlock(&slashBase);                            /* L2904-2913 */
    clearString(&slashBase);                                        /* L2914-2916 */
    freeMsvcStringHeapBlock(&unusedStr);                            /* L2917-2926 */
    clearString(&unusedStr);                                        /* L2927-2929 */

    /* (2) Derive Keymaster TA TSK from SSK + fromHex(kmUuidHex) (src L2930-2939) */
    QByteArray kmTsk;                                               /* local_d0 */
    {
        QByteArray uuidHexBa;                                       /* local_80 */
        QByteArray::QByteArray(&uuidHexBa, kmUuidHex, -1);          /* L2930 */
        QByteArray uuidBin = QByteArray::fromHex(uuidHexBa);        /* L2931: local_c8 */
        QByteArray uuidSalt;                                        /* local_110 */
        QByteArray::QByteArray(&uuidSalt, &uuidBin);                /* L2932 */
        if (uuidSalt.size() == 0)
            uuidSalt.append('\0');                                  /* L2933-2935 */
        FUN_1405e0e10(&kmTsk, ssk, &uuidSalt);                      /* L2936 */
        uuidSalt.~QByteArray();                                     /* L2937 */
        uuidBin.~QByteArray();                                      /* L2938 */
        uuidHexBa.~QByteArray();                                    /* L2939 */
    }

    /* (3) Parse RPMB FS & lookup fullPath (src L2940-3066) */
    VectorHeader rpmbFiles;                                         /* local_e8..d8 */
    FUN_14048aa00(&rpmbFiles, rpmb);                                /* L2940 */
    void *foundEntry = FUN_14048b7b0(&rpmbFiles, &fullPath);        /* L2941 */

    if (foundEntry == nullptr) {                                    /* L2942 */
        /* QMessageLogger — AndroidDecryptFuchsiaTee.cpp:320 (0x140), QtMsgType 2 */
        qWarning() << "Failed finding Keymaster KSK file";          /* L2943-2950 */
        QByteArray::QByteArray(kskOut);                             /* L2951 */
        clearVector108(&rpmbFiles);                                 /* L2952-2973 */
        kmTsk.~QByteArray();                                        /* L2974 */
        freeMsvcStringHeapBlock(&fullPath);                         /* L2975-2986, L3065 */
        return kskOut;                                              /* L3066 */
    }

    /* (4) Decrypt RPMB file frames & extract 16-byte KSK tail (src L2988-3066) */
    MsvcStdString kmTskStr = kmTsk.toStdString();                   /* L2988: reuse local_108 */
    MsvcStdString decFrames;                                        /* reuse local_a0 */
    MsvcStdString *decPtr = FUN_14048ab20(foundEntry, &decFrames, &kmTskStr); /* L2989 */
    MsvcStdString rawKsk16;                                         /* reuse local_78 */
    extractStringTail(&rawKsk16, decPtr, 0x10);                     /* L2990: FUN_140459420 */
    *kskOut = QByteArray::fromStdString(rawKsk16);                  /* L2991 */

    freeMsvcStringHeapBlock(&rawKsk16);                             /* L2992-3001 */
    clearString(&rawKsk16);                                         /* L3002-3004 */
    freeMsvcStringHeapBlock(&decFrames);                            /* L3005-3014 */
    clearString(&decFrames);                                        /* L3015-3017 */
    freeMsvcStringHeapBlock(&kmTskStr);                             /* L3018-3027 */
    clearString(&kmTskStr);                                         /* L3028-3030 */
    clearVector108(&rpmbFiles);                                     /* L3031-3052 */
    kmTsk.~QByteArray();                                            /* L3053 */
    freeMsvcStringHeapBlock(&fullPath);                             /* L3054-3065 */
    return kskOut;                                                  /* L3066 */
}

/* ============================================================================
 * [VA: 0x14045b3c0 | MOBILeditForensic.exe.c:722288 | FUN_14045b3c0]
 * Reconstructed: qunlocking::loadFuchsiaSecureStorageFiles (INFERRED — scan
 *   platform mounts for "persist*" partition containing "<mount>/data/dirf.db",
 *   read all files in "<mount>/data/" into outMap<filename, content>)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 *   (QMessageLogger line: 0x18d=397)
 * ============================================================================ */
// WARNING: Type propagation algorithm not settling
MsvcStdMapHeader *loadFuchsiaSecureStorageFiles(FuchsiaKeyContext *self,
                                                MsvcStdMapHeader *outMap,
                                                void *unused3,
                                                uint64_t unused4)
{
    struct MountPair {
        MsvcStdString name;   /* +0x00 */
        MsvcStdString path;   /* +0x20 */
    };                        /* sizeof = 0x40 */

    /* Allocate sentinel head for local accumulator map (src L3134-3140) */
    MsvcStdMapHeader accMap;                                        /* local_148/140 */
    EntryNode *accHead = reinterpret_cast<EntryNode *>(FUN_140e361a4(0x60));
    accHead->left = accHead->parent = accHead->right = accHead;
    accHead->color = 1;
    accHead->isNil = 1;                                             /* 0x0101, L3140 */
    accMap.head_node = accHead;
    accMap.size = 0;

    auto freeStringVec = [](VectorHeader *v) {
        if (v->begin != nullptr) {
            for (MsvcStdString *it = reinterpret_cast<MsvcStdString *>(v->begin),
                               *end = reinterpret_cast<MsvcStdString *>(v->end);
                 it != end; ++it) {
                freeMsvcStringHeapBlock(it);
                clearString(it);
            }
            freeVectorBlock(v->begin,
                static_cast<uint64_t>(v->capEnd - v->begin) & ~0x1FULL);
            v->begin = v->end = v->capEnd = nullptr;
        }
    };

    auto freeMountPairVec = [](VectorHeader *v) {
        if (v->begin != nullptr) {
            for (MountPair *it = reinterpret_cast<MountPair *>(v->begin),
                           *end = reinterpret_cast<MountPair *>(v->end);
                 it != end; ++it) {
                freeMsvcStringHeapBlock(&it->path);
                clearString(&it->path);
                freeMsvcStringHeapBlock(&it->name);
                clearString(&it->name);
            }
            freeVectorBlock(v->begin,
                static_cast<uint64_t>(v->capEnd - v->begin) & ~0x3FULL);
            v->begin = v->end = v->capEnd = nullptr;
        }
    };

    auto buildDataDirStr = [](MsvcStdString *out, const MsvcStdString *mountPath,
                              bool useAlignedAlloc) {
        const uint64_t mLen = mountPath->size;
        if (0x7FFFFFFFFFFFFFFFULL - mLen < 6)
            FUN_1400e7ad0();                                        /* L3161-3164, noreturn */
        const char *mData = (mountPath->capacity > 0xF)
            ? mountPath->u.heap_ptr : mountPath->u.inline_buf;
        memset(out, 0, sizeof(*out));
        const uint64_t newLen = mLen + 6;
        uint64_t newCap = 0xF;
        char *dst = out->u.inline_buf;
        if (0xF < newLen) {
            newCap = newLen | 0xF;
            if (newCap < 0x8000000000000000ULL) {
                if (newCap < 0x16)
                    newCap = 0x16;
            } else {
                newCap = 0x7FFFFFFFFFFFFFFFULL;
            }
            if (!useAlignedAlloc) {
                dst = FUN_1400ea8f0(newCap + 1);                    /* L3186 */
            } else {
                const uint64_t allocBytes = newCap + 1;
                if (allocBytes == 0) {
                    dst = nullptr;
                } else if (allocBytes <= 0xFFF) {
                    dst = static_cast<char *>(FUN_140e361a4(allocBytes)); /* L3318 */
                } else {
                    if (newCap + 0x28 <= allocBytes)
                        FUN_1400eab20();                            /* L3314, noreturn */
                    void *raw = FUN_140e361a4(newCap + 0x28);       /* L3326 */
                    if (raw == nullptr)
                        _invalid_parameter_noinfo_noreturn();       /* L3329 */
                    dst = reinterpret_cast<char *>(
                        (reinterpret_cast<uintptr_t>(raw) + 0x27) & ~0x1FULL);
                    *reinterpret_cast<void **>(dst - 8) = raw;      /* L3332 */
                }
            }
            out->u.heap_ptr = dst;
        }
        out->size = newLen;
        out->capacity = newCap;
        memcpy(dst, mData, static_cast<size_t>(mLen));
        /* Append "/data/" (0x7461642f = "/dat", 0x2f61 = "a/") + NUL */
        *reinterpret_cast<uint32_t *>(dst + mLen) = 0x7461642FU;    /* L3192 / L3340 */
        *reinterpret_cast<uint16_t *>(dst + mLen + 4) = 0x2F61U;    /* L3193 / L3341 */
        dst[newLen] = '\0';                                         /* L3194 / L3342 */
    };

    /* Query platform mount pairs (src L3141) */
    VectorHeader mountsVec;                                         /* local_138..128 */
    FUN_14041a850(self->blobPlatform, &mountsVec, unused3, unused4);

    for (MountPair *mp = reinterpret_cast<MountPair *>(mountsVec.begin),
                   *mpEnd = reinterpret_cast<MountPair *>(mountsVec.end);
         mp != mpEnd; ++mp) {                                       /* L3144-3243 */
        const char *nameData = (mp->name.capacity > 0xF)
            ? mp->name.u.heap_ptr : mp->name.u.inline_buf;          /* L3149-3152 */
        if (mp->name.size <= 6)
            continue;                                               /* L3153 */
        /* Prefix match "persist" (0x73726570="pers", 0x7369="is", 0x74='t') */
        if (*reinterpret_cast<const uint32_t *>(nameData) != 0x73726570U ||
            *reinterpret_cast<const uint16_t *>(nameData + 4) != 0x7369U ||
            static_cast<uint8_t>(nameData[6]) != 0x74U) {           /* L3154-3158 */
            continue;
        }

        /* Probe "<mountPath>/data/" directory listing (src L3159-3220) */
        MsvcStdString probeDir;                                     /* local_108..f0 */
        buildDataDirStr(&probeDir, &mp->path, false);
        VectorHeader dirFiles;                                      /* local_120..110 */
        FUN_14041a3c0(self->blobPlatform, &dirFiles);               /* L3195 */
        if (0xF < probeDir.capacity)
            FUN_1400f47c0(&probeDir, probeDir.u.heap_ptr, probeDir.capacity); /* L3196-3198 */
        clearString(&probeDir);                                     /* L3200-3202 */

        /* Look for "dirf.db" (7 B: 0x66726964="dirf", 0x642e=".d", 0x62='b') */
        MsvcStdString *fBegin = reinterpret_cast<MsvcStdString *>(dirFiles.begin);
        MsvcStdString *fEnd   = reinterpret_cast<MsvcStdString *>(dirFiles.end);
        MsvcStdString *foundDirf = fBegin;
        for (; foundDirf != fEnd; ++foundDirf) {                    /* L3205-3219 */
            const char *fData = (foundDirf->capacity > 0xF)
                ? foundDirf->u.heap_ptr : foundDirf->u.inline_buf;
            if (foundDirf->size == 7 &&
                *reinterpret_cast<const uint32_t *>(fData) == 0x66726964U &&
                *reinterpret_cast<const uint16_t *>(fData + 4) == 0x642EU &&
                static_cast<uint8_t>(fData[6]) == 0x62U) {
                break;
            }
        }

        if (foundDirf == fEnd) {                                    /* L3220: not in this mount */
            if (dirFiles.begin != nullptr) {
                for (MsvcStdString *it = fBegin; it != fEnd; ++it)
                    FUN_1400f48a0(it);                              /* L3227-3229 */
                freeVectorBlock(dirFiles.begin,
                    static_cast<uint64_t>(dirFiles.capEnd - dirFiles.begin) & ~0x1FULL);
            }
            continue;
        }

        /* Found dirf.db! Read every file in dirFiles into accMap (src L3280-3475) */
        for (MsvcStdString *fileIt = fBegin; fileIt != fEnd; ++fileIt) {
            MsvcStdString baseDir;                                  /* local_e8..d0 */
            buildDataDirStr(&baseDir, &mp->path, true);             /* L3282-3342 */
            const char *fnData = (fileIt->capacity > 0xF)
                ? fileIt->u.heap_ptr : fileIt->u.inline_buf;        /* L3343-3346 */
            MsvcStdString *appended =
                FUN_1403137b0(&baseDir, fnData, static_cast<size_t>(fileIt->size)); /* L3347 */
            MsvcStdString fullFilePath;                             /* local_b8..a0 */
            copyStringWords(&fullFilePath, appended);               /* L3348-3351 */
            clearString(appended);                                  /* L3352-3354 */

            MsvcStdString fileContent;                              /* local_68..50 */
            FUN_14041bb10(self->blobPlatform, &fileContent,
                          &fullFilePath, 0x7369ULL);                /* L3355 */
            freeMsvcStringHeapBlock(&fullFilePath);                 /* L3356-3365 */
            clearString(&fullFilePath);                             /* L3366-3368 */
            freeMsvcStringHeapBlock(&baseDir);                      /* L3369-3378 */
            clearString(&baseDir);                                  /* L3380-3382 */

            /* accMap[*fileIt] = fileContent (src L3383-3462) */
            EntryNode *pNode = accHead->parent;                     /* local_98, L3383 */
            int goLeft = 0;                                         /* uStack_90, L3384 */
            EntryNode *cand = accHead;                              /* plVar10, L3385 */
            if (pNode->isNil == '\0') {                             /* L3386 */
                const uint64_t qLen = fileIt->size;
                const char *qData = (fileIt->capacity > 0xF)
                    ? fileIt->u.heap_ptr : fileIt->u.inline_buf;
                EntryNode *cur = pNode;
                do {
                    const char *kData = (cur->key.capacity > 0xF)
                        ? cur->key.u.heap_ptr : cur->key.u.inline_buf;
                    const uint64_t kLen = cur->key.size;
                    const size_t cLen = (qLen < kLen)
                        ? static_cast<size_t>(qLen) : static_cast<size_t>(kLen);
                    pNode = cur;
                    const int cmp = memcmp(kData, qData, cLen);     /* L3405 */
                    int dir;
                    if (cmp == 0)
                        dir = (kLen < qLen) ? -1 : 1;               /* L3407-3411 */
                    else
                        dir = (cmp < 0) ? -1 : 1;                   /* L3418-3424 */
                    if (dir >= 0) {
                        goLeft = 1;                                 /* L3413 */
                        cand = cur;                                 /* L3415 */
                        cur = cur->left;                            /* L3414 */
                    } else {
                        goLeft = 0;                                 /* L3427 */
                        cur = cur->right;                           /* L3428 */
                    }
                } while (cur->isNil == '\0');                       /* L3431 */
            }

            if (cand->isNil != '\0' ||
                static_cast<char>(FUN_140439ee0(&accMap, fileIt, &cand->key)) != '\0') {
                if (accMap.size == 0x2aaaaaaaaaaaaaaULL)
                    FUN_14010ca90();                                /* L3435-3437, noreturn */
                EntryNode *newNode = reinterpret_cast<EntryNode *>(
                    FUN_140e361a4(0x60));                           /* L3441 */
                FUN_140293c50(&newNode->key, fileIt);               /* L3443 */
                memset(&newNode->value, 0, sizeof(newNode->value));
                newNode->value.capacity = 0xF;                      /* L3444-3448 */
                newNode->left = newNode->parent = newNode->right = accHead;
                newNode->color = 0;
                newNode->isNil = 0;                                 /* L3449-3452 */
                InsertHint hint = { pNode, goLeft };
                cand = treeInsertFixup(&accMap, &hint, newNode);    /* L3454 */
            }

            if (&cand->value != &fileContent) {                     /* L3456 */
                const char *cData = (fileContent.capacity > 0xF)
                    ? fileContent.u.heap_ptr : fileContent.u.inline_buf;
                FUN_140295800(&cand->value, cData, fileContent.size); /* L3461 */
            }
            freeMsvcStringHeapBlock(&fileContent);                  /* L3463-3472 */
        }

        /* Move accMap → outMap via fresh sentinel swap (src L3476-3572) */
        outMap->head_node = nullptr;
        outMap->size = 0;
        EntryNode *freshHead = reinterpret_cast<EntryNode *>(
            static_cast<uintptr_t>(allocEntry60BufferRaw(1)));      /* L3479: FUN_1404590d0 */
        freshHead->left = freshHead->parent = freshHead->right = freshHead;
        freshHead->color = 1;
        freshHead->isNil = 1;                                       /* L3480-3483 */
        outMap->head_node = accMap.head_node;                       /* L3484 */
        outMap->size = accMap.size;                                 /* L3486 */
        accMap.head_node = freshHead;                               /* L3487 */
        accMap.size = 0;                                            /* L3488 */

        freeStringVec(&dirFiles);                                   /* L3489-3516 */
        freeMountPairVec(&mountsVec);                               /* L3517-3559 */

        EntryNode *cur = reinterpret_cast<EntryNode *>(accMap.head_node)->parent;
        while (cur->isNil == '\0') {                                /* L3560-3569 */
            FUN_1403386c0(&accMap, &accMap, cur->right);
            EntryNode *nextLeft = cur->left;
            FUN_140339490(&cur->key);
            FUN_140e3676c(cur);
            cur = nextLeft;
        }
        FUN_140e3676c(accMap.head_node);                            /* L3571 */
        return outMap;
    }

    /* Not found in any persist mount (src L3245-3279) */
    if (mountsVec.begin != nullptr) {
        for (MountPair *it = reinterpret_cast<MountPair *>(mountsVec.begin),
                       *end = reinterpret_cast<MountPair *>(mountsVec.end);
             it != end; ++it) {
            FUN_1400f48a0(&it->path);                               /* L3248 */
            FUN_1400f48a0(&it->name);                               /* L3249 */
        }
        freeVectorBlock(mountsVec.begin,
            static_cast<uint64_t>(mountsVec.capEnd - mountsVec.begin) & ~0x3FULL);
    }

    /* QMessageLogger — AndroidDecryptFuchsiaTee.cpp:397 (0x18d), QtMsgType 2 */
    qWarning() << "Failed loading gatekeeper key files";            /* L3260-3267 */

    outMap->head_node = nullptr;
    outMap->size = 0;
    EntryNode *emptyHead = reinterpret_cast<EntryNode *>(
        static_cast<uintptr_t>(allocEntry60BufferRaw(1)));          /* L3270: FUN_1404590d0 */
    emptyHead->left = emptyHead->parent = emptyHead->right = emptyHead;
    emptyHead->color = 1;
    emptyHead->isNil = 1;                                           /* L3271-3274 */
    outMap->head_node = emptyHead;                                  /* L3275 */

    FUN_1403386c0(&accMap, &accMap, accHead->parent);               /* L3276 */
    FUN_140e3676c(accMap.head_node);                                /* L3278 */
    return outMap;
}

/* ============================================================================
 * [VA: 0x14045be40 | MOBILeditForensic.exe.c:722795 | FUN_14045be40]
 * Reconstructed: qunlocking::CFuchsiaKeymaster_getVec30Copy (INFERRED — copy
 *   vec30 member at self+0x28..+0x38 into outVec<Entry30>; vtable accessor)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * ============================================================================ */
VectorHeader *CFuchsiaKeymaster_getVec30Copy(CFuchsiaKeymaster *self,
                                             VectorHeader *outVec)
{
    outVec->begin  = nullptr;                                       /* L3584 */
    outVec->end    = nullptr;                                       /* L3585 */
    outVec->capEnd = nullptr;                                       /* L3586 */
    const uint64_t count = static_cast<uint64_t>(
        self->vec30.end - self->vec30.begin) / 0x30;                /* L3587 */
    if (count != 0) {                                               /* L3588 */
        if (0x555555555555555ULL < count)
            throwVectorTooLong30();                                 /* L3589-3591, noreturn */
        allocEntry30Buffer(outVec, count);                          /* L3593: FUN_140458c00 */
        Entry30 *dst = reinterpret_cast<Entry30 *>(outVec->begin);
        const Entry30 *srcEnd =
            reinterpret_cast<const Entry30 *>(self->vec30.end);
        for (const Entry30 *src =
                 reinterpret_cast<const Entry30 *>(self->vec30.begin);
             src != srcEnd; ++src, ++dst) {                         /* L3596-3601 */
            dst->code = src->code;
            FUN_140293c50(&dst->text, &src->text);
            dst->flag = src->flag;
        }
        outVec->end = reinterpret_cast<char *>(dst);                /* L3602 */
    }
    return outVec;                                                  /* L3604 */
}

/* ============================================================================
 * [VA: 0x14045bf20 | MOBILeditForensic.exe.c:722828 | FUN_14045bf20]
 * Reconstructed: qunlocking::decryptOpteeSecureStorageFile (INFERRED — parse
 *   0x4000-byte OP-TEE REE-FS meta-encrypted file: dual meta_header @+0x00/+0x44
 *   selected by counter, dual block_meta @+0x1000/+0x1042 selected by counter&1,
 *   data block @+0x2000/+0x3000 selected by block toggle&1, unwrap FEK via
 *   FUN_14048b470, derive AAD via FUN_140388140, AES-GCM decrypt via FUN_1405db0c0)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * ============================================================================ */
MsvcStdString *decryptOpteeSecureStorageFile(MsvcStdString *outPlain,
                                             MsvcStdString *encBlob,
                                             MsvcStdString *tskKey)
{
    if (encBlob->size != 0x4000) {                                  /* L3703 */
        memset(outPlain, 0, sizeof(*outPlain));
        outPlain->capacity = 0xF;                                   /* L4024-4028 */
        return outPlain;
    }

    const char *raw = (encBlob->capacity > 0xF)
        ? encBlob->u.heap_ptr : encBlob->u.inline_buf;              /* L3704-3717 */

    /* Dual meta-header @+0x00 and @+0x44 (0x44 B each):
     *   [+0x00..+0x1F] encrypted_key/meta[32], [+0x20..+0x2F] enc_fek[16],
     *   [+0x30..+0x3F] extra[16], [+0x40..+0x43] counter u32. */
    const uint32_t counter0 = *reinterpret_cast<const uint32_t *>(raw + 0x40); /* L3713/3726 */
    const uint32_t counter1 = *reinterpret_cast<const uint32_t *>(raw + 0x84); /* L3736 */

    const char *activeFek16;
    uint32_t activeCounter;
    if (counter1 < counter0) {                                      /* L3738 */
        activeFek16   = raw + 0x20;                                 /* local_b8 */
        activeCounter = counter0;
    } else {
        activeFek16   = raw + 0x64;                                 /* local_74 */
        activeCounter = counter1;
    }
    const uint64_t metaSlot   = static_cast<uint64_t>(activeCounter & 1U); /* L3745 */
    const uint64_t metaOffset = metaSlot * 0x42ULL;                 /* L3746 */

    /* Dual block-meta @+0x1000 and @+0x1042 (0x42 B each):
     *   +0x20..+0x2F iv[16], +0x30..+0x3F tag[16], +0x40..+0x41 toggle u16. */
    const char *blockMetaBase = raw + 0x1000 + metaOffset;          /* L3748-3807 */
    const char *iv16          = blockMetaBase + 0x20;               /* &local_168 + lVar13 */
    const char *tag16         = blockMetaBase + 0x30;               /* &local_158 + lVar13 */
    const uint16_t toggle     = *reinterpret_cast<const uint16_t *>(blockMetaBase + 0x40);

    /* Data block 0x1000 B: slot 0 @+0x2000 (qword+0x400), slot 1 @+0x3000 (qword+0x600) */
    const char *cipherBlock = raw + ((toggle & 1U) ? 0x3000 : 0x2000); /* L3808-3810 */

    /* Unwrap 16-byte FEK with TSK (src L3811-3836) */
    MsvcStdString encFekStr;                                        /* local_270 */
    FUN_14041fba0(&encFekStr, activeFek16, activeFek16 + 0x10, 0x10);
    MsvcStdString unwrappedFek;                                     /* local_f8..e0 */
    FUN_14048b470(&unwrappedFek, &encFekStr, tskKey);               /* L3823 */
    freeMsvcStringHeapBlock(&encFekStr);                            /* L3824-3833 */
    clearString(&encFekStr);                                        /* L3834-3836 */

    /* Derive AAD = FUN_140388140(encFek16, iv16) (src L3837-3866) */
    MsvcStdString ivForAad;                                         /* local_1a8..190 */
    FUN_14041fba0(&ivForAad, iv16, iv16 + 0x10, 0x10);              /* L3847 */
    MsvcStdString fekForAad;                                        /* local_1c8..1b0 */
    FUN_14041fba0(&fekForAad, activeFek16, activeFek16 + 0x10, 0x10);/* L3860 */
    MsvcStdString aadStr;                                           /* local_1f0..1d8 */
    FUN_140388140(&aadStr, nullptr, &fekForAad, &ivForAad);         /* L3862 */
    const char *aadPtr = (aadStr.capacity > 0xF)
        ? aadStr.u.heap_ptr : aadStr.u.inline_buf;                  /* L3863-3866 */

    /* Prepare tag, iv, cipher MsvcStdStrings (src L3867-3924) */
    MsvcStdString tagStr;                                           /* local_210..1f8 */
    FUN_14041fba0(&tagStr, tag16, tag16 + 0x10, 0x10);              /* L3877 */
    const char *tagPtr = (tagStr.capacity > 0xF)
        ? tagStr.u.heap_ptr : tagStr.u.inline_buf;

    MsvcStdString ivStr;                                            /* local_230..218 */
    FUN_14041fba0(&ivStr, iv16, iv16 + 0x10, 0x10);                 /* L3895 */
    const char *ivPtr = (ivStr.capacity > 0xF)
        ? ivStr.u.heap_ptr : ivStr.u.inline_buf;

    const char *fekPtr = (unwrappedFek.capacity > 0xF)
        ? unwrappedFek.u.heap_ptr : unwrappedFek.u.inline_buf;      /* L3903-3906 */

    MsvcStdString cipherStr;                                        /* local_250..238 */
    FUN_14041fba0(&cipherStr, cipherBlock, cipherBlock + 0x1000, 0x1000); /* L3918 */
    const char *cipherPtr = (cipherStr.capacity > 0xF)
        ? cipherStr.u.heap_ptr : cipherStr.u.inline_buf;

    /* Resize output & AES-GCM decrypt (src L3925-3938) */
    memset(outPlain, 0, sizeof(*outPlain));
    outPlain->capacity = 0xF;                                       /* L3925-3929 */
    FUN_1403d2fd0(outPlain, cipherStr.size, '\0');                  /* L3930 */
    char *outBuf = (outPlain->capacity > 0xF)
        ? outPlain->u.heap_ptr : outPlain->u.inline_buf;            /* L3931-3934 */
    const uint64_t plainLen = FUN_1405db0c0(
        0,
        cipherPtr, cipherStr.size,
        fekPtr, unwrappedFek.size,
        outBuf, outPlain->size,
        ivPtr, ivStr.size,
        tagPtr, tagStr.size,
        aadPtr, aadStr.size);                                       /* L3935-3937 */
    FUN_1403d2fd0(outPlain, plainLen, '\0');                        /* L3938 */

    /* Cleanup 7 local strings (src L3939-4021) */
    freeMsvcStringHeapBlock(&cipherStr);
    clearString(&cipherStr);
    freeMsvcStringHeapBlock(&ivStr);
    clearString(&ivStr);
    freeMsvcStringHeapBlock(&tagStr);
    clearString(&tagStr);
    freeMsvcStringHeapBlock(&aadStr);
    clearString(&aadStr);
    freeMsvcStringHeapBlock(&fekForAad);
    freeMsvcStringHeapBlock(&ivForAad);
    freeMsvcStringHeapBlock(&unwrappedFek);
    return outPlain;                                                /* L4030 */
}

/* ============================================================================
 * [VA: 0x14045c760 | MOBILeditForensic.exe.c:723255 | FUN_14045c760]
 * Reconstructed: qunlocking::scalarDeletingDtorThunk4 (INFERRED — vtable
 *   scalar-deleting-destructor thunk: if (flag & 1) delete(ptr); return ptr)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * ============================================================================ */
void *scalarDeletingDtorThunk4(void *ptr, uint64_t flag)
{
    if ((flag & 1) != 0)
        FUN_140e3676c(ptr);
    return ptr;
}

/* ============================================================================
 * [VA: 0x14045c790 | MOBILeditForensic.exe.c:723266 | FUN_14045c790]
 * Reconstructed: qunlocking::scalarDeletingDtorThunk5 (INFERRED — vtable thunk)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * ============================================================================ */
void *scalarDeletingDtorThunk5(void *ptr, uint64_t flag)
{
    if ((flag & 1) != 0)
        FUN_140e3676c(ptr);
    return ptr;
}

/* ============================================================================
 * [VA: 0x14045c7c0 | MOBILeditForensic.exe.c:723277 | FUN_14045c7c0]
 * Reconstructed: qunlocking::scalarDeletingDtorThunk6 (INFERRED — vtable thunk)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * ============================================================================ */
void *scalarDeletingDtorThunk6(void *ptr, uint64_t flag)
{
    if ((flag & 1) != 0)
        FUN_140e3676c(ptr);
    return ptr;
}

/* ============================================================================
 * [VA: 0x14045c7f0 | MOBILeditForensic.exe.c:723288 | FUN_14045c7f0]
 * Reconstructed: qunlocking::scalarDeletingDtorThunk7 (INFERRED — vtable thunk)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * ============================================================================ */
void *scalarDeletingDtorThunk7(void *ptr, uint64_t flag)
{
    if ((flag & 1) != 0)
        FUN_140e3676c(ptr);
    return ptr;
}

/* ============================================================================
 * [VA: 0x14045c820 | MOBILeditForensic.exe.c:723299 | FUN_14045c820]
 * Reconstructed: qunlocking::scalarDeletingDtorThunk8 (INFERRED — vtable thunk)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * ============================================================================ */
void *scalarDeletingDtorThunk8(void *ptr, uint64_t flag)
{
    if ((flag & 1) != 0)
        FUN_140e3676c(ptr);
    return ptr;
}

/* ============================================================================
 * [VA: 0x14045c850 | MOBILeditForensic.exe.c:723310 | FUN_14045c850]
 * Reconstructed: qunlocking::scalarDeletingDtorThunk9 (INFERRED — vtable thunk)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * ============================================================================ */
void *scalarDeletingDtorThunk9(void *ptr, uint64_t flag)
{
    if ((flag & 1) != 0)
        FUN_140e3676c(ptr);
    return ptr;
}

/* ============================================================================
 * [VA: 0x14045c880 | MOBILeditForensic.exe.c:723321 | FUN_14045c880]
 * Reconstructed: qunlocking::scalarDeletingDtorThunk10 (INFERRED — vtable thunk)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * ============================================================================ */
void *scalarDeletingDtorThunk10(void *ptr, uint64_t flag)
{
    if ((flag & 1) != 0)
        FUN_140e3676c(ptr);
    return ptr;
}

/* ============================================================================
 * [VA: 0x14045c8b0 | MOBILeditForensic.exe.c:723332 | FUN_14045c8b0]
 * Reconstructed: qunlocking::scalarDeletingDtorThunk11 (INFERRED — vtable thunk)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * ============================================================================ */
void *scalarDeletingDtorThunk11(void *ptr, uint64_t flag)
{
    if ((flag & 1) != 0)
        FUN_140e3676c(ptr);
    return ptr;
}

/* ============================================================================
 * [VA: 0x14045c8e0 | MOBILeditForensic.exe.c:723343 | FUN_14045c8e0]
 * Reconstructed: qunlocking::scalarDeletingDtorThunk12 (INFERRED — vtable thunk)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * ============================================================================ */
void *scalarDeletingDtorThunk12(void *ptr, uint64_t flag)
{
    if ((flag & 1) != 0)
        FUN_140e3676c(ptr);
    return ptr;
}

/* ============================================================================
 * [VA: 0x14045c910 | MOBILeditForensic.exe.c:723354 | FUN_14045c910]
 * Reconstructed: qunlocking::scalarDeletingDtorThunk13 (INFERRED — vtable thunk)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * ============================================================================ */
void *scalarDeletingDtorThunk13(void *ptr, uint64_t flag)
{
    if ((flag & 1) != 0)
        FUN_140e3676c(ptr);
    return ptr;
}

/* ============================================================================
 * [VA: 0x14045c940 | MOBILeditForensic.exe.c:723365 | FUN_14045c940]
 * Reconstructed: qunlocking::fuchsiaDispatchOpMode2 (INFERRED — forward call
 *   to FUN_14045d330(self[2], out, self, in, param4, mode=2))
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * ============================================================================ */
QByteArray *fuchsiaDispatchOpMode2(longlong *self,
                                   QByteArray *out,
                                   QByteArray *in,
                                   int param4)
{
    FUN_14045d330(self[2], out, self, in, param4, 2);               /* L4137 */
    return out;                                                     /* L4138 */
}

/* ============================================================================
 * [VA: 0x14045c970 | MOBILeditForensic.exe.c:723374 | FUN_14045c970]
 * Reconstructed: qunlocking::fuchsiaDispatchOpMode0 (INFERRED — forward call
 *   to FUN_14045d330(self[2], out, self, in, param4, mode=0))
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * ============================================================================ */
QByteArray *fuchsiaDispatchOpMode0(longlong *self,
                                   QByteArray *out,
                                   QByteArray *in,
                                   int param4)
{
    FUN_14045d330(self[2], out, self, in, param4, 0);               /* L4145 */
    return out;                                                     /* L4146 */
}

/* ============================================================================
 * [VA: 0x14045c9a0 | MOBILeditForensic.exe.c:723383 | FUN_14045c9a0]
 * Reconstructed: qunlocking::fuchsiaCopyEntry30FromHandle10 (INFERRED — read
 *   inner pointer *(self+0x10) and copy Entry30 at +0x68..+0x90 into out)
 * Original unit: AndroidDecryptFuchsiaTee.cpp
 * ============================================================================ */
Entry30 *fuchsiaCopyEntry30FromHandle10(longlong self, Entry30 *out)
{
    const char *inner = *reinterpret_cast<const char *const *>(self + 0x10); /* L4155 */
    out->code = *reinterpret_cast<const int32_t *>(inner + 0x68);   /* L4156 */
    FUN_140293c50(&out->text, inner + 0x70);                        /* L4157 */
    out->flag = *reinterpret_cast<const char *>(inner + 0x90);      /* L4158 */
    return out;                                                     /* L4159 */
}

} // namespace qunlocking
