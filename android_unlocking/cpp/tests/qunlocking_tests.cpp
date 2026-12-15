/*
 * tests/qunlocking_tests.cpp
 * Phase 3 CTest Verification Suite for the reconstructed `qunlocking` C++ library.
 *
 * Exercises 8 end-to-end cryptographic & forensic unlocking suites directly
 * against the reconstructed code in `qunlocking.lib`:
 *   1. abi_and_runtime       — Qt5 QArrayData raw Ghidra layout, MsvcStdString SSO & >4KB
 *                              32B-aligned heap ABI, QJson DOM, scrypt/PBKDF2/XTS/CTS/GCM/CMAC
 *   2. module01_platform     — CPhysicalCryptoEngine JSON oracle & MediaTek W/S-swapped Base32
 *   3. module03_hikm         — Huawei Kirin TrustedCore 'HIKM' blob parser & version flags
 *   4. module06_avb_rpmb     — Android Verified Boot "AVB0" header/RSA parser & OP-TEE RPMB
 *                              256-byte AES-128-CBC-ESSIV:SHA256 frame decryption
 *   5. module07_fde_footer   — CFullDisk::parseCryptoFooter (0xD0B5B1C4 crypt_mnt_ftr, 0x930 B)
 *   6. module07_block_crypt  — CFdeBlockDecryptor (standard ESSIV) vs CFdeMtkBlockDecryptor
 *                              (MediaTek LBA-shifted ESSIV) vs CFbeMetadataBlockDecryptor (XTS)
 *   7. module09_fscrypt_xts  — Linux fscrypt 8-variant factory, AES-256-XTS content decrypt,
 *                              and NIST SP 800-38A CS3 AES-256-CBC-CTS filename decrypt
 *   8. module09_huawei_fbe2  — Huawei Kirin FBE2 AES-256-GCM inode key unwrap + 30-slot UFS
 *                              key-table BKDR (* 0x83 % 30) slot selection & tamper rejection
 */

#include "qunlocking/qt_ghidra_compat.h"
#include "qunlocking/crypto_engine.h"
#include "qunlocking/CryptContext.h"
#include "../runtime/cng_primitives.h"
#include "../runtime/msvc_string_abi.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vector>

/* ============================================================================
 * Minimal assertion harness
 * ============================================================================ */
static int g_failures = 0;
static int g_checks   = 0;

#define TEST_CHECK(cond, msg)                                                   \
    do {                                                                        \
        ++g_checks;                                                             \
        if (!(cond)) {                                                          \
            fprintf(stderr, "  [FAIL] %s:%d: %s (%s)\n",                        \
                    __FILE__, __LINE__, (msg), #cond);                          \
            ++g_failures;                                                       \
            return false;                                                       \
        }                                                                       \
    } while (0)

/* ============================================================================
 * Declarations of reconstructed symbols under test (matching qunlocking.lib)
 * ============================================================================ */
namespace qunlocking {

/* Module 03 — AndroidDecryptTrustedCoreTee.cpp */
struct TrustedCoreBlobInfo {
    const uint8_t *data;   /* +0x00 */
    uint64_t       size;   /* +0x08 */
    uint32_t       flags;  /* +0x10 */
    uint32_t       pad14;
};

class CAndroidDecryptTrustedCoreTee {
public:
    bool inspectKeymasterBlobInfo(TrustedCoreBlobInfo *info);
};

/* Module 06 — AndroidDecryptAvb.cpp */
#pragma pack(push, 1)
struct AvbVbmetaImageHeader {
    uint8_t  magic[4];
    uint32_t requiredLibavbVersionMajor;
    uint32_t requiredLibavbVersionMinor;
    uint64_t authenticationDataBlockSize;
    uint64_t auxiliaryDataBlockSize;
    uint32_t algorithmType;
    uint64_t hashOffset;
    uint64_t hashSize;
    uint64_t signatureOffset;
    uint64_t signatureSize;
    uint64_t publicKeyOffset;
    uint64_t publicKeySize;
    uint64_t publicKeyMetadataOffset;
    uint64_t publicKeyMetadataSize;
    uint64_t descriptorsOffset;
    uint64_t descriptorsSize;
    uint64_t rollbackIndex;
    uint32_t flags;
    uint32_t rollbackIndexLocation;
    char     releaseString[48];
    uint8_t  reserved[80];
};
#pragma pack(pop)

struct AvbParsedRsaPublicKey {
    uint32_t  len;
    uint32_t  n0inv;
    uint32_t *n;
    uint32_t *rr;
};

bool avbSafeAdd(uint64_t *outResult, uint64_t a, uint64_t b);
void avbVbmetaImageHeaderToHostByteOrder(const AvbVbmetaImageHeader *src,
                                         AvbVbmetaImageHeader *dest);
AvbParsedRsaPublicKey *avbParseRsaPublicKey(const uint8_t *keyData, uint64_t keySize);

/* Module 06 — AndroidDecryptOpTeeRpmb.cpp */
MsvcStdString *opTeeRpmbComputeEssiv(MsvcStdString *outIv,
                                     const MsvcStdString *fek,
                                     uint16_t blockIndex);
MsvcStdString *opTeeRpmbDecryptSingleFrame(MsvcStdString *outPlain,
                                           MsvcStdString *frameByVal,
                                           uint16_t blockIndex,
                                           const MsvcStdString *unwrappedFek);

/* Module 09 — CryptContext.cpp */
uint64_t decryptContentXts(int64_t *ctx, void *src, uint64_t len,
                           int64_t offset, int sectorBase, char *outBuf);
uint64_t decryptFilenameCts(int64_t *ctx, void *src, uint64_t len,
                            uint64_t *outBuf);
uint64_t unwrapAndSelectUfsSlot(int64_t ctx, uint64_t *wrapKeyStr,
                                uint64_t *ufsTableStr);

} // namespace qunlocking

/* Module 07 — CFullDisk.cpp & BlockDecryptor.cpp */
namespace filesystem_library {

struct FdeKdfSpec {
    int32_t       kdfType;           /* +0x00 */
    uint32_t      pad0[1];           /* +0x04 */
    uint64_t      scryptN;           /* +0x08 */
    uint64_t      scryptR;           /* +0x10 */
    uint64_t      scryptP;           /* +0x18 */
    MsvcStdString salt;              /* +0x20 */
    MsvcStdString keymasterBlob;     /* +0x40 */
    MsvcStdString storedScryptedKey; /* +0x60 */
    MsvcStdString keyBlob;           /* +0x80 */
};

uint64_t parseFdeKdfSpecFromFooter(uint64_t *logVftHolder,
                                   MsvcStdString *footerBlob,
                                   FdeKdfSpec *spec);
uint64_t mapCryptFooterTypeToUnlockMethod(uint64_t *logVftHolder,
                                          MsvcStdString *footerBlob,
                                          int32_t *outMethod);
uint64_t parseCryptoFooter(uint64_t *logVftHolder,
                           MsvcStdString *footerBlob,
                           uint64_t unused3,
                           uint64_t unused4);

class CBlockDecryptor {
public:
    virtual void decryptSector(void *sectorBuf, uint64_t sectorIndex) = 0;
    uint64_t getSectorSize() const;
    void setPartitionByteOffset(uint64_t byteOffset);
protected:
    uint64_t      m_sectorSize;
    int64_t       m_mtkPartitionLba;
    MsvcStdString m_masterKey;
};

class CFbeMetadataBlockDecryptor : public CBlockDecryptor {
public:
    explicit CFbeMetadataBlockDecryptor(MsvcStdString *masterKey);
    void decryptSector(void *sectorBuf, uint64_t sectorIndex) override;
private:
    MsvcStdString m_zeroBuffer;
};

class CFdeBlockDecryptor : public CBlockDecryptor {
public:
    explicit CFdeBlockDecryptor(MsvcStdString *masterKey);
    void decryptSector(void *sectorBuf, uint64_t sectorIndex) override;
protected:
    CFdeBlockDecryptor() = default;
    MsvcStdString m_essivSha256Key;
    MsvcStdString m_extraBuffer;
};

class CFdeMtkBlockDecryptor : public CFdeBlockDecryptor {
public:
    CFdeMtkBlockDecryptor(MsvcStdString *essivPrefix, MsvcStdString *masterKey);
    void decryptSector(void *sectorBuf, uint64_t sectorIndex) override;
};

} // namespace filesystem_library

namespace {

uint32_t toBe32(uint32_t v) {
    return ((v & 0x000000FFU) << 24) |
           ((v & 0x0000FF00U) << 8)  |
           ((v & 0x00FF0000U) >> 8)  |
           ((v & 0xFF000000U) >> 24);
}

uint64_t toBe64(uint64_t v) {
    return (static_cast<uint64_t>(toBe32(static_cast<uint32_t>(v & 0xFFFFFFFFULL))) << 32) |
            static_cast<uint64_t>(toBe32(static_cast<uint32_t>(v >> 32)));
}

uint64_t mockFdeLoggerSlot(void *, int, const void *) {
    return 0;
}

/* ============================================================================
 * Suite 1: ABI, Qt5 Raw QArrayData, MsvcStdString >4KB Alignment & CNG Crypto
 * ============================================================================ */
bool test_abi_and_runtime() {
    /* 1. Verify raw Ghidra `*(int *)(*(longlong *)&ba + 4)` QArrayData.size idiom */
    QByteArray emptyBa;
    TEST_CHECK(emptyBa.d != nullptr, "empty QByteArray must point to QArrayData::sharedNull");
    int rawEmptyLen = *reinterpret_cast<const int *>(
        *reinterpret_cast<const uintptr_t *>(&emptyBa) + 4U);
    TEST_CHECK(rawEmptyLen == 0, "Ghidra raw QArrayData.size on empty QByteArray == 0");

    QByteArray sampleBa("MOBILedit-qunlocking", 20);
    int rawSampleLen = *reinterpret_cast<const int *>(
        *reinterpret_cast<const uintptr_t *>(&sampleBa) + 4U);
    TEST_CHECK(rawSampleLen == 20, "Ghidra raw QArrayData.size on 20-byte QByteArray == 20");

    QByteArray hexRound = QByteArray::fromHex(sampleBa.toHex());
    TEST_CHECK(hexRound == sampleBa, "QByteArray toHex/fromHex round-trip");

    /* 2. Verify MsvcStdString SSO (<=15) and >0xFFF 32B-aligned `[ptr-8]=raw` big allocation */
    MsvcStdString ssoStr;
    qunlocking_abi::msvcStrConstruct(&ssoStr, "kirin990", 8);
    TEST_CHECK(ssoStr.size == 8 && ssoStr.capacity == 0xFU, "MsvcStdString SSO capacity == 0xF");
    TEST_CHECK(memcmp(qunlocking_abi::msvcStrData(&ssoStr), "kirin990", 8) == 0, "SSO content");
    qunlocking_abi::msvcStrTidy(&ssoStr);

    std::vector<uint8_t> bigPattern(4096);
    for (size_t i = 0; i < bigPattern.size(); ++i) bigPattern[i] = static_cast<uint8_t>((i * 7 + 3) & 0xFF);
    MsvcStdString bigStr;
    qunlocking_abi::msvcStrConstruct(&bigStr, bigPattern.data(), bigPattern.size());
    TEST_CHECK(bigStr.size == 4096 && bigStr.capacity + 1ULL > 0xFFFULL, "Big MsvcStdString > 0xFFF");
    uintptr_t heapAddr = reinterpret_cast<uintptr_t>(bigStr.u.heap_ptr);
    uintptr_t rawAddr  = *reinterpret_cast<uintptr_t *>(heapAddr - 8U);
    TEST_CHECK((heapAddr & 0x1FU) == 0, "Big MsvcStdString heap_ptr is 32-byte aligned");
    TEST_CHECK((heapAddr - 8U - rawAddr) <= 0x1FU, "Big MsvcStdString [ptr-8] guard <= 0x1F");
    qunlocking_abi::msvcStrTidy(&bigStr);

    /* 3. Verify QJsonDocument / QJsonObject DOM round-trip */
    QByteArray jsonText("{\"type\":7,\"rpmb\":\"41424344\",\"ok\":true}");
    QJsonDocument doc = QJsonDocument::fromJson(jsonText);
    TEST_CHECK(doc.isObject(), "QJsonDocument parsed object");
    QJsonObject obj = doc.object();
    TEST_CHECK(obj.contains("type") && obj.value("type").toInt() == 7, "QJsonObject int lookup");
    TEST_CHECK(obj.value("rpmb").toString() == "41424344", "QJsonObject string lookup");
    TEST_CHECK(obj.value("ok").toBool() == true, "QJsonObject bool lookup");

    /* 4. RFC 7914 §12 scrypt test vector: scrypt("password", "NaCl", N=1024, r=8, p=16, 64) */
    uint8_t scryptOut[64] = {0};
    static const uint8_t kExpectedScryptFirst16[16] = {
        0xfd, 0xba, 0xbe, 0x1c, 0x9d, 0x34, 0x72, 0x00,
        0x78, 0x56, 0xe7, 0x19, 0x0d, 0x01, 0xe9, 0xfe
    };
    TEST_CHECK(qunlocking_cng::computeScrypt("password", 8, "NaCl", 4,
                                             1024, 8, 16, scryptOut, 64),
               "RFC 7914 scrypt execution");
    TEST_CHECK(memcmp(scryptOut, kExpectedScryptFirst16, 16) == 0,
               "RFC 7914 scrypt('password','NaCl',1024,8,16) matches RFC vector");

    /* 5. NIST SP 800-38B AES-128-CMAC test vector (key = 2b7e1516..., empty msg) */
    static const uint8_t kCmacKey[16] = {
        0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
        0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c
    };
    static const uint8_t kExpectedCmacEmpty[16] = {
        0xbb, 0x1d, 0x69, 0x29, 0xe9, 0x59, 0x37, 0x28,
        0x7f, 0xa3, 0x7d, 0x12, 0x9b, 0x75, 0x67, 0x46
    };
    uint8_t cmacTag[16] = {0};
    TEST_CHECK(qunlocking_cng::aesCmac(kCmacKey, 16, nullptr, 0, cmacTag), "AES-128-CMAC");
    TEST_CHECK(memcmp(cmacTag, kExpectedCmacEmpty, 16) == 0,
               "NIST SP 800-38B AES-128-CMAC empty-message vector");

    return true;
}

/* ============================================================================
 * Suite 2: Module 01 — CPhysicalCryptoEngine & MediaTek Custom W/S Base32
 * ============================================================================ */
class TestCryptoEngine : public qunlocking::CPhysicalCryptoEngine {
public:
    explicit TestCryptoEngine(int defaultTee, const QJsonObject &seedJson)
        : m_defaultTee(defaultTee) {
        m_json = seedJson;
        m_isInitialized = 0;
    }

    QByteArray *deriveHardwareKey(QByteArray *out, uint32_t algoId,
                                  const void *paramsQList) override {
        QString cacheKey;
        buildAlgoCacheKey(&cacheKey, algoId, paramsQList);
        if (m_json.contains(cacheKey)) {
            *out = QByteArray::fromHex(m_json.value(cacheKey).toString().toUtf8());
        } else {
            *out = QByteArray();
        }
        return out;
    }

    int getDefaultTeeType() const override {
        return m_defaultTee;
    }

private:
    int m_defaultTee;
};

bool test_module01_platform() {
    QJsonObject engineJson;
    engineJson.insert("rpmb", QJsonValue("0011223344556677"));
    TestCryptoEngine engine(/*defaultTee=*/4 /* Kinibi/MediaTek */, engineJson);

    TEST_CHECK(engine.hasEngineData(), "CPhysicalCryptoEngine::hasEngineData()");
    TEST_CHECK(!engine.isInitialized(), "Initial m_isInitialized == false");
    qunlocking::CAndroidDecryptPlatform::markEngineInitialized(&engine);
    TEST_CHECK(engine.isInitialized(), "markEngineInitialized sets m_isInitialized == true");

    /* Missing "type" should auto-populate from getDefaultTeeType() (4) and map to MediaTek (2) */
    int platform = qunlocking::CAndroidDecryptPlatform::platformForTeeType(&engine);
    TEST_CHECK(engine.getTeeType() == 4, "getTeeType inserted default TEE type 4");
    TEST_CHECK(platform == SOC_PLATFORM_MEDIATEK, "TEE type 4 maps to SOC_PLATFORM_MEDIATEK (2)");

    QByteArray serialized;
    engine.toJson(&serialized);
    TEST_CHECK(serialized.size() > 10, "CPhysicalCryptoEngine::toJson produced JSON");

    /* Verify MediaTek custom Base32 alphabet ("ABCDEFGHIJKLMNOPQRSTUVWSYZ456789"):
     * With shift == 0, chunk0 low byte = 22 (0x16 -> 'W') and high byte = 23 (0x17 -> 'S')!
     * Standard RFC 4648 would emit 'W' at 22 and 'X' at 23; MediaTek swapped W/S emits 'W' then 'S'! */
    const uint64_t seed = 0x1716ULL; /* chunk[0] = 0x1716: low&0x1F = 22 ('W'), (high)&0x1F = 23 ('S') */
    QByteArray b32;
    qunlocking::CAndroidDecryptPlatform::encodeBase32Variant(&b32, seed, 0);
    TEST_CHECK(b32.size() == 16, "encodeBase32Variant outputs 16 characters");
    TEST_CHECK(b32.at(0) == 'W', "MediaTek Base32 index 22 == 'W'");
    TEST_CHECK(b32.at(2) == 'S', "MediaTek Base32 index 23 == 'S' (swapped W/S quirk!)");

    /* Verify newly wired Kirin UFS 30-slot inline crypto unwrap (FUN_1403e7960 -> AES-ECB/CBC):
     * Encrypt 64-byte dummy UFS key slot with AES-256-CBC using kUnwrapIv, then verify
     * CPhysicalCryptoEngine::getExtraData(request=0) for teeType=1 unwraps exact plaintext! */
    static const uint8_t kKirinIv[16] = {
        0x12, 0x34, 0x56, 0x78, 0x9a, 0xbc, 0xde, 0xf0,
        0x01, 0x02, 0x21, 0x43, 0x65, 0x87, 0xa9, 0xcd
    };
    uint8_t ufsMaster[32], plainUfs[64], wrappedUfs[64];
    for (int i = 0; i < 32; ++i) ufsMaster[i] = static_cast<uint8_t>(0xA0 + i);
    for (int i = 0; i < 64; ++i) plainUfs[i]  = static_cast<uint8_t>(0x10 + i);
    size_t encLen = qunlocking_cng::aesCbcCrypt(
        /*encrypt=*/true, /*pkcs7Padding=*/false,
        ufsMaster, sizeof(ufsMaster), kKirinIv,
        plainUfs, sizeof(plainUfs), wrappedUfs, sizeof(wrappedUfs));
    TEST_CHECK(encLen == sizeof(wrappedUfs), "Kirin UFS test vector AES-256-CBC encrypt");

    QJsonObject kirinJson;
    kirinJson.insert("type", QJsonValue(1));
    kirinJson.insert("ufs_keys_algorithm", QJsonValue(1));
    kirinJson.insert("ufs_master_key", QJsonValue(QString::fromUtf8(
        QByteArray(reinterpret_cast<const char *>(ufsMaster), 32).toHex())));
    kirinJson.insert("ufs_keys", QJsonValue(QString::fromUtf8(
        QByteArray(reinterpret_cast<const char *>(wrappedUfs), 64).toHex())));
    TestCryptoEngine kirinEngine(/*defaultTee=*/1, kirinJson);
    QVariant kirinExtra;
    kirinEngine.getExtraData(&kirinExtra, /*request=*/0);
    QByteArray unwrappedUfs = kirinExtra.toByteArray();
    TEST_CHECK(unwrappedUfs.size() == 64 &&
               memcmp(unwrappedUfs.constData(), plainUfs, 64) == 0,
               "Kirin CPhysicalCryptoEngine::getExtraData(0) unwraps ufs_keys via FUN_1403e7960!");

    return true;
}

/* ============================================================================
 * Suite 3: Module 03 — Huawei Kirin TrustedCore 'HIKM' Keymaster Blob Parser
 * ============================================================================ */
bool test_module03_hikm() {
    /* Construct a valid 0x90-byte Huawei 'HIKM' (0x48494B4D) keymaster blob:
     *   +0x00..+0x1F: outer HMAC-SHA256 (32 B)
     *   +0x20..+0x2F: outer IV (16 B)
     *   +0x30: magic = 0x48494B4D ('HIKM')
     *   +0x34: version = 300 (EMUI 10+ / HarmonyOS -> sets flags |= 2)
     *   +0x38: keydataOffset = 0x44
     *   +0x3C: unknowndataOffset = 0x44
     *   +0x40: keyparamsOffset = 0x44 + 24 + 0x20 = 0x7C
     *   +0x44: keydataMagic = 0x48494B4D ('HIKM')
     *   +0x48..+0x57: inner IV (16 B)
     *   +0x58: dataSize = 0x20
     *   +0x5C..+0x7B: encrypted keydata (32 B)
     *   +0x7C..+0x8F: keyparams tail */
    uint8_t hikm[0x90];
    memset(hikm, 0xAA, sizeof(hikm));
    const uint32_t magic      = HUAWEI_HIKM_BLOB_MAGIC; /* 0x48494B4D */
    const uint32_t ver300     = 300;
    const uint32_t kdOff      = 0x44;
    const uint32_t kpOff      = 0x7C;
    const uint32_t kdDataSize = 0x20;
    memcpy(hikm + 0x30, &magic,      4);
    memcpy(hikm + 0x34, &ver300,     4);
    memcpy(hikm + 0x38, &kdOff,      4);
    memcpy(hikm + 0x3C, &kdOff,      4);
    memcpy(hikm + 0x40, &kpOff,      4);
    memcpy(hikm + 0x44, &magic,      4);
    memcpy(hikm + 0x58, &kdDataSize, 4);

    alignas(16) uint8_t dummyTeeInstance[64] = {0};
    auto *tee = reinterpret_cast<qunlocking::CAndroidDecryptTrustedCoreTee *>(dummyTeeInstance);

    qunlocking::TrustedCoreBlobInfo info = { hikm, sizeof(hikm), 0, 0 };
    TEST_CHECK(tee->inspectKeymasterBlobInfo(&info),
               "Valid HIKM v300 blob accepted by CAndroidDecryptTrustedCoreTee");
    TEST_CHECK(info.flags == 2U, "HIKM version 300 sets TrustedCoreBlobInfo.flags == 2");

    const uint32_t ver210 = 0xD2; /* EMUI 8/9 */
    memcpy(hikm + 0x34, &ver210, 4);
    TEST_CHECK(tee->inspectKeymasterBlobInfo(&info) && info.flags == 0U,
               "Valid HIKM v210 (0xD2) blob accepted with flags == 0");

    /* Corrupt outer magic -> must fail */
    const uint32_t badMagic = 0xdeadbeefU;
    memcpy(hikm + 0x30, &badMagic, 4);
    TEST_CHECK(!tee->inspectKeymasterBlobInfo(&info),
               "Corrupted HIKM magic rejected by CAndroidDecryptTrustedCoreTee");

    return true;
}

/* ============================================================================
 * Suite 4: Module 06 — AVB "AVB0" Header/RSA Parser & OP-TEE RPMB ESSIV Decrypt
 * ============================================================================ */
bool test_module06_avb_rpmb() {
    /* 1. avbSafeAdd overflow check */
    uint64_t sum = 0;
    TEST_CHECK(qunlocking::avbSafeAdd(&sum, 0x1000, 0x2500) && sum == 0x3500,
               "avbSafeAdd normal 64-bit addition");
    TEST_CHECK(!qunlocking::avbSafeAdd(&sum, UINT64_MAX - 3ULL, 10ULL),
               "avbSafeAdd detects 64-bit unsigned overflow");

    /* 2. avbVbmetaImageHeaderToHostByteOrder */
    qunlocking::AvbVbmetaImageHeader beHdr{};
    memcpy(beHdr.magic, "AVB0", 4);
    beHdr.requiredLibavbVersionMajor = toBe32(1);
    beHdr.requiredLibavbVersionMinor = toBe32(2);
    beHdr.authenticationDataBlockSize = toBe64(0x200);
    beHdr.auxiliaryDataBlockSize      = toBe64(0x800);
    beHdr.algorithmType               = toBe32(2); /* SHA256_RSA2048 */
    beHdr.publicKeyOffset             = toBe64(0x40);
    beHdr.publicKeySize               = toBe64(0x208);
    beHdr.rollbackIndex               = toBe64(42);
    strcpy(beHdr.releaseString, "avbtool 1.2.0");

    qunlocking::AvbVbmetaImageHeader hostHdr{};
    qunlocking::avbVbmetaImageHeaderToHostByteOrder(&beHdr, &hostHdr);
    TEST_CHECK(memcmp(hostHdr.magic, "AVB0", 4) == 0, "AVB0 magic preserved");
    TEST_CHECK(hostHdr.requiredLibavbVersionMajor == 1 &&
               hostHdr.requiredLibavbVersionMinor == 2, "AVB version BE->LE");
    TEST_CHECK(hostHdr.authenticationDataBlockSize == 0x200 &&
               hostHdr.auxiliaryDataBlockSize == 0x800, "AVB block sizes BE->LE");
    TEST_CHECK(hostHdr.publicKeyOffset == 0x40 &&
               hostHdr.publicKeySize == 0x208 &&
               hostHdr.rollbackIndex == 42, "AVB pubkey & rollback BE->LE");

    /* 3. avbParseRsaPublicKey (2048-bit key = 64 limbs: 8B header + 256B n + 256B rr = 520B) */
    std::vector<uint8_t> rsaBlob(8 + 256 + 256, 0);
    uint32_t bitsBe  = toBe32(2048);
    uint32_t n0invBe = toBe32(0x12345678U);
    memcpy(rsaBlob.data() + 0, &bitsBe,  4);
    memcpy(rsaBlob.data() + 4, &n0invBe, 4);
    uint32_t limbLastBe = toBe32(0xCAFEBABEU);
    memcpy(rsaBlob.data() + 8 + 252, &limbLastBe, 4); /* LSB limb in big-endian modulus -> n[0] */

    qunlocking::AvbParsedRsaPublicKey *parsedKey =
        qunlocking::avbParseRsaPublicKey(rsaBlob.data(), rsaBlob.size());
    TEST_CHECK(parsedKey != nullptr, "avbParseRsaPublicKey succeeded on 2048-bit AVB key");
    TEST_CHECK(parsedKey->len == 64 && parsedKey->n0inv == 0x12345678U,
               "avbParseRsaPublicKey len==64 & n0inv");
    free(parsedKey);

    /* 4. OP-TEE RPMB 256-byte frame AES-128-CBC-ESSIV:SHA256 round-trip */
    uint8_t rawFek[16];
    for (int i = 0; i < 16; ++i) rawFek[i] = static_cast<uint8_t>(0x30 + i);
    MsvcStdString fekStr;
    qunlocking_abi::msvcStrConstruct(&fekStr, rawFek, 16);

    const uint16_t rpmbBlockIdx = 19;
    MsvcStdString essivIv;
    qunlocking::opTeeRpmbComputeEssiv(&essivIv, &fekStr, rpmbBlockIdx);
    TEST_CHECK(essivIv.size == 16, "opTeeRpmbComputeEssiv produces 16-byte ESSIV");

    /* Verify ESSIV independently: AES-128-ECB(SHA256(fek)[0..16], uint16_le(19) || 0^14) */
    uint8_t fekSha256[32] = {0};
    qunlocking_cng::computeHash(qunlocking_cng::kHashSha256, rawFek, 16, fekSha256, 32);
    uint8_t blkCounter[16] = {0};
    memcpy(blkCounter, &rpmbBlockIdx, 2);
    uint8_t expectedEssiv[16] = {0};
    qunlocking_cng::aesEcbCrypt(true, fekSha256, 16, blkCounter, 16, expectedEssiv);
    TEST_CHECK(memcmp(qunlocking_abi::msvcStrData(&essivIv), expectedEssiv, 16) == 0,
               "opTeeRpmbComputeEssiv matches tee_fs_essiv specification");

    /* Encrypt a 256-byte JEDEC RPMB payload under FEK + ESSIV, then decrypt via reconstructed code */
    uint8_t rpmbPlain[256];
    uint8_t rpmbCipher[256];
    for (int i = 0; i < 256; ++i) rpmbPlain[i] = static_cast<uint8_t>((i * 13 + 0x5A) & 0xFF);
    TEST_CHECK(qunlocking_cng::aesCbcCrypt(true, false, rawFek, 16, expectedEssiv,
                                           rpmbPlain, 256, rpmbCipher, 256) == 256,
               "Encrypt 256-byte RPMB test frame");

    MsvcStdString frameByVal;
    qunlocking_abi::msvcStrConstruct(&frameByVal, rpmbCipher, 256);
    MsvcStdString decryptedFrame;
    qunlocking::opTeeRpmbDecryptSingleFrame(&decryptedFrame, &frameByVal, rpmbBlockIdx, &fekStr);
    TEST_CHECK(decryptedFrame.size == 256 &&
               memcmp(qunlocking_abi::msvcStrData(&decryptedFrame), rpmbPlain, 256) == 0,
               "opTeeRpmbDecryptSingleFrame recovered exact 256-byte RPMB plaintext");

    qunlocking_abi::msvcStrTidy(&decryptedFrame);
    qunlocking_abi::msvcStrTidy(&essivIv);
    qunlocking_abi::msvcStrTidy(&fekStr);
    return true;
}

/* ============================================================================
 * Suite 5: Module 07 — CFullDisk::parseCryptoFooter (0xD0B5B1C4, 0x930 B)
 * ============================================================================ */
bool test_module07_fde_footer() {
    const void *mockLogVft[4] = {
        reinterpret_cast<const void *>(&mockFdeLoggerSlot),
        reinterpret_cast<const void *>(&mockFdeLoggerSlot),
        reinterpret_cast<const void *>(&mockFdeLoggerSlot),
        reinterpret_cast<const void *>(&mockFdeLoggerSlot)
    };
    const void *mockLogObj = mockLogVft;
    uint64_t logHolder = reinterpret_cast<uintptr_t>(&mockLogObj);

    std::vector<uint8_t> ftr(0x930, 0);
    const uint32_t magic      = 0xD0B5B1C4U; /* CRYPT_MNT_MAGIC */
    const uint16_t major      = 1;
    const uint16_t minor      = 3;
    const uint32_t ftrSize    = 0x930;
    const uint32_t keySize    = 0x20; /* 32-byte AES-256 master key */
    const int32_t  cryptType  = 2;    /* PIN/PIN-like -> maps to unlock method 8 */
    const uint64_t fsSize     = 0x200000ULL;
    const uint32_t kmBlobLen  = 0x40;

    memcpy(ftr.data() + 0x00, &magic,     4);
    memcpy(ftr.data() + 0x04, &major,     2);
    memcpy(ftr.data() + 0x06, &minor,     2);
    memcpy(ftr.data() + 0x08, &ftrSize,   4);
    memcpy(ftr.data() + 0x10, &keySize,   4);
    memcpy(ftr.data() + 0x14, &cryptType, 4);
    memcpy(ftr.data() + 0x18, &fsSize,    8);
    strcpy(reinterpret_cast<char *>(ftr.data() + 0x24), "aes-cbc-essiv:sha256");
    for (int i = 0; i < 32; ++i) ftr[0x68 + i] = static_cast<uint8_t>(0xA0 + i); /* master key blob */
    for (int i = 0; i < 16; ++i) ftr[0x98 + i] = static_cast<uint8_t>(0x10 + i); /* 16B salt */
    ftr[0xBC] = 2;  /* kdfType = 2 (scrypt) */
    ftr[0xBD] = 15; /* log2(N) = 15 -> N = 32768 */
    ftr[0xBE] = 3;  /* log2(r) = 3  -> r = 8 */
    ftr[0xBF] = 1;  /* log2(p) = 1  -> p = 2 */
    memcpy(ftr.data() + 0xC0, &fsSize,    8); /* encrypted_upto == fs_size */
    memcpy(ftr.data() + 0x8E8, &kmBlobLen, 4);

    MsvcStdString ftrBlob;
    qunlocking_abi::msvcStrConstruct(&ftrBlob, ftr.data(), ftr.size());

    uint64_t ok = filesystem_library::parseCryptoFooter(&logHolder, &ftrBlob, 0, 0);
    TEST_CHECK((ok & 0xFF) == 1, "CFullDisk::parseCryptoFooter validates authentic 0x930 FDE footer");

    int32_t unlockMethod = -1;
    uint64_t mapOk = filesystem_library::mapCryptFooterTypeToUnlockMethod(
        &logHolder, &ftrBlob, &unlockMethod);
    TEST_CHECK((mapOk & 0xFF) == 1 && unlockMethod == 8,
               "mapCryptFooterTypeToUnlockMethod maps crypt_type=2 -> 8");

    filesystem_library::FdeKdfSpec spec{};
    qunlocking_abi::msvcStrInitEmpty(&spec.salt);
    qunlocking_abi::msvcStrInitEmpty(&spec.keymasterBlob);
    qunlocking_abi::msvcStrInitEmpty(&spec.storedScryptedKey);
    qunlocking_abi::msvcStrInitEmpty(&spec.keyBlob);

    uint64_t specOk = filesystem_library::parseFdeKdfSpecFromFooter(&logHolder, &ftrBlob, &spec);
    TEST_CHECK((specOk & 0xFF) == 1, "parseFdeKdfSpecFromFooter succeeded");
    TEST_CHECK(spec.kdfType == 2 &&
               spec.scryptN == 32768ULL &&
               spec.scryptR == 8ULL &&
               spec.scryptP == 2ULL,
               "Extracted exact scrypt parameters (N=32768, r=8, p=2)");
    TEST_CHECK(spec.salt.size == 16 &&
               memcmp(qunlocking_abi::msvcStrData(&spec.salt), ftr.data() + 0x98, 16) == 0,
               "Extracted exact 16-byte FDE salt");
    TEST_CHECK(spec.keyBlob.size == 32 &&
               memcmp(qunlocking_abi::msvcStrData(&spec.keyBlob), ftr.data() + 0x68, 32) == 0,
               "Extracted exact 32-byte encrypted master key blob");

    /* Negative test: corrupt magic -> parseCryptoFooter must return 0 */
    uint32_t badMagic = 0x11223344U;
    memcpy(qunlocking_abi::msvcStrMutableData(&ftrBlob), &badMagic, 4);
    uint64_t badOk = filesystem_library::parseCryptoFooter(&logHolder, &ftrBlob, 0, 0);
    TEST_CHECK((badOk & 0xFF) == 0, "CFullDisk::parseCryptoFooter rejects invalid magic");

    qunlocking_abi::msvcStrTidy(&spec.salt);
    qunlocking_abi::msvcStrTidy(&spec.keymasterBlob);
    qunlocking_abi::msvcStrTidy(&spec.storedScryptedKey);
    qunlocking_abi::msvcStrTidy(&spec.keyBlob);
    qunlocking_abi::msvcStrTidy(&ftrBlob);
    return true;
}

/* ============================================================================
 * Suite 6: Module 07 — BlockDecryptor (Standard FDE vs MediaTek LBA FDE vs FBE XTS)
 * ============================================================================ */
bool test_module07_block_crypt() {
    /* 1. Standard AOSP dm-crypt CFdeBlockDecryptor (512-byte sector, AES-256-CBC-ESSIV:SHA256) */
    uint8_t fdeKey[32];
    for (int i = 0; i < 32; ++i) fdeKey[i] = static_cast<uint8_t>(0x41 + i);

    uint8_t essivKeyStd[32] = {0};
    qunlocking_cng::computeHash(qunlocking_cng::kHashSha256, fdeKey, 32, essivKeyStd, 32);

    const uint64_t sectorIdx = 7;
    uint8_t sectorBlkStd[16] = {0};
    memcpy(sectorBlkStd, &sectorIdx, 8);
    uint8_t ivStd[16] = {0};
    qunlocking_cng::aesEcbCrypt(true, essivKeyStd, 32, sectorBlkStd, 16, ivStd);

    uint8_t plain512[512];
    uint8_t cipherStd[512];
    for (int i = 0; i < 512; ++i) plain512[i] = static_cast<uint8_t>((i * 5 + 0x21) & 0xFF);
    TEST_CHECK(qunlocking_cng::aesCbcCrypt(true, false, fdeKey, 32, ivStd,
                                           plain512, 512, cipherStd, 512) == 512,
               "Encrypt standard AOSP FDE 512-byte sector");

    MsvcStdString mkArg1;
    qunlocking_abi::msvcStrConstruct(&mkArg1, fdeKey, 32);
    filesystem_library::CFdeBlockDecryptor stdDec(&mkArg1); /* consumes mkArg1 */
    TEST_CHECK(stdDec.getSectorSize() == 512ULL, "CFdeBlockDecryptor sectorSize == 512");

    uint8_t workStd[512];
    memcpy(workStd, cipherStd, 512);
    stdDec.decryptSector(workStd, sectorIdx);
    TEST_CHECK(memcmp(workStd, plain512, 512) == 0,
               "CFdeBlockDecryptor::decryptSector recovered exact 512-byte sector");

    /* 2. MediaTek CFdeMtkBlockDecryptor (physical partition byte offset = 0x100000 -> LBA = 2048!)
     * Note: CFdeMtkBlockDecryptor hashes (essivPrefix || masterKey) for ESSIV key and adds
     * m_mtkPartitionLba (byteOffset >> 9) to sectorIndex! */
    const uint64_t mtkPartByteOffset = 0x100000ULL; /* 1 MiB -> LBA 2048 (0x800) */
    const uint64_t mtkEffectiveLba   = sectorIdx + (mtkPartByteOffset >> 9); /* 2055 */
    const char     mtkPrefix[]       = "MTK-SEJ:";

    std::vector<uint8_t> prefixedMaterial(strlen(mtkPrefix) + 32);
    memcpy(prefixedMaterial.data(), mtkPrefix, strlen(mtkPrefix));
    memcpy(prefixedMaterial.data() + strlen(mtkPrefix), fdeKey, 32);

    uint8_t essivKeyMtk[32] = {0};
    qunlocking_cng::computeHash(qunlocking_cng::kHashSha256,
                                prefixedMaterial.data(), prefixedMaterial.size(),
                                essivKeyMtk, 32);
    uint8_t sectorBlkMtk[16] = {0};
    memcpy(sectorBlkMtk, &mtkEffectiveLba, 8);
    uint8_t ivMtk[16] = {0};
    qunlocking_cng::aesEcbCrypt(true, essivKeyMtk, 32, sectorBlkMtk, 16, ivMtk);

    uint8_t cipherMtk[512];
    TEST_CHECK(qunlocking_cng::aesCbcCrypt(true, false, fdeKey, 32, ivMtk,
                                           plain512, 512, cipherMtk, 512) == 512,
               "Encrypt MediaTek LBA-offset FDE 512-byte sector");

    /* Prove standard FDE decryptor CANNOT decrypt MediaTek LBA-offset sector */
    uint8_t wrongBuf[512];
    memcpy(wrongBuf, cipherMtk, 512);
    stdDec.decryptSector(wrongBuf, sectorIdx);
    TEST_CHECK(memcmp(wrongBuf, plain512, 512) != 0,
               "Standard FDE decryptor differs on MediaTek LBA-shifted ESSIV sector");

    MsvcStdString prefixArg, mkArg2;
    qunlocking_abi::msvcStrConstruct(&prefixArg, mtkPrefix, strlen(mtkPrefix));
    qunlocking_abi::msvcStrConstruct(&mkArg2, fdeKey, 32);
    filesystem_library::CFdeMtkBlockDecryptor mtkDec(&prefixArg, &mkArg2);
    mtkDec.setPartitionByteOffset(mtkPartByteOffset);

    uint8_t workMtk[512];
    memcpy(workMtk, cipherMtk, 512);
    mtkDec.decryptSector(workMtk, sectorIdx);
    TEST_CHECK(memcmp(workMtk, plain512, 512) == 0,
               "CFdeMtkBlockDecryptor::decryptSector recovered exact MediaTek sector with LBA offset");

    /* 3. Android FBE Metadata CFbeMetadataBlockDecryptor (4096-byte block, 64-byte AES-256-XTS) */
    uint8_t xtsKey64[64];
    for (int i = 0; i < 64; ++i) xtsKey64[i] = static_cast<uint8_t>((i * 3 + 0x11) & 0xFF);
    const uint64_t metaBlockIdx = 42;
    uint8_t tweak16[16] = {0};
    memcpy(tweak16, &metaBlockIdx, 8);

    std::vector<uint8_t> plain4096(4096);
    std::vector<uint8_t> cipher4096(4096);
    for (size_t i = 0; i < 4096; ++i) plain4096[i] = static_cast<uint8_t>((i * 17 + 9) & 0xFF);
    TEST_CHECK(qunlocking_cng::aesXtsCrypt(true, xtsKey64, 64, tweak16,
                                           plain4096.data(), 4096, cipher4096.data(), 4096) == 4096,
               "Encrypt 4096-byte FBE metadata block with AES-256-XTS");

    MsvcStdString xtsKeyArg;
    qunlocking_abi::msvcStrConstruct(&xtsKeyArg, xtsKey64, 64);
    filesystem_library::CFbeMetadataBlockDecryptor fbeMetaDec(&xtsKeyArg);
    TEST_CHECK(fbeMetaDec.getSectorSize() == 4096ULL, "CFbeMetadataBlockDecryptor sectorSize == 4096");

    fbeMetaDec.decryptSector(cipher4096.data(), metaBlockIdx);
    TEST_CHECK(memcmp(cipher4096.data(), plain4096.data(), 4096) == 0,
               "CFbeMetadataBlockDecryptor::decryptSector recovered exact 4096-byte metadata block");

    return true;
}

/* ============================================================================
 * Suite 7: Module 09 — Linux fscrypt 8-Variant Factory, XTS Content & CTS Filename
 * ============================================================================ */
bool test_module09_fscrypt_xts() {
    uint8_t dummyRecord[0x80] = {0};
    dummyRecord[1] = 1; /* contents_encryption_mode = 1 (FSCRYPT_MODE_AES_256_XTS) */
    dummyRecord[2] = 4; /* filenames_encryption_mode = 4 (FSCRYPT_MODE_AES_256_CTS) */
    QByteArray salt("0123456789abcdef", 16);

    /* 1. Verify factory creates all 8 variants (0..7) and returns nullptr for unknown variant */
    TEST_CHECK(qunlocking::cryptContextCreateFromXattrType(99, dummyRecord, 0, nullptr, &salt) == nullptr,
               "Unknown fscrypt variant 99 returns nullptr");

    for (uint32_t v = 0; v < 8; ++v) {
        void *c = qunlocking::cryptContextCreateFromXattrType(v, dummyRecord, 3, nullptr, &salt);
        TEST_CHECK(c != nullptr, "cryptContextCreateFromXattrType succeeded for variant 0..7");
        /* Call virtual scalar-deleting destructor through live vft[0] with flag=1! */
        auto dtor = reinterpret_cast<void *(**)(void *, unsigned int)>(*reinterpret_cast<void **>(c))[0];
        dtor(c, 1U);
    }

    /* 2. Live AES-256-XTS 4096-byte file page decryption via CCryptContextV1 + vftable */
    void *ctxV1 = qunlocking::cryptContextCreateFromXattrType(0, dummyRecord, 0, nullptr, nullptr);
    TEST_CHECK(ctxV1 != nullptr, "Created CCryptContextV1");
    auto *ctxBytes = static_cast<uint8_t *>(ctxV1);

    uint8_t fileXtsKey[64];
    for (int i = 0; i < 64; ++i) fileXtsKey[i] = static_cast<uint8_t>((0x90 + i * 5) & 0xFF);
    qunlocking_abi::msvcStrAssign(reinterpret_cast<MsvcStdString *>(ctxBytes + 0x08), fileXtsKey, 64);

    QByteArray outAccumulator;
    *reinterpret_cast<QByteArray **>(ctxBytes + 0x28) = &outAccumulator; /* m_outputBuffer */

    std::vector<uint8_t> pagePlain(4096);
    std::vector<uint8_t> pageCipher(4096);
    for (size_t i = 0; i < 4096; ++i) pagePlain[i] = static_cast<uint8_t>((i ^ 0xA5) & 0xFF);

    /* sectorBase = 5 -> tweak = { uint32_le(5), 0, 0, 0 } */
    uint8_t xtsTweak[16] = {0};
    uint32_t sectorBase = 5;
    memcpy(xtsTweak, &sectorBase, 4);
    TEST_CHECK(qunlocking_cng::aesXtsCrypt(true, fileXtsKey, 64, xtsTweak,
                                           pagePlain.data(), 4096, pageCipher.data(), 4096) == 4096,
               "Encrypt 4096-byte fscrypt file page");

    std::vector<uint8_t> pageOut(4096, 0);
    uint64_t xtsOk = qunlocking::decryptContentXts(
        reinterpret_cast<int64_t *>(ctxV1),
        pageCipher.data(), 4096, 0, static_cast<int>(sectorBase),
        reinterpret_cast<char *>(pageOut.data()));
    TEST_CHECK((xtsOk & 0xFF) == 1, "CCryptContext::decryptContentXts returned 1");
    TEST_CHECK(memcmp(pageOut.data(), pagePlain.data(), 4096) == 0,
               "decryptContentXts recovered exact 4096-byte plaintext");
    TEST_CHECK(outAccumulator.size() == 4096 &&
               memcmp(outAccumulator.constData(), pagePlain.data(), 4096) == 0,
               "m_outputBuffer QByteArray received exact 4096-byte plaintext");

    /* 3. Live AES-256-CBC-CTS (NIST SP 800-38A CS3) non-aligned 27-byte filename decryption! */
    uint8_t ctsKey32[32];
    for (int i = 0; i < 32; ++i) ctsKey32[i] = static_cast<uint8_t>(0x22 + i);
    qunlocking_abi::msvcStrAssign(reinterpret_cast<MsvcStdString *>(ctxBytes + 0x08), ctsKey32, 32);

    const char kFilename[] = "secret_forensic_photo_1.jpg"; /* 27 bytes: 16 + 11 partial CS3 block! */
    const size_t fnLen = strlen(kFilename);
    uint8_t zeroIv[16] = {0};
    uint8_t ctsCipher[32] = {0};
    TEST_CHECK(qunlocking_cng::aesCbcCtsCrypt(true, ctsKey32, 32, zeroIv,
                                              reinterpret_cast<const uint8_t *>(kFilename), fnLen,
                                              ctsCipher, fnLen) == fnLen,
               "Encrypt 27-byte filename with AES-256-CBC-CTS CS3");

    uint8_t ctsDecrypted[32] = {0};
    uint64_t ctsOk = qunlocking::decryptFilenameCts(
        reinterpret_cast<int64_t *>(ctxV1),
        ctsCipher, fnLen,
        reinterpret_cast<uint64_t *>(ctsDecrypted));
    TEST_CHECK((ctsOk & 0xFF) == 1, "CCryptContext::decryptFilenameCts returned 1");
    TEST_CHECK(memcmp(ctsDecrypted, kFilename, fnLen) == 0,
               "decryptFilenameCts recovered exact 27-byte non-aligned filename via CS3!");

    auto dtor = reinterpret_cast<void *(**)(void *, unsigned int)>(*reinterpret_cast<void **>(ctxV1))[0];
    dtor(ctxV1, 1U);
    return true;
}

/* ============================================================================
 * Suite 8: Module 09 — Huawei FBE2 AES-256-GCM Unwrap & 30-Slot UFS BKDR Selector
 * ============================================================================ */
bool test_module09_huawei_fbe2() {
    /* 1. Choose a 64-byte unwrapped Huawei inode key with a positive signed 32-bit BKDR hash */
    uint8_t inodeKey64[64];
    for (int i = 0; i < 64; ++i) inodeKey64[i] = static_cast<uint8_t>(i + 1);

    /* Compute expected BKDR (* 0x83) hash matching CryptContext.cpp lines 1997-2000 */
    uint32_t h = 0;
    for (int i = 0; i < 64; ++i) {
        h = h * 0x83U + static_cast<uint32_t>(inodeKey64[i]);
    }
    /* Ensure positive int32 for unambiguous signed/unsigned `% 30` check */
    while (static_cast<int32_t>(h) < 0) {
        ++inodeKey64[0];
        h = 0;
        for (int i = 0; i < 64; ++i) {
            h = h * 0x83U + static_cast<uint32_t>(inodeKey64[i]);
        }
    }
    const int expectedSlot = static_cast<int>(static_cast<int32_t>(h) % 30);

    /* 2. Wrap inodeKey64 under AES-256-GCM (32B key, 12B IV, 16B tag) into Huawei xattr record */
    uint8_t gcmWrapKey[32];
    uint8_t gcmIv[12];
    uint8_t wrappedKey[64] = {0};
    uint8_t gcmTag[16]     = {0};
    for (int i = 0; i < 32; ++i) gcmWrapKey[i] = static_cast<uint8_t>(0x55 ^ i);
    for (int i = 0; i < 12; ++i) gcmIv[i]      = static_cast<uint8_t>(0xA0 + i);

    TEST_CHECK(qunlocking_cng::aesGcmEncrypt(gcmWrapKey, 32, gcmIv, 12,
                                             nullptr, 0,
                                             inodeKey64, 64,
                                             wrappedKey, gcmTag, 16),
               "Encrypt 64-byte Huawei FBE2 inode key with AES-256-GCM");

    /* Huawei xattr sourceRecord copied into +0x38..+0xA3 (0x6C bytes):
     *   record + 0x0C -> ctx + 0x44: wrapped_inode_key[64]
     *   record + 0x4C -> ctx + 0x84: gcm_auth_tag[16]
     *   record + 0x5C -> ctx + 0x94: gcm_iv[12] */
    uint8_t huaweiRecord[0x70] = {0};
    huaweiRecord[1] = 1; /* XTS */
    huaweiRecord[2] = 4; /* CTS */
    memcpy(huaweiRecord + 0x0C, wrappedKey, 64);
    memcpy(huaweiRecord + 0x4C, gcmTag,     16);
    memcpy(huaweiRecord + 0x5C, gcmIv,      12);

    /* 3. Build 30-slot * 64-byte = 0x780 (1920-byte) Huawei UFS key table */
    std::vector<uint8_t> ufsTableBytes(HUAWEI_UFS_KEY_TABLE_BYTES, 0); /* 0x780 */
    for (int slot = 0; slot < 30; ++slot) {
        for (int b = 0; b < 64; ++b) {
            ufsTableBytes[slot * 64 + b] = static_cast<uint8_t>((slot * 7 + b + 0x10) & 0xFF);
        }
    }

    void *ctxHw = qunlocking::cryptContextCreateFromXattrType(7, huaweiRecord, 0, nullptr, nullptr);
    TEST_CHECK(ctxHw != nullptr, "Created CCryptContextHuawei (variant 7, 0xD0 B)");
    auto *hwTyped = static_cast<qunlocking::CCryptContextHuawei *>(ctxHw);

    MsvcStdString wrapKeyStr, ufsTableStr;
    qunlocking_abi::msvcStrConstruct(&wrapKeyStr, gcmWrapKey, 32);
    qunlocking_abi::msvcStrConstruct(&ufsTableStr, ufsTableBytes.data(), ufsTableBytes.size());

    uint64_t ok = qunlocking::unwrapAndSelectUfsSlot(
        reinterpret_cast<int64_t>(ctxHw),
        reinterpret_cast<uint64_t *>(&wrapKeyStr),
        reinterpret_cast<uint64_t *>(&ufsTableStr));
    TEST_CHECK((ok & 0xFF) == 1, "CCryptContextHuawei::unwrapAndSelectUfsSlot succeeded");

    TEST_CHECK(hwTyped->m_masterKey.size == 64 &&
               memcmp(qunlocking_abi::msvcStrData(&hwTyped->m_masterKey), inodeKey64, 64) == 0,
               "Unwrapped 64-byte inode key stored in m_masterKey (+0x08)");
    TEST_CHECK(hwTyped->m_ufsSlotHash == h,
               "Computed exact BKDR (* 0x83) hash in m_ufsSlotHash (+0xA8)");
    TEST_CHECK(hwTyped->m_ufsSlot.size == 64 &&
               memcmp(qunlocking_abi::msvcStrData(&hwTyped->m_ufsSlot),
                      ufsTableBytes.data() + expectedSlot * 64, 64) == 0,
               "Selected exact 64-byte UFS slot (bkdrHash % 30) into m_ufsSlot (+0xB0)");

    /* 4. Tamper 1 bit in GCM auth tag -> unwrapAndSelectUfsSlot MUST reject */
    huaweiRecord[0x4C] ^= 0x01;
    void *ctxTampered = qunlocking::cryptContextCreateFromXattrType(7, huaweiRecord, 0, nullptr, nullptr);
    uint64_t badOk = qunlocking::unwrapAndSelectUfsSlot(
        reinterpret_cast<int64_t>(ctxTampered),
        reinterpret_cast<uint64_t *>(&wrapKeyStr),
        reinterpret_cast<uint64_t *>(&ufsTableStr));
    TEST_CHECK((badOk & 0xFF) == 0,
               "Tampered GCM auth tag rejected by CCryptContextHuawei::unwrapAndSelectUfsSlot");

    auto dtor = reinterpret_cast<void *(**)(void *, unsigned int)>(*reinterpret_cast<void **>(ctxHw))[0];
    dtor(ctxHw, 1U);
    dtor(ctxTampered, 1U);
    qunlocking_abi::msvcStrTidy(&wrapKeyStr);
    qunlocking_abi::msvcStrTidy(&ufsTableStr);
    return true;
}

} // namespace

struct SuiteEntry {
    const char *name;
    bool (*fn)();
};

static const SuiteEntry kSuites[] = {
    { "abi_and_runtime",      &test_abi_and_runtime },
    { "module01_platform",    &test_module01_platform },
    { "module03_hikm",        &test_module03_hikm },
    { "module06_avb_rpmb",    &test_module06_avb_rpmb },
    { "module07_fde_footer",  &test_module07_fde_footer },
    { "module07_block_crypt", &test_module07_block_crypt },
    { "module09_fscrypt_xts", &test_module09_fscrypt_xts },
    { "module09_huawei_fbe2", &test_module09_huawei_fbe2 },
};

int main(int argc, char **argv) {
    const char *filter = (argc > 1) ? argv[1] : nullptr;
    int ran = 0;

    for (const auto &s : kSuites) {
        if (filter && strcmp(filter, s.name) != 0) {
            continue;
        }
        ++ran;
        printf("[RUN ] %s\n", s.name);
        fflush(stdout);
        if (s.fn()) {
            printf("[ OK ] %s\n", s.name);
        } else {
            printf("[FAIL] %s\n", s.name);
        }
    }

    if (ran == 0) {
        fprintf(stderr, "Unknown test suite filter: %s\n", filter ? filter : "");
        return 2;
    }

    printf("\nSummary: %d suite(s) executed, %d check(s), %d failure(s).\n",
           ran, g_checks, g_failures);
    return (g_failures == 0) ? 0 : 1;
}
