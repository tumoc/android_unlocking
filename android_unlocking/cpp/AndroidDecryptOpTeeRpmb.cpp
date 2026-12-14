/*
 * AndroidDecryptOpTeeRpmb.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\AndroidDecryptOpTeeRpmb.cpp
 * Nguồn tái tạo: ../src/06_tee_optee_trusty_rpmb_avb.c — 23/257 hàm ở cuối tệp
 *   (lines 13746–15123: 22 marker VA #235..#256 + 1 REA banner tại 0x14048ab20).
 *   Markers 1–4 → AndroidDecryptTrustlet.cpp; 5–65 → AndroidDecryptFuchsiaTee.cpp;
 *   66–71 → AndroidDecryptAvb.cpp; 72–234 → AndroidDecryptTrustyKeymaster.cpp.
 *
 * Subsystem: OP-TEE RPMB Secure Storage Filesystem (RPMB FAT + 256-byte JEDEC
 *   frame ESSIV-CBC decryptor & AES-ECB FEK unwrapper) kèm 3 helper cuối của
 *   Trusty Keymaster (0x14048a240..0x14048a480) và 5 trailing ASN.1 guard /
 *   MsvcStdString-family destructors (0x14048bc90..0x14048bdb0) dùng chung với
 *   Samsung MDFPP Keymaster (0x14048bf00..).
 * Style: xem STYLE_GUIDE.md.
 *
 * Mã QtMsgType trong toàn bộ 7 lời gọi QMessageLogger của unit này: 2 = qWarning
 *   - line 0x17 (23)  "Failed computing essiv"               (FUN_14048b1a0)
 *   - line 0x2e (46)  "Failed decrypting RPMB block at "     (FUN_14048ab20)
 *   - line 0x4c (76)  "Failed reading rpmb fs partition"     (FUN_14048b8f0)
 *   - line 0x53 (83)  "Bad rpmb fs partition magic"          (FUN_14048b8f0)
 *   - line 0x58 (88)  "Unknown rpmb fs partition version "   (FUN_14048b8f0)
 *   - line 0x5e (94)  "RPMB FAT entry out of range"          (FUN_14048b8f0)
 *   - line 0x6e (110) "Failed reading rpmb file content"     (FUN_14048b8f0)
 *
 * Bằng chứng REA:
 *   - structs.h §5: OPTEE_RPMB_JEDEC_FRAME_BYTES = 0x00000100U (256 byte)
 *   - structs.h §7: OpTeeRpmb_decryptFileFrames = FUN_14048ab20
 *     (ev_cc9b792687650f1a6287322fe082ff3716ffff24f43ffa7403f5c45a7901e0df)
 */

#include "../include/android_unlocking_structs.h"
#include <stdint.h>
#include <string.h>

/* ---- ext khai báo (hàm ngoài tập carved — MSVC CRT / STL / Qt5 / OpenSSL) ---- */
void  _invalid_parameter_noinfo_noreturn(void);  /* ext: MSVC noreturn assert */
void *FUN_140e361a4(size_t size);                /* ext: operator new thunk */
void  thunk_FUN_140e3676c(void *block);          /* ext: operator delete thunk */
void  FUN_1400eab20(void);                       /* ext: MSVC std::_Xbad_alloc / length guard (noreturn) */

namespace std {
void _Xlength_error(const char *what);           /* ext: MSVC STL vector length throw (noreturn) */
} // namespace std

/* ext: MSVC std::string (MsvcStdString) helpers */
void *FUN_1400ff800(MsvcStdString *out, const void *data, size_t len);
                                                 /* ext: MsvcStdString::assign(data, len) */
void  FUN_1403d2fd0(MsvcStdString *str, uint64_t newSize, char fill);
                                                 /* ext: MsvcStdString::resize(n, ch) */
void  FUN_14030e3d0(MsvcStdString *str, uint64_t count, uint64_t reservedNoise,
                    uint64_t fillCount, char fillChar);
                                                 /* ext: MsvcStdString::_Reallocate_grow_by (fill) */
MsvcStdString *FUN_140305a70(MsvcStdString *str, uint64_t addSize,
                             uint64_t reservedNoise, const void *src,
                             uint64_t srcSize);  /* ext: MsvcStdString::_Reallocate_grow_by (append) */

/* ext: Trusty Keymaster legacy key-derivation helper (src/06 marker 0x140488500) */
MsvcStdString *FUN_140488500(undefined8 self, MsvcStdString *outKey,
                             char blobFormat, const char *hiddenSw,
                             const char *hiddenHw, const char *authInfo,
                             const MsvcStdString *masterKey);

/* ext: OpenSSL symmetric cipher wrappers (precedent BlockDecryptor.cpp / FuchsiaTee.cpp) */
uint64_t FUN_1405db000(int cipherMode, const void *inBuf, uint64_t inLen,
                       const void *keyData, uint64_t keyLen,
                       void *outBuf, uint64_t outSize,
                       const void *ivData, int paddingFlag);
                                                 /* ext: mode 0 = AES-ECB decrypt, mode 1 = AES-CBC decrypt */
uint64_t FUN_1405db0c0(int cipherMode, const void *inBuf, uint64_t inLen,
                       const void *keyData, uint64_t keyLen,
                       void *outBuf, uint64_t outSize,
                       const void *ivData, uint64_t ivLen,
                       const void *tagData, uint64_t tagLen,
                       const void *aadData, uint64_t aadLen);
                                                 /* ext: mode 0/1 = AES-GCM / OCB auth-decrypt */
uint64_t FUN_1405db950(int cipherMode, const void *inBuf, uint64_t inLen,
                       const void *keyData, uint64_t keyLen,
                       void *outBuf, uint64_t outSize,
                       const void *ivData, int paddingFlag);
                                                 /* ext: mode 0 = AES-ECB encrypt (ESSIV block) */

/* ext: OpenSSL ASN.1 free & item templates (dùng bởi 0x14048bc90..0x14048bcf0,
 * chia sẻ với AndroidDecryptMdfppKeymaster.cpp). */
void ASN1_item_free(void *val, const void *it);
extern const uint8_t DAT_141cf5e00;              /* ext: KM_EKEY_BLOB ASN1_ITEM */
extern const uint8_t DAT_141cf5e40;              /* ext: KM_KEY_BLOB ASN1_ITEM */
extern const uint8_t DAT_141cf5e80;              /* ext: KM_ROOT_OF_TRUST ASN1_ITEM */

/* ext: Qt5 stand-ins cho reconstruction source-level (STYLE_GUIDE.md §5). */
using QByteArrayView = QByteArray;

namespace qunlocking {

/* ============================================================================
 * Layout cấu trúc đã phục dựng (EVIDENCE + INFERRED từ Ghidra offsets):
 *
 * 1. TrustySerializedParamSet (0x48 B) — tham số param_3 của FUN_14048a480:
 *      +0x00 MsvcStdString elemData   (int32 size@+0x10 + raw bytes)
 *      +0x20 int32_t       paramCount (số phần tử / metadata word)
 *      +0x28 MsvcStdString blobData   (int32 size@+0x38 + raw bytes)
 *
 * 2. TrustyAuthEncryptedBlob (0x108 B) — tham số param_3 của FUN_14048a250
 *    (khớp FUN_140488870 / FUN_140488d10 trong AndroidDecryptTrustyKeymaster.cpp):
 *      +0x00 char          format     (0 = legacy OCB/AE, 1/3 = AES-GCM-HKDF,
 *                                      3/4 = secure deletion)
 *      +0x08 MsvcStdString ciphertext (+0x18 = size, +0x20 = cap)
 *      +0x28 MsvcStdString nonce      (+0x38 = size, +0x40 = cap)
 *      +0x48 MsvcStdString tag        (+0x58 = size, +0x60 = cap)
 *      +0x68 int32_t       secDelSlot1, secDelSlot2 (format 3..4)
 *      +0x70 char          hiddenSw[0x48]  (TrustySerializedParamSet)
 *      +0xB8 char          hiddenHw[0x48]  (TrustySerializedParamSet)
 *
 * 3. OpTeeRpmbFsPartitionHeader (0x80 B = 128 B) — đọc tại offset 0 của image
 *    RPMB FS trong FUN_14048b8f0 (OP-TEE `struct rpmb_fs_partition`):
 *      +0x00 uint32_t rpmbFsMagic     (0x52504D42 = 'RPMB' LE)
 *      +0x04 uint32_t fsVersion       (2 hoặc 4: `(ver - 2) & ~2 == 0`)
 *      +0x08 uint32_t writeCounter
 *      +0x0C uint32_t fatStartAddress
 *      +0x10 uint8_t  reserved[112]   (tổng 0x80 byte)
 *
 * 4. OpTeeRpmbFatEntry (0x100 B = 256 B = OPTEE_RPMB_JEDEC_FRAME_BYTES) —
 *    bắt đầu tại offset 0x200 của RPMB image, bước nhảy 0x100 byte:
 *      +0x00 uint32_t startAddress    (offset byte trong RPMB image)
 *      +0x04 uint32_t dataSize        (kích thước thực của tệp; số khối 256B =
 *                                      (dataSize >> 8) + ((dataSize & 0xFF) != 0))
 *      +0x08 uint32_t flags           (bit 1 (0x02) = FLAG_LAST_ENTRY kết thúc FAT)
 *      +0x0C uint32_t writeCounter
 *      +0x10 uint8_t  fek[16]         (16-byte AES-ECB encrypted File Encryption Key)
 *      +0x20 char     filename[224]   (NUL-terminated path, vd. "dirf.db" / UUID)
 *
 * 5. OpTeeRpmbFileEntry (0x108 B = 264 B = 0x21 qwords) — phần tử vector của
 *    lớp `OpTeeRpmb` (FUN_14048a520/570/7e0/8d0/aa00/aa30/ab20/b150/b770/b7b0/b8f0):
 *      +0x00 OpTeeRpmbFatEntry fat    (0x100 byte = 32 qwords)
 *      +0x100 QByteArrayView   rawFrames (0x08 byte: các JEDEC frame thô 256B*N)
 *
 * 6. OpTeeRpmb (0x18 B) — std::vector<OpTeeRpmbFileEntry>:
 *      +0x00 OpTeeRpmbFileEntry *m_begin
 *      +0x08 OpTeeRpmbFileEntry *m_end
 *      +0x10 OpTeeRpmbFileEntry *m_capEnd
 *
 * 7. Asn1ScopedGuard (0x10 B) — guard RAII dùng ở cuối TU (0x14048bc90..bcf0):
 *      +0x00 void   **slotPtr         (trỏ tới biến local giữ ASN1 value*)
 *      +0x08 uint8_t  active          (!= 0 thì gọi ASN1_item_free(*slotPtr, it))
 *
 * 8. OptionalMsvcStringGuard (0x28 B) — FUN_14048bd20:
 *      +0x00 MsvcStdString str
 *      +0x20 uint8_t       engaged    (!= 0 thì giải phóng heap str + reset SSO)
 *
 * 9. FourStringFamilyPrefix (0x88 B) — FUN_14048bdb0 (khớp MdfppEkeyBlob layout):
 *      +0x00 uint64_t      header0
 *      +0x08 MsvcStdString s0         (iv)
 *      +0x28 MsvcStdString s1         (authTag)
 *      +0x48 MsvcStdString s2         (uniqKdm)
 *      +0x68 MsvcStdString s3         (ciphertext)
 * ============================================================================ */

static constexpr uint32_t OPTEE_RPMB_FS_MAGIC            = 0x52504D42U; /* 'RPMB' */
static constexpr uint32_t OPTEE_RPMB_HEADER_MIN_BYTES    = 0x00000080U; /* 128 B */
static constexpr uint32_t OPTEE_RPMB_FAT_START_OFFSET    = 0x00000200U; /* 512 B */
static constexpr uint8_t  OPTEE_RPMB_FAT_FLAG_LAST_ENTRY = 0x02U;
static constexpr uint64_t OPTEE_RPMB_MAX_FILE_ENTRIES    = 0x0F83E0F83E0F83EULL;
                                                         /* (2^64 - 1) / 0x108 */

struct TrustySerializedParamSet {
    MsvcStdString elemData;    /* +0x00..+0x1F */
    int32_t       paramCount;  /* +0x20 */
    int32_t       pad24;       /* +0x24 */
    MsvcStdString blobData;    /* +0x28..+0x47 */
};

struct TrustyAuthEncryptedBlob {
    char          format;           /* +0x00 */
    char          pad01[7];         /* +0x01..+0x07 */
    MsvcStdString ciphertext;       /* +0x08..+0x27 */
    MsvcStdString nonce;            /* +0x28..+0x47 */
    MsvcStdString tag;              /* +0x48..+0x67 */
    int32_t       secDelSlot1;      /* +0x68 */
    int32_t       secDelSlot2;      /* +0x6C */
    char          hiddenSw[0x48];   /* +0x70..+0xB7 */
    char          hiddenHw[0x48];   /* +0xB8..+0xFF */
    char          tail100[8];       /* +0x100..+0x107 */
};

struct OpTeeRpmbFatEntry {
    uint32_t startAddress;     /* +0x00 */
    uint32_t dataSize;         /* +0x04 */
    uint32_t flags;            /* +0x08 (byte@+0x08 bit 1 == LAST_ENTRY) */
    uint32_t writeCounter;     /* +0x0C */
    uint8_t  fek[16];          /* +0x10..+0x1F (param_1 + 4..7 int32) */
    char     filename[224];    /* +0x20..+0xFF */
};                             /* sizeof == 0x100 (OPTEE_RPMB_JEDEC_FRAME_BYTES) */

struct OpTeeRpmbFileEntry {
    OpTeeRpmbFatEntry fat;       /* +0x00..+0xFF (0x100 B) */
    QByteArrayView    rawFrames; /* +0x100..+0x107 (0x08 B) */
};                               /* sizeof == 0x108 (0x21 qwords) */

struct OpTeeRpmbVector {
    OpTeeRpmbFileEntry *begin;   /* +0x00 */
    OpTeeRpmbFileEntry *end;     /* +0x08 */
    OpTeeRpmbFileEntry *capEnd;  /* +0x10 */
};

struct Asn1ScopedGuard {
    void   **valueSlot; /* +0x00 */
    uint8_t  active;    /* +0x08 */
};

struct OptionalMsvcStringGuard {
    MsvcStdString str;     /* +0x00..+0x1F */
    uint8_t       engaged; /* +0x20 */
};

struct FourStringFamilyPrefix {
    uint64_t      header0; /* +0x00 */
    MsvcStdString s0;      /* +0x08..+0x27 */
    MsvcStdString s1;      /* +0x28..+0x47 */
    MsvcStdString s2;      /* +0x48..+0x67 */
    MsvcStdString s3;      /* +0x68..+0x87 */
};

namespace {

/* Idiom MSVC SSO string: lấy con trỏ dữ liệu (capacity > 0xF → heap_ptr, ngược lại inline_buf). */
inline char *msvcStringData(MsvcStdString *s)
{
    return (s->capacity > 0xF) ? s->u.heap_ptr : s->u.inline_buf;
}

inline const char *msvcStringData(const MsvcStdString *s)
{
    return (s->capacity > 0xF) ? s->u.heap_ptr : s->u.inline_buf;
}

/* Idiom MSVC SSO string: khởi tạo rỗng {0, 0, size=0, cap=0xF, buf[0]='\0'}. */
inline void msvcStringInitEmpty(MsvcStdString *s)
{
    memset(s->u.inline_buf, 0, sizeof(s->u.inline_buf));
    s->size = 0;
    s->capacity = 0xF;
    s->u.inline_buf[0] = '\0';
}

/* Idiom MSVC _Deallocate<16> cho MsvcStdString (capacity > 0xF). */
inline void freeMsvcStringHeap(MsvcStdString *s)
{
    if (s->capacity > 0xF) {
        void *raw = s->u.heap_ptr;
        if (s->capacity + 1 > 0xFFF) {
            void * base = *reinterpret_cast<void **>(
                reinterpret_cast<char *>(raw) - 8);
            const uint64_t gap = static_cast<uint64_t>(
                reinterpret_cast<uintptr_t>(raw) - 8 -
                reinterpret_cast<uintptr_t>(base));
            if (gap > 0x1F) {
                // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
            }
            raw = base;
        }
        thunk_FUN_140e3676c(raw);
    }
    s->size = 0;
    s->capacity = 0xF;
    s->u.inline_buf[0] = '\0';
}

/* Idiom MSVC _Deallocate<16> cho buffer OpTeeRpmbFileEntry (stride 0x108 B). */
inline void freeRpmbEntryBuffer(OpTeeRpmbFileEntry *buf, uint64_t capCount)
{
    void *raw = buf;
    if (capCount * sizeof(OpTeeRpmbFileEntry) > 0xFFF) {
        void *base = *reinterpret_cast<void **>(
            reinterpret_cast<char *>(buf) - 8);
        const uint64_t gap = static_cast<uint64_t>(
            reinterpret_cast<uintptr_t>(buf) - 8 -
            reinterpret_cast<uintptr_t>(base));
        if (gap > 0x1F) {
            // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
        }
        raw = base;
    }
    thunk_FUN_140e3676c(raw);
}

} // namespace

/* ---- Forward declarations trong TU (theo thứ tự gọi chéo của Ghidra VA) ---- */
void                opTeeRpmbConstructEntry(void *alloc, OpTeeRpmbFileEntry *dst,
                                            const OpTeeRpmbFatEntry *fatSrc,
                                            const QByteArrayView *framesSrc); /* FUN_14048a8d0 */
OpTeeRpmbFileEntry *opTeeRpmbUninitializedCopyRange(const OpTeeRpmbFileEntry *first,
                                                    const OpTeeRpmbFileEntry *last,
                                                    OpTeeRpmbFileEntry *dst); /* FUN_14048a7e0 */
void                opTeeRpmbThrowVectorTooLong(void);                        /* FUN_14048ab00 */
MsvcStdString      *opTeeRpmbDecryptSingleFrame(MsvcStdString *outPlain,
                                                MsvcStdString *frameByVal,
                                                uint16_t blockIndex,
                                                const MsvcStdString *unwrappedFek); /* FUN_14048b1a0 */
MsvcStdString      *opTeeRpmbComputeEssiv(MsvcStdString *outIv,
                                          const MsvcStdString *fek,
                                          uint16_t blockIndex);               /* FUN_14048b550 */
bool                opTeeRpmbParseFsImage(OpTeeRpmbVector *self,
                                          QByteArrayView *rpmbImage);         /* FUN_14048b8f0 */

/* ============================================================================
 * [VA: 0x14048a240 | MOBILeditForensic.exe.c:757077 | FUN_14048a240]
 * Reconstructed: qunlocking::trustyBlobHasSecureDeletion
 *   (INFERRED — helper kiểm tra format byte của Trusty auth-encrypted key blob
 *   có thuộc nhóm mang secure-deletion slots {3, 4} hay không; khớp điều kiện
 *   `(byte)(format - 3U) < 2` được inline tại FUN_140488870 line 12763)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp / ranh giới đầu OpTeeRpmb
 * ============================================================================ */
bool trustyBlobHasSecureDeletion(undefined8 /*unusedSelf*/, char blobFormat)
{
    return static_cast<uint8_t>(static_cast<uint8_t>(blobFormat) - 3U) < 2U;
}

/* ============================================================================
 * [VA: 0x14048a250 | MOBILeditForensic.exe.c:757085 | FUN_14048a250]
 * Reconstructed: qunlocking::trustyDecryptLegacyOcbBlob
 *   (INFERRED — giải mã Trusty auth-encrypted blob format 0: dẫn xuất khóa qua
 *   FUN_140488500 rồi gọi FUN_1405db0c0 với mode = 1 trên ciphertext, nonce,
 *   tag, không AAD; đối xứng với FUN_140488d10 dùng FUN_140488310 + mode = 0)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp (gọi từ FUN_140488230/89000)
 * ============================================================================ */
MsvcStdString *trustyDecryptLegacyOcbBlob(undefined8 self,
                                          MsvcStdString *outPlaintext,
                                          const TrustyAuthEncryptedBlob *blob,
                                          const char *authInfo,
                                          const MsvcStdString *masterKey)
{
    MsvcStdString derivedKey;
    msvcStringInitEmpty(&derivedKey);
    FUN_140488500(self, &derivedKey, blob->format,
                  blob->hiddenSw, blob->hiddenHw, authInfo, masterKey);

    if (derivedKey.size == 0) {
        msvcStringInitEmpty(outPlaintext);
        freeMsvcStringHeap(&derivedKey);
        return outPlaintext;
    }

    const char *tagPtr   = msvcStringData(&blob->tag);
    const uint64_t tagLen = blob->tag.size;
    const char *noncePtr = msvcStringData(&blob->nonce);
    const uint64_t nonceLen = blob->nonce.size;
    const char *keyPtr   = msvcStringData(&derivedKey);
    const char *ctPtr    = msvcStringData(&blob->ciphertext);
    const uint64_t ctLen = blob->ciphertext.size;

    msvcStringInitEmpty(outPlaintext);
    FUN_1403d2fd0(outPlaintext, ctLen, '\0');

    const uint64_t written = FUN_1405db0c0(
        1,
        ctPtr, ctLen,
        keyPtr, derivedKey.size,
        msvcStringData(outPlaintext), outPlaintext->size,
        noncePtr, nonceLen,
        tagPtr, tagLen,
        nullptr, 0);
    FUN_1403d2fd0(outPlaintext, written, '\0');

    freeMsvcStringHeap(&derivedKey);
    return outPlaintext;
}

/* ============================================================================
 * [VA: 0x14048a480 | MOBILeditForensic.exe.c:757167 | FUN_14048a480]
 * Reconstructed: qunlocking::trustySerializeParamSetToStream
 *   (INFERRED — ghi TrustySerializedParamSet {elemData, paramCount, blobData}
 *   vào QDataStream little-endian để dựng HKDF/KDF derivation info trong
 *   FUN_140487e20 lines 12274–12278)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
bool trustySerializeParamSetToStream(undefined8 /*unusedSelf*/,
                                     QDataStream *stream,
                                     const TrustySerializedParamSet *paramSet)
{
    const int32_t elemLen = static_cast<int32_t>(paramSet->elemData.size);
    *stream << elemLen;
    stream->writeRawData(msvcStringData(&paramSet->elemData), elemLen);
    if (stream->status() != QDataStream::Ok) {
        return false;
    }

    *stream << paramSet->paramCount;
    const int32_t blobLen = static_cast<int32_t>(paramSet->blobData.size);
    *stream << blobLen;
    stream->writeRawData(msvcStringData(&paramSet->blobData), blobLen);
    return stream->status() == QDataStream::Ok;
}

/* ============================================================================
 * [VA: 0x14048a520 | MOBILeditForensic.exe.c:757198 | FUN_14048a520]
 * Reconstructed: qunlocking::opTeeRpmbDestroyEntryRange
 *   (INFERRED — std::_Destroy_range cho mảng OpTeeRpmbFileEntry stride 0x108 B:
 *   gọi QByteArray::~QByteArray trên trường rawFrames tại offset +0x100 của mỗi
 *   phần tử trong [first, last))
 * Original unit: AndroidDecryptOpTeeRpmb.cpp
 * ============================================================================ */
void opTeeRpmbDestroyEntryRange(OpTeeRpmbFileEntry *first,
                                OpTeeRpmbFileEntry *last)
{
    for (OpTeeRpmbFileEntry *it = first; it != last; ++it) {
        it->rawFrames.~QByteArrayView();
    }
}

/* ============================================================================
 * [VA: 0x14048a570 | MOBILeditForensic.exe.c:757216 | FUN_14048a570]
 * Reconstructed: qunlocking::opTeeRpmbEmplaceReallocate
 *   (INFERRED — std::vector<OpTeeRpmbFileEntry>::_Emplace_reallocate(where,
 *   fatEntry, rawFrames); stride phần tử = 0x108 byte = 0x21 qwords, max_size =
 *   0xF83E0F83E0F83E, hệ số tăng trưởng MSVC 1.5x, cấp phát aligned-32 khi
 *   byteSize >= 0x1000)
 * Original unit: AndroidDecryptOpTeeRpmb.cpp
 * ============================================================================ */
OpTeeRpmbFileEntry *opTeeRpmbEmplaceReallocate(OpTeeRpmbVector *vec,
                                               OpTeeRpmbFileEntry *wherePos,
                                               const OpTeeRpmbFatEntry *fatEntry,
                                               const QByteArrayView *rawFrames)
{
    OpTeeRpmbFileEntry *const oldBegin = vec->begin;
    const uint64_t oldSize = static_cast<uint64_t>(vec->end - oldBegin);
    if (oldSize == OPTEE_RPMB_MAX_FILE_ENTRIES) {
        opTeeRpmbThrowVectorTooLong(); /* FUN_14048ab00 — noreturn */
    }

    const uint64_t newSize = oldSize + 1;
    const uint64_t oldCap  = static_cast<uint64_t>(vec->capEnd - oldBegin);
    if (OPTEE_RPMB_MAX_FILE_ENTRIES - (oldCap >> 1) < oldCap) {
        // WARNING: Subroutine does not return
        FUN_1400eab20();
    }
    uint64_t newCap = oldCap + (oldCap >> 1);
    if (newCap < newSize) {
        newCap = newSize;
    }
    if (newCap > OPTEE_RPMB_MAX_FILE_ENTRIES) {
        // WARNING: Subroutine does not return
        FUN_1400eab20();
    }

    const uint64_t allocBytes = newCap * sizeof(OpTeeRpmbFileEntry);
    OpTeeRpmbFileEntry *newBuf = nullptr;
    if (allocBytes == 0) {
        newBuf = nullptr;
    } else if (allocBytes < 0x1000) {
        newBuf = static_cast<OpTeeRpmbFileEntry *>(FUN_140e361a4(allocBytes));
    } else {
        if (allocBytes + 0x27 <= allocBytes) {
            // WARNING: Subroutine does not return
            FUN_1400eab20();
        }
        void *raw = FUN_140e361a4(allocBytes + 0x27);
        if (raw == nullptr) {
            // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
        }
        const uintptr_t aligned =
            (reinterpret_cast<uintptr_t>(raw) + 0x27ULL) & ~static_cast<uintptr_t>(0x1FULL);
        newBuf = reinterpret_cast<OpTeeRpmbFileEntry *>(aligned);
        reinterpret_cast<void **>(newBuf)[-1] = raw;
    }

    OpTeeRpmbFileEntry *const insertedSlot = newBuf + (wherePos - oldBegin);
    opTeeRpmbConstructEntry(vec, insertedSlot, fatEntry, rawFrames);

    OpTeeRpmbFileEntry *srcFrom = vec->begin;
    OpTeeRpmbFileEntry *srcTo   = vec->end;
    OpTeeRpmbFileEntry *dstPos  = newBuf;
    if (wherePos != srcTo) {
        opTeeRpmbUninitializedCopyRange(srcFrom, wherePos, newBuf);
        srcTo   = vec->end;
        srcFrom = wherePos;
        dstPos  = insertedSlot + 1;
    }
    opTeeRpmbUninitializedCopyRange(srcFrom, srcTo, dstPos);

    if (vec->begin != nullptr) {
        opTeeRpmbDestroyEntryRange(vec->begin, vec->end);
        const uint64_t oldCapCount =
            static_cast<uint64_t>(vec->capEnd - vec->begin);
        freeRpmbEntryBuffer(vec->begin, oldCapCount);
    }

    vec->begin  = newBuf;
    vec->end    = newBuf + newSize;
    vec->capEnd = newBuf + newCap;
    return insertedSlot;
}

/* ============================================================================
 * [VA: 0x14048a7e0 | MOBILeditForensic.exe.c:757312 | FUN_14048a7e0]
 * Reconstructed: qunlocking::opTeeRpmbUninitializedCopyRange
 *   (INFERRED — std::_Uninitialized_move / copy cho dải [first, last) phần tử
 *   OpTeeRpmbFileEntry: chép 0x100 byte FAT entry (2 × 16 qwords) + copy-ctor
 *   QByteArray tại +0x100; trả con trỏ sau phần tử đích cuối)
 * Original unit: AndroidDecryptOpTeeRpmb.cpp
 * ============================================================================ */
OpTeeRpmbFileEntry *opTeeRpmbUninitializedCopyRange(const OpTeeRpmbFileEntry *first,
                                                    const OpTeeRpmbFileEntry *last,
                                                    OpTeeRpmbFileEntry *dst)
{
    for (const OpTeeRpmbFileEntry *src = first; src != last; ++src, ++dst) {
        memcpy(&dst->fat, &src->fat, sizeof(OpTeeRpmbFatEntry));
        new (&dst->rawFrames) QByteArrayView(src->rawFrames);
    }
    return dst;
}

/* ============================================================================
 * [VA: 0x14048a8d0 | MOBILeditForensic.exe.c:757370 | FUN_14048a8d0]
 * Reconstructed: qunlocking::opTeeRpmbConstructEntry
 *   (INFERRED — std::_Default_allocator_traits::construct<OpTeeRpmbFileEntry>:
 *   tạo bản sao tạm QByteArray của rawFrames, chép 256-byte OpTeeRpmbFatEntry
 *   qua buffer stack vào dst->fat, rồi copy-construct QByteArray vào dst+0x100
 *   và hủy bản tạm)
 * Original unit: AndroidDecryptOpTeeRpmb.cpp
 * ============================================================================ */
void opTeeRpmbConstructEntry(void * /*alloc*/,
                             OpTeeRpmbFileEntry *dst,
                             const OpTeeRpmbFatEntry *fatSrc,
                             const QByteArrayView *framesSrc)
{
    QByteArrayView framesCopy(*framesSrc);
    OpTeeRpmbFatEntry stagingFat;
    memcpy(&stagingFat, fatSrc, sizeof(OpTeeRpmbFatEntry));
    memcpy(&dst->fat, &stagingFat, sizeof(OpTeeRpmbFatEntry));
    new (&dst->rawFrames) QByteArrayView(framesCopy);
}

/* ============================================================================
 * [VA: 0x14048aa00 | MOBILeditForensic.exe.c:757470 | FUN_14048aa00]
 * Reconstructed: qunlocking::OpTeeRpmb::OpTeeRpmb (constructor từ QByteArray)
 *   (INFERRED — khởi tạo vector {begin, end, capEnd} = {0, 0, 0} rồi nạp toàn
 *   bộ bảng FAT của RPMB FS image qua FUN_14048b8f0; được gọi tại
 *   AndroidDecryptFuchsiaTee.cpp line 2940)
 * Original unit: AndroidDecryptOpTeeRpmb.cpp
 * ============================================================================ */
OpTeeRpmbVector *opTeeRpmbInitFromImage(OpTeeRpmbVector *self,
                                        QByteArrayView *rpmbImage)
{
    self->begin  = nullptr;
    self->end    = nullptr;
    self->capEnd = nullptr;
    opTeeRpmbParseFsImage(self, rpmbImage);
    return self;
}

/* ============================================================================
 * [VA: 0x14048aa30 | MOBILeditForensic.exe.c:757482 | FUN_14048aa30]
 * Reconstructed: qunlocking::OpTeeRpmb::~OpTeeRpmb
 *   (INFERRED — hủy QByteArray rawFrames@+0x100 của từng OpTeeRpmbFileEntry,
 *   giải phóng buffer aligned/unaligned và đặt {begin, end, capEnd} về nullptr)
 * Original unit: AndroidDecryptOpTeeRpmb.cpp
 * ============================================================================ */
void opTeeRpmbDestroy(OpTeeRpmbVector *self)
{
    if (self->begin != nullptr) {
        opTeeRpmbDestroyEntryRange(self->begin, self->end);
        const uint64_t capCount =
            static_cast<uint64_t>(self->capEnd - self->begin);
        freeRpmbEntryBuffer(self->begin, capCount);
        self->begin  = nullptr;
        self->end    = nullptr;
        self->capEnd = nullptr;
    }
}

/* ============================================================================
 * [VA: 0x14048ab00 | MOBILeditForensic.exe.c:757520 | FUN_14048ab00]
 * Reconstructed: qunlocking::opTeeRpmbThrowVectorTooLong
 *   (INFERRED — MSVC std::vector::_Xlength() helper ném "vector too long")
 * Original unit: AndroidDecryptOpTeeRpmb.cpp
 * ============================================================================ */
void opTeeRpmbThrowVectorTooLong(void)
{
    // WARNING: Subroutine does not return
    std::_Xlength_error("vector too long");
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] OpTeeRpmb::decryptFileFrames (VA: 0x14048ab20)
 * Original Unit : AndroidDecryptOpTeeRpmb.cpp
 * Source Line   : MOBILeditForensic.exe.c:757529
 * REA Evidence  : ev_cc9b792687650f1a6287322fe082ff3716ffff24f43ffa7403f5c45a7901e0df
 * Role          : OP-TEE RPMB secure storage AES-ECB FEK unwrapper & 256-byte (0x100) JEDEC frame ESSIV-CBC decryptor
 * ========================================================================== */
MsvcStdString *OpTeeRpmb_decryptFileFrames(const OpTeeRpmbFileEntry *fileEntry,
                                           MsvcStdString *outPlaintext,
                                           const MsvcStdString *sskOrTskKey)
{
    /* EVIDENCE: structs.h §5 OPTEE_RPMB_JEDEC_FRAME_BYTES (0x100) &
     *           structs.h §7 OpTeeRpmb_decryptFileFrames = FUN_14048ab20.
     * 1. Chép 16-byte encrypted FEK từ fat.fek (+0x10..+0x1F) sang MsvcStdString
     *    (cấp phát heap 0x20, size = 0x10, cap = 0x1F).
     * 2. Giải bọc FEK bằng AES-ECB decrypt: FUN_1405db000(mode=0, encryptedFek,
     *    16, sskOrTskKey, keyLen, unwrappedFek, 16, iv=0, pad=0).
     * 3. Lặp từng JEDEC frame 256 byte (offset += OPTEE_RPMB_JEDEC_FRAME_BYTES
     *    cho tới offset >= fat.dataSize):
     *      blockIndex = (uint16_t)((fat.startAddress + offset) >> 8);
     *      plainFrame = opTeeRpmbDecryptSingleFrame(rawFrames.mid(offset, 0x100),
     *                                               blockIndex, unwrappedFek);
     *    Nếu plainFrame rỗng → qWarning line 46 (0x2e) + trả chuỗi rỗng.
     *    Ngược lại nối plainFrame vào bộ đệm kết quả.
     * 4. Cắt/resize kết quả đúng bằng fat.dataSize và move sang outPlaintext. */
    MsvcStdString accPlain;
    msvcStringInitEmpty(&accPlain);

    MsvcStdString encryptedFek;
    memset(&encryptedFek, 0, sizeof(encryptedFek));
    encryptedFek.u.heap_ptr = static_cast<char *>(FUN_140e361a4(0x20));
    encryptedFek.size       = 0x10;
    encryptedFek.capacity   = 0x1F;
    memcpy(encryptedFek.u.heap_ptr, fileEntry->fat.fek, 0x10);
    encryptedFek.u.heap_ptr[0x10] = '\0';

    const char *wrapKeyPtr = msvcStringData(sskOrTskKey);
    const uint64_t wrapKeyLen = sskOrTskKey->size;

    MsvcStdString unwrappedFek;
    msvcStringInitEmpty(&unwrappedFek);
    FUN_14030e3d0(&unwrappedFek, 0x10, 0, 0x10, '\0');

    const uint64_t fekWritten = FUN_1405db000(
        0,
        encryptedFek.u.heap_ptr, 0x10,
        wrapKeyPtr, wrapKeyLen,
        msvcStringData(&unwrappedFek), unwrappedFek.size,
        nullptr, 0);
    FUN_1403d2fd0(&unwrappedFek, fekWritten, '\0');

    uint32_t dataSize = fileEntry->fat.dataSize;
    uint32_t offset   = 0;
    if (dataSize != 0) {
        do {
            const uint32_t absAddr = fileEntry->fat.startAddress + offset;
            const uint16_t blockIndex =
                static_cast<uint16_t>((absAddr >> 8) & 0xFFFFU);

            QByteArrayView frameSlice = fileEntry->rawFrames.mid(
                static_cast<int>(offset),
                static_cast<int>(OPTEE_RPMB_JEDEC_FRAME_BYTES));
            MsvcStdString frameStd = frameSlice.toStdString();

            MsvcStdString decryptedFrame;
            msvcStringInitEmpty(&decryptedFrame);
            opTeeRpmbDecryptSingleFrame(&decryptedFrame, &frameStd,
                                        blockIndex, &unwrappedFek);

            if (decryptedFrame.size == 0) {
                /* QMessageLogger — AndroidDecryptOpTeeRpmb.cpp:46 (0x2e), QtMsgType 2 */
                qWarning() << "Failed decrypting RPMB block at "
                           << QStringView::number(static_cast<uint64_t>(blockIndex));
                msvcStringInitEmpty(outPlaintext);
                freeMsvcStringHeap(&decryptedFrame);
                freeMsvcStringHeap(&unwrappedFek);
                freeMsvcStringHeap(&encryptedFek);
                freeMsvcStringHeap(&accPlain);
                return outPlaintext;
            }

            const char *chunkPtr = msvcStringData(&decryptedFrame);
            const uint64_t chunkLen = decryptedFrame.size;
            if (accPlain.capacity - accPlain.size < chunkLen) {
                FUN_140305a70(&accPlain, chunkLen, 0, chunkPtr, chunkLen);
            } else {
                char *dst = msvcStringData(&accPlain);
                const uint64_t oldLen = accPlain.size;
                accPlain.size = oldLen + chunkLen;
                memmove(dst + oldLen, chunkPtr, static_cast<size_t>(chunkLen));
                dst[oldLen + chunkLen] = '\0';
            }

            freeMsvcStringHeap(&decryptedFrame);
            offset += OPTEE_RPMB_JEDEC_FRAME_BYTES;
            dataSize = fileEntry->fat.dataSize;
        } while (offset < dataSize);
    }

    /* Resize kết quả cuối về đúng fat.dataSize (cắt phần đệm cuối frame 256B). */
    FUN_1403d2fd0(&accPlain, static_cast<uint64_t>(dataSize), '\0');

    *outPlaintext = accPlain;
    msvcStringInitEmpty(&accPlain);

    freeMsvcStringHeap(&unwrappedFek);
    freeMsvcStringHeap(&encryptedFek);
    freeMsvcStringHeap(&accPlain);
    return outPlaintext;
}

/* ============================================================================
 * [VA: 0x14048b150 | MOBILeditForensic.exe.c:757812 | FUN_14048b150]
 * Reconstructed: qunlocking::opTeeRpmbDeallocateEntries
 *   (INFERRED — std::allocator<OpTeeRpmbFileEntry>::deallocate(ptr, count)
 *   với stride phần tử 0x108 B và xử lý aligned header word tại ptr-8 khi
 *   count * 0x108 > 0xFFF)
 * Original unit: AndroidDecryptOpTeeRpmb.cpp
 * ============================================================================ */
void opTeeRpmbDeallocateEntries(undefined8 /*alloc*/,
                                OpTeeRpmbFileEntry *ptr,
                                int64_t count)
{
    freeRpmbEntryBuffer(ptr, static_cast<uint64_t>(count));
}

/* ============================================================================
 * [VA: 0x14048b1a0 | MOBILeditForensic.exe.c:757830 | FUN_14048b1a0]
 * Reconstructed: qunlocking::opTeeRpmbDecryptSingleFrame
 *   (INFERRED — giải mã một JEDEC frame 256 byte bằng AES-CBC không padding:
 *   tính 16-byte ESSIV từ (unwrappedFek, blockIndex) qua FUN_14048b550; nếu
 *   ESSIV rỗng → qWarning line 23 (0x17) "Failed computing essiv"; ngược lại
 *   gọi FUN_1405db000(mode=1, frameData, frameLen, fek, fekLen, out, len, iv,
 *   padding=0). Tham số frameByVal truyền by-value theo ABI MSVC x64 nên hàm
 *   tự hủy heap của frameByVal trước khi trả về)
 * Original unit: AndroidDecryptOpTeeRpmb.cpp (QMessageLogger line 0x17 = 23)
 * ============================================================================ */
MsvcStdString *opTeeRpmbDecryptSingleFrame(MsvcStdString *outPlain,
                                           MsvcStdString *frameByVal,
                                           uint16_t blockIndex,
                                           const MsvcStdString *unwrappedFek)
{
    MsvcStdString essiv;
    msvcStringInitEmpty(&essiv);
    opTeeRpmbComputeEssiv(&essiv, unwrappedFek, blockIndex);

    if (essiv.size == 0) {
        /* QMessageLogger — AndroidDecryptOpTeeRpmb.cpp:23 (0x17), QtMsgType 2 */
        qWarning() << "Failed computing essiv";
        msvcStringInitEmpty(outPlain);
        freeMsvcStringHeap(&essiv);
        freeMsvcStringHeap(frameByVal);
        return outPlain;
    }

    const char *ivPtr     = msvcStringData(&essiv);
    const char *fekPtr    = msvcStringData(unwrappedFek);
    const uint64_t fekLen = unwrappedFek->size;
    const char *inPtr     = msvcStringData(frameByVal);
    const uint64_t inLen  = frameByVal->size;

    msvcStringInitEmpty(outPlain);
    FUN_1403d2fd0(outPlain, inLen, '\0');

    const uint64_t written = FUN_1405db000(
        1,
        inPtr, inLen,
        fekPtr, fekLen,
        msvcStringData(outPlain), outPlain->size,
        ivPtr, 0);
    FUN_1403d2fd0(outPlain, written, '\0');

    freeMsvcStringHeap(&essiv);
    freeMsvcStringHeap(frameByVal);
    return outPlain;
}

/* ============================================================================
 * [VA: 0x14048b470 | MOBILeditForensic.exe.c:757952 | FUN_14048b470]
 * Reconstructed: qunlocking::opTeeRpmbAesEcbDecryptBlock
 *   (INFERRED — giải mã AES-ECB thô không IV/padding qua FUN_1405db000(mode=0);
 *   được gọi từ AndroidDecryptFuchsiaTee.cpp line 3823 để giải bọc khóa FEK
 *   của OP-TEE secure storage dirf.db / object file)
 * Original unit: AndroidDecryptOpTeeRpmb.cpp
 * ============================================================================ */
MsvcStdString *opTeeRpmbAesEcbDecryptBlock(MsvcStdString *outPlain,
                                           const MsvcStdString *ciphertext,
                                           const MsvcStdString *key)
{
    const char *keyPtr    = msvcStringData(key);
    const uint64_t keyLen = key->size;
    const char *inPtr     = msvcStringData(ciphertext);
    const uint64_t inLen  = ciphertext->size;

    msvcStringInitEmpty(outPlain);
    FUN_1403d2fd0(outPlain, inLen, '\0');

    const uint64_t written = FUN_1405db000(
        0,
        inPtr, inLen,
        keyPtr, keyLen,
        msvcStringData(outPlain), outPlain->size,
        nullptr, 0);
    FUN_1403d2fd0(outPlain, written, '\0');
    return outPlain;
}

/* ============================================================================
 * [VA: 0x14048b550 | MOBILeditForensic.exe.c:757988 | FUN_14048b550]
 * Reconstructed: qunlocking::opTeeRpmbComputeEssiv
 *   (INFERRED — tính 16-byte OP-TEE RPMB ESSIV theo đặc tả `tee_fs_essiv`:
 *     1. sha256Fek = SHA-256(fek)[0..16) (Ghidra: QByteArray::fromStdString(fek)
 *        → QCryptographicHash::hash(Sha256) → mid(0, 16) → toStdString).
 *     2. blockCounter[16] = { uint16_le(blockIndex), 0, ..., 0 } (16 byte).
 *     3. outIv = AES-128-ECB-Encrypt(key = sha256Fek, in = blockCounter) qua
 *        FUN_1405db950(mode=0, blockCounter, 16, sha256Fek, sha256Fek.size,
 *                      outIv, cap, iv=0, padding=0).)
 * Original unit: AndroidDecryptOpTeeRpmb.cpp
 * ============================================================================ */
MsvcStdString *opTeeRpmbComputeEssiv(MsvcStdString *outIv,
                                     const MsvcStdString *fek,
                                     uint16_t blockIndex)
{
    QByteArrayView fekBytes = QByteArrayView::fromStdString(*fek);
    QByteArrayView fekHash  = QCryptographicHash::hash(
        fekBytes, QCryptographicHash::Sha256);
    QByteArrayView essivKeySlice = fekHash.mid(0, 0x10);
    MsvcStdString  essivKey = essivKeySlice.toStdString();

    MsvcStdString paddedBlockIdx;
    memset(&paddedBlockIdx, 0, sizeof(paddedBlockIdx));
    paddedBlockIdx.u.heap_ptr = static_cast<char *>(FUN_140e361a4(0x20));
    paddedBlockIdx.size       = 0x10;
    paddedBlockIdx.capacity   = 0x1F;
    memset(paddedBlockIdx.u.heap_ptr, 0, 0x11);
    *reinterpret_cast<uint16_t *>(paddedBlockIdx.u.heap_ptr) = blockIndex;

    msvcStringInitEmpty(outIv);
    FUN_1403d2fd0(outIv, paddedBlockIdx.size + 0x10, '\0');

    const uint64_t written = FUN_1405db950(
        0,
        msvcStringData(&paddedBlockIdx), paddedBlockIdx.size,
        msvcStringData(&essivKey), essivKey.size,
        msvcStringData(outIv), outIv->size,
        nullptr, 0);
    FUN_1403d2fd0(outIv, written, '\0');

    freeMsvcStringHeap(&paddedBlockIdx);
    freeMsvcStringHeap(&essivKey);
    return outIv;
}

/* ============================================================================
 * [VA: 0x14048b770 | MOBILeditForensic.exe.c:758075 | FUN_14048b770]
 * Reconstructed: qunlocking::OpTeeRpmbFileEntry::getFilename
 *   (INFERRED — đọc chuỗi C NUL-terminated tại entry+0x20 (`fat.filename`) và
 *   dựng MsvcStdString trả qua sret `outFilename`)
 * Original unit: AndroidDecryptOpTeeRpmb.cpp
 * ============================================================================ */
MsvcStdString *opTeeRpmbEntryGetFilename(const OpTeeRpmbFileEntry *entry,
                                         MsvcStdString *outFilename)
{
    memset(outFilename, 0, sizeof(MsvcStdString));
    const size_t nameLen = strlen(entry->fat.filename);
    FUN_1400ff800(outFilename, entry->fat.filename, nameLen);
    return outFilename;
}

/* ============================================================================
 * [VA: 0x14048b7b0 | MOBILeditForensic.exe.c:758094 | FUN_14048b7b0]
 * Reconstructed: qunlocking::OpTeeRpmb::findFileByName
 *   (INFERRED — duyệt tuyến tính vector [begin, end) bước nhảy 0x108 byte, dựng
 *   MsvcStdString từ `entry->fat.filename` (+0x20) rồi so khớp độ dài + memcmp
 *   với `targetName`; khớp → trả con trỏ tới OpTeeRpmbFileEntry, không thấy →
 *   trả nullptr; được gọi tại AndroidDecryptFuchsiaTee.cpp line 2941)
 * Original unit: AndroidDecryptOpTeeRpmb.cpp
 * ============================================================================ */
const OpTeeRpmbFileEntry *opTeeRpmbFindFileByName(const OpTeeRpmbVector *self,
                                                  const MsvcStdString *targetName)
{
    for (const OpTeeRpmbFileEntry *it = self->begin; it != self->end; ++it) {
        MsvcStdString entryName;
        memset(&entryName, 0, sizeof(entryName));
        const size_t nameLen = strlen(it->fat.filename);
        FUN_1400ff800(&entryName, it->fat.filename, nameLen);

        bool matched = false;
        if (entryName.size == targetName->size) {
            matched = (entryName.size == 0) ||
                      (memcmp(msvcStringData(&entryName),
                              msvcStringData(targetName),
                              static_cast<size_t>(entryName.size)) == 0);
        }

        freeMsvcStringHeap(&entryName);
        if (matched) {
            return it;
        }
    }
    return nullptr;
}

/* ============================================================================
 * [VA: 0x14048b8f0 | MOBILeditForensic.exe.c:758170 | FUN_14048b8f0]
 * Reconstructed: qunlocking::OpTeeRpmb::parseFsImage
 *   (INFERRED — phân tích toàn bộ phân vùng OP-TEE RPMB Secure Storage:
 *     1. Xóa sạch các phần tử cũ trong vector `self`.
 *     2. Kiểm tra kích thước tối thiểu 0x80 byte (128B); thiếu → qWarning line 76.
 *     3. Kiểm tra magic uint32@+0x00 == 0x52504D42 ('RPMB'); sai → qWarning line 83.
 *     4. Kiểm tra fs_version uint32@+0x04 ∈ {2, 4} (`(ver - 2) & 0xFFFFFFFD == 0`);
 *        sai → qWarning line 88.
 *     5. Quét bảng FAT từ offset 0x200 theo bước 0x100 byte (mỗi FAT entry 256B):
 *        - Nếu `flags & 0x02` (LAST_ENTRY) → hoàn tất, trả true.
 *        - Tính số frame 256B = `(dataSize >> 8) + ((dataSize & 0xFF) != 0)`.
 *        - Cắt `rpmbImage.mid(startAddress, frameCount * 0x100)`; nếu số byte
 *          đọc được != `frameCount * 0x100` → qWarning line 110 + trả false.
 *        - Đẩy {fatEntry, rawFrames} vào vector `self`.
 *        - Nếu chạm cuối image mà chưa gặp LAST_ENTRY → qWarning line 94 + false.)
 * Original unit: AndroidDecryptOpTeeRpmb.cpp
 *   (5 QMessageLogger calls: lines 0x4c=76, 0x53=83, 0x58=88, 0x5e=94, 0x6e=110)
 * ============================================================================ */
bool opTeeRpmbParseFsImage(OpTeeRpmbVector *self, QByteArrayView *rpmbImage)
{
    QByteArrayView fileContentSlice;

    if (self->begin != self->end) {
        opTeeRpmbDestroyEntryRange(self->begin, self->end);
        self->end = self->begin;
    }

    if (static_cast<uint32_t>(rpmbImage->size()) < OPTEE_RPMB_HEADER_MIN_BYTES) {
        /* QMessageLogger — AndroidDecryptOpTeeRpmb.cpp:76 (0x4c), QtMsgType 2 */
        qWarning() << "Failed reading rpmb fs partition";
        return false;
    }

    const uint8_t *const rawBase =
        reinterpret_cast<const uint8_t *>(rpmbImage->data());
    uint32_t magic     = 0;
    uint32_t fsVersion = 0;
    memcpy(&magic,     rawBase + 0x00, sizeof(uint32_t));
    memcpy(&fsVersion, rawBase + 0x04, sizeof(uint32_t));
    /* Ghidra lines 14889–14906: chép thêm 0x70 byte phần thân header [0x10..0x80)
     * lên stack (reserved/metadata của struct rpmb_fs_partition). */
    uint8_t headerTail[0x70];
    memcpy(headerTail, rawBase + 0x10, sizeof(headerTail));

    if (magic != OPTEE_RPMB_FS_MAGIC) {
        /* QMessageLogger — AndroidDecryptOpTeeRpmb.cpp:83 (0x53), QtMsgType 2 */
        qWarning() << "Bad rpmb fs partition magic" << magic;
        return false;
    }

    if (((fsVersion - 2U) & 0xFFFFFFFDU) != 0U) {
        /* QMessageLogger — AndroidDecryptOpTeeRpmb.cpp:88 (0x58), QtMsgType 2 */
        qWarning() << "Unknown rpmb fs partition version " << fsVersion;
        return false;
    }

    uint64_t fatOffset = OPTEE_RPMB_FAT_START_OFFSET;
    if (static_cast<uint32_t>(rpmbImage->size()) > 0x2FFU) {
        do {
            const char *const entryPtr = rpmbImage->data() + fatOffset;
            OpTeeRpmbFatEntry fatEntry;
            memcpy(&fatEntry, entryPtr, sizeof(OpTeeRpmbFatEntry));

            if ((static_cast<uint8_t>(fatEntry.flags) &
                 OPTEE_RPMB_FAT_FLAG_LAST_ENTRY) != 0U) {
                return true;
            }

            const uint32_t fullBlocks = fatEntry.dataSize >> 8;
            const uint32_t blockCount =
                ((fatEntry.dataSize & 0xFFU) == 0U) ? fullBlocks : (fullBlocks + 1U);
            const uint32_t expectedBytes =
                blockCount * OPTEE_RPMB_JEDEC_FRAME_BYTES;

            fileContentSlice = rpmbImage->mid(
                static_cast<int>(fatEntry.startAddress),
                static_cast<int>(expectedBytes));

            if (static_cast<uint32_t>(fileContentSlice.size()) != expectedBytes) {
                /* QMessageLogger — AndroidDecryptOpTeeRpmb.cpp:110 (0x6e), QtMsgType 2 */
                qWarning() << "Failed reading rpmb file content";
                return false;
            }

            if (self->end == self->capEnd) {
                opTeeRpmbEmplaceReallocate(self, self->end,
                                           &fatEntry, &fileContentSlice);
            } else {
                opTeeRpmbConstructEntry(self, self->end,
                                        &fatEntry, &fileContentSlice);
                self->end += 1;
            }

            fatOffset = static_cast<uint64_t>(
                static_cast<uint32_t>(fatOffset) + OPTEE_RPMB_JEDEC_FRAME_BYTES);
        } while (fatOffset + OPTEE_RPMB_JEDEC_FRAME_BYTES <=
                 static_cast<uint64_t>(static_cast<int64_t>(rpmbImage->size())));
    }

    /* QMessageLogger — AndroidDecryptOpTeeRpmb.cpp:94 (0x5e), QtMsgType 2 */
    qWarning() << "RPMB FAT entry out of range";
    return false;
}

/* ============================================================================
 * [VA: 0x14048bc90 | MOBILeditForensic.exe.c:758354 | FUN_14048bc90]
 * Reconstructed: qunlocking::asn1KmKeyBlobGuardDtor
 *   (INFERRED — RAII scope-guard destructor giải phóng OpenSSL ASN.1
 *   `KM_KEY_BLOB` (`DAT_141cf5e40`) khi cờ active@+0x08 != 0; dùng bởi
 *   AndroidDecryptMdfppKeymaster.cpp ngay sau TU này tại 0x14048bf00/c670)
 * Original unit: AndroidDecryptOpTeeRpmb.cpp / ranh giới đầu MDFPP Keymaster
 * ============================================================================ */
void asn1KmKeyBlobGuardDtor(Asn1ScopedGuard *guard)
{
    if (guard->active != 0) {
        ASN1_item_free(*guard->valueSlot, &DAT_141cf5e40);
    }
}

/* ============================================================================
 * [VA: 0x14048bcc0 | MOBILeditForensic.exe.c:758365 | FUN_14048bcc0]
 * Reconstructed: qunlocking::asn1KmEkeyBlobGuardDtor
 *   (INFERRED — RAII scope-guard destructor giải phóng OpenSSL ASN.1
 *   `KM_EKEY_BLOB` (`DAT_141cf5e00`) khi cờ active@+0x08 != 0; dùng tại
 *   FUN_14048c010 trong AndroidDecryptMdfppKeymaster.cpp)
 * Original unit: AndroidDecryptOpTeeRpmb.cpp / ranh giới đầu MDFPP Keymaster
 * ============================================================================ */
void asn1KmEkeyBlobGuardDtor(Asn1ScopedGuard *guard)
{
    if (guard->active != 0) {
        ASN1_item_free(*guard->valueSlot, &DAT_141cf5e00);
    }
}

/* ============================================================================
 * [VA: 0x14048bcf0 | MOBILeditForensic.exe.c:758376 | FUN_14048bcf0]
 * Reconstructed: qunlocking::asn1KmRootOfTrustGuardDtor
 *   (INFERRED — RAII scope-guard destructor giải phóng OpenSSL ASN.1
 *   `KM_ROOT_OF_TRUST` (`DAT_141cf5e80`) khi cờ active@+0x08 != 0; dùng tại
 *   FUN_14048ce90 trong AndroidDecryptMdfppKeymaster.cpp)
 * Original unit: AndroidDecryptOpTeeRpmb.cpp / ranh giới đầu MDFPP Keymaster
 * ============================================================================ */
void asn1KmRootOfTrustGuardDtor(Asn1ScopedGuard *guard)
{
    if (guard->active != 0) {
        ASN1_item_free(*guard->valueSlot, &DAT_141cf5e80);
    }
}

/* ============================================================================
 * [VA: 0x14048bd20 | MOBILeditForensic.exe.c:758387 | FUN_14048bd20]
 * Reconstructed: qunlocking::optionalMsvcStringGuardDtor
 *   (INFERRED — destructor cho std::optional<std::string> / guard {MsvcStdString,
 *   bool engaged@+0x20}: khi engaged != 0 thì giải phóng heap string và reset
 *   về SSO rỗng)
 * Original unit: AndroidDecryptOpTeeRpmb.cpp / ranh giới đầu MDFPP Keymaster
 * ============================================================================ */
void optionalMsvcStringGuardDtor(OptionalMsvcStringGuard *optStr)
{
    if (optStr->engaged != 0) {
        freeMsvcStringHeap(&optStr->str);
    }
}

/* ============================================================================
 * [VA: 0x14048bdb0 | MOBILeditForensic.exe.c:758414 | FUN_14048bdb0]
 * Reconstructed: qunlocking::fourStringFamilyDtor
 *   (INFERRED — destructor giải phóng 4 trường MsvcStdString theo thứ tự ngược
 *   tại offset +0x68, +0x48, +0x28, +0x08 của struct 0x90 byte `MdfppEkeyBlob`
 *   {field0@+0x00, iv@+0x08, authTag@+0x28, uniqKdm@+0x48, ciphertext@+0x68,
 *   ok@+0x88}; dùng tại FUN_14048c010/c670 trong AndroidDecryptMdfppKeymaster.cpp)
 * Original unit: AndroidDecryptOpTeeRpmb.cpp / ranh giới đầu MDFPP Keymaster
 * ============================================================================ */
void fourStringFamilyDtor(FourStringFamilyPrefix *family)
{
    freeMsvcStringHeap(&family->s3);
    freeMsvcStringHeap(&family->s2);
    freeMsvcStringHeap(&family->s1);
    freeMsvcStringHeap(&family->s0);
}

} // namespace qunlocking
