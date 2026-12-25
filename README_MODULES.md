# Sổ tay Chỉ mục: Các Mô-đun Cấu trúc Mở khóa Apple iOS & Android (`MOBILedit Forensic`)

Tài liệu này mô tả cấu trúc cây thư mục, bản đồ địa chỉ ảo (VA), định nghĩa `struct`/`vftable` C/C++ đã khôi phục và sổ cái bằng chứng **REA (`rea-agents@6.7.0` + Ghidra `12.1.4`)** cho các mô-đun mở khóa được tách riêng và làm sạch từ tệp giải dịch nguyên khối `F:\mobile_edit\MOBILeditForensic.exe.c` (`118.5 MB`, `4.090.292` dòng, `100.096` hàm; nhị phân gốc `MOBILeditForensic.exe` v9.8.0.34378, SHA-256: `f09fc96de4905ffd42511b80c30a445a917b1eb6c215183fef2ff9f5d30350c3`).

---

## 1. Cấu trúc Thư mục Đã Tách & Làm sạch tại `F:\mobile_edit\`

```text
F:\mobile_edit\
├── common_ghidra_types.h                        # Kiểu nguyên thủy Ghidra C, layout bộ nhớ MSVC x64 STL & forward declarations
├── rea_unlocking_modules_ledger.json            # Sổ cái REA v3 (rol_59529ca2...) + Độ phủ 26 bề mặt (status: ready) + 44 nghĩa vụ
├── Danh_Sach_Thiet_Bi_Va_Chip_Mo_Khoa.xlsx      # Bảng Excel 3 sheet ánh xạ 31 họ SoC, >130 dòng máy & điểm neo mã nguồn
├── README_MODULES.md                            # Tài liệu hướng dẫn & bản đồ ánh xạ địa chỉ tổng hợp
│
├── apple_ios_unlocking\                         # [MÔ-ĐUN 1] CẤU TRÚC MỞ KHÓA & GIẢI MÃ APPLE iOS (368 hàm | 26.829 dòng)
│   ├── include\
│   │   └── ios_unlocking_structs.h              # Struct CKeyBag, COtaKeybag, TLV FourCC, 11 ProtectionClass, CUnwrapAES,
│   │                                            #   CUnwrapCurve25519 (Class B ECDH), SApfsKekRecord & 11 hàm REA
│   └── src\
│       ├── ios_keybag_tlv.c                     #  82 hàm | 0x140d22100..0x140d28500 (iTunesBackupParserInternals.cpp)
│       ├── ios_crypto_unwrap.c                  #  80 hàm | 0x141255400..0x14125b600 (PBKDF2, RFC 3394, X25519 ECDH, cprotect)
│       ├── ios_backup_stream.c                  #  67 hàm | 0x140d28501..0x140d34b00 (iTunesBackupParser & DataBuffer)
│       ├── ios_keychain_decrypt.c               #  25 hàm | 0x14081fc80..0x140d9d600 (IosKeychainParser & KeychainDecrypt)
│       ├── ios_apfs_keybag.c                    #  97 hàm | 0x14051b900..0x140521800 (APFS Container 'keys' & Volume 'recs' XTS-AES-128)
│       └── ios_backup_verifier_ref.c            #  17 hàm | 0x1403d41f0..0x1403d6c50 (AppleBackupCracker tham chiếu Modes 2..5)
│
├── android_unlocking\                           # [MÔ-ĐUN 2 - BẢN ĐẦU-CUỐI v3] TRỌN LUỒNG TỪ DUMP/KHÓA SOC -> GIẢI MÃ -> ĐỌC FILE (3.874 hàm | 220.648 dòng)
│   ├── include\
│   │   └── android_unlocking_structs.h          # Lược đồ JSON CPhysicalCryptoEngine, CDeviceCryptoEngineLayout, 7 TEE,
│   │                                            #   crypt_mnt_ftr, FBE 4 tầng, .spblob/.weaver, 8 fscrypt & 46 symbol aliases
│   └── src\
│       ├── 01_crypto_engine_and_platform.c      #  28 hàm | Hồ sơ JSON CPhysicalCryptoEngine & Cầu nối SoC Kirin/MediaTek/Unisoc
│       ├── 02_ree_tee_orchestrator.c            # 244 hàm | Cầu nối REE-TEE, Nhận diện 7 TEE & Máy trạng thái mở khóa 4 tầng FBE
│       ├── 03_tee_huawei_kirin_trustedcore.c    #  16 hàm | TEE Huawei HiSilicon Kirin TrustedCore v1/v2 & Blob HIKM (0x48494B4D)
│       ├── 04_tee_samsung_teegris_kinibi_mdfpp.c#  50 hàm | TEE Samsung Exynos Teegris, Trustonic Kinibi & Knox MDFPP KM_EKEY_BLOB
│       ├── 05_tee_mtk_unisoc_soter_t6_trustos.c #  46 hàm | TEE MediaTek Soter, TrustKernel T6 (FSS) & Unisoc TrustOS (teecfg)
│       ├── 06_tee_optee_trusty_rpmb_avb.c       # 257 hàm | TEE OP-TEE/Fuchsia, Google Trusty, RPMB 256B ESSIV & AVB vbmeta
│       ├── 07_fde_fulldisk_and_mtk_lba.c        #  48 hàm | FDE crypt_mnt_ftr, ký thô RSA-2048 Keymaster & bù LBA riêng cho MediaTek
│       ├── 08_fbe_synthetic_and_keystore_all.c  # 158 hàm | FBE vold, .spblob/.secdis/.weaver & cả 2 chế độ Keystore (Ảnh vật lý + ADB sống)
│       ├── 09_fscrypt_8variants_contexts.c      #  49 hàm | 8 biến thể fscrypt (đã vá đủ thân hàm Samsung FUN_140494340 bằng REA)
│       ├── 10_physical_verifier_modes_ref.c     #  23 hàm | [Trường hợp 2] Tham chiếu kiểm chứng hậu kiểm ảnh vật lý Modes 2..8
│       ├── 11_logical_backups_and_live_adb_ref.c#  55 hàm | [Trường hợp 1] ADB Backup (.ab), ADB sống, Xiaomi MIUI AppLock & SmartSwitch
│       ├── 12_edl_dump_qualcomm.c               # 325 hàm | [GĐ 1: Dump] Giao thức Qualcomm EDL 9008 (Sahara, Firehose XML, Streaming DLOAD, HDLC)
│       ├── 13_soc_hardware_key_manager_and_kirin.c # 305 hàm | [GĐ 1: Khóa SoC] HardwareKeyManager (keys.json) & Trọn bộ Kirin XMODEM/FastbootHack/CryptoCell/UFS unwrap
│       ├── 14_soc_mtk_unisoc_exynos_and_packages.c # 480 hàm | [GĐ 1: Nguồn SoC] UnlockingPackage SQLite & Cầu nối Plugin/CryptoEngine cho MTK, Unisoc, Exynos, EDL
│       ├── 15_live_device_agent_and_cve_extractor.c# 526 hàm | [GĐ 1B: Máy sống] Agent android_decrypt_main.so, CVE-2024-0044/31317 & REE FS/Keystore Loaders
│       ├── 16_password_scheduler_generators_and_gpu.c # 305 hàm | [GĐ 2: Dò khóa] PasswordScheduler, PIN/Pattern/Dictionary/Smart Generators & OpenCL GpuPasswordCracker
│       └── 17_physical_image_tsk_and_f2fs_filesystem.c # 959 hàm | [GĐ 4: Xuất kết quả] PhysicalImageSource, EncryptedFilesystem & Trình đọc phân vùng Ext4 (TSK) + F2FS
│
└── android_tee_crypto_engine\                   # [MÔ-ĐUN CON CHUYÊN BIỆT] CHỈ RIÊNG TRƯỜNG HỢP 2 (899 hàm | Ảnh Vật lý + 7 TEE)
```

---

## 2. Chi tiết Mô-đun 1: `apple_ios_unlocking` (`368` hàm)

| Tệp thành phần | Số hàm | Dải địa chỉ VA trong `.text` | Nội dung & Bằng chứng REA tiêu biểu |
| :--- | :---: | :--- | :--- |
| `include/ios_unlocking_structs.h` | — | — | Khôi phục `struct CKeyBag`, `COtaKeybag`, `SAppleKeybagVerifyVector`, `CUnwrapAES`, `CUnwrapCurve25519`, `SApfsKekRecord`, 14 thẻ TLV FourCC và 11 lớp `EAppleProtectionClass`. |
| `src/ios_keybag_tlv.c` | `82` | `0x140d22100`..`0x140d28500` | Phân tích TLV Keybag (`FUN_140d23310`, `ev_be1431ee...`), dẫn xuất KEK 32B đơn tầng & song tầng iOS 10.2+ 10M SHA-256 + 10k SHA-1 (`FUN_140d24eb0`, `ev_7f0df756...`), tự động mở khóa OTA (`FUN_140d25b00`, `ev_caf466c5...`), phân phối lớp khóa (`FUN_140d26460`, `ev_4eb169fb...`). |
| `src/ios_crypto_unwrap.c` | `80` | `0x141255400`..`0x14125b600` | Mở bọc đối xứng RFC 3394 (`FUN_141256820`, `ev_1af4e08e...`) và mở bọc bất đối xứng Class B 72-byte bằng X25519 ECDH trên trường hữu hạn GF(2^255 - 19) + NIST Concatenation KDF-SHA256 (`FUN_14125a270`, `ev_41e92032...`). |
| `src/ios_backup_stream.c` | `67` | `0x140d28501`..`0x140d34b00` | Định tuyến Keybag theo UUID, mở khóa tệp `Manifest.db`, khởi tạo luồng `EncryptionKeyVersion` `1` (AES-CBC IV=0), `2` (`cprotect` v2/v4), `3` và giải nén luồng (`FUN_140d31cb0`, `ev_e5960a3d...`). |
| `src/ios_keychain_decrypt.c` | `25` | `0x14081fc80`..`0x140820600`, `0x140a1ba80`..`0x140a1c600`, `0x140d9c500`..`0x140d9d600` | Đối chiếu `keybag-uuid`, giải mã 4 phân bảng `cert`, `genp`, `inet`, `keys` từ `keychain-backup.plist` và xuất XML (`FUN_140d9c5f0`, `ev_c4226719...`). |
| `src/ios_apfs_keybag.c` | `97` | `0x14051b900`..`0x140521800` | Giải mã ảnh vật lý APFS 2 tầng: Container Keybag (`'keys'` `0x6b657973`) -> ASN.1 DER `VEK` -> Volume Keybag (`'recs'` `0x72656373`) qua `XTS-AES-128` với UUID tweak và Fletcher-64 (`FUN_14051cdf0`, `ev_77c925de...`). |
| `src/ios_backup_verifier_ref.c` | `17` | `0x1403d41f0`..`0x1403d6c50` | Tham chiếu cấu trúc kiểm chứng 4 chế độ (`AuthData`, `KeyBag v1`, `KeyBag v2`, `Restrictions SHA-1`) trên CPU (`FUN_1403d5fa0`, `ev_1b5c7a44...`) và tiền tính toán đệm PBKDF2 OpenCL (`FUN_1403d4860`, `ev_ec73ebe3...`). |

---

## 3. Chi tiết Mô-đun 2 (Bản Đầu-Cuối v3): `android_unlocking` (`3.874` hàm — Khép kín 4 Chặng Mở khóa Android)

> **Cải tiến ở Bản v3 (End-to-End Pipeline):**
> 1. **Khép kín 100% các đơn vị `qunlocking\*` + `edl_dump\*` có trong `MOBILeditForensic.exe`:** Bổ sung `6` cụm tệp (`12..17`, `2.900` hàm mới, `0` hàm trùng lặp) nối liền từ bước **Dump phân vùng / Rút khóa SoC ra `keys.json`** → **Lập lịch sinh mật khẩu & OpenCL GPU** → **Giả lập 7 TEE & Mở khóa FDE/FBE/8 fscrypt** → **Mount ảnh đĩa Ext4 (TSK) / F2FS giải mã luồng tệp kết quả**.
> 2. **Vá hoàn chỉnh `FUN_1403e7960` (Kirin UFS 30-slot inline crypto unwrap):** Xác minh từ `qutils\AES.cpp` (`FUN_1405dab20`) và cài đặt trực tiếp bằng Windows CNG (`AES-ECB` / `AES-CBC` với IV `123456789abcdef0010221436587a9cd`) trong `cpp/runtime/ext_symbols_runtime.cpp`, vượt qua `9/9` bộ CTest.
> 3. **Ranh giới Plugin tải rời được ghi nhận minh bạch bằng REA Residual Unknown (`unk_4dd4644126694d1f9fdb840f7e2d238bb596e0b42e55eadba62d3beed4d9fb2d`):** Kiểm toán `inspect_pe_resources` (`ev_5261b3dfd4a8a725470e07f4d79cbb9714f353ecb39c37fa705035696f2bebaa`) chứng minh các DLL giao tiếp USB cấp thấp của gói tải ngoài (`"MTK"`, `"SPD"`, `"EXN"` và `android_decrypt_main.so`) không nhúng trong PE resources của `.exe`.

| Tệp thành phần | Số hàm | Dải địa chỉ VA trong `.text` | Nội dung & Bằng chứng REA tiêu biểu |
| :--- | :---: | :--- | :--- |
| `include/android_unlocking_structs.h` | — | — | Khôi phục `CPhysicalCryptoEngine`, `CDeviceCryptoEngineLayout`, `CAndroidDecryptPlatform` (`Kirin/MTK/Unisoc`), `EAndroidTeeType`, `SAndroidCryptMntFtrHeader`, `EFscryptContextVariant`, `SHuaweiTrustedCoreHikmHeader`, mã lệnh fastboot Kirin `0x1000..0x1002` và `46` symbol aliases. |
| `src/01_crypto_engine_and_platform.c` | `28` | `0x1403de2d0`, `0x1403e7d20..0x1403e8840`, `0x1404154c0..0x140416c20` | Tra bảng JSON `"crypto_engine"` (`FUN_1403e7d20`), đọc `"rpmb"` / `"ufs_keys"` (`FUN_1403e7e60`), xác định `"type"` (`FUN_1403e8720`) và cầu nối 3 nền tảng SoC `AndroidDecryptPlatform.cpp` (`FUN_140415510`, `FUN_1404156c0`). |
| `src/02_ree_tee_orchestrator.c` | `244` | `0x1403e88e0..0x1403f17a0`, `0x140413530..0x1404153a0`, `0x140416d10..0x1404192c0`, `0x140448050..0x14044b9a0` | Khởi tạo cầu nối REE–TEE & tự động chọn 1 trong 7 TEE (`FUN_1403ecf60`, `ev_ac97f757...`), máy trạng thái mở khóa 4 tầng FBE (`FUN_1403efcc0`, `ev_f96395fc...`), `AndroidDecryptRee.cpp` và `AndroidDecryptOperations.cpp`. |
| `src/03_tee_huawei_kirin_trustedcore.c` | `16` | `0x140464930..0x140466af0` | Giả lập TEE Huawei HiSilicon Kirin **TrustedCore v1/v2** & giải bọc khóa `HIKM` `0x48494B4D` (`FUN_140465b60`, `ev_b25d931f...`). |
| `src/04_tee_samsung_teegris_kinibi_mdfpp.c` | `50` | `0x14045c9e0..0x14045dc80`, `0x140463850..0x140464920`, `0x14048bf00..0x14048f9c0` | Giả lập TEE Samsung Exynos **Teegris**, **Trustonic Kinibi (`t-base`)** & giải bọc ASN.1 `KM_EKEY_BLOB` + 8-ROT AAD **Samsung Knox MDFPP** (`FUN_14048c670`, `ev_ecd7788d...`). |
| `src/05_tee_mtk_unisoc_soter_t6_trustos.c` | `46` | `0x14045dc90..0x140463840`, `0x140466b00..0x140468de0` | Giả lập các hệ điều hành TEE trên MediaTek & Unisoc: **Soter** (`mtkInc`), **TrustKernel T6** (`FSS meta./block0.`) và **Unisoc TrustOS** (`teecfg`). |
| `src/06_tee_optee_trusty_rpmb_avb.c` | `257` | `0x140457340..0x14045c9d0`, `0x14047b900..0x14048bef0` | Giả lập **OP-TEE / Fuchsia**, **Google Trusty Keymaster**, giải mã khung JEDEC `RPMB` 256-byte ESSIV (`FUN_14048ab20`, `ev_cc9b7926...`) và đọc `vbmeta` AVB. |
| `src/07_fde_fulldisk_and_mtk_lba.c` | `48` | `0x140455130..0x140457330`, `0x140468df0..0x14046b0a0` | Phân tích `crypt_mnt_ftr` `0xD0B5B1C4` (`FUN_140456590`, `ev_446b885a...`), ký thô `RSA-2048` Keymaster (`FUN_1404552d0`, `ev_fb5040ec...`), giải mã sector chuẩn (`FUN_140469650`) và bù LBA tuyệt đối MediaTek (`FUN_140469880`, `ev_c4d19591...`). |
| `src/08_fbe_synthetic_and_keystore_all.c` | `158` | `0x140440a10..0x140448040`, `0x14044ba00..0x140455120`, `0x14125c600..0x14125e200` | Mở khóa `vold/user_keys` (`FUN_140452ba0`, `ev_80ff8212...`), hồ sơ `.pwd`/`.spblob`/`.secdis` & chốt chặn `.weaver` (`FUN_140451040`, `ev_e8f52adc...`), giải bọc `Synthetic Password` (`FUN_1404548f0`, `ev_e21a66e5...`), cùng **cả hai lớp Keystore** (`CAndroidPhysicalImageKeystore` & `CAndroidDeviceKeystore` qua ADB). |
| `src/09_fscrypt_8variants_contexts.c` | `49` | `0x140492040..0x140494bd0` | Factory 8 biến thể `fscrypt` (`FUN_140492de0`), v2 HKDF-SHA512 (`FUN_1404948c0`), Samsung v1 Ext4/F2FS **đã vá REA** (`FUN_140494340`, `ev_05b437af...`), Huawei FBE2 30-slot UFS (`FUN_1404939d0`) và tên tệp `AES-256-CBC-CTS` (`FUN_140493770`). |
| `src/10_physical_verifier_modes_ref.c` | `23` | `0x1403d8930..0x1403dcf60` | **[Trường hợp 2]** Tham chiếu cấu trúc kiểm chứng hậu kiểm ảnh vật lý Modes `2..8` trên GPU (`FUN_1403d9e00`, `ev_f811974f...`) & CPU (`FUN_1403dcf60`, `ev_5dc319ff...`). |
| `src/11_logical_backups_and_live_adb_ref.c` | `55` | `0x1403d1f50..0x1403d8920`, `0x1403ddf00..0x1403de280` | **[Trường hợp 1]** Sao lưu ADB `.ab` (`FUN_1403d2520`, `ev_38ee6914...`), kiểm chứng thiết bị đang bật qua ADB (`CAndroidDeviceCracker`), Xiaomi MIUI AppLock `access_control.key` (`FUN_1403d7490`, `ev_bbb2b5fe...`) và Samsung Smart Switch (`CSmartSwitchBackupCracker`). |
| `src/12_edl_dump_qualcomm.c` | `325` | `0x1400dfc70..0x1400e2df0`, `0x1400ecd60..0x140101c00` | **[Chặng 1 — Dump EDL]** Toàn bộ stack Qualcomm EDL `9008`: `edl.cpp` (`FUN_1400dff20`), tự nhận diện cổng, `SaharaProtocol` (`FUN_1400ef7e0`), `FirehoseProtocol` XML (`FUN_1400f7960`), `StreamingDloadProtocol` & `HdlcEncoder`. |
| `src/13_soc_hardware_key_manager_and_kirin.c` | `305` | `0x1403b7930..0x1403bb3f0`, `0x1403de380..0x1403e7c00`, `0x1405dab20..0x1405db300`, `0x14156e900..0x14158bc70` | **[Chặng 1 — Khóa SoC & Kirin]** Bộ điều phối `HardwareKeyManager` xuất `keys.json` (`FUN_1403b7930`, `FUN_1403b86d0`), trọn bộ `KirinSource` (`HUAWEI USB COM`), `KirinXmodem`, `KirinHack`/`KirinFastbootHack` tìm `DX_UTIL_CmacDeriveKey` (`FUN_1403e59d0`), `CKirinCryptoEngine` rút `ufs_master_key`/`ufs_keys` (`FUN_1403de380`, `FUN_1403de820`) và hàm giải bọc UFS `FUN_1403e7960`. |
| `src/14_soc_mtk_unisoc_exynos_and_packages.c` | `480` | `0x1403883b0..0x140397d00`, `0x1403b2ff0..0x1403b7920`, `0x1403c33b0..0x1403c9a00`, `0x140406690..0x140407350`, `0x140477200..0x14047b670` | **[Chặng 1 — Nguồn SoC & Gói Payload]** `UnlockingPackage` SQLite (`FUN_140389670`), `CMtkSource` + `CMtkCryptoEngine` đọc `rpmb`/derive key (`FUN_140406f80`), `CSpreadtrumSource` + `CSpreadtrumCryptoEngine` (`FUN_1404071a0`) + `SpreadtrumImporterParser`, `CExynosSource` và `CEdlSource` (`FUN_1403c7ca0`). |
| `src/15_live_device_agent_and_cve_extractor.c` | `526` | `0x1403bb400..0x1403c12d0`, `0x14040e410..0x140413410`, `0x140419f10..0x140436300` | **[Chặng 1B — Máy sống & REE Loaders]** Giao thức JSON-RPC điều khiển agent `android_decrypt_main.so` (`FUN_1404101f0`), `AppDataExtractor` (`CVE-2024-0044` / `CVE-2024-31317`, `FUN_1403be340`), trình đọc mount/tệp/phân vùng REE (`FUN_14041a850`) và `CKeystoreDirLoader`/`CKeystoreDbLoader`. |
| `src/16_password_scheduler_generators_and_gpu.c` | `305` | `0x14037f5a0..0x1403883a0`, `0x1403c12e0..0x1403c33a0`, `0x1403cb380..0x1403d1f20`, `0x140408740..0x14040e400` | **[Chặng 2 — Lập lịch & OpenCL GPU]** Bộ điều phối tấn công mật khẩu `CPasswordScheduler` (`FUN_140381040`), các bộ sinh `CPinGenerator`, `CGestureGenerator`, `CDictionaryGenerator`, `CSmartPasswordGenerator` và engine thực thi kernel OpenCL `CGpuPasswordCracker` (`FUN_1403cdb80`). |
| `src/17_physical_image_tsk_and_f2fs_filesystem.c` | `959` | `0x14039f3d0..0x1403b2fe0`, `0x1403f19d0..0x140406680`, `0x14046b160..0x1404771f0`, `0x1404d8fd0..0x1404eb4a0`, `0x14050a210..0x14050bd00` | **[Chặng 4 — Mount & Đọc File Kết quả]** `CPhysicalImageSource` (`FUN_1403a5c80`), `CEncryptedFilesystem` gắn `CryptContext` vào từng inode, trình đọc phân vùng **Ext4/TSK** (`CTskImgInfo`, `CTskFilesystem`, `CTskDirectory`, `CTskFileInputStream`), **F2FS** (`CF2fsFilesystem` `FUN_1404ddc80`, `CF2fsDirectory`, `CF2fsFileInputStream`) và `CRamdiskFilesystem`. |

---

## 4. Lưu ý Sử dụng & Kiểm toán Toàn vẹn REA

1. **Tính nguyên bản & Độ phủ Đầu-Cuối:** Toàn bộ `4.242` hàm thực chất (`368` hàm iOS + `3.874` hàm Android qua `17` mô-đun) giữ nguyên tham chiếu dòng gốc `MOBILeditForensic.exe.c:<line>` để đối chiếu chéo với dự án Ghidra `mobile_edit.gpr`.
2. **Ranh giới Tệp Thực thi & Gói Tải Ngoài:** Mọi thành phần có trong nhị phân `MOBILeditForensic.exe` đã được tách đủ 100%. Các DLL plugin tải theo yêu cầu (`MTK`, `SPD`, `EXN`), programmer Firehose `.elf`/`.mbn`, binary `usbloader` Kirin và `android_decrypt_main.so` nằm ngoài `.exe` được ghi nhận chính thức tại `unk_4dd4644126694d1f9fdb840f7e2d238bb596e0b42e55eadba62d3beed4d9fb2d`.
3. **Kiểm toán bằng chứng REA:** Tệp `rea_unlocking_modules_ledger.json` lưu mã băm `SHA-256` của toàn bộ `26` tệp kèm hồ sơ `ReconstructionObligationLedger` (`rol_59529ca235227b2e6b391c74b4a1961bdd2137234d2b57fe1874852dd4fb1c67`, `44/44` nghĩa vụ) và đánh giá độ phủ `evaluate_reconstruction_coverage` đạt **`ready`** (`required_surfaces: 26`, `reasons: 0`).

---

## 5. Nhánh Mở rộng C++17: Port `mtkclient` (`android_unlocking/cpp/mtk/`)

Bản địa hóa C++17 cho luồng MediaTek (thay thế `/usr/bin/python3 -m mtkclient`, namespace `qunlocking::mtk`, chi tiết tại `PLAN_MTKCLIENT_CPP.md`):

- **Config & Bảng dữ liệu sinh tự động**: `MtkBromConfig.cpp` (`mtk_brom_config_data.inc` sinh bởi `tools/gen_mtk_brom_config.py`), `MtkConfig.cpp`, `MtkSla.cpp` (`mtk_sla_keys_data.inc` sinh bởi `tools/gen_mtk_sla_keys.py`).
- **Transport & Giao thức BROM / DA**: `MtkTransport.cpp` (WinUSB + loopback test), `MtkPreloader.cpp`, `MtkDaConfig.cpp`, `MtkStorage.cpp`, `MtkXflashProtocol.cpp`, `MtkXmlFlashProtocol.cpp`, `MtkLegacyDaProtocol.cpp`, `MtkDaLoader.cpp`.
- **Điều phối & Công cụ**: `MtkClient.cpp`, `MtkDaHandler.cpp`, `MtkExpTools.cpp`, `MtkHwCrypto.cpp`, `MtkExploitHandler.cpp`, `MtkPlTools.cpp`, `SurgicalUserdata.cpp`.
- **CLI & Bảo vệ Pháp y**: `qunlocking_cli mtk <subcmd>` tích hợp sẵn chốt chặn read-only mặc định (chặn `writeflash`/`erase`/`poke`/`rpmb w|e` nếu không truyền `--allow-write`).
- **Kiểm thử tự động**: 10 CTest suites dành riêng cho nhánh MTK (`mtk_native_and_surgical` → `mtk_pltools_hwcrypto`) trong tổng số **27/27 CTest**.
