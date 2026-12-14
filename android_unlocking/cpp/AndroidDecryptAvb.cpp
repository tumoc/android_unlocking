/*
 * AndroidDecryptAvb.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\AndroidDecryptAvb.cpp
 * Nguồn tái tạo: ../src/06_tee_optee_trusty_rpmb_avb.c (6/256 hàm, VA markers
 *   #66..#71: 0x14047b900..0x14047cce0; 250 hàm còn lại thuộc
 *   AndroidDecryptTrustlet / AndroidDecryptFuchsiaTee /
 *   AndroidDecryptTrustyKeymaster / AndroidDecryptOpTeeRpmb).
 * Subsystem: Android Verified Boot (libavb port) — cấp phát bộ nhớ, kiểm tra
 *   tràn số học 64-bit, chuyển đổi endianness header vbmeta "AVB0" (256 byte),
 *   xác thực bố cục các block xác thực / dữ liệu phụ để trích xuất Root-of-Trust
 *   OEM public key, và giải tuần tự hóa AvbRSAPublicKeyHeader (2048/4096-bit).
 * Style: xem STYLE_GUIDE.md.
 *
 * Mã QtMsgType trong các literal QMessageLogger: 2 = qWarning (toàn bộ 17 lời
 *   gọi tại đây, kèm tiền tố "AVB: " và QString::asprintf("<msg>\n")).
 * Bằng chứng layout: chuẩn AOSP external/avb/libavb (avb_vbmeta_image.c,
 *   avb_rsa.c, avb_util.c, avb_sysdeps_posix.c) đối chiếu 1:1 với offset trong
 *   Ghidra pseudocode + call site trong AndroidDecryptPlatform.cpp
 *   (readOemPubkeyFromVbmeta → FUN_14047c3e0; getRot → FUN_14047cce0).
 */

#include "../include/android_unlocking_structs.h"
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

namespace qunlocking {

/* ============================================================================
 * Hằng số & cấu trúc libavb — INFERRED từ offset Ghidra + chuẩn AOSP libavb
 * ============================================================================ */

/* Kích thước cố định của AvbVBMetaImageHeader trên đĩa (256 byte). */
static constexpr size_t kAvbVbmetaImageHeaderBytes = 0x100;

/* Phiên bản định dạng vbmeta được bản libavb nhúng hỗ trợ (AVB 1.0..1.3). */
static constexpr uint32_t kAvbVersionMajor = 1;
static constexpr uint32_t kAvbVersionMinorMax = 3;

/* Độ dài chuỗi release_string có NUL kết thúc trong header (+0x80..+0xAF). */
static constexpr size_t kAvbReleaseStringBytes = 48;

/* Mã kết quả AvbVBMetaVerifyResult trả về từ avbVbmetaImageVerify (FUN_14047c3e0). */
enum AvbVbmetaVerifyResult : uint32_t {
    AVB_VBMETA_VERIFY_RESULT_OK = 0,
    AVB_VBMETA_VERIFY_RESULT_OK_NOT_SIGNED = 1,
    AVB_VBMETA_VERIFY_RESULT_INVALID_VBMETA_HEADER = 2,
    AVB_VBMETA_VERIFY_RESULT_UNSUPPORTED_VERSION = 3,
    AVB_VBMETA_VERIFY_RESULT_HASH_MISMATCH = 4,
    AVB_VBMETA_VERIFY_RESULT_SIGNATURE_MISMATCH = 5
};

/* AvbVBMetaImageHeader (0x100 = 256 byte) — khớp từng trường byte-swap trong
 * FUN_14047bc20 và các biến stack local_138..local_89 trong FUN_14047c3e0:
 *   local_138       (+0x00) magic[4] + required_libavb_version_major (local_138._4_4_)
 *   local_130       (+0x08) required_libavb_version_minor
 *   local_12c       (+0x0C) authentication_data_block_size
 *   local_124       (+0x14) auxiliary_data_block_size
 *   (+0x1C)                 algorithm_type
 *   local_118/+110  (+0x20/+0x28) hash_offset / hash_size
 *   local_108/+100  (+0x30/+0x38) signature_offset / signature_size
 *   local_f8/+f0    (+0x40/+0x48) public_key_offset / public_key_size
 *   local_e8/+e0    (+0x50/+0x58) public_key_metadata_offset / public_key_metadata_size
 *   (+0x60/+0x68)                 descriptors_offset / descriptors_size
 *   (+0x70)                       rollback_index
 *   (+0x78)                       flags
 *   (+0x7C)                       rollback_index_location
 *   (+0x80..+0xAF)                release_string[48] — local_89 = byte[47] (+0xAF)
 *   (+0xB0..+0xFF)                reserved[80] */
#pragma pack(push, 1)
struct AvbVbmetaImageHeader {
    uint8_t  magic[4];                          /* +0x00: "AVB0" */
    uint32_t requiredLibavbVersionMajor;        /* +0x04 */
    uint32_t requiredLibavbVersionMinor;        /* +0x08 */
    uint64_t authenticationDataBlockSize;       /* +0x0C */
    uint64_t auxiliaryDataBlockSize;            /* +0x14 */
    uint32_t algorithmType;                     /* +0x1C */
    uint64_t hashOffset;                        /* +0x20 */
    uint64_t hashSize;                          /* +0x28 */
    uint64_t signatureOffset;                   /* +0x30 */
    uint64_t signatureSize;                     /* +0x38 */
    uint64_t publicKeyOffset;                   /* +0x40 */
    uint64_t publicKeySize;                     /* +0x48 */
    uint64_t publicKeyMetadataOffset;           /* +0x50 */
    uint64_t publicKeyMetadataSize;             /* +0x58 */
    uint64_t descriptorsOffset;                 /* +0x60 */
    uint64_t descriptorsSize;                   /* +0x68 */
    uint64_t rollbackIndex;                     /* +0x70 */
    uint32_t flags;                             /* +0x78 */
    uint32_t rollbackIndexLocation;             /* +0x7C */
    char     releaseString[kAvbReleaseStringBytes]; /* +0x80..+0xAF */
    uint8_t  reserved[80];                      /* +0xB0..+0xFF */
};

/* Header nhị phân trên đĩa của khóa công khai RSA trong AVB auxiliary block
 * (big-endian): 32-bit key_num_bits (2048 hoặc 4096), 32-bit n0inv, tiếp theo
 * là mảng modulus n[] và Montgomery R^2 mod n rr[] ở dạng big-endian. */
struct AvbRsaPublicKeyBinaryHeader {
    uint32_t keyNumBitsBe;   /* +0x00 */
    uint32_t n0invBe;        /* +0x04 */
};
#pragma pack(pop)

/* Cấu trúc IAvbKey (parsed RSA public key) cấp phát trên heap bởi FUN_14047cce0
 * (0x18 byte header + 2 * len uint32_t limbs nối tiếp ngay sau header; được
 * giải phóng bằng free() tại CAndroidDecryptPlatform::releaseParsedKeyBits):
 *   +0x00 len    (uint32_t: số limb 32-bit = key_num_bits / 32)
 *   +0x04 n0inv  (uint32_t: -1 / n[0] mod 2^32)
 *   +0x08 n      (uint32_t*: trỏ tới byte +0x18 của cùng khối malloc)
 *   +0x10 rr     (uint32_t*: trỏ tới n + len) */
struct AvbParsedRsaPublicKey {
    uint32_t  len;     /* +0x00 */
    uint32_t  n0inv;   /* +0x04 */
    uint32_t *n;       /* +0x08 */
    uint32_t *rr;      /* +0x10 */
};

namespace {

/* Helper đảo thứ tự byte 32-bit, khớp biểu thức Ghidra:
 * ((u >> 8 & 0xff | (u & 0xff) << 8) << 8 | u >> 0x10 & 0xff) << 8 | u >> 0x18 */
inline uint32_t bswap32(uint32_t u)
{
    return ((((u >> 8) & 0xFFU) | ((u & 0xFFU) << 8)) << 16) |
           (((u >> 16) & 0xFFU) << 8) |
           (u >> 24);
}

/* Helper đảo thứ tự byte 64-bit, khớp chuỗi shift-or 8 byte trong Ghidra. */
inline uint64_t bswap64(uint64_t u)
{
    return (((((((((u >> 8) & 0xFFULL) | ((u & 0xFFULL) << 8)) << 8 |
                 ((u >> 16) & 0xFFULL)) << 8 |
                ((u >> 24) & 0xFFULL)) << 8 |
               ((u >> 32) & 0xFFULL)) << 8 |
              ((u >> 40) & 0xFFULL)) << 8 |
             ((u >> 48) & 0xFFULL)) << 8) |
           (u >> 56);
}

} // namespace

/* Khai báo trước để avbSafeAdd (FUN_14047ba90) gọi avbSafeAddTo (FUN_14047bac0). */
bool avbSafeAddTo(uint64_t *value, uint64_t valueToAdd);

/* [VA: 0x14047b900 | MOBILeditForensic.exe.c:747321 | FUN_14047b900]
 * Reconstructed: qunlocking::avbMalloc
 *   (INFERRED name — tương ứng avb_malloc / avb_malloc_ trong libavb)
 * Original unit: AndroidDecryptAvb.cpp  (QMessageLogger line 0x79 = 121)
 * Ghidra: gọi malloc(size); nếu trả nullptr thì khởi tạo lazy logger tĩnh
 *   (DAT_143676a10 dưới CRITICAL_SECTION DAT_143676a68) rồi ghi cảnh báo
 *   "AVB: " + QString::asprintf("Failed to allocate memory.\n") và trả nullptr.
 */
void *avbMalloc(size_t size)
{
    void *mem = malloc(size);
    if (mem == nullptr) {
        /* QMessageLogger — AndroidDecryptAvb.cpp:121 (0x79), QtMsgType 2 */
        qWarning() << "AVB: " << QString::asprintf("Failed to allocate memory.\n");
        return nullptr;
    }
    return mem;
}

/* [VA: 0x14047ba90 | MOBILeditForensic.exe.c:747364 | FUN_14047ba90]
 * Reconstructed: qunlocking::avbSafeAdd
 *   (INFERRED name — tương ứng avb_safe_add trong libavb avb_util.c; lưu ý
 *    Ghidra khai báo void vì caller không dùng hoặc RAX từ tail/call FUN_14047bac0
 *    mang giá trị bool trong AL)
 * Original unit: AndroidDecryptAvb.cpp  (cùng dải VA giữa FUN_14047b900 và FUN_14047bac0)
 * Ghidra: nếu outResult == nullptr thì trỏ vào biến dummy trên stack; gán
 *   *target = a rồi ủy quyền sang FUN_14047bac0(target, b).
 */
bool avbSafeAdd(uint64_t *outResult, uint64_t a, uint64_t b)
{
    uint64_t dummy = 0;
    uint64_t *target = (outResult != nullptr) ? outResult : &dummy;
    *target = a;
    return avbSafeAddTo(target, b);
}

/* [VA: 0x14047bac0 | MOBILeditForensic.exe.c:747381 | FUN_14047bac0]
 * Reconstructed: qunlocking::avbSafeAddTo
 *   (INFERRED name — tương ứng avb_safe_add_to trong libavb avb_util.c)
 * Original unit: AndroidDecryptAvb.cpp  (QMessageLogger line 0x66 = 102)
 * Ghidra: cộng tại chỗ `*value += valueToAdd`; nếu tổng mới nhỏ hơn giá trị cũ
 *   (tràn số nguyên không dấu 64-bit) thì log cảnh báo dòng 0x66 và trả false
 *   (`uVar4 & 0xffffffffffffff00`), ngược lại trả true (`CONCAT71(..., 1)`).
 */
bool avbSafeAddTo(uint64_t *value, uint64_t valueToAdd)
{
    const uint64_t original = *value;
    const uint64_t sum = original + valueToAdd;
    *value = sum;
    if (sum < original) {
        /* QMessageLogger — AndroidDecryptAvb.cpp:102 (0x66), QtMsgType 2 */
        qWarning() << "AVB: " << QString::asprintf("Overflow when adding values.\n");
        return false;
    }
    return true;
}

/* [VA: 0x14047bc20 | MOBILeditForensic.exe.c:747429 | FUN_14047bc20]
 * Reconstructed: qunlocking::avbVbmetaImageHeaderToHostByteOrder
 *   (INFERRED name — tương ứng avb_vbmeta_image_header_to_host_byte_order
 *    trong libavb avb_vbmeta_image.c)
 * Original unit: AndroidDecryptAvb.cpp  (helper nội bộ được gọi bởi FUN_14047c3e0)
 * Ghidra: chép 256 byte (2 vòng x 16 qword) từ src sang dest, sau đó đảo byte
 *   big-endian → little-endian cho toàn bộ 18 trường số nguyên 32-bit / 64-bit
 *   tại các offset +0x04, +0x08, +0x0C, +0x14, +0x1C, +0x20..+0x70, +0x78, +0x7C
 *   (giữ nguyên magic[4], release_string[48] và reserved[80]).
 */
void avbVbmetaImageHeaderToHostByteOrder(const AvbVbmetaImageHeader *src,
                                         AvbVbmetaImageHeader *dest)
{
    memcpy(dest, src, sizeof(AvbVbmetaImageHeader));

    dest->requiredLibavbVersionMajor = bswap32(dest->requiredLibavbVersionMajor); /* +0x04 */
    dest->requiredLibavbVersionMinor = bswap32(dest->requiredLibavbVersionMinor); /* +0x08 */
    dest->authenticationDataBlockSize = bswap64(dest->authenticationDataBlockSize); /* +0x0C */
    dest->auxiliaryDataBlockSize = bswap64(dest->auxiliaryDataBlockSize);         /* +0x14 */
    dest->algorithmType = bswap32(dest->algorithmType);                           /* +0x1C */

    dest->hashOffset = bswap64(dest->hashOffset);                                 /* +0x20 */
    dest->hashSize = bswap64(dest->hashSize);                                     /* +0x28 */
    dest->signatureOffset = bswap64(dest->signatureOffset);                       /* +0x30 */
    dest->signatureSize = bswap64(dest->signatureSize);                           /* +0x38 */
    dest->publicKeyOffset = bswap64(dest->publicKeyOffset);                       /* +0x40 */
    dest->publicKeySize = bswap64(dest->publicKeySize);                           /* +0x48 */
    dest->publicKeyMetadataOffset = bswap64(dest->publicKeyMetadataOffset);       /* +0x50 */
    dest->publicKeyMetadataSize = bswap64(dest->publicKeyMetadataSize);           /* +0x58 */
    dest->descriptorsOffset = bswap64(dest->descriptorsOffset);                   /* +0x60 */
    dest->descriptorsSize = bswap64(dest->descriptorsSize);                       /* +0x68 */
    dest->rollbackIndex = bswap64(dest->rollbackIndex);                           /* +0x70 */

    dest->flags = bswap32(dest->flags);                                           /* +0x78 */
    dest->rollbackIndexLocation = bswap32(dest->rollbackIndexLocation);           /* +0x7C */
}

/* [VA: 0x14047c3e0 | MOBILeditForensic.exe.c:747545 | FUN_14047c3e0]
 * Reconstructed: qunlocking::avbVbmetaImageVerifyAndExtractPublicKey
 *   (INFERRED name — bản rút gọn của avb_vbmeta_image_verify trong libavb
 *    avb_vbmeta_image.c: xác thực toàn bộ header + ranh giới các block và xuất
 *    con trỏ/kích thước OEM public key trong auxiliary block để trích ROT,
 *    bỏ bước tính SHA256/SHA512 & RSA verify trên payload)
 * Original unit: AndroidDecryptAvb.cpp  (12 QMessageLogger qWarning tại các dòng:
 *   0x14b=331, 0x151=337, 0x15d=349, 0x164=356, 0x16b=363, 0x173=371,
 *   0x177=375, 0x17e=382, 0x186=390, 0x18c=396, 0x194=404, 0x1a0=416)
 * Ghidra:
 *   1. Xóa *outPublicKeyData = nullptr, *outPublicKeySize = 0 (nếu khác null).
 *   2. length < 0x100 → log 331, trả INVALID_VBMETA_HEADER (2).
 *   3. Magic "AVB0" (kiểm tra [1]=='V', [2]=='B', [3]=='0', [0]=='A') sai →
 *      log 337, trả 2.
 *   4. Byte-swap header qua FUN_14047bc20; major != 1 || minor > 3 →
 *      log 349, trả UNSUPPORTED_VERSION (3).
 *   5. releaseString[47] (+0xAF, local_89) != '\0' → log 356, trả 2.
 *   6. (authBlockSize & 0x3F) != 0 || (auxBlockSize & 0x3F) != 0 →
 *      log 363, trả 2.
 *   7. Cộng an toàn 0x100 + authBlockSize + auxBlockSize (2 lần FUN_14047bac0):
 *      tràn → log 371, trả 2; lớn hơn length → log 375, trả 2.
 *   8. Cộng an toàn (uintptr_t)data + length: tràn địa chỉ → log 382, trả 2.
 *   9. hashOffset + hashSize tràn hoặc > authBlockSize → log 390, trả 2.
 *  10. signatureOffset + signatureSize tràn hoặc > authBlockSize → log 396, trả 2.
 *  11. publicKeyOffset + publicKeySize tràn hoặc > auxBlockSize → log 404, trả 2.
 *  12. Nếu publicKeyMetadataSize != 0: publicKeyMetadataOffset + Size tràn hoặc
 *      > auxBlockSize → log 416, trả 2.
 *  13. Nếu publicKeySize != 0: xuất *outPublicKeyData = data + 0x100 +
 *      authBlockSize + publicKeyOffset, *outPublicKeySize = publicKeySize.
 *  14. Trả AVB_VBMETA_VERIFY_RESULT_OK (0).
 */
AvbVbmetaVerifyResult avbVbmetaImageVerifyAndExtractPublicKey(
    const uint8_t *data,
    size_t length,
    const uint8_t **outPublicKeyData,
    size_t *outPublicKeySize)
{
    if (outPublicKeyData != nullptr) {
        *outPublicKeyData = nullptr;
    }
    if (outPublicKeySize != nullptr) {
        *outPublicKeySize = 0;
    }

    /* Đảm bảo buffer đủ chứa AvbVBMetaImageHeader (0x100 byte). */
    if (length < kAvbVbmetaImageHeaderBytes) {
        /* QMessageLogger — AndroidDecryptAvb.cpp:331 (0x14b), QtMsgType 2 */
        qWarning() << "AVB: "
                   << QString::asprintf("Length is smaller than header.\n");
        return AVB_VBMETA_VERIFY_RESULT_INVALID_VBMETA_HEADER;
    }

    /* Kiểm tra magic "AVB0" theo đúng thứ tự so sánh của Ghidra. */
    if (!(data[1] == 'V' && data[2] == 'B' && data[3] == '0' && data[0] == 'A')) {
        /* QMessageLogger — AndroidDecryptAvb.cpp:337 (0x151), QtMsgType 2 */
        qWarning() << "AVB: " << QString::asprintf("Magic is incorrect.\n");
        return AVB_VBMETA_VERIFY_RESULT_INVALID_VBMETA_HEADER;
    }

    AvbVbmetaImageHeader header;
    avbVbmetaImageHeaderToHostByteOrder(
        reinterpret_cast<const AvbVbmetaImageHeader *>(data), &header);

    /* Kiểm tra required_libavb_version_major == 1 và minor <= 3. */
    if (header.requiredLibavbVersionMajor != kAvbVersionMajor ||
        header.requiredLibavbVersionMinor > kAvbVersionMinorMax) {
        /* QMessageLogger — AndroidDecryptAvb.cpp:349 (0x15d), QtMsgType 2 */
        qWarning() << "AVB: "
                   << QString::asprintf(
                          "Mismatch between image version and libavb version.\n");
        return AVB_VBMETA_VERIFY_RESULT_UNSUPPORTED_VERSION;
    }

    /* Byte cuối của release_string (48 byte) bắt buộc là NUL. */
    if (header.releaseString[kAvbReleaseStringBytes - 1] != '\0') {
        /* QMessageLogger — AndroidDecryptAvb.cpp:356 (0x164), QtMsgType 2 */
        qWarning() << "AVB: "
                   << QString::asprintf(
                          "Release string does not end with a NUL byte.\n");
        return AVB_VBMETA_VERIFY_RESULT_INVALID_VBMETA_HEADER;
    }

    /* Kích thước hai block dữ liệu phải là bội số của 64 byte. */
    if ((header.authenticationDataBlockSize & 0x3FULL) != 0 ||
        (header.auxiliaryDataBlockSize & 0x3FULL) != 0) {
        /* QMessageLogger — AndroidDecryptAvb.cpp:363 (0x16b), QtMsgType 2 */
        qWarning() << "AVB: "
                   << QString::asprintf("Block size is not a multiple of 64.\n");
        return AVB_VBMETA_VERIFY_RESULT_INVALID_VBMETA_HEADER;
    }

    /* Tổng kích thước header + authentication block + auxiliary block. */
    uint64_t totalSize = kAvbVbmetaImageHeaderBytes;
    if (!avbSafeAddTo(&totalSize, header.authenticationDataBlockSize) ||
        !avbSafeAddTo(&totalSize, header.auxiliaryDataBlockSize)) {
        /* QMessageLogger — AndroidDecryptAvb.cpp:371 (0x173), QtMsgType 2 */
        qWarning() << "AVB: "
                   << QString::asprintf(
                          "Overflow while computing size of boot image.\n");
        return AVB_VBMETA_VERIFY_RESULT_INVALID_VBMETA_HEADER;
    }

    if (length < totalSize) {
        /* QMessageLogger — AndroidDecryptAvb.cpp:375 (0x177), QtMsgType 2 */
        qWarning() << "AVB: "
                   << QString::asprintf(
                          "Block sizes add up to more than given length.\n");
        return AVB_VBMETA_VERIFY_RESULT_INVALID_VBMETA_HEADER;
    }

    /* Đảm bảo con trỏ vùng nhớ data + length không tràn không gian địa chỉ. */
    uint64_t dataEndAddr = static_cast<uint64_t>(reinterpret_cast<uintptr_t>(data));
    if (!avbSafeAddTo(&dataEndAddr, static_cast<uint64_t>(length))) {
        /* QMessageLogger — AndroidDecryptAvb.cpp:382 (0x17e), QtMsgType 2 */
        qWarning() << "AVB: "
                   << QString::asprintf(
                          "Boot image location and length mismatch.\n");
        return AVB_VBMETA_VERIFY_RESULT_INVALID_VBMETA_HEADER;
    }

    /* Hash phải nằm trọn trong authentication data block. */
    uint64_t hashEnd = header.hashOffset;
    if (!avbSafeAddTo(&hashEnd, header.hashSize) ||
        hashEnd > header.authenticationDataBlockSize) {
        /* QMessageLogger — AndroidDecryptAvb.cpp:390 (0x186), QtMsgType 2 */
        qWarning() << "AVB: "
                   << QString::asprintf("Hash is not entirely in its block.\n");
        return AVB_VBMETA_VERIFY_RESULT_INVALID_VBMETA_HEADER;
    }

    /* Signature phải nằm trọn trong authentication data block. */
    uint64_t signatureEnd = header.signatureOffset;
    if (!avbSafeAddTo(&signatureEnd, header.signatureSize) ||
        signatureEnd > header.authenticationDataBlockSize) {
        /* QMessageLogger — AndroidDecryptAvb.cpp:396 (0x18c), QtMsgType 2 */
        qWarning() << "AVB: "
                   << QString::asprintf(
                          "Signature is not entirely in its block.\n");
        return AVB_VBMETA_VERIFY_RESULT_INVALID_VBMETA_HEADER;
    }

    /* Public key phải nằm trọn trong auxiliary data block. */
    uint64_t publicKeyEnd = header.publicKeyOffset;
    if (!avbSafeAddTo(&publicKeyEnd, header.publicKeySize) ||
        publicKeyEnd > header.auxiliaryDataBlockSize) {
        /* QMessageLogger — AndroidDecryptAvb.cpp:404 (0x194), QtMsgType 2 */
        qWarning() << "AVB: "
                   << QString::asprintf(
                          "Public key is not entirely in its block.\n");
        return AVB_VBMETA_VERIFY_RESULT_INVALID_VBMETA_HEADER;
    }

    /* Nếu có public key metadata, vùng đó cũng phải nằm trọn trong auxiliary block. */
    if (header.publicKeyMetadataSize != 0) {
        uint64_t metadataEnd = header.publicKeyMetadataOffset;
        if (!avbSafeAddTo(&metadataEnd, header.publicKeyMetadataSize) ||
            metadataEnd > header.auxiliaryDataBlockSize) {
            /* QMessageLogger — AndroidDecryptAvb.cpp:416 (0x1a0), QtMsgType 2 */
            qWarning() << "AVB: "
                       << QString::asprintf(
                              "Public key metadata is not entirely in its block.\n");
            return AVB_VBMETA_VERIFY_RESULT_INVALID_VBMETA_HEADER;
        }
    }

    /* Xuất con trỏ & độ dài khóa công khai trong auxiliary block (ngay sau
     * header 0x100 byte và authentication block). */
    if (header.publicKeySize != 0) {
        if (outPublicKeyData != nullptr) {
            *outPublicKeyData = data + kAvbVbmetaImageHeaderBytes +
                                header.authenticationDataBlockSize +
                                header.publicKeyOffset;
        }
        if (outPublicKeySize != nullptr) {
            *outPublicKeySize = static_cast<size_t>(header.publicKeySize);
        }
    }

    return AVB_VBMETA_VERIFY_RESULT_OK;
}

/* [VA: 0x14047cce0 | MOBILeditForensic.exe.c:747807 | FUN_14047cce0]
 * Reconstructed: qunlocking::avbParseRsaPublicKey
 *   (INFERRED name — tương ứng iavb_parse_key_data trong libavb avb_rsa.c;
 *    được gọi bởi CAndroidDecryptPlatform::getRot cho MediaTek ROT bitstring)
 * Original unit: AndroidDecryptAvb.cpp  (3 QMessageLogger qWarning:
 *   0x272=626 "Unexpected key length.\n",
 *   0x278=632 "Key does not match expected length.\n",
 *   0x79=121  "Failed to allocate memory.\n" — inline từ avbMalloc)
 * Ghidra:
 *   1. Đọc 8 byte đầu (AvbRsaPublicKeyBinaryHeader): đảo byte keyNumBits và n0inv.
 *   2. Chỉ chấp nhận keyNumBits == 2048 (0x800), 4096 (0x1000) hoặc 8192 (0x2000)
 *      theo đúng biểu thức bit của MSVC: `(uVar14 == 0x800) || ((uVar14 - 0x1000 & 0xffffefff) == 0)`;
 *      sai → log 626.
 *   3. `nAndRrBytes = ((keyNumBits & 0x7fffffff) >> 2)` = `2 * (keyNumBits / 8)`;
 *      kiểm tra `length == nAndRrBytes + 8` (8B header + n + rr); sai → log 632.
 *   4. Cấp phát `malloc(nAndRrBytes + 0x18)` (inline avbMalloc: thất bại → log 121).
 *   5. Điền `parsed->len = keyNumBits >> 5` (số limb 32-bit), `parsed->n0inv`,
 *      `parsed->n = (uint32_t*)(parsed + 1)` (+0x18), `parsed->rr = parsed->n + len`.
 *   6. Đảo thứ tự limb từ big-endian (limb cuối trước) sang mảng little-endian
 *      limb + bswap32 từng từ 32-bit cho cả `n` (offset +8) và `rr`
 *      (offset `8 + (keyNumBits >> 3)`).
 */
AvbParsedRsaPublicKey *avbParseRsaPublicKey(const uint8_t *data, size_t length)
{
    const AvbRsaPublicKeyBinaryHeader *rawHeader =
        reinterpret_cast<const AvbRsaPublicKeyBinaryHeader *>(data);
    const uint32_t keyNumBits = bswap32(rawHeader->keyNumBitsBe);
    const uint32_t n0inv = bswap32(rawHeader->n0invBe);

    /* Chấp nhận RSA-2048 (0x800), RSA-4096 (0x1000) và RSA-8192 (0x2000) —
     * khớp chính xác phép kiểm tra bit của MSVC trong Ghidra:
     * `(uVar14 == 0x800) || ((uVar14 - 0x1000 & 0xffffefff) == 0)`. */
    if (keyNumBits != 0x800U && ((keyNumBits - 0x1000U) & 0xFFFFEFFFU) != 0U) {
        /* QMessageLogger — AndroidDecryptAvb.cpp:626 (0x272), QtMsgType 2 */
        qWarning() << "AVB: " << QString::asprintf("Unexpected key length.\n");
        return nullptr;
    }

    /* Tổng số byte của hai mảng limb n và rr: 2 * (keyNumBits / 8) = keyNumBits / 4
     * (Ghidra xóa bit 31 của keyNumBits trước khi dịch phải 2). */
    const size_t nAndRrBytes = static_cast<size_t>((keyNumBits & 0x7FFFFFFFU) >> 2);
    if (length != nAndRrBytes + sizeof(AvbRsaPublicKeyBinaryHeader)) {
        /* QMessageLogger — AndroidDecryptAvb.cpp:632 (0x278), QtMsgType 2 */
        qWarning() << "AVB: "
                   << QString::asprintf("Key does not match expected length.\n");
        return nullptr;
    }

    /* Cấp phát khối liền mạch: sizeof(AvbParsedRsaPublicKey) (0x18) + n[] + rr[]
     * (inline từ avbMalloc tại dòng nguồn 0x79 = 121). */
    AvbParsedRsaPublicKey *key = static_cast<AvbParsedRsaPublicKey *>(
        malloc(sizeof(AvbParsedRsaPublicKey) + nAndRrBytes));
    if (key == nullptr) {
        /* QMessageLogger — AndroidDecryptAvb.cpp:121 (0x79), QtMsgType 2 */
        qWarning() << "AVB: " << QString::asprintf("Failed to allocate memory.\n");
        return nullptr;
    }

    const uint32_t numWords = keyNumBits >> 5;
    const size_t modulusBytes = static_cast<size_t>(keyNumBits >> 3);
    uint32_t *limbsBase = reinterpret_cast<uint32_t *>(key + 1);

    key->len = numWords;
    key->n0inv = n0inv;
    key->n = limbsBase;
    key->rr = limbsBase + numWords;

    const uint8_t *nSrc = data + sizeof(AvbRsaPublicKeyBinaryHeader);
    const uint8_t *rrSrc = nSrc + modulusBytes;

    for (uint32_t i = 0; i < numWords; ++i) {
        const size_t revWordOffset = static_cast<size_t>(numWords - i - 1U) * sizeof(uint32_t);
        const uint32_t rawNWord =
            *reinterpret_cast<const uint32_t *>(nSrc + revWordOffset);
        key->n[i] = bswap32(rawNWord);

        const uint32_t rawRrWord =
            *reinterpret_cast<const uint32_t *>(rrSrc + revWordOffset);
        key->rr[i] = bswap32(rawRrWord);
    }

    return key;
}

} // namespace qunlocking
