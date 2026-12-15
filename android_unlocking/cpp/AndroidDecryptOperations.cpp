/*
 * AndroidDecryptOperations.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\AndroidDecryptOperations.cpp
 * Nguồn tái tạo: ../src/02_ree_tee_orchestrator.c lines 11384–14054 (cuối tệp) —
 *   66 hàm mang marker VA từ 0x140448050 đến 0x14044b9a0.
 * Subsystem: CAndroidDecryptOperations — Keymaster REE/TEE operation runner:
 *   - Ctor / scalar deleting dtor của CAndroidDecryptOperations (2 cặp shared_ptr:
 *     m_engineRef @ +0x08/+0x10 và m_teeRef @ +0x18/+0x20).
 *   - Extract key material từ keymaster blob qua CAndroidDecryptTee vft slot [4] (+0x20,
 *     RSA key parts {n, e, d}) và slot [5] (+0x28, AES raw key kèm std::function callback).
 *   - Thực thi keymaster purpose=1 (DECRYPT: AES-CBC / AES-GCM / RSA padding modes)
 *     và purpose=2 (SIGN: raw RSA private-key operation qua BIGNUM {n, e, d}).
 *   - Bridge callbacks (engine extra flags, directory scan, file read, QtMsgType logger)
 *     và các MSVC STL / variant / ASN.1-tag serialization helpers.
 * Style: xem STYLE_GUIDE.md.
 *
 * Mã QtMsgType trong các literal QMessageLogger:
 *   2 = qWarning, 3 = qCritical, 4 = qInfo, 5 = qFatal/qDebug (dynamic tại FUN_14044a100).
 * 18 vị trí mang literal đường dẫn nguồn gốc:
 *   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOperations.cpp"
 *   (1 site CRYPTO_free tại line 0x114 = 276; 17 site QMessageLogger QtMsgType 2).
 *
 * Scope choice: Tất cả 66 hàm được đặt bên trong `namespace qunlocking` (kèm
 *   anonymous namespace nội bộ cho các helper fold MsvcStdString / shared_ptr refcount
 *   / RB-tree lower_bound) để đồng nhất với `qunlocking::CAndroidDecryptOperations`
 *   trong `qunlocking/AndroidDecrypt.h` và precedent `AndroidDecryptTrustedCoreTee.cpp`.
 */

#include "qunlocking/AndroidDecrypt.h"
#include "../include/android_unlocking_structs.h"

#include <stdint.h>
#include <stddef.h>
#include <string.h>

/* ---- ext khai báo (hàm ngoài tập carved — MSVC CRT / STL / Qt5 / OpenSSL) ---- */

void  *FUN_140e361a4(size_t size);               /* ext: operator new */
void   thunk_FUN_140e3676c(void *block);         /* ext: operator delete thunk */
void   _invalid_parameter_noinfo_noreturn(void); /* ext: MSVC noreturn invalid parameter */
void   FUN_1400e7ad0(void);                      /* ext: MSVC std::_Xlength_error (string) */
void   FUN_1400eab20(void);                      /* ext: MSVC std::_Xbad_alloc / length throw */
void   FUN_1401ea010(void);                      /* ext: std::bad_variant_access throw (noreturn) */
void   FUN_140313790(void);                      /* ext: std::_Xout_of_range throw (noreturn) */

/* ext: OpenSSL 1.1 libcrypto (CRYPTO_free, RSA, BIGNUM) */
void      CRYPTO_free(void *ptr, const char *file, int line);
longlong  RSA_new(void);
void      RSA_free(longlong rsa);
int       RSA_set0_key(longlong rsa, undefined8 n, undefined8 e, undefined8 d);
longlong  BN_bin2bn(const void *s, int len, longlong ret);
void      BN_free(longlong bn);

/* ext: MsvcStdString / container helpers từ các đơn vị khác */
void           *FUN_1400ff800(void *dstStr, const void *src, size_t len);
longlong       *FUN_140293c50(void *dstStr, const void *srcStr);
longlong       *FUN_140295800(longlong *dstStr, const void *src, size_t len);
longlong       *FUN_14030e920(longlong *dstStr, const longlong *srcStr);
void            FUN_14030e3d0(void *str, uint64_t count, uint64_t reservedNoise,
                              size_t count2, char fillCh);
void            FUN_1403eaf50(longlong *threeStrings); /* destroy 3×MsvcStdString (RSA {n,e,d}) */
void            FUN_1403ea8e0(longlong elem);          /* element dtor cho _eh_vector_destructor */
undefined8      FUN_1403e4e40(longlong *vec);          /* destroy vector<MsvcStdString> */
void            FUN_1403e9060(void *treeOwner, void *headSlot, longlong *rootNode);
undefined8     *FUN_1403e9f10(undefined8 *dst, undefined8 *src); /* move-construct 0xC0 B (6×string) */
void            FUN_1403e8e20(longlong *vec, undefined8 *pos, undefined8 *elem);
void            _eh_vector_destructor_iterator_(void *ptr, size_t elemSize,
                                                size_t count, void (*dtor)(longlong));

/* ext: Keymaster CKeyParameters RB-tree & crypto helpers */
int             FUN_140431960(longlong *paramsTree, uint32_t tag); /* get KM_TAG_ALGORITHM (0x10000002) */
int             FUN_140431ad0(longlong *paramsTree, uint32_t tag); /* get KM_TAG_BLOCK_MODE (0x20000004) */
int             FUN_140431c40(longlong *paramsTree, uint32_t tag); /* get KM_TAG_PADDING (0x20000006) */
uint32_t        FUN_140447c40(longlong *paramsTree, uint32_t tag); /* get uint32 tag (MAC_LENGTH / MIN_MAC_LENGTH) */
longlong        FUN_1404417e0(longlong *paramsTree, uint32_t tag); /* contains uint32 tag -> bool in low byte */
undefined8     *FUN_14047f110(longlong *paramsTree, uint32_t tag); /* get blob tag -> MsvcStdString* (KM_TAG_NONCE) */
void            FUN_14047ec80(longlong *paramsTree, void *outStr,
                              uint32_t tag, void *defaultStr);     /* get optional blob tag (CALLER_NONCE/AAD 0x900003e8) */
void            FUN_140437e10(longlong *iterNodePtr);              /* RB-tree iterator increment */
void            FUN_140435ac0(longlong *outRange, longlong *srcParams,
                              undefined8 *keyBlob, longlong *ctx); /* build param slice */
void            FUN_140435910(longlong *outMerged, longlong *slicesRange,
                              void *tagScratch, longlong *ctx);    /* merge param slices */
void            FUN_14047e130(longlong *outTree, longlong *merged);/* build CKeyParameters RB-tree */
void            FUN_14043e540(longlong *merged);                   /* destroy merged param vector */
void            FUN_140447db0(longlong *dstStr, longlong *outIter,
                              longlong dstBegin, const void *first,
                              const void *last);                   /* string::replace/assign range */

/* ext: AES-CBC / AES-GCM / RSA primitive wrappers (OpenSSL EVP/RSA wrappers) */
void           *FUN_1405db000(int isDecrypt, const void *inData, uint64_t inLen,
                              const void *keyData, uint64_t keyLen,
                              void *outBuf, void *outCapOrLen,
                              const void *ivData, bool pkcs7Padding);
void           *FUN_1405db0c0(int modeZero, const void *cipherData, void *cipherLen,
                              const void *keyData, void *keyLen,
                              void *outBuf, void *outLen,
                              longlong ivData, uint64_t ivLen,
                              longlong tagData, longlong tagLen,
                              longlong aadData, uint64_t aadLen);
bool            FUN_1405e0ee0(longlong rsa, undefined8 *inStr,
                              longlong *outStr, uint32_t rsaPaddingMode);
ulonglong       FUN_1405e1820(longlong bnN, longlong bnE, longlong bnD,
                              longlong msgPtr, int msgLen,
                              longlong **outSigBuf, longlong *outSigLen);

/* ext: Engine / FS / RB-tree / serialization helpers called by 0x140449150..0x14044b8a0 */
undefined8      FUN_140418a50(longlong *engineObj);
longlong       *FUN_14041a3c0(longlong *engineObj, longlong *outVec);
void           *FUN_14041bb10(longlong *engineObj, void *outStr,
                              undefined8 pathArg, undefined8 extraArg);
undefined8     *FUN_140420760(longlong *dstTree, undefined8 *srcRoot,
                              longlong dstHead, undefined8 tagArg);
undefined8     *FUN_140420610(longlong **dstTree, undefined8 *srcRoot,
                              longlong *dstHead, undefined8 tagArg);
undefined8     *FUN_140443a30(undefined8 *str, uint64_t pos,
                              const void *prefix, uint64_t prefixLen);
undefined8      FUN_140e33af0(void *bufBegin, void *bufEnd); /* byte-swap / endian reverse range */
void            FUN_14041c8a0(undefined8 *outStr, const char *first, const char *last);
void            FUN_140433830(undefined8 *outObj, longlong *headerPair, ulonglong *itemsDesc);
void            FUN_14044bdd0(undefined8 *out, undefined8 arg2,
                              longlong *copiedTree, undefined8 arg4);

/* ext: RTTI / vftable symbols (MSVC / Ghidra symbols) */
struct TypeDescriptor;
extern const void *const CAndroidDecryptOperations_vftable;
    /* EVIDENCE: Ghidra symbol `qunlocking::CAndroidDecryptOperations::vftable` */
extern const void *const std__Func_impl_no_alloc_vftable;
    /* EVIDENCE: Ghidra symbol `std::_Func_impl_no_alloc<>::vftable` */
extern TypeDescriptor kAesDecryptCallbackRttiDescriptor;
    /* EVIDENCE: Ghidra symbol
     * `.P6A_NAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AEBVCKeyParameters@keymaster@support@androidDecrypt@@0AEAV01@@Z::RTTI_Type_Descriptor`
     * Signature decoded from MSVC mangled name:
     *   bool (__cdecl *)(std::string const &,
     *                    androidDecrypt::support::keymaster::CKeyParameters const &,
     *                    std::string const &,
     *                    std::string &) */

/* ext: Qt5 QMessageLogger / QTextStream / QString stand-ins (STYLE_GUIDE §5) */
QTextStream &qWarning(void);
QTextStream &qCritical(void);
QTextStream &qInfo(void);
QTextStream &qDebug(void);
QTextStream &operator<<(QTextStream &s, const char *msg);
QTextStream &operator<<(QTextStream &s, const QString &msg);
QString      QString_fromStdString(const MsvcStdString *str);

namespace qunlocking {

/* ---- Forward declarations trong cùng đơn vị AndroidDecryptOperations.cpp ---- */
void      FUN_140448140(undefined8 *guard);
void      FUN_1404481d0(longlong *str);
void      FUN_1404483d0(longlong *keyVariant);
bool      FUN_1404485f0(undefined8 *keyStr, longlong *paramsTree,
                        undefined8 *cipherStr, longlong *plainOut);
ulonglong FUN_140448f30(undefined8 *rsaParts, longlong *paramsTree,
                        undefined8 *cipherStr, longlong *plainOut);
ulonglong FUN_140449390(longlong self, undefined8 *keyBlob, longlong *paramsTree,
                        undefined8 unused4, undefined8 *inData, longlong *outData);
ulonglong FUN_1404496f0(longlong self, undefined8 *keyBlob, longlong *paramsTree,
                        undefined8 *outKeyVariant, undefined8 *inData);
ulonglong FUN_140449d10(longlong self, undefined8 *keyBlob, longlong *paramsTree,
                        undefined8 unused4, longlong *inData, longlong *outSig);

namespace {

/* literal nguồn gốc xuất hiện tại CRYPTO_free (0x114) */
static const char kOperationsSourcePath[] =
    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOperations.cpp";

/* Helper atomic decrement cho std::_Ref_count_base:
 *   _Uses tại ctrl + 0x08, _Weaks tại ctrl + 0x0C.
 *   Trả về giá trị cũ trước khi trừ 1 (khớp LOCK/UNLOCK trong Ghidra). */
inline int atomicDecrementInt(int *counter)
{
    /* QAtomicInt / MSVC _InterlockedDecrement pattern */
    const int prev = *counter;
    *counter = prev - 1;
    return prev;
}

/* Nhả control block std::shared_ptr:
 *   _Uses-- == 1 -> ctrl->vft[0](ctrl) (_Destroy), sau đó _Weaks-- == 1 -> ctrl->vft[1](ctrl) (_Delete_this). */
void releaseSharedControlBlock(longlong *ctrl)
{
    if (ctrl == nullptr) {
        return;
    }
    /* QAtomicInt _Uses (ctrl + 0x08) */
    if (atomicDecrementInt(reinterpret_cast<int *>(ctrl + 1)) == 1) {
        void (**vft)(longlong *) = *reinterpret_cast<void (***)(longlong *)>(ctrl);
        vft[0](ctrl);
        /* QAtomicInt _Weaks ((char*)ctrl + 0x0C) */
        int *weakPtr = reinterpret_cast<int *>(reinterpret_cast<char *>(ctrl) + 0x0C);
        if (atomicDecrementInt(weakPtr) == 1) {
            vft = *reinterpret_cast<void (***)(longlong *)>(ctrl);
            vft[1](ctrl);
        }
    }
}

/* Giải phóng buffer heap của MsvcStdString (nếu capacity > 0x0F), bao gồm xử lý
 * over-aligned allocation (> 0xFFF byte lưu raw pointer tại ptr[-8], kiểm tra delta <= 0x1F). */
void freeMsvcStringHeapOnly(MsvcStdString *str)
{
    if (str->capacity > 0x0FULL) {
        void *ptr = str->u.heap_ptr;
        void *rawBlock = ptr;
        if (str->capacity + 1ULL > 0xFFFULL) {
            rawBlock = *reinterpret_cast<void **>(static_cast<char *>(ptr) - 8);
            const uint64_t delta = static_cast<uint64_t>(
                static_cast<char *>(ptr) - 8 - static_cast<char *>(rawBlock));
            if (delta > 0x1FULL) {
                /* ext: MSVC size/alignment guard */
                // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
            }
        }
        thunk_FUN_140e3676c(rawBlock);
    }
}

/* Giải phóng heap + đưa MsvcStdString về trạng thái SSO rỗng (size=0, cap=0xF, buf[0]=0). */
void resetMsvcStringSso(MsvcStdString *str)
{
    freeMsvcStringHeapOnly(str);
    str->size = 0;
    str->capacity = 0x0FULL;
    str->u.inline_buf[0] = '\0';
}

/* Lấy con trỏ dữ liệu đọc/ghi của MsvcStdString (SSO inline vs heap). */
inline char *msvcStringDataPtr(MsvcStdString *str)
{
    return (str->capacity > 0x0FULL) ? str->u.heap_ptr : str->u.inline_buf;
}

inline const char *msvcStringConstPtr(const MsvcStdString *str)
{
    return (str->capacity > 0x0FULL) ? str->u.heap_ptr : str->u.inline_buf;
}

/* Khởi tạo MsvcStdString với kích thước `initialSize` điền '\0' (khớp pattern
 * FUN_14030e3d0 khi > 0x0F hoặc memset SSO inline trong FUN_1404485f0). */
void initZeroedMsvcString(MsvcStdString *str, uint64_t initialSize, uint64_t noiseTag)
{
    memset(str, 0, sizeof(MsvcStdString));
    str->capacity = 0x0FULL;
    if (initialSize == 0) {
        str->u.inline_buf[0] = '\0';
        str->size = 0;
    } else if (initialSize > 0x0FULL) {
        FUN_14030e3d0(str, initialSize, noiseTag, initialSize, '\0');
    } else {
        str->size = initialSize;
        memset(str->u.inline_buf, 0, static_cast<size_t>(initialSize));
        str->u.inline_buf[initialSize] = '\0';
    }
}

/* Điều chỉnh kích thước MsvcStdString sau khi gọi hàm crypto ghi trực tiếp vào buffer
 * (khớp hậu xử lý `if (local_f8 < newLen) ... else ...` trong FUN_1404485f0). */
void resizeMsvcStringAfterCrypto(MsvcStdString *str, uint64_t newLen, uint64_t noiseTag)
{
    if (str->size < newLen) {
        const uint64_t extra = newLen - str->size;
        if (str->capacity - str->size < extra) {
            FUN_14030e3d0(str, extra, noiseTag, extra, '\0');
        } else {
            char *base = msvcStringDataPtr(str) + str->size;
            str->size = newLen;
            memset(base, 0, static_cast<size_t>(extra));
            base[extra] = '\0';
        }
    } else {
        char *base = msvcStringDataPtr(str);
        str->size = newLen;
        base[newLen] = '\0';
    }
}

/* RB-tree lower_bound trên CKeyParameters (MSVC std::_Tree<keymaster_tag_t, ...>):
 *   head = *paramsTree; root = head[1]; node+0x19 = _Isnil; *(uint32_t*)(node+0x20) = tag key.
 *   Trả về true nếu tồn tại node có key == `tag` (lower_bound != head && key < tag+1). */
bool keyParamsContainsTag(const longlong *paramsTree, uint32_t tag)
{
    const undefined8 *head = reinterpret_cast<const undefined8 *>(*paramsTree);
    const undefined8 *cur = reinterpret_cast<const undefined8 *>(head[1]);
    const undefined8 *cand = head;
    while (*reinterpret_cast<const char *>(reinterpret_cast<const char *>(cur) + 0x19) == '\0') {
        const uint32_t curTag = *reinterpret_cast<const uint32_t *>(cur + 4);
        if (curTag < tag) {
            cur = reinterpret_cast<const undefined8 *>(cur[2]); /* right */
        } else {
            cand = cur;
            cur = reinterpret_cast<const undefined8 *>(cur[0]); /* left */
        }
    }
    return (*reinterpret_cast<const char *>(reinterpret_cast<const char *>(cand) + 0x19) == '\0') &&
           (*reinterpret_cast<const uint32_t *>(cand + 4) <= tag);
}

/* Cấp phát node sentinel 0x58 B cho MSVC std::_Tree (_Myhead: left=parent=right=self,
 * _Color=1 (_Black), _Isnil=1 -> word 0x0101 tại +0x18). */
longlong allocateRbtreeHead0x58(void)
{
    const longlong head = reinterpret_cast<longlong>(FUN_140e361a4(0x58));
    *reinterpret_cast<longlong *>(head + 0x00) = head;
    *reinterpret_cast<longlong *>(head + 0x08) = head;
    *reinterpret_cast<longlong *>(head + 0x10) = head;
    *reinterpret_cast<uint16_t *>(head + 0x18) = 0x0101U;
    return head;
}

/* Cập nhật leftmost (+0x00) và rightmost (+0x10) trên sentinel `head` sau khi clone cây. */
void fixupClonedRbtreeExtremes(longlong *head)
{
    longlong *root = reinterpret_cast<longlong *>(head[1]);
    if (*reinterpret_cast<char *>(reinterpret_cast<char *>(root) + 0x19) == '\0') {
        longlong *leftmost = root;
        longlong *nextLeft = reinterpret_cast<longlong *>(*leftmost);
        while (*reinterpret_cast<char *>(reinterpret_cast<char *>(nextLeft) + 0x19) == '\0') {
            leftmost = nextLeft;
            nextLeft = reinterpret_cast<longlong *>(*nextLeft);
        }
        head[0] = reinterpret_cast<longlong>(leftmost);

        longlong rightmost = head[1];
        longlong nextRight = *reinterpret_cast<longlong *>(rightmost + 0x10);
        while (*reinterpret_cast<char *>(nextRight + 0x19) == '\0') {
            rightmost = nextRight;
            nextRight = *reinterpret_cast<longlong *>(nextRight + 0x10);
        }
        head[2] = rightmost;
    } else {
        head[0] = reinterpret_cast<longlong>(head);
        head[2] = reinterpret_cast<longlong>(head);
    }
}

} // namespace

/* ============================================================================
 * Layout nội bộ dùng trong AndroidDecryptOperations.cpp (INFERRED từ Ghidra):
 *
 * 1) SKeyMaterialVariant (0x68 B — std::variant<std::string, SRsaKeyParts>):
 *      +0x00..+0x1F : MsvcStdString aesKey     (active khi index == 0)
 *      +0x00..+0x5F : SRsaKeyParts {           (active khi index == 1)
 *                       MsvcStdString n;       // +0x00 (param_1 + 0)
 *                       MsvcStdString e;       // +0x20 (param_1 + 4)
 *                       MsvcStdString d;       // +0x40 (param_1 + 8)
 *                     }
 *      +0x60        : int8_t variantIndex      ((char)param_1[0xc]: 0=AES, 1=RSA, -1=valueless)
 *
 * 2) STeeRsaExtractRequest (truyền vào CAndroidDecryptTee vft[4] +0x20 tại FUN_1404496f0):
 *      +0x00 : const void   *blobData
 *      +0x08 : uint64_t      blobSize
 *      +0x10 : longlong     *paramsTree
 *      +0x18 : MsvcStdString rsaN              (local_1a0)
 *      +0x38 : MsvcStdString rsaE              (local_180)
 *      +0x58 : MsvcStdString rsaD              (local_160)
 *
 * 3) STeeAesExtractRequest (truyền vào CAndroidDecryptTee vft[5] +0x28 tại FUN_1404496f0):
 *      +0x00 : const void   *blobData          (local_138)
 *      +0x08 : uint64_t      blobSize          (local_130)
 *      +0x10 : std::function<bool(...)> decryptCb (0x40 B SBO: storage +0x10..+0x47, _Mystorage ptr +0x48 = local_f0)
 *      +0x50 : const void   *inDataPtr         (local_e8)
 *      +0x58 : uint64_t      inDataSize        (local_e0)
 *      +0x60 : longlong     *paramsTree        (local_d8)
 *      +0x68 : MsvcStdString outAesKey         (local_d0..local_b8)
 *      (Khớp FUN_140448230 dtor: reset string @ +0x68, destroy std::function @ +0x10/+0x48!)
 * ============================================================================ */

/* [VA: 0x140448050 | MOBILeditForensic.exe.c:707456 | FUN_140448050]
 * Reconstructed: qunlocking::CAndroidDecryptOperations::CAndroidDecryptOperations
 * Original unit: AndroidDecryptOperations.cpp
 * Evidence:      Ghidra symbol `qunlocking::CAndroidDecryptOperations::vftable`;
 *                khai báo tại `qunlocking/AndroidDecrypt.h` lines 124–131.
 *                Cài đặt vftable tại +0x00, move-construct 2 cặp std::shared_ptr
 *                (`param_2` -> +0x08/+0x10 `m_engineRef`, `param_3` -> +0x18/+0x20
 *                `m_keystoreRef` / `CAndroidDecryptTee`), rồi dọn control block cũ
 *                trên `param_2`/`param_3` (đã zero nên nhánh if không chạy, giữ đúng
 *                mã sinh MSVC cho by-value shared_ptr parameter dtor).
 */
undefined8 *FUN_140448050(undefined8 *param_1, undefined8 *param_2, undefined8 *param_3)
{
    *param_1 = reinterpret_cast<undefined8>(CAndroidDecryptOperations_vftable);
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[1] = param_2[0];
    param_1[2] = param_2[1];
    param_2[1] = 0;
    param_2[0] = 0;

    param_1[3] = 0;
    param_1[4] = 0;
    param_1[3] = param_3[0];
    param_1[4] = param_3[1];
    param_3[0] = 0;
    param_3[1] = 0;

    releaseSharedControlBlock(reinterpret_cast<longlong *>(param_2[1]));
    releaseSharedControlBlock(reinterpret_cast<longlong *>(param_3[1]));
    return param_1;
}

/* [VA: 0x140448140 | MOBILeditForensic.exe.c:707521 | FUN_140448140]
 * Reconstructed: qunlocking::ScopedOpenSslBuffer::dtor (RAII guard cho CRYPTO_free)
 * Original unit: AndroidDecryptOperations.cpp (line 0x114 = 276)
 * Ghi chú:       `param_1[0]` trỏ tới biến con trỏ buffer (`void **`), byte tại
 *                `param_1 + 1` (+0x08) là cờ active/armed. Khi cờ != 0, giải phóng
 *                `*(*param_1)` qua `CRYPTO_free(..., AndroidDecryptOperations.cpp, 0x114)`.
 */
void FUN_140448140(undefined8 *param_1)
{
    if (*reinterpret_cast<const char *>(param_1 + 1) != '\0') {
        void **slot = reinterpret_cast<void **>(*param_1);
        CRYPTO_free(*slot, kOperationsSourcePath, 0x114);
    }
}

/* [VA: 0x140448170 | MOBILeditForensic.exe.c:707534 | FUN_140448170]
 * Reconstructed: qunlocking::ScopedCFunctionGuard::dtorA (RAII deleter `{fn, handle}`)
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Khi `param_1[1] != 0` (ví dụ `BIGNUM*` hoặc `RSA*`), gọi hàm dọn tại
 *                `param_1[0]` (ví dụ `BN_free(param_1[1])` — Ghidra không hiện đối số RCX
 *                nếu chữ ký chưa gắn, truyền `param_1[1]` theo ABI x64).
 */
void FUN_140448170(undefined8 *param_1)
{
    if (param_1[1] != 0) {
        void (*deleter)(undefined8) = reinterpret_cast<void (*)(undefined8)>(*param_1);
        deleter(param_1[1]);
    }
}

/* [VA: 0x140448190 | MOBILeditForensic.exe.c:707545 | FUN_140448190]
 * Reconstructed: qunlocking::ScopedCFunctionGuard::dtorB (identical COMDAT twin của 0x140448170)
 * Original unit: AndroidDecryptOperations.cpp
 */
void FUN_140448190(undefined8 *param_1)
{
    if (param_1[1] != 0) {
        void (*deleter)(undefined8) = reinterpret_cast<void (*)(undefined8)>(*param_1);
        deleter(param_1[1]);
    }
}

/* [VA: 0x1404481d0 | MOBILeditForensic.exe.c:707556 | FUN_1404481d0]
 * Reconstructed: qunlocking::destroyMsvcStdString (`std::string::~basic_string`)
 * Original unit: AndroidDecryptOperations.cpp
 */
void FUN_1404481d0(longlong *param_1)
{
    resetMsvcStringSso(reinterpret_cast<MsvcStdString *>(param_1));
}

/* [VA: 0x140448230 | MOBILeditForensic.exe.c:707581 | FUN_140448230]
 * Reconstructed: qunlocking::STeeAesExtractRequest::dtor
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Dọn struct request 0x88 B truyền cho `CAndroidDecryptTee` vft[5] (+0x28):
 *                1) Reset `MsvcStdString` kết quả tại `+0x68` (size@+0x78, cap@+0x80).
 *                2) Hủy `std::function` tại `+0x10..+0x48`: nếu `_Mystorage` ptr tại `+0x48`
 *                   khác null, gọi `_Delete_this(impl, impl != inlineStorageAt10)` (vft +0x20)
 *                   rồi xóa con trỏ `+0x48 = 0`.
 */
void FUN_140448230(longlong param_1)
{
    MsvcStdString *outKey = reinterpret_cast<MsvcStdString *>(param_1 + 0x68);
    resetMsvcStringSso(outKey);

    longlong *funcImpl = *reinterpret_cast<longlong **>(param_1 + 0x48);
    if (funcImpl != nullptr) {
        const bool isHeapAllocated = (funcImpl != reinterpret_cast<longlong *>(param_1 + 0x10));
        void (*deleteThisFn)(longlong *, bool) = *reinterpret_cast<void (**)(longlong *, bool)>(
            *funcImpl + 0x20);
        deleteThisFn(funcImpl, isHeapAllocated);
        *reinterpret_cast<longlong **>(param_1 + 0x48) = nullptr;
    }
}

/* [VA: 0x1404482c0 | MOBILeditForensic.exe.c:707613 | FUN_1404482c0]
 * Reconstructed: qunlocking::CAndroidDecryptOperations::scalarDeletingDtor (vft slot [0])
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Nhả control block của `m_keystoreRef` (+0x20) trước, sau đó `m_engineRef`
 *                (+0x10) theo đúng thứ tự ngược của thành viên lớp; nếu `(flags & 1) != 0`
 *                thì gọi `operator delete(this)`.
 */
void *FUN_1404482c0(void *param_1, ulonglong param_2)
{
    char *selfBytes = static_cast<char *>(param_1);
    releaseSharedControlBlock(*reinterpret_cast<longlong **>(selfBytes + 0x20));
    releaseSharedControlBlock(*reinterpret_cast<longlong **>(selfBytes + 0x10));
    if ((param_2 & 1ULL) != 0) {
        thunk_FUN_140e3676c(param_1);
    }
    return param_1;
}

/* [VA: 0x140448370 | MOBILeditForensic.exe.c:707668 | FUN_140448370]
 * Reconstructed: qunlocking::FuncBaseNoAlloc::scalarDeletingDtor
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Scalar deleting dtor cho `std::_Func_impl_no_alloc<FnPtr, bool, ...>`:
 *                giải phóng bộ nhớ nếu `(param_2 & 1) != 0`.
 */
void *FUN_140448370(void *param_1, ulonglong param_2)
{
    if ((param_2 & 1ULL) != 0) {
        thunk_FUN_140e3676c(param_1);
    }
    return param_1;
}

/* [VA: 0x1404483a0 | MOBILeditForensic.exe.c:707679 | FUN_1404483a0]
 * Reconstructed: qunlocking::AesDecryptFuncImpl::_Copy (std::_Func_base::_Copy vft[0])
 * Original unit: AndroidDecryptOperations.cpp
 * Evidence:      Ghidra symbol `std::_Func_impl_no_alloc<>::vftable`
 */
undefined8 *FUN_1404483a0(longlong param_1, undefined8 *param_2)
{
    param_2[0] = reinterpret_cast<undefined8>(std__Func_impl_no_alloc_vftable);
    param_2[1] = *reinterpret_cast<undefined8 *>(param_1 + 8);
    return param_2;
}

/* [VA: 0x1404483c0 | MOBILeditForensic.exe.c:707689 | FUN_1404483c0]
 * Reconstructed: qunlocking::AesDecryptFuncImpl::_Delete_this (std::_Func_base::_Delete_this vft[4])
 * Original unit: AndroidDecryptOperations.cpp
 */
void FUN_1404483c0(void *param_1, char param_2)
{
    if (param_2 != '\0') {
        thunk_FUN_140e3676c(param_1);
    }
}

/* [VA: 0x1404483d0 | MOBILeditForensic.exe.c:707701 | FUN_1404483d0]
 * Reconstructed: qunlocking::SKeyMaterialVariant::dtor
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Hủy `std::variant<std::string, SRsaKeyParts>` dựa trên discriminator
 *                tại byte `+0x60` (`(char)param_1[0xc]`):
 *                - `-1` (valueless_by_exception): không làm gì
 *                - `0`  (std::string — AES key): hủy 1 `MsvcStdString` tại `+0x00`
 *                - `!= 0` (`1` — SRsaKeyParts): gọi `FUN_1403eaf50` hủy 3 string `{n, e, d}`.
 */
void FUN_1404483d0(longlong *param_1)
{
    const signed char activeIdx = *reinterpret_cast<const signed char *>(param_1 + 0xC);
    if (activeIdx != -1) {
        if (activeIdx != 0) {
            FUN_1403eaf50(param_1);
            return;
        }
        resetMsvcStringSso(reinterpret_cast<MsvcStdString *>(param_1));
    }
}

/* [VA: 0x140448450 | MOBILeditForensic.exe.c:707732 | FUN_140448450]
 * Reconstructed: qunlocking::AesDecryptFuncImpl::_Do_call (std::_Func_base::_Do_call vft[2])
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Forward 4 đối số `(key, keyParams, cipher, plainOut)` tới con trỏ hàm
 *                lưu tại `this + 0x08` (trong `FUN_1404496f0` được gắn = `FUN_1404485f0`).
 */
void FUN_140448450(longlong param_1, undefined8 param_2, undefined8 param_3,
                   undefined8 param_4, undefined8 param_5)
{
    // WARNING: Could not recover jumptable at 0x00014044846e. Too many branches
    // WARNING: Treating indirect jump as call
    void (*fn)(undefined8, undefined8, undefined8, undefined8) =
        *reinterpret_cast<void (**)(undefined8, undefined8, undefined8, undefined8)>(param_1 + 8);
    fn(param_2, param_3, param_4, param_5);
}

/* [VA: 0x140448480 | MOBILeditForensic.exe.c:707744 | FUN_140448480]
 * Reconstructed: qunlocking::AesDecryptFuncImpl::_Get (std::_Func_base::_Get vft[5])
 * Original unit: AndroidDecryptOperations.cpp
 */
longlong FUN_140448480(longlong param_1)
{
    return param_1 + 8;
}

/* [VA: 0x140448490 | MOBILeditForensic.exe.c:707752 | FUN_140448490]
 * Reconstructed: qunlocking::AesDecryptFuncImpl::_Move (std::_Func_base::_Move vft[1])
 * Original unit: AndroidDecryptOperations.cpp
 * Evidence:      Ghidra symbol `std::_Func_impl_no_alloc<>::vftable`
 */
undefined8 *FUN_140448490(longlong param_1, undefined8 *param_2)
{
    param_2[0] = reinterpret_cast<undefined8>(std__Func_impl_no_alloc_vftable);
    param_2[1] = *reinterpret_cast<undefined8 *>(param_1 + 8);
    return param_2;
}

/* [VA: 0x1404484b0 | MOBILeditForensic.exe.c:707762 | FUN_1404484b0]
 * Reconstructed: qunlocking::AesDecryptFuncImpl::_Target_type (std::_Func_base::_Target_type vft[3])
 * Original unit: AndroidDecryptOperations.cpp
 * Evidence:      Ghidra RTTI symbol cho chữ ký callback giải mã AES:
 *                `bool (*)(const std::string &, const androidDecrypt::support::keymaster::CKeyParameters &,
 *                          const std::string &, std::string &)`
 */
TypeDescriptor *FUN_1404484b0(void)
{
    return &kAesDecryptCallbackRttiDescriptor;
}

/* [VA: 0x1404484c0 | MOBILeditForensic.exe.c:707771 | FUN_1404484c0]
 * Reconstructed: qunlocking::CAndroidDecryptOperations::dispatchDecryptWithExtractedKey
 * Original unit: AndroidDecryptOperations.cpp (QMessageLogger line 0x9d = 157)
 * Ghi chú:       Tra `KM_TAG_ALGORITHM` (`0x10000002`) trong `param_3` (`CKeyParameters`):
 *                - `1` (`KM_ALGORITHM_RSA`): yêu cầu `param_2` (`SKeyMaterialVariant`) ở
 *                  state `1` (`SRsaKeyParts`, nếu khác -> throw `bad_variant_access`), rồi
 *                  gọi `FUN_140448f30` (RSA decrypt).
 *                - `0x20` (`32` = `KM_ALGORITHM_AES`): yêu cầu variant state `0` (`std::string`),
 *                  rồi gọi `FUN_1404485f0` (AES-CBC / AES-GCM decrypt).
 *                - Khác hoặc thiếu tag: `qWarning() << "Algorithm not implemented"`.
 */
ulonglong FUN_1404484c0(undefined8 param_1, undefined8 *param_2, longlong *param_3,
                        undefined8 *param_4, longlong *param_5)
{
    (void)param_1;
    if (keyParamsContainsTag(param_3, 0x10000002U)) {
        const int algorithm = FUN_140431960(param_3, 0x10000002U);
        const signed char variantIdx = *reinterpret_cast<const signed char *>(param_2 + 0xC);
        if (algorithm == 1) {
            if (variantIdx == 1) {
                return FUN_140448f30(param_2, param_3, param_4, param_5);
            }
            // WARNING: Subroutine does not return
            FUN_1401ea010();
        } else if (algorithm == 0x20) {
            if (variantIdx == 0) {
                const bool ok = FUN_1404485f0(param_2, param_3, param_4, param_5);
                return ok ? 1ULL : 0ULL;
            }
            // WARNING: Subroutine does not return
            FUN_1401ea010();
        }
    }

    /* QMessageLogger — AndroidDecryptOperations.cpp:157 (0x9d), QtMsgType 2 */
    qWarning() << "Algorithm not implemented";
    return 0ULL;
}

/* [VA: 0x1404485f0 | MOBILeditForensic.exe.c:707834 | FUN_1404485f0]
 * Reconstructed: qunlocking::decryptAesKeymasterOperation
 * Original unit: AndroidDecryptOperations.cpp (QMessageLogger lines 0xab=171, 0xb5=181, 0xbf=191, 0xcd=205)
 * Evidence:      Được đăng ký làm callback trong `FUN_1404496f0` (RTTI tại `FUN_1404484b0`).
 *                Giải mã AES theo `KM_TAG_BLOCK_MODE` (`0x20000004`):
 *                - `2` (`KM_MODE_CBC`): bắt buộc có `KM_TAG_NONCE` (`0x900003e9`), đọc
 *                  optional `KM_TAG_PADDING` (`0x20000006`, mặc định `1` = `KM_PAD_NONE`),
 *                  cấp phát buffer `(padding != 1 ? 16 : 0) + cipherLen`, gọi `FUN_1405db000`
 *                  (AES-CBC decrypt), copy sang `param_4` và trả `param_4.size != 0`.
 *                - `0x20` (`32` = `KM_MODE_GCM`): bắt buộc có `KM_TAG_NONCE` (`0x900003e9`)
 *                  và `KM_TAG_MAC_LENGTH` (`0x300003eb`); đọc optional AAD (`0x900003e8`)
 *                  và kiểm tra `KM_TAG_MIN_MAC_LENGTH` (`0x30000008`) <= `(macBits >> 3) * 8`;
 *                  tách ciphertext `[0 .. N - tagBytes)` và auth tag `[N - tagBytes .. N)`,
 *                  gọi `FUN_1405db0c0` (AES-GCM decrypt + verify tag), gán vào `param_4`.
 *                - Mode `1` (`ECB`), `3` (`CTR`), hoặc khác -> `"Unsupported block mode"`.
 */
bool FUN_1404485f0(undefined8 *param_1, longlong *param_2, undefined8 *param_3, longlong *param_4)
{
    const MsvcStdString *keyStr = reinterpret_cast<const MsvcStdString *>(param_1);
    const MsvcStdString *cipherStr = reinterpret_cast<const MsvcStdString *>(param_3);

    if (keyParamsContainsTag(param_2, 0x20000004U)) {
        const int blockMode = FUN_140431ad0(param_2, 0x20000004U);
        if (blockMode != 1) {
            if (blockMode == 2) {
                /* ---- KM_MODE_CBC (2) ---- */
                if (!keyParamsContainsTag(param_2, 0x900003e9U)) {
                    /* QMessageLogger — AndroidDecryptOperations.cpp:191 (0xbf), QtMsgType 2 */
                    qWarning() << "Invalid params for CBC mode";
                    return false;
                }

                const MsvcStdString *ivStr = reinterpret_cast<const MsvcStdString *>(
                    FUN_14047f110(param_2, 0x900003e9U));
                int paddingMode = 1; /* KM_PAD_NONE */
                if (keyParamsContainsTag(param_2, 0x20000006U)) {
                    paddingMode = FUN_140431c40(param_2, 0x20000006U);
                }

                const char *ivPtr = msvcStringConstPtr(ivStr);
                const char *keyPtr = msvcStringConstPtr(keyStr);
                const uint64_t keyLen = keyStr->size;
                const char *cipherPtr = msvcStringConstPtr(cipherStr);
                const uint64_t cipherLen = cipherStr->size;

                const bool hasPadding = (paddingMode != 1);
                const uint64_t outBufInitLen = (hasPadding ? 0x10ULL : 0ULL) + cipherLen;

                MsvcStdString plainBuf;
                initZeroedMsvcString(&plainBuf, outBufInitLen, 1ULL);

                const uint64_t writtenLen = reinterpret_cast<uint64_t>(
                    FUN_1405db000(1, cipherPtr, cipherLen, keyPtr, keyLen,
                                  msvcStringDataPtr(&plainBuf),
                                  reinterpret_cast<void *>(plainBuf.size),
                                  ivPtr, hasPadding));

                resizeMsvcStringAfterCrypto(&plainBuf, writtenLen, 1ULL);
                FUN_14030e920(param_4, reinterpret_cast<const longlong *>(&plainBuf));
                freeMsvcStringHeapOnly(&plainBuf);
                return (param_4[2] != 0);
            }

            if (blockMode != 3 && blockMode == 0x20) {
                /* ---- KM_MODE_GCM (32 = 0x20) ---- */
                if (!keyParamsContainsTag(param_2, 0x900003e9U) ||
                    !keyParamsContainsTag(param_2, 0x300003ebU)) {
                    /* QMessageLogger — AndroidDecryptOperations.cpp:171 (0xab), QtMsgType 2 */
                    qWarning() << "Invalid params for GCM mode";
                    return false;
                }

                MsvcStdString emptyDefault;
                initZeroedMsvcString(&emptyDefault, 0, 0);
                MsvcStdString aadStr;
                memset(&aadStr, 0, sizeof(aadStr));
                FUN_14047ec80(param_2, &aadStr, 0x900003e8U, &emptyDefault);
                resetMsvcStringSso(&emptyDefault);

                const MsvcStdString *ivStr = reinterpret_cast<const MsvcStdString *>(
                    FUN_14047f110(param_2, 0x900003e9U));
                const uint32_t macLenBits = FUN_140447c40(param_2, 0x300003ebU);
                const uint64_t tagByteLen = static_cast<uint64_t>(macLenBits >> 3);

                const longlong hasMinMac = FUN_1404417e0(param_2, 0x30000008U);
                bool tagLenValid = true;
                if (static_cast<char>(hasMinMac) != '\0') {
                    const uint32_t minMacBits = FUN_140447c40(param_2, 0x30000008U);
                    if (minMacBits > (macLenBits >> 3) * 8U) {
                        tagLenValid = false;
                    }
                }

                bool ok = false;
                if (tagLenValid) {
                    const char *aadPtr = msvcStringConstPtr(&aadStr);
                    const uint64_t aadLen = aadStr.size;

                    if (cipherStr->size < cipherStr->size - tagByteLen) {
                        /* ext: substr out_of_range guard when cipherStr->size < tagByteLen */
                        // WARNING: Subroutine does not return
                        FUN_140313790();
                    }

                    const char *cipherFullPtr = msvcStringConstPtr(cipherStr);
                    MsvcStdString tagSubstr;
                    memset(&tagSubstr, 0, sizeof(tagSubstr));
                    FUN_1400ff800(&tagSubstr,
                                  cipherFullPtr + (cipherStr->size - tagByteLen),
                                  static_cast<size_t>(tagByteLen));

                    const char *tagPtr = msvcStringConstPtr(&tagSubstr);
                    const longlong tagLen = static_cast<longlong>(tagSubstr.size);
                    const char *ivPtr = msvcStringConstPtr(ivStr);
                    const uint64_t ivLen = ivStr->size;
                    const char *keyPtr = msvcStringConstPtr(keyStr);
                    void *keyLenAsPtr = reinterpret_cast<void *>(keyStr->size);

                    const uint64_t totalLen = cipherStr->size;
                    uint64_t bodyLen = totalLen - tagByteLen;
                    if (totalLen < bodyLen) {
                        bodyLen = totalLen;
                    }

                    MsvcStdString bodySubstr;
                    memset(&bodySubstr, 0, sizeof(bodySubstr));
                    FUN_1400ff800(&bodySubstr, cipherFullPtr, static_cast<size_t>(bodyLen));

                    MsvcStdString plainBuf;
                    initZeroedMsvcString(&plainBuf, bodySubstr.size, 0x0EULL);

                    const uint64_t writtenLen = reinterpret_cast<uint64_t>(
                        FUN_1405db0c0(0,
                                      msvcStringConstPtr(&bodySubstr),
                                      reinterpret_cast<void *>(bodySubstr.size),
                                      keyPtr, keyLenAsPtr,
                                      msvcStringDataPtr(&plainBuf),
                                      reinterpret_cast<void *>(plainBuf.size),
                                      reinterpret_cast<longlong>(ivPtr), ivLen,
                                      reinterpret_cast<longlong>(tagPtr), tagLen,
                                      reinterpret_cast<longlong>(aadPtr), aadLen));

                    resizeMsvcStringAfterCrypto(&plainBuf, writtenLen, 0x0EULL);
                    FUN_14030e920(param_4, reinterpret_cast<const longlong *>(&plainBuf));

                    resetMsvcStringSso(&plainBuf);
                    resetMsvcStringSso(&bodySubstr);
                    freeMsvcStringHeapOnly(&tagSubstr);
                    ok = (param_4[2] != 0);
                } else {
                    /* QMessageLogger — AndroidDecryptOperations.cpp:181 (0xb5), QtMsgType 2 */
                    qWarning() << "Invalid GCM tag length";
                    ok = false;
                }

                freeMsvcStringHeapOnly(&aadStr);
                return ok;
            }
        }
    }

    /* QMessageLogger — AndroidDecryptOperations.cpp:205 (0xcd), QtMsgType 2 */
    qWarning() << "Unsupported block mode";
    return false;
}

/* [VA: 0x140448f30 | MOBILeditForensic.exe.c:708266 | FUN_140448f30]
 * Reconstructed: qunlocking::decryptRsaKeymasterOperation
 * Original unit: AndroidDecryptOperations.cpp (QMessageLogger lines 0xea=234, 0xf9=249)
 * Ghi chú:       Yêu cầu `KM_TAG_PADDING` (`0x20000006`) có mặt trong `param_2`:
 *                - Dựng `RSA*` từ 3 `MsvcStdString` trong `param_1` (`n` @ +0x00, `e` @ +0x20,
 *                  `d` @ +0x40) qua `BN_bin2bn` + `RSA_set0_key(rsa, n, e, d)`.
 *                - Map `KM_TAG_PADDING` sang OpenSSL RSA padding constant:
 *                    1 (`KM_PAD_NONE`)            -> 3 (`RSA_NO_PADDING`)
 *                    2 (`KM_PAD_RSA_OAEP`)        -> 4 (`RSA_PKCS1_OAEP_PADDING`)
 *                    3 (`KM_PAD_RSA_PSS`)         -> 6 (`RSA_PKCS1_PSS_PADDING`)
 *                    4/5 (`PKCS1_1_5_ENCRYPT/SIGN`) -> 1 (`RSA_PKCS1_PADDING`)
 *                    khác                         -> 0
 *                - Gọi `FUN_1405e0ee0(rsa, cipherStr, plainOut, osslPad)`; trả `true` khi
 *                  giải mã thành công và `plainOut->size != 0`.
 */
ulonglong FUN_140448f30(undefined8 *param_1, longlong *param_2,
                        undefined8 *param_3, longlong *param_4)
{
    if (!keyParamsContainsTag(param_2, 0x20000006U)) {
        /* QMessageLogger — AndroidDecryptOperations.cpp:234 (0xea), QtMsgType 2 */
        qWarning() << "Invalid params for RSA decrypt";
        return 0ULL;
    }

    const MsvcStdString *rsaNStr = reinterpret_cast<const MsvcStdString *>(param_1 + 0);
    const MsvcStdString *rsaEStr = reinterpret_cast<const MsvcStdString *>(param_1 + 4);
    const MsvcStdString *rsaDStr = reinterpret_cast<const MsvcStdString *>(param_1 + 8);

    const longlong rsa = RSA_new();
    const undefined8 bnD = static_cast<undefined8>(
        BN_bin2bn(msvcStringConstPtr(rsaDStr), static_cast<int>(rsaDStr->size), 0));
    const undefined8 bnE = static_cast<undefined8>(
        BN_bin2bn(msvcStringConstPtr(rsaEStr), static_cast<int>(rsaEStr->size), 0));
    const undefined8 bnN = static_cast<undefined8>(
        BN_bin2bn(msvcStringConstPtr(rsaNStr), static_cast<int>(rsaNStr->size), 0));
    RSA_set0_key(rsa, bnN, bnE, bnD);

    bool ok = false;
    if (rsa != 0) {
        const int kmPadding = FUN_140431c40(param_2, 0x20000006U);
        uint32_t osslPadding = 0;
        if (kmPadding == 1) {
            osslPadding = 3; /* RSA_NO_PADDING */
        } else if (kmPadding == 2) {
            osslPadding = 4; /* RSA_PKCS1_OAEP_PADDING */
        } else if (kmPadding == 3) {
            osslPadding = 6; /* RSA_PKCS1_PSS_PADDING */
        } else if (kmPadding == 4 || kmPadding == 5) {
            osslPadding = 1; /* RSA_PKCS1_PADDING */
        } else {
            osslPadding = 0;
        }

        const bool decOk = FUN_1405e0ee0(rsa, param_3, param_4, osslPadding);
        if (!decOk || param_4[2] == 0) {
            /* QMessageLogger — AndroidDecryptOperations.cpp:249 (0xf9), QtMsgType 2 */
            qWarning() << "RSA decrypt failed";
            ok = false;
        } else {
            ok = true;
        }
    }

    if (rsa != 0) {
        RSA_free(rsa);
    }
    return ok ? 1ULL : 0ULL;
}

/* [VA: 0x140449150 | MOBILeditForensic.exe.c:708365 | FUN_140449150]
 * Reconstructed: qunlocking::CAndroidDecryptOperations::queryEngineProperty (vft slot INFERRED)
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Đọc handle tại `this + 0x08` (`m_engineRef.object`), gọi `FUN_140418a50`,
 *                ghi kết quả 64-bit vào `*param_3` và trả `true` (low byte = 1).
 */
undefined8 FUN_140449150(longlong param_1, undefined8 param_2, undefined8 *param_3)
{
    (void)param_2;
    longlong *engineObj = *reinterpret_cast<longlong **>(param_1 + 8);
    const undefined8 val = FUN_140418a50(engineObj);
    *param_3 = val;
    return (val & ~0xFFULL) | 1ULL;
}

/* [VA: 0x140449180 | MOBILeditForensic.exe.c:708377 | FUN_140449180]
 * Reconstructed: qunlocking::CAndroidDecryptOperations::runKeymasterOperation (vft slot INFERRED)
 * Original unit: AndroidDecryptOperations.cpp (QMessageLogger line 0x55 = 85)
 * Ghi chú:       Entry point chính cho keymaster operation trên `CAndroidDecryptOperations`:
 *                - `param_2 == 1` (`KM_PURPOSE_DECRYPT`): hợp nhất 2 tập tham số `param_4` +
 *                  `param_5` thành `CKeyParameters` RB-tree (`local_68`), gọi `FUN_140449390`
 *                  (`decryptKeymasterBlob`), sau đó dọn RB-tree và 2 param slices.
 *                - `param_2 == 2` (`KM_PURPOSE_SIGN`): tương tự hợp nhất tham số rồi gọi
 *                  `FUN_140449d10` (`signKeymasterBlob`).
 *                - Khác: `qWarning() << "Unsupported purpose."` và trả `false`.
 */
ulonglong FUN_140449180(longlong param_1, int param_2, undefined8 *param_3,
                        longlong *param_4, longlong *param_5, undefined8 param_6,
                        longlong *param_7, longlong *param_8)
{
    if (param_2 != 1 && param_2 != 2) {
        /* QMessageLogger — AndroidDecryptOperations.cpp:85 (0x55), QtMsgType 2 */
        qWarning() << "Unsupported purpose.";
        return 0ULL;
    }

    longlong paramSlices[4]; /* 2 × 0x10 B slices (local_30, local_20) */
    FUN_140435ac0(&paramSlices[0], param_4, param_3, param_4);
    FUN_140435ac0(&paramSlices[2], param_5, param_3, param_4);

    longlong *slicesRange[2];
    slicesRange[0] = &paramSlices[0];
    slicesRange[1] = &paramSlices[4];

    uint8_t tagScratch[8] = {0};
    longlong mergedVec[3] = {0, 0, 0};
    FUN_140435910(mergedVec, reinterpret_cast<longlong *>(slicesRange), tagScratch, param_4);

    undefined8 *keyParamsTree[2] = {nullptr, nullptr};
    FUN_14047e130(reinterpret_cast<longlong *>(keyParamsTree), mergedVec);

    ulonglong result = 0;
    if (param_2 == 1) {
        result = FUN_140449390(param_1, param_3,
                               reinterpret_cast<longlong *>(keyParamsTree),
                               param_6,
                               reinterpret_cast<undefined8 *>(param_7),
                               param_8);
    } else {
        result = FUN_140449d10(param_1, param_3,
                               reinterpret_cast<longlong *>(keyParamsTree),
                               param_6, param_7, param_8);
    }

    FUN_1403e9060(keyParamsTree, keyParamsTree,
                  reinterpret_cast<longlong *>(keyParamsTree[0][1]));
    thunk_FUN_140e3676c(keyParamsTree[0]);
    FUN_14043e540(mergedVec);
    _eh_vector_destructor_iterator_(paramSlices, 0x10, 2, FUN_1403ea8e0);
    return result & 0xFFULL;
}

/* [VA: 0x140449390 | MOBILeditForensic.exe.c:708441 | FUN_140449390]
 * Reconstructed: qunlocking::CAndroidDecryptOperations::decryptKeymasterBlob
 * Original unit: AndroidDecryptOperations.cpp (QMessageLogger lines 0x88=136, 0x9d=157)
 * Ghi chú:       1) Kiểm tra `keyBlob->size != 0` và `paramsTree->size != 0`.
 *                2) Nếu `paramsTree` có chứa các entry `KM_TAG_PURPOSE` (`0x20000001`),
 *                   duyệt equal_range `[lower_bound(0x20000001), upper_bound(0x20000001))`
 *                   để xác nhận ít nhất một entry cho phép `KM_PURPOSE_DECRYPT` (`1`)
 *                   (kiểm tra kiểu tag mask `0xF0000000` và giá trị payload tại `node+6`).
 *                3) Gọi `FUN_1404496f0` (`extractKeyMaterialFromBlob`) lấy `SKeyMaterialVariant`
 *                   (AES raw key hoặc RSA `{n, e, d}`).
 *                4) Dispatch theo `KM_TAG_ALGORITHM` (`0x10000002`):
 *                   `1` -> `FUN_140448f30` (RSA decrypt), `0x20` -> `FUN_1404485f0` (AES decrypt).
 */
ulonglong FUN_140449390(longlong param_1, undefined8 *param_2, longlong *param_3,
                        undefined8 param_4, undefined8 *param_5, longlong *param_6)
{
    (void)param_4;
    if (param_2[2] == 0 || param_3[1] == 0) {
        /* QMessageLogger — AndroidDecryptOperations.cpp:136 (0x88), QtMsgType 2 */
        qWarning() << "Invalid params for keymaster decrypt";
        return 0ULL;
    }

    /* Nếu cây tham số chứa KM_TAG_PURPOSE (0x20000001), xác thực có purpose == 1 (DECRYPT) */
    if (keyParamsContainsTag(param_3, 0x20000001U)) {
        undefined8 *head = reinterpret_cast<undefined8 *>(*param_3);
        undefined8 *root = reinterpret_cast<undefined8 *>(head[1]);

        /* Tìm equal_range cho key 0x20000001 trên RB-tree */
        undefined8 *lowerNode = head;
        undefined8 *upperHint = head;
        undefined8 *cur = root;
        while (*reinterpret_cast<char *>(reinterpret_cast<char *>(cur) + 0x19) == '\0') {
            const uint32_t curKey = *reinterpret_cast<uint32_t *>(cur + 4);
            if (curKey < 0x20000001U) {
                cur = reinterpret_cast<undefined8 *>(cur[2]);
            } else {
                if (*reinterpret_cast<char *>(reinterpret_cast<char *>(upperHint) + 0x19) != '\0' &&
                    curKey > 0x20000001U) {
                    upperHint = cur;
                }
                lowerNode = cur;
                cur = reinterpret_cast<undefined8 *>(cur[0]);
            }
        }

        undefined8 *subCur = (*reinterpret_cast<char *>(reinterpret_cast<char *>(upperHint) + 0x19) == '\0')
                                 ? reinterpret_cast<undefined8 *>(*upperHint)
                                 : root;
        undefined8 *upperNode = upperHint;
        while (*reinterpret_cast<char *>(reinterpret_cast<char *>(subCur) + 0x19) == '\0') {
            if (*reinterpret_cast<uint32_t *>(subCur + 4) < 0x20000002U) {
                subCur = reinterpret_cast<undefined8 *>(subCur[2]);
            } else {
                upperNode = subCur;
                subCur = reinterpret_cast<undefined8 *>(subCur[0]);
            }
        }

        bool purposeAllowed = false;
        while (lowerNode != upperNode) {
            const uint32_t tagType = *reinterpret_cast<uint32_t *>(lowerNode + 5) & 0xF0000000U;
            if (tagType <= 0x50000000U) {
                if (tagType == 0x50000000U) {
                    if (lowerNode[6] == 0) {
                        purposeAllowed = true;
                        break;
                    }
                } else if (((tagType + 0xF0000000U) & 0xCFFFFFFFU) == 0U) {
                    /* KM_ENUM (0x10000000) / KM_ENUM_REP (0x20000000) / KM_UINT (0x30000000) */
                    if (*reinterpret_cast<int *>(lowerNode + 6) == 1) {
                        purposeAllowed = true;
                        break;
                    }
                }
            } else {
                if (tagType == 0x70000000U) {
                    /* KM_BOOL == true */
                    purposeAllowed = true;
                    break;
                }
                if (tagType == 0x60000000U || tagType == 0xA0000000U) {
                    if (lowerNode[6] == 0) {
                        purposeAllowed = true;
                        break;
                    }
                }
            }
            FUN_140437e10(reinterpret_cast<longlong *>(&lowerNode));
        }

        if (!purposeAllowed) {
            /* QMessageLogger — AndroidDecryptOperations.cpp:136 (0x88), QtMsgType 2 */
            qWarning() << "Invalid params for keymaster decrypt";
            return 0ULL;
        }
    }

    /* SKeyMaterialVariant (0x68 B = 13 qwords: 12 qwords storage + byte index tại [12]) */
    undefined8 keyVariant[13];
    memset(keyVariant, 0, sizeof(keyVariant));
    keyVariant[3] = 0x0FULL; /* SSO empty string cho alternative 0 */
    *reinterpret_cast<signed char *>(&keyVariant[12]) = 0;

    ulonglong result = 0ULL;
    const ulonglong extracted = FUN_1404496f0(param_1, param_2, param_3, keyVariant, param_5);
    if (static_cast<char>(extracted) != '\0') {
        if (keyParamsContainsTag(param_3, 0x10000002U)) {
            const int algorithm = FUN_140431960(param_3, 0x10000002U);
            const signed char activeIdx = *reinterpret_cast<const signed char *>(&keyVariant[12]);
            if (algorithm == 1) {
                if (activeIdx != 1) {
                    // WARNING: Subroutine does not return
                    FUN_1401ea010();
                }
                result = FUN_140448f30(keyVariant, param_3, param_5, param_6) & 0xFFULL;
                FUN_1404483d0(reinterpret_cast<longlong *>(keyVariant));
                return result;
            }
            if (algorithm == 0x20) {
                if (activeIdx != 0) {
                    // WARNING: Subroutine does not return
                    FUN_1401ea010();
                }
                const bool aesOk = FUN_1404485f0(keyVariant, param_3, param_5, param_6);
                result = aesOk ? 1ULL : 0ULL;
                FUN_1404483d0(reinterpret_cast<longlong *>(keyVariant));
                return result;
            }
        }
        /* QMessageLogger — AndroidDecryptOperations.cpp:157 (0x9d), QtMsgType 2 */
        qWarning() << "Algorithm not implemented";
    }

    FUN_1404483d0(reinterpret_cast<longlong *>(keyVariant));
    return 0ULL;
}

/* [VA: 0x1404496f0 | MOBILeditForensic.exe.c:708634 | FUN_1404496f0]
 * Reconstructed: qunlocking::CAndroidDecryptOperations::extractKeyMaterialFromBlob
 * Original unit: AndroidDecryptOperations.cpp (QMessageLogger lines 0x5f=95, 0x68=104, 0x73=115, 0x7e=126)
 * Ghi chú:       Trích xuất raw key material từ keymaster key blob qua TEE backend tại
 *                `*(this + 0x18)` (`CAndroidDecryptTee*`):
 *                - `KM_ALGORITHM_RSA` (`1`): dựng `STeeRsaExtractRequest` gồm `{blobPtr, blobLen,
 *                  paramsTree, rsaN, rsaE, rsaD}`, gọi `tee->vft[4]` (+0x20). Nếu thành công,
 *                  ghi 3 string `{n, e, d}` vào `param_4` (`SKeyMaterialVariant`, index = 1).
 *                - `KM_ALGORITHM_AES` (`0x20`): dựng `STeeAesExtractRequest` kèm inline SBO
 *                  `std::function` trỏ tới `FUN_1404485f0` (`decryptAesKeymasterOperation`),
 *                  `{inDataPtr, inDataLen}`, `paramsTree`, và `outAesKey`; gọi `tee->vft[5]` (+0x28).
 *                  Nếu thành công, gán/move `outAesKey` vào `param_4` (variant index = 0).
 *                - Thuật toán khác (ví dụ `3` = EC): `"Algorithm not supported"`.
 */
ulonglong FUN_1404496f0(longlong param_1, undefined8 *param_2, longlong *param_3,
                        undefined8 *param_4, undefined8 *param_5)
{
    const MsvcStdString *blobStr = reinterpret_cast<const MsvcStdString *>(param_2);
    if (blobStr->size == 0 || param_3[1] == 0 || !keyParamsContainsTag(param_3, 0x10000002U)) {
        /* QMessageLogger — AndroidDecryptOperations.cpp:95 (0x5f), QtMsgType 2 */
        qWarning() << "Invalid params for keymaster extract key";
        return 0ULL;
    }

    const int algorithm = FUN_140431960(param_3, 0x10000002U);
    longlong *teeObj = *reinterpret_cast<longlong **>(param_1 + 0x18);
    if (teeObj == nullptr) {
        return 0ULL;
    }

    if (algorithm == 1) {
        /* ---- RSA key extraction via CAndroidDecryptTee vft +0x20 ---- */
        struct RsaExtractReqLayout {
            const char   *blobData;   /* +0x00 */
            uint64_t      blobSize;   /* +0x08 */
            longlong     *paramsTree; /* +0x10 */
            MsvcStdString rsaParts[3];/* +0x18: n, +0x38: e, +0x58: d */
        } req;

        memset(&req, 0, sizeof(req));
        req.blobData = msvcStringConstPtr(blobStr);
        req.blobSize = blobStr->size;
        req.paramsTree = param_3;
        req.rsaParts[0].capacity = 0x0FULL;
        req.rsaParts[1].capacity = 0x0FULL;
        req.rsaParts[2].capacity = 0x0FULL;

        char (*getRsaFn)(longlong *, void *) =
            *reinterpret_cast<char (**)(longlong *, void *)>(*teeObj + 0x20);
        const char ok = getRsaFn(teeObj, &req);

        ulonglong retVal = 0ULL;
        if (ok == '\0') {
            /* QMessageLogger — AndroidDecryptOperations.cpp:104 (0x68), QtMsgType 2 */
            qWarning() << "Failed getting RSA key material from keymaster key blob";
            retVal = 0ULL;
        } else {
            signed char *variantTag = reinterpret_cast<signed char *>(param_4 + 0xC);
            if (*variantTag == 1) {
                MsvcStdString *dstParts = reinterpret_cast<MsvcStdString *>(param_4);
                for (int i = 0; i < 3; ++i) {
                    if (&dstParts[i] != &req.rsaParts[i]) {
                        FUN_140295800(reinterpret_cast<longlong *>(&dstParts[i]),
                                      msvcStringConstPtr(&req.rsaParts[i]),
                                      static_cast<size_t>(req.rsaParts[i].size));
                    }
                }
            } else {
                MsvcStdString movedParts[3];
                FUN_140293c50(&movedParts[0], &req.rsaParts[0]);
                FUN_140293c50(&movedParts[1], &req.rsaParts[1]);
                FUN_140293c50(&movedParts[2], &req.rsaParts[2]);
                FUN_1404483d0(reinterpret_cast<longlong *>(param_4));
                memcpy(param_4, movedParts, sizeof(movedParts));
                *variantTag = 1;
            }
            retVal = 1ULL;
        }

        FUN_1403eaf50(reinterpret_cast<longlong *>(&req.rsaParts[0]));
        return retVal;
    }

    if (algorithm == 3 || algorithm != 0x20) {
        /* QMessageLogger — AndroidDecryptOperations.cpp:126 (0x7e), QtMsgType 2 */
        qWarning() << "Algorithm not supported";
        return 0ULL;
    }

    /* ---- AES key extraction via CAndroidDecryptTee vft +0x28 ---- */
    const MsvcStdString *inStr = reinterpret_cast<const MsvcStdString *>(param_5);
    struct AesExtractReqLayout {
        const char   *blobData;        /* +0x00 */
        uint64_t      blobSize;        /* +0x08 */
        undefined8    funcStorage[7];  /* +0x10..+0x47: inline _Func_impl_no_alloc storage */
        undefined8   *funcImplPtr;     /* +0x48: _Mystorage._Ptrs[7] */
        const char   *inDataPtr;       /* +0x50 */
        uint64_t      inDataSize;      /* +0x58 */
        longlong     *paramsTree;      /* +0x60 */
        MsvcStdString outAesKey;       /* +0x68..+0x87 */
    } aesReq;

    memset(&aesReq, 0, sizeof(aesReq));
    aesReq.blobData = msvcStringConstPtr(blobStr);
    aesReq.blobSize = blobStr->size;
    aesReq.funcStorage[0] = reinterpret_cast<undefined8>(std__Func_impl_no_alloc_vftable);
    aesReq.funcStorage[1] = reinterpret_cast<undefined8>(&FUN_1404485f0);
    aesReq.funcImplPtr = &aesReq.funcStorage[0];
    aesReq.inDataPtr = msvcStringConstPtr(inStr);
    aesReq.inDataSize = inStr->size;
    aesReq.paramsTree = param_3;
    aesReq.outAesKey.capacity = 0x0FULL;

    char (*getAesFn)(longlong *, void *) =
        *reinterpret_cast<char (**)(longlong *, void *)>(*teeObj + 0x28);
    const char ok = getAesFn(teeObj, &aesReq);

    ulonglong retVal = 0ULL;
    if (ok == '\0') {
        /* QMessageLogger — AndroidDecryptOperations.cpp:115 (0x73), QtMsgType 2 */
        qWarning() << "Failed getting AES key material from keymaster key blob";
        retVal = 0ULL;
    } else {
        signed char *variantTag = reinterpret_cast<signed char *>(param_4 + 0xC);
        MsvcStdString *dstStr = reinterpret_cast<MsvcStdString *>(param_4);
        if (*variantTag == 0) {
            if (dstStr != &aesReq.outAesKey) {
                FUN_140295800(reinterpret_cast<longlong *>(dstStr),
                              msvcStringConstPtr(&aesReq.outAesKey),
                              static_cast<size_t>(aesReq.outAesKey.size));
            }
        } else {
            MsvcStdString movedAes;
            FUN_140293c50(&movedAes, &aesReq.outAesKey);
            if (*variantTag != -1) {
                if (*variantTag == 0) {
                    FUN_1404481d0(reinterpret_cast<longlong *>(param_4));
                } else {
                    FUN_1403eaf50(reinterpret_cast<longlong *>(param_4));
                }
            }
            memcpy(param_4, &movedAes, sizeof(MsvcStdString));
            *variantTag = 0;
        }
        retVal = 1ULL;
    }

    resetMsvcStringSso(&aesReq.outAesKey);
    if (aesReq.funcImplPtr != nullptr) {
        const bool isHeap = (aesReq.funcImplPtr != &aesReq.funcStorage[0]);
        void (**vft)(undefined8 *, bool) =
            *reinterpret_cast<void (***)(undefined8 *, bool)>(aesReq.funcImplPtr);
        vft[4](aesReq.funcImplPtr, isHeap);
    }
    return retVal;
}

/* [VA: 0x140449d10 | MOBILeditForensic.exe.c:708972 | FUN_140449d10]
 * Reconstructed: qunlocking::CAndroidDecryptOperations::signKeymasterBlob
 * Original unit: AndroidDecryptOperations.cpp (QMessageLogger lines 0x105=261, 0x11f=287, 0x125=293)
 * Ghi chú:       Thực hiện `KM_PURPOSE_SIGN` (`2`):
 *                1) Kiểm tra `inData->size != 0` và `keyBlob->size != 0`.
 *                2) Gọi `FUN_1404496f0` lấy key material; bắt buộc variant index == `1`
 *                   (RSA `{n, e, d}`, nếu khác -> throw `bad_variant_access`).
 *                3) Move 3 phần `{n, e, d}` ra local, chuyển sang `BIGNUM*` qua `BN_bin2bn`.
 *                4) Gọi `FUN_1405e1820(bnN, bnE, bnD, msgPtr, msgLen, &sigBuf, &sigLen)`
 *                   (raw RSA sign / mod_exp).
 *                5) Nếu thành công, ghi `[sigBuf, sigBuf + sigLen)` vào `param_6` qua
 *                   `FUN_140447db0`, giải phóng `BIGNUM` và `sigBuf` (`FUN_140448140` -> `CRYPTO_free`).
 */
ulonglong FUN_140449d10(longlong param_1, undefined8 *param_2, longlong *param_3,
                        undefined8 param_4, longlong *param_5, longlong *param_6)
{
    (void)param_4;
    const MsvcStdString *inStr = reinterpret_cast<const MsvcStdString *>(param_5);
    if (inStr->size == 0 || param_2[2] == 0) {
        /* QMessageLogger — AndroidDecryptOperations.cpp:261 (0x105), QtMsgType 2 */
        qWarning() << "Invalid params for keymaster sign";
        return 0ULL;
    }

    undefined8 keyVariant[13];
    memset(keyVariant, 0, sizeof(keyVariant));
    keyVariant[3] = 0x0FULL;
    *reinterpret_cast<signed char *>(&keyVariant[12]) = 0;

    bool ok = false;
    const ulonglong extracted = FUN_1404496f0(
        param_1, param_2, param_3, keyVariant, reinterpret_cast<undefined8 *>(param_5));
    if (static_cast<char>(extracted) != '\0') {
        if (*reinterpret_cast<const signed char *>(&keyVariant[12]) != 1) {
            // WARNING: Subroutine does not return
            FUN_1401ea010();
        }

        MsvcStdString rsaParts[3];
        FUN_140293c50(&rsaParts[0], &keyVariant[0]);
        FUN_140293c50(&rsaParts[1], &keyVariant[4]);
        FUN_140293c50(&rsaParts[2], &keyVariant[8]);

        longlong *sigBuf = nullptr;
        longlong sigLen = 0;
        struct {
            longlong **bufSlot;
            char       armed;
        } sslGuard = {&sigBuf, 1};

        const longlong bnN = BN_bin2bn(
            msvcStringConstPtr(&rsaParts[0]), static_cast<int>(rsaParts[0].size), 0);
        const longlong bnE = BN_bin2bn(
            msvcStringConstPtr(&rsaParts[1]), static_cast<int>(rsaParts[1].size), 0);
        const longlong bnD = BN_bin2bn(
            msvcStringConstPtr(&rsaParts[2]), static_cast<int>(rsaParts[2].size), 0);

        if (bnN == 0 || bnE == 0 || bnD == 0) {
            /* QMessageLogger — AndroidDecryptOperations.cpp:287 (0x11f), QtMsgType 2 */
            qWarning() << "Failed converting rsa private key parts";
        } else {
            const ulonglong signRes = FUN_1405e1820(
                bnN, bnE, bnD,
                reinterpret_cast<longlong>(msvcStringConstPtr(inStr)),
                static_cast<int>(inStr->size),
                &sigBuf, &sigLen);
            if (static_cast<char>(signRes) == '\0' || sigBuf == nullptr || sigLen == 0) {
                /* QMessageLogger — AndroidDecryptOperations.cpp:293 (0x125), QtMsgType 2 */
                qWarning() << "Fail RSA sign failed";
            } else {
                MsvcStdString *outStr = reinterpret_cast<MsvcStdString *>(param_6);
                longlong iterDummy = 0;
                FUN_140447db0(param_6, &iterDummy,
                              reinterpret_cast<longlong>(msvcStringDataPtr(outStr)),
                              sigBuf,
                              reinterpret_cast<const char *>(sigBuf) + sigLen);
                ok = true;
            }
        }

        if (bnD != 0) {
            BN_free(bnD);
        }
        if (bnE != 0) {
            BN_free(bnE);
        }
        if (bnN != 0) {
            BN_free(bnN);
        }
        FUN_140448140(reinterpret_cast<undefined8 *>(&sslGuard));
        FUN_1403eaf50(reinterpret_cast<longlong *>(&rsaParts[0]));
    }

    FUN_1404483d0(reinterpret_cast<longlong *>(keyVariant));
    return ok ? 1ULL : 0ULL;
}

/* [VA: 0x14044a090 | MOBILeditForensic.exe.c:709132 | FUN_14044a090]
 * Reconstructed: qunlocking::CAndroidDecryptOperations::listEngineEntries (vft slot INFERRED)
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Gọi `FUN_14041a3c0(*(this + 0x08), &tempVec)` để lấy `std::vector` 3-qword,
 *                move-assign sang `param_3` (dọn `param_3` cũ qua `FUN_1403e4e40`), hủy `tempVec`
 *                và trả `true` (low byte = 1).
 */
undefined8 FUN_14044a090(longlong param_1, undefined8 param_2, longlong *param_3)
{
    (void)param_2;
    longlong tempVec[4] = {0, 0, 0, 0};
    longlong *resVec = FUN_14041a3c0(*reinterpret_cast<longlong **>(param_1 + 8), tempVec);
    if (param_3 != resVec) {
        FUN_1403e4e40(param_3);
        param_3[0] = resVec[0];
        param_3[1] = resVec[1];
        param_3[2] = resVec[2];
        resVec[0] = 0;
        resVec[1] = 0;
        resVec[2] = 0;
    }
    const undefined8 cleanRes = FUN_1403e4e40(tempVec);
    return (cleanRes & ~0xFFULL) | 1ULL;
}

/* [VA: 0x14044a100 | MOBILeditForensic.exe.c:709155 | FUN_14044a100]
 * Reconstructed: qunlocking::CAndroidDecryptOperations::logMessage (vft slot INFERRED)
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Bridge logger nhận severity nội bộ `param_2` và by-value `std::string` (`param_3`):
 *                Map `param_2` sang `QtMsgType`:
 *                  0 -> 5 (QtDebugMsg / verbose), 1 -> 4 (QtInfoMsg),
 *                  2 -> 3 (QtCriticalMsg),        khác -> 2 (QtWarningMsg);
 *                file = nullptr, line = 0; xuất `QString::fromStdString(*param_3)` rồi hủy `param_3`.
 */
void FUN_14044a100(undefined8 param_1, int param_2, longlong *param_3)
{
    (void)param_1;
    MsvcStdString *msgStr = reinterpret_cast<MsvcStdString *>(param_3);
    const QString qmsg = QString_fromStdString(msgStr);
    if (param_2 == 0) {
        /* QMessageLogger — dynamic severity 0 -> QtMsgType 5 (file=null, line=0) */
        qDebug() << qmsg;
    } else if (param_2 == 1) {
        /* QMessageLogger — dynamic severity 1 -> QtMsgType 4 (file=null, line=0) */
        qInfo() << qmsg;
    } else if (param_2 == 2) {
        /* QMessageLogger — dynamic severity 2 -> QtMsgType 3 (file=null, line=0) */
        qCritical() << qmsg;
    } else {
        /* QMessageLogger — dynamic severity default -> QtMsgType 2 (file=null, line=0) */
        qWarning() << qmsg;
    }
    resetMsvcStringSso(msgStr);
}

/* [VA: 0x14044a240 | MOBILeditForensic.exe.c:709208 | FUN_14044a240]
 * Reconstructed: qunlocking::CAndroidDecryptOperations::readEngineData (vft slot INFERRED)
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Gọi `FUN_14041bb10(*(this + 0x08), &tempStr, param_2, param_4)`, copy-assign
 *                sang `param_3` (`FUN_14030e920`), giải phóng heap của `tempStr` và trả `true`.
 */
undefined8 FUN_14044a240(longlong param_1, undefined8 param_2,
                         longlong *param_3, undefined8 param_4)
{
    MsvcStdString tempStr;
    memset(&tempStr, 0, sizeof(tempStr));
    const longlong *srcStr = static_cast<const longlong *>(
        FUN_14041bb10(*reinterpret_cast<longlong **>(param_1 + 8), &tempStr, param_2, param_4));
    const longlong *assigned = FUN_14030e920(param_3, srcStr);
    freeMsvcStringHeapOnly(&tempStr);
    return (reinterpret_cast<undefined8>(assigned) & ~0xFFULL) | 1ULL;
}

/* [VA: 0x14044a320 | MOBILeditForensic.exe.c:709233 | FUN_14044a320]
 * Reconstructed: qunlocking::constructStringFromPointerRange (`std::string(first, last)`)
 * Original unit: AndroidDecryptOperations.cpp
 */
undefined8 *FUN_14044a320(undefined8 *param_1, void *param_2, void *param_3)
{
    param_1[0] = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    if (param_2 == param_3) {
        param_1[3] = 0x0FULL;
        *reinterpret_cast<char *>(param_1) = '\0';
        return param_1;
    }
    const size_t len = static_cast<size_t>(
        static_cast<const char *>(param_3) - static_cast<const char *>(param_2));
    FUN_1400ff800(param_1, param_2, len);
    return param_1;
}

/* [VA: 0x14044a3f0 | MOBILeditForensic.exe.c:709251 | FUN_14044a3f0]
 * Reconstructed: qunlocking::TreeAndStringPair::moveConstructA
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Khởi tạo struct 0x30 B (`{MsvcStdMapHeader tree (0x10 B), MsvcStdString str (0x20 B)}`)
 *                bằng cách cấp phát sentinel node 0x58 B mới cho `param_2`, swap tree với `param_2`,
 *                và move-construct `MsvcStdString` từ `param_3` (reset `param_3` về SSO rỗng).
 */
longlong *FUN_14044a3f0(longlong *param_1, longlong *param_2, longlong *param_3)
{
    param_1[0] = 0;
    param_1[1] = 0;
    const longlong emptyHead = allocateRbtreeHead0x58();
    param_1[0] = param_2[0];
    param_2[0] = emptyHead;
    const longlong oldSize = param_1[1];
    param_1[1] = param_2[1];
    param_2[1] = oldSize;

    param_1[2] = param_3[0];
    param_1[3] = param_3[1];
    param_1[4] = param_3[2];
    param_1[5] = param_3[3];
    param_3[2] = 0;
    param_3[3] = 0x0FLL;
    *reinterpret_cast<char *>(param_3) = '\0';
    return param_1;
}

/* [VA: 0x14044a4a0 | MOBILeditForensic.exe.c:709287 | FUN_14044a4a0]
 * Reconstructed: qunlocking::TreeAndStringPair::copyTreeMoveStringConstructA
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Deep-copy RB-tree từ `param_2` sang sentinel 0x58 B mới (`FUN_140420760` +
 *                cập nhật leftmost/rightmost), sau đó move/copy `MsvcStdString` tại `+0x10`
 *                từ `param_3` qua `FUN_140293c50`.
 */
longlong *FUN_14044a4a0(longlong *param_1, longlong *param_2,
                        undefined8 *param_3, undefined8 param_4)
{
    param_1[0] = 0;
    param_1[1] = 0;
    const longlong head = allocateRbtreeHead0x58();
    param_1[0] = head;

    undefined8 *srcRoot = *reinterpret_cast<undefined8 **>(*param_2 + 8);
    undefined8 *clonedRoot = FUN_140420760(param_1, srcRoot, head, param_4);
    *reinterpret_cast<undefined8 **>(param_1[0] + 8) = clonedRoot;
    param_1[1] = param_2[1];

    fixupClonedRbtreeExtremes(reinterpret_cast<longlong *>(param_1[0]));
    FUN_140293c50(param_1 + 2, param_3);
    return param_1;
}

/* [VA: 0x14044a590 | MOBILeditForensic.exe.c:709340 | FUN_14044a590]
 * Reconstructed: qunlocking::TreeAndStringPair::defaultConstruct
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Khởi tạo `{MsvcStdMapHeader (head=0x58 B, size=0), MsvcStdString rỗng SSO}`.
 */
longlong *FUN_14044a590(longlong *param_1)
{
    param_1[0] = allocateRbtreeHead0x58();
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0x0FLL;
    *reinterpret_cast<char *>(param_1 + 2) = '\0';
    return param_1;
}

/* [VA: 0x14044a600 | MOBILeditForensic.exe.c:709363 | FUN_14044a600]
 * Reconstructed: qunlocking::prependCStringToRvalueString (`operator+(const char*, std::string&&)`)
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Tính `strlen(param_2)`, chèn vào vị trí 0 của `param_3` (`FUN_140443a30`),
 *                rồi move kết quả sang `param_1` (reset kết quả nguồn về SSO rỗng).
 */
undefined8 *FUN_14044a600(undefined8 *param_1, void *param_2, undefined8 *param_3)
{
    const char *cstr = static_cast<const char *>(param_2);
    uint64_t len = 0;
    while (cstr[len] != '\0') {
        ++len;
    }

    undefined8 *inserted = FUN_140443a30(param_3, 0, param_2, len);
    param_1[0] = inserted[0];
    param_1[1] = inserted[1];
    param_1[2] = inserted[2];
    param_1[3] = inserted[3];
    inserted[2] = 0;
    inserted[3] = 0x0FULL;
    *reinterpret_cast<char *>(inserted) = '\0';
    return param_1;
}

/* [VA: 0x14044a6f0 | MOBILeditForensic.exe.c:709393 | FUN_14044a6f0]
 * Reconstructed: qunlocking::allOfStringCharsA (`std::all_of` trên `MsvcStdString` với char predicate)
 * Original unit: AndroidDecryptOperations.cpp
 */
undefined4 FUN_14044a6f0(undefined8 param_1, longlong *param_2, undefined *param_3)
{
    (void)param_1;
    const MsvcStdString *str = reinterpret_cast<const MsvcStdString *>(param_2);
    const char *cur = msvcStringConstPtr(str);
    const char *end = cur + str->size;
    int (*pred)(int) = reinterpret_cast<int (*)(int)>(param_3);

    while (cur != end) {
        if (pred(static_cast<int>(*cur)) == 0) {
            return 0U;
        }
        ++cur;
    }
    return 1U;
}

/* [VA: 0x14044a760 | MOBILeditForensic.exe.c:709419 | FUN_14044a760]
 * Reconstructed: qunlocking::readStreamU8WithEndianFlag
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Đọc 1 byte từ cursor `{cur=param_1[0], end=param_1[1]}` vào `(*param_2)[0]`,
 *                tăng cursor +1; nếu `param_3 != 0` gọi `FUN_140e33af0(buf, buf+1)`.
 */
ulonglong FUN_14044a760(longlong *param_1, undefined1 (*param_2)[32], char param_3)
{
    uint8_t *cur = reinterpret_cast<uint8_t *>(param_1[0]);
    uint8_t *end = reinterpret_cast<uint8_t *>(param_1[1]);
    if (end < cur + 1) {
        return reinterpret_cast<ulonglong>(cur + 1) & ~0xFFULL;
    }

    undefined8 swapRes = 0;
    (*param_2)[0] = *cur;
    param_1[0] += 1;
    if (param_3 != '\0') {
        swapRes = FUN_140e33af0(param_2, (*param_2) + 1);
    }
    return (swapRes & ~0xFFULL) | 1ULL;
}

/* [VA: 0x14044a7a0 | MOBILeditForensic.exe.c:709440 | FUN_14044a7a0]
 * Reconstructed: qunlocking::readStreamU32WithEndianFlag
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Đọc 4 byte (`uint32_t`) từ cursor `{cur=param_1[0], end=param_1[1]}` vào
 *                `*param_2`, tăng cursor +4; nếu `param_3 != 0` đảo thứ tự 4 byte (`FUN_140e33af0`).
 */
ulonglong FUN_14044a7a0(longlong *param_1, undefined1 (*param_2)[32], char param_3)
{
    uint32_t *cur = reinterpret_cast<uint32_t *>(param_1[0]);
    uint32_t *end = reinterpret_cast<uint32_t *>(param_1[1]);
    if (end < cur + 1) {
        return reinterpret_cast<ulonglong>(cur + 1) & ~0xFFULL;
    }

    const uint32_t val = *cur;
    ulonglong highRes = static_cast<ulonglong>(val);
    *reinterpret_cast<uint32_t *>(*param_2) = val;
    param_1[0] += 4;
    if (param_3 != '\0') {
        highRes = FUN_140e33af0(param_2, (*param_2) + 4);
    }
    return (highRes & ~0xFFULL) | 1ULL;
}

/* [VA: 0x14044a7e0 | MOBILeditForensic.exe.c:709463 | FUN_14044a7e0]
 * Reconstructed: qunlocking::allOfStringCharsB (COMDAT twin của `FUN_14044a6f0`)
 * Original unit: AndroidDecryptOperations.cpp
 */
undefined4 FUN_14044a7e0(undefined8 param_1, longlong *param_2, undefined *param_3)
{
    (void)param_1;
    const MsvcStdString *str = reinterpret_cast<const MsvcStdString *>(param_2);
    const char *cur = msvcStringConstPtr(str);
    const char *end = cur + str->size;
    int (*pred)(int) = reinterpret_cast<int (*)(int)>(param_3);

    while (cur != end) {
        if (pred(static_cast<int>(*cur)) == 0) {
            return 0U;
        }
        ++cur;
    }
    return 1U;
}

/* [VA: 0x14044a860 | MOBILeditForensic.exe.c:709489 | FUN_14044a860]
 * Reconstructed: qunlocking::allOfCharRangeA (`std::all_of(first, last, pred)`)
 * Original unit: AndroidDecryptOperations.cpp
 */
undefined4 FUN_14044a860(char *param_1, char *param_2, undefined *param_3)
{
    int (*pred)(int) = reinterpret_cast<int (*)(int)>(param_3);
    while (param_1 != param_2) {
        if (pred(static_cast<int>(*param_1)) == 0) {
            return 0U;
        }
        ++param_1;
    }
    return 1U;
}

/* [VA: 0x14044a8c0 | MOBILeditForensic.exe.c:709507 | FUN_14044a8c0]
 * Reconstructed: qunlocking::allOfCharRangeB (COMDAT twin của `FUN_14044a860`)
 * Original unit: AndroidDecryptOperations.cpp
 */
undefined4 FUN_14044a8c0(char *param_1, char *param_2, undefined *param_3)
{
    int (*pred)(int) = reinterpret_cast<int (*)(int)>(param_3);
    while (param_1 != param_2) {
        if (pred(static_cast<int>(*param_1)) == 0) {
            return 0U;
        }
        ++param_1;
    }
    return 1U;
}

/* [VA: 0x14044a920 | MOBILeditForensic.exe.c:709525 | FUN_14044a920]
 * Reconstructed: qunlocking::allocateBlob0xC0Array (`std::allocator<Blob0xC0>::allocate`)
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Cấp phát `*param_2` phần tử kích thước `0xC0` B (6 × `MsvcStdString`);
 *                overflow guard `count < 0x155555555555556` (`2^64 / 0xC0`), căn lề 32-byte
 *                khi tổng dung lượng >= `0x1000` B (lưu raw block tại `aligned[-8]`).
 */
ulonglong FUN_14044a920(undefined8 param_1, ulonglong *param_2)
{
    (void)param_1;
    const ulonglong count = *param_2;
    if (count < 0x0155555555555556ULL) {
        const size_t totalBytes = static_cast<size_t>(count * 0xC0ULL);
        if (totalBytes == 0) {
            return 0ULL;
        }
        if (totalBytes < 0x1000U) {
            return reinterpret_cast<ulonglong>(FUN_140e361a4(totalBytes));
        }
        if (totalBytes < totalBytes + 0x27U) {
            const ulonglong raw = reinterpret_cast<ulonglong>(FUN_140e361a4(totalBytes + 0x27U));
            if (raw != 0ULL) {
                const ulonglong aligned = (raw + 0x27ULL) & ~0x1FULL;
                *reinterpret_cast<ulonglong *>(aligned - 8ULL) = raw;
                return aligned;
            }
            // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
        }
    }
    // WARNING: Subroutine does not return
    FUN_1400eab20();
    return 0ULL;
}

/* [VA: 0x14044a9c0 | MOBILeditForensic.exe.c:709558 | FUN_14044a9c0]
 * Reconstructed: qunlocking::backInsertMoveBlob0xC0A
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Move-construct 1 phần tử `0xC0` B tại `*(this + 0x08)` qua `FUN_1403e9f10`,
 *                rồi tăng cursor `*(this + 0x08) += 0xC0`.
 */
void FUN_14044a9c0(longlong param_1, undefined8 *param_2)
{
    undefined8 *dst = *reinterpret_cast<undefined8 **>(param_1 + 8);
    FUN_1403e9f10(dst, param_2);
    *reinterpret_cast<longlong *>(param_1 + 8) += 0xC0LL;
}

/* [VA: 0x14044aa00 | MOBILeditForensic.exe.c:709568 | FUN_14044aa00]
 * Reconstructed: qunlocking::backInsertMoveBlob0xC0B (COMDAT twin của `FUN_14044a9c0`)
 * Original unit: AndroidDecryptOperations.cpp
 */
void FUN_14044aa00(longlong param_1, undefined8 *param_2)
{
    undefined8 *dst = *reinterpret_cast<undefined8 **>(param_1 + 8);
    FUN_1403e9f10(dst, param_2);
    *reinterpret_cast<longlong *>(param_1 + 8) += 0xC0LL;
}

/* [VA: 0x14044aa60 | MOBILeditForensic.exe.c:709578 | FUN_14044aa60]
 * Reconstructed: qunlocking::pushBackMoveBlob0xC0 (`std::vector<Blob0xC0>::push_back(Blob0xC0&&)`)
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Fast-path khi `end != cap_end`: move-construct tại `end` (`FUN_1403e9f10`) và
 *                `end += 0xC0`; slow-path khi đầy: gọi `FUN_1403e8e20` (`_Emplace_reallocate`).
 */
void FUN_14044aa60(longlong *param_1, undefined8 *param_2)
{
    undefined8 *endPtr = reinterpret_cast<undefined8 *>(param_1[1]);
    if (endPtr != reinterpret_cast<undefined8 *>(param_1[2])) {
        FUN_1403e9f10(endPtr, param_2);
        param_1[1] += 0xC0LL;
        return;
    }
    FUN_1403e8e20(param_1, endPtr, param_2);
}

/* [VA: 0x14044aaa0 | MOBILeditForensic.exe.c:709595 | FUN_14044aaa0]
 * Reconstructed: qunlocking::checkedByteSizeBlob0xC0 (`count * 0xC0` với overflow throw)
 * Original unit: AndroidDecryptOperations.cpp
 */
longlong FUN_14044aaa0(ulonglong param_1)
{
    if (param_1 < 0x0155555555555556ULL) {
        return static_cast<longlong>(param_1 * 0xC0ULL);
    }
    // WARNING: Subroutine does not return
    FUN_1400eab20();
    return 0LL;
}

/* [VA: 0x14044ab00 | MOBILeditForensic.exe.c:709607 | FUN_14044ab00]
 * Reconstructed: qunlocking::int32ToStdString (`std::to_string(int)`)
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Chuyển số nguyên có dấu 32-bit `param_2` sang chuỗi thập phân ASCII
 *                (ghi ngược từ cuối buffer tạm `digits[24]`, thêm dấu `'-'` nếu âm),
 *                rồi dựng `MsvcStdString` tại `param_1` qua `FUN_14041c8a0(out, first, end)`.
 */
undefined8 *FUN_14044ab00(undefined8 *param_1, uint param_2)
{
    char buf[24];
    char *endPtr = buf + sizeof(buf);
    char *cur = endPtr;

    if (static_cast<int>(param_2) < 0) {
        uint32_t mag = 0U - param_2;
        do {
            --cur;
            *cur = static_cast<char>('0' + (mag % 10U));
            mag /= 10U;
        } while (mag != 0U);
        --cur;
        *cur = '-';
    } else {
        uint32_t mag = param_2;
        do {
            --cur;
            *cur = static_cast<char>('0' + (mag % 10U));
            mag /= 10U;
        } while (mag != 0U);
    }

    FUN_14041c8a0(param_1, cur, endPtr);
    return param_1;
}

/* [VA: 0x14044ad00 | MOBILeditForensic.exe.c:709647 | FUN_14044ad00]
 * Reconstructed: qunlocking::PackedArgTuple2::setSlotStringView
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Tuple đóng gói tối đa 2 tham số (header 0x10 B gồm 2 descriptor qword tại
 *                `param_1 + slot*8`, payload nối tiếp từ `+0x10`):
 *                - Lấy offset 60-bit thấp `off = desc[slot] & 0x0FFFFFFFFFFFFFFFULL`.
 *                - Ghi `{dataPtr, size}` (16 byte) của `MsvcStdString` `param_3` vào `param_1 + 0x10 + off`.
 *                - Gắn nibble kiểu `0xC` (`0xC000000000000000ULL` = string_view / blob slice) vào `desc[slot]`.
 *                - Nếu `slot + 1 < 2` (`slot == 0`), cập nhật offset kế tiếp `desc[slot + 1] = (off + 0x10) & mask`.
 */
void FUN_14044ad00(longlong param_1, longlong param_2, undefined8 *param_3)
{
    const MsvcStdString *str = reinterpret_cast<const MsvcStdString *>(param_3);
    const char *dataPtr = msvcStringConstPtr(str);
    const uint64_t dataLen = str->size;

    ulonglong *slotDesc = reinterpret_cast<ulonglong *>(param_1 + param_2 * 8);
    const ulonglong off = (*slotDesc) & 0x0FFFFFFFFFFFFFFFULL;

    undefined8 *payload = reinterpret_cast<undefined8 *>(param_1 + 0x10 + off);
    payload[0] = reinterpret_cast<undefined8>(dataPtr);
    payload[1] = dataLen;

    *slotDesc = off | 0xC000000000000000ULL;
    if (static_cast<ulonglong>(param_2) + 1ULL < 2ULL) {
        slotDesc[1] = (off + 0x10ULL) & 0x0FFFFFFFFFFFFFFFULL;
    }
}

/* [VA: 0x14044ad70 | MOBILeditForensic.exe.c:709677 | FUN_14044ad70]
 * Reconstructed: qunlocking::PackedArgTuple2::setSlotU32
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Ghi 4-byte `*param_4` vào payload 2-slot (`base + 0x10 + off`), gắn tag
 *                4-bit cao `(uint64_t)param_3 << 60`, và đẩy offset slot kế `+4` nếu `slot + 1 < 2`.
 */
void FUN_14044ad70(longlong param_1, longlong param_2, byte param_3, undefined4 *param_4)
{
    ulonglong *slotDesc = reinterpret_cast<ulonglong *>(param_1 + param_2 * 8);
    const ulonglong off = (*slotDesc) & 0x0FFFFFFFFFFFFFFFULL;

    *reinterpret_cast<undefined4 *>(param_1 + 0x10 + off) = *param_4;
    *slotDesc = (static_cast<ulonglong>(param_3) << 60) | off;
    if (static_cast<ulonglong>(param_2) + 1ULL < 2ULL) {
        slotDesc[1] = (off + 4ULL) & 0x0FFFFFFFFFFFFFFFULL;
    }
}

/* [VA: 0x14044add0 | MOBILeditForensic.exe.c:709695 | FUN_14044add0]
 * Reconstructed: qunlocking::PackedArgTuple1::setSlotU32
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Biến thể tuple 1-slot (header 0x08 B, payload bắt đầu từ `base + 0x08 + off`);
 *                chỉ cập nhật `slotDesc[1]` khi `param_2 == -1` (`param_2 + 1U < 1U` optimized).
 */
void FUN_14044add0(longlong param_1, longlong param_2, byte param_3, undefined4 *param_4)
{
    ulonglong *slotDesc = reinterpret_cast<ulonglong *>(param_1 + param_2 * 8);
    const ulonglong off = (*slotDesc) & 0x0FFFFFFFFFFFFFFFULL;

    *reinterpret_cast<undefined4 *>(param_1 + 0x08 + off) = *param_4;
    *slotDesc = (static_cast<ulonglong>(param_3) << 60) | off;
    if (param_2 == -1LL) {
        slotDesc[1] = (off + 4ULL) & 0x0FFFFFFFFFFFFFFFULL;
    }
}

/* [VA: 0x14044ae30 | MOBILeditForensic.exe.c:709713 | FUN_14044ae30]
 * Reconstructed: qunlocking::PackedArgTuple2::setSlotU128
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Ghi cặp 16-byte `{param_4[0], param_4[1]}` vào payload 2-slot (`base + 0x10 + off`),
 *                gắn tag `(uint64_t)param_3 << 60`, cập nhật offset slot kế `+0x10` khi `slot + 1 < 2`.
 */
void FUN_14044ae30(longlong param_1, longlong param_2, byte param_3, undefined8 *param_4)
{
    ulonglong *slotDesc = reinterpret_cast<ulonglong *>(param_1 + param_2 * 8);
    const undefined8 w1 = param_4[1];
    const ulonglong off = (*slotDesc) & 0x0FFFFFFFFFFFFFFFULL;

    undefined8 *payload = reinterpret_cast<undefined8 *>(param_1 + 0x10 + off);
    payload[0] = param_4[0];
    payload[1] = w1;

    *slotDesc = (static_cast<ulonglong>(param_3) << 60) | off;
    if (static_cast<ulonglong>(param_2) + 1ULL < 2ULL) {
        slotDesc[1] = (off + 0x10ULL) & 0x0FFFFFFFFFFFFFFFULL;
    }
}

/* [VA: 0x14044ae90 | MOBILeditForensic.exe.c:709736 | FUN_14044ae90]
 * Reconstructed: qunlocking::PackedArgTuple1::setSlotU64
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Ghi 8-byte `*param_4` vào payload 1-slot (`base + 0x08 + off`), gắn tag
 *                `(uint64_t)param_3 << 60`, cập nhật `slotDesc[1] = off + 8` nếu `param_2 == -1`.
 */
void FUN_14044ae90(longlong param_1, longlong param_2, byte param_3, undefined8 *param_4)
{
    ulonglong *slotDesc = reinterpret_cast<ulonglong *>(param_1 + param_2 * 8);
    const ulonglong off = (*slotDesc) & 0x0FFFFFFFFFFFFFFFULL;

    *reinterpret_cast<undefined8 *>(param_1 + 0x08 + off) = *param_4;
    *slotDesc = (static_cast<ulonglong>(param_3) << 60) | off;
    if (param_2 == -1LL) {
        slotDesc[1] = (off + 8ULL) & 0x0FFFFFFFFFFFFFFFULL;
    }
}

/* [VA: 0x14044af40 | MOBILeditForensic.exe.c:709754 | FUN_14044af40]
 * Reconstructed: qunlocking::uint32ToStdString (`std::to_string(unsigned int)`)
 * Original unit: AndroidDecryptOperations.cpp
 */
undefined8 *FUN_14044af40(undefined8 *param_1, uint param_2)
{
    char buf[24];
    char *endPtr = buf + sizeof(buf);
    char *cur = endPtr;
    uint32_t val = param_2;
    do {
        --cur;
        *cur = static_cast<char>('0' + (val % 10U));
        val /= 10U;
    } while (val != 0U);

    FUN_14041c8a0(param_1, cur, endPtr);
    return param_1;
}

/* [VA: 0x14044b040 | MOBILeditForensic.exe.c:709779 | FUN_14044b040]
 * Reconstructed: qunlocking::allOfCharRangeC (COMDAT twin của `FUN_14044a860`)
 * Original unit: AndroidDecryptOperations.cpp
 */
undefined4 FUN_14044b040(char *param_1, char *param_2, undefined *param_3)
{
    int (*pred)(int) = reinterpret_cast<int (*)(int)>(param_3);
    while (param_1 != param_2) {
        if (pred(static_cast<int>(*param_1)) == 0) {
            return 0U;
        }
        ++param_1;
    }
    return 1U;
}

/* [VA: 0x14044b110 | MOBILeditForensic.exe.c:709797 | FUN_14044b110]
 * Reconstructed: qunlocking::formatWithPackedU32Arg
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Đóng gói 1 tham số `uint32_t` (`*param_3`) với descriptor `0x2000000000000000ULL`
 *                (type tag `2`, offset `0`) rồi gọi formatter/builder `FUN_140433830`.
 */
undefined8 *FUN_14044b110(undefined8 *param_1, longlong *param_2, undefined4 *param_3)
{
    struct {
        undefined8 desc;
        undefined4 val;
        undefined4 pad;
    } packedArg;
    packedArg.desc = 0x2000000000000000ULL;
    packedArg.val = *param_3;
    packedArg.pad = 0;

    struct {
        ulonglong   count;
        undefined8 *argsPtr;
    } argsSpan = {1ULL, &packedArg.desc};

    longlong fmtView[2] = {param_2[0], param_2[1]};
    FUN_140433830(param_1, fmtView, &argsSpan.count);
    return param_1;
}

/* [VA: 0x14044b190 | MOBILeditForensic.exe.c:709824 | FUN_14044b190]
 * Reconstructed: qunlocking::formatWithPackedU64Arg
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Đóng gói 1 tham số `uint64_t` (`*param_3`) với descriptor `0x4000000000000000ULL`
 *                (type tag `4`, offset `0`) rồi gọi `FUN_140433830`.
 */
undefined8 *FUN_14044b190(undefined8 *param_1, longlong *param_2, undefined8 *param_3)
{
    undefined8 packedArg[2];
    packedArg[0] = 0x4000000000000000ULL;
    packedArg[1] = *param_3;

    struct {
        ulonglong   count;
        undefined8 *argsPtr;
    } argsSpan = {1ULL, &packedArg[0]};

    longlong fmtView[2] = {param_2[0], param_2[1]};
    FUN_140433830(param_1, fmtView, &argsSpan.count);
    return param_1;
}

/* [VA: 0x14044b210 | MOBILeditForensic.exe.c:709851 | FUN_14044b210]
 * Reconstructed: qunlocking::formatWithPackedStringAndU32Args
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Đóng gói 2 tham số (`count = 2`):
 *                - Slot 0: `MsvcStdString` `param_3` -> `{dataPtr, size}` tại offset `0x00`,
 *                          descriptor `0xC000000000000000ULL` (tag `0xC` = string_view).
 *                - Slot 1: `uint32_t` `*param_4` tại offset `0x10`,
 *                          descriptor `0x2000000000000010ULL` (tag `2`, offset `0x10`).
 *                Gọi `FUN_140433830(param_1, fmtView, &argsSpan)`.
 */
undefined8 *FUN_14044b210(undefined8 *param_1, longlong *param_2,
                          undefined8 *param_3, undefined4 *param_4)
{
    const MsvcStdString *str = reinterpret_cast<const MsvcStdString *>(param_3);
    struct {
        undefined8 desc0;
        undefined8 desc1;
        const char *strPtr;
        uint64_t   strLen;
        undefined4 u32Val;
        undefined4 pad;
    } packedArgs;

    packedArgs.desc0 = 0xC000000000000000ULL;
    packedArgs.desc1 = 0x2000000000000010ULL;
    packedArgs.strPtr = msvcStringConstPtr(str);
    packedArgs.strLen = str->size;
    packedArgs.u32Val = *param_4;
    packedArgs.pad = 0;

    struct {
        ulonglong   count;
        undefined8 *argsPtr;
    } argsSpan = {2ULL, &packedArgs.desc0};

    longlong fmtView[2] = {param_2[0], param_2[1]};
    FUN_140433830(param_1, fmtView, &argsSpan.count);
    return param_1;
}

/* [VA: 0x14044b390 | MOBILeditForensic.exe.c:709888 | FUN_14044b390]
 * Reconstructed: qunlocking::invokeCharPredicateWrapperA
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Gọi con trỏ hàm `*param_1` với đối số `(int)*param_2`.
 */
void FUN_14044b390(undefined8 *param_1, char *param_2)
{
    void (*fn)(int) = reinterpret_cast<void (*)(int)>(*param_1);
    fn(static_cast<int>(*param_2));
}

/* [VA: 0x14044b3b0 | MOBILeditForensic.exe.c:709897 | FUN_14044b3b0]
 * Reconstructed: qunlocking::invokeCharPredicateWrapperB (COMDAT twin của `FUN_14044b390`)
 * Original unit: AndroidDecryptOperations.cpp
 */
void FUN_14044b3b0(undefined8 *param_1, char *param_2)
{
    void (*fn)(int) = reinterpret_cast<void (*)(int)>(*param_1);
    fn(static_cast<int>(*param_2));
}

/* [VA: 0x14044b3f0 | MOBILeditForensic.exe.c:709906 | FUN_14044b3f0]
 * Reconstructed: qunlocking::cloneRbtree0x68AndDispatch
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Deep-copy RB-tree có kích thước node `0x68` B từ `param_3` (`FUN_140420610`),
 *                cập nhật leftmost/rightmost trên sentinel `localHead`, rồi chuyển cây tạm
 *                vào `FUN_14044bdd0(param_1, *param_2, &clonedTree, param_4)`.
 */
void FUN_14044b3f0(undefined8 *param_1, undefined8 *param_2,
                   longlong *param_3, undefined8 param_4)
{
    struct {
        longlong *head;
        longlong  size;
    } clonedTree = {nullptr, 0};

    longlong *head = static_cast<longlong *>(FUN_140e361a4(0x68));
    head[0] = reinterpret_cast<longlong>(head);
    head[1] = reinterpret_cast<longlong>(head);
    head[2] = reinterpret_cast<longlong>(head);
    *reinterpret_cast<uint16_t *>(head + 3) = 0x0101U;
    clonedTree.head = head;

    undefined8 *srcRoot = *reinterpret_cast<undefined8 **>(*param_3 + 8);
    undefined8 *clonedRoot = FUN_140420610(&clonedTree.head, srcRoot, head, param_4);
    clonedTree.head[1] = reinterpret_cast<longlong>(clonedRoot);
    clonedTree.size = param_3[1];

    fixupClonedRbtreeExtremes(clonedTree.head);
    FUN_14044bdd0(param_1, *param_2, reinterpret_cast<longlong *>(&clonedTree), param_4);
}

/* [VA: 0x14044b4f0 | MOBILeditForensic.exe.c:709962 | FUN_14044b4f0]
 * Reconstructed: qunlocking::PackedArgTuple2::initStringAndU32A
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Dựng tuple 2-tham số đóng gói sẵn tại `param_1`:
 *                `desc[0] = 0xC000000000000000` (string_view tại +0x10),
 *                `desc[1] = 0x2000000000000010` (uint32 tại +0x20).
 */
undefined8 *FUN_14044b4f0(undefined8 *param_1, undefined8 *param_2, undefined4 *param_3)
{
    const MsvcStdString *str = reinterpret_cast<const MsvcStdString *>(param_2);
    param_1[1] = 0;
    param_1[0] = 0;
    param_1[2] = reinterpret_cast<undefined8>(msvcStringConstPtr(str));
    param_1[3] = str->size;
    param_1[0] = 0xC000000000000000ULL;
    param_1[1] = 0x10ULL;
    *reinterpret_cast<undefined4 *>(param_1 + 4) = *param_3;
    param_1[1] = (param_1[1] & 0x0FFFFFFFFFFFFFFFULL) | 0x2000000000000000ULL;
    return param_1;
}

/* [VA: 0x14044b560 | MOBILeditForensic.exe.c:709987 | FUN_14044b560]
 * Reconstructed: qunlocking::PackedArgTuple1::initU32A
 * Original unit: AndroidDecryptOperations.cpp
 */
undefined8 *FUN_14044b560(undefined8 *param_1, undefined4 *param_2)
{
    param_1[0] = 0;
    *reinterpret_cast<undefined4 *>(param_1 + 1) = *param_2;
    param_1[0] = 0x2000000000000000ULL;
    return param_1;
}

/* [VA: 0x14044b580 | MOBILeditForensic.exe.c:709998 | FUN_14044b580]
 * Reconstructed: qunlocking::PackedArgTuple1::initU64A
 * Original unit: AndroidDecryptOperations.cpp
 */
undefined8 *FUN_14044b580(undefined8 *param_1, undefined8 *param_2)
{
    param_1[0] = 0;
    param_1[1] = *param_2;
    param_1[0] = 0x4000000000000000ULL;
    return param_1;
}

/* [VA: 0x14044b5a0 | MOBILeditForensic.exe.c:710009 | FUN_14044b5a0]
 * Reconstructed: qunlocking::TreeAndStringPair::copyTreeMoveStringConstructB (COMDAT twin của `FUN_14044a4a0`)
 * Original unit: AndroidDecryptOperations.cpp
 */
longlong *FUN_14044b5a0(longlong *param_1, longlong *param_2,
                        undefined8 *param_3, undefined8 param_4)
{
    param_1[0] = 0;
    param_1[1] = 0;
    const longlong head = allocateRbtreeHead0x58();
    param_1[0] = head;

    undefined8 *srcRoot = *reinterpret_cast<undefined8 **>(*param_2 + 8);
    undefined8 *clonedRoot = FUN_140420760(param_1, srcRoot, head, param_4);
    *reinterpret_cast<undefined8 **>(param_1[0] + 8) = clonedRoot;
    param_1[1] = param_2[1];

    fixupClonedRbtreeExtremes(reinterpret_cast<longlong *>(param_1[0]));
    FUN_140293c50(param_1 + 2, param_3);
    return param_1;
}

/* [VA: 0x14044b690 | MOBILeditForensic.exe.c:710062 | FUN_14044b690]
 * Reconstructed: qunlocking::TreeAndStringPair::moveConstructB (COMDAT twin của `FUN_14044a3f0`)
 * Original unit: AndroidDecryptOperations.cpp
 */
longlong *FUN_14044b690(longlong *param_1, longlong *param_2, longlong *param_3)
{
    param_1[0] = 0;
    param_1[1] = 0;
    const longlong emptyHead = allocateRbtreeHead0x58();
    param_1[0] = param_2[0];
    param_2[0] = emptyHead;
    const longlong oldSize = param_1[1];
    param_1[1] = param_2[1];
    param_2[1] = oldSize;

    param_1[2] = param_3[0];
    param_1[3] = param_3[1];
    param_1[4] = param_3[2];
    param_1[5] = param_3[3];
    param_3[2] = 0;
    param_3[3] = 0x0FLL;
    *reinterpret_cast<char *>(param_3) = '\0';
    return param_1;
}

/* [VA: 0x14044b7c0 | MOBILeditForensic.exe.c:710098 | FUN_14044b7c0]
 * Reconstructed: qunlocking::PackedArgTuple2::initStringAndU32B (COMDAT twin của `FUN_14044b4f0`)
 * Original unit: AndroidDecryptOperations.cpp
 */
undefined8 *FUN_14044b7c0(undefined8 *param_1, undefined8 *param_2, undefined4 *param_3)
{
    const MsvcStdString *str = reinterpret_cast<const MsvcStdString *>(param_2);
    param_1[1] = 0;
    param_1[0] = 0;
    param_1[2] = reinterpret_cast<undefined8>(msvcStringConstPtr(str));
    param_1[3] = str->size;
    param_1[0] = 0xC000000000000000ULL;
    param_1[1] = 0x10ULL;
    *reinterpret_cast<undefined4 *>(param_1 + 4) = *param_3;
    param_1[1] = (param_1[1] & 0x0FFFFFFFFFFFFFFFULL) | 0x2000000000000000ULL;
    return param_1;
}

/* [VA: 0x14044b840 | MOBILeditForensic.exe.c:710122 | FUN_14044b840]
 * Reconstructed: qunlocking::PackedArgTuple1::initU32B (COMDAT twin của `FUN_14044b560`)
 * Original unit: AndroidDecryptOperations.cpp
 */
undefined8 *FUN_14044b840(undefined8 *param_1, undefined4 *param_2)
{
    param_1[0] = 0;
    *reinterpret_cast<undefined4 *>(param_1 + 1) = *param_2;
    param_1[0] = 0x2000000000000000ULL;
    return param_1;
}

/* [VA: 0x14044b860 | MOBILeditForensic.exe.c:710133 | FUN_14044b860]
 * Reconstructed: qunlocking::PackedArgTuple1::initU64B (COMDAT twin của `FUN_14044b580`)
 * Original unit: AndroidDecryptOperations.cpp
 */
undefined8 *FUN_14044b860(undefined8 *param_1, undefined8 *param_2)
{
    param_1[0] = 0;
    param_1[1] = *param_2;
    param_1[0] = 0x4000000000000000ULL;
    return param_1;
}

/* [VA: 0x14044b8a0 | MOBILeditForensic.exe.c:710144 | FUN_14044b8a0]
 * Reconstructed: qunlocking::TreeAndStringPair::moveConstructFromSinglePair
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Move-construct đối tượng `TreeAndStringPair` (0x30 B) từ một nguồn duy nhất
 *                `param_2` (`{tree @ +0x00, str @ +0x10}`): cấp phát sentinel 0x58 B rỗng cho
 *                `param_2.tree`, chuyển quyền sở hữu cây và chuỗi sang `param_1`.
 */
longlong *FUN_14044b8a0(longlong *param_1, longlong *param_2)
{
    param_1[0] = 0;
    param_1[1] = 0;
    const longlong emptyHead = allocateRbtreeHead0x58();
    param_1[0] = param_2[0];
    param_2[0] = emptyHead;
    const longlong oldSize = param_1[1];
    param_1[1] = param_2[1];
    param_2[1] = oldSize;

    param_1[2] = param_2[2];
    param_1[3] = param_2[3];
    param_1[4] = param_2[4];
    param_1[5] = param_2[5];
    param_2[4] = 0;
    param_2[5] = 0x0FLL;
    *reinterpret_cast<char *>(param_2 + 2) = '\0';
    return param_1;
}

/* [VA: 0x14044b9a0 | MOBILeditForensic.exe.c:710180 | FUN_14044b9a0]
 * Reconstructed: qunlocking::moveSharedPtrPair (`std::shared_ptr<T>::shared_ptr(shared_ptr&&)`)
 * Original unit: AndroidDecryptOperations.cpp
 * Ghi chú:       Move cặp `{object, controlBlock}` từ `param_2` sang `param_1` và zero `param_2`.
 */
undefined8 *FUN_14044b9a0(undefined8 *param_1, undefined8 *param_2)
{
    param_1[0] = param_2[0];
    param_1[1] = param_2[1];
    param_2[0] = 0;
    param_2[1] = 0;
    return param_1;
}

} // namespace qunlocking
