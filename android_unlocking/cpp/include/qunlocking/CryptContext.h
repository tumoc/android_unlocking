/*
 * CryptContext.h
 * Reconstructed C++ class declarations cho họ 8 biến thể Linux fscrypt
 * CryptContext (Ext4 / F2FS / Samsung Ext4+F2FS / Huawei FBE2 / v2 HKDF-SHA512).
 * Derived via REA (rea-agents@6.7.0 + Ghidra 12.1.4) từ MOBILeditForensic.exe
 * (v9.8.0.34378) — bằng chứng layout: ../include/android_unlocking_structs.h
 * §4 (EFscryptContextVariant, SHuaweiFscryptContextFields) + §7 (aliases) +
 * vftable symbols trong FUN_140492de0 (anonymous namespace
 * filesystem_library::_anon_04AE075A::CCryptContext*).
 *
 * Original unit: qme\src\qunlocking\CryptContext.cpp
 */
#ifndef MOBILEDIT_QUNLOCKING_CRYPTCONTEXT_H
#define MOBILEDIT_QUNLOCKING_CRYPTCONTEXT_H

#include <stdint.h>
#include <string.h>
#include "../../include/android_unlocking_structs.h"

namespace qunlocking {

/* ============================================================================
 * Element 16-byte của "algorithm descriptor vector" (MsvcStdVectorBytes
 * begin=end=cap_end=block+16 trong các FUN vector factory):
 *   +0x00 uint32 a   (param_4 hoặc 0)
 *   +0x04 uint32 b   (*(uint32*)(this + 0x58/0x60) hoặc field tương tự)
 *   +0x08..+0x0F pad (Ghidra không ghi)
 * ============================================================================ */
struct FscryptDescriptorElement {
    uint32_t field0;   /* +0x00 */
    uint32_t field4;   /* +0x04 */
    uint32_t pad8;     /* +0x08 */
    uint32_t pad12;   /* +0x0C */
};

/* ============================================================================
 * CCryptContextGenericBase — lớp gốc của họ CCryptContext*.
 *
 * Layout chung (mọi biến thể đều khởi tạo như nhau trong FUN_140492de0):
 *   +0x00  const void *vftable      (Ghidra gán CCryptContextGenericBase::vftable
 *                                    trước, rồi ghi đè bằng vftable của biến thể)
 *   +0x08  MsvcStdString m_masterKey  (u@+0x08..+0x17, size@+0x18, cap@+0x20=0xF
 *                                    khi SSO rỗng) — inode/master key, gán bởi
 *                                    FUN_14030e920 trong các hàm derive*.
 *   +0x28  void *m_outputBuffer      (QByteArray* accumulator — FUN_140492900 gán
 *                                    param_9; FUN_140493330 clear+append vào đây)
 *   +0x30  int32  m_sectorSize       (0x1000 mặc định; 0x200 nếu param_8 & 1)
 *   +0x34  int32  m_keySize          (FUN_140492900: modeCount*2; FUN_140494bc0 đọc)
 *   +0x38  payload region            (record nguồn param_2 copy vào; interpretation
 *                                    theo biến thể — xem subclass)
 *
 * vft slots (INFERRED từ call sites — vft table chưa carve):
 *   [0] +0x00  scalarDeletingDtor(self, uint flags)   — 13 dtor thunk
 *   [1] +0x08  getContentEncryptionMode(self) -> char (so sánh 1 = XTS, 0x7f)
 *   [2] +0x10  getFilenameEncryptionMode(self) -> char (so sánh 4 = CTS)
 *   [3] +0x18  getInodeKeyRecord(self) -> void*       (result được so sánh ở
 *                                                     FUN_140493920/FUN_140494730)
 *   [4] +0x20  decryptRecord(self, record, MsvcStdString* nameCopy, void* out) -> char
 *   [5] +0x28  deriveKey(self, void *a, void *b) -> char
 *   [6] +0x30  getContentNonce(self, MsvcStdString* out)      (FUN_140493330)
 *   [7] +0x38  getSectorKey(self, MsvcStdString* out, int64 offset, int32 idx)
 *                                                            (FUN_140493330)
 *   [8] +0x40  getFilenameCtsNonce(self, MsvcStdString* out) (FUN_140493770)
 * ============================================================================ */
class CCryptContextGenericBase {
public:
    virtual ~CCryptContextGenericBase();                    /* vft[0] +0x00 */

    /* vft[1] +0x08 — content encryption mode (1 = AES-256-XTS, 0x7f = mapped). */
    virtual char getContentEncryptionMode() const;
    /* vft[2] +0x10 — filename encryption mode (4 = AES-256-CBC-CTS). */
    virtual char getFilenameEncryptionMode() const;
    /* vft[3] +0x18 — inode key record (pointer; 2 word đầu được so sánh). */
    virtual void *getInodeKeyRecord() const;
    /* vft[4] +0x20 — giải mã 1 record 0x48 byte. */
    virtual char decryptRecord(void *record, MsvcStdString *nameCopy, void *out);
    /* vft[5] +0x28 — derive key từ record/seed. */
    virtual char deriveKey(void *a, void *b);
    /* vft[6] +0x30 — nonce cho content XTS. */
    virtual void getContentNonce(MsvcStdString *out) const;
    /* vft[7] +0x38 — sector key tại (offset, sectorIdx). */
    virtual void getSectorKey(MsvcStdString *out, int64_t offset,
                             int32_t sectorIdx) const;
    /* vft[8] +0x40 — nonce cho filename CTS. */
    virtual void getFilenameCtsNonce(MsvcStdString *out) const;

    /* FUN_140494bc0 — getter m_keySize (+0x34). */
    int32_t keySize() const { return m_keySize; }

    /* +0x00: implicit __vfptr (9 slots: +0x00..+0x40) */
    MsvcStdString m_masterKey;      /* +0x08..+0x27 (u@+0x08, size@+0x18, cap@+0x20) */
    void         *m_outputBuffer;   /* +0x28..+0x2F (QByteArray* accumulator) */
    int32_t       m_sectorSize;     /* +0x30..+0x33 */
    int32_t       m_keySize;        /* +0x34..+0x37 (sizeof base = 0x38) */
};

/* ============================================================================
 * 8 biến thể — sizeof & offsets khớp chính xác FUN_140492de0 + structs.h §4.
 * ============================================================================ */

/* case 0 — 0x58 B (Vft=0x141cf7590): record 3 word + uint32 @+0x38..+0x57. */
class CCryptContextV1 : public CCryptContextGenericBase {
public:
    uint8_t       m_record[0x20];   /* +0x38..+0x57 (word0, word1, word2, u32) */
};

/* case 1 — 0x80 B (Vft=0x141cf7700): + keyIndex uint32 @+0x58 (param_3)
 * + MsvcStdString @+0x60 (u@+0x60, size@+0x70, cap@+0x78=0xF). */
class CCryptContextV1_2 : public CCryptContextGenericBase {
public:
    uint8_t       m_record[0x20];   /* +0x38..+0x57 */
    uint32_t      m_keyIndex;       /* +0x58 (param_3; +4B pad @+0x5C) */
    MsvcStdString m_extraKey;       /* +0x60..+0x7F */
};

/* case 2 — 0x88 B (Vft=0x141cf7750): như V1_2 (keyIndex = 0) + void* @+0x80 (param_4). */
class CCryptContextV1_3 : public CCryptContextGenericBase {
public:
    uint8_t       m_record[0x20];   /* +0x38..+0x57 */
    uint32_t      m_keyIndex;       /* +0x58 (= 0; +4B pad @+0x5C) */
    MsvcStdString m_extraKey;       /* +0x60..+0x7F */
    void         *m_blockParam;     /* +0x80..+0x87 (param_4) */
};

/* case 3 — 0x88 B (Vft=0x141cf77a0): như V1_3 nhưng vft SamsungExt4. */
class CCryptContextV1SamsungExt4 : public CCryptContextGenericBase {
public:
    uint8_t       m_record[0x20];   /* +0x38..+0x57 */
    uint32_t      m_keyIndex;       /* +0x58 (= 0; +4B pad @+0x5C) */
    MsvcStdString m_extraKey;       /* +0x60..+0x7F */
    void         *m_blockParam;     /* +0x80..+0x87 (param_4) */
};

/* case 4 — 0x80 B (Vft=0x141cf77f0): như V1_2 nhưng vft SamsungF2fs. */
class CCryptContextV1SamsungF2fs : public CCryptContextGenericBase {
public:
    uint8_t       m_record[0x20];   /* +0x38..+0x57 */
    uint32_t      m_keyIndex;       /* +0x58 (param_3; +4B pad @+0x5C) */
    MsvcStdString m_extraKey;       /* +0x60..+0x7F */
};

/* case 5 — 0x60 B (Vft=0x141cf7630): record 5 word @+0x38..+0x5F. */
class CCryptContextV2 : public CCryptContextGenericBase {
public:
    uint8_t       m_record[0x28];   /* +0x38..+0x5F (param_2[0..4]) */
};

/* case 6 — 0x90 B (Vft=0x141cf76a0): + uint32 @+0x60 (param_3)
 * + QByteArray* @+0x68 (copy param_5) + MsvcStdString @+0x70. */
class CCryptContextV2_2 : public CCryptContextGenericBase {
public:
    uint8_t       m_record[0x28];   /* +0x38..+0x5F */
    uint32_t      m_keyIndex;       /* +0x60 (param_3; +4B pad @+0x64) */
    QByteArray   *m_salt;           /* +0x68 (QByteArray copy của param_5) */
    MsvcStdString m_extraKey;       /* +0x70..+0x8F */
};

/* case 7 — 0xD0 B (Vft=0x141cf7890): Huawei FBE2.
 * Payload copy: +0x38..+0x9F = 13 word + uint32 @+0xA0 (param_2[0..0xD]).
 * SHuaweiFscryptContextFields (structs.h §4):
 *   +0x44 wrapped_inode_key[64], +0x84 gcm_auth_tag[16], +0x94 gcm_iv[12],
 *   +0xA8 ufs_slot_hash (BKDR h = h*0x83 + key[i], FUN_1404939d0),
 *   +0xB0 MsvcStdString = UFS slot 64B đã chọn (FUN_14030e920). */
class CCryptContextHuawei : public CCryptContextGenericBase {
public:
    uint8_t       m_xattrHead[12];       /* +0x38..+0x43 */
    uint8_t       m_wrappedInodeKey[64]; /* +0x44..+0x83 */
    uint8_t       m_gcmAuthTag[16];      /* +0x84..+0x93 */
    uint8_t       m_gcmIv[12];           /* +0x94..+0x9F */
    uint32_t      m_fieldA0;             /* +0xA0..+0xA3 (param_2[0xD]) */
    uint32_t      m_padA4;               /* +0xA4..+0xA7 */
    uint32_t      m_ufsSlotHash;         /* +0xA8..+0xAB (+4B pad @+0xAC) */
    MsvcStdString m_ufsSlot;             /* +0xB0..+0xCF */
};

/* ============================================================================
 * Free functions dùng liên đơn vị (khai báo tại đây).
 * ============================================================================ */

/* FUN_140492900 — factory driver: dựng bảng mode theo context size, tạo context
 * qua FUN_140492de0, decrypt từng record 0x48 byte qua vft[4]. */
void *createCryptContextsForRecords(void *recordList, uint16_t contextSize,
                                    void **recordRange, void *nameOut,
                                    uint32_t field5, void *field6,
                                    QByteArray *salt, uint32_t recordCount,
                                    void *outputBuffer);

/* FUN_140492de0 — alias CryptContext_createFromXattrType (structs.h §7,
 * ev_bfe6cdc3...): factory 8 biến thể theo xattr type. */
void *cryptContextCreateFromXattrType(uint32_t variant, void *sourceRecord,
                                     uint32_t keyIndex, void *blockParam,
                                     QByteArray *salt);

} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_CRYPTCONTEXT_H */
