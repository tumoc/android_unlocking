/*
 * abi_layout_check.cpp
 * Compile-time ABI & memory-layout verification (sizeof & offsetof) against
 * binary evidence from MOBILeditForensic.exe v9.8.0.34378 (MSVC v143 x64).
 */
#include <stddef.h>
#include "qunlocking/qt_ghidra_compat.h"
#include "qunlocking/crypto_engine.h"
#include "qunlocking/android_decrypt_tee.h"
#include "qunlocking/AndroidDecrypt.h"
#include "qunlocking/AndroidKeystore.h"
#include "qunlocking/CryptContext.h"
#include "qunlocking/cpassword_cracker.h"
#include "qunlocking/PhysicalCracker.h"
#include "qunlocking/android_backup_cracker.h"
#include "qunlocking/candroid_device_cracker.h"
#include "qunlocking/miui_password_cracker.h"
#include "qunlocking/smart_switch_backup_cracker.h"

/* 1. Core Ghidra & Qt5 x64 stand-in primitive layouts */
static_assert(sizeof(void *) == 8, "x64 pointer size required");
static_assert(sizeof(MsvcStdString) == 0x20, "MSVC x64 std::string must be 32 bytes");
static_assert(offsetof(MsvcStdString, size) == 0x10, "MsvcStdString::size at +0x10");
static_assert(offsetof(MsvcStdString, capacity) == 0x18, "MsvcStdString::capacity at +0x18");
static_assert(sizeof(MsvcStdVectorBytes) == 0x18, "MSVC x64 std::vector must be 24 bytes");
static_assert(sizeof(MsvcStdMapHeader) == 0x10, "MSVC x64 std::map header must be 16 bytes");

static_assert(sizeof(QByteArray) == 0x08, "Qt5 x64 QByteArray is 8 bytes");
static_assert(sizeof(QString) == 0x08, "Qt5 x64 QString is 8 bytes");
static_assert(sizeof(QJsonObject) == 0x10, "Qt5 x64 QJsonObject is 16 bytes");
static_assert(sizeof(QVariant) == 0x10, "Qt5 x64 QVariant is 16 bytes");
static_assert(sizeof(QUuid) == 0x10, "Qt5 QUuid is 16 bytes");

/* 2. Module 01: CryptoEngine & SoC Platform */
static_assert(sizeof(qunlocking::CPhysicalCryptoEngine) == 0x20, "CPhysicalCryptoEngine == 0x20 B");
static_assert(sizeof(qunlocking::CKirinCryptoEngine) == 0x38, "CKirinCryptoEngine == 0x38 B");
static_assert(sizeof(qunlocking::CAndroidDecryptPlatform) == 0x10, "CAndroidDecryptPlatform == 0x10 B");

/* 3. Module 02–06: 7 TEE object sizes (make_shared total = 0x10 control block + object sizeof) */
static_assert(sizeof(qunlocking::CAndroidDecryptTeeWithRefs) == 0x28, "Base TEE object == 0x28 (+0x10 ctrl = 0x38)");
static_assert(sizeof(qunlocking::CAndroidDecryptTrustedCoreTee) == 0x28, "TrustedCore object == 0x28 (+0x10 ctrl = 0x38)");
static_assert(sizeof(qunlocking::CAndroidDecryptUnisocTrustOsTee) == 0x40, "Unisoc object == 0x40 (+0x10 ctrl = 0x50)");
static_assert(sizeof(qunlocking::CAndroidDecryptFuchsiaTee) == 0x50, "Fuchsia object == 0x50 (+0x10 ctrl = 0x60)");
static_assert(sizeof(qunlocking::CAndroidDecryptSoterTee) == 0x50, "Soter object == 0x50 (+0x10 ctrl = 0x60)");
static_assert(sizeof(qunlocking::CAndroidDecryptT6Tee) == 0x60, "T6 object == 0x60 (+0x10 ctrl = 0x70)");
static_assert(sizeof(qunlocking::CAndroidDecryptCommonTrustletsTee) == 0x58, "CommonTrustlets object == 0x58");
static_assert(sizeof(qunlocking::CAndroidDecryptTeegrisTee) == 0x90, "Teegris object == 0x90 (+0x10 ctrl = 0xA0)");
static_assert(sizeof(qunlocking::CAndroidDecryptKinibiTee) == 0x98, "Kinibi object == 0x98 (+0x10 ctrl = 0xA8)");

/* 4. Module 07 & Structs: FDE Header & BlockDecryptor */
static_assert(sizeof(SAndroidCryptMntFtrHeader) == 0x64, "SAndroidCryptMntFtrHeader packed prefix == 0x64 B");
static_assert(offsetof(SAndroidCryptMntFtrHeader, crypto_type_name) == 0x24, "crypto_type_name at +0x24");
static_assert(sizeof(CFdeBlockDecryptorLayout) == 0x58, "CFdeBlockDecryptorLayout == 0x58 B");
static_assert(offsetof(SHuaweiTrustedCoreHikmHeader, magic) == 0x30, "HIKM magic at +0x30");

/* 5. Module 09: All 8 Linux fscrypt CryptContext variants */
static_assert(sizeof(qunlocking::CCryptContextGenericBase) == 0x38, "CCryptContextGenericBase == 0x38 B");
static_assert(sizeof(qunlocking::CCryptContextV1) == 0x58, "CCryptContextV1 == 0x58 B");
static_assert(sizeof(qunlocking::CCryptContextV1_2) == 0x80, "CCryptContextV1_2 == 0x80 B");
static_assert(sizeof(qunlocking::CCryptContextV1_3) == 0x88, "CCryptContextV1_3 == 0x88 B");
static_assert(sizeof(qunlocking::CCryptContextV1SamsungExt4) == 0x88, "CCryptContextV1SamsungExt4 == 0x88 B");
static_assert(sizeof(qunlocking::CCryptContextV1SamsungF2fs) == 0x80, "CCryptContextV1SamsungF2fs == 0x80 B");
static_assert(sizeof(qunlocking::CCryptContextV2) == 0x60, "CCryptContextV2 == 0x60 B");
static_assert(sizeof(qunlocking::CCryptContextV2_2) == 0x90, "CCryptContextV2_2 == 0x90 B");
static_assert(sizeof(qunlocking::CCryptContextHuawei) == 0xD0, "CCryptContextHuawei == 0xD0 B");

/* 6. Modules 10 & 11: Unified CPasswordCracker / CGpuPasswordCracker hierarchy */
static_assert(sizeof(qunlocking::CPasswordCracker) == 0x20, "CPasswordCracker == 0x20 B");
static_assert(sizeof(qunlocking::CGpuPasswordCracker) == 0x28, "CGpuPasswordCracker == 0x28 B");
static_assert(sizeof(qunlocking::CPhysicalCracker) == 0x48, "CPhysicalCracker == 0x48 B");
static_assert(sizeof(qunlocking::CMiuiPasswordCracker) == 0x48, "CMiuiPasswordCracker == 0x48 B");
static_assert(sizeof(qunlocking::CAndroidBackupCracker) == 0xA8, "CAndroidBackupCracker == 0xA8 B");
static_assert(sizeof(qunlocking::CAndroidDeviceCracker) == 0x58, "CAndroidDeviceCracker == 0x58 B");
static_assert(sizeof(qunlocking::CSmartSwitchBackupCracker) == 0x30, "CSmartSwitchBackupCracker == 0x30 B");
