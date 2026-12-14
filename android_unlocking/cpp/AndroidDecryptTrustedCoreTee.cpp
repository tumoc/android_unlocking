/*
 * AndroidDecryptTrustedCoreTee.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\AndroidDecryptTrustedCoreTee.cpp
 * Nguồn tái tạo: ../src/03_tee_huawei_kirin_trustedcore.c — 16 khối:
 *   15 hàm mang marker `[VA: ...]` + 1 hàm REA-symbol
 *   (FUN_140465b60 = TrustedCore_parseHikmBlob — structs.h §7, không marker).
 * Subsystem: Huawei HiSilicon Kirin TrustedCore v1/v2 TEE & HIKM (0x48494B4D)
 *   Keymaster Unwrapper — derive key từ TrustedCore password_handle_t /
 *   fbe2 fscrypt key, parse HIKM outer/inner blob, decrypt keymaster blob.
 * Style: xem STYLE_GUIDE.md. Trung thành control flow + hằng số + literal;
 *   idiom Ghidra (QArrayData allocate/free, LOCK/UNLOCK refcount, temp string
 *   free thủ công) được fold theo §5 (QList / RAII).
 *
 * Mã QtMsgType trong các literal QMessageLogger: 2 = qWarning, 3 = qCritical.
 * Literal file trong mọi QMessageLogger:
 *   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
 *   ⇒ mọi hàm có logger thuộc unit này (STYLE_GUIDE §4.1).
 * Bang chứng layout: ../include/android_unlocking_structs.h §5
 *   (SHuaweiTrustedCoreHikmHeader, HUAWEI_HIKM_BLOB_MAGIC) + §7
 *   (TrustedCore_parseHikmBlob = FUN_140465b60) + cpp/include/qunlocking/
 *   android_decrypt_tee.h (vft slot map; TrustedCore = ANDROID_TEE_TRUSTEDCORE_1/2,
 *   sizeof 0x38 B).
 *
 * Ghidra: `*(int*)(ba + 4)` / `*(int*)(ba->d + 4)` = QArrayData.size → viết
 *   `.size()` / `.isEmpty()`; QByteArray/QList/QString stand-in xem
 *   crypto_engine.h (không biên dịch — reconstruction source-level).
 */

#include "qunlocking/android_decrypt_tee.h"
#include "qunlocking/crypto_engine.h"

#include <stdint.h>
#include <string.h>

/* ---- ext khai báo (hàm ngoài tập carved — MSVC CRT / Qt5 / STL) ---- */

extern "C" __declspec(dllimport) void _invalid_parameter_noinfo_noreturn(void); /* ext: MSVC noreturn assert */
void *FUN_140e361a4(size_t size);              /* ext: operator new */
void  thunk_FUN_140e3676c(void *block);       /* ext: operator delete */
void  FUN_1400eab20(void);                    /* ext: MSVC length/bad-alloc throw (noreturn) */
void  FUN_140459070(void);                    /* ext: MSVC length_error throw (noreturn) — 466620 */
[[noreturn]] void FUN_140417db0(void);        /* ext: MSVC bad_cast throw (noreturn) — 46980 */
void  FUN_140466fc0(void);                    /* ext: MSVC overflow throw (noreturn) — 46a10 */
void  FUN_1404571c0(void);                    /* ext: MSVC length guard (noreturn) — 4652f0 */

int __std_type_info_compare(const void *a, const void *b);
                                              /* ext: MSVC type_info compare — 46980/469d0 */

/* ext: MsvcStdString ctor từ (const char*, size_t) — Ghidra FUN_1400ff800
 * (465b60:812/836). INFERRED: pattern init {0,0,0,0} + empty-range ⇒ SSO
 * cap 0xF khớp std::string(ptr,len). */
void *FUN_1400ff800(MsvcStdString *out, const void *data, size_t len);

/* ext: copy n byte → dst (trả dst) — Ghidra FUN_140295800 (4652f0:379/413). */
longlong *FUN_140295800(longlong *dst, const void *src, size_t n);

/* ext: MsvcStdString assign — Ghidra FUN_14030e920 (465080:295/307,
 * 4652f0:391, 465580:577). INFERRED: copy/move-assign từ temp toStdString. */
void FUN_14030e920(MsvcStdString *dst, MsvcStdString *src);

/* ext: append/resize n byte fill ch — Ghidra FUN_14030e3d0 (465580:539/556);
 * cùng idiom với PhysicalCracker.cpp:110 (call-site ghi (str,n,noise,n,ch)). */
void FUN_14030e3d0(MsvcStdString *str, uint64_t n, uint64_t reservedNoise,
                   uint64_t n2, char ch);

/* ext: QByteArray::toStdString (sret) — precedent PhysicalCracker.cpp:185. */
MsvcStdString *QByteArray_toStdString(QByteArray *ba, MsvcStdString *out);

/* ext: FUN_14047ed10 — decrypt/hash helper (UNKNOWN) với mode 0x90000259 +
 * vtable PTR_143021428; input = data word của string tại params+0x60
 * (465580:494). INFERRED: chữ ký (data, out MsvcStdString, mode, vtable). */
void *FUN_14047ed10(longlong *inData, MsvcStdString *out, uint32_t mode,
                    const void *vtable);
extern const void *PTR_143021428;              /* ext: vtable constant (465580:494) */

/* ext: FUN_1405db000 — TrustedCore key decrypt/update helper (UNKNOWN);
 * call-site 465580:550-552 (mode, keydata ptr/len, key ptr/len, out buf,
 * out size, inner-iv ptr, 0). INFERRED: trả độ dài ghi (Ghidra 553-576 điều
 * chỉnh size theo giá trị trả về). */
longlong *FUN_1405db000(int mode, const char *keydata, uint64_t keydataLen,
                        const char *key, uint64_t keyLen, char *outBuf,
                        uint64_t outSize, const char *innerIv, int unused);

/* ext: FUN_140464800 — trim/normalize keymaster key params cho version 300
 * (464cc0:189). UNKNOWN: nội dung; call-site (out, saltPadded, keyParams). */
QByteArray *FUN_140464800(QByteArray *out, QByteArray *saltPadded,
                         QByteArray *keyParams);

/* ext: FUN_1404645a0 — đọc n byte tại *cursor vào out (MsvcStdString),
 * advance cursor, trả bool đủ chỗ (465b60:910/936). INFERRED: chữ ký. */
char FUN_1404645a0(longlong *cursor, longlong end, MsvcStdString *out,
                   uint64_t n);

/* ext: FUN_140464690 — destructor TrustedCoreHikmBlob (giải phóng 4
 * MsvcString trong parse out; 465580:627, 4659e0:684, 465b60:971). */
void FUN_140464690(longlong *blob);

/* ext: FUN_140464750 — destructor helper cho temp string vùng
 * (465b60:785/1065). RAII thay thế trong tái tạo. */
void FUN_140464750(longlong *p);

/* ext: FUN_1404587e0 — destructor phần tử vector 0x60 B (4665e0:1104,
 * 466620:1210). */
void FUN_1404587e0(longlong *elem);

/* ext: FUN_140466f50 — copy/move sub-object 0x40 B của phần tử vector
 * 0x60 B (466620:1195, 4668c0:1264). INFERRED. */
void FUN_140466f50(void *dst, const void *src);

/* ---- type_info target cho dynamic_cast-like 46980/469d0 (Ghidra literal) ---- */
static const void *const kTrustedCoreTargetTypeInfo =
    reinterpret_cast<const void *>(0x14357ec18);

namespace qunlocking {

/* ============================================================================
 * Layout INFERRED (offset Ghidra param_1/param_2 — structs.h §5/§7 + vai trò):
 *
 * TrustedCoreBlobView {data@+0x00, size@+0x08} — view blob HIKM đưa vào
 *   parseHikmBlob (param_2 của FUN_140465b60; 3 struct param_2 dưới đều bắt
 *   đầu bằng cặp này).
 * TrustedCoreHikmBlob — kết quả parseHikmBlob (param_1 của FUN_140465b60):
 *   +0x00 MsvcStdString hmac (32 B)      — outer HMAC-SHA256
 *   +0x20 MsvcStdString iv    (16 B)    — outer IV
 *   +0x40 int32 magic                  — 0x48494B4D ('HIKM')
 *   +0x44 int32 version
 *   +0x48 int32 keydataMagic           — inner HIKM magic
 *   +0x50 MsvcStdString keydataIv      (16 B) — inner IV
 *   +0x70 MsvcStdString keydata        — inner ciphertext
 *   +0x90 bool ok
 * ============================================================================ */
struct TrustedCoreBlobView {
    const uint8_t *data;   /* +0x00 */
    uint64_t       size;   /* +0x08 */
};

struct TrustedCoreHikmBlob {
    MsvcStdString hmac;        /* +0x00 */
    MsvcStdString iv;          /* +0x20 */
    int32_t       magic;       /* +0x40 */
    int32_t       version;     /* +0x44 */
    int32_t       keydataMagic;/* +0x48 */
    MsvcStdString keydataIv;   /* +0x50 */
    MsvcStdString keydata;     /* +0x70 */
    bool          ok;          /* +0x90 */
};

/* param_2 của FUN_140465080 — fbe2 key params (vft slot [2] INFERRED):
 *   +0x00 fscrypt key data, +0x08 size (phải = 0x40),
 *   +0x10 std::string OUT kernel key, +0x30 std::string OUT ufs key. */
struct TrustedCoreFbe2KeyParams {
    const uint8_t *fscryptKey;    /* +0x00 */
    uint64_t       fscryptKeySize;/* +0x08 */
    MsvcStdString  kernelKey;     /* +0x10 OUT */
    char           pad18[0x18];   /* +0x18..+0x2F UNKNOWN */
    MsvcStdString  ufsKey;        /* +0x30 OUT */
};

/* param_2 của FUN_1404652f0 — password_handle_t / gatekeeper hmac params
 * (vft slot [3] INFERRED — +0x70 hmac material cùng layout với
 * TrustletHmacParams.h hmacSigMaterial@+0x70, AndroidDecryptTrustlet.cpp):
 *   +0x00 handle data, +0x08 size (phải = 0x3a),
 *   +0x10 std::string OUT derived key (0x20 B),
 *   +0x30 copy 0x11 byte đầu handle,
 *   +0x70 OUT hmac material (min(0x20, size-0x19) B tại handle+0x19),
 *   +0x90 dword flags = 0. */
struct TrustedCoreGkHmacParams {
    const uint8_t *data;          /* +0x00 — password_handle_t */
    uint64_t       size;          /* +0x08 */
    MsvcStdString  derivedKey;    /* +0x10 OUT */
    char           pad18[0x18];   /* +0x18..+0x2F UNKNOWN */
    char           header11[0x11];/* +0x30 — 0x11 byte đầu (FUN_140295800) */
    char           pad41[0x2F];   /* +0x41..+0x6F UNKNOWN */
    char           hmacMaterial[0x20]; /* +0x70 OUT */
    uint32_t       flags;         /* +0x90 — = 0 khi thành công */
};

/* param_2 của FUN_140465580 — aes key material params (vft slot [4] INFERRED):
 *   +0x00/+0x08 blob data/size (HIKM), +0x60 std::string IN (data word chuyển
 *   vào FUN_14047ed10), +0x68 std::string OUT key decrypt,
 *   +0x78 qword flag — == 0 ⇒ "Failed decrypting...". */
struct TrustedCoreAesParams {
    const uint8_t *blobData;      /* +0x00 */
    uint64_t       blobSize;      /* +0x08 */
    char           pad10[0x50];   /* +0x10..+0x5F UNKNOWN */
    longlong      *inMaterialData;/* +0x60 IN — Ghidra: (longlong*)param_2[0xc] */
    MsvcStdString  outKey;        /* +0x68 OUT */
    uint64_t       decryptFlag;   /* +0x78 — UNKNOWN: ai set (FUN_1405db000?) */
};

/* param_2 của FUN_1404659e0 — blob info (vft slot [6] INFERRED):
 *   +0x00/+0x08 blob data/size, +0x10 dword flags (= 0 đầu hàm;
 *   version 300 ⇒ flags |= 2). */
struct TrustedCoreBlobInfo {
    const uint8_t *data;   /* +0x00 */
    uint64_t       size;   /* +0x08 */
    uint32_t       flags;  /* +0x10 */
};

/* ============================================================================
 * CAndroidDecryptTrustedCoreTee — ANDROID_TEE_TRUSTEDCORE_1/2 (0x38 B,
 * android_decrypt_tee.h). Slot map [2]/[3]/[4]/[6] INFERRED từ vai trò hàm +
 * layout param_2; base nhận void* — tái tạo theo chữ ký Ghidra (không
 * biên dịch). Member duy nhất chứng kiến: +0x18 = CAndroidDecryptPlatform*
 * (mọi đường deriveKey gọi FUN_140415510 = *(param_1+0x18) làm this).
 * ============================================================================ */
class CAndroidDecryptTrustedCoreTee : public CAndroidDecryptTee {
public:
    bool transformFscryptKey(TrustedCoreFbe2KeyParams *params);    /* FUN_140465080 [2] */
    bool getGatekeeperHmacKey(TrustedCoreGkHmacParams *params);    /* FUN_1404652f0 [3] */
    bool getAesKeyMaterial(TrustedCoreAesParams *params);           /* FUN_140465580 [4] */
    bool inspectKeymasterBlobInfo(TrustedCoreBlobInfo *info);       /* FUN_1404659e0 [6] */

private:
    QByteArray *deriveKey(QByteArray *out, uint32_t totalBytes,
                         const QByteArray *salt, const QByteArray *extraSalt);
                                              /* FUN_140464930 */
    QByteArray *deriveKeymasterKey(QByteArray *out, const QByteArray *keyParams,
                                 int version);  /* FUN_140464cc0 */
    QByteArray *deriveUserKey(QByteArray *out, QByteArray *inOut);
                                              /* FUN_140464f10 */
    static TrustedCoreHikmBlob *parseHikmBlob(TrustedCoreHikmBlob *out,
                                             const TrustedCoreBlobView *blob);
                                              /* FUN_140465b60 — §7 alias */

    char           pad08[0x10];   /* +0x08..+0x17 UNKNOWN */
    CAndroidDecryptPlatform *m_platform; /* +0x18 */
    char           pad20[0x18];   /* +0x20..+0x37 UNKNOWN (sizeof class 0x38) */
};

/* ============================================================================
 * [VA: 0x140464930 | MOBILeditForensic.exe.c:729399 | FUN_140464930]
 * Reconstructed: CAndroidDecryptTrustedCoreTee::deriveKey (helper riêng)
 * Original unit: AndroidDecryptTrustedCoreTee.cpp
 * Ghidra: blocks = totalBytes >> 4; mỗi lần derivePlatformKey trả 1 block
 *   16 B. blocks == 1 ⇒ out = kết quả derive; > 1 ⇒ detach + append '\0'
 *   vào salts[0], mỗi vòng i ghi đè byte cuối salts[0] = i rồi append chunk;
 *   chunk rỗng ⇒ clear(out) + break (goto LAB_140464bdc). Cuối hàm: out rỗng
 *   ⇒ qWarning "Failed deriving key".
 * QList<QByteArray> salts = [copy(salt)] + (extraSalt ? [copy(extraSalt)] : [])
 *   (Ghidra 37-78: QArrayData::allocate(8,8,1,0) + copy param_4/param_5 —
 *   fold thành QList theo STYLE_GUIDE §5).
 * Engine: m_platform (+0x18) → CAndroidDecryptPlatform::derivePlatformKey
 *   (FUN_140415510 — structs.h §7 alias AndroidDecryptPlatform_derivePlatformKey).
 * ============================================================================ */
QByteArray *CAndroidDecryptTrustedCoreTee::deriveKey(
        QByteArray *out, uint32_t totalBytes,
        const QByteArray *salt, const QByteArray *extraSalt)
{
    QList<QByteArray> salts;
    salts.append(*salt);                       /* Ghidra 41-50 */
    if (extraSalt != nullptr) {
        salts.append(*extraSalt);              /* Ghidra 51-78 */
    }

    const uint32_t blocks = totalBytes >> 4;   /* Ghidra 79: uVar9 = param_3 >> 4 */

    if (blocks == 1) {
        QByteArray derived;
        QByteArray *derivedPtr =
            m_platform->derivePlatformKey(&derived, &salts);
        *out = *derivedPtr;                   /* Ghidra 81-82: operator=(param_2, pQVar2) */
    }
    else {
        /* Ghidra 87-95: detach salt[0] (ref > 1 ⇒ copy-on-write) rồi
         * QByteArray::append(salt[0], '\0') — byte đánh dấu vòng lặp. */
        salts[0].append('\0');
        QByteArray chunk;
        for (uint32_t i = 0; i < blocks; ++i) {
            /* Ghidra 107-109: QByteRef::operator=(QByteArray::back(salt[0]), i) */
            *QByteArray::indexRef(&salts[0], salts[0].size() - 1) = static_cast<char>(i);
            m_platform->derivePlatformKey(&chunk, &salts);   /* Ghidra 110 */
            if (chunk.isEmpty()) {            /* Ghidra 111: *(int*)(param_5+4) == 0 */
                out->clear();                 /* Ghidra 112 */
                break;                        /* Ghidra 113: goto LAB_140464bdc */
            }
            out->append(chunk);               /* Ghidra 115 */
        }
    }

    if (out->isEmpty()) {
        /* QMessageLogger — AndroidDecryptTrustedCoreTee.cpp:318 (0x13e), QtMsgType 2 */
        qWarning() << "Failed deriving key";
    }
    return out;
}

/* ============================================================================
 * [VA: 0x140464cc0 | MOBILeditForensic.exe.c:729542 | FUN_140464cc0]
 * Reconstructed: CAndroidDecryptTrustedCoreTee::deriveKeymasterKey
 * Original unit: AndroidDecryptTrustedCoreTee.cpp
 * Ghidra switch(param_4 = version):
 *   0x6e/0xd2   → deriveKey(0x20, salt "TrustedCorekeymaster")
 *   0xdc/0xe6   → salt + QByteArray(0x10,'\a') rồi deriveKey(0x20, ...)
 *   300 (0x12c) → salt + QByteArray(0x10,'\a') → FUN_140464800(trim với
 *                 keyParams) rồi deriveKey(0x20, trimmed)
 *   khác        → qWarning "Unsupported keymaster key version:" + number
 *                 (line 356 = 0x164); out = QByteArray rỗng (Ghidra 206)
 * INFERRED: các hằng 0x6e=110 / 0xd2=210 / 0xdc=220 / 0xe6=230 / 300 là
 *   keymaster key version (đối xứng với FUN_1404659e0 + FUN_140465580
 *   kiểm tra 0xe6/0x136).
 * ============================================================================ */
QByteArray *CAndroidDecryptTrustedCoreTee::deriveKeymasterKey(
        QByteArray *out, const QByteArray *keyParams, int version)
{
    QByteArray salt("TrustedCorekeymaster", -1);
    /* Ghidra 169: QByteArray(local_40,"TrustedCorekeymaster",-1) — len -1 = strlen */

    switch (version) {
    case 0x6e:
    case 0xd2:
        deriveKey(out, 0x20, &salt, nullptr);          /* Ghidra 170-172 */
        break;
    case 0xdc:
    case 0xe6: {
        QByteArray saltPadded(salt);                   /* Ghidra 176 */
        saltPadded.append(QByteArray(0x10, '\a'));     /* Ghidra 175/177 */
        deriveKey(out, 0x20, &saltPadded, nullptr);    /* Ghidra 180 */
        break;
    }
    case 300: {
        QByteArray saltPadded(salt);                   /* Ghidra 184-187 */
        saltPadded.append(QByteArray(0x10, '\a'));
        QByteArray trimmed;
        FUN_140464800(&trimmed, &saltPadded,
                     const_cast<QByteArray *>(keyParams)); /* Ghidra 189 — ext trim */
        deriveKey(out, 0x20, &trimmed, nullptr);       /* Ghidra 190 */
        break;
    }
    default:
        /* QMessageLogger — AndroidDecryptTrustedCoreTee.cpp:356 (0x164), QtMsgType 2 */
        qWarning() << "Unsupported keymaster key version:"
                   << QString::number(version);
        *out = QByteArray();                           /* Ghidra 206 */
        break;
    }
    return out;
}

/* ============================================================================
 * [VA: 0x140464f10 | MOBILeditForensic.exe.c:729602 | FUN_140464f10]
 * Reconstructed: CAndroidDecryptTrustedCoreTee::deriveUserKey
 * Original unit: AndroidDecryptTrustedCoreTee.cpp
 * Ghidra: saltSeed = fromRawData(blob @0x41cf3888), saltB = fromRawData(blob
 *   @0x41cf3878) — hai static literal .rdata kề nhau, cách nhau đúng 0x10 ⇒
 *   INFERRED mỗi blob 16 B (Ghidra drop tham số size).
 *   seed = deriveKey(0x10, copy(saltSeed)); seed phải đúng 0x10 B, nếu không:
 *     inOut->append(saltB); deriveKey(0x40, copy(inOut), extraSalt = seed).
 *   seed sai ⇒ qWarning "Failed deriving user key" (line 334 = 0x14e) + out rỗng.
 * ============================================================================ */
QByteArray *CAndroidDecryptTrustedCoreTee::deriveUserKey(
        QByteArray *out, QByteArray *inOut)
{
    QByteArray saltSeed = QByteArray::fromRawData(
        reinterpret_cast<const char *>(0x41cf3888), 0x10);  /* Ghidra 225 */
    QByteArray saltB = QByteArray::fromRawData(
        reinterpret_cast<const char *>(0x41cf3878), 0x10);  /* Ghidra 226 */

    QByteArray seedSalt(saltSeed);                       /* Ghidra 227: copy */
    QByteArray seed;
    deriveKey(&seed, 0x10, &seedSalt, nullptr);          /* Ghidra 228 */

    if (seed.size() == 0x10) {                           /* Ghidra 229 */
        inOut->append(saltB);                            /* Ghidra 230 */
        QByteArray next(*inOut);                         /* Ghidra 231: copy param_3 */
        deriveKey(out, 0x40, &next, &seed);              /* Ghidra 232 */
    }
    else {
        /* QMessageLogger — AndroidDecryptTrustedCoreTee.cpp:334 (0x14e), QtMsgType 2 */
        qWarning() << "Failed deriving user key";
        *out = QByteArray();                             /* Ghidra 243 */
    }
    return out;
}

/* ============================================================================
 * [VA: 0x140465080 | MOBILeditForensic.exe.c:729643 | FUN_140465080]
 * Reconstructed: CAndroidDecryptTrustedCoreTee::transformFscryptKey
 *   (vft slot [2] INFERRED từ vai trò fbe2 UFS/Kernel keys)
 * Original unit: AndroidDecryptTrustedCoreTee.cpp
 * Ghidra: fscrypt key size phải = 0x40, nếu không → qWarning "Invalid fscrypt
 *   key size: " + number (line 265 = 0x109), return false.
 *   ufsKey = deriveUserKey(view(fscryptKey)) — size ≠ 0x40 →
 *            qWarning "Cannot derive fbe2 ufs key" (line 271 = 0x10f)
 *   kernelKey = deriveUserKey(copy(ufsKey)) — size ≠ 0x40 →
 *            qWarning "Cannot derive fbe2 kernel key" (line 277 = 0x115)
 *   toStdString → FUN_14030e920 (assign): ufs → params+0x30 (param_2+6),
 *   kernel → params+0x10 (param_2+2); temp heap free ngay sau (Ghidra
 *   296-317) — RAII thay thế.
 * ============================================================================ */
bool CAndroidDecryptTrustedCoreTee::transformFscryptKey(TrustedCoreFbe2KeyParams *params)
{
    if (params->fscryptKeySize != 0x40) {                /* Ghidra 272 */
        /* QMessageLogger — AndroidDecryptTrustedCoreTee.cpp:265 (0x109), QtMsgType 2 */
        qWarning() << "Invalid fscrypt key size: "
                   << QString::number(static_cast<int>(params->fscryptKeySize));
        return false;                                    /* Ghidra 285 */
    }

    QByteArray keyView = QByteArray::fromRawData(
        reinterpret_cast<const char *>(params->fscryptKey),
        static_cast<int>(params->fscryptKeySize));        /* Ghidra 287 */

    QByteArray ufsKey;
    deriveUserKey(&ufsKey, &keyView);                     /* Ghidra 288 */
    if (ufsKey.size() != 0x40) {                         /* Ghidra 289 */
        /* QMessageLogger — AndroidDecryptTrustedCoreTee.cpp:271 (0x10f), QtMsgType 2 */
        qWarning() << "Cannot derive fbe2 ufs key";
        return false;
    }

    QByteArray kernelInput(ufsKey);                       /* Ghidra 290-291: copy */
    QByteArray kernelKey;
    deriveUserKey(&kernelKey, &kernelInput);              /* Ghidra 292 */
    if (kernelKey.size() != 0x40) {                       /* Ghidra 293 */
        /* QMessageLogger — AndroidDecryptTrustedCoreTee.cpp:277 (0x115), QtMsgType 2 */
        qWarning() << "Cannot derive fbe2 kernel key";
        return false;
    }

    MsvcStdString ufsText;                                /* Ghidra 294 */
    QByteArray_toStdString(&ufsKey, &ufsText);
    FUN_14030e920(&params->ufsKey, &ufsText);            /* → +0x30, Ghidra 295 */

    MsvcStdString kernelText;                             /* Ghidra 306 */
    QByteArray_toStdString(&kernelKey, &kernelText);
    FUN_14030e920(&params->kernelKey, &kernelText);     /* → +0x10, Ghidra 307 */

    return true;                                         /* Ghidra 318 */
}

/* ============================================================================
 * [VA: 0x1404652f0 | MOBILeditForensic.exe.c:729740 | FUN_1404652f0]
 * Reconstructed: CAndroidDecryptTrustedCoreTee::getGatekeeperHmacKey
 *   (vft slot [3] INFERRED — +0x70 hmac material cùng layout với
 *   TrustletHmacParams.h hmacSigMaterial@+0x70, AndroidDecryptTrustlet.cpp)
 * Original unit: AndroidDecryptTrustedCoreTee.cpp
 * Ghidra: size phải = 0x3a (clause overflow `&DAT_00000008 <= 0x29` luôn
 *   đúng — artifact 376), nếu không → qWarning "Invalid password_handle_t
 *   size: " + size (line 240 = 0xf0).
 *   version = handle[0]; version < 6:
 *     - copy 0x11 byte đầu → params+0x30 (FUN_140295800, Ghidra 379)
 *     - salt: Ghidra 377/382 đọc u64 tại handle+0x11 rồi fromRawData —
 *       INFERRED: con trỏ 8B tới 16 B salt tại +0x11 (field2 tại +0x19
 *       không chồng lấn nếu là ptr); saltPadded = view + 16×'\v'
 *     - deriveKey(0x20, saltPadded) → toStdString → params+0x10
 *     - field2 = handle+0x19, len = min(0x20, size-0x19) → params+0x70
 *       (guard `size > 0x18` tại 407 luôn đúng khi size = 0x3a)
 *     - flags(+0x90) = 0; return true (Ghidra 415: CONCAT71(...,1))
 *   version > 5: qCritical "Offline bruteforce not possible for TrustedCore
 *     password_handle_t.version > 5" (line 245 = 0xf5, QtMsgType 3).
 * ============================================================================ */
bool CAndroidDecryptTrustedCoreTee::getGatekeeperHmacKey(TrustedCoreGkHmacParams *params)
{
    const uint8_t *handle = params->data;                  /* Ghidra 375 */

    if (params->size != 0x3a) {
        /* QMessageLogger — AndroidDecryptTrustedCoreTee.cpp:240 (0xf0), QtMsgType 2 */
        qWarning() << "Invalid password_handle_t size: " << params->size;
        return false;
    }

    const int version = handle[0];                         /* Ghidra 378 */
    if (version >= 6) {
        /* QMessageLogger — AndroidDecryptTrustedCoreTee.cpp:245 (0xf5), QtMsgType 3 */
        qCritical() << "Offline bruteforce not possible for TrustedCore password_handle_t.version > 5";
        return false;
    }

    /* Ghidra 379: FUN_140295800(param_2+6, handle, 0x11) — copy 17 byte đầu */
    FUN_140295800(reinterpret_cast<longlong *>(&params->header11), handle, 0x11);

    const uint8_t *salt =
        *reinterpret_cast<const uint8_t *const *>(handle + 0x11);
    QByteArray saltView = QByteArray::fromRawData(          /* Ghidra 382 */
        reinterpret_cast<const char *>(salt), 0x10);
    QByteArray saltPadded(saltView);                         /* Ghidra 383 */
    saltPadded.append(QByteArray(0x10, '\v'));                /* Ghidra 381/384 */

    QByteArray derived;
    deriveKey(&derived, 0x20, &saltPadded, nullptr);         /* Ghidra 387 */

    MsvcStdString derivedText;
    QByteArray_toStdString(&derived, &derivedText);
    FUN_14030e920(&params->derivedKey, &derivedText);      /* → +0x10, Ghidra 390-391 */

    uint64_t len = params->size - 0x19;                   /* = 0x21, Ghidra 408 */
    if (len > 0x20) {
        len = 0x20;                                        /* Ghidra 409-412 */
    }
    FUN_140295800(reinterpret_cast<longlong *>(&params->hmacMaterial),
                  handle + 0x19, static_cast<size_t>(len)); /* Ghidra 413 */
    params->flags = 0;                                     /* Ghidra 414: +0x90 */
    return true;
}

/* ============================================================================
 * [VA: 0x140465580 | MOBILeditForensic.exe.c:729836 | FUN_140465580]
 * Reconstructed: CAndroidDecryptTrustedCoreTee::getAesKeyMaterial
 *   (vft slot [4] INFERRED — HIKM blob → AES key material)
 * Original unit: AndroidDecryptTrustedCoreTee.cpp
 * Ghidra:
 *   blobSize == 0 → return (Ghidra 479: unaff_RBX noise — INFERRED false)
 *   parseHikmBlob(&parsed, view(params)) — fail → qWarning "Failed parsing
 *     TrustedCore keymaster_key_blob" (line 205 = 0xcd); parse out strings
 *     chỉ free khi ok (Ghidra 626-628: if local_48 → FUN_140464690).
 *   FUN_14047ed10(params+0x60 data word, &decrypted, 0x90000259,
 *     &PTR_143021428) → QByteArray::fromStdString → blobBytes (Ghidra 494-509)
 *   deriveKeymasterKey(derivedKey, blobBytes, parsed.version) — size ≠ 0x20 →
 *     qWarning "Failed deriving keymaster key" (line 213 = 0xd5)
 *   mode = (version == 0xe6 || version == 0x136) ? 4 : 1 (Ghidra 511-513)
 *   out buffer (local_118) pre-size theo parsed.keydata.size: >0xF →
 *     FUN_14030e3d0(n,1,n,'\0'); SSO → memset inline + NUL (Ghidra 528-545)
 *   FUN_1405db000(mode, keydata data/size, key text ptr/len, outBuf, outSize,
 *     keydataIv data, 0) → chỉnh size theo giá trị trả về (Ghidra 553-576:
 *     grow bằng FUN_14030e3d0 khi capacity thiếu, ngược lại memset + NUL)
 *   FUN_14030e920(params+0x68, outBuf) — lưu kết quả (Ghidra 577)
 *   params+0x78 == 0 → qWarning "Failed decrypting TrustedCore
 *     keymaster_key_blob key" (line 221 = 0xdd)
 * ============================================================================ */
bool CAndroidDecryptTrustedCoreTee::getAesKeyMaterial(TrustedCoreAesParams *params)
{
    if (params->blobSize == 0) {
        return false;                                    /* Ghidra 478-479 */
    }

    TrustedCoreHikmBlob parsed;
    parseHikmBlob(&parsed,
                  reinterpret_cast<const TrustedCoreBlobView *>(params));

    bool result = false;
    if (!parsed.ok) {
        /* QMessageLogger — AndroidDecryptTrustedCoreTee.cpp:205 (0xcd), QtMsgType 2 */
        qWarning() << "Failed parsing TrustedCore keymaster_key_blob";
    }
    else {
        /* ext: FUN_14047ed10 — Ghidra 494: (params+0x60 data word, &out,
         * 0x90000259, &PTR_143021428); Ghidra 496-508 free temp decrypted. */
        MsvcStdString decrypted;
        FUN_14047ed10(reinterpret_cast<longlong *>(params->inMaterialData),
                     &decrypted, 0x90000259, PTR_143021428);
        QByteArray blobBytes = QByteArray::fromStdString(decrypted);

        QByteArray derivedKey;
        /* Ghidra 509: FUN_140464cc0(param_1, &local_res18, local_res20, local_94) */
        deriveKeymasterKey(&derivedKey, &blobBytes, parsed.version);

        if (derivedKey.size() != 0x20) {                 /* Ghidra 510 */
            /* QMessageLogger — AndroidDecryptTrustedCoreTee.cpp:213 (0xd5), QtMsgType 2 */
            qWarning() << "Failed deriving keymaster key";
        }
        else {
            const int mode = (parsed.version == 0xe6 ||
                              parsed.version == 0x136) ? 4 : 1;  /* Ghidra 511-513 */

            /* Ghidra 518-523: toStdString(derivedKey) → heap-or-inline + len */
            MsvcStdString keyText;
            QByteArray_toStdString(&derivedKey, &keyText);
            const char *keyData = (keyText.capacity > 0xF)
                ? keyText.u.heap_ptr : keyText.u.inline_buf;
            const uint64_t keyLen = keyText.size;

            /* Ghidra 524-527 + 514-517: keydata / keydataIv heap-or-inline. */
            const MsvcStdString *keydata = &parsed.keydata;
            const char *keydataData = (keydata->capacity > 0xF)
                ? keydata->u.heap_ptr : keydata->u.inline_buf;
            const MsvcStdString *innerIv = &parsed.keydataIv;
            const char *innerIvData = (innerIv->capacity > 0xF)
                ? innerIv->u.heap_ptr : innerIv->u.inline_buf;

            /* Ghidra 528-545: buffer decrypt = MsvcStdString dài
             * parsed.keydata.size (n × '\0'; SSO ≤ 0xF → memset inline). */
            MsvcStdString outBuf;
            const uint64_t outLen = keydata->size;
            if (outLen == 0) {
                outBuf.size = 0;
                outBuf.capacity = 0xF;
                outBuf.u.inline_buf[0] = '\0';
            }
            else if (outLen > 0xF) {
                FUN_14030e3d0(&outBuf, outLen, 1, outLen, '\0');
            }
            else {
                outBuf.size = outLen;
                memset(outBuf.u.inline_buf, 0, static_cast<size_t>(outLen));
                outBuf.u.inline_buf[outLen] = '\0';
            }

            char *outBegin = (outBuf.capacity > 0xF)
                ? outBuf.u.heap_ptr : outBuf.u.inline_buf;  /* Ghidra 546-549 */

            longlong *written = FUN_1405db000(mode, keydataData,
                                             keydata->size, keyData, keyLen,
                                             outBegin, outBuf.size,
                                             innerIvData, 0);

            /* Ghidra 553-576: size < written → grow (FUN_14030e3d0 khi
             * capacity không đủ, memset + NUL ngược lại); ngược lại size =
             * written + NUL-terminate. */
            if (outBuf.size < static_cast<uint64_t>(*written)) {
                const uint64_t delta =
                    static_cast<uint64_t>(*written) - outBuf.size;
                if (outBuf.capacity - outBuf.size < delta) {
                    FUN_14030e3d0(&outBuf, delta, 1, delta, '\0');
                }
                else {
                    memset(outBegin + outBuf.size, 0, static_cast<size_t>(delta));
                    outBegin[*written] = '\0';            /* Ghidra 566 */
                }
            }
            else {
                outBegin[*written] = '\0';               /* Ghidra 575 */
            }
            outBuf.size = static_cast<uint64_t>(*written); /* Ghidra 564/574 */

            FUN_14030e920(&params->outKey, &outBuf);    /* → +0x68, Ghidra 577 */
            /* Ghidra 578-600: free outBuf + temp decrypted — RAII thay thế. */

            result = (params->decryptFlag != 0);         /* Ghidra 601 */
            if (!result) {
                /* QMessageLogger — AndroidDecryptTrustedCoreTee.cpp:221 (0xdd), QtMsgType 2 */
                qWarning() << "Failed decrypting TrustedCore keymaster_key_blob key";
            }
        }

        FUN_140464690(reinterpret_cast<longlong *>(&parsed)); /* Ghidra 626-628 */
    }
    return result;
}

/* ============================================================================
 * [VA: 0x1404659e0 | MOBILeditForensic.exe.c:730026 | FUN_1404659e0]
 * Reconstructed: CAndroidDecryptTrustedCoreTee::inspectKeymasterBlobInfo
 *   (vft slot [6] INFERRED)
 * Original unit: AndroidDecryptTrustedCoreTee.cpp
 * Ghidra: flags(+0x10) = 0 (Ghidra 648); blob size == 0 → return (in_RAX
 *   noise 649-650 — INFERRED false); parseHikmBlob fail → qWarning "Failed
 *   parsing TrustedCore keymaster_key_blob" (line 174 = 0xae) → false.
 *   version 0x6e/0xd2/0xdc/0xe6 → true;
 *   version 300 → flags |= 2 (Ghidra 679), true;
 *   khác → qWarning "Unsupported keymaster key version:" + number
 *   (line 188 = 0xbc) → false. Parse out free khi ok (Ghidra 683-685).
 * ============================================================================ */
bool CAndroidDecryptTrustedCoreTee::inspectKeymasterBlobInfo(TrustedCoreBlobInfo *info)
{
    info->flags = 0;                                      /* Ghidra 648 */

    if (info->size == 0) {
        return false;                                     /* Ghidra 649-650 */
    }

    TrustedCoreHikmBlob parsed;
    parseHikmBlob(&parsed,
                  reinterpret_cast<const TrustedCoreBlobView *>(info));

    bool result;
    if (!parsed.ok) {
        /* QMessageLogger — AndroidDecryptTrustedCoreTee.cpp:174 (0xae), QtMsgType 2 */
        qWarning() << "Failed parsing TrustedCore keymaster_key_blob";
        result = false;
    }
    else if (parsed.version == 0x6e || parsed.version == 0xd2 ||
             parsed.version == 0xdc || parsed.version == 0xe6) {
        result = true;                                    /* Ghidra 666 */
    }
    else if (parsed.version == 300) {
        info->flags |= 2;                                 /* Ghidra 679 */
        result = true;
    }
    else {
        /* QMessageLogger — AndroidDecryptTrustedCoreTee.cpp:188 (0xbc), QtMsgType 2 */
        qWarning() << "Unsupported keymaster key version:"
                   << QString::number(parsed.version);
        result = false;
    }

    if (parsed.ok) {
        FUN_140464690(reinterpret_cast<longlong *>(&parsed)); /* Ghidra 683-685 */
    }
    return result;
}

/* ============================================================================
 * [VA: 0x140465b50 | MOBILeditForensic.exe.c:730084 | FUN_140465b50]
 * Reconstructed: (UNKNOWN — không logger, không tham số; gán đơn vị theo dải
 *   VA 0x140464930..0x140466af0 + không có logger, STYLE_GUIDE §4.2/§4.3)
 * Original unit: AndroidDecryptTrustedCoreTee.cpp
 * Ghidra 690-694: return 1. INFERRED: probe hỗ trợ / target vft slot tầm thường.
 * ============================================================================ */
undefined1 FUN_140465b50(void)
{
    return 1;
}

/* ---- helpers temp MsvcString cho parseHikmBlob (Ghidra 753-771/939-971/
 *      1061-1079 — fold theo STYLE_GUIDE §5) ---- */
namespace {

/* Ghidra 753-771: init string rỗng (data=0, size=0, SSO cap 0xF). */
void initEmptyMsvcString(MsvcStdString *s)
{
    s->u.heap_ptr = nullptr;
    s->size = 0;
    s->capacity = 0xF;
    s->u.inline_buf[0] = '\0';
}

/* Ghidra 939-971: move temp vào out = copy 4 word + reset source về SSO-empty
 * (Ghidra còn mask low-byte data word — tag artifact). */
void moveMsvcStringToOut(MsvcStdString *dst, MsvcStdString *src)
{
    *dst = *src;
    src->size = 0;
    src->capacity = 0xF;
    src->u.inline_buf[0] = '\0';
}

/* Ghidra 786-799/1066-1079: giải phóng block heap temp — pattern giống
 * freeMsvcStringHeapBlock trong AndroidDecryptTrustlet.cpp (capacity > 0xF ⇒
 * header word tại data-8 khi capacity+1 > 0xFFF, sanity 0x1F →
 * _invalid_parameter_noinfo_noreturn). */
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

inline int32_t readI32(const char *p)
{
    int32_t v;
    memcpy(&v, p, sizeof(v));
    return v;
}

} // namespace

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CAndroidDecryptTrustedCoreTee::parseHikmBlob (VA: 0x140465b60)
 * Original Unit : AndroidDecryptTrustedCoreTee.cpp
 * Source Line   : MOBILeditForensic.exe.c:730092
 * REA Evidence  : ev_b25d931f7a568d6fa0f663a3c33bf4d06c9801baad81362c91d83520bd7baf8b
 * Role          : Huawei HiSilicon Kirin TrustedCore HIKM (0x48494B4D) outer/inner Keymaster blob parser
 * EVIDENCE      : structs.h §7 alias TrustedCore_parseHikmBlob = FUN_140465b60;
 *                 §5 SHuaweiTrustedCoreHikmHeader (magic 0x48494B4D tại +0x30,
 *                 keyparams_offset phải = keydata_offset + 24 + keydata_size).
 * Ghidra 703-709: 7 block "Removing unreachable block" — artifact, giữ comment.
 * Layout out (param_1): +0x00 hmac(32B) / +0x20 iv(16B) / +0x40 magic /
 *   +0x44 version / +0x48 keydataMagic / +0x50 keydataIv(16B) /
 *   +0x70 keydata / +0x90 ok — xem TrustedCoreHikmBlob.
 * ============================================================================ */
TrustedCoreHikmBlob *CAndroidDecryptTrustedCoreTee::parseHikmBlob(
        TrustedCoreHikmBlob *out, const TrustedCoreBlobView *blob)
{
    const char   *data     = reinterpret_cast<const char *>(blob->data);
    const uint64_t blobSize = blob->size;
    const longlong end      = reinterpret_cast<longlong>(data) +
                              static_cast<longlong>(blobSize);   /* Ghidra 772-774 */

    /* Ghidra 753-771: 4 temp MsvcString rỗng (SSO cap 0xF). */
    MsvcStdString hmacTemp, ivTemp, innerIvTemp, keydataTemp;
    initEmptyMsvcString(&hmacTemp);
    initEmptyMsvcString(&ivTemp);
    initEmptyMsvcString(&innerIvTemp);
    initEmptyMsvcString(&keydataTemp);

    int32_t magic = 0, version = 0, keydataMagic = 0;
    out->ok = false;                                    /* Ghidra 784/1032/1064 */

    if (blobSize < 0x20) {
        /* QMessageLogger — AndroidDecryptTrustedCoreTee.cpp:65 (0x41), QtMsgType 2 */
        qWarning() << "Cannot read keymaster blob hmac signature";
    }
    else {
        /* Ghidra 802-817: hmac temp = FUN_1400ff800(data, 0x20). */
        FUN_1400ff800(&hmacTemp, data, 0x20);

        const char *p = data + 0x20;
        if (end - reinterpret_cast<longlong>(p) < 0x10) {
            /* QMessageLogger — ...:70 (0x46) */
            qWarning() << "Cannot read keymaster blob iv";
        }
        else {
            FUN_1400ff800(&ivTemp, p, 0x10);             /* Ghidra 826-841 */

            p = data + 0x30;
            if (end - reinterpret_cast<longlong>(p) < 4) {
                /* QMessageLogger — ...:75 (0x4b) */
                qWarning() << "Cannot read keymaster blob magic";
            }
            else {
                magic = readI32(p);                      /* Ghidra 850-851 */
                if (magic != static_cast<int32_t>(HUAWEI_HIKM_BLOB_MAGIC)) {
                    /* QMessageLogger — ...:80 (0x50) */
                    qWarning() << "Invalid HIKM magic: " << QString::number(magic);
                }
                else {
                    p = data + 0x34;
                    if (end - reinterpret_cast<longlong>(p) < 4) {
                        /* QMessageLogger — ...:85 (0x55) */
                        qWarning() << "Cannot read keymaster blob version";
                    }
                    else {
                        version = readI32(p);             /* Ghidra 861 */

                        p = data + 0x38;
                        if (end - reinterpret_cast<longlong>(p) < 4) {
                            /* QMessageLogger — ...:91 (0x5b) */
                            qWarning() << "Cannot read keymaster blob keydata offset";
                        }
                        else {
                            const uint32_t keydataOffset = readI32(p) & 0xFFFFFFFFu;
                                                          /* Ghidra 871 (uint) */
                            if (keydataOffset >= blobSize) {
                                /* QMessageLogger — ...:96 (0x60) */
                                qWarning() << "Invalid keydata offset: "
                                           << QString::number(keydataOffset);
                            }
                            else {
                                p = data + 0x3C;
                                if (end - reinterpret_cast<longlong>(p) < 4) {
                                    /* QMessageLogger — ...:103 (0x67). Ghidra: giá trị
                                     * +0x3C (unknowndata_offset) chỉ bounds-check —
                                     * dead load, UNKNOWN. */
                                    qWarning() << "Cannot read keymaster blob unknowndata offset";
                                }
                                else {
                                    p = data + 0x40;
                                    if (end - reinterpret_cast<longlong>(p) < 4) {
                                        /* QMessageLogger — ...:109 (0x6d) */
                                        qWarning() << "Cannot read keymaster blob keyparams offset";
                                    }
                                    else {
                                        const uint32_t keyparamsOffset =
                                            static_cast<uint32_t>(readI32(p));
                                                          /* Ghidra 893 (uVar4) */
                                        if (!(keyparamsOffset < blobSize &&
                                              keydataOffset < keyparamsOffset)) {
                                            /* Ghidra 1015-1027 — QMessageLogger
                                             * ...:114 (0x72): literal static
                                             * @0x41cf3638 (nội dung UNKNOWN) +=
                                             * number(keydataOffset). */
                                            qWarning()
                                                << QString::fromUtf8(reinterpret_cast<const char *>(0x41cf3638))
                                                << QString::number(keydataOffset);
                                        }
                                        else {
                                            longlong cursor =
                                                reinterpret_cast<longlong>(data) + keydataOffset;
                                                          /* Ghidra 895 */
                                            if (end - cursor < 4) {
                                                /* QMessageLogger — ...:121 (0x79) */
                                                qWarning() << "Cannot read keymaster blob keydata magic";
                                            }
                                            else {
                                                keydataMagic = readI32(
                                                    reinterpret_cast<const char *>(cursor));
                                                    /* Ghidra 906-907 */
                                                cursor += 4; /* Ghidra 908 */
                                                if (keydataMagic !=
                                                    static_cast<int32_t>(HUAWEI_HIKM_BLOB_MAGIC)) {
                                                    /* Ghidra 1000-1012 — QMessageLogger
                                                     * ...:126 (0x7e): literal static
                                                     * @0x41cf3548 (UNKNOWN) += number. */
                                                    qWarning()
                                                        << QString::fromUtf8(reinterpret_cast<const char *>(0x41cf3548))
                                                        << QString::number(keydataMagic);
                                                }
                                                else if (FUN_1404645a0(&cursor, end,
                                                                      &innerIvTemp, 0x10) == 0) {
                                                    /* QMessageLogger — ...:131 (0x83) */
                                                    qWarning() << "Cannot read keymaster blob iv";
                                                }
                                                else {
                                                    const char *sizePtr =
                                                        reinterpret_cast<const char *>(cursor);
                                                    if (end - cursor < 4) {
                                                        /* QMessageLogger — ...:137 (0x89) */
                                                        qWarning() << "Cannot read keymaster blob keydata data size";
                                                    }
                                                    else {
                                                        const uint32_t dataSize =
                                                            static_cast<uint32_t>(readI32(sizePtr));
                                                        cursor += 4; /* Ghidra 932-933 */
                                                        /* Ghidra 934-935:
                                                         * (dataSize - data) + cursor ==
                                                         * keyparamsOffset ⇔ keyparamsOffset
                                                         * == keydataOffset + 24 + dataSize
                                                         * (structs.h §5). */
                                                        const longlong lhs =
                                                            static_cast<longlong>(dataSize) -
                                                            reinterpret_cast<longlong>(data) + cursor;
                                                        if (lhs !=
                                                            static_cast<longlong>(keyparamsOffset)) {
                                                            /* Ghidra 984-997 — QMessageLogger
                                                             * ...:142 (0x8e): literal static
                                                             * @0x41cf36b8 (UNKNOWN) += number. */
                                                            qWarning()
                                                                << QString::fromUtf8(reinterpret_cast<const char *>(0x41cf36b8))
                                                                << QString::number(dataSize);
                                                        }
                                                        else if (FUN_1404645a0(&cursor, end,
                                                                                &keydataTemp, dataSize) == 0) {
                                                            /* QMessageLogger — ...:147 (0x93) */
                                                            qWarning() << "Cannot read keymaster blob keydata data";
                                                        }
                                                        else {
                                                            /* Thành công — Ghidra 939-971:
                                                             * move từng temp vào out theo thứ
                                                             * tự hmac → iv → magic → version
                                                             * → keydataMagic → keydataIv →
                                                             * keydata, rồi ok = 1 (+0x90). */
                                                            moveMsvcStringToOut(&out->hmac, &hmacTemp);
                                                            moveMsvcStringToOut(&out->iv, &ivTemp);
                                                            out->magic = magic;
                                                            out->version = version;
                                                            out->keydataMagic = keydataMagic;
                                                            moveMsvcStringToOut(&out->keydataIv, &innerIvTemp);
                                                            moveMsvcStringToOut(&out->keydata, &keydataTemp);
                                                            out->ok = true;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    /* Ghidra 971/1065-1079 + FUN_140464690/FUN_140464750: giải phóng temp —
     * move thành công đã reset source; free ở đây là no-op với temp rỗng. */
    freeMsvcStringHeapBlock(&keydataTemp);
    freeMsvcStringHeapBlock(&innerIvTemp);
    freeMsvcStringHeapBlock(&ivTemp);
    freeMsvcStringHeapBlock(&hmacTemp);
    return out;
}

/* ============================================================================
 * [VA: 0x1404665b0 | MOBILeditForensic.exe.c:730482 | FUN_1404665b0]
 * Reconstructed: copyRangeToDst — memmove dst ← [srcBegin, srcEnd) và trả
 *   dst + n (uninitialized-copy-style helper).
 * Original unit: AndroidDecryptTrustedCoreTee.cpp (dải VA, không logger —
 *   STYLE_GUIDE §4.2)
 * Ghidra 1094-1097: memmove(param_3, param_1, param_2 - param_1); return
 *   (param_2 - param_1) + param_3.
 * ============================================================================ */
longlong copyRangeToDst(void *srcBegin, longlong srcEnd, void *dst)
{
    const longlong n = srcEnd - reinterpret_cast<longlong>(srcBegin);
    memmove(dst, srcBegin, static_cast<size_t>(n));
    return n + reinterpret_cast<longlong>(dst);
}

/* ============================================================================
 * [VA: 0x1404665e0 | MOBILeditForensic.exe.c:730491 | FUN_1404665e0]
 * Reconstructed: destroyElemRange0x60 — destructor loop cho vector phần tử
 *   0x60 B (stride 0xC qword); FUN_1404587e0 = ext element destructor.
 * Original unit: AndroidDecryptTrustedCoreTee.cpp (dải VA — §4.2)
 * Ghidra 1100-1107.
 * ============================================================================ */
void destroyElemRange0x60(longlong *first, longlong *last)
{
    for (; first != last; first += 0xC) {
        FUN_1404587e0(first);
    }
}

/* Forward declaration — moveElemRange0x60 (FUN_1404668c0) được vecGrowMoveElem0x60
 * (FUN_140466620, thứ tự VA) gọi trước khi định nghĩa. */
undefined8 *moveElemRange0x60(undefined8 *first, undefined8 *last,
                              undefined8 *dst);

/* ============================================================================
 * [VA: 0x140466620 | MOBILeditForensic.exe.c:730502 | FUN_140466620]
 * Reconstructed: vecGrowMoveElem0x60 — MSVC std::vector<Elem 0x60 B>
 *   insert/grow: cấp buffer mới (capacity = max(count+1, cap×3/2) × 0x60;
 *   block > 0xFFF dùng pattern align (raw+0x27) & ~0x1F + header word tại
 *   dst-8), move-construct phần tử param_3 vào slot chèn, move
 *   [begin, insert) + [insert, end) sang hai bên slot (moveElemRange0x60),
 *   destroy phần tử cũ + free buffer cũ, cập nhật 3 word vec; trả slot chèn.
 * Original unit: AndroidDecryptTrustedCoreTee.cpp (dải VA — §4.2)
 * Ghidra 1131-1227. Ghi chú artifact:
 *   - lVar10 = (insert - begin)/6 + sign (1132) — magic-number; slot index =
 *     (lVar10 >> 4) - (lVar10 >> 0x3f) (1173).
 *   - overflow branch (1140-1148): hằng noise 0xff..c0/0xff..e7 — giữ verbatim.
 *   - new trả 0 → _invalid_parameter (1144-1145 → LAB_1404668ab).
 * ============================================================================ */
undefined8 *vecGrowMoveElem0x60(longlong *vec, undefined8 *insertPoint,
                                undefined8 *movedElem)
{
    const longlong begin  = vec[0];                       /* +0x00 */
    const longlong oldEnd = vec[1];                       /* +0x08 */
    const longlong capEnd = vec[2];                        /* +0x10 */

    const longlong delta   = reinterpret_cast<longlong>(insertPoint) - begin;
    const longlong insIdx6 = delta / 6 + (delta >> 63);   /* Ghidra 1132 */
    longlong count = (oldEnd - begin) / 0x60;             /* Ghidra 1133 */
    if (count == 0x2aaaaaaaaaaaaaaLL) {
        FUN_140459070();                                 /* length_error (noreturn) */
    }
    const longlong newCount = count + 1;                 /* Ghidra 1138 */
    const longlong oldCapCount = (capEnd - begin) / 0x60;/* Ghidra 1139 */

    longlong rawBlock   = 0;
    void    *newBuf     = nullptr;
    longlong newCapBytes = 0;

    if (0x2aaaaaaaaaaaaaaLL - (oldCapCount >> 1) < oldCapCount) {
        /* Ghidra 1140-1148: overflow branch — hằng noise; alloc + align. */
        newCapBytes = -0x40LL;                           /* Ghidra: uVar17 */
        rawBlock = reinterpret_cast<longlong>(
            FUN_140e361a4(static_cast<size_t>(0xffffffffffffffe7ULL)));
        if (rawBlock == 0) {
            _invalid_parameter_noinfo_noreturn();        /* Ghidra 1145 → 1404668ab */
        }
        newBuf = reinterpret_cast<void *>((rawBlock + 0x27) & ~0x1FLL);
        *reinterpret_cast<longlong *>(reinterpret_cast<char *>(newBuf) - 8) = rawBlock;
    }
    else {
        longlong grownCap = (oldCapCount >> 1) + oldCapCount; /* ×1.5, Ghidra 1150 */
        longlong want = newCount;
        if (newCount <= grownCap) {
            want = grownCap;                             /* Ghidra 1152-1154 */
        }
        if (0x2aaaaaaaaaaaaaaLL < want) {
            FUN_1400eab20();                             /* overflow throw (noreturn) */
        }
        newCapBytes = want * 0x60;                       /* Ghidra 1160 */
        if (newCapBytes == 0) {
            newBuf = nullptr;                           /* Ghidra 1161-1163 */
        }
        else if (newCapBytes <= 0xFFF) {
            newBuf = FUN_140e361a4(static_cast<size_t>(newCapBytes));
                                                          /* Ghidra 1165-1170 */
        }
        else {
            if (static_cast<longlong>(newCapBytes + 0x27) <= newCapBytes) {
                FUN_1400eab20();                         /* Ghidra 1167 */
            }
            rawBlock = reinterpret_cast<longlong>(
                FUN_140e361a4(static_cast<size_t>(newCapBytes + 0x27)));
            if (rawBlock == 0) {
                _invalid_parameter_noinfo_noreturn();    /* Ghidra 1145 → 1404668ab */
            }
            newBuf = reinterpret_cast<void *>((rawBlock + 0x27) & ~0x1FLL);
            *reinterpret_cast<longlong *>(reinterpret_cast<char *>(newBuf) - 8) = rawBlock;
                                                          /* Ghidra 1146-1147 */
        }
    }

    /* Ghidra 1173-1195: construct movedElem vào slot chèn — zero 4 qword đầu,
     * copy 4 qword, reset source SSO, zero 8 qword đuôi, copy 0x40 B đuôi
     * qua FUN_140466f50. */
    const longlong slotIdx = (insIdx6 >> 4) - (insIdx6 >> 63);
    longlong *slot = reinterpret_cast<longlong *>(
        reinterpret_cast<char *>(newBuf) + slotIdx * 0x60);
    slot[0] = 0; slot[1] = 0; slot[2] = 0; slot[3] = 0;   /* Ghidra 1174-1177 */
    slot[0] = movedElem[0];
    slot[1] = movedElem[1];
    slot[2] = movedElem[2];
    slot[3] = movedElem[3];                               /* Ghidra 1178-1183 */
    movedElem[2] = 0;                                      /* size = 0 */
    movedElem[3] = 0xF;                                   /* cap SSO, Ghidra 1184-1185 */
    *reinterpret_cast<char *>(&movedElem[0]) = '\0';      /* Ghidra 1186 */
    for (int i = 4; i < 12; ++i) slot[i] = 0;              /* Ghidra 1187-1194 */
    FUN_140466f50(slot + 4, movedElem + 4);                /* Ghidra 1195 */

    /* Ghidra 1196-1205: move [begin, insert) rồi [insert, end) sang 2 bên slot. */
    longlong *dstCur = reinterpret_cast<longlong *>(newBuf);
    longlong *srcCur = reinterpret_cast<longlong *>(begin);
    if (reinterpret_cast<longlong>(insertPoint) != oldEnd) {
        moveElemRange0x60(reinterpret_cast<undefined8 *>(srcCur),
                          insertPoint,
                          reinterpret_cast<undefined8 *>(dstCur));
        srcCur = reinterpret_cast<longlong *>(insertPoint);
        dstCur = reinterpret_cast<longlong *>(slot) + 0xC; /* Ghidra 1200-1203 */
    }
    moveElemRange0x60(reinterpret_cast<undefined8 *>(srcCur),
                      reinterpret_cast<undefined8 *>(oldEnd),
                      reinterpret_cast<undefined8 *>(dstCur));

    /* Ghidra 1206-1222: destroy phần tử cũ + free buffer cũ. */
    if (begin != 0) {
        destroyElemRange0x60(reinterpret_cast<longlong *>(begin),
                            reinterpret_cast<longlong *>(oldEnd));
        void *freed = reinterpret_cast<void *>(begin);
        if (0xFFF < ((capEnd - begin) / 0x60) * 0x60) {
            void **headerSlot = reinterpret_cast<void **>(begin - 8);
            void *headerWord = *headerSlot;
            const uint64_t gap = static_cast<uint64_t>(
                begin - 8 - reinterpret_cast<longlong>(headerWord));
            if (gap > 0x1F) _invalid_parameter_noinfo_noreturn();
            freed = headerWord;
        }
        thunk_FUN_140e3676c(freed);
    }

    /* Ghidra 1223-1225: cập nhật vec {begin, end, capEnd}. */
    vec[0] = reinterpret_cast<longlong>(newBuf);
    vec[1] = reinterpret_cast<longlong>(
        reinterpret_cast<char *>(newBuf) + newCount * 0x60);
    vec[2] = reinterpret_cast<longlong>(
        reinterpret_cast<char *>(newBuf) + newCapBytes);
    return reinterpret_cast<undefined8 *>(slot);
}

/* ============================================================================
 * [VA: 0x1404668c0 | MOBILeditForensic.exe.c:730623 | FUN_1404668c0]
 * Reconstructed: moveElemRange0x60 — move từng phần tử 0x60 B của
 *   [first, last) sang dst: zero+copy 4 qword đầu (string-like head), reset
 *   source về SSO-empty, zero 8 qword đuôi, copy 0x40 B đuôi qua
 *   FUN_140466f50; trả dst cuối.
 * Original unit: AndroidDecryptTrustedCoreTee.cpp (dải VA — §4.2)
 * Ghidra 1230-1271.
 * ============================================================================ */
undefined8 *moveElemRange0x60(undefined8 *first, undefined8 *last,
                              undefined8 *dst)
{
    for (undefined8 *src = first; src != last;
         src += 0xC, dst += 0xC) {                        /* stride 0x60 B */
        dst[0] = 0; dst[1] = 0; dst[2] = 0; dst[3] = 0;  /* Ghidra 1242-1245 */
        dst[0] = src[0];                                  /* Ghidra 1248 */
        dst[1] = src[1];                                  /* Ghidra 1249 */
        dst[2] = src[2];                                  /* Ghidra 1251 */
        dst[3] = src[3];                                  /* Ghidra 1252 */
        src[2] = 0;                                       /* size = 0, Ghidra 1253 */
        src[3] = 0xF;                                     /* cap SSO, Ghidra 1254 */
        *reinterpret_cast<char *>(&src[0]) = '\0';       /* Ghidra 1255 */
        for (int i = 4; i < 12; ++i) dst[i] = 0;          /* Ghidra 1256-1263 */
        FUN_140466f50(dst + 4, src + 4);                   /* Ghidra 1264 */
    }
    return dst;
}

/* ============================================================================
 * [VA: 0x140466980 | MOBILeditForensic.exe.c:730668 | FUN_140466980]
 * Reconstructed: castThrowToTarget — type_info cast: obj == 0 hoặc
 *   (obj[7] & ~3) == 0 hoặc __std_type_info_compare(ti+8, 0x14357ec18) != 0
 *   ⇒ FUN_140417db0 (bad_cast throw, noreturn); khác ⇒ trả obj[0].
 * Original unit: AndroidDecryptTrustedCoreTee.cpp (dải VA — §4.2)
 * Ghidra 1274-1294; type_info target 0x14357ec18.
 * ============================================================================ */
undefined8 castThrowToTarget(undefined8 *obj)
{
    if (obj != nullptr) {
        const uintptr_t ti = obj[7] &
            static_cast<uintptr_t>(0xfffffffffffffffc);   /* Ghidra 1280 */
        if (ti != 0 &&
            __std_type_info_compare(reinterpret_cast<const void *>(ti + 8),
                                   kTrustedCoreTargetTypeInfo) == 0) {
            return obj[0];                               /* Ghidra 1289 */
        }
    }
    FUN_140417db0();                                     /* bad_cast (noreturn) */
}

/* ============================================================================
 * [VA: 0x1404669d0 | MOBILeditForensic.exe.c:730692 | FUN_1404669d0]
 * Reconstructed: castToTargetOrNull — dynamic_cast-like: obj == 0 ⇒ 0;
 *   type_info tại *(obj+0x38) & ~3 khớp 0x14357ec18 ⇒ obj, ngược lại 0.
 * Original unit: AndroidDecryptTrustedCoreTee.cpp (dải VA — §4.2)
 * Ghidra 1297-1311.
 * ============================================================================ */
longlong castToTargetOrNull(longlong obj)
{
    if (obj == 0) {
        return 0;
    }
    const uintptr_t ti =
        static_cast<uintptr_t>(*reinterpret_cast<ulonglong *>(obj + 0x38)) &
        static_cast<uintptr_t>(0xfffffffffffffffc);      /* Ghidra 1306 */
    if (ti != 0 &&
        __std_type_info_compare(reinterpret_cast<const void *>(ti + 8),
                               kTrustedCoreTargetTypeInfo) == 0) {
        return obj;
    }
    return 0;
}

/* ============================================================================
 * [VA: 0x140466a10 | MOBILeditForensic.exe.c:730710 | FUN_140466a10]
 * Reconstructed: copyRangeToNewVector — param_1 = vector out {begin,end,
 *   capEnd}; param_2 = nguồn {begin,end}: size = end - begin; alloc =
 *   (size >> 3) * 8 (INFERRED: vector phần tử 8 B); size>>3 > 0x1fff...ff ⇒
 *   FUN_140466fc0 (overflow throw); block > 0xFFF ⇒ align (raw+0x27) & ~0x1F
 *   + header word; memmove toàn bộ size; end = begin + alloc.
 * Original unit: AndroidDecryptTrustedCoreTee.cpp (dải VA — §4.2)
 * Ghidra 1314-1365 (1335-1337: `swi(3)` artifact sau overflow throw).
 * ============================================================================ */
undefined8 *copyRangeToNewVector(undefined8 *vecOut,
                                 const undefined8 *srcRange)
{
    const char *srcBegin = reinterpret_cast<const char *>(srcRange[0]);
    const longlong size  = static_cast<longlong>(srcRange[1]) -
                          reinterpret_cast<longlong>(srcBegin);
    void *dst = nullptr;

    vecOut[0] = 0;                                        /* Ghidra 1328 */
    vecOut[1] = 0;                                        /* Ghidra 1329 */
    const longlong units = size >> 3;                    /* Ghidra 1330 */
    vecOut[2] = 0;                                        /* Ghidra 1331 */
    if (units != 0) {
        if (0x1fffffffffffffffLL < units) {
            FUN_140466fc0();                              /* overflow throw */
        }
        longlong bytes = units * 8;                       /* Ghidra 1339 */
        if (bytes != 0) {
            if (bytes < 0x1000) {
                dst = FUN_140e361a4(static_cast<size_t>(bytes));
                                                          /* Ghidra 1341-1343 */
            }
            else {
                if (static_cast<longlong>(bytes + 0x27) <= bytes) {
                    FUN_1400eab20();                      /* Ghidra 1345-1347 */
                }
                const longlong raw = reinterpret_cast<longlong>(
                    FUN_140e361a4(static_cast<size_t>(bytes + 0x27)));
                if (raw == 0) {
                    _invalid_parameter_noinfo_noreturn(); /* Ghidra 1350-1352 */
                }
                dst = reinterpret_cast<void *>((raw + 0x27) & ~0x1FLL);
                *reinterpret_cast<longlong *>(reinterpret_cast<char *>(dst) - 8) = raw;
                                                          /* Ghidra 1354-1355 */
            }
        }
        vecOut[0] = reinterpret_cast<undefined8>(dst); /* Ghidra 1358 */
        vecOut[1] = reinterpret_cast<undefined8>(dst); /* Ghidra 1359 */
        vecOut[2] = reinterpret_cast<undefined8>(
            reinterpret_cast<char *>(dst) + bytes);       /* Ghidra 1360 */
        memmove(dst, srcBegin, static_cast<size_t>(size));/* Ghidra 1361 */
        vecOut[1] = reinterpret_cast<undefined8>(
            reinterpret_cast<char *>(dst) + bytes);       /* Ghidra 1362 */
    }
    return vecOut;
}

} // namespace qunlocking
