/*
 * AndroidDecryptTeegrisTee.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\AndroidDecryptTeegrisTee.cpp
 * Nguồn tái tạo: ../src/04_tee_samsung_teegris_kinibi_mdfpp.c — 14 khối marker
 *   (VA 0x140463850..0x1404648f0; đơn vị xác định qua literal QMessageLogger
 *   "…\qunlocking\AndroidDecryptTeegrisTee.cpp" src 1001/1032/1359/1455/1490
 *   + dải VA contiguous = range 2 "0x140463850..0x140464920" của header file 04).
 * Subsystem: Samsung Exynos Teegris TEE — tzGetKeyEx + KEYMST + MDFPP:
 *   CAndroidDecryptTeegrisTee + trustlet nội tử duy nhất
 *   CAndroidDecryptTeegrisMdfppKeymaster (UUID 00000000-0000-0000-0000-4b45594d5354
 *   = "KEYMST"). Zone C (64590..64860, src 1571..1739) nằm trong range 2 →
 *   gán Teegris (INFERRED; callers ở file 03, ext decl TrustedCoreTee.cpp:85-101).
 * Style: xem STYLE_GUIDE.md. QtMsgType: 2 = qWarning, 3 = qCritical.
 * Bằng chứng layout: android_decrypt_tee.h (vft slots; TEEGRIS sizeof 0xA0 B),
 *   ctor file 02 FUN_1403e9960 @853-928 (*param_1 = vftable; FUN_1403e95b0
 *   (+0x58, 2, empty, 0) = material rỗng; QByteArray ctor @+0x88), vector push
 *   helper FUN_140457240 (list@+0x28, file 07), ext decls Zone C file 03.
 */

#include "qunlocking/android_decrypt_tee.h"

#include <stdint.h>
#include <string.h>

/* ---- ext khai báo (hàm ngoài tệp carved — MSVC CRT / Qt5 / OpenSSL) ---- */

void _invalid_parameter_noinfo_noreturn(void);   /* ext: MSVC noreturn assert */
void *FUN_140e361a4(size_t size);                /* ext: operator new thunk */
void  thunk_FUN_140e3676c(void *block);          /* ext: operator delete thunk */

void  FUN_140293c50(void *dst, const void *src); /* ext: MsvcString copy-assign */
void  FUN_1400ff800(MsvcStdString *out, const void *data, size_t len);
                                                 /* ext: MsvcString ctor (ptr,len) */
void  FUN_14030e920(MsvcStdString *dst, MsvcStdString *src);
                                                 /* ext: MsvcString assign (465a0) */
void  FUN_1403d2fd0(MsvcStdString *str, uint64_t n, char ch);
                                                 /* ext: MsvcString resize(n,ch) */
void  FUN_140457240(longlong *obj, longlong *slot);
                                                 /* ext: vector push_back list@+0x28 (file 07) */
uint32_t FUN_140416ba0(void *platformB);          /* ext: size/handle (def file 01) */
QVariant *FUN_140415a30(void *platformB, QVariant *sretOut, uint requestType);
                                                 /* ext: QVariant requestType (4 = masterKey) */
void *FUN_14041b2b0(void *blobPlatformA, void *scratch, void *seedTagStr, void *arg4);
                                                 /* ext: seed/blob builder (UNKNOWN) */
QByteArray *FUN_140415bc0(QByteArray *sret, int n, void *seed);
                                                 /* ext: wrap seed → QByteArray (UNKNOWN) */
QByteArray *FUN_1405e0720(QByteArray *sret, QByteArray *key, QByteArray *blob);
                                                 /* ext: derive 16B block (UNKNOWN —
                                                  * call-site duy nhất 04:1208) */
longlong *FUN_1405db0c0(int count, const void *d3, uint64_t n3, const void *d4,
                       uint64_t n4, void *outData, uint64_t outSize,
                       const void *d5, uint64_t n5, const void *d6, uint64_t n6,
                       const void *d7, uint64_t n7);
                                                 /* ext: join/assemble span (precedent miui_password_cracker.h) */
QByteArray *FUN_140464930(longlong self, QByteArray *out, uint64_t totalBytes,
                         const QByteArray *salt, const QByteArray *extraSalt);
                                                 /* ext: CAndroidDecryptTrustedCoreTee::deriveKey
                                                  * (def file 03; TrustedCoreTee.cpp:247) */
extern const char DAT_141cf33f0[];               /* ext: default salt blob
                                                 * (xref duy nhất FUN_140463fd0:1315;
 *           INFERRED size 0x21 = 33 B — UNKNOWN nội dung) */

/* ext: Qt5 opaque + logger (provided by qt_ghidra_compat.h) */

/* ext: QByteArray static/idiom — Ghidra render QByteArray::fromRawData /
 * QByteArray::toRfc4122 / QByteArray::toStdString / QByteArray::fromStdString /
 * QByteArray::append / QByteArray::resize / QByteArray::data trên struct opaque
 * (precedent AndroidDecryptSoterTee.cpp:671-754, AndroidDecryptKinibiTee.cpp:368/478/494).
 * Ghidra `*(int*)(ba + 4)` / `*(int*)(*(longlong*)(ba) + 4)` = QArrayData.size
 * → viết `.size()` / `.isEmpty()`. */

/* ---- helper nội bộ ---- */
namespace {

/* ext: MSVC SSO heap-free — Ghidra idiom: if cap>0xF { p=data;
 *   if cap+1>0xFFF p=*(data-8) (block header); check 0x1f<dist → throw; delete p; } */
void freeMsvcStringHeap(char *data, uint64_t cap)
{
    if (cap > 0xF) {
        char *p = data;
        if (cap + 1 > 0xFFF) {
            p = *reinterpret_cast<char **>(data - 8);
            if (0x1F < static_cast<uint64_t>(
                          reinterpret_cast<char *>(data) - 8 - p))
                _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(p);
    }
}

/* ext: SSO-resolve MsvcString → {data, size} — Ghidra idiom lặp lại
 * (64220: resolve param_3/5/6/7 + derived tại 1447-1528). */
void ssoSpan(const MsvcStdString *s, const char **data, uint64_t *size)
{
    *data = (s->capacity > 0xF) ? s->u.heap_ptr : s->u.inline_buf;
    *size = s->size;
}

/* Ghidra 1271-1280 / 1343-1352 / 1394-1403 / 1474-1483: inline strlen
 * ("samsung_ta") — do/while từ -1 + clamp 0x10 + memcpy vào vùng đã zero.
 * INFERRED: reconstructions của 4 khối code identique. */
void copyTaTag(char *dst)
{
    size_t n = 0;
    memset(dst, 0, 16);                            /* Ghidra: local_*8 = 0 */
    while ("samsung_ta"[n] != '\0')                /* Ghidra: do/while -1 */
        ++n;
    if (0x10 < n)
        n = 0x10;
    memcpy(dst, "samsung_ta", n);
}

/* Ghidra SSO-reset idiom (64220:1497-1501/1530-1534/1562-1566):
 * {data = 0, size = 0, capacity = 0xF, byte0 = 0} — string rỗng inline. */
void msvcReset(MsvcStdString *s)
{
    s->u.heap_ptr = nullptr;                     /* Ghidra: param_2[0..1] = 0 */
    s->size = 0;                                /* Ghidra: param_2[2] = 0 */
    s->capacity = 0xF;                          /* Ghidra: param_2[3] = 0xf */
    s->u.inline_buf[0] = 0;                      /* Ghidra: *(byte*)param_2 = 0 */
}

} // namespace

namespace qunlocking {

/* ============================================================================
 * Layout INFERRED (offset Ghidra param_1 + vftable symbol file 02 + helper file 07):
 *
 * CAndroidDecryptTeegrisTee (0xA0 B — android_decrypt_tee.h TEEGRIS):
 *   +0x00 vft [CAndroidDecryptTee base: 0 dtor, 1 initialize, 2 transformFscryptKey,
 *         3 getGatekeeperHmacKey, 4 getAesKeyMaterial, 5 getRsaKeyMaterial,
 *         6 inspectKeymasterBlobInfo]
 *   +0x08 void* m_blobPlatform      (arg0 FUN_14041b2b0 @1016)
 *   +0x10 void* m_subMirror         (INFERRED: sub-object cùng layout — 63ed0 đọc
 *         material qua +0x10; 63f10/63fd0/64160/64220 dùng param_1[2] làm `this`
 *         cho writeDerivationBlob — cf. Kinibi m_gap10)
 *   +0x18 void* m_platformB         (FUN_140415a30/140416ba0 arg0 @993/1017/1445)
 *   +0x20 ??? (8 B UNKNOWN gap)
 *   +0x28 MsvcStdVectorBytes m_keymasterTrustlets  (push: FUN_140457240 @1138)
 *   +0x40 ??? (0x18 B UNKNOWN gap)
 *   +0x58 uint32 m_materialKind     (2 = empty, 0 = ROT string — ghi @1042/1081)
 *   +0x60 MsvcStdString m_materialKey (+0x70 size, +0x78 cap — move-assign @1081-1103)
 *   +0x78 ??? (8 B UNKNOWN gap)
 *   +0x80 uint8 m_materialHeap       (ghi @1103)
 *   +0x88 QByteArray m_masterKey      (ghi @995; đọc size @998/1208 — opaque)
 *   +0x90 ??? (0x10 B UNKNOWN — khớp sizeof 0xA0)
 *
 * Trustlet object (0x28 B — initialize alloc @1122-1138):
 *   +0x00 vft (CAndroidDecryptTeegrisMdfppKeymaster::vftable @1133),
 *   +0x08 byte live(=1) @1129, +0x10 owner (CAndroidDecryptTeegrisTee*) @1130,
 *   +0x18/+0x20 QUuid (2×u64) @1131/1132. vft[1] = getUuid(out) — FUN_140464590.
 * ============================================================================ */

/* OUT struct của getMaterialInfo/getMaterialInfoViaSub (Ghidra 63e90/63ed0):
 * {u32 kind@+0x00, pad@+0x04, MsvcStdString key@+0x08, pad, byte flag@+0x28}. */
struct TeegrisMaterialInfo {
    uint32_t     kind;      /* +0x00 (Ghidra: *(u32*)(this+0x58)) */
    uint32_t     pad04;     /* +0x04 */
    MsvcStdString key;      /* +0x08 (copy-assign từ this+0x60 — FUN_140293c50) */
    uint8_t      pad20[8];  /* +0x20 */
    uint8_t      flag;      /* +0x28 (Ghidra: *(byte*)(this+0x80)) */
};

/* Ghidra 1264-1265 / 1336-1337: span {data, size} — cặp local_50(data)/local_48(size)
 * của tag "KM QSEE HW Crypto Derived key" (0x1d = 29). INFERRED: std::string_view-like. */
struct TeegrisSpan {
    const char *data;      /* +0x00 (Ghidra: *(char**)param_4) */
    uint64_t    size;      /* +0x08 (Ghidra đọc *(int*)(param+1) → truncate int) */
};

/* Ghidra 1266-1281: blob 32B truyền cho writeDerivationBlob — {QUuid uuid@+0x00,
 * "samsung_ta"@+0x10 (10 byte + pad 0)}. INFERRED: Ghidra param_3 = QUuid*,
 * `(char*)(param_3 + 0x10)` @1180 = vùng ta (byte offset 0x10). */
struct TeegrisUuidBlob {
    QUuid  uuid;           /* +0x00 (16 B) */
    char   ta[16];         /* +0x10 — "samsung_ta" + pad */
};

class CAndroidDecryptTeegrisTee;

/* Trustlet base — INFERRED từ initialize() @1122-1138 (offsets +0x08/+0x10/+0x18)
 * và 63f10..64220 đọc owner qua param_1[2] (+0x10). vft[0] dtor, vft[1] getUuid
 * (64590). Lớp duy nhất: CAndroidDecryptTeegrisMdfppKeymaster (vftable symbol @1133). */
class CAndroidDecryptTeegrisTrustletBase {
public:
    virtual ~CAndroidDecryptTeegrisTrustletBase();
    virtual QUuid *getUuid(QUuid *out);
    uint8_t  live;      /* +0x08 (Ghidra: *(byte*)(obj+1) = 1 @1129) */
    void    *owner;     /* +0x10 = CAndroidDecryptTeegrisTee* (@1130) */
    uint64_t uuid0;     /* +0x18 (@1131) */
    uint64_t uuid1;     /* +0x20 (@1132) */
};

class CAndroidDecryptTeegrisMdfppKeymaster
    : public CAndroidDecryptTeegrisTrustletBase {
public:
    QUuid *getUuid(QUuid *out) override;         /* FUN_140464590 */
    QByteArray *deriveQseeHwCryptoKey(QByteArray *out, const TeegrisSpan *extra);
                                                 /* FUN_140463f10 (size 0x20) */
    QByteArray *deriveQseeHwCryptoKeyWithSalt(QByteArray *out, int kind,
                                              const MsvcStdString *salt);
                                                 /* FUN_140463fd0 */
    QByteArray *deriveQseeHwCryptoKeySized(QByteArray *out, const TeegrisSpan *extra,
                                           uint32_t size);
                                                 /* FUN_140464160 (size = param_4) */
    MsvcStdString *tzGetKeyEx(MsvcStdString *out, MsvcStdString *spanA,
                             const MsvcStdString *salt, MsvcStdString *spanC,
                             MsvcStdString *spanD, MsvcStdString *spanE);
                                                 /* FUN_140464220 */
};

class CAndroidDecryptTeegrisTee : public CAndroidDecryptTee {
public:
    void       *m_blobPlatform;    /* +0x08 */
    void       *m_subMirror;       /* +0x10 — INFERRED sub-object cùng layout */
    void       *m_platformB;       /* +0x18 */
    uint8_t     m_gap20[8];        /* +0x20 UNKNOWN */
    MsvcStdVectorBytes m_keymasterTrustlets;  /* +0x28 */
    uint8_t     m_gap40[0x18];     /* +0x40 UNKNOWN */
    uint32_t    m_materialKind;    /* +0x58 */
    uint32_t    m_materialPad;     /* +0x5C — pad (Ghidra: string tại +0x60) */
    MsvcStdString m_materialKey;   /* +0x60 */
    uint8_t     m_materialPad2[8]; /* +0x78..0x80 — UNKNOWN gap */
    uint8_t     m_materialHeap;    /* +0x80 */
    QByteArray  m_masterKey;       /* +0x88 — opaque */
    uint8_t     m_tail90[0x10];    /* +0x90 UNKNOWN — khớp sizeof 0xA0 */

    bool initialize(void *arg2, void *arg3, void *arg4);
    QByteArray *writeDerivationBlob(QByteArray *out, const TeegrisUuidBlob *uuidBlob,
                                    const TeegrisSpan *tagSpan,
                                    const TeegrisSpan *extraSpan, uint32_t size);
    TeegrisMaterialInfo *getMaterialInfo(TeegrisMaterialInfo *out);        /* 63e90 */
    TeegrisMaterialInfo *getMaterialInfoViaSub(TeegrisMaterialInfo *out); /* 63ed0 */
};

/* [VA: 0x140463850 | MOBILeditForensic.exe.c:728590 | FUN_140463850]
 * Reconstructed: qunlocking::CAndroidDecryptTeegrisTee::initialize (vft [1])
 * Original unit: AndroidDecryptTeegrisTee.cpp (literal QMessageLogger src 1000-1002/1031-1033)
 * Ghidra: src/04:946-1143. INFERRED: arg2/arg3 không dùng; arg4 → seed ctx
 *   (FUN_14041b2b0 arg3 @1016). requestType 4 = masterKey (cf. Kinibi 2/5).
 * UNKNOWN: nội dung seed builder FUN_14041b2b0 + wrap FUN_140415bc0.
 */
bool CAndroidDecryptTeegrisTee::initialize(void * /*arg2*/, void * /*arg3*/, void *arg4)
{
    QVariant qv;                                      /* Ghidra local_d8 */

    /* Ghidra 993-997: masterKey = platformB->request(4).toByteArray() → +0x88. */
    FUN_140415a30(m_platformB, &qv, 4);               /* Ghidra 993 */
    QByteArray masterKey = *QVariant::toByteArray(&qv); /* Ghidra 994 */
    (&qv)->~QVariant();                               /* Ghidra 997 */
    m_masterKey = masterKey;                          /* Ghidra 995 */

    /* Ghidra 998-1009: masterKey rỗng → logger + return false. */
    if (m_masterKey.size() == 0) {
        /* QMessageLogger — AndroidDecryptTeegrisTee.cpp:19 (QtMsgType 2) */
        qWarning() << "Failed obtaining TEEGRIS root encryption key";
        return false;                                 /* Ghidra 1008: & 0xff…ff00 */
    }

    /* Ghidra 1011-1018: seedTag "vbmeta" (0x6174656d6276 → bytes 76 62 6d 65
     * 74 61 00; size 6, SSO cap 0xF) → seed builder → ROT = wrap(seed). */
    MsvcStdString seedTag;
    seedTag.u.inline_buf[0] = 0;                      /* Ghidra 1011-1014 */
    seedTag.size = 6;
    seedTag.capacity = 0xF;
    memcpy(seedTag.u.inline_buf, "vbmeta", 7);        /* Ghidra 1015 */
    void *scratch = nullptr;                          /* Ghidra local_58 scratch */
    void *seed = FUN_14041b2b0(m_blobPlatform, scratch, &seedTag, arg4); /* 1016 */
    int rotLen = static_cast<int>(FUN_140416ba0(m_platformB)); /* Ghidra 1017 */
    QByteArray rotSeed =
        *FUN_140415bc0(nullptr, rotLen, seed);        /* Ghidra 1018 */

    /* Ghidra 1029-1038: ROT rỗng → logger (vẫn chạy tiếp, giống Kinibi). */
    if (rotSeed.size() == 0) {
        /* QMessageLogger — AndroidDecryptTeegrisTee.cpp:25 (QtMsgType 3) */
        qCritical() << "TEEGRIS ROT is empty";
    }

    /* Ghidra 1039-1121: material {kind, key, heapFlag} — rotSeed rỗng → kind 2
     * + string rỗng + flag 0; ngược lại kind 0 + toStdString(rotSeed) (move,
     * free heap cu) + flag 1; move-assign vào member @1081-1103. */
    if (rotSeed.size() == 0) {
        m_materialKind = 2;                           /* Ghidra 1042 */
        m_materialKey = MsvcStdString();              /* Ghidra 1044-1048 */
        m_materialKey.capacity = 0xF;
        m_materialHeap = 0;                          /* Ghidra 1048 */
    } else {
        MsvcStdString s = rotSeed.toStdString();     /* Ghidra 1055 */
        m_materialKind = 0;                           /* Ghidra 1076 */
        m_materialKey = s;                           /* move-assign Ghidra 1081-1103 */
        m_materialHeap = 1;                           /* Ghidra 1064/1103 */
    }

    /* Ghidra 1122-1138: trustlet KEYMST — new(0x28), live=1, owner=this,
     * uuid "00000000-0000-0000-0000-4b45594d5354", vft @1133, push list@+0x28. */
    CAndroidDecryptTeegrisMdfppKeymaster *t =
        static_cast<CAndroidDecryptTeegrisMdfppKeymaster *>(FUN_140e361a4(0x28));
    if (t != nullptr) {
        QUuid u("00000000-0000-0000-0000-4b45594d5354"); /* Ghidra 1125 */
        t->live = 1;                                 /* Ghidra 1129 */
        t->owner = this;                            /* Ghidra 1130 */
        t->uuid0 = u.data0;                         /* Ghidra 1131 */
        t->uuid1 = u.data1;                         /* Ghidra 1132 */
        /* *t = CAndroidDecryptTeegrisMdfppKeymaster::vftable (Ghidra 1133) */
    }
    longlong slot[2] = { reinterpret_cast<longlong>(t), 0 }; /* 1136-1137 */
    FUN_140457240(reinterpret_cast<longlong *>(this), slot); /* Ghidra 1138 */

    return true;                                     /* Ghidra 1140: CONCAT71(…,1) */
}

/* [VA: 0x140463c70 | MOBILeditForensic.exe.c:728791 | FUN_140463c70]
 * Reconstructed: qunlocking::CAndroidDecryptTeegrisTee::writeDerivationBlob
 * Original unit: AndroidDecryptTeegrisTee.cpp — được cả 4 trustlet method gọi
 *   với owner (param_1[2]) làm `this`: 63f10 @1281, 63fd0 @1353, 64160 @1404,
 *   64220 @1484. Không có caller nào trong file 04.
 * Ghidra: src/04:1146-1221. INFERRED: `<<0` @1174 = placeholder u32 block counter
 *   (patch @1206-1207); overload QDataStream::operator<< không recover được
 *   (Ghidra mờ) → int32/char theo bit-width.
 * UNKNOWN: FUN_1405e0720 (derive 16B block từ masterKey + serialized).
 */
QByteArray *CAndroidDecryptTeegrisTee::writeDerivationBlob(
    QByteArray *out, const TeegrisUuidBlob *uuidBlob,
    const TeegrisSpan *tagSpan, const TeegrisSpan *extraSpan, uint32_t size)
{
    QByteArray dev;                                  /* Ghidra local_68 */
    QDataStream ds(&dev, 2);                        /* Ghidra 1168 — WriteOnly */
    ds.setByteOrder(1);                             /* Ghidra 1170 — LittleEndian */

    /* Ghidra 1173: uuidRfc = QUuid::toRfc4122(uuidBlob) — sret local_70. */
    QByteArray uuidRfc = uuidBlob->uuid.toRfc4122();

    /* Ghidra 1174-1182: serialize tag / uuid RFC / "samsung_ta" / extra / size*8. */
    ds << 0;                                         /* Ghidra 1174 — placeholder */
    ds.writeRawData(tagSpan->data, static_cast<int>(tagSpan->size));   /* 1175 */
    ds << char(0);                                  /* Ghidra 1176 */
    ds.writeRawData(uuidRfc.data(), uuidRfc.size()); /* Ghidra 1177-1179 */
    ds.writeRawData(reinterpret_cast<const char *>(&uuidBlob->ta), 0x10); /* 1180 */
    ds.writeRawData(extraSpan->data, static_cast<int>(extraSpan->size));  /* 1181 */
    ds << static_cast<int>(size * 8);               /* Ghidra 1172/1182 */

    /* Ghidra 1183-1197: status Ok → serialized = copy(dev); ngược lại rỗng. */
    QByteArray serialized;
    if (ds.status() == 0)
        serialized = dev;                           /* Ghidra 1184-1188 */
    else
        serialized = QByteArray();                   /* Ghidra 1190-1192 */

    /* Ghidra 1198-1218: size < 4 → out rỗng; ngược lại derive `size>>4` block,
     * patch u32 đầu serialized = counter (1..blocks), append, resize(size). */
    if (serialized.size() < 4) {
        *out = QByteArray();                         /* Ghidra 1199 */
        return out;
    }
    QByteArray result;                              /* Ghidra local_res20 */
    uint32_t blocks = size >> 4;                    /* Ghidra 1203 */
    for (uint32_t counter = 1; counter <= blocks; ++counter) { /* Ghidra 1204-1213 */
        *reinterpret_cast<uint32_t *>(serialized.data()) = counter; /* 1206-1207 */
        QByteArray block;                           /* Ghidra &param_5 (sret) */
        QByteArray *blockPtr =
            FUN_1405e0720(&block, &m_masterKey, &serialized); /* Ghidra 1208-1209 */
        result.append(*blockPtr);                   /* Ghidra 1210 */
    }
    result.resize(size);                            /* Ghidra 1215 */
    *out = result;                                  /* Ghidra 1216 */
    return out;                                    /* Ghidra 1220 */
}

/* [VA: 0x140463e90 | MOBILeditForensic.exe.c:728870 | FUN_140463e90]
 * Reconstructed: qunlocking::CAndroidDecryptTeegrisTee::getMaterialInfo
 * Original unit: AndroidDecryptTeegrisTee.cpp (không caller trong src).
 * Ghidra: src/04:1224-1231. Mirror FUN_14045d4e0 (Kinibi getMaterialInfo).
 */
TeegrisMaterialInfo *CAndroidDecryptTeegrisTee::getMaterialInfo(TeegrisMaterialInfo *out)
{
    out->kind = m_materialKind;                      /* Ghidra 1227 (+0x58) */
    FUN_140293c50(&out->key, &m_materialKey);        /* Ghidra 1228 (+0x60) */
    out->flag = m_materialHeap;                       /* Ghidra 1229 (+0x80) */
    return out;
}

/* [VA: 0x140463ed0 | MOBILeditForensic.exe.c:728881 | FUN_140463ed0]
 * Reconstructed: qunlocking::CAndroidDecryptTeegrisTee::getMaterialInfoViaSub
 * Original unit: AndroidDecryptTeegrisTee.cpp (không caller trong src).
 * Ghidra: src/04:1234-1244. INFERRED: cùng logic getMaterialInfo nhưng đọc qua
 *   sub-object tại this+0x10 (m_subMirror — cf. Kinibi d520 + d560 dùng chính
 *   con trỏ này làm `this` cho derive).
 */
TeegrisMaterialInfo *
CAndroidDecryptTeegrisTee::getMaterialInfoViaSub(TeegrisMaterialInfo *out)
{
    CAndroidDecryptTeegrisTee *sub =
        static_cast<CAndroidDecryptTeegrisTee *>(m_subMirror); /* Ghidra 1239 */
    out->kind = sub->m_materialKind;                 /* Ghidra 1240 */
    FUN_140293c50(&out->key, &sub->m_materialKey);   /* Ghidra 1241 */
    out->flag = sub->m_materialHeap;                 /* Ghidra 1242 */
    return out;
}

/* [VA: 0x140463f10 | MOBILeditForensic.exe.c:728895 | FUN_140463f10]
 * Reconstructed: qunlocking::CAndroidDecryptTeegrisMdfppKeymaster::deriveQseeHwCryptoKey
 * Original unit: AndroidDecryptTeegrisTee.cpp — method trustlet KEYMST (param_1 =
 *   trustlet; param_1[2] = owner làm `this` cho writeDerivationBlob). Không caller
 *   trong src (gọi qua vft / file 05-06).
 * Ghidra: src/04:1247-1283. INFERRED: size cố định 0x20; extra = param_3 (span);
 *   tag "KM QSEE HW Crypto Derived key" (0x1d = 29); blob 32B = uuid + "samsung_ta".
 */
QByteArray *
CAndroidDecryptTeegrisMdfppKeymaster::deriveQseeHwCryptoKey(QByteArray *out,
                                                            const TeegrisSpan *extra)
{
    CAndroidDecryptTeegrisTee *tee =
        static_cast<CAndroidDecryptTeegrisTee *>(owner);   /* Ghidra 1263 */

    TeegrisSpan tagSpan;
    tagSpan.data = "KM QSEE HW Crypto Derived key";   /* Ghidra 1264 */
    tagSpan.size = 0x1d;                             /* Ghidra 1265 */
    TeegrisUuidBlob blob;                           /* Ghidra local_30..local_18 */
    QUuid uuidOut;                                  /* Ghidra local_38 (sret) */
    getUuid(&uuidOut);                             /* vft[1] — Ghidra 1266 */
    blob.uuid = uuidOut;                            /* Ghidra 1267-1268 */
    copyTaTag(blob.ta);                             /* Ghidra 1269-1280 */

    return tee->writeDerivationBlob(out, &blob, &tagSpan, extra, 0x20); /* 1281 */
}

/* [VA: 0x140463fd0 | MOBILeditForensic.exe.c:728935 | FUN_140463fd0]
 * Reconstructed: qunlocking::CAndroidDecryptTeegrisMdfppKeymaster::deriveQseeHwCryptoKeyWithSalt
 * Original unit: AndroidDecryptTeegrisTee.cpp — logger "tzGetKeyEx salt is too
 *   short than expected" src 1361 (line 0x81 = 129).
 * Ghidra: src/04:1286-1367. INFERRED: param_3 = selector salt —
 *   0: salt rỗng → data rỗng; salt khác rỗng → DAT_141cf33f0 (default 0x21 B),
 *      size = min(param_4->size, 0x21);
 *   1: salt nguyên văn (SSO-resolve, full size);
 *   khác → LAB_140464062 (logger + out rỗng).
 * UNKNOWN: nội dung DAT_141cf33f0.
 */
QByteArray *
CAndroidDecryptTeegrisMdfppKeymaster::deriveQseeHwCryptoKeyWithSalt(
    QByteArray *out, int kind, const MsvcStdString *salt)
{
    const char *saltData = nullptr;                 /* Ghidra local_58 */
    uint64_t saltSize = 0;                          /* Ghidra uStack_50 */
    uint64_t defaultCap = 0;                        /* Ghidra uVar4 */

    /* Ghidra 1304-1333: chọn salt theo kind. */
    if (kind == 0) {
        saltSize = salt->size;                      /* Ghidra 1308 */
        if (saltSize == 0) {
            /* Ghidra 1309-1313: SSO-resolve param_4 (size 0 → data rỗng). */
            saltData = (salt->capacity > 0xF) ? salt->u.heap_ptr
                                               : salt->u.inline_buf;
        } else {
            saltData = DAT_141cf33f0;               /* Ghidra 1315 — default salt */
            defaultCap = 0x21;                      /* Ghidra 1316 */
        }
        if (0x21 < saltSize)                        /* Ghidra 1318-1320 */
            saltSize = 0x21;
        if (defaultCap < saltSize)                  /* Ghidra 1322-1324 */
            saltSize = defaultCap;
    } else if (kind == 1) {
        /* Ghidra 1327-1332: salt nguyên văn (SSO-resolve + full size). */
        saltData = (salt->capacity > 0xF) ? salt->u.heap_ptr
                                           : salt->u.inline_buf;
        saltSize = salt->size;
    }
    /* kind ∉ {0,1} → Ghidra goto LAB_140464062; ở đây saltSize = 0 nên
     * điều kiện `3 < saltSize` cũng rơi vào logger. */

    /* Ghidra 1334-1355: cần size ≥ 4 mới derive 0x20 byte. */
    if (3 < saltSize) {
        CAndroidDecryptTeegrisTee *tee =
            static_cast<CAndroidDecryptTeegrisTee *>(owner);   /* Ghidra 1335 */
        TeegrisSpan tagSpan;
        tagSpan.data = "KM QSEE HW Crypto Derived key"; /* Ghidra 1336 */
        tagSpan.size = 0x1d;                      /* Ghidra 1337 */
        TeegrisUuidBlob blob;                      /* Ghidra local_28..local_10 */
        QUuid uuidOut;                             /* Ghidra local_38 (sret) */
        getUuid(&uuidOut);                        /* vft[1] — Ghidra 1338 */
        blob.uuid = uuidOut;                       /* Ghidra 1339-1340 */
        copyTaTag(blob.ta);                        /* Ghidra 1341-1352 */
        TeegrisSpan saltSpan;
        saltSpan.data = saltData;
        saltSpan.size = saltSize;
        return tee->writeDerivationBlob(out, &blob, &tagSpan, &saltSpan, 0x20);
    }

    /* Ghidra 1356-1366 (LAB_140464062): logger + out rỗng. */
    /* QMessageLogger — AndroidDecryptTeegrisTee.cpp:129 (QtMsgType 2) */
    qWarning() << "tzGetKeyEx salt is too short than expected";
    *out = QByteArray();                           /* Ghidra 1365 */
    return out;
}

/* [VA: 0x140464160 | MOBILeditForensic.exe.c:729020 | FUN_140464160]
 * Reconstructed: qunlocking::CAndroidDecryptTeegrisMdfppKeymaster::deriveQseeHwCryptoKeySized
 * Original unit: AndroidDecryptTeegrisTee.cpp — biến thể của FUN_140463f10 với
 *   size = param_4 (variable) thay vì 0x20 cố định.
 * Ghidra: src/04:1370-1406 (verbatim FUN_140463f10, chỉ khác arg size @1404).
 */
QByteArray *
CAndroidDecryptTeegrisMdfppKeymaster::deriveQseeHwCryptoKeySized(
    QByteArray *out, const TeegrisSpan *extra, uint32_t size)
{
    CAndroidDecryptTeegrisTee *tee =
        static_cast<CAndroidDecryptTeegrisTee *>(owner);   /* Ghidra 1386 */

    TeegrisSpan tagSpan;
    tagSpan.data = "KM QSEE HW Crypto Derived key";   /* Ghidra 1387 */
    tagSpan.size = 0x1d;                             /* Ghidra 1388 */
    TeegrisUuidBlob blob;                           /* Ghidra local_30..local_18 */
    QUuid uuidOut;                                  /* Ghidra local_40 (sret) */
    getUuid(&uuidOut);                             /* vft[1] — Ghidra 1389 */
    blob.uuid = uuidOut;                            /* Ghidra 1390-1391 */
    copyTaTag(blob.ta);                             /* Ghidra 1392-1403 */

    return tee->writeDerivationBlob(out, &blob, &tagSpan, extra, size); /* 1404 */
}

/* [VA: 0x140464220 | MOBILeditForensic.exe.c:729060 | FUN_140464220]
 * Reconstructed: qunlocking::CAndroidDecryptTeegrisMdfppKeymaster::tzGetKeyEx
 * Original unit: AndroidDecryptTeegrisTee.cpp — 2 logger: "tzGetKeyEx salt is
 *   too short than expected" src 1457 (0x81) + "TEEGRIS tzGetKeyEx failed"
 *   src 1492 (0x67 = 103).
 * Ghidra: src/04:1409-1569. INFERRED: param_2 = out (MsvcStdString), param_3 =
 *   spanA, param_4 = salt, param_5 = spanC, param_6 = spanD, param_7 = spanE;
 *   thứ tự join = [spanA, derived, spanC, spanE, spanD] (khớp Kinibi d560
 *   508-517); out pre-resize theo size spanA (1530-1536).
 * UNKNOWN: FUN_140416ba0(owner+0x18) == 2 (1445-1446) = điều kiện "hw ready".
 * Artifact: local_a0 = local_res8 | 0x10 @1535 = dead store (slot reuse);
 *   local_res8 giữ status 2/0xe @1463/1485 rồi bị alias bởi QMessageLogger.
 */
MsvcStdString *
CAndroidDecryptTeegrisMdfppKeymaster::tzGetKeyEx(MsvcStdString *out,
                                                 MsvcStdString *spanA,
                                                 const MsvcStdString *salt,
                                                 MsvcStdString *spanC,
                                                 MsvcStdString *spanD,
                                                 MsvcStdString *spanE)
{
    QByteArray derived;                             /* Ghidra local_a8 */
    int status = 0;                                 /* Ghidra local_res8 */

    /* Ghidra 1443-1446: chỉ tiếp tục nếu FUN_140416ba0(owner->platformB) == 2. */
    if (static_cast<int>(FUN_140416ba0(
            static_cast<CAndroidDecryptTeegrisTee *>(owner)->m_platformB)) != 2) {
        msvcReset(out);                            /* Ghidra 1562-1566 */
        return out;                                 /* Ghidra 1568 */
    }

    /* Ghidra 1447-1451: SSO-resolve salt (param_4). */
    const char *saltData;
    uint64_t saltSize;
    ssoSpan(salt, &saltData, &saltSize);

    /* Ghidra 1452-1486: salt < 4 → logger 0x81 + derived rỗng (status 2);
     * ngược lại build blob + writeDerivationBlob(size 0x20) → derived (status 0xe). */
    if (saltSize < 4) {
        /* QMessageLogger — AndroidDecryptTeegrisTee.cpp:129 (QtMsgType 2) */
        qWarning() << "tzGetKeyEx salt is too short than expected";
        derived = QByteArray();                      /* Ghidra 1462 */
        status = 2;                                  /* Ghidra 1463 */
    } else {
        CAndroidDecryptTeegrisTee *tee =
            static_cast<CAndroidDecryptTeegrisTee *>(owner);   /* Ghidra 1466 */
        TeegrisSpan tagSpan;
        tagSpan.data = "KM QSEE HW Crypto Derived key"; /* Ghidra 1467 */
        tagSpan.size = 0x1d;                        /* Ghidra 1468 */
        TeegrisUuidBlob blob;                        /* Ghidra local_78..local_50 */
        QUuid uuidOut;                              /* Ghidra local_50 (sret) */
        getUuid(&uuidOut);                          /* vft[1] — Ghidra 1469 */
        blob.uuid = uuidOut;                        /* Ghidra 1470-1471 */
        copyTaTag(blob.ta);                          /* Ghidra 1472-1483 */
        TeegrisSpan saltSpan;
        saltSpan.data = saltData;                     /* Ghidra local_88 */
        saltSpan.size = saltSize;                    /* Ghidra local_80 */
        tee->writeDerivationBlob(&derived, &blob, &tagSpan, &saltSpan, 0x20);
        status = 0xe;                               /* Ghidra 1485 */
    }

    /* Ghidra 1487-1502: derived rỗng → logger 0x67 + out rỗng. */
    if (derived.size() == 0) {
        /* QMessageLogger — AndroidDecryptTeegrisTee.cpp:103 (QtMsgType 2) */
        qWarning() << "TEEGRIS tzGetKeyEx failed";
        msvcReset(out);                            /* Ghidra 1497-1501 */
        return out;                                 /* Ghidra 1568 */
    }

    /* Ghidra 1504-1529: SSO-resolve spanD (param_6), spanE (param_7),
     * spanC (param_5), spanA (param_3); derived → QByteArray::toStdString. */
    const char *spanDData; uint64_t spanDSize;
    ssoSpan(spanD, &spanDData, &spanDSize);
    const char *spanEData; uint64_t spanESize;
    ssoSpan(spanE, &spanEData, &spanESize);
    const char *spanCData; uint64_t spanCSize;
    ssoSpan(spanC, &spanCData, &spanCSize);
    MsvcStdString derivedStr = derived.toStdString(); /* Ghidra 1519 */
    const char *derivedData; uint64_t derivedSize;
    ssoSpan(&derivedStr, &derivedData, &derivedSize);
    const char *spanAData; uint64_t spanASize;
    ssoSpan(spanA, &spanAData, &spanASize);

    /* Ghidra 1530-1540: out = "" (SSO reset) → resize(spanA.size, '\0');
     * outData = data của out; @1535 local_a0 = status | 0x10 (dead store). */
    msvcReset(out);
    FUN_1403d2fd0(out, spanASize, '\0');            /* Ghidra 1536 */
    char *outData = (out->capacity > 0xF) ? out->u.heap_ptr : out->u.inline_buf;
    (void)status;                                  /* Ghidra 1535 — dead store */

    /* Ghidra 1541-1544: join [spanA, derived, spanC, spanE, spanD] → out;
     * kết quả trả về dùng làm độ dài (Ghidra ép undefined8* → ulonglong). */
    uint64_t joined = static_cast<uint64_t>(reinterpret_cast<uintptr_t>(
        FUN_1405db0c0(0, spanAData, spanASize,
                      derivedData, derivedSize,
                      outData, out->size,
                      spanCData, spanCSize,
                      spanEData, spanESize,
                      spanDData, spanDSize)));
    FUN_1403d2fd0(out, joined, '\0');               /* Ghidra 1544 */

    /* Ghidra 1545-1557: giải phóng heap derivedStr (SSO free idiom) + reset.
     * Ghidra alias vùng stack local_78/uStack_60/local_68 của derivedStr. */
    if (derivedStr.capacity > 0xF)
        freeMsvcStringHeap(derivedStr.u.heap_ptr, derivedStr.capacity);
    msvcReset(&derivedStr);
    return out;                                    /* Ghidra 1568 */
}

/* [VA: 0x140464590 | MOBILeditForensic.exe.c:729224 | FUN_140464590]
 * Reconstructed: qunlocking::CAndroidDecryptTeegrisMdfppKeymaster::getUuid (vft [1])
 * Original unit: AndroidDecryptTeegrisTee.cpp — Zone C (0x1404645xx) nhưng là
 *   vft[1] của trustlet KEYMST: được vcall từ 63f10 @1266, 63fd0 @1338,
 *   64160 @1389, 64220 @1469. Không caller trực tiếp trong src.
 * Ghidra: src/04:1572-1581. Verbatim pattern FUN_14045d790 (Kinibi getUuid):
 *   copy uuid +0x18/+0x20 → out, trả out.
 */
QUuid *CAndroidDecryptTeegrisMdfppKeymaster::getUuid(QUuid *out)
{
    out->data0 = uuid0;    /* Ghidra 1577-1579 */
    out->data1 = uuid1;
    return out;
}

} // namespace qunlocking

/* ============================================================================
 * ZONE C — helper dùng chung (src 1583..1738, VA 0x1404645a0..0x1404648f0).
 * Định nghĩa ở GLOBAL SCOPE khớp ext decl AndroidDecryptTrustedCoreTee.cpp:85-101
 * (cùng symbol; caller ở file 03 gọi từ trong namespace qunlocking → unqualified
 * lookup thấy decl global). FUN_140464860 không có ext decl ở file 03 → đặt
 * cùng block, tên INFERRED.
 * ============================================================================ */

/* Forward decl cho FUN_140464690 → FUN_140464750 */
void FUN_140464750(longlong *p);

/* [VA: 0x1404645a0 | MOBILeditForensic.exe.c:729237 | FUN_1404645a0]
 * Reconstructed: qunlocking::FUN_1404645a0 (cursor read — ext decl
 *   AndroidDecryptTrustedCoreTee.cpp:90-93 "đọc n byte tại *cursor vào out,
 *   advance cursor, trả bool đủ chỗ"; callers 03_tee:910/936 đọc iv 0x10).
 * Original unit: AndroidDecryptTeegrisTee.cpp (Zone C).
 * Ghidra: src/04:1584-1624. INFERRED: return bit0 idiom — nhánh lỗi
 *   `uVar1 & 0xffffffffffffff00` (1598) → false; nhánh đúng `CONCAT71(…,1)`
 *   (1623) → true. FUN_14030e920 trả về (plVar2) chỉ dùng cho bit0 → bỏ.
 */
char FUN_1404645a0(longlong *cursor, longlong end, MsvcStdString *out,
                   uint64_t n)
{
    const char *data = reinterpret_cast<const char *>(*cursor);  /* Ghidra 1595 */
    longlong remaining = end - reinterpret_cast<longlong>(data);  /* Ghidra 1596 */
    if (remaining < 0 || static_cast<ulonglong>(remaining) < n)    /* Ghidra 1597 */
        return 0;                            /* Ghidra 1598: & 0xff…ff00 → false */

    MsvcStdString tmp;                       /* Ghidra local_28..uStack_10 */
    if (n == 0) {
        tmp.u.heap_ptr = nullptr;            /* Ghidra 1604-1607: SSO empty */
        tmp.size = 0;
        tmp.capacity = 0xF;
    } else {
        FUN_1400ff800(&tmp, data, n);        /* Ghidra 1609: string(ptr,len) */
    }
    FUN_14030e920(out, &tmp);                /* Ghidra 1611: *out = tmp */
    if (tmp.capacity > 0xF)                  /* Ghidra 1612-1621: free heap tmp */
        freeMsvcStringHeap(tmp.u.heap_ptr, tmp.capacity);
    *cursor = *cursor + static_cast<longlong>(n);   /* Ghidra 1622: advance */
    return 1;                                /* Ghidra 1623: CONCAT71(…,1) */
}

/* [VA: 0x140464690 | MOBILeditForensic.exe.c:729281 | FUN_140464690]
 * Reconstructed: qunlocking::FUN_140464690 (destructor TrustedCoreHikmBlob —
 *   ext decl AndroidDecryptTrustedCoreTee.cpp:95-97 "giải phóng 4 MsvcString
 *   trong parse out"; callers 03_tee:627/684/971/1033).
 * Original unit: AndroidDecryptTeegrisTee.cpp (Zone C).
 * Ghidra: src/04:1627-1661. INFERRED layout: blob = {MsvcStdString @+0x00,
 *   MsvcStdString @+0x20, …, MsvcStdString @+0x50, @+0x70} — 2 string đầu
 *   free inline, 2 string sau ủy thác cho FUN_140464750(blob+0x48).
 */
void FUN_140464690(longlong *blob)
{
    /* Ghidra 1633: helper giải phóng 2 MsvcString tại blob+0x50 / blob+0x70. */
    FUN_140464750(reinterpret_cast<longlong *>(blob) + 9);   /* +0x48 */

    /* Ghidra 1634-1644: free + reset MsvcString tại blob+0x20
     * (data@+0x20, size@+0x30, cap@+0x38). */
    MsvcStdString *s1 = reinterpret_cast<MsvcStdString *>(
        reinterpret_cast<char *>(blob) + 0x20);
    if (s1->capacity > 0xF)
        freeMsvcStringHeap(s1->u.heap_ptr, s1->capacity);
    s1->size = 0;
    s1->capacity = 0xF;
    s1->u.inline_buf[0] = 0;

    /* Ghidra 1645-1659: free + reset MsvcString tại blob+0x00. */
    MsvcStdString *s0 = reinterpret_cast<MsvcStdString *>(blob);
    if (s0->capacity > 0xF)
        freeMsvcStringHeap(s0->u.heap_ptr, s0->capacity);
    s0->size = 0;
    s0->capacity = 0xF;
    s0->u.inline_buf[0] = 0;
}

/* [VA: 0x140464750 | MOBILeditForensic.exe.c:729319 | FUN_140464750]
 * Reconstructed: qunlocking::FUN_140464750 (destructor helper cho temp string
 *   vùng — ext decl AndroidDecryptTrustedCoreTee.cpp:99-101; callers 03_tee:785/1065
 *   + FUN_140464690 @1633).
 * Original unit: AndroidDecryptTeegrisTee.cpp (Zone C).
 * Ghidra: src/04:1664-1697. INFERRED: giải phóng + reset 2 MsvcString tại
 *   p+0x28 (data/size/cap = +0x28/+0x38/+0x40) rồi p+0x08 (+0x08/+0x18/+0x20).
 */
void FUN_140464750(longlong *p)
{
    /* Ghidra 1670-1680: free + reset MsvcString tại p+0x28. */
    MsvcStdString *s1 = reinterpret_cast<MsvcStdString *>(
        reinterpret_cast<char *>(p) + 0x28);
    if (s1->capacity > 0xF)
        freeMsvcStringHeap(s1->u.heap_ptr, s1->capacity);
    s1->size = 0;
    s1->capacity = 0xF;
    s1->u.inline_buf[0] = 0;

    /* Ghidra 1681-1695: free + reset MsvcString tại p+0x08. */
    MsvcStdString *s0 = reinterpret_cast<MsvcStdString *>(
        reinterpret_cast<char *>(p) + 0x08);
    if (s0->capacity > 0xF)
        freeMsvcStringHeap(s0->u.heap_ptr, s0->capacity);
    s0->size = 0;
    s0->capacity = 0xF;
    s0->u.inline_buf[0] = 0;
}

/* [VA: 0x140464800 | MOBILeditForensic.exe.c:729356 | FUN_140464800]
 * Reconstructed: qunlocking::FUN_140464800 (ext decl AndroidDecryptTrustedCoreTee.cpp:
 *   85-88 "trim/normalize keymaster key params cho version 300 (464cc0:189)";
 *   caller duy nhất 03_tee:189).
 * Original unit: AndroidDecryptTeegrisTee.cpp (Zone C).
 * Ghidra: src/04:1700-1712. INFERRED: tmp = copy(param_2); tmp.append(param_3);
 *   *out = tmp; ~tmp (RAII thay thế 1710). Tên tham số theo ext decl file 03.
 */
QByteArray *FUN_140464800(QByteArray *out, QByteArray *saltPadded,
                         QByteArray *keyParams)
{
    QByteArray tmp(*saltPadded);                   /* Ghidra 1706-1707: copy */
    tmp.append(*keyParams);                        /* Ghidra 1708 */
    *out = tmp;                                    /* Ghidra 1709 */
    return out;                                    /* Ghidra 1711 */
}

/* [VA: 0x140464860 | MOBILeditForensic.exe.c:729372 | FUN_140464860]
 * Reconstructed: qunlocking::teegrisDerivePaddedBlob (helper; INFERRED — không
 *   caller trong src, không ext decl ở file 03; tên do tái tạo đặt).
 * Original unit: AndroidDecryptTeegrisTee.cpp (Zone C).
 * Ghidra: src/04:1715-1738. VERBATIM pattern khối 03_tee:379-386 (cùng padBlob
 *   0x10 '\v' + fromRawData + copy + append + FUN_140464930(self, out, 0x20,
 *   salt, 0)) ⇒ INFERRED: self = CAndroidDecryptTrustedCoreTee* (FUN_140464930 =
 *   deriveKey, def file 03 / TrustedCoreTee.cpp:247); padBlob = QByteArray(0x10,
 *   '\v' = 0x0B); salt = copy(rawBlob) + padBlob; deriveKey(self, out, 0x20, …).
 * UNKNOWN: data/size của fromRawData @1729 — Ghidra `(char*)local_30,
 *   (int)&local_res18` là arg noise; local_res18 = param_3 (spill @1727)
 *   ⇒ size = param_3, data = vùng stack local_30 (cf. FuchsiaTee.cpp:1656-1673,
 *   SoterTee.cpp:750-754). Ghidra 1732: local_res10 alias param_2 (out).
 */
QByteArray *FUN_140464860(longlong self, QByteArray *out, uint64_t rawSize)
{
    QByteArray padBlob(0x10, '\v');                   /* Ghidra 1728 */
    char rawDataSlot[8];                             /* Ghidra local_30 — UNKNOWN */
    QByteArray rawBlob = QByteArray::fromRawData(
        rawDataSlot, static_cast<int>(rawSize));      /* Ghidra 1729 */
    QByteArray salt(rawBlob);                         /* Ghidra 1730: copy */
    salt.append(padBlob);                            /* Ghidra 1731 */
    QByteArray *saltSlot = out;                       /* Ghidra 1726/1732 */
    *saltSlot = salt;                                 /* Ghidra 1732 */
    FUN_140464930(self, out, 0x20, saltSlot, nullptr); /* Ghidra 1734 */
    return out;                                      /* Ghidra 1737 */
}
