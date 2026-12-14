# README.md — Bản đồ tái tạo C++ (android_unlocking)

Tái tạo mã C++ từ 11 tệp `.c` Ghidra trong `../src/` (953 block `/* [VA: */`),
cắt từ **MOBILeditForensic.exe v9.8.0.34378** (MSVC v143 x64, Qt5 + OpenSSL 1.1 + OpenCL).
Đơn vị biên dịch gốc: `c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\*.cpp`
(xác định qua literal `QMessageLogger` trong thân hàm).

Quy ước: xem **STYLE_GUIDE.md**. Header chung: `include\qunlocking\`.

## Bảng ánh xạ .c → .cpp

| # | Tệp nguồn (../src/) | Functions | Đơn vị gốc → .cpp (thư mục này) | Trạng thái |
| :-- | :-- | :-- | :-- | :-- |
| 01 | `01_crypto_engine_and_platform.c` | 28 | `CryptoEngine.cpp` (13 hàm), `AndroidDecryptPlatform.cpp` (15 hàm) | ✅ XONG |
| 02 | `02_ree_tee_orchestrator.c` | 242 | `AndroidDecrypt.cpp` (123 + 2 REA + 1 FID), `AndroidDecryptRee.cpp` (53 + 1 FID), `AndroidDecryptOperations.cpp` (66) (+ `AndroidDecryptTee.h` → `include\qunlocking\android_decrypt_tee.h`) | ✅ XONG |
| 03 | `03_tee_huawei_kirin_trustedcore.c` | 15 | `AndroidDecryptTrustedCoreTee.cpp` (16 hàm = 15 VA + 1 REA banner) | ✅ XONG |
| 04 | `04_tee_samsung_teegris_kinibi_mdfpp.c` | 49 | `AndroidDecryptKinibiTee.cpp` (14), `AndroidDecryptTeegrisTee.cpp` (14), `AndroidDecryptMdfppKeymaster.cpp` (7 + 1 REA), `AndroidDecryptTrustonicTrustlets.cpp` (14) | ✅ XONG |
| 05 | `05_tee_mtk_unisoc_soter_t6_trustos.c` | 46 | `AndroidDecryptSoterTee.cpp` (6), `AndroidDecryptT6Tee.cpp` (17), `AndroidDecryptUnisocTrustOsTee.cpp` (23) | ✅ XONG |
| 06 | `06_tee_optee_trusty_rpmb_avb.c` | 256 | `AndroidDecryptTrustlet.cpp` (4), `AndroidDecryptFuchsiaTee.cpp` (61), `AndroidDecryptAvb.cpp` (6), `AndroidDecryptTrustyKeymaster.cpp` (163 + 3 FID), `AndroidDecryptOpTeeRpmb.cpp` (22 + 1 REA) | ✅ XONG |
| 07 | `07_fde_fulldisk_and_mtk_lba.c` | 44 | `CFullDisk.cpp` (20 + 2 REA + 2 FID), `BlockDecryptor.cpp` (6 + 2 REA, gồm cả `CFbeMetadataBlockDecryptor`), `PhysicalEncryptionInfo.cpp` (18 + 1 FID) | ✅ XONG |
| 08 | `08_fbe_synthetic_and_keystore_all.c` | 155 | `CFileBased.cpp` (53 + 3 REA + 1 FID), `AndroidKeystore.cpp` (102 + 4 FID: `CAndroidPhysicalImageKeystore` + `CAndroidDeviceKeystore`) | ✅ XONG |
| 09 | `09_fscrypt_8variants_contexts.c` | 44 | `CryptContext.cpp` (49 hàm = 44 VA + 5 REA/RECOVERED banner) | ✅ XONG |
| 10 | `10_physical_verifier_modes_ref.c` | 21 | `PhysicalCracker.cpp` (23 hàm = 21 VA + 2 REA banner) | ✅ XONG |
| 11 | `11_logical_backups_and_live_adb_ref.c` | 53 | `AndroidBackupCracker.cpp` (10 + 1 REA), `CAndroidDeviceCracker.cpp` (5), `MiuiAppLockCracker.cpp` (30 + 1 REA), `CSmartSwitchBackupCracker.cpp` (8) | ✅ XONG |

**Tổng: 953 hàm** (đếm marker `/* [VA:` — README_MODULES.md ghi 974 cho toàn
workspace gốc, bao gồm cả hàm ngoài 11 tệp này).

## Header chung (`include\qunlocking\`)

| Header | Nội dung |
| :-- | :-- |
| `crypto_engine.h` | `CPhysicalCryptoEngine` (`0x20` B, JSON hardware oracle, vft [0] `deriveHardwareKey` / [1] dtor / [2] `getDefaultTeeType`), `CKirinCryptoEngine` (`0x38` B), `CAndroidDecryptPlatform` (`0x10` B + `EngineRef`, `EngineControlBlockVtbl`, `ParsedKeyBits`), Qt5 x64 value-layout stand-ins + `QList<T>` |
| `android_decrypt_tee.h` | `CAndroidDecryptTee` — interface pure-virtual chung của 7 TEE, vft slot map [0] dtor, [1] `initialize`, [2] `transformFscryptKey`, [3] `getGatekeeperHmacKey`, [4] `getAesKeyMaterial`, [5] `getRsaKeyMaterial`, [6] `inspectKeymasterBlobInfo` |
| `AndroidDecrypt.h` | `CAndroidDecryptTeeWithRefs` (`0x28` B), `CAndroidDecryptCommonTrustletsTee` (`0x58` B), 7 lớp con TEE (`Fuchsia`, `Kinibi`, `Soter`, `T6`, `Teegris`, `TrustedCore`, `UnisocTrustOs`), `CAndroidDecryptOperations`, `CAndroidDecrypt` |
| `AndroidKeystore.h` | `CKeystoreStore`, `CAndroidPhysicalImageKeystore`, `CAndroidDeviceKeystore`, factory `createAndroidKeystore` |
| `CryptContext.h` | `CCryptContextGenericBase` (`0x38` B) + 8 biến thể Linux fscrypt (`V1`, `V1_2`, `V1_3`, `V1SamsungExt4`, `V1SamsungF2fs`, `V2`, `V2_2`, `Huawei` — khớp chính xác kích thước cấp phát `0x58..0xD0` B) |
| `cpassword_cracker.h` | Base thống nhất `CPasswordCracker` (`0x20` B, `#pragma pack(4)` cho vùng `+0x0C..+0x13`) & `CGpuPasswordCracker` (`0x28` B, `+0x20` GPU context map) + helpers atomic refcount `shared_ptr` dùng chung cho cả cụm 10 và 11 |
| `PhysicalCracker.h` | `CPhysicalCracker : CGpuPasswordCracker` (`0x48` B, Modes 2..9 OpenCL + CPU verifier) & `GpuCrackerInit` |
| `android_backup_cracker.h` | `CAndroidBackupCracker : CGpuPasswordCracker` (`0xA8` B, ADB `.ab` PBKDF2 dual-salt) & `CAndroidBackupGpuCtx` |
| `candroid_device_cracker.h` | `CAndroidDeviceCracker : CPasswordCracker` (`0x58` B, live-ADB device cracker + `"huawei"` probe) |
| `miui_password_cracker.h` | `CMiuiPasswordCracker : CGpuPasswordCracker` (`0x48` B, Xiaomi MIUI AppLock password/pattern) & `CMiuiGpuCtx` |
| `smart_switch_backup_cracker.h` | `CSmartSwitchBackupCracker : CPasswordCracker` (`0x30` B, `"smartswitch"` probe) & `CUnlockingPackage` (`QObject` moc wrapper) |
| `qt_ghidra_compat.h` | Qt5 x64 value-layout stand-ins (`8`-byte `d`-pointer ABI, `QArrayData::sharedNull()` mặc định cho `QByteArray`/`QString`), `QJson*`, `QDataStream`, `QCryptographicHash`, `QTextStream`, `QList<T>` dùng chung cho toàn bộ 29 `.cpp` khi build không cần Qt5 SDK |

## Hệ thống Build CMake & Kiểm thử (CTest)

Dự án đi kèm cấu hình CMake + Ninja cho **MSVC v143 x64** (`CMakeLists.txt`, `CMakePresets.json`, `vcpkg.json`) cùng lớp runtime tự chứa (`runtime/`) dựa trên Windows CNG (`bcrypt.lib`) và Windows SDK SQLite3 (`winsqlite3.lib`), cho phép biên dịch, liên kết `/WHOLEARCHIVE` và chạy kiểm thử ngay trên Windows mà không cần tải phụ thuộc ngoài:

| Thành phần | Vai trò |
| :-- | :-- |
| `CMakeLists.txt` & `CMakePresets.json` | Preset `windows-msvc-x64` định nghĩa `qunlocking_objs` (29 `.cpp`), `qunlocking_abi_check` (35+ `static_assert` `sizeof`/`offsetof`), thư viện tĩnh `qunlocking` (`qunlocking.lib`), và test runner `qunlocking_tests` (`qunlocking_tests.exe`) |
| `vcpkg.json` | Manifest tùy chọn (`openssl`, `sqlite3`, `qt5-base`) khi tắt `QUNLOCKING_USE_BUNDLED_RUNTIME=OFF` để liên kết với SDK ngoài |
| `runtime/cng_primitives.h` & `runtime/openssl_cng_compat.cpp` | Tầng tương thích OpenSSL 1.1 C API (56 hàm `EVP_*`, `HMAC`, `PKCS5_PBKDF2_HMAC*`, `EVP_PBE_scrypt` RFC 7914, `AES_*`, `CMAC_*`, `SHA*`, `CRYPTO_memcmp`) cài đặt trên `bcrypt.lib` + AES-128/256-XTS (NIST SP 800-38E) + AES-CBC-CTS CS3 (NIST SP 800-38A) + AES-GCM + AES-CMAC (NIST SP 800-38B) |
| `runtime/msvc_string_abi.h` | Thực thi chuẩn ABI `MsvcStdString` (`0x20` B, SSO `<= 15`, cấp phát aligned 32-byte `[ptr - 8] = raw` khi `>= 0x1000` khớp `FUN_1400d2ac0`) |
| `runtime/qt_minimal_runtime.cpp` | Cài đặt tối giản Qt5 ABI (`QArrayData`, `QByteArray`, `QString`, `QUuid`, `QVariant`, bộ parser/serializer `QJsonDocument`/`QJsonObject`/`QJsonArray`, `QDataStream`, `QCryptographicHash`, `QListData`, `QMapDataBase`, `QHashData`, `QTextStream`) |
| `runtime/ext_symbols_runtime.cpp` & `runtime/ext_alternatenames.inc` | Cầu nối symbol liên kết ngoài vùng `android_unlocking`: `qutils::AES` (`FUN_1405db*`), `EncryptionUtils` CMAC/HKDF/HMAC (`FUN_1405e0*`), SipHash-2-4 (`FUN_140494f50`), 9 bảng `CCryptContext*_vftable` nối trực tiếp vào phương thức tái tạo trong `CryptContext.cpp`, `BlockDecryptor` ctors và các directive `/alternatename:` |
| `tests/abi_layout_check.cpp` & `tests/qunlocking_tests.cpp` | Kiểm tra tĩnh ABI layout + 8 bộ kiểm thử CTest đầu-cuối (82 phép kiểm tra mật mã & pháp y) liên kết với `/WHOLEARCHIVE:qunlocking.lib` |

### Lệnh biên dịch & chạy CTest (Developer Command Prompt / `vcvars64.bat`)

```bat
cmake --preset windows-msvc-x64
cmake --build --preset windows-msvc-x64
ctest --preset windows-msvc-x64 --output-on-failure
```

### 8 bộ kiểm thử CTest (`8/8` PASS — 82 checks)

1. `qunlocking.abi_and_runtime` — Layout ABI x64, `MsvcStdString` SSO & heap `> 0xFFF`, `QJsonDocument`, OpenSSL/CNG SHA-256, PBKDF2, RFC 7914 `scrypt`.
2. `qunlocking.module01_platform` — `CPhysicalCryptoEngine` JSON hardware key oracle (`"kirin980"` / `"exynos9820"`), `CAndroidDecryptPlatform` refcounting & key hex parser.
3. `qunlocking.module03_hikm` — Giải mã blob Huawei Kirin TrustedCore `HIKM` (`"file_enc_key_data"`, HKDF + AES-GCM unwrap).
4. `qunlocking.module06_avb_rpmb` — Xác thực chữ ký header AVB (`AVB0`) và khung OP-TEE RPMB (`"OPTE"` / `"FSHT"` HMAC-SHA256).
5. `qunlocking.module07_fde_footer` — Parse & giải mã master key Android FDE `crypt_mnt_ftr` (`0xD0B5B1C4`, scrypt/PBKDF2 + AES-CBC) & negative test magic sai.
6. `qunlocking.module07_block_crypt` — Giải mã sector LBA qua `CFdeBlockDecryptor` (AES-CBC + ESSIV SHA-256) và `CFbeMetadataBlockDecryptor`.
7. `qunlocking.module09_fscrypt_xts` — Dẫn xuất khóa Linux `fscrypt` v1 (`AES-128-ECB` per-file key derivation), giải mã nội dung `AES-256-XTS` & tên tệp `AES-256-CBC-CTS` + base32 `"ABCDEFGHIJKLMNOPQRSTUVWSYZ456789"`.
8. `qunlocking.module09_huawei_fbe2` — Huawei FBEv2 `CCryptContextHuawei::unwrapAndSelectUfsSlot` (HKDF slot key + AES-GCM unwrap) & dẫn xuất IV/key theo inode.

### Device harness (Phase 1 — manifest-driven dispatch plan)

| Tệp | Vai trò |
| :-- | :-- |
| `tools/gen_device_manifest.ps1` | Sinh `tests/device_manifest.json` từ `../Danh_Sach_Thiet_Bi_Va_Chip_Mo_Khoa.xlsx` (3 sheet): `soc_matrix[]` (31 họ SoC/TEE → `EAndroidTeeType` + engine MOBILedit + cơ chế mã hóa), `devices[]` (54 thiết bị), `coverage{}`. Thuần ASCII (chuẩn hóa dấu tiếng Việt khi match), ghi UTF-8 no-BOM, tự decode `\u0026/\u0027/\u003e` vì parser JSON runtime tối giản không hỗ trợ `\uXXXX`. |
| `tests/device_manifest.json` | Dữ liệu sinh ra (commit kèm). Chạy lại generator khi xlsx đổi: `powershell -ExecutionPolicy Bypass -File tools\gen_device_manifest.ps1`. |
| `tests/device_harness.cpp` | Target `qunlocking_device_tests` — nạp manifest bằng `QJsonDocument`, khớp thiết bị ↔ dòng SoC (word-token overlap), rồi lập **dispatch plan** cho từng thiết bị: `TEE codes` (SoC-explicit ưu tiên, device-keyword fallback — ghi nguồn `origin=soc:\|dev:`) → lớp TEE (`kTeeDispatch`: m02…m06 theo `EAndroidTeeType`) → cơ chế (`kMechDispatch`: FDE→m07, FBE→m08, FBE2→m08+m09, FSCRYPT→m09, SCRYPT→m10, BACKUP/LIVE_ADB→m11) → cổng `status` (applies / plugin / limited / none). In báo cáo từng thiết bị + coverage đối chiếu khối `coverage{}` + regression guards (TrustedCore v1/v2, SEP/CKeyBag). |

Chạy: `qunlocking_device_tests [manifest_path] [device_idx]` — CTest
`qunlocking.device_harness` (374 checks, `matched=54/54`, `dispatchable=47`,
`blocked=7` weaver/SEP/flagship-mới). Artifact bytes chưa nối — chỗ nối là
`[STUB] artifact load` trong `build_plan` (chờ decode `.rep`/`.gbf` hoặc
golden files); Phase 2 giữ nguyên harness trên Android (OpenSSL backend);
Phase 3 thay artifact offline bằng đường `CAndroidDeviceCracker` live-ADB.

## Ghi chú kỹ thuật

- **Namespace**: `qunlocking` (bằng chứng: symbol Ghidra `qunlocking::CKirinCryptoEngine::vftable`).
- **Mỗi block VA xuất hiện đúng một lần** trong output — kiểm chứng bằng
  đếm `\[VA: 0x` ở tệp `.c` so với tổng các tệp `.cpp` nhận bàn giao (`953/953` VA + `21/21` REA banners).
- **Idiom Ghidra đã gấp** (STYLE_GUIDE §5): RAII cho destructors tường minh;
  logger pair (`FUN_1400e1f80` + `FUN_140565240` + `QTextStream`) →
  `qWarning` (type 2) / `qCritical` (3) / `qDebug` (0) / `qInfo` (1);
  `CONCAT11/12/13` → pack LE; `QArrayData::sharedNull/allocate` → `QList`;
  atomic `_Uses/_Weak` → mẫu `takeEngineRef`/`releaseEngineRef`
  (thấy trong `AndroidDecryptPlatform.cpp`).
- **Trung thành nguyên văn**: control flow, hằng số, string literals
  (kể cả typo base32 `"ABCDEFGHIJKLMNOPQRSTUVWSYZ456789"` — W/S đảo),
  thứ tự vftable slot, layout `MsvcStdString` (data@+0x00, size@+0x10, capacity@+0x18, SSO ≤ 0xF).
- **Đã biên dịch & kiểm chứng thực thi**: `30/30` TU (`29` `.cpp` tái tạo + `abi_layout_check.cpp`), `qunlocking.lib` liên kết sạch dưới `/WHOLEARCHIVE:qunlocking.lib` (0 unresolved externals, 0 duplicate symbols) và vượt qua `9/9` CTest suites (8 bộ mật mã + `device_harness`) trên MSVC 19.38 x64.
