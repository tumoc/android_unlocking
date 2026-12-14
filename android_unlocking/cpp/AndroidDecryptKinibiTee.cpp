/*
 * AndroidDecryptKinibiTee.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\AndroidDecryptKinibiTee.cpp
 * Nguồn tái tạo: ../src/04_tee_samsung_teegris_kinibi_mdfpp.c — 14 khối marker
 *   (VA 0x14045c9e0..0x14045dc80; đơn vị xác định qua literal QMessageLogger
 *   AndroidDecryptKinibiTee.cpp src 70/85/115 + dải VA contiguous).
 * Subsystem: Trustonic Kinibi (t-base) TEE — CAndroidDecryptKinibiTee + 3 trustlet
 *   nội tử: CAndroidDecryptKinibiTrustonicKeymaster (UUID 07060000-...-4d),
 *   CAndroidDecryptKinibiTrustonicGatekeeper (UUID 07061000-...-00),
 *   CAndroidDecryptKinibiMdfppKeymaster (UUID ffffffff-...-3e).
 * Style: xem STYLE_GUIDE.md. QtMsgType: 2 = qWarning, 3 = qCritical.
 * Bằng chứng layout: android_decrypt_tee.h (vft slots; KINIBI sizeof 0xA8 B),
 *   ctor file 02 (QByteArray @+0x58/+0x60), vector push_back helpers
 *   FUN_140457240/1404571e0 (file 07: list@+0x28 / list@+0x40).
 */

#include "qunlocking/android_decrypt_tee.h"

#include <stdint.h>
#include <string.h>

/* ---- ext khai báo (hàm ngoài tệp carved — MSVC CRT / Qt5 / OpenSSL) ---- */

void _invalid_parameter_noinfo_noreturn(void);   /* ext: MSVC noreturn assert */
void *FUN_140e361a4(size_t size);                /* ext: operator new thunk */
void  thunk_FUN_140e3676c(void *block);          /* ext: operator delete thunk */
void  FUN_140313790(void);                      /* ext: MSVC substr out_of_range (noreturn) */
namespace std { void _Xbad_function_call(void); } /* ext: std::function rỗng (noreturn) */

void  FUN_140293c50(void *dst, const void *src); /* ext: MsvcString copy-assign */
void  FUN_140295800(void *dst, const void *data, uint64_t size);
                                                 /* ext: MsvcString assign (data,size) */
void  FUN_1400ff800(MsvcStdString *out, const void *data, size_t len);
                                                 /* ext: MsvcString ctor (ptr,len) */
void  FUN_1403d2fd0(MsvcStdString *str, uint64_t n, char ch);
                                                 /* ext: MsvcString resize(n,ch) (def file 11) */
void  FUN_140457240(longlong *obj, longlong *slot);
                                                 /* ext: vector push_back list@+0x28 (file 07) */
void  FUN_1404571e0(longlong *obj, longlong *slot);
                                                 /* ext: vector push_back list@+0x40 (file 07) */
uint32_t FUN_140416ba0(void *platformB);          /* ext: size/handle (def file 01) */
QVariant *FUN_140415a30(void *platformB, QVariant *sretOut, uint requestType);
                                                 /* ext: QVariant requestType (2=masterKey,5=hwCode) */
void *FUN_14041b2b0(void *blobPlatformA, void *scratch, void *seedTagStr, void *arg4);
                                                 /* ext: seed/blob builder (UNKNOWN) */
QByteArray *FUN_140415bc0(QByteArray *sret, int n, void *seed);
                                                 /* ext: wrap seed → QByteArray (UNKNOWN) */
QByteArray *FUN_1405e0e10(QByteArray *sret, QByteArray *key, QByteArray *data);
                                                 /* ext: HMAC-ish(out, key, data) (UNKNOWN) */
QByteArray *FUN_1405e0d10(QByteArray *sret, const EVP_MD *md, const void *key,
                          const void *data);      /* ext: HMAC state init (UNKNOWN) */
longlong *FUN_1405db0c0(int count, const void *d3, uint64_t n3, const void *d4,
                        uint64_t n4, void *outData, uint64_t outSize,
                        const void *d5, uint64_t n5, const void *d6, uint64_t n6,
                        const void *d7, uint64_t n7);
                                                 /* ext: join/assemble span (precedent miui_password_cracker.h) */
const EVP_MD *EVP_sha256(void);                  /* ext: OpenSSL */
int EVP_MD_size(const EVP_MD *md);                /* ext: OpenSSL (= 32) */
extern const uint32_t DAT_1434e8b58;              /* ext: map-find miss sentinel */

/* ext: Qt5 opaque + logger (provided by qt_ghidra_compat.h) */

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

/* ext: trỏ data của MsvcString (SSO-aware) — Ghidra: cap>0xF ? *ptr : buf */
const char *msvcData(const MsvcStdString &s)
{
    return s.capacity > 0xF ? s.u.heap_ptr : s.u.inline_buf;
}

} // namespace

namespace qunlocking {

/* ============================================================================
 * Layout INFERRED (offset Ghidra param_1 + vftable symbol file 02 + helper file 07):
 *
 * CAndroidDecryptKinibiTee (0xA8 B — android_decrypt_tee.h):
 *   +0x00 vft [CAndroidDecryptTee base: 0 dtor,1 initialize,2 transformFscryptKey,
 *         3 getGatekeeperHmacKey,4 getAesKeyMaterial,5 getRsaKeyMaterial,
 *         6 inspectKeymasterBlobInfo]
 *   +0x08 void* m_blobPlatform      (arg0 FUN_14041b2b0)
 *   +0x10 void* (UNKNOWN — gap)
 *   +0x18 void* m_platformB         (FUN_140415a30/140416ba0 arg0)
 *   +0x28 MsvcStdVectorBytes m_keymasterTrustlets  (push: FUN_140457240, file 07)
 *   +0x40 MsvcStdVectorBytes m_gatekeeperTrustlets (push: FUN_1404571e0, file 07)
 *   +0x58 QByteArray m_rot16        (ctor file 02 +0xb*8; ghi @initialize 131)
 *   +0x60 QByteArray m_derivedKey   (ctor file 02 +0xc*8; ghi @initialize 140)
 *   +0x68 uint32 m_materialKind     (2=empty, 0=ROT string)
 *   +0x70 MsvcStdString m_materialKey
 *   +0x90 uint8 m_materialHeap
 *   +0x98 MsvcStdMapHeader m_trustletRegistry  (INFERRED: khớp sizeof 0xA8;
 *         find helpers FUN_14045d7c0/d930 nhận header map u32→u32)
 *
 * Trustlet object (0x28 B — initialize alloc @229-286):
 *   +0x00 vft, +0x08 byte live(=1), +0x10 owner (CAndroidDecryptKinibiTee*),
 *   +0x18 QUuid (2×u64). vft[1] = getUuid(out) — FUN_14045d790/a0/b0.
 * ============================================================================ */

/* OUT struct của getMaterialInfo/getMaterialInfoViaSub (Ghidra d4e0/d520):
 * {u32 kind@+0x00, pad@+0x04, MsvcStdString key@+0x08, pad, byte flag@+0x28}. */
struct KinibiMaterialInfo {
    uint32_t     kind;      /* +0x00 (Ghidra: *(u32*)(this+0x68)) */
    uint32_t     pad04;     /* +0x04 */
    MsvcStdString key;      /* +0x08 (copy-assign từ this+0x70 — FUN_140293c50) */
    uint8_t      pad20[8];  /* +0x20 */
    uint8_t      flag;      /* +0x28 (Ghidra: *(byte*)(this+0x90)) */
};

class CAndroidDecryptKinibiTee;

/* Trustlet base — INFERRED từ initialize() (offsets +0x08/+0x10/+0x18) và
 * d520/d560 đọc owner qua this+0x10. vft[0] dtor, vft[1] getUuid. */
class CAndroidDecryptKinibiTrustletBase {
public:
    virtual ~CAndroidDecryptKinibiTrustletBase();
    virtual QUuid *getUuid(QUuid *out);
    uint8_t  live;      /* +0x08 (Ghidra: *(byte*)(obj+1) = 1) */
    void    *owner;     /* +0x10 = CAndroidDecryptKinibiTee* */
    uint64_t uuid0;     /* +0x18 */
    uint64_t uuid1;     /* +0x20 */
};

class CAndroidDecryptKinibiTrustonicKeymaster
    : public CAndroidDecryptKinibiTrustletBase {     /* vftable symbol initialize:242 */
public:
    QUuid *getUuid(QUuid *out) override;
};
class CAndroidDecryptKinibiTrustonicGatekeeper
    : public CAndroidDecryptKinibiTrustletBase {     /* vftable symbol initialize:261 */
public:
    QUuid *getUuid(QUuid *out) override;
};
class CAndroidDecryptKinibiMdfppKeymaster
    : public CAndroidDecryptKinibiTrustletBase {     /* vftable symbol initialize:280 */
public:
    QUuid *getUuid(QUuid *out) override;
};

class CAndroidDecryptKinibiTee : public CAndroidDecryptTee {
public:
    void       *m_blobPlatform;    /* +0x08 */
    void       *m_gap10;           /* +0x10 UNKNOWN */
    void       *m_platformB;       /* +0x18 */
    MsvcStdVectorBytes m_keymasterTrustlets;  /* +0x28 */
    MsvcStdVectorBytes m_gatekeeperTrustlets; /* +0x40 */
    QByteArray  m_rot16;           /* +0x58 */
    QByteArray  m_derivedKey;      /* +0x60 */
    uint32_t    m_materialKind;    /* +0x68 */
    uint32_t    m_materialPad;     /* +0x6C — pad (Ghidra: string tại +0x70) */
    MsvcStdString m_materialKey;   /* +0x70 */
    uint8_t     m_materialPad2[8]; /* +0x88..0x90 — UNKNOWN gap */
    uint8_t     m_materialHeap;    /* +0x90 */
    MsvcStdMapHeader m_trustletRegistry; /* +0x98 INFERRED (khớp sizeof 0xA8) */

    bool initialize(void *arg2, void *arg3, void *arg4);
    QByteArray *buildDerivationSeed(QByteArray *out, void *uuidProvider, int mode);
    QByteArray *deriveKeyBlocks(QByteArray *out, void *uuidProvider,
                                QByteArray *saltKey, int length, int mode);
    KinibiMaterialInfo *getMaterialInfo(KinibiMaterialInfo *out);         /* d4e0 */
    KinibiMaterialInfo *getMaterialInfoViaSub(KinibiMaterialInfo *out);   /* d520 */
    MsvcStdString *buildDerivedKeyMaterial(MsvcStdString *out, MsvcStdString *spanA,
                                           void *spanB, MsvcStdString *spanC,
                                           MsvcStdString *spanD, MsvcStdString *spanE); /* d560 */
};

/* [VA: 0x14045c9e0 | MOBILeditForensic.exe.c:723397 | FUN_14045c9e0]
 * Reconstructed: qunlocking::CAndroidDecryptKinibiTee::initialize (vft [1])
 * Original unit: AndroidDecryptKinibiTee.cpp (literal QMessageLogger src 70/85/115)
 * Ghidra: src/04:11-295. INFERRED: arg2/arg3 không dùng; arg4 → seed ctx.
 * UNKNOWN: Algorithm của 2 lần QCryptographicHash::hash (Ghidra mờ tham số).
 */
bool CAndroidDecryptKinibiTee::initialize(void * /*arg2*/, void * /*arg3*/, void *arg4)
{
    QByteArray masterKey;   /* Ghidra slots local_res8/res10/res18 */
    QByteArray hwCode;      /* Ghidra slot local_res20 */
    QVariant qv;

    FUN_140415a30(m_platformB, &qv, 2);           /* Ghidra 64 — requestType 2 */
    QVariant::toByteArray(&qv, &masterKey);
    (&qv)->~QVariant();
    if (masterKey.size() == 0) {
        /* QMessageLogger — AndroidDecryptKinibiTee.cpp:110 (QtMsgType 2) */
        qWarning() << "Cannot get Kinibi master key";
        return false;
    }

    FUN_140415a30(m_platformB, &qv, 5);            /* Ghidra 79 — requestType 5 */
    QVariant::toByteArray(&qv, &hwCode);
    (&qv)->~QVariant();
    if (hwCode.size() < 4) {
        /* QMessageLogger — AndroidDecryptKinibiTee.cpp:116 (QtMsgType 2) */
        qWarning() << "Invalid Kinibi hwCode size";
        return false;
    }

    /* Ghidra 94-98: MsvcStdString seedTag = "vbmeta" (0x6174656d6276 → bytes
     * 76 62 6d 65 74 61 00; size 6, SSO cap 0xF). Ghidra 99-101: seed builder. */
    MsvcStdString seedTag;
    seedTag.size = 6;
    seedTag.capacity = 0xF;
    memcpy(seedTag.u.inline_buf, "vbmeta", 7);     /* Ghidra 98 */
    void *scratch = nullptr;                       /* Ghidra local_68[5] scratch */
    void *seed = FUN_14041b2b0(m_blobPlatform, scratch, &seedTag, arg4);
    QByteArray rotSeed =
        *FUN_140415bc0(nullptr, static_cast<int>(FUN_140416ba0(m_platformB)), seed);
    if (rotSeed.size() == 0) {
        /* QMessageLogger — AndroidDecryptKinibiTee.cpp:122 (QtMsgType 3) */
        qCritical() << "Kinibi ROT is empty";
    }

    QByteArray digest = QCryptographicHash::hash(masterKey,
                                                 0 /* UNKNOWN: Algorithm */); /* Ghidra 122 */
    /* Ghidra 123-131: blob16 = {u32 9, hwCode[0..4), digest[4..8), digest[8..12)}
     * (ghi chú: w1 ban đầu = digest[0..4) @125 rồi bị hwCode[0..4) @129 đè). */
    unsigned char blob16[16];
    uint32_t dw[4];
    dw[0] = 9;
    dw[1] = *reinterpret_cast<const uint32_t *>(hwCode.data());   /* Ghidra 129 */
    dw[2] = *reinterpret_cast<const uint32_t *>(digest.data() + 4); /* Ghidra 126 */
    dw[3] = *reinterpret_cast<const uint32_t *>(digest.data() + 8); /* Ghidra 127 */
    memcpy(blob16, dw, 16);
    m_rot16 = QByteArray(reinterpret_cast<const char *>(blob16), 16); /* Ghidra 130-131 → +0x58 */

    /* Ghidra 133-140: concat = masterKey + digest; h = hash(concat);
     * m_derivedKey = FUN_1405e0e10(h, m_rot16). */
    QByteArray concat = masterKey;
    concat.append(digest);
    QByteArray h = QCryptographicHash::hash(concat, 0 /* UNKNOWN: Algorithm */);
    m_derivedKey = *FUN_1405e0e10(nullptr, &h, &m_rot16);   /* → +0x60 */

    /* Ghidra 144-228: material {kind, key, heapFlag} — rotSeed rỗng → kind 2
     * + string rỗng; ngược lại kind 0 + toStdString(rotSeed) (move, free heap cũ). */
    if (rotSeed.size() == 0) {
        m_materialKind = 2;
        m_materialKey = MsvcStdString();            /* SSO empty */
        m_materialKey.capacity = 0xF;
        m_materialHeap = 0;
    } else {
        MsvcStdString s = rotSeed.toStdString();    /* Ghidra 161 */
        m_materialKind = 0;
        m_materialKey = s;                          /* move-assign Ghidra 189-209 */
        m_materialHeap = 1;
    }

    /* Ghidra 229-247: trustlet Keymaster — new(0x28), uuid, push list@+0x28 */
    {
        CAndroidDecryptKinibiTrustonicKeymaster *t =
            static_cast<CAndroidDecryptKinibiTrustonicKeymaster *>(
                FUN_140e361a4(0x28));
        if (t != nullptr) {
            QUuid u("07060000-0000-0000-0000-00000000004d"); /* Ghidra 235 */
            t->live = 1;
            t->owner = this;
            t->uuid0 = u.data0;  /* Ghidra 236/240 */
            t->uuid1 = u.data1;  /* Ghidra 237/241 */
            /* *t = CAndroidDecryptKinibiTrustonicKeymaster::vftable (Ghidra 242) */
            longlong slot[2] = { reinterpret_cast<longlong>(t), 0 };
            FUN_140457240(reinterpret_cast<longlong *>(this), slot);
        }
    }
    /* Ghidra 248-267: trustlet Gatekeeper — push list@+0x40 */
    {
        CAndroidDecryptKinibiTrustonicGatekeeper *t =
            static_cast<CAndroidDecryptKinibiTrustonicGatekeeper *>(
                FUN_140e361a4(0x28));
        if (t != nullptr) {
            QUuid u("07061000-0000-0000-0000-000000000000"); /* Ghidra 254 */
            t->live = 1;
            t->owner = this;
            t->uuid0 = u.data0;
            t->uuid1 = u.data1;
            /* *t = CAndroidDecryptKinibiTrustonicGatekeeper::vftable (Ghidra 261) */
            longlong slot[2] = { reinterpret_cast<longlong>(t), 0 };
            FUN_1404571e0(reinterpret_cast<longlong *>(this), slot);
        }
    }
    /* Ghidra 268-286: trustlet MdfppKeymaster — push list@+0x28 */
    {
        CAndroidDecryptKinibiMdfppKeymaster *t =
            static_cast<CAndroidDecryptKinibiMdfppKeymaster *>(
                FUN_140e361a4(0x28));
        if (t != nullptr) {
            QUuid u("ffffffff-0000-0000-0000-00000000003e"); /* Ghidra 273 */
            t->live = 1;
            t->owner = this;
            t->uuid0 = u.data0;
            t->uuid1 = u.data1;
            /* *t = CAndroidDecryptKinibiMdfppKeymaster::vftable (Ghidra 280) */
            longlong slot[2] = { reinterpret_cast<longlong>(t), 0 };
            FUN_140457240(reinterpret_cast<longlong *>(this), slot);
        }
    }
    return true;                                    /* Ghidra 287 */
}

/* [VA: 0x14045d060 | MOBILeditForensic.exe.c:723684 | FUN_14045d060]
 * Reconstructed: qunlocking::kinibiMakeBlob16 (helper; INFERRED — không callers
 *   trong src, có thể vft slot/sub-blob builder của trustlet).
 * Original unit: AndroidDecryptKinibiTee.cpp (dải VA 0x14045d0xx, §4.2).
 * Ghidra: src/04:297-316. Packs 16B = {u32 param_5, u64 param_3[0..8),
 *   u32 param_4[0..4)} — UNKNOWN ý nghĩa trường.
 */
QByteArray *kinibiMakeBlob16(QByteArray *outParam2, QByteArray *param1,
                            QByteArray *salt8, QByteArray *tag4, uint32_t purpose)
{
    QByteArray blob;
    blob.resize(16);
    memcpy(blob.data(),     &purpose,           4);  /* Ghidra 308-310 local_20 */
    memcpy(blob.data() + 4,  salt8->data(),     8);  /* Ghidra 310-311 local_1c */
    memcpy(blob.data() + 12, tag4->data(),      4);  /* Ghidra 312-313 local_14 */
    *outParam2 = QByteArray(blob.data(), 16);        /* Ghidra 314 */
    (void)param1;                                    /* Ghidra param_1 không dùng */
    return outParam2;
}

/* [VA: 0x14045d0d0 | MOBILeditForensic.exe.c:723706 | FUN_14045d0d0]
 * Reconstructed: qunlocking::CAndroidDecryptKinibiTee::buildDerivationSeed
 * Original unit: AndroidDecryptKinibiTee.cpp (gọi bởi FUN_14045d330 @404).
 * Ghidra: src/04:318-381. mode: 0 = seed + FEFFFFFF + uuid RFC4122;
 *   2 = seed-only; khác → out rỗng. INFERRED: vcall(param_3, sret)@367 =
 *   vft[1] getUuid của uuidProvider (trustlet).
 */
QByteArray *CAndroidDecryptKinibiTee::buildDerivationSeed(QByteArray *out,
                                                         void *uuidProvider,
                                                         int mode)
{
    QByteArray seedPrefix =
        QByteArray::fromHex(QByteArray("feffffff"));       /* Ghidra 337-338 */
    QByteArray zeros(0x34, '\0');                          /* Ghidra 339 — 52B */
    QByteArray mid = QByteArray::fromHex(
        QByteArray("ffffffff02000200"));                   /* Ghidra 340-341 */
    QByteArray seed = mid;
    seed.append(zeros);                                   /* Ghidra 342-344 */
    seed.append(m_rot16);                                /* Ghidra 346-347 (+0x58) */
    seed.append(seedPrefix);                             /* Ghidra 350-351 */

    if (mode == 0) {                                      /* Ghidra 361 */
        QByteArray again = QByteArray::fromHex(QByteArray("feffffff"));
        seed.append(again);                              /* Ghidra 362-364 */
        QUuid uuidSlot;                                  /* Ghidra local_88 (sret) */
        CAndroidDecryptKinibiTrustletBase *provider =
            static_cast<CAndroidDecryptKinibiTrustletBase *>(uuidProvider);
        provider->getUuid(&uuidSlot);                     /* vft[1] — Ghidra 367 */
        QByteArray uuidStr = uuidSlot.toRfc4122();       /* Ghidra 368 */
        seed.append(uuidStr);                            /* Ghidra 369 */
    } else if (mode != 2) {
        *out = QByteArray();                             /* Ghidra 373 — rỗng */
        return out;
    }
    seed.append('\x01');                                 /* Ghidra 376 */
    *out = seed;                                         /* Ghidra 377 */
    return out;
}

/* [VA: 0x14045d330 | MOBILeditForensic.exe.c:723772 | FUN_14045d330]
 * Reconstructed: qunlocking::CAndroidDecryptKinibiTee::deriveKeyBlocks
 * Original unit: AndroidDecryptKinibiTee.cpp (calls d0d0 @404; file 06 dùng).
 * Ghidra: src/04:383-435. HKDF-expand-style: prk = e10(m_key60, seed);
 *   ctx = e0d10(sha256, saltKey, prk); out = concat_i e10(ctx, prev||i);
 *   resize(length). INFERRED: e10/e0d10 = HMAC-SHA256 one-shot/init.
 */
QByteArray *CAndroidDecryptKinibiTee::deriveKeyBlocks(QByteArray *out,
                                                      void *uuidProvider,
                                                      QByteArray *saltKey,
                                                      int length, int mode)
{
    QByteArray seedTmp;
    buildDerivationSeed(&seedTmp, uuidProvider, mode);   /* Ghidra 404 — d0d0 */
    QByteArray prk = *FUN_1405e0e10(nullptr, &m_derivedKey, &seedTmp);
                                                        /* Ghidra 405 — +0x60 */
    QByteArray ctx =
        *FUN_1405e0d10(nullptr, EVP_sha256(), saltKey, &prk); /* Ghidra 408-409 */
    int hashLen = EVP_MD_size(EVP_sha256());             /* Ghidra 410-411 = 32 */
    int blocks = (length - 1 + hashLen) / hashLen;       /* Ghidra 412 */
    *out = QByteArray();                                /* Ghidra 413 */
    QByteArray prev;                                   /* Ghidra 414 */
    for (int i = 0; i < blocks; ++i) {                    /* Ghidra 415-428 */
        QByteArray t = prev;
        t.append(static_cast<char>(i));                  /* Ghidra 417-419 */
        QByteArray tmp;
        prev.resize(hashLen);                           /* Ghidra 421 (buffer) */
        tmp = *FUN_1405e0e10(nullptr, &ctx, &t);         /* Ghidra 422 */
        prev = tmp;                                      /* Ghidra 423 */
        out->append(prev);                              /* Ghidra 425 */
    }
    out->resize(length);                               /* Ghidra 430 */
    return out;
}

/* [VA: 0x14045d4e0 | MOBILeditForensic.exe.c:723827 | FUN_14045d4e0]
 * Reconstructed: qunlocking::CAndroidDecryptKinibiTee::getMaterialInfo
 * Original unit: AndroidDecryptKinibiTee.cpp (dải VA 0x14045d4xx; KHÔNG caller
 *   trong src — INFERRED vft[3]/[6]: getGatekeeperHmacKey hoặc
 *   inspectKeymasterBlobInfo xuất {tag, key, flag}).
 * Ghidra: src/04:437-445. INFERRED: out = {kind, key (copy-assign), flag}
 *   của material tại +0x68/+0x70/+0x90.
 */
KinibiMaterialInfo *CAndroidDecryptKinibiTee::getMaterialInfo(KinibiMaterialInfo *out)
{
    out->kind = m_materialKind;                    /* Ghidra 441 */
    FUN_140293c50(&out->key, &m_materialKey);       /* Ghidra 442 — copy-assign */
    out->flag = m_materialHeap;                     /* Ghidra 443 */
    return out;
}

/* [VA: 0x14045d520 | MOBILeditForensic.exe.c:723838 | FUN_14045d520]
 * Reconstructed: qunlocking::CAndroidDecryptKinibiTee::getMaterialInfoViaSub
 * Original unit: AndroidDecryptKinibiTee.cpp (không caller trong src).
 * Ghidra: src/04:447-458. INFERRED: cùng logic FUN_14045d4e0 nhưng đọc qua
 *   sub-object tại this+0x10 (m_gap10 — cf. d560 dùng chính con trỏ này
 *   làm `this` cho deriveKeyBlocks → object cùng layout CAndroidDecryptKinibiTee).
 */
KinibiMaterialInfo *CAndroidDecryptKinibiTee::getMaterialInfoViaSub(KinibiMaterialInfo *out)
{
    CAndroidDecryptKinibiTee *sub =
        static_cast<CAndroidDecryptKinibiTee *>(m_gap10);  /* Ghidra 453 */
    out->kind = sub->m_materialKind;                 /* Ghidra 454 */
    FUN_140293c50(&out->key, &sub->m_materialKey);   /* Ghidra 455 */
    out->flag = sub->m_materialHeap;                 /* Ghidra 456 */
    return out;
}

namespace {
/* ext: SSO-resolve MsvcString → {data, size} — Ghidra idiom lặp lại
 * (d560: resolve param_6/7/5/derived/param_3 tại 493-517). */
void ssoSpan(const MsvcStdString *s, const char **data, uint64_t *size)
{
    *data = (s->capacity > 0xF) ? s->u.heap_ptr : s->u.inline_buf;
    *size = s->size;
}
} // namespace

/* [VA: 0x14045d560 | MOBILeditForensic.exe.c:723852 | FUN_14045d560]
 * Reconstructed: qunlocking::CAndroidDecryptKinibiTee::buildDerivedKeyMaterial
 * Original unit: AndroidDecryptKinibiTee.cpp (không caller trong src — INFERRED
 *   khớp vft[2] transformFscryptKey: derive 32 byte qua sub-object rồi join
 *   5 span vào out).
 * Ghidra: src/04:460-544. INFERRED: thứ tự join = [spanA, derived, spanC,
 *   spanE(param_7), spanD(param_6)]; out pre-resize theo size spanA (518-527).
 * UNKNOWN: nguồn string của fromStdString (local_res18; param_4 không dùng
 *   thân hàm → có thể chính là nguồn).
 */
MsvcStdString *CAndroidDecryptKinibiTee::buildDerivedKeyMaterial(
    MsvcStdString *out, MsvcStdString *spanA, void * /*spanB*/,
    MsvcStdString *spanC, MsvcStdString *spanD, MsvcStdString *spanE)
{
    /* Ghidra 487: lVar1 = param_1[2] — sub-object tại +0x10 dùng làm `this`. */
    CAndroidDecryptKinibiTee *sub =
        static_cast<CAndroidDecryptKinibiTee *>(m_gap10);
    /* Ghidra 488: local_res10 = param_2 — không dùng lại (artifact). */

    /* Ghidra 489: pQVar5 = QByteArray::fromStdString(local_res18) — sret slot
     * local_res18; nguồn string UNKNOWN (xem header). */
    QByteArray *saltKey = static_cast<QByteArray *>(
        QByteArray::fromStdString(static_cast<const void *>(nullptr)));
    /* Ghidra 490: FUN_14045d330(sub, &local_res8, this, saltKey, 0x20, 0). */
    QByteArray *derived = nullptr;                     /* Ghidra local_res8 */
    sub->deriveKeyBlocks(derived, this, saltKey, 0x20, 0);
    /* Ghidra 491: QByteArray::~QByteArray(local_res18) — saltKey ra scope. */

    /* Ghidra 492-517: SSO-resolve data/size: param_6 (puVar13/uVar8),
     * param_7 (puVar10/lVar1), param_5 (puVar11/uVar2), param_3 (puVar12/puVar3). */
    const char *spanEData; uint64_t spanESize;         /* param_7 */
    ssoSpan(spanE, &spanEData, &spanESize);
    const char *spanCData; uint64_t spanCSize;         /* param_5 */
    ssoSpan(spanC, &spanCData, &spanCSize);
    const char *spanDData; uint64_t spanDSize;         /* param_6 */
    ssoSpan(spanD, &spanDData, &spanDSize);
    /* Ghidra 507-512: QByteArray::toStdString(local_res8) — derived → string
     * (sret tại vùng local_60/uStack_5f/uStack_48); SSO-resolve data/size. */
    MsvcStdString derivedStr;
    QByteArray::toStdString(derived, &derivedStr);
    const char *derivedData; uint64_t derivedSize;
    ssoSpan(&derivedStr, &derivedData, &derivedSize);
    const char *spanAData; uint64_t spanASize;         /* param_3 */
    ssoSpan(spanA, &spanAData, &spanASize);

    /* Ghidra 518-523: out = "" (SSO reset) rồi resize(spanA.size, '\0'). */
    memset(out->u.inline_buf, 0, 16);                   /* Ghidra 518-519 */
    out->size = 0;                                    /* Ghidra 520 */
    out->capacity = 0xF;                             /* Ghidra 521 */
    out->u.inline_buf[0] = 0;                         /* Ghidra 522 */
    FUN_1403d2fd0(out, spanASize, '\0');              /* Ghidra 523 */
    /* Ghidra 524-527: puVar7 = data của out (SSO); outSize = out->size. */
    char *outData = (out->capacity > 0xF) ? out->u.heap_ptr : out->u.inline_buf;
    /* Ghidra 528-529: uVar8 = FUN_1405db0c0(0, spanA, derived, outData,
     * out->size, spanC, spanE, spanD) — join 5 span; return dùng làm length
     * (Ghidra ép undefined8* → ulonglong). */
    uint64_t joined = static_cast<uint64_t>(reinterpret_cast<uintptr_t>(
        FUN_1405db0c0(0, spanAData, spanASize,
                      derivedData, derivedSize,
                      outData, out->size,
                      spanCData, spanCSize,
                      spanEData, spanESize,
                      spanDData, spanDSize)));
    FUN_1403d2fd0(out, joined, '\0');                  /* Ghidra 530 */
    /* Ghidra 531-541: giải phóng heap buffer của derivedStr (SSO free idiom). */
    if (derivedStr.capacity > 0xF)
        freeMsvcStringHeap(derivedStr.u.heap_ptr, derivedStr.capacity);
    /* Ghidra 542: QByteArray::~QByteArray(local_res8) — RAII. */
    return out;                                       /* Ghidra 543 */
}

/* [VA: 0x14045d790 | MOBILeditForensic.exe.c:723939 | FUN_14045d790]
 * Reconstructed: qunlocking::CAndroidDecryptKinibiTrustonicKeymaster::getUuid
 * Original unit: AndroidDecryptKinibiTee.cpp — vft[1] getUuid của trustlet
 *   Keymaster (vftable symbol initialize:242). d7a0/d7b0 = Gatekeeper/Mdfpp
 *   Keymaster (initialize:261/280) — 3 hàm verbatim giống hệt nhau.
 * Ghidra: src/04:546-556. INFERRED: mapping lớp theo thứ tự VA ≡ thứ tự xây
 *   dựng trustlet trong initialize.
 */
QUuid *CAndroidDecryptKinibiTrustonicKeymaster::getUuid(QUuid *out)
{
    out->data0 = uuid0;   /* Ghidra 552-554: copy uuid +0x18/+0x20 */
    out->data1 = uuid1;
    return out;
}

/* [VA: 0x14045d7a0 | MOBILeditForensic.exe.c:723952 | FUN_14045d7a0]
 * Reconstructed: qunlocking::CAndroidDecryptKinibiTrustonicGatekeeper::getUuid
 * Original unit: AndroidDecryptKinibiTee.cpp — vft[1] getUuid của trustlet
 *   Gatekeeper (vftable symbol initialize:261). Ghidra: src/04:558-568
 *   (verbatim FUN_14045d790).
 */
QUuid *CAndroidDecryptKinibiTrustonicGatekeeper::getUuid(QUuid *out)
{
    out->data0 = uuid0;   /* Ghidra 564-566 */
    out->data1 = uuid1;
    return out;
}

/* [VA: 0x14045d7b0 | MOBILeditForensic.exe.c:723965 | FUN_14045d7b0]
 * Reconstructed: qunlocking::CAndroidDecryptKinibiMdfppKeymaster::getUuid
 * Original unit: AndroidDecryptKinibiTee.cpp — vft[1] getUuid của trustlet
 *   MdfppKeymaster (vftable symbol initialize:280). Ghidra: src/04:570-580
 *   (verbatim FUN_14045d790).
 */
QUuid *CAndroidDecryptKinibiMdfppKeymaster::getUuid(QUuid *out)
{
    out->data0 = uuid0;   /* Ghidra 576-578 */
    out->data1 = uuid1;
    return out;
}

namespace {
/* INFERRED: MSVC _Tree node (std::map<uint32,uint32>) — offset theo Ghidra:
 * left@+0x00, parent@+0x08, right@+0x10, _Isnil@+0x19, key@+0x20, value@+0x30. */
struct TagNode {
    TagNode *left;       /* +0x00 (Ghidra: *puVar8) */
    TagNode *up;         /* +0x08 (root nằm tại _Myhead+0x08) */
    TagNode *right;      /* +0x10 (Ghidra: puVar8[2]) */
    uint16_t pad18;      /* +0x18 */
    uint8_t  isNil;      /* +0x19 (_Isnil) */
    uint32_t key;         /* +0x20 (Ghidra: *(uint*)(puVar8+4)) */
    uint8_t  pad24[12];  /* +0x24 */
    uint32_t value;       /* +0x30 (Ghidra: *(u32*)(puVar8+6)) */
};

/* Ghidra 667-705 (d7c0) ≡ 601-638 (FIND_A): hai pha descend giống hệt nhau
 * (artifact decompiler / 2 bản inline; FIND_A jump chung LAB_14045d907).
 * Semantics INFERRED: predecessor lookup — node hợp lệ cuối cùng trên đường
 * descend (key < target → right, else left); miss → DAT_1434e8b58. */
uint32_t tagMapFindBody(longlong *mapHeader, uint32_t key)
{
    TagNode *head = reinterpret_cast<TagNode *>(*mapHeader);   /* Ghidra 667 */
    /* Pha 1 (Ghidra 668-684): descend từ root, track parent. */
    TagNode *parent = head;                                    /* Ghidra 670 */
    TagNode *node = head->up;                                   /* Ghidra 668/671 */
    uint8_t nilNext = node->isNil;                             /* Ghidra 669/672 */
    while (nilNext == 0) {                                       /* Ghidra 673 */
        TagNode *next = (node->key < key) ? node->right : node->left; /* 674-680 */
        parent = node;                                           /* Ghidra 681 */
        node = next;                                             /* Ghidra 682 */
        nilNext = next->isNil;                                   /* Ghidra 683 */
    }
    /* Ghidra 685-688: miss nếu parent nil hoặc key < parent->key; reset
     * node = head (puVar8 = puVar7) cho pha 2. */
    if (parent->isNil != 0)
        return DAT_1434e8b58;                                   /* Ghidra 685/687 */
    node = head;                                                /* Ghidra 686 */
    if (key < parent->key)
        return DAT_1434e8b58;                                   /* Ghidra 686-687 */
    /* Pha 2 (Ghidra 689-700): walk lặp lại từ root (puVar6 — không đổi qua
     * pha 1), parent = head, next = puVar4; cVar1 stale = isNil(root). */
    TagNode *cur2 = head->up;                                    /* Ghidra 668 */
    TagNode *parent2 = node;                                     /* Ghidra 686 */
    uint8_t nil2 = head->up->isNil;                               /* Ghidra 669 */
    while (nil2 == 0) {                                           /* Ghidra 689 */
        TagNode *next2 = (cur2->key < key) ? cur2->right : cur2->left; /* 690-696 */
        parent2 = cur2;                                           /* Ghidra 697 */
        cur2 = next2;                                             /* Ghidra 698 */
        nil2 = next2->isNil;                                       /* Ghidra 699 */
    }
    /* LAB_14045d907 (Ghidra 701-705): parent2 invalid → fallback head;
     * trả value tại node+0x30. */
    if (parent2->isNil != 0 || key < parent2->key)
        parent2 = head;
    return parent2->value;
}

/* Ghidra 643-661 (mask 0x70000000): biến thể "exists" — descend đến nil rồi
 * kiểm tra node cuối (puVar6) khác nil và key ≤ target → 1, ngược lại 0. */
uint32_t tagMapContainsBody(longlong *mapHeader, uint32_t key)
{
    TagNode *head = reinterpret_cast<TagNode *>(*mapHeader);   /* Ghidra 645 */
    TagNode *cur = head->up;                                     /* Ghidra 643: puVar7 */
    TagNode *parent = head;                                       /* Ghidra 645: puVar6 */
    uint8_t nilNext = cur->isNil;                                 /* Ghidra 644: cVar2 */
    while (nilNext == 0) {                                          /* Ghidra 646 */
        TagNode *next = (cur->key < key) ? cur->right : cur->left;  /* 647-653 */
        parent = cur;                                                /* Ghidra 654 */
        cur = next;                                                   /* Ghidra 655 */
        nilNext = next->isNil;                                       /* Ghidra 656 */
    }
    if (parent->isNil == 0 && parent->key <= key)
        return 1;                                                    /* Ghidra 658-659 */
    return 0;                                                       /* Ghidra 661 */
}
} // namespace

/* [VA: 0x14045d7c0 | MOBILeditForensic.exe.c:723978 | FUN_14045d7c0]
 * Reconstructed: qunlocking::kinibiTagMapFind
 * Original unit: AndroidDecryptKinibiTee.cpp — helper dùng bởi file 05
 *   (SoterTee) tại 05:374 (key 0x30000003, fallback 0x800 → RSA component
 *   size, chia 4 tại 05:378).
 * Ghidra: src/04:582-706. INFERRED: dispatch theo mask 0xF0000000 của key
 *   (tag namespace): {0x10,0x30,0x40} → find (FIND_A inline 601-638);
 *   {0x50,0x60,0xA0} → find chính; 0x70 → exists (1/0); còn lại → 0.
 *   Miss → DAT_1434e8b58 (npos sentinel — UNKNOWN value).
 */
uint32_t kinibiTagMapFind(longlong *mapHeader, uint32_t key)
{
    uint32_t mask = key & 0xF0000000;                      /* Ghidra 595 */
    if (mask < 0x50000001) {                                 /* Ghidra 596 */
        if (mask != 0x50000000) {                            /* Ghidra 597 */
            if (((mask + 0xF0000000) & 0xCFFFFFFF) != 0)     /* Ghidra 598 */
                return 0;
            /* Ghidra 601-638 (FIND_A) — inline duplicate của tagMapFindBody
             * (goto LAB_14045d907 tại 638/701). */
            return tagMapFindBody(mapHeader, key);
        }
        /* mask == 0x50000000 → main find (Ghidra 667). */
    } else if (mask != 0x60000000) {                         /* Ghidra 641 */
        if (mask == 0x70000000)                               /* Ghidra 642 */
            return tagMapContainsBody(mapHeader, key);
        if (mask != 0xA0000000)                               /* Ghidra 663 */
            return 0;                                         /* Ghidra 664 */
        /* mask == 0xA0000000 → main find. */
    }
    return tagMapFindBody(mapHeader, key);                  /* Ghidra 667-705 */
}

/* [VA: 0x14045d930 | MOBILeditForensic.exe.c:724105 | FUN_14045d930]
 * Reconstructed: qunlocking::kinibiTagMapFind2
 * Original unit: AndroidDecryptKinibiTee.cpp — file 05 gọi tại 05:420
 *   (key 0x500000c8, fallback 0x10001 → BN_set_word, RSA exponent).
 * Ghidra: src/04:708-832 — VERBATIM identique FUN_14045d7c0 (chỉ khác nhãn
 *   LAB_14045da77 ≡ LAB_14045d907): 2 instantiation của cùng helper tagged-map
 *   find. Fold: forward sang kinibiTagMapFind (STYLE_GUIDE §5 idiom fold).
 */
uint32_t kinibiTagMapFind2(longlong *mapHeader, uint32_t key)
{
    return kinibiTagMapFind(mapHeader, key);
}

/* [VA: 0x14045daa0 | MOBILeditForensic.exe.c:724232 | FUN_14045daa0]
 * Reconstructed: qunlocking::kinibiClearStringField
 * Original unit: AndroidDecryptKinibiTee.cpp (không caller trong src — INFERRED
 *   clear/reset MsvcString tại +0x18 của struct/ctx caller, cf. layout ctx
 *   dựng tại file 05:220-228).
 * Ghidra: src/04:834-856.
 */
void kinibiClearStringField(void *obj)
{
    MsvcStdString *s = reinterpret_cast<MsvcStdString *>(
        reinterpret_cast<char *>(obj) + 0x18);
    if (s->capacity > 0xF) {                              /* Ghidra 841 */
        freeMsvcStringHeap(s->u.heap_ptr, s->capacity);   /* Ghidra 842-851 */
    }
    s->size = 0;                                          /* Ghidra 852 (+0x28) */
    s->capacity = 0xF;                                   /* Ghidra 853 (+0x30) */
    s->u.inline_buf[0] = 0;                               /* Ghidra 854 */
}

/* INFERRED layout owner (Ghidra db10: workerFn@+0x48, keyData@+0x50,
 * keySize@+0x58, keyObj@+0x60; file 05:221: owner = param_2). */
struct KinibiWorkerOwner {
    void    *pad00[9];    /* +0x00..0x48 */
    void    *workerFn;    /* +0x48 — std::function (vft+0x10 = operator()) */
    char    *keyData;     /* +0x50 */
    uint64_t keySize;     /* +0x58 */
    void    *keyObj;      /* +0x60 */
};

/* INFERRED ctx struct — file 05:220-228 dựng:
 * {inStr = local_78 (kq FUN_14045dc90), owner = param_2,
 *  outStr = param_2+0xd (+0x68), workerCtx = null}. */
struct KinibiWorkerCtx {
    void             *inStr;      /* +0x00 — MsvcStdString* */
    KinibiWorkerOwner *owner;     /* +0x08 */
    MsvcStdString    *outStr;     /* +0x10 */
    void             *workerCtx;   /* +0x18 */
};

/* [VA: 0x14045db10 | MOBILeditForensic.exe.c:724257 | FUN_14045db10]
 * Reconstructed: qunlocking::kinibiInvokeWorkerWithKey
 * Original unit: AndroidDecryptKinibiTee.cpp — file 05 gọi 05:225/227/238
 *   (thử (pos,len) trên blob Soter keymaster_key_blob).
 * Ghidra: src/04:858-943. INFERRED: "match key tại pos với độ dài count":
 *   substr(inStr,pos,count) + keyStr(owner+0x50/58) → vcall worker
 *   (owner+0x48, vft+0x10 = operator()) với (substrKey, owner+0x60, keyStr,
 *   ctx+0x18) → bool; true → outStr = substrKey (assign data,size).
 */
uint8_t kinibiInvokeWorkerWithKey(KinibiWorkerCtx *ctx, uint64_t pos, uint64_t count)
{
    MsvcStdString *inStr = static_cast<MsvcStdString *>(ctx->inStr); /* Ghidra 879 */

    /* Ghidra 884-887: substr bounds — pos > size → _Xout_of_range (noreturn). */
    if (inStr->size < pos)
        FUN_140313790();
    uint64_t avail = inStr->size - pos;                  /* Ghidra 888 */
    if (avail < count)
        count = avail;                                  /* Ghidra 889-891 */
    const char *inData = (inStr->capacity > 0xF)         /* Ghidra 892-894 */
        ? inStr->u.heap_ptr : inStr->u.inline_buf;

    MsvcStdString substrKey;   /* Ghidra local_48 (zero-init 880-883; ctor ghi đè) */
    FUN_1400ff800(&substrKey, inData + pos, count);     /* Ghidra 895 — ctor (ptr,len) */

    /* Ghidra 896-901: keyStr = MsvcString(keyData, keySize) của owner
     * (zero-init local_28 tại 897-900). */
    KinibiWorkerOwner *owner = ctx->owner;
    MsvcStdString keyStr;
    FUN_1400ff800(&keyStr, owner->keyData, owner->keySize);

    uint8_t result = 0;
    if (owner->workerFn != nullptr) {                    /* Ghidra 902-903 */
        /* Ghidra 904-905: vcall vft+0x10 (operator()) của std::function. */
        void **fnVft = *reinterpret_cast<void ***>(owner->workerFn);
        typedef bool (*KinibiWorkerInvoke)(void *, MsvcStdString *, void *,
                                           MsvcStdString *, void *);
        bool ok = reinterpret_cast<KinibiWorkerInvoke>(fnVft[2])(
            owner->workerFn, &substrKey, owner->keyObj, &keyStr, ctx->workerCtx);
        /* Ghidra 906-915: giải phóng heap keyStr. */
        if (keyStr.capacity > 0xF)
            freeMsvcStringHeap(keyStr.u.heap_ptr, keyStr.capacity);
        if (ok == 0)                                    /* Ghidra 916-918 */
            return 0;
        /* Ghidra 920-926: outStr = substrKey (assign data,size) — alias check
         * param_1[2] != &local_48 (verbatim; luôn khác vì local vs member). */
        MsvcStdString *outStr = ctx->outStr;
        if (outStr != &substrKey) {
            const char *src = (substrKey.capacity > 0xF)
                ? substrKey.u.heap_ptr : substrKey.u.inline_buf;
            FUN_140295800(outStr, src, substrKey.size);
        }
        /* Ghidra 929-938: giải phóng heap substrKey. */
        if (substrKey.capacity > 0xF)
            freeMsvcStringHeap(substrKey.u.heap_ptr, substrKey.capacity);
        result = 1;                                    /* Ghidra 939 */
    } else {
        std::_Xbad_function_call();                      /* Ghidra 941-942 — noreturn */
    }
    return result;
}

} // namespace qunlocking
