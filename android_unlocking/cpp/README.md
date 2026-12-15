# README.md — Bản đồ tái tạo C++17 đầu-cuối (android_unlocking, Modules 01..17)

Tái tạo mã C++17 biên dịch độc lập từ toàn bộ **17 tệp `.c` Ghidra** trong `../src/` (`3,853` block `/* [VA: */`, ~`195,976` dòng mã cắt), trích xuất từ **MOBILeditForensic.exe v9.8.0.34378** (MSVC v143 x64, Qt5 + OpenSSL 1.1 + OpenCL + SQLite3 + The Sleuth Kit / F2FS).
Đơn vị biên dịch gốc: `c:\Build\Temporary\ExpressRelease2601\qme\src\{qunlocking,edl_dump,physical_image}\*.cpp` (xác định qua literal `QMessageLogger` và chuỗi nguồn RTTI/symbol).

Quy ước: xem **STYLE_GUIDE.md**. Header chung: `include/qunlocking/`.

## Bảng ánh xạ .c → .cpp (17 cụm / 71 đơn vị miền `.cpp` + 6 đơn vị `runtime/*.cpp`)

| # | Tệp nguồn (`../src/`) | VA Blocks | Đơn vị gốc → `.cpp` (thư mục này) | Trạng thái |
| :-- | :-- | --: | :-- | :-- |
| 01 | `01_crypto_engine_and_platform.c` | 28 | `CryptoEngine.cpp` (13), `AndroidDecryptPlatform.cpp` (15) | ✅ XONG |
| 02 | `02_ree_tee_orchestrator.c` | 242 | `AndroidDecrypt.cpp` (123 + 2 REA + 1 FID), `AndroidDecryptRee.cpp` (53 + 1 FID), `AndroidDecryptOperations.cpp` (66) | ✅ XONG |
| 03 | `03_tee_huawei_kirin_trustedcore.c` | 15 | `AndroidDecryptTrustedCoreTee.cpp` (15 VA + 1 REA) | ✅ XONG |
| 04 | `04_tee_samsung_teegris_kinibi_mdfpp.c` | 49 | `AndroidDecryptKinibiTee.cpp` (14), `AndroidDecryptTeegrisTee.cpp` (14), `AndroidDecryptMdfppKeymaster.cpp` (7 + 1 REA), `AndroidDecryptTrustonicTrustlets.cpp` (14) | ✅ XONG |
| 05 | `05_tee_mtk_unisoc_soter_t6_trustos.c` | 46 | `AndroidDecryptSoterTee.cpp` (6), `AndroidDecryptT6Tee.cpp` (17), `AndroidDecryptUnisocTrustOsTee.cpp` (23) | ✅ XONG |
| 06 | `06_tee_optee_trusty_rpmb_avb.c` | 256 | `AndroidDecryptTrustlet.cpp` (4), `AndroidDecryptFuchsiaTee.cpp` (61), `AndroidDecryptAvb.cpp` (6), `AndroidDecryptTrustyKeymaster.cpp` (163 + 3 FID), `AndroidDecryptOpTeeRpmb.cpp` (22 + 1 REA) | ✅ XONG |
| 07 | `07_fde_fulldisk_and_mtk_lba.c` | 44 | `CFullDisk.cpp` (20 + 2 REA + 2 FID), `BlockDecryptor.cpp` (6 + 2 REA), `PhysicalEncryptionInfo.cpp` (18 + 1 FID) | ✅ XONG |
| 08 | `08_fbe_synthetic_and_keystore_all.c` | 155 | `CFileBased.cpp` (53 + 3 REA + 1 FID), `AndroidKeystore.cpp` (102 + 4 FID) | ✅ XONG |
| 09 | `09_fscrypt_8variants_contexts.c` | 44 | `CryptContext.cpp` (44 VA + 5 REA/RECOVERED) | ✅ XONG |
| 10 | `10_physical_verifier_modes_ref.c` | 21 | `PhysicalCracker.cpp` (21 VA + 2 REA) | ✅ XONG |
| 11 | `11_logical_backups_and_live_adb_ref.c` | 53 | `AndroidBackupCracker.cpp` (10 + 1 REA), `CAndroidDeviceCracker.cpp` (5), `MiuiAppLockCracker.cpp` (30 + 1 REA), `CSmartSwitchBackupCracker.cpp` (8) | ✅ XONG |
| 12 | `12_edl_dump_qualcomm.c` | 325 | `edl_dump/edl.cpp`, `edl_dump/DeviceAutodetect.cpp`, `edl_dump/SerialPortImpl.cpp`, `edl_dump/Protocol.cpp`, `edl_dump/SaharaProtocol.cpp`, `edl_dump/FirehoseProtocol.cpp`, `edl_dump/StreamingDloadProtocol.cpp`, `edl_dump/HdlcSerialProtocol.cpp`, `edl_dump/HdlcEncoder.cpp` (9 tệp) | ✅ XONG |
| 13 | `13_soc_hardware_key_manager_and_kirin.c` | 305 | `DeviceCryptoEngine.cpp`, `KirinCryptoEngine.cpp`, `KirinHack.cpp`, `KirinFastbootHack.cpp`, `KirinXmodem.cpp`, `KirinSource.cpp`, `HardwareKeyManager.cpp` (7 tệp) | ✅ XONG |
| 14 | `14_soc_mtk_unisoc_exynos_and_packages.c` | 480 | `UnlockingPackage.cpp`, `MtkCryptoEngine.cpp`, `MTKSource.cpp`, `SpreadtrumCryptoEngine.cpp`, `SpreadtrumSource.cpp`, `SpreadtrumImporterParser.cpp`, `ExynosSource.cpp`, `EdlSource.cpp` (8 tệp) | ✅ XONG |
| 15 | `15_live_device_agent_and_cve_extractor.c` | 526 | `AndroidDeviceBinaryCommunication.cpp`, `AppDataExtractor.cpp`, `AndroidDecryptReeLoaders.cpp` (3 tệp — nối RPC agent v4, exploit CVE local/ADB, và nạp ELF32/ELF64 trustlet `.tlbin`/`.mdt`/`.b00`) | ✅ XONG |
| 16 | `16_password_scheduler_generators_and_gpu.c` | 305 | `PasswordGenerator.cpp`, `DictionaryGenerator.cpp`, `GpuPasswordCracker.cpp`, `PasswordScheduler.cpp`, `qunlocking.cpp` (5 tệp — bộ sinh PIN/Mask/Smart leet/Android 3×3 Gesture `389,112` mẫu, Dictionary mutator, OpenCL runner, điều phối đa luồng) | ✅ XONG |
| 17 | `17_physical_image_tsk_and_f2fs_filesystem.c` | 959 | `PhysicalImageSource.cpp`, `fs/pi_databuffer.cpp`, `fs/EncryptedFilesystem.cpp`, `fs/F2fsFilesystem.cpp`, `fs/F2fsDirectory.cpp`, `fs/F2fsFileInputStream.cpp`, `fs/TskImgInfo.cpp`, `fs/tsk_physical.cpp`, `fs/tsk_directory.cpp`, `fs/TskImageInfoInputStream.cpp` (10 tệp — GPT/MBR, Ext4/TSK & F2FS inline fscrypt decrypt) | ✅ XONG |

**Tổng cộng:** `3,853` VA blocks (`953` ở cụm `01..11` + `2,900` ở cụm `12..17`) → **`71` tệp miền `.cpp` + `6` tệp `runtime/*.cpp` = `77` đơn vị biên dịch thư viện `qunlocking.lib`**.

## Header chung (`include/qunlocking/`)

| Nhóm | Header | Nội dung |
| :-- | :-- | :-- |
| Core & TEE (01..06) | `crypto_engine.h`, `android_decrypt_tee.h`, `AndroidDecrypt.h`, `qt_ghidra_compat.h` | `CPhysicalCryptoEngine` (`0x20` B), `CAndroidDecryptPlatform`, `CAndroidDecryptTee` (7 TEE: `TrustedCore`, `Teegris`, `Kinibi`, `Soter`, `T6`, `UnisocTrustOs`, `Fuchsia`/Trusty/OP-TEE), AVB & RPMB, Qt5 x64 value-layout stand-ins |
| FDE / FBE / fscrypt (07..09) | `AndroidKeystore.h`, `CryptContext.h` | `CFullDisk`, `CFdeBlockDecryptor`, `CFbeMetadataBlockDecryptor`, `CFileBased`, `CKeystoreStore`, 8 biến thể Linux `fscrypt` (`V1`, `V1_2`, `V1_3`, `V1SamsungExt4`, `V1SamsungF2fs`, `V2`, `V2_2`, `Huawei`) |
| Verifiers (10..11) | `cpassword_cracker.h`, `PhysicalCracker.h`, `android_backup_cracker.h`, `candroid_device_cracker.h`, `miui_password_cracker.h`, `smart_switch_backup_cracker.h` | `CPasswordCracker`, `CGpuPasswordCracker`, `CPhysicalCracker` (Modes 2..9), `CAndroidBackupCracker` (`.ab`), `CAndroidDeviceCracker`, `CMiuiPasswordCracker`, `CSmartSwitchBackupCracker` |
| Qualcomm EDL (12) | `edl/edl_protocol.h`, `edl/hdlc_protocol.h`, `edl/sahara_protocol.h`, `edl/firehose_protocol.h`, `edl/streaming_dload.h`, `edl/edl_api.h` | Win32 COM/USB `9008` autodetect, HDLC CRC-16/CCITT-FALSE (`0x7E`/`0x7D`), Sahara v2/v3 ELF64 loader + memory debug, Firehose XML (`configure`/`read`/`program`/`peek`) & Streaming DLOAD |
| Kirin & KeyMgr (13) | `device_crypto_engine.h`, `kirin_hack.h`, `kirin_source.h`, `hardware_key_manager.h` | `CDeviceCryptoEngine`, `CKirinCryptoEngine` (HISI `DeriveKey` RPC), `CKirinHack` (USB VCOM XMODEM BootROM + AArch64 `STP/LDP/BL/ADRP` patcher), `CKirinFastbootHack` (`FBLOCK`), `CHardwareKeyManager` (`keys.json`) |
| MTK / Unisoc / Exynos / Packages / Plugin DLLs / Live RPC (14..15) | `unlocking_package.h`, `plugin_abi.h`, `soc_crypto_engines.h`, `soc_sources.h`, `spreadtrum_importer.h`, `live_device_comm.h` | `CUnlockingPackage` + `CHostDirPackageRepository` (`UNL/unlocking.db` + blob AES-256-CBC), C-ABI dynamic Win32 `LoadLibraryW` plugin loader (`plugins/qunlocking_mtk.dll`, `qunlocking_spd.dll`, `qunlocking_exn.dll`), `CMtkCryptoEngine`/`CMTKSource`, `CSpreadtrumCryptoEngine`/`CSpreadtrumSource`/`SpreadtrumImporterParser`, `CExynosSource`, `CEdlSource`, `CAndroidDeviceBinaryCommunication`, `CHostReeFilesystemBridge` |
| Scheduler & GPU (16) | `password_generators.h`, `gpu_opencl_cracker.h`, `password_scheduler.h` | `CPinGenerator`, `CMaskPasswordGenerator`, `CSmartPasswordGenerator` (leet + date + numeric suffix), `CGestureGenerator` (16 vector bước tia `DAT_143665f78`), `CDictionaryPasswordGenerator`, `COpenClRuntime` (dynamic `OpenCL.dll`), `CPasswordScheduler` |
| Physical Image, TSK/Ext4 & F2FS (17) | `fs/pi_databuffer.h`, `fs/encrypted_filesystem.h`, `fs/f2fs_filesystem.h`, `fs/tsk_filesystem.h`, `fs/physical_image_source.h` | `DataBuffer` (`0x28` B), `CEncryptedFilesystem`, `CF2fsFilesystem`/`CF2fsDirectory`/`CF2fsFileInputStream` (superblock `0xF2F52010`, NAT/SIT/inline/extent/xattr index 9 fscrypt), `CTskImgInfo`/`CTskDirectory`/`CTskImageInfoInputStream` (GPT/MBR + Ext4 superblock `0xEF53`, extent tree, xattr `"encryption"`/`"c"`), `CPhysicalImageSource` |

## Hệ thống Build CMake, Tùy chọn & CLI (`qunlocking_cli.exe`)

Dự án biên dịch độc lập bằng **Visual Studio 2022 (`MSVC v143 x64`) + Ninja** chỉ dùng Windows SDK (`bcrypt.lib`, `winsqlite3.lib`, `setupapi.lib`, `cfgmgr32.lib`, `ws2_32.lib` và nạp động `LoadLibraryW(L"OpenCL.dll")` khi có GPU OpenCL):

| Tùy chọn CMake | Mặc định | Ý nghĩa |
| :-- | :--: | :-- |
| `QUNLOCKING_USE_BUNDLED_RUNTIME` | `ON` | Sử dụng runtime tự chứa (`bcrypt.lib` + `winsqlite3.lib` + dynamic OpenCL + minimal Ext4/XML/COM) |
| `QUNLOCKING_ENABLE_ACQUISITION` | `ON` | Bật cụm `12..15` (Qualcomm EDL, Kirin, MTK, Unisoc, Exynos, Unlocking Packages, Live RPC Agent) |
| `QUNLOCKING_ENABLE_SCHEDULER` | `ON` | Bật cụm `16` (Password Scheduler, PIN/Mask/Smart/Gesture/Dictionary Generators, OpenCL GPU Cracker) |
| `QUNLOCKING_ENABLE_FILESYSTEM` | `ON` | Bật cụm `17` (GPT/MBR Physical Image, Ext4/TSK & F2FS inline fscrypt v1/v2 decryption) |
| `QUNLOCKING_BUILD_PLUGINS` | `ON` | Biên dịch 3 DLL plugin độc lập cho các dòng SoC (`plugins/qunlocking_mtk.dll`, `plugins/qunlocking_spd.dll`, `plugins/qunlocking_exn.dll`) theo giao diện `include/qunlocking/plugin_abi.h` |
| `QUNLOCKING_BUILD_CLI` | `ON` | Biên dịch công cụ dòng lệnh đầu-cuối `qunlocking_cli.exe` (`tools/qunlocking_cli.cpp`) |
| `QUNLOCKING_BUILD_TESTS` | `ON` | Biên dịch 3 test binaries (`qunlocking_tests`, `qunlocking_device_tests`, `qunlocking_e2e_tests`) cho `17` bộ CTest |

### Lệnh biên dịch & chạy CTest (`vcvars64.bat`)

```bat
cmake --preset windows-msvc-x64
cmake --build --preset windows-msvc-x64
ctest --preset windows-msvc-x64 --output-on-failure
```

### Công cụ dòng lệnh đầu-cuối (`qunlocking_cli.exe`)

```bat
build\msvc-x64\qunlocking_cli.exe info-manifest tests\device_manifest.json
build\msvc-x64\qunlocking_cli.exe verify-ab <backup.ab> <password>
build\msvc-x64\qunlocking_cli.exe verify-miui --type pin --key-hex <hex> --crack-pin 4
build\msvc-x64\qunlocking_cli.exe decrypt-fde --in <enc.bin> --out <dec.bin> --key-hex <hex> --lba 0
build\msvc-x64\qunlocking_cli.exe decrypt-fscrypt --mode v2 --master-key-hex <128_hex> --nonce-hex <32_hex> --block-xts-hex <hex>
build\msvc-x64\qunlocking_cli.exe extract-keys-json --soc kirin --out keys.json
build\msvc-x64\qunlocking_cli.exe mount-image <userdata.img> --fbe-key-hex <128_hex> --ls / --cat /secret.txt
build\msvc-x64\qunlocking_cli.exe pack-repo --repo <repo_dir> --init --seed-all-supported [--seed-manifest tests\device_manifest.json]
build\msvc-x64\qunlocking_cli.exe acquire-device --soc <auto|mtk|spd|exn|edl|kirin> --repo <repo_dir> [--device <COMx|mtkclient|mock:mt6765>] --out-dir <bundle_dir>
build\msvc-x64\qunlocking_cli.exe unlock-fbe --bundle <bundle_dir> [--userdata <userdata.img>] [--pin-len <4|6|4-6> | --passcode <pin> | --mask <pat> | --wordlist <file> | --pattern] [--threads <N>] [--out-keys <json>] [--ls /] [--cat /file]
```

## 17 bộ kiểm thử CTest (`17/17` PASS — 100%, liên kết `/WHOLEARCHIVE:qunlocking.lib`)

1. `qunlocking.abi_and_runtime` — Layout ABI x64 (`abi_layout_check.cpp`), `MsvcStdString` SSO & heap `> 0xFFF`, `QJsonDocument`, OpenSSL/CNG SHA-256, PBKDF2, RFC 7914 `scrypt`.
2. `qunlocking.module01_platform` — `CPhysicalCryptoEngine` JSON hardware key oracle (`"kirin980"` / `"exynos9820"`), `CAndroidDecryptPlatform` refcounting & key hex parser.
3. `qunlocking.module03_hikm` — Giải mã blob Huawei Kirin TrustedCore `HIKM` (`"file_enc_key_data"`, HKDF + AES-GCM unwrap).
4. `qunlocking.module06_avb_rpmb` — Xác thực header AVB (`AVB0`) và khung OP-TEE RPMB (`"OPTE"` / `"FSHT"` HMAC-SHA256).
5. `qunlocking.module07_fde_footer` — Parse & giải mã master key Android FDE `crypt_mnt_ftr` (`0xD0B5B1C4`, scrypt/PBKDF2 + AES-CBC) & negative test magic sai.
6. `qunlocking.module07_block_crypt` — Giải mã sector LBA qua `CFdeBlockDecryptor` (AES-CBC + ESSIV SHA-256) và `CFbeMetadataBlockDecryptor`.
7. `qunlocking.module09_fscrypt_xts` — Dẫn xuất khóa Linux `fscrypt` v1 (`AES-128-ECB`), giải mã nội dung `AES-256-XTS` & tên tệp `AES-256-CBC-CTS` + base32 `"ABCDEFGHIJKLMNOPQRSTUVWSYZ456789"`.
8. `qunlocking.module09_huawei_fbe2` — Huawei FBEv2 `CCryptContextHuawei::unwrapAndSelectUfsSlot` (HKDF slot key + AES-GCM unwrap) & dẫn xuất IV/key theo inode.
9. `qunlocking.device_harness` — Kiểm thử ma trận `31` họ SoC/TEE × `54` thiết bị thực tế (`374` checks, `matched=54/54`).
10. `qunlocking.module12_edl_sahara_firehose` — Loopback `IMockByteTransport`: HDLC framing/CRC-16 (`0x7E`/`0x7D`), Sahara v2/v3 ELF64 loader handshake, và Firehose XML `configure` + `read` sectors.
11. `qunlocking.module13_kirin_hack_and_keymgr` — XMODEM-CRC (`'C'`/`0x01`/`EOT`/`ACK`), giải mã & vá nhị phân AArch64 (`STP`/`BL`/`ADRP`), RPC `CKirinCryptoEngine::deriveHardwareKey`, và vòng khép kín `CHardwareKeyManager` → `keys.json` → `CPhysicalCryptoEngine::fromJson`.
12. `qunlocking.module14_15_packages_and_live_rpc` — Giải mã gói `.medpkg` SQLite `unlockingsData` (AES-256-CBC + SHA-256), parser Unisoc `.pac`, nạp ELF64 trustlet image (`AndroidDecryptReeLoaders`), và phiên loopback TCP `CAndroidDeviceBinaryCommunication` (`protocol_version: 4`).
13. `qunlocking.module16_scheduler_and_generators` — Kiểm chứng `CPinGenerator`, `CGestureGenerator` (`1,624` mẫu 4 điểm chuẩn toán học trên lưới Android 3×3), `CSmartPasswordGenerator` (leet/date/suffix), `CDictionaryPasswordGenerator`, và bẻ khóa đa luồng `CPasswordScheduler` với `CMiuiPasswordCracker`.
14. `qunlocking.module17_f2fs_and_ext4_decrypt` — Dựng ảnh đĩa GPT chứa 2 phân vùng tổng hợp **Ext4** (`0xEF53`, extent + xattr `"c"`) và **F2FS** (`0xF2F52010`, NAT/inode + xattr index 9) mã hóa `fscrypt v2` (HKDF-SHA512 + `AES-256-CBC-CTS` filename + `AES-256-XTS` content), mount qua `CPhysicalImageSource` và giải mã khớp 100% tên tệp + nội dung gốc.
15. `qunlocking.e2e_fbe_4tier_unlock` — Kiểm thử liên đơn vị (Cross-TU) toàn bộ cây khóa FBE 4 tầng (`Metadata` → `Global DE` → `User 0 DE` → `locksettings.db` SQLite `sp-handle` + `.pwd`/`.secdis`/`.spblob` → `CPasswordScheduler` khôi phục mã PIN → giải bọc khóa gốc `User 0 CE` 64-byte → giải mã tệp ảnh trên phân vùng Ext4 mã hóa `fscrypt v2`) với `stub_hits == 0` (`qunlocking_get_stub_hit_count()`).
16. `qunlocking.plugin_loader_and_repo` — Đóng gói kho gói phần cứng `CHostDirPackageRepository` (`UNL/unlocking.db` + blob mã hóa `AES-256-CBC` với khóa dẫn xuất `SHA-256(unlockingId + "Compelson")` cho Xiaomi Redmi Note 9 `merlin` / `MT6769Z` `hwCode=0x0707`), nạp động 3 DLL plugin thật (`qunlocking_mtk.dll`, `qunlocking_spd.dll`, `qunlocking_exn.dll`) qua `LoadLibraryW`, trích xuất khóa phần cứng `CMtkCryptoEngine` (`keys.json`) và đọc sector phân vùng qua `CMTKSource`.
17. `qunlocking.multi_device_f2fs_and_tee` — Kiểm thử đa thiết bị cho **Vivo Y21 (`MT6765` Helio P35, `hwCode=0x0766`, `TrustKernel T6` `TEE=4`)**: nạp hồ sơ đa SoC từ `UNL/unlocking.db`, tự động nhận diện chữ ký nhị phân `tee1.img` (`BF_TRUSTKERNEL` → `4`, `OPTE` → `7`), khởi tạo phiên `qunlocking_create_tee_ops_from_json` (7-TEE factory), và mount đồng thời ảnh đĩa GPT đa phân vùng (`metadata` định dạng **Ext4** + `userdata` định dạng **F2FS `0xF2F52010`** mã hóa `fscrypt v2`) qua `CHostReeFilesystemBridge`, giải mã khớp 100% tên tệp và nội dung gốc.
