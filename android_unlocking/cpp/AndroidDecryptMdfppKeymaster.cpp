/*
 * AndroidDecryptMdfppKeymaster.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\AndroidDecryptMdfppKeymaster.cpp
 * Nguồn tái tạo: ../src/04_tee_samsung_teegris_kinibi_mdfpp.c — 7 khối marker
 *   (VA 0x14048bf00..0x14048d740) + 1 REA banner (0x14048c670 decryptBlob):
 *   FUN_14048bf00, FUN_14048c010, FUN_14048c670 (REA), FUN_14048cde0,
 *   FUN_14048ce90, FUN_14048d1e0, FUN_14048d280, FUN_14048d740.
 * Subsystem: Samsung Knox MDFPP Keymaster trustlet (KHÔNG có ctor/vftable
 *   symbol trong src, KHÔNG có trong enum EAndroidTeeType — lớp độc lập trong
 *   namespace qunlocking): ASN.1 KM_EKEY_BLOB/KM_KEY_BLOB/KM_ROOT_OF_TRUST
 *   (OpenSSL ASN1_item_*) + AAD "MDFPP HW Keymaster HEK v20" + 8 vòng
 *   Root-of-Trust AAD combinations (vft[4] decrypt 7-arg).
 * Style: xem STYLE_GUIDE.md. QtMsgType: 2 = qWarning, 3 = qCritical.
 * Bằng chứng layout: literal QMessageLogger "…\qunlocking\
 *   AndroidDecryptMdfppKeymaster.cpp" src 1763/1848/… (mọi hàm có logger thuộc
 *   unit này, STYLE_GUIDE §4.1) + dải VA contiguous 0x14048bf00..0x14048d740.
 * vft suy từ call-site: [1] +0x08 getUuid(out 16B) (cde0 @2431), [4] +0x20
 *   decrypt 7-arg (c670 @2219-2223), [5] +0x28 rsa-material getter
 *   ({enum, key string, bool} — ce90 @2485). vft slot map theo
 *   android_decrypt_tee.h nhưng lớp này KHÔNG kế thừa CAndroidDecryptTee
 *   (không evidence — vft[1] là getUuid chứ không phải initialize).
 */

#include "qunlocking/android_decrypt_tee.h"

#include <stdint.h>
#include <string.h>

/* ---- ext khai báo (hàm ngoài tệp carved — MSVC CRT / Qt5 / OpenSSL) ---- */

void _invalid_parameter_noinfo_noreturn(void);   /* ext: MSVC noreturn assert */
void *FUN_140e361a4(size_t size);                /* ext: operator new thunk */
void  thunk_FUN_140e3676c(void *block);          /* ext: operator delete thunk */

/* ext: MsvcString ctor/assign từ span [data, end) — Ghidra FUN_140484ff0
 * (sret = word0; precedent decl PhysicalCracker.cpp/CFileBased.cpp). Call-site
 * duy nhất file 04: bf00:1775, c010:1887/1946/2014/2041, c670:2325,
 * ce90:2551. INFERRED: trả con trỏ string (có thể == sret hoặc dest). */
void *FUN_140484ff0(void *sret, const void *data, const void *end);

/* ext: append n byte từ [src, src+n) vào string dst — Ghidra FUN_1403137b0
 * (decl CFileBased.cpp:85; call-site c670:2187, d1e0:2622). Trả string ptr. */
void  *FUN_1403137b0(void *dest, const void *src, size_t n);

/* ext: grow + append n byte — Ghidra FUN_140305a70 (decl PhysicalCracker.cpp:
 * 83-85; call-site d280:2686/2694/2709/2727/2745/2759/2777/2793/2812). */
MsvcStdString *FUN_140305a70(MsvcStdString *str, uint64_t addSize,
                           uint64_t reservedNoise, const char *src,
                           uint64_t srcSize);

void  FUN_140293c50(void *dst, const void *src); /* ext: MsvcString copy-assign
                                                 * (c670:2188, d1e0:2623) */
void  FUN_14030e920(MsvcStdString *dst, MsvcStdString *src);
                                                /* ext: MsvcString assign
                                                 * (c670:2346 — *out = family) */

/* ext: FUN_14047ed10 — decrypt/hash helper với mode + vtable PTR_143021428
 * (ext decl TrustedCoreTee.cpp:70-75; call-site c670:2215-2216 mode
 * 0x90000259 = tag appid, 0x900002bc = tag appdata — KM tag từ params). */
void *FUN_14047ed10(longlong *inData, MsvcStdString *out, uint32_t mode,
                    const void *vtable);
extern const void *PTR_143021428;              /* ext: vtable constant */

/* ext: ASN.1 guard/family dtors (Ghidra guard struct {ptr, byte 1}):
 * bc90 = KM_KEY_BLOB guard dtor (bf00:1782, c670:2332);
 * bcf0 = KM_ROOT_OF_TRUST guard dtor (ce90:2552/2568/2585);
 * bcc0 = KM_EKEY_BLOB guard dtor (c010:2087);
 * bdb0 = ekey string-family dtor (c010:2086, c670:2406 — frees heap các
 * MsvcString trong MdfppEkeyBlob; với local C++ thì RAII thay phần lớn). */
void FUN_14048bc90(void *guard);
void FUN_14048bcf0(void *guard);
void FUN_14048bcc0(void *guard);
void FUN_14048bdb0(void *family);

/* ext: OpenSSL ASN.1 — giữ nguyên tên. */
void   *ASN1_item_d2i(void **out, const void **pp, int len, const void *it);
void   *ASN1_item_new(const void *it);
int     ASN1_item_i2d(const void *val, void **pp, const void *it);
int     ASN1_OCTET_STRING_set(void *os, const void *data, int len);
int     ASN1_ENUMERATED_set(void *en, long value);
longlong ASN1_INTEGER_get(const void *in);
int     OPENSSL_sk_num(const void *sk);
void   *OPENSSL_sk_value(const void *sk, int idx);

/* ext: ASN.1 item templates (data symbols). */
extern const uint8_t DAT_141cf5e00;             /* ext: KM_EKEY_BLOB  (c010) */
extern const uint8_t DAT_141cf5e40;             /* ext: KM_KEY_BLOB    (bf00, c670) */
extern const uint8_t DAT_141cf5e80;             /* ext: KM_ROOT_OF_TRUST (ce90) */
extern const char DAT_141cf61b4[];              /* ext: "ID"  (2 B — d280 aad) */
extern const char DAT_141cf61b8[];              /* ext: "DATA" (4 B — d280 aad) */

/* ext: Qt5 opaque + logger (provided by qt_ghidra_compat.h; STYLE_GUIDE §5).
 * QtMsgType: 2 = qWarning, 3 = qCritical. */
/* ext: QUuid::toString — Ghidra 2432 (QString*); INFERRED free fn theo idiom
 * QString::number (TrustedCoreTee.cpp:674). */
QString *QUuid_toString(const QUuid *uuid);

/* ext: QByteArray idiom — Ghidra render QByteArray::fromRawData /
 * QByteArray::toStdString / QByteArray::constData / ~QByteArray trên struct
 * opaque (precedent AndroidDecryptTrustedCoreTee.cpp:355, AndroidDecryptT6Tee.cpp
 * :697, AndroidDecryptKinibiTee.cpp:232). Ghidra `*(int*)(ba + 4)` = QArrayData
 * .size → viết `.size()`. */

/* ext: QByteArray_toStdString (sret) — precedent TrustedCoreTee.cpp:68 /
 * T6Tee.cpp:102. */
MsvcStdString *QByteArray_toStdString(QByteArray *ba, MsvcStdString *out);

/* ---- helper nội bộ ---- */
namespace {

/* ext: MSVC SSO heap-free — Ghidra idiom lặp lại (1908-1917/1966-1975/
 * 2025-2034/2189-2198/2241-2264/2267-2290/2350-2362/2365-2377/2379-2392/
 * 2394-2403/2503-2508/2586-2598/2624-2633/2833-2842): if cap>0xF { p=data;
 * if cap+1>0xFFF p=*(data-8); check 0x1f<dist → throw; delete p; } */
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

/* Ghidra SSO-reset idiom (1861-1875/2048-2071/2252-2254): {data = 0, size = 0,
 * capacity = 0xF, byte0 = 0} — string rỗng inline. */
void msvcReset(MsvcStdString *s)
{
    s->u.heap_ptr = nullptr;
    s->size = 0;
    s->capacity = 0xF;
    s->u.inline_buf[0] = 0;
}

/* Ghidra move-4-words idiom (1889-1907 và các scan loop khác): dest ← temp
 * (4 word), reset temp, free heap temp. INFERRED: liveness free sau reset —
 * cap đã = 0xF nên freeMsvcStringHeap là no-op (fold theo §5); nhánh
 * `&local_150 == puVar10` (ctor ghi trực tiếp vào dest) = Ghidra noise. */
void moveMsvcStringWords(MsvcStdString *dest, MsvcStdString *temp)
{
    *dest = *temp;                              /* Ghidra: move 4 words */
    msvcReset(temp);
    freeMsvcStringHeap(temp->u.heap_ptr, temp->capacity);
}

/* Ghidra SSO-resolve idiom: cap > 0xF → heap_ptr, else inline_buf. */
const char *ssoData(const MsvcStdString *s)
{
    return (s->capacity > 0xF) ? s->u.heap_ptr : s->u.inline_buf;
}

/* Ghidra ce90 2497-2501/2563-2567/2580-2584: out ← MsvcString rỗng — cả
 * 4 word = {0, 0, 0, 0xF} + byte0 = 0 (chặt hơn msvcReset: word1 cũng 0). */
void msvcClear(MsvcStdString *s)
{
    s->u.heap_ptr = nullptr;
    *reinterpret_cast<uint64_t *>(s->u.inline_buf + 8) = 0;
    s->size = 0;
    s->capacity = 0xF;
    s->u.inline_buf[0] = 0;
}

/* Ghidra d280 segment-append idiom (2679-2687/2693-2705/2708-2719/
 * 2726-2737/2744-2755/2758-2769/2776-2787/2792-2803/2811-2822): nếu
 * (cap − size < n) → FUN_140305a70 grow+append (arg3 = noise byte local_58
 * chưa init — register noise); else re-resolve data (cap > 0xF → heap —
 * luôn đúng ở d280 vì cap ≥ 0x1f), memcpy n byte vào data+size, size += n,
 * NUL tại data[oldSize+n] (NUL bị segment kế tiếp ghi đè — chỉ NUL prefix
 * @0x1a + NUL cuối còn hiệu lực). INFERRED: helper = fold các nhánh
 * inline (char-pair "ID"/u32-LE/memmove/strncpy "DATA") của Ghidra. */
void aadAppend(MsvcStdString *hdr, const char *src, uint64_t n, uint8_t noise)
{
    if (hdr->capacity - hdr->size < n) {
        FUN_140305a70(hdr, n, static_cast<uint64_t>(noise), src, n);
        return;
    }
    char *data = const_cast<char *>(
        (hdr->capacity > 0xF) ? hdr->u.heap_ptr : hdr->u.inline_buf);
    uint64_t oldSize = hdr->size;
    memcpy(data + oldSize, src, static_cast<size_t>(n));
    hdr->size = oldSize + n;
    data[oldSize + n] = '\0';
}

} // namespace

namespace qunlocking {

/* ============================================================================
 * INFERRED structs (offset Ghidra param_2 / out slot):
 *
 * MdfppSpan (bf00 param_3 / c010 param_3): {void* data@+0x00, uint32 len@+0x08}
 *   — truyền cho ASN1_item_d2i(pp = &span.data, len).
 * MdfppKmKeyBlobOut (bf00 param_2, 0x28 B): {MsvcStdString keyBlob@+0x00,
 *   byte ok@+0x20} — DER KM_KEY_BLOB (field1 octet của blob parse).
 * MdfppEkeyBlob (c010 param_2, 0x90 B): {uint32 field0@+0x00 (=
 *   ASN1_INTEGER_get(blob->integer), Ghidra 1977/2043), pad, MsvcStdString
 *   iv@+0x08 (12 B — KM_TAG_EKEY_BLOB_IV 0x90001388), authTag@+0x28 (16 B —
 *   0x90001389), uniqKdm@+0x48 (0x90001392), ciphertext@+0x68 (field1 octet),
 *   byte ok@+0x88}.
 * MdfppRsaKeyMaterial (ce90 local_118 — out vft[5]): {int enum@+0x00,
 *   MsvcStdString key@+0x08 (0x20 B — ROT seed), byte flag@+0x28}.
 * ============================================================================ */

struct MdfppSpan {
    const void *data;     /* +0x00 */
    uint32_t    size;     /* +0x08 */
};

struct MdfppKmKeyBlobOut {
    MsvcStdString keyBlob;   /* +0x00 */
    uint8_t       ok;        /* +0x20 */
};

struct MdfppEkeyBlob {
    uint32_t       field0;    /* +0x00 — ASN1_INTEGER_get (Ghidra 1977) */
    uint32_t       pad04;
    MsvcStdString  iv;       /* +0x08 */
    MsvcStdString  authTag;  /* +0x28 */
    MsvcStdString  uniqKdm;   /* +0x48 */
    MsvcStdString  ciphertext;/* +0x68 */
    uint8_t        ok;        /* +0x88 */
};

struct MdfppRsaKeyMaterial {
    int           kind;       /* +0x00 (Ghidra local_118[0] — enum) */
    uint32_t      pad04;
    MsvcStdString key;       /* +0x08 (local_110 family — 0x20 B ROT seed) */
    uint8_t       flag;       /* +0x28 (Ghidra local_f0 — bool) */
    uint8_t       pad29[7];   /* +0x29 — tail padding → kích thước 0x30 */
};

/* MdfppBlob (d740 param_2 — INFERRED): {const void* data@+0x00, uint64 size@
 * +0x08}; Ghidra truncate con trỏ thành int (`(int)*param_2` @2875-2876).
 * size ≥ 0x20 (check @2864); 0x20 byte cuối = hash trailer (strip @2903-2909). */
struct MdfppBlob {
    const void *data;     /* +0x00 */
    uint64_t    size;     /* +0x08 */
};

/* ============================================================================
 * CAndroidDecryptMdfppKeymaster — vft INFERRED từ call-site (không có vftable
 * symbol): [1] +0x08 getUuid(QUuid* out) (cde0:2431 vcall), [4] +0x20
 * decryptBlob 7-arg (c670:2219-2223 vcall — trả MsvcStdString*), [5] +0x28
 * getRsaKeyMaterial(out MdfppRsaKeyMaterial*) (ce90:2485 vcall).
 * ============================================================================ */
class CAndroidDecryptMdfppKeymaster {
public:
    virtual ~CAndroidDecryptMdfppKeymaster();

    virtual QUuid *getUuid(QUuid *out);                    /* [1] +0x08 */

    /* [4] +0x20 — decrypt 7-arg (vcall c670:2223): (this, out string,
     * ciphertext, aad, iv, aadBaseCopy, authTag) → MsvcStdString* (temp). */
    virtual MsvcStdString *decryptKeyBlob(MsvcStdString *out,
                                          MsvcStdString *ct, MsvcStdString *aad,
                                          MsvcStdString *iv,
                                          MsvcStdString *aadBaseCopy,
                                          MsvcStdString *authTag);

    /* [5] +0x28 — rsa-material getter (vcall ce90:2485). */
    virtual bool getRsaKeyMaterial(MdfppRsaKeyMaterial *out);

    MdfppKmKeyBlobOut *parseKmKeyBlob(MdfppKmKeyBlobOut *out,
                                     const MdfppSpan *span);          /* bf00 */
    MdfppEkeyBlob *parseEkeyBlob(MdfppEkeyBlob *out,
                                 const MdfppSpan *span);             /* c010 */
    uint64_t decryptBlob(const MdfppSpan *kmSpan, longlong *params,
                         MsvcStdString *outKey);                      /* c670 REA */
    /* [5] +0x28 (INFERRED) — stub "not implemented": qCritical (type 3) +
     * vft[1] getUuid + QUuid::toString. Không caller trong src; return =
     * extraout_RAX & ~0xFF → INFERRED 0. */
    ulonglong rsaKeyMaterialNotImplemented();                         /* cde0 */
    MsvcStdString *generateRootOfTrust(MsvcStdString *out);          /* ce90 */
    MsvcStdString *appendU32AndSpan(MsvcStdString *out, uint32_t value,
                                    const MsvcStdString *span);      /* d1e0 */
    MsvcStdString *buildAad(MsvcStdString *out, MsvcStdString *rot,
                            MsvcStdString *appid, MsvcStdString *appdata,
                            MsvcStdString *uniq, int i);             /* d280 */
    ulonglong inspectKeymasterBlobInfo(MdfppBlob *blob);                   /* d740 */
};

/* ---- helper scan stack (c010 — Ghidra 1876-2037: 3 vòng lặp cùng idiom) ---- */
namespace {

/* Kết quả scan tag (INFERRED — fold 3 scan loop của c010). */
enum MdfppScanResult {
    MDFPP_SCAN_NOT_FOUND,   /* stack exhaust — không gặp tag */
    MDFPP_SCAN_NULL_ITEM,   /* item == null || *item == 0 (Ghidra break) */
    MDFPP_SCAN_NULL_OCTET,  /* octet value == null */
    MDFPP_SCAN_OK           /* gặp tag + copy octet → out */
};

/* Ghidra c010 scan idiom: duyet OPENSSL_sk tìm item có tag == expectedTag;
 * copy octet value vào out. INFERRED layout: item = {ASN1_INTEGER* tag@+0x00,
 * pad@+0x08, ASN1_OCTET_STRING* value@+0x10}; octet = {int len@+0x00, pad,
 * void* data@+0x10} (Ghidra 1885-1888: len = *piVar2, data = *(piVar2+2)).
 * Fold: Ghidra ghi temp (FUN_140484ff0) → move 4 words → reset temp →
 * free-after-reset (no-op, cap đã = 0xF) → ghi trực tiếp vào out. */
MdfppScanResult skFindOctetByTag(const void *sk, int expectedTag,
                                 MsvcStdString *out)
{
    int n = OPENSSL_sk_num(sk);
    for (int i = 0; i < n; ++i) {
        longlong *item = reinterpret_cast<longlong *>(OPENSSL_sk_value(sk, i));
        if (item == nullptr || *item == 0)                /* Ghidra 1882 */
            return MDFPP_SCAN_NULL_ITEM;
        if (ASN1_INTEGER_get(reinterpret_cast<const void *>(*item))
                != expectedTag)
            continue;                                     /* Ghidra 1928-1930 */
        longlong *octet = reinterpret_cast<longlong *>(item[2]);
        if (octet == nullptr)                             /* Ghidra 1886 */
            return MDFPP_SCAN_NULL_OCTET;
        const char *data = reinterpret_cast<const char *>(
            *reinterpret_cast<void **>(reinterpret_cast<char *>(octet) + 0x10));
        int len = *reinterpret_cast<int *>(octet);
        FUN_140484ff0(out, data, data + len);             /* Ghidra 1887-1888 */
        return MDFPP_SCAN_OK;
    }
    return MDFPP_SCAN_NOT_FOUND;
}

} // namespace

/* [VA: 0x14048bf00 | MOBILeditForensic.exe.c:758473 | FUN_14048bf00]
 * Reconstructed: qunlocking::CAndroidDecryptMdfppKeymaster::parseKmKeyBlob
 *   (INFERRED tên — helper parse KM_KEY_BLOB ASN.1; không caller trong src).
 * Original unit: AndroidDecryptMdfppKeymaster.cpp (literal QMessageLogger
 *   src 1763 — "…\qunlocking\AndroidDecryptMdfppKeymaster.cpp").
 * Ghidra: src/04:1740-1784. INFERRED: param_3 = span {data@+0x00, len@+0x08}
 *  truyền cho d2i(pp = &data, len); out = {MsvcStdString keyBlob@+0x00, byte
 *   ok@+0x20}; field1 của KM_KEY_BLOB = octet {len@+0, data@+0x10} → span
 *   (data, data+len) qua FUN_140484ff0 (word-move 4 words vào out, KHÔNG
 *   reset temp — heap chuyển quyền cho out). Guard {blob, 1} @1772-1773 →
 *   dtor FUN_14048bc90.
 */
MdfppKmKeyBlobOut *CAndroidDecryptMdfppKeymaster::parseKmKeyBlob(
        MdfppKmKeyBlobOut *out, const MdfppSpan *span)
{
    void *blob = nullptr;                                 /* Ghidra local_res20 */
    const void *pp = span->data;                          /* Ghidra local_40 */
    blob = ASN1_item_d2i(&blob, &pp, (int)span->size,
                        &DAT_141cf5e40);                  /* Ghidra 1759 —
                                                           * KM_KEY_BLOB */
    if (blob == nullptr) {
        /* QMessageLogger — AndroidDecryptMdfppKeymaster.cpp:240 (0xf0),
         * QtMsgType 2 */
        qWarning() << "d2i_KM_KEY_BLOB() failed";          /* Ghidra 1765 */
        out->ok = 0;                                      /* Ghidra 1769 */
        return out;
    }
    struct MdfppAsn1Guard { void *ptr; uint8_t on; } guard;  /* Ghidra 1772-1773
                                                             * local_38/local_30 */
    guard.ptr = blob;
    guard.on = 1;

    longlong *keyBlob = reinterpret_cast<longlong *>(blob);
    longlong *octet = reinterpret_cast<longlong *>(keyBlob[1]);  /* Ghidra 1774:
                                                                  * field1 */
    const char *data = reinterpret_cast<const char *>(
        *reinterpret_cast<void **>(reinterpret_cast<char *>(octet) + 0x10));
    int len = *reinterpret_cast<int *>(octet);
    MsvcStdString tmp;
    FUN_140484ff0(&tmp, data, data + len);               /* Ghidra 1775 */
    out->keyBlob = tmp;                                  /* Ghidra 1777-1780:
                                                          * move 4 words */
    out->ok = 1;                                        /* Ghidra 1781 */
    FUN_14048bc90(&guard);                              /* Ghidra 1782 */
    return out;
}

/* [VA: 0x14048c010 | MOBILeditForensic.exe.c:758520 | FUN_14048c010]
 * Reconstructed: qunlocking::CAndroidDecryptMdfppKeymaster::parseEkeyBlob
 *   (INFERRED tên — caller duy nhất c670:2153).
 * Original unit: AndroidDecryptMdfppKeymaster.cpp (literal QMessageLogger
 *   src 1848/1934/1992/2004/2077).
 * Ghidra: src/04:1786-2089. INFERRED: KM_EKEY_BLOB = {integer@field0,
 *   ciphertext octet@field1, tagged stack@field2}; 3 scan loop tìm tag
 *   0x90001388/0x90001389/0x90001392 (KM_TAG_EKEY_BLOB_IV/AUTH_TAG/UNIQ_KDM,
 *   structs.h §KM_TAG) — IV phải 0xC B, AUTH_TAG phải 0x10 B, UNIQ không
 *   check size. UNIQ exhaust → VẪN tới ct assembly (asymmetry với 2 loop kia —
 *   faithful @2037-2038). Field0 = ASN1_INTEGER_get(blob->integer) (Ghidra
 *   1977 staging local_158 → 2043). Ghi chú: Ghidra stack-slot naming lẫn
 *   lộn (working family spill local_138..0x158 + staging) — recon = 4
 *   MsvcStdString local, word-move vào out tại assembly (Ghidra 2043-2072);
 *   fail path chỉ đặt ok = 0 (field giữ giá trị cũ — caller chỉ đọc khi ok).
 */
MdfppEkeyBlob *CAndroidDecryptMdfppKeymaster::parseEkeyBlob(
        MdfppEkeyBlob *out, const MdfppSpan *span)
{
    void *blob = nullptr;                                 /* Ghidra local_res20 */
    const void *pp = span->data;                          /* Ghidra local_a0 */
    blob = ASN1_item_d2i(&blob, &pp, (int)span->size,
                        &DAT_141cf5e00);                  /* Ghidra 1844 —
                                                           * KM_EKEY_BLOB */
    if (blob == nullptr) {
        /* QMessageLogger — AndroidDecryptMdfppKeymaster.cpp:198 (0xc6),
         * QtMsgType 2 */
        qWarning() << "MDFPP d2i_KM_EKEY_BLOB() failed";   /* Ghidra 1850 */
        out->ok = 0;                                      /* Ghidra 1854 */
        return out;
    }
    struct MdfppAsn1Guard { void *ptr; uint8_t on; } guard;  /* Ghidra 1857-1858
                                                             * local_98/local_90 */
    guard.ptr = blob;
    guard.on = 1;

    longlong *ekey = reinterpret_cast<longlong *>(blob);
    const void *sk = reinterpret_cast<const void *>(ekey[2]);  /* Ghidra 1876 */

    /* Ghidra 1859-1875: 4 working family rỗng (SSO) + integer staging. */
    MsvcStdString ivWork, authWork, uniqWork, ctWork;

    /* Ghidra 1876-1937: scan IV — tag 0x90001388, size phải == 0xC. */
    if (skFindOctetByTag(sk, static_cast<int>(0x90001388), &ivWork)
            != MDFPP_SCAN_OK || ivWork.size != 0xC) {
        /* QMessageLogger — AndroidDecryptMdfppKeymaster.cpp:208 (0xd0) */
        qWarning() << "Failed getting km param KM_TAG_EKEY_BLOB_IV";  /* 1936 */
        out->ok = 0;
        goto labCleanup;
    }
    /* Ghidra 1938-1996: scan AUTH_TAG — tag 0x90001389, size phải == 0x10. */
    if (skFindOctetByTag(sk, static_cast<int>(0x90001389), &authWork)
            != MDFPP_SCAN_OK || authWork.size != 0x10) {
        /* QMessageLogger — AndroidDecryptMdfppKeymaster.cpp:213 (0xd5) */
        qWarning() << "Failed getting km param KM_TAG_EKEY_BLOB_AUTH_TAG"; /* 1995 */
        out->ok = 0;
        goto labCleanup;
    }
    /* Ghidra 1977-1978: integer staging — field0 = ASN1_INTEGER_get(*blob). */
    out->field0 = static_cast<uint32_t>(ASN1_INTEGER_get(ekey));

    /* Ghidra 1997-2037: scan UNIQ — tag 0x90001392, không size check.
     * Exhaust/item-null/octet-null → fail 0xdc; OK → uniqWork. */
    MdfppScanResult ru = skFindOctetByTag(sk, static_cast<int>(0x90001392),
                                          &uniqWork);
    if (ru == MDFPP_SCAN_NULL_ITEM || ru == MDFPP_SCAN_NULL_OCTET) {
        /* QMessageLogger — AndroidDecryptMdfppKeymaster.cpp:220 (0xdc) */
        qWarning() << "Failed getting km param KM_TAG_EKEY_BLOB_UNIQ_KDM"; /* 2007 */
        out->ok = 0;
        goto labCleanup;
    }
    /* NOT_FOUND → uniqWork rỗng, vẫn tới assembly (Ghidra 2037-2038). */

    /* Ghidra 2038-2074: ciphertext = field1 octet; guard data != null &&
     * len != 0 ( else → 0xe1). */
    longlong *octet = reinterpret_cast<longlong *>(ekey[1]);
    const char *ctData = reinterpret_cast<const char *>(
        *reinterpret_cast<void **>(reinterpret_cast<char *>(octet) + 0x10));
    int ctLen = *reinterpret_cast<int *>(octet);
    if (ctData == nullptr || ctLen == 0) {
        /* QMessageLogger — AndroidDecryptMdfppKeymaster.cpp:225 (0xe1) */
        qWarning() << "Invalid ekey data";                  /* Ghidra 2079 */
        out->ok = 0;
        goto labCleanup;
    }
    FUN_140484ff0(&ctWork, ctData, ctData + ctLen);       /* Ghidra 2041 */

    /* Ghidra 2043-2072: assemble out (word-move 4 fields + ok = 1). */
    out->iv = ivWork;
    out->authTag = authWork;
    out->uniqKdm = uniqWork;
    out->ciphertext = ctWork;
    out->ok = 1;                                          /* Ghidra 2072 */

labCleanup:
    /* Ghidra 2085-2088: family dtor + ASN.1 guard dtor. INFERRED: bdb0 giải
     * phóng working family spill (region local_158); out->* giữ word-copy
     * alias — Ghidra spill-slot noise, không deep-copy. */
    FUN_14048bdb0(reinterpret_cast<void *>(&ivWork));
    FUN_14048bcc0(&guard);
    return out;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CAndroidDecryptMdfppKeymaster::decryptBlob (VA: 0x14048c670)
 * Original Unit : AndroidDecryptMdfppKeymaster.cpp
 * Source Line   : MOBILeditForensic.exe.c:758826
 * REA Evidence  : ev_ecd7788dbe172cdc71d79d954083f98879cc3cc52674a52837883d226a3778ed
 * Role          : Samsung Knox MDFPP ASN.1 KM_EKEY_BLOB unwrapper with 8 Root-of-Trust AAD combinations & d2i_KM_KEY_BLOB parser
 * EVIDENCE      : structs.h §7 alias MdfppKeymaster_decryptKeyBlob = FUN_14048c670.
 * Ghidra: src/04:2098-2409.
 *   1. parseEkeyBlob(&ekey, kmSpan) (FUN_14048c010); !ekey.ok → qWarning line 0x7e (126) + return 0.
 *   2. generateRootOfTrust(&rot) (FUN_14048ce90); rot.size == 0 → qWarning line 0x84 (132) + return 0.
 *   3. Dựng aadBase = u32le(ekey.field0) || ekey.uniqKdm (inlined appendU32AndSpan @2179-2198);
 *      aadBase.size == 0 → qWarning line 0x8a (138) + return 0.
 *   4. Trích KM_TAG_APPLICATION_ID (0x90000259) và KM_TAG_APPLICATION_DATA (0x900002bc)
 *      từ params qua FUN_14047ed10.
 *   5. Thử tối đa 8 vòng (i = 0..7, dừng ngay khi decrypted.size != 0):
 *      aad = buildAad(&aadTmp, &rot, &appId, &appData, &ekey.uniqKdm, i) (FUN_14048d280);
 *      this->vft[+0x20](&decTmp, &ekey.ciphertext, aad, &ekey.iv, &aadBase, &ekey.authTag)
 *      (decryptKeyBlob 7-arg); move kết quả vào decrypted.
 *   6. Nếu decrypted.size == 0 → qWarning line 0x99 (153) + return 0.
 *   7. Parse DER KM_KEY_BLOB trên decrypted qua ASN1_item_d2i(..., &DAT_141cf5e40)
 *      (inlined parseKmKeyBlob @2303-2333; lỗi d2i → qWarning line 0xf0 = 240);
 *      nếu parse fail → qWarning line 0x9f (159) + return 0; ngược lại gán
 *      keyBlob octet vào outKey (FUN_14030e920) và trả 1.
 * ========================================================================== */
uint64_t CAndroidDecryptMdfppKeymaster::decryptBlob(
        const MdfppSpan *kmSpan, longlong *params, MsvcStdString *outKey)
{
    uint64_t result = 0;
    MdfppEkeyBlob ekey;
    parseEkeyBlob(&ekey, kmSpan);                         /* Ghidra 2153 */

    if (ekey.ok == 0) {
        /* QMessageLogger — AndroidDecryptMdfppKeymaster.cpp:126 (0x7e), QtMsgType 2 */
        qWarning() << "Failed parsing MDFPP ekey blob";   /* Ghidra 2159 */
        return 0;
    }

    MsvcStdString rot;
    msvcClear(&rot);
    generateRootOfTrust(&rot);                            /* Ghidra 2166 */

    if (rot.size == 0) {
        /* QMessageLogger — AndroidDecryptMdfppKeymaster.cpp:132 (0x84), QtMsgType 2 */
        qWarning() << "Failed generating ROT";            /* Ghidra 2172 */
    }
    else {
        /* Ghidra 2179-2198: aadBase = u32le(ekey.field0) + ekey.uniqKdm
         * (inlined appendU32AndSpan). */
        MsvcStdString aadBase;
        msvcClear(&aadBase);
        {
            MsvcStdString prefix4;
            *reinterpret_cast<uint64_t *>(prefix4.u.inline_buf) =
                static_cast<uint64_t>(ekey.field0);
            *reinterpret_cast<uint64_t *>(prefix4.u.inline_buf + 8) = 0;
            prefix4.size = 4;
            prefix4.capacity = 0xF;
            void *appended = FUN_1403137b0(
                &prefix4, ssoData(&ekey.uniqKdm), ekey.uniqKdm.size);
            FUN_140293c50(&aadBase, appended);
            freeMsvcStringHeap(prefix4.u.heap_ptr, prefix4.capacity);
        }

        if (aadBase.size == 0) {
            /* QMessageLogger — AndroidDecryptMdfppKeymaster.cpp:138 (0x8a), QtMsgType 2 */
            qWarning() << "Failed getting MDFPP aad";     /* Ghidra 2204 */
        }
        else {
            MsvcStdString decrypted;
            msvcClear(&decrypted);

            MsvcStdString appId;
            MsvcStdString appData;
            msvcClear(&appId);
            msvcClear(&appData);
            FUN_14047ed10(params, &appId, 0x90000259U, &PTR_143021428);   /* 2215 */
            FUN_14047ed10(params, &appData, 0x900002BCU, &PTR_143021428); /* 2216 */

            /* Ghidra 2217-2266: thử 8 tổ hợp Root-of-Trust AAD (i = 0..7). */
            for (uint32_t i = 0; i < 8; ++i) {
                if (decrypted.size != 0)
                    break;
                MsvcStdString aad;
                msvcClear(&aad);
                MsvcStdString *aadPtr = buildAad(
                    &aad, &rot, &appId, &appData, &ekey.uniqKdm,
                    static_cast<int>(i));                 /* Ghidra 2220 */

                MsvcStdString decTmp;
                msvcClear(&decTmp);
                MsvcStdString *decRes = decryptKeyBlob(
                    &decTmp, &ekey.ciphertext, aadPtr, &ekey.iv,
                    &aadBase, &ekey.authTag);             /* vft[+0x20] @2223 */

                if (&decrypted != decRes) {
                    freeMsvcStringHeap(decrypted.u.heap_ptr, decrypted.capacity);
                    decrypted = *decRes;
                    msvcReset(decRes);
                }
                freeMsvcStringHeap(decTmp.u.heap_ptr, decTmp.capacity);
                msvcReset(&decTmp);
                freeMsvcStringHeap(aad.u.heap_ptr, aad.capacity);
            }

            freeMsvcStringHeap(appData.u.heap_ptr, appData.capacity);
            msvcReset(&appData);
            freeMsvcStringHeap(appId.u.heap_ptr, appId.capacity);

            if (decrypted.size == 0) {
                /* QMessageLogger — AndroidDecryptMdfppKeymaster.cpp:153 (0x99), QtMsgType 2 */
                qWarning() << "Failed getting MDFPP decrypted key"; /* 2296 */
            }
            else {
                /* Ghidra 2303-2333: inlined parseKmKeyBlob trên decrypted. */
                const void *pp = ssoData(&decrypted);
                void *kmAsn1 = nullptr;
                void *parsed = ASN1_item_d2i(
                    &kmAsn1, &pp, static_cast<int>(decrypted.size),
                    &DAT_141cf5e40);                      /* Ghidra 2308 */

                MsvcStdString parsedKey;
                msvcClear(&parsedKey);
                bool parseOk = false;

                if (parsed == nullptr) {
                    /* QMessageLogger — AndroidDecryptMdfppKeymaster.cpp:240 (0xf0), QtMsgType 2 */
                    qWarning() << "d2i_KM_KEY_BLOB() failed"; /* Ghidra 2315 */
                }
                else {
                    struct MdfppAsn1Guard { void *ptr; uint8_t on; } kmGuard;
                    kmGuard.ptr = kmAsn1;
                    kmGuard.on = 1;
                    longlong *kmFields = reinterpret_cast<longlong *>(kmAsn1);
                    longlong *octet = reinterpret_cast<longlong *>(kmFields[1]);
                    const char *octData = reinterpret_cast<const char *>(
                        *reinterpret_cast<void **>(
                            reinterpret_cast<char *>(octet) + 0x10));
                    int octLen = *reinterpret_cast<int *>(octet);
                    MsvcStdString octTmp;
                    FUN_140484ff0(&octTmp, octData, octData + octLen); /* 2325 */
                    parsedKey = octTmp;
                    parseOk = true;
                    FUN_14048bc90(&kmGuard);              /* Ghidra 2332 */
                }

                if (!parseOk) {
                    /* QMessageLogger — AndroidDecryptMdfppKeymaster.cpp:159 (0x9f), QtMsgType 2 */
                    qWarning() << "Failed parsing MDFPP decrypted key"; /* 2339 */
                }
                else {
                    FUN_14030e920(outKey, &parsedKey);    /* Ghidra 2346 */
                    result = 1;
                    freeMsvcStringHeap(parsedKey.u.heap_ptr, parsedKey.capacity);
                    msvcReset(&parsedKey);
                }
            }

            freeMsvcStringHeap(decrypted.u.heap_ptr, decrypted.capacity);
            msvcReset(&decrypted);
        }

        freeMsvcStringHeap(aadBase.u.heap_ptr, aadBase.capacity);
        msvcReset(&aadBase);
    }

    freeMsvcStringHeap(rot.u.heap_ptr, rot.capacity);
    FUN_14048bdb0(&ekey);                                 /* Ghidra 2406 */
    return result;
}

/* [VA: 0x14048cde0 | MOBILeditForensic.exe.c:759141 | FUN_14048cde0]
 * Reconstructed: qunlocking::CAndroidDecryptMdfppKeymaster::
 *   rsaKeyMaterialNotImplemented (INFERRED — slot [5]/stub "not implemented":
 *   message + vft[1] getUuid + QUuid::toString; không caller trong src).
 * Original unit: AndroidDecryptMdfppKeymaster.cpp (literal QMessageLogger
 *   src 2428).
 * Ghidra: src/04:2411-2440. INFERRED: logger type 3 → qCritical; vft[1]
 *   (param_1, local_18) = getUuid(this, &uuid); QUuid::toString → QString →
 *   operator<<; QString dtor + stream dtor = RAII fold. Return = extraout_RAX
 *   & ~0xFF (Ghidra 2435/2439 — garbage) → INFERRED 0.
 */
ulonglong CAndroidDecryptMdfppKeymaster::rsaKeyMaterialNotImplemented()
{
    /* QMessageLogger — AndroidDecryptMdfppKeymaster.cpp:169 (0xa9),
     * QtMsgType 3 */
    QUuid uuid;                                           /* Ghidra local_18 */
    qCritical() << "Get RSA key material not implemented: ";  /* Ghidra 2430 */
    getUuid(&uuid);                                      /* vft[1] — Ghidra 2431 */
    qCritical() << *QUuid_toString(&uuid);               /* Ghidra 2432-2433 */
    return 0;                                             /* Ghidra 2435/2439
                                                            * extraout & ~0xFF
                                                            * → INFERRED 0 */
}

/* [VA: 0x14048ce90 | MOBILeditForensic.exe.c:759173 | FUN_14048ce90]
 * Reconstructed: qunlocking::CAndroidDecryptMdfppKeymaster::
 *   generateRootOfTrust (INFERRED tên — build DER KM_ROOT_OF_TRUST từ
 *   {kind, key 0x20 B, flag} của vft[5]; caller duy nhất: c670 decryptBlob).
 * Original unit: AndroidDecryptMdfppKeymaster.cpp (literal QMessageLogger
 *   src 2491/2557/2574).
 * Ghidra: src/04:2442-2600. INFERRED: param_1 = this, param_2 = sret out;
 *   vft[5](this, &mat) → mat = MdfppRsaKeyMaterial {kind, key (MsvcString —
 *   slot naming Ghidra local_110/local_100/local_f8 lộn, semantics =
 *   SSO family), flag}. Root-of-trust ASN.1 = 4 slot: [0] OCTET key(0x20),
 *   [1] word = (byte)−flag (Ghidra 2529 — render thiếu operand; INFERRED
 *   reserved/zero), [2] ENUMERATED kind, [3] OCTET salt(0x20 số 0 —
 *   local_c0 family zero @2517-2520). i2d 2-pass: pass1 = length (check
 *   < 0x81 = buffer 0x80 B local_98 family zero @2530-2545), pass2 =
 *   encode vào cursor; out ← [buf, buf+len) qua FUN_140484ff0. Guard
 *   {root, 1} @2511-2512 → dtor FUN_14048bcf0. Mọi fail path → out rỗng
 *   (msvcClear) + free key heap @2503-2508/2586-2598 (common tail).
 */
MsvcStdString *CAndroidDecryptMdfppKeymaster::generateRootOfTrust(
        MsvcStdString *out)
{
    /* Ghidra 2485: vft[5](this, &mat) — rsa/key-material getter. */
    MdfppRsaKeyMaterial mat;
    getRsaKeyMaterial(&mat);

    void *root = ASN1_item_new(&DAT_141cf5e80);          /* Ghidra 2486 */
    if (root == nullptr) {
        /* QMessageLogger — AndroidDecryptMdfppKeymaster.cpp:261 (0x105),
         * QtMsgType 2 */
        qWarning() << "KM_ROOT_OF_TRUST_new failed";      /* Ghidra 2493 */
        msvcClear(out);                                  /* Ghidra 2497-2501 */
    }
    else {
        struct MdfppAsn1Guard { void *ptr; uint8_t on; } guard;
                                                          /* Ghidra 2511-2512
                                                           * local_128/local_120 */
        guard.ptr = root;
        guard.on = 1;
        longlong *rootFields = reinterpret_cast<longlong *>(root);

        /* Ghidra 2513-2520: 2 buffer 0x20 B zero (key local_e0 family,
         * salt local_c0 family). Ghidra 2521-2525: SSO-resolve key string,
         * memcpy(&keyBuf, data, key.size). */
        uint8_t keyBuf[0x20];
        uint8_t saltBuf[0x20];
        memset(keyBuf, 0, sizeof(keyBuf));
        memset(saltBuf, 0, sizeof(saltBuf));
        const char *keyData = ssoData(&mat.key);
        memcpy(keyBuf, keyData, mat.key.size);            /* Ghidra 2525 */

        int rc = ASN1_OCTET_STRING_set(
            reinterpret_cast<void *>(rootFields[0]), keyBuf, 0x20); /* 2526 */
        if (rc != 0
            || (rc = ASN1_ENUMERATED_set(
                    reinterpret_cast<void *>(rootFields[2]), mat.kind),
                rc != 0)                                  /* Ghidra 2527 */
            || (rc = ASN1_OCTET_STRING_set(
                    reinterpret_cast<void *>(rootFields[3]), saltBuf, 0x20),
                rc != 0)) {                              /* Ghidra 2528 */
            /* Ghidra 2572-2585: set fail → logger 0x113 + out rỗng. */
            /* QMessageLogger — AndroidDecryptMdfppKeymaster.cpp:275 (0x113) */
            qWarning() << "Failed setting root of trust";  /* Ghidra 2576 */
            msvcClear(out);                              /* Ghidra 2580-2584 */
            FUN_14048bcf0(&guard);                      /* Ghidra 2585 */
        }
        else {
            /* Ghidra 2529: rootFields[1] = (ulonglong)(byte) − (flag != 0)
             * — render thiếu operand (INFERRED: byte-cast của flag ⇒ nếu
             * flag ∈ {0,1} kết quả = 0). Field reserved — semantics UNKNOWN. */
            rootFields[1] = static_cast<ulonglong>(
                                static_cast<unsigned char>(mat.flag))
                          - static_cast<ulonglong>(mat.flag != '\0');

            /* Ghidra 2530-2546: buffer encode 0x80 B zero (local_98 family)
             * + cursor = &buf. */
            uint8_t encBuf[0x80];
            memset(encBuf, 0, sizeof(encBuf));
            void *cursor = encBuf;                         /* Ghidra 2546 */

            int len = ASN1_item_i2d(root, nullptr, &DAT_141cf5e80);
                                                              /* Ghidra 2547 —
                                                               * pass 1: length */
            if (len < 0x81                               /* Ghidra 2548 */
                && (len = ASN1_item_i2d(root, &cursor, &DAT_141cf5e80),
                    0 < len)                            /* Ghidra 2549 */
                && cursor != nullptr) {                   /* Ghidra 2550 */
                FUN_140484ff0(out, encBuf,
                              encBuf + len);              /* Ghidra 2551 */
                FUN_14048bcf0(&guard);                   /* Ghidra 2552 */
            }
            else {
                /* QMessageLogger — AndroidDecryptMdfppKeymaster.cpp:284
                 * (0x11c), QtMsgType 2 */
                qWarning() << "i2d_KM_ROOT_OF_TRUST() failed"; /* Ghidra 2559 */
                msvcClear(out);                          /* Ghidra 2563-2567 */
                FUN_14048bcf0(&guard);                   /* Ghidra 2568 */
            }
        }
    }
    /* Ghidra 2502-2508/2586-2598 + 2593-2595: common tail — free key string
     * heap (SSO idiom). */
    freeMsvcStringHeap(mat.key.u.heap_ptr, mat.key.capacity);
    return out;
}

/* [VA: 0x14048d1e0 | MOBILeditForensic.exe.c:759334 | FUN_14048d1e0]
 * Reconstructed: qunlocking::CAndroidDecryptMdfppKeymaster::appendU32AndSpan
 *   (INFERRED tên — helper ghi u32 LE + append span; KHÔNG caller trong src).
 * Original unit: AndroidDecryptMdfppKeymaster.cpp (KHÔNG có logger trong thân
 *   hàm — unit path chỉ từ dải VA contiguous 0x14048bf00..d740 + literal
 *   QMessageLogger các hàm kề bf00/c010/c670/cde0/ce90/d740).
 * Ghidra: src/04:2602-2635. INFERRED: param_1 = this (unused), param_2 =
 *   sret out, param_3 = u32 value, param_4 = span string. Body: temp string
 *   {word0 = zero-extend(value), word1 = 0, size = 4, cap = 0xF} +
 *   FUN_1403137b0(temp, ssoData(span), span->size) + FUN_140293c50(out, temp)
 *   + free temp heap (SSO idiom 2624-2632). Return = out (2634).
 */
MsvcStdString *CAndroidDecryptMdfppKeymaster::appendU32AndSpan(
        MsvcStdString *out, uint32_t value, const MsvcStdString *span)
{
    /* Ghidra 2614-2617: temp = {word0 = zero-extend(value), 0, size = 4,
     * cap = 0xF} — MsvcString SSO chứa u32 LE. */
    MsvcStdString temp;
    *reinterpret_cast<uint64_t *>(temp.u.inline_buf) =
        static_cast<uint64_t>(value);                     /* Ghidra 2617 */
    *reinterpret_cast<uint64_t *>(temp.u.inline_buf + 8) = 0; /* Ghidra 2614 */
    temp.size = 4;                                       /* Ghidra 2615 */
    temp.capacity = 0xF;                               /* Ghidra 2616 */

    /* Ghidra 2618-2622: SSO-resolve span + append span->size byte. */
    const char *spanData = ssoData(span);
    void *res = FUN_1403137b0(&temp, spanData, span->size); /* Ghidra 2622 */

    /* Ghidra 2623: copy-assign out ← temp. */
    FUN_140293c50(out, res);

    /* Ghidra 2624-2632: free temp heap (SSO idiom). */
    freeMsvcStringHeap(temp.u.heap_ptr, temp.capacity);
    return out;                                          /* Ghidra 2634 */
}

/* [VA: 0x14048d280 | MOBILeditForensic.exe.c:759370 | FUN_14048d280]
 * Reconstructed: qunlocking::CAndroidDecryptMdfppKeymaster::buildAad
 *   (INFERRED tên — build AAD = prefix "MDFPP HW Keymaster HEK v20" + rot +
 *   ["ID" + len32 + appid] + ["DATA" + len32 + appdata] + [len32(i) nếu
 *   i ≠ 0] + uniq, rồi QCryptographicHash::hash → QByteArray_toStdString).
 * Original unit: AndroidDecryptMdfppKeymaster.cpp (KHÔNG logger — unit path
 *   như appendU32AndSpan).
 * Ghidra: src/04:2637-2844. INFERRED: param_1 = this (unused), param_2 =
 *   sret out, param_3 = rot, param_4 = appid, param_5 = appdata, param_6 =
 *   uniq, param_7 = i (vòng Root-of-Trust AAD combination 0..7 của c670 —
 *   REA role "8 Root-of-Trust AAD combinations"). Caller: c670 @2196-2200.
 * Buffer: operator new(0x20) + stack MsvcString header {ptr = buf, word1 = 0,
 *   size = 0x1b, cap = 0x1f} + prefix 26 chars + NUL @0x1a (Ghidra 2666-2673
 *   — 3 qword LE "MDFPP WH"/" Keymast"/"er HEK v" + u16 "20" @0x18 + NUL đôi
 *   @2672-2673 = noise, fold). size init 0x1b = 26 chars + NUL. Ghi NUL sau
 *   mỗi segment (bị segment kế ghi đè — chỉ NUL prefix @0x1a + NUL cuối còn
 *   hiệu lực).
 */
MsvcStdString *CAndroidDecryptMdfppKeymaster::buildAad(
        MsvcStdString *out, MsvcStdString *rot, MsvcStdString *appid,
        MsvcStdString *appdata, MsvcStdString *uniq, int i)
{
    /* Ghidra 2660-2663: stack header rỗng. */
    MsvcStdString hdr;
    hdr.u.heap_ptr = nullptr;
    *reinterpret_cast<uint64_t *>(hdr.u.inline_buf + 8) = 0;
    hdr.size = 0;
    hdr.capacity = 0;

    /* Ghidra 2664-2673: buffer 0x20 B + header {ptr, 0, size = 0x1b,
     * cap = 0x1f} + prefix. */
    char *buf = static_cast<char *>(FUN_140e361a4(0x20));   /* Ghidra 2664 */
    hdr.u.heap_ptr = buf;
    hdr.capacity = 0x1F;                                  /* Ghidra 2665 */
    *reinterpret_cast<uint64_t *>(buf)      = 0x574820505046444d; /* "MDFPP WH" */
    *reinterpret_cast<uint64_t *>(buf + 8)  = 0x7473616d79654b20; /* " Keymast" */
    *reinterpret_cast<uint64_t *>(buf + 16) = 0x76204b4548207265;  /* "er HEK v" */
    *reinterpret_cast<uint16_t *>(buf + 24) = 0x3032;              /* "20" */
    buf[0x1A] = '\0';                                     /* Ghidra 2670 */
    hdr.size = 0x1B;                                      /* Ghidra 2671 */

    /* Ghidra local_58: byte stack chưa init — arg3 (reservedNoise) của
     * FUN_140305a70; giữ faithful. */
    uint8_t noiseSlot = 0;

    /* Segment rot (param_3) — Ghidra 2674-2688: guard size != 0 +
     * SSO-resolve; size < 5 ⟺ cap − size = 4 < n → inline memmove @buf+0x1b
     * (= buf + size) + NUL; size ≥ 5 → FUN_140305a70 — idiom = aadAppend. */
    uint64_t rotSize = rot->size;
    if (rotSize != 0) {
        const char *rotData = ssoData(rot);                /* Ghidra 2676-2678 */
        aadAppend(&hdr, rotData, rotSize, noiseSlot);      /* Ghidra 2679-2687 */
    }

    /* Segment appid (param_4) — Ghidra 2690-2739: guard size != 0;
     * "ID" (DAT_141cf61b4, 2 B) + u32le(size) (staging local_50[0]
     * @2691-2692) + data. */
    if (appid->size != 0) {
        uint32_t stage = static_cast<uint32_t>(appid->size);
        aadAppend(&hdr, DAT_141cf61b4, 2, noiseSlot);       /* Ghidra 2693-2706 */
        aadAppend(&hdr, reinterpret_cast<const char *>(&stage), 4,
                  noiseSlot);                               /* Ghidra 2708-2720 */
        const char *appidData = ssoData(appid);             /* Ghidra 2722-2725 */
        aadAppend(&hdr, appidData, appid->size, noiseSlot); /* Ghidra 2726-2738 */
    }

    /* Segment appdata (param_5) — Ghidra 2741-2789: "DATA" (DAT_141cf61b8,
     * 4 B — inline path builtin_strncpy @2754) + u32le(size) + data. */
    if (appdata->size != 0) {
        uint32_t stage = static_cast<uint32_t>(appdata->size);
        aadAppend(&hdr, DAT_141cf61b8, 4, noiseSlot);       /* Ghidra 2744-2756 */
        aadAppend(&hdr, reinterpret_cast<const char *>(&stage), 4,
                  noiseSlot);                               /* Ghidra 2758-2770 */
        const char *appdataData = ssoData(appdata);         /* Ghidra 2772-2775 */
        aadAppend(&hdr, appdataData, appdata->size, noiseSlot); /* Ghidra 2776-2788 */
    }

    /* Segment i (param_7) — Ghidra 2791-2805: guard i != 0; u32le(i)
     * (staging &param_7 @2793/2802). */
    if (i != 0) {
        int i32 = i;
        aadAppend(&hdr, reinterpret_cast<const char *>(&i32), 4, noiseSlot);
    }

    /* Segment uniq (param_6) — Ghidra 2807-2823: SSO-resolve + append raw,
     * KHÔNG guard size. */
    {
        const char *uniqData = ssoData(uniq);              /* Ghidra 2808-2810 */
        aadAppend(&hdr, uniqData, uniq->size, noiseSlot); /* Ghidra 2811-2822 */
    }

    /* Ghidra 2824-2832: SSO-resolve buffer (cap = 0x1f > 0xF → heap branch)
     * → QByteArray::fromRawData(data, size — Ghidra drop size arg) →
     * QCryptographicHash::hash (algo UNKNOWN — slot local_40/local_50/AVar4
     * jumble) → QByteArray_toStdString → *out. ~QByteArray ×2 @2831-2832 =
     * RAII fold (STYLE_GUIDE §5). */
    const char *resolved = ssoData(&hdr);
    QByteArray raw = QByteArray::fromRawData(
        resolved, static_cast<int>(hdr.size));             /* Ghidra 2828 */
    QByteArray digest;                                     /* Ghidra local_res20 */
    QCryptographicHash::hash(&digest, &raw, 0);            /* Ghidra 2829:
                                                            * algo UNKNOWN */
    QByteArray_toStdString(&digest, out);                  /* Ghidra 2830 */

    /* Ghidra 2833-2841: free buffer (SSO heap-free idiom — cap > 0xF). */
    freeMsvcStringHeap(hdr.u.heap_ptr, hdr.capacity);
    return out;                                            /* Ghidra 2843 */
}

/* [VA: 0x14048d740 | MOBILeditForensic.exe.c:759580 | FUN_14048d740]
 * Reconstructed: qunlocking::CAndroidDecryptMdfppKeymaster::
 *   inspectKeymasterBlobInfo (INFERRED tên — verify hash trailer 0x20 B cuối
 *   keyblob rồi strip; member style precedent TrustedCoreTee.cpp:632-694 cùng
 *   tên vft slot [6] của base).
 * Original unit: AndroidDecryptMdfppKeymaster.cpp (literal QMessageLogger
 *   src 2867/2894).
 * Ghidra: src/04:2846-2915. INFERRED: param_1 = this (unused), param_2 =
 *   MdfppBlob {data@0, size@8}; Ghidra truncate con trỏ thành int
 *   (`(int)*param_2` @2875-2876 — noise). body = fromRawData(data, size−0x20)
 *   (Ghidra drop size — INFERRED theo semantics strip trailer), trailer =
 *   fromRawData(data + size − 0x20, 0x20). hash(body) (algo UNKNOWN) so sánh
 *   `*(int*)(*(longlong*)digest + 4)` = QArrayData.size của digest vs trailer
 *   + memcmp constData ×2. Match → strip: min-idiom @2903-2909 (saturating
 *   sub — noise vì size ≥ 0x20 đã guarantee @2864) + `*param_2 = *param_2`
 *   @2908 = no-op giữ word0 (data ptr); param_2[1] = size mới; return 1.
 *   Mismatch → logger 0xb8 → 0; size < 0x20 → logger 0xb0 → garbage&~0xFF
 *   @2873 (INFERRED 0). ~QByteArray ×3 = RAII fold.
 */
ulonglong CAndroidDecryptMdfppKeymaster::inspectKeymasterBlobInfo(
        MdfppBlob *blob)
{
    if (blob->size < 0x20) {                               /* Ghidra 2864 */
        /* QMessageLogger — AndroidDecryptMdfppKeymaster.cpp:176 (0xb0),
         * QtMsgType 2 */
        qWarning() << "Keymaster keyblob is too small";    /* Ghidra 2869 */
        return 0;                                          /* Ghidra 2873:
                                                            * extraout & ~0xFF
                                                            * → INFERRED 0 */
    }
    /* Ghidra 2875-2876: body/trailer split. */
    QByteArray body = QByteArray::fromRawData(
        static_cast<const char *>(blob->data),
        static_cast<int>(blob->size - 0x20));
    QByteArray trailer = QByteArray::fromRawData(
        static_cast<const char *>(
            static_cast<const char *>(blob->data) + blob->size - 0x20),
        0x20);
    QByteArray digest;                                     /* Ghidra local_res20 */
    QCryptographicHash::hash(&digest, &body, 0);            /* Ghidra 2877:
                                                            * algo UNKNOWN */

    /* Ghidra 2878-2888: so size (QArrayData.size) + memcmp constData ×2. */
    bool mismatch = true;
    if (static_cast<int>(digest.size()) ==
            static_cast<int>(trailer.size())) {              /* Ghidra 2879 */
        const char *d1 = digest.constData();                /* Ghidra 2881 */
        const char *d2 = trailer.constData();                /* Ghidra 2880 */
        mismatch = memcmp(d1, d2, digest.size()) != 0;       /* Ghidra 2882 */
    }

    ulonglong result;                                       /* Ghidra uVar7 */
    if (mismatch) {
        /* QMessageLogger — AndroidDecryptMdfppKeymaster.cpp:184 (0xb8),
         * QtMsgType 2 */
        qWarning() << "Invalid keymaster keyblob hash";     /* Ghidra 2896 */
        result = 0;                                         /* Ghidra 2900 */
    }
    else {
        /* Ghidra 2903-2909: min-idiom — uVar6 = size − 0x20; if (size <
         * size − 0x20) uVar6 = size. */
        ulonglong newSize = blob->size - 0x20;
        if (blob->size < newSize)
            newSize = blob->size;
        blob->size = newSize;                                /* Ghidra 2909 */
        result = 1;                                        /* Ghidra 2910 */
    }
    /* Ghidra 2890/2912-2913: ~QByteArray digest/trailer/body = RAII fold. */
    return result;                                          /* Ghidra 2914 */
}

} // namespace qunlocking

