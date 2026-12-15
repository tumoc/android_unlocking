/*
 * android_unlocking_structs.h
 * Reconstructed C/C++ Data Structures, Vftables, Constants & Symbol Map for Android Unlocking
 * Derived via REA (rea-agents@6.7.0 + Ghidra 12.1.4) from MOBILeditForensic.exe (v9.8.0.34378)
 * Paired with carved decompiled implementations from F:\mobile_edit\MOBILeditForensic.exe.c
 */
#ifndef MOBILEDIT_ANDROID_UNLOCKING_STRUCTS_H
#define MOBILEDIT_ANDROID_UNLOCKING_STRUCTS_H

#include "../../common_ghidra_types.h"

/* ============================================================================
 * 1A. CPhysicalCryptoEngine JSON HARDWARE ORACLE & 3-PLATFORM SOC BRIDGE
 *     Source: qme\src\qunlocking\CryptoEngine.cpp (0x1403e7d20..0x1403e8840)
 *             qme\src\qunlocking\AndroidDecryptPlatform.cpp (0x1404154c0..0x140416c20)
 * ============================================================================
 * JSON Schema wrapped at (this + 0x08) as QJsonObject:
 *   {
 *     "type":               1..9,          // Maps directly to EAndroidTeeType (FUN_1403e8720)
 *     "version":            1,             // Prepends 4-byte LE hex of algo_id in FUN_1403e8590
 *     "crypto_engine":      { "<hex_in>": "<hex_out>" }, // SoC HW Crypto Engine oracle map (FUN_1403e7d20)
 *     "keys":               [ ... ],       // Aux key array (FUN_1403e84e0)
 *     "rpmb":               "<hex_bytes>", // Raw RPMB partition image for types {2, 3, 4, 7} (FUN_1403e7e60)
 *     "ufs_keys":           "<hex_bytes>", // Kirin 30-slot UFS inline crypto table for type 1
 *     "ufs_master_key":     "<hex_bytes>", // Kirin UFS master key
 *     "ufs_keys_algorithm": 0 | 1,         // Unwrap cipher selector with IV 0x123456789abcdef0...
 *     "fbe2_ca_mk":         true | false   // Kirin FBE2 CA master key mode flag
 *   }
 */

typedef enum EAndroidSoCPlatform {
    SOC_PLATFORM_GENERIC_OR_EXYNOS = 0,
    SOC_PLATFORM_HISILICON_KIRIN   = 1, /* Requests: 7 = fbe2_ca_mk, 8 = ufs_keys; KDF algo = 0 */
    SOC_PLATFORM_MEDIATEK          = 2, /* Requests: 0..5, 9, 10 = BROM/SEJ keys; 6 = rpmb     */
    SOC_PLATFORM_UNISOC_SPREADTRUM = 3  /* KDF algo = 6 (hwkey_derive_versioned_v2)            */
} EAndroidSoCPlatform;

typedef struct CPhysicalCryptoEngine CPhysicalCryptoEngine;
typedef struct CPhysicalCryptoEngineVtbl {
    void *(*deriveHardwareKey)(CPhysicalCryptoEngine *self, void *out_qbytearray,
                               uint32_t algo_id, const void *params_qlist); /* [0] +0x00: FUN_1403e7d20 */
    void *(*dtor)(CPhysicalCryptoEngine *self, uint32_t flags);             /* [1] +0x08 */
    int   (*getDefaultTeeType)(const CPhysicalCryptoEngine *self);          /* [2] +0x10 */
} CPhysicalCryptoEngineVtbl;

struct CPhysicalCryptoEngine {
    const CPhysicalCryptoEngineVtbl *vftable;       /* +0x00 */
    void                            *qjson_obj_d;   /* +0x08..+0x17: QJsonObject ("crypto_engine", "rpmb", "ufs_keys") */
    void                            *qjson_obj_o;
    uint8_t                          is_initialized;/* +0x18 (FUN_1403e86c0 / FUN_1403e86d0) */
};

typedef struct CAndroidDecryptPlatform {
    CPhysicalCryptoEngine *engine_ptr;              /* +0x00: std::shared_ptr<CPhysicalCryptoEngine> */
    void                  *ref_control_block;       /* +0x08 */
} CAndroidDecryptPlatform;

/* ============================================================================
 * 1B. REE - TEE HARDWARE BRIDGE & 7 SUPPORTED TRUSTZONE / TEE ENVIRONMENTS
 *     Source: qme\src\qunlocking\AndroidDecrypt.cpp & AndroidDecryptTee.h
 * ============================================================================ */

/* Hardware TEE selector returned by CPhysicalCryptoEngine (FUN_1403ecf60 [ev_ac97f757...]) */
typedef enum EAndroidTeeType {
    ANDROID_TEE_NONE_0          = 0, /* Software-only / REE -> CAndroidDecryptTee (0x38 B)            */
    ANDROID_TEE_TRUSTEDCORE_1   = 1, /* Huawei HiSilicon Kirin TrustedCore (HIKM blob, 0x38 B)        */
    ANDROID_TEE_TRUSTEDCORE_2   = 2, /* Huawei HiSilicon Kirin TrustedCore v2                         */
    ANDROID_TEE_SOTER           = 3, /* MediaTek / Tencent Soter (mtkInc / tee_06, 0x60 B)            */
    ANDROID_TEE_TRUSTKERNEL_T6  = 4, /* TrustKernel T6 (MediaTek / Unisoc FSS meta./block0., 0x70 B)  */
    ANDROID_TEE_TRUSTONIC_KINIBI= 5, /* Trustonic Kinibi / t-base (UUID trustlets + MDFPP, 0xA8 B)    */
    ANDROID_TEE_NONE_6          = 6, /* Fallback -> Current TEE: None                                 */
    ANDROID_TEE_FUCHSIA_OPTEE   = 7, /* OP-TEE / Trusty / Beanpod (RPMB + dirf.db + SSK, 0x60 B)      */
    ANDROID_TEE_UNISOC_TRUSTOS  = 8, /* Unisoc / Spreadtrum TrustOS (teecfg + versioned_v2, 0x50 B)   */
    ANDROID_TEE_SAMSUNG_TEEGRIS = 9  /* Samsung Exynos Teegris (tzGetKeyEx + KEYMST + MDFPP, 0xA0 B)  */
} EAndroidTeeType;

typedef struct CAndroidDecryptTee CAndroidDecryptTee;
typedef struct CAndroidDecryptTeeVtbl {
    void *(*dtor)(CAndroidDecryptTee *self, uint32_t flags);                 /* [0] +0x00 */
    bool  (*initialize)(CAndroidDecryptTee *self);                           /* [1] +0x08 */
    bool  (*transformFscryptKey)(CAndroidDecryptTee *self, void *in, void *out); /* [2] +0x10 (e.g. Kirin FBE2 UFS/Kernel) */
    bool  (*getGatekeeperHmacKey)(CAndroidDecryptTee *self, void *gk_params);/* [3] +0x18 */
    bool  (*getAesKeyMaterial)(CAndroidDecryptTee *self, void *km_blob, void *params, void *out); /* [4] +0x20 */
    bool  (*getRsaKeyMaterial)(CAndroidDecryptTee *self, void *km_blob, void *rsa_out);           /* [5] +0x28 */
    bool  (*inspectKeymasterBlobInfo)(CAndroidDecryptTee *self, void *km_blob_info);              /* [6] +0x30 */
} CAndroidDecryptTeeVtbl;

/* ============================================================================
 * 2. FULL-DISK ENCRYPTION (FDE - dm-crypt / crypt_mnt_ftr) & MEDIATEK LBA QUIRK
 *    Source: CFullDisk (FUN_140456590 [ev_446b885a...], FUN_1404552d0 [ev_fb5040ec...])
 *            BlockDecryptor.cpp (FUN_140469650 vs FUN_140469880)
 * ============================================================================ */

#define ANDROID_FDE_CRYPT_MNT_MAGIC    0xD0B5B1C4U /* Signed int32: -0x2f4a4e3c */
#define ANDROID_FDE_MIN_FOOTER_SIZE    0x00000930U /* 2,352 bytes */
#define ANDROID_FDE_MAX_KEY_SIZE       0x00000030U /* 48 bytes */
#define ANDROID_FDE_MAX_KM_BLOB_SIZE   0x00000800U /* 2,048 bytes */

/* Standard AOSP crypt_mnt_ftr header fields validated by FUN_140456590 */
#pragma pack(push, 1)
typedef struct SAndroidCryptMntFtrHeader {
    uint32_t magic;               /* +0x00: 0xD0B5B1C4 */
    uint16_t major_version;       /* +0x04: 1 */
    uint16_t minor_version;       /* +0x06: 0..3 */
    uint32_t ftr_size;            /* +0x08: 0x910 or 0x930 ((ftr_size - 0x910) & 0xFFFFFFDF == 0) */
    uint32_t flags;               /* +0x0C */
    uint32_t keysize;             /* +0x10: Multiple of 16, <= 0x30 */
    uint32_t crypt_type;          /* +0x14: 0=Password, 1=Default, 2=Pattern, 3=PIN */
    uint64_t fs_size;             /* +0x18: Total encrypted filesystem sectors (>= encrypted_upto) */
    uint32_t failed_decrypt_count;/* +0x20 */
    char     crypto_type_name[64];/* +0x24: e.g., "aes-cbc-essiv:sha256" */
} SAndroidCryptMntFtrHeader;
#pragma pack(pop)

/* CFdeBlockDecryptor vs CFdeMtkBlockDecryptor (BlockDecryptor.cpp)
 * Standard AOSP ESSIV input = relative_sector_index (param_3)
 * MediaTek FDE ESSIV input  = partition_start_lba (*(int64_t*)(self + 0x10)) + relative_sector_index */
typedef struct CFdeBlockDecryptorLayout {
    const void        *vftable;             /* +0x00: 0x141cf3c88 (Standard) / 0x141cf3c98 (MediaTek) */
    uint64_t           sector_size;         /* +0x08: Typically 512 (0x200) or 4096 (0x1000) */
    int64_t            mtk_partition_lba;   /* +0x10: Added to sector index ONLY in CFdeMtkBlockDecryptor */
    MsvcStdString      master_key;          /* +0x18..+0x30: Raw disk AES master key */
    MsvcStdString      essiv_sha256_key;    /* +0x38..+0x50: SHA-256(master_key) for ESSIV AES-ECB */
} CFdeBlockDecryptorLayout;

/* ============================================================================
 * 3. FILE-BASED ENCRYPTION (FBE - vold) & SYNTHETIC PASSWORD (.spblob / .secdis)
 *    Source: FUN_1403efcc0, FUN_140452ba0, FUN_140451040, FUN_1404548f0
 * ============================================================================ */

#define KM_TAG_APPLICATION_ID          0x90000259U
#define KM_TAG_APPLICATION_DATA        0x900002BCU
#define KM_TAG_NONCE                   0x900003E9U
#define SPBLOB_EXT_PWD_LE              0x6477702EU /* ".pwd" */

/* 4-tier FBE Key Installation Sequence in FUN_1403efcc0 (ev_f96395fc...) */
typedef enum EFbeKeyHierarchyStage {
    FBE_STAGE_METADATA_KEY        = 0, /* /metadata/vold/metadata_encryption/key */
    FBE_STAGE_GLOBAL_DE_KEY       = 1, /* /data/unencrypted/key (enablefilecrypto) */
    FBE_STAGE_INIT_USER0_DE_KEY   = 2, /* /data/misc/vold/user_keys/de/0 */
    FBE_STAGE_PER_USER_CE_KEY     = 3  /* /data/misc/vold/user_keys/ce/{uid}/current */
} EFbeKeyHierarchyStage;

/* ============================================================================
 * 4. LINUX FSCRYPT 8-VARIANT INODE & FILENAME CONTEXTS (Ext4 / F2FS / Samsung / Huawei)
 *    Source: qme\src\qunlocking\CryptContext.cpp (FUN_140492de0 [ev_bfe6cdc3...])
 * ============================================================================ */

typedef enum EFscryptContextVariant {
    FSCRYPT_CTX_V1_STD_0          = 0, /* Standard fscrypt v1 (0x58 B, Vft=0x141cf7590) */
    FSCRYPT_CTX_V1_STD_1          = 1, /* Standard fscrypt v1 + inode/flags (0x80 B, Vft=0x141cf7700) */
    FSCRYPT_CTX_V1_STD_2          = 2, /* Standard fscrypt v1 + block param (0x88 B, Vft=0x141cf7750) */
    FSCRYPT_CTX_V1_SAMSUNG_EXT4   = 3, /* CCryptContextV1SamsungExt4 (0x88 B, Vft=0x141cf77a0) */
    FSCRYPT_CTX_V1_SAMSUNG_F2FS   = 4, /* CCryptContextV1SamsungF2fs (0x80 B, Vft=0x141cf77f0) */
    FSCRYPT_CTX_V2_HKDF_5         = 5, /* Standard fscrypt v2 HKDF-SHA512 (0x60 B, Vft=0x141cf7630) */
    FSCRYPT_CTX_V2_HKDF_6         = 6, /* Standard fscrypt v2 HKDF-SHA512 + salt/nonce (0x90 B, Vft=0x141cf76a0) */
    FSCRYPT_CTX_HUAWEI_FBE2       = 7  /* CCryptContextHuawei AES-256-GCM + 30-slot UFS (0xD0 B, Vft=0x141cf7890) */
} EFscryptContextVariant;

#define FSCRYPT_MODE_AES_256_XTS       1U
#define FSCRYPT_MODE_AES_256_CTS       4U
#define HUAWEI_UFS_KEY_TABLE_BYTES     0x0780U /* 1,920 bytes = 30 slots * 64 bytes (BKDR hash * 0x83 % 30) */

/* Huawei Custom Extended xattr payload (0x50 bytes + 12-byte GCM IV) in FUN_1404939d0 (ev_56270a89...) */
typedef struct SHuaweiFscryptContextFields {
    uint8_t  wrapped_inode_key[64]; /* +0x44..+0x83: 64-byte AES-256-GCM encrypted per-file key */
    uint8_t  gcm_auth_tag[16];      /* +0x84..+0x93: 16-byte GCM tag */
    uint8_t  gcm_iv[12];            /* +0x94..+0x9F: 12-byte GCM IV */
    uint32_t ufs_slot_hash;         /* +0xA8: Computed BKDR hash (h = h * 0x83 + key[i]) */
} SHuaweiFscryptContextFields;

/* ============================================================================
 * 5. SOC HARDWARE KEYMASTER BLOBS (HUAWEI HIKM, SAMSUNG MDFPP, OP-TEE RPMB)
 * ============================================================================ */

#define HUAWEI_HIKM_BLOB_MAGIC         0x48494B4DU /* 'HIKM' (FUN_140465b60 [ev_b25d931f...]) */
#define OPTEE_RPMB_JEDEC_FRAME_BYTES   0x00000100U /* 256-byte RPMB frame step (FUN_14048ab20 [ev_cc9b7926...]) */

/* Huawei HiSilicon Kirin TrustedCore Keymaster Blob Header (FUN_140465b60) */
#pragma pack(push, 1)
typedef struct SHuaweiTrustedCoreHikmHeader {
    uint8_t  outer_hmac_sha256[32]; /* +0x00..+0x1F */
    uint8_t  outer_iv[16];          /* +0x20..+0x2F */
    uint32_t magic;                 /* +0x30: 0x48494B4D ('HIKM') */
    uint32_t version;               /* +0x34 */
    uint32_t keydata_offset;        /* +0x38: Offset to inner HIKM + 16B IV + 4B len + ciphertext */
    uint32_t unknowndata_offset;    /* +0x3C */
    uint32_t keyparams_offset;      /* +0x40: Must equal keydata_offset + 24 + keydata_size */
} SHuaweiTrustedCoreHikmHeader;
#pragma pack(pop)

/* ============================================================================
 * 6. PHYSICAL & BACKUP VERIFICATION MODES (CPhysicalCracker Modes 2..9)
 *    Source: qme\src\qunlocking\PhysicalCracker.cpp (FUN_1403d9e00 & FUN_1403dcf60)
 * ============================================================================ */

typedef enum EAndroidPhysicalVerifyMode {
    PHYS_MODE_UNSUPPORTED                 = 0,
    PHYS_MODE_FBE_NON_SYNTHETIC_GK1       = 2, /* GPU: testFbeNonSynthetic (HMAC-SHA256 Gatekeeper) */
    PHYS_MODE_FBE_NON_SYNTHETIC_GK2       = 3, /* GPU: testFbeNonSynthetic2 (Salted SHA256 + Gatekeeper) */
    PHYS_MODE_FBE_SYNTHETIC_GK1           = 4, /* GPU: testFbeSynthetic (scrypt + user-gk-authentication HMAC) */
    PHYS_MODE_FBE_SYNTHETIC_GK2           = 5, /* GPU: testFbeSynthetic2 (scrypt + 2-stage Gatekeeper HMAC) */
    PHYS_MODE_FBE_SYNTHETIC_NO_GATEKEEPER = 6, /* CPU-ONLY: scrypt + application-id/secdis SHA512 + spblob AES-GCM */
    PHYS_MODE_FDE_SCRYPT                  = 7, /* GPU: testFdeScrypt (double scrypt -> 32B scrypted_ikey) */
    PHYS_MODE_FDE_SCRYPT_KEYMASTER_RSA    = 8, /* CPU-ONLY: scrypt -> 256B raw RSA-2048 -> scrypt -> scrypt */
    PHYS_MODE_FDE_LEGACY_PBKDF2           = 9  /* Unsupported legacy Android 4.x FDE */
} EAndroidPhysicalVerifyMode;

/* ============================================================================
 * 6B. END-TO-END ACQUISITION, SOC KEY EXTRACTION, SCHEDULER & FS MOUNT LAYERS
 *     (Modules 12..17 carved from MOBILeditForensic.exe.c)
 * ============================================================================ */

/* Kirin Bootloader Fastboot Hook Command IDs (FUN_1403de820 in 13_soc_hardware_key_manager_and_kirin.c) */
#define KIRIN_FASTBOOT_CMD_DERIVE_KEY  0x00001000U /* Hardware key derivation via DX_UTIL_CmacDeriveKey */
#define KIRIN_FASTBOOT_CMD_UFS_MASTER  0x00001001U /* Extract 0x30-byte UFS inline crypto master key    */
#define KIRIN_FASTBOOT_CMD_UFS_SLOTS   0x00001002U /* Extract 0x780-byte (1920B, 30-slot) UFS key table */

/* Unisoc / Spreadtrum Hardware Key Derivation Selector (FUN_1404071a0 in 14_soc_mtk_unisoc_exynos_and_packages.c) */
#define UNISOC_CRYPTO_ENGINE_KEY_TYPE  6U          /* hwkey_derive_versioned_v2 via plugin vft[+0x38]   */

/* Live Device On-Device Agent Protocol (FUN_1404101f0 / FUN_140410490 in 15_live_device_agent_and_cve_extractor.c) */
#define ANDROID_LIVE_AGENT_TMP_DIR     "/data/local/tmp/compelson_data"
#define ANDROID_LIVE_AGENT_SO_NAME     "android_decrypt_main.so"

/* Device-backed CryptoEngine hierarchy (13 & 14):
 *   CCryptoEngine -> CDeviceCryptoEngine (FUN_1403e7a30, caches live derivations into "crypto_engine")
 *     ├── CKirinCryptoEngine      (FUN_1403de2d0, fastboot "getvar:rescue_version%1%2" hook)
 *     ├── CMtkCryptoEngine        (FUN_140406e40, Qt plugin "MTK" RPMB + BROM/SEJ derivation)
 *     └── CSpreadtrumCryptoEngine (FUN_140407100, Qt plugin "SPD" bootloader derivation)
 */
typedef struct CDeviceCryptoEngineLayout {
    const void *vftable;             /* +0x00: CDeviceCryptoEngine / CKirin / CMtk / CSpreadtrum vftable */
    void       *qjson_obj_d;         /* +0x08..+0x17: Live-populated QJsonObject ("version": 1, ...)     */
    void       *qjson_obj_o;
    uint8_t     is_initialized;      /* +0x18 */
    uint8_t     _pad19[7];
    void       *device_source_ptr;   /* +0x20: std::shared_ptr<CDeviceSource / CMtkSource / CSpreadtrumSource> */
    void       *device_source_ctrl;  /* +0x28 */
} CDeviceCryptoEngineLayout;

/* ============================================================================
 * 7. REA EVIDENCE-BACKED FUNCTION SYMBOL ALIASES (FULL END-TO-END PIPELINE 01..17)
 * ============================================================================ */

/* CPhysicalCryptoEngine & 3-Platform SoC Bridge (01_crypto_engine_and_platform.c) */
#define CPhysicalCryptoEngine_deriveFromJsonMap     FUN_1403e7d20
#define CPhysicalCryptoEngine_getExtraDataRpmbOrUfs FUN_1403e7e60
#define CPhysicalCryptoEngine_getTeeType            FUN_1403e8720
#define AndroidDecryptPlatform_derivePlatformKey    FUN_140415510
#define AndroidDecryptPlatform_getMediatekData      FUN_1404156c0

/* ev_ac97f7576765be9f3ce23e54cf140114a2227bf884088a71531f0ecd309e4157 */
#define AndroidDecrypt_initAndDetectTee             FUN_1403ecf60
/* ev_f96395fc72b5b047fd2e137bb3f984e7552218124afba8c229b6708a006577e6 */
#define AndroidDecrypt_unlockFbeHierarchy           FUN_1403efcc0
/* ev_446b885a16c2f5bc8e430a78632c34d50948e8ca2edc71663a6baf16a3986c93 */
#define CFullDisk_parseCryptoFooter                 FUN_140456590
/* ev_fb5040ec3a0435d33774db09aedab8ec1899bb3803fb091498e31d2c700d126f */
#define CFullDisk_deriveScryptKeymasterKey          FUN_1404552d0
/* ev_12e6c4b4cb3ec6104c48f2466e7031b50fc82a3ec82defde86b208952d00c2af */
#define CFdeBlockDecryptor_decryptSector            FUN_140469650
/* ev_c4d195917d8e27d9d0bc4e5c665fe542f62ea37512b2acc6a57490f4a57cb640 */
#define CFdeMtkBlockDecryptor_decryptSector         FUN_140469880
/* ev_80ff821205058680511289aecf87a1d86aa6681d58c0af5bc1c55ee92479a7cb */
#define CFileBased_decryptVoldUserKey               FUN_140452ba0
/* ev_e8f52adc7c998acf534a5b7b53c2e170380298e98cd2d69145b40d1c05d1e012 */
#define CFileBased_loadSyntheticPasswordFiles       FUN_140451040
/* ev_e21a66e5635640dc7b615a8942f774e4cdcbe4047203d1f73e18db99fedfa0ca */
#define CFileBased_unwrapSpblobToFbeKey             FUN_1404548f0
/* ev_bfe6cdc39e79541f07302c1389282ee4286d4ee7ea2948962166bf519a05a767 */
#define CryptContext_createFromXattrType            FUN_140492de0
/* ev_6ce68baa8c72c960a959c5a4fa62be574d00f7105eba3b2868e85d8ce9d7790d */
#define CCryptContextV2_deriveHkdfSha512            FUN_1404948c0
/* ev_05b437af4feda993c7c6ba910134cea1efe2e8004679d606b816fa83b3fb935c */
#define CCryptContextV1Samsung_deriveInodeKey       FUN_140494340
/* ev_56270a89315b005ebcb134da92cb32e5e01905ab3772f16d2adc651c77129145 */
#define CCryptContextHuawei_unwrapAndSelectUfsSlot  FUN_1404939d0
/* ev_04ee3c0c6d0399d45c851d45e1c322a5dc4660854decb45783dcc42cc91fc072 */
#define CCryptContext_decryptFilenameCts            FUN_140493770
/* ev_ecd7788dbe172cdc71d79d954083f98879cc3cc52674a52837883d226a3778ed */
#define MdfppKeymaster_decryptKeyBlob               FUN_14048c670
/* ev_b25d931f7a568d6fa0f663a3c33bf4d06c9801baad81362c91d83520bd7baf8b */
#define TrustedCore_parseHikmBlob                   FUN_140465b60
/* ev_cc9b792687650f1a6287322fe082ff3716ffff24f43ffa7403f5c45a7901e0df */
#define OpTeeRpmb_decryptFileFrames                 FUN_14048ab20
/* ev_f811974f91f6b8398c5060cd9633082e0d7e2ffd02df936f3d93e191c12ebb45 */
#define CPhysicalCracker_setupGpuBuffersAndArgs     FUN_1403d9e00
/* ev_5dc319ff47681c6a0570dd719c4ce4f768d06c517d035388934b280dbea06a4d */
#define CPhysicalCracker_verifyCandidateCpu         FUN_1403dcf60
/* ev_38ee69143f7c6e8524b8869cf83cbf80aafc9d1dd990f68c297088412ea07a44 */
#define CAndroidBackupCracker_setupGpuBuffers       FUN_1403d2520
/* ev_bbb2b5fefe4f1bc5efa807b5230a4e615be055b86657a120ae71b6f40455615f */
#define CMiuiPasswordCracker_loadAccessControlKeys  FUN_1403d7490

/* Modules 12..17: End-to-End Acquisition, SoC Key Extraction, Scheduler & Filesystem Mount */
#define EdlDump_connectAndNegotiateProtocol         FUN_1400dff20 /* 12_edl_dump_qualcomm.c */
#define EdlDump_openPortAndRun                      FUN_1400e0520 /* 12_edl_dump_qualcomm.c */
#define SaharaProtocol_handshakeAndUpload           FUN_1400ef7e0 /* 12_edl_dump_qualcomm.c */
#define FirehoseProtocol_configureAndRead           FUN_1400f7960 /* 12_edl_dump_qualcomm.c */
#define HardwareKeyManager_extractDeviceKeys        FUN_1403b7930 /* 13_soc_hardware_key_manager_and_kirin.c */
#define HardwareKeyManager_saveKeysJson             FUN_1403b86d0 /* 13_soc_hardware_key_manager_and_kirin.c */
#define CKirinCryptoEngine_execFastbootHook         FUN_1403de380 /* 13_soc_hardware_key_manager_and_kirin.c */
#define CKirinCryptoEngine_deriveHardwareKey        FUN_1403de600 /* 13_soc_hardware_key_manager_and_kirin.c */
#define CKirinCryptoEngine_extractUfsKeys           FUN_1403de820 /* 13_soc_hardware_key_manager_and_kirin.c */
#define KirinHack_locateCryptoCellCmacDeriveKey     FUN_1403e59d0 /* 13_soc_hardware_key_manager_and_kirin.c */
#define KirinUfsKeys_aesEcbOrCbcUnwrap              FUN_1403e7960 /* 13_soc_hardware_key_manager_and_kirin.c */
#define UnlockingPackage_queryDevicePayloads        FUN_140389670 /* 14_soc_mtk_unisoc_exynos_and_packages.c */
#define CExynosSource_loadPlugin                    FUN_140397760 /* 14_soc_mtk_unisoc_exynos_and_packages.c */
#define CMtkSource_loadPlugin                       FUN_1403b5980 /* 14_soc_mtk_unisoc_exynos_and_packages.c */
#define CMtkCryptoEngine_extractRpmb                FUN_140406f80 /* 14_soc_mtk_unisoc_exynos_and_packages.c */
#define CSpreadtrumSource_loadPlugin                FUN_1403c6780 /* 14_soc_mtk_unisoc_exynos_and_packages.c */
#define CSpreadtrumCryptoEngine_deriveHardwareKey   FUN_1404071a0 /* 14_soc_mtk_unisoc_exynos_and_packages.c */
#define CEdlSource_dumpPartitions                   FUN_1403c7ca0 /* 14_soc_mtk_unisoc_exynos_and_packages.c */
#define CAppDataExtractor_selectCveEngine           FUN_1403be340 /* 15_live_device_agent_and_cve_extractor.c */
#define CAndroidDeviceBinaryComm_startAgent         FUN_1404101f0 /* 15_live_device_agent_and_cve_extractor.c */
#define CPasswordScheduler_runAttackPipeline        FUN_140381040 /* 16_password_scheduler_generators_and_gpu.c */
#define CGpuPasswordCracker_executeOpenCl           FUN_1403cdb80 /* 16_password_scheduler_generators_and_gpu.c */
#define CPhysicalImageSource_initAndroidDecrypt     FUN_1403a5c80 /* 17_physical_image_tsk_and_f2fs_filesystem.c */
#define CF2fsFilesystem_mountAndReadSuperblock      FUN_1404ddc80 /* 17_physical_image_tsk_and_f2fs_filesystem.c */

#endif /* MOBILEDIT_ANDROID_UNLOCKING_STRUCTS_H */
