# Sổ tay Chỉ mục: Các Mô-đun Cấu trúc Mở khóa Apple iOS & Android (`MOBILedit Forensic`)

Tài liệu này mô tả cấu trúc cây thư mục, bản đồ địa chỉ ảo (VA), định nghĩa `struct`/`vftable` C/C++ đã khôi phục và sổ cái bằng chứng **REA (`rea-agents@6.7.0` + Ghidra `12.1.4`)** cho các mô-đun mở khóa được tách riêng và làm sạch từ tệp giải dịch nguyên khối `F:\mobile_edit\MOBILeditForensic.exe.c` (`118.5 MB`, `4.090.292` dòng, `100.096` hàm; nhị phân gốc `MOBILeditForensic.exe` v9.8.0.34378, SHA-256: `f09fc96de4905ffd42511b80c30a445a917b1eb6c215183fef2ff9f5d30350c3`).

---

## 1. Cấu trúc Thư mục Đã Tách & Làm sạch tại `F:\mobile_edit\`

```text
F:\mobile_edit\
├── common_ghidra_types.h                        # Kiểu nguyên thủy Ghidra C, layout bộ nhớ MSVC x64 STL & forward declarations
├── rea_unlocking_modules_ledger.json            # Sổ cái REA v2 (ev_bb57b9e9...) + Độ phủ 20 bề mặt (status: ready) + 32 nghĩa vụ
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
├── android_unlocking\                           # [MÔ-ĐUN 2 - BẢN ĐẦY ĐỦ ĐÃ LÀM SẠCH] TRƯỜNG HỢP 1 + TRƯỜNG HỢP 2 (974 hàm | 68.014 dòng)
│   ├── include\
│   │   └── android_unlocking_structs.h          # Lược đồ JSON CPhysicalCryptoEngine, CAndroidDecryptPlatform (Kirin/MTK/Unisoc),
│   │                                            #   7 hệ điều hành TEE, crypt_mnt_ftr, FBE 4 tầng, .spblob/.weaver, 8 fscrypt & 26 aliases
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
│       └── 11_logical_backups_and_live_adb_ref.c#  55 hàm | [Trường hợp 1] ADB Backup (.ab), ADB sống, Xiaomi MIUI AppLock & SmartSwitch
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

## 3. Chi tiết Mô-đun 2 (Bản Nâng cấp Sạch v2): `android_unlocking` (`974` hàm — Đủ Trường hợp 1 & 2)

> **Cải tiến Chất lượng ở Bản v2:**
> 1. **Loại bỏ 100% nhiễu biên dịch:** Đã cắt bỏ `175` hàm mẫu định dạng chuỗi C++20 `{fmt}` (`0x14043a390..0x1404409a0`) không thuộc logic mật mã.
> 2. **Vá hàm bị khuyết timeout:** Đã khôi phục đầy đủ `143` dòng thân hàm `FUN_140494340` (`CCryptContextV1Samsung::deriveInodeKey`) từ bằng chứng đơn hàm REA `ev_05b437af4feda993c7c6ba910134cea1efe2e8004679d606b816fa83b3fb935c`.
> 3. **Chia mô-đun theo hãng chip & kịch bản:** Tách khối TEE `27.000+` dòng thành 11 tệp phân tầng độc lập nhưng vẫn giữ trọn vẹn **100% hàm của cả Trường hợp 1 (ADB `.ab`, MIUI, SmartSwitch, ADB sống) và Trường hợp 2 (`CPhysicalCryptoEngine` + 7 TEE)**.

| Tệp thành phần | Số hàm | Dải địa chỉ VA trong `.text` | Nội dung & Bằng chứng REA tiêu biểu |
| :--- | :---: | :--- | :--- |
| `include/android_unlocking_structs.h` | — | — | Khôi phục `CPhysicalCryptoEngine` + `CPhysicalCryptoEngineVtbl`, `CAndroidDecryptPlatform` (`Kirin/MTK/Unisoc`), `EAndroidTeeType`, `CAndroidDecryptTeeVtbl`, `SAndroidCryptMntFtrHeader`, `EFscryptContextVariant`, `SHuaweiTrustedCoreHikmHeader` và `26` symbol aliases. |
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

---

## 4. Lưu ý Sử dụng & Kiểm toán Toàn vẹn REA

1. **Tính nguyên bản & Sạch nhiễu:** Toàn bộ `1.342` hàm thực chất (`368` hàm iOS + `974` hàm Android) giữ nguyên tham chiếu dòng gốc `MOBILeditForensic.exe.c:<line>` để đối chiếu chéo với dự án Ghidra `mobile_edit.gpr`.
2. **Loại trừ an toàn:** Các dải mã liên quan đến khai thác bootloader/CVE hoặc kiểm tra bản quyền phần mềm thương mại đã được loại trừ hoàn toàn; mã nguồn chỉ phục vụ nghiên cứu kiến trúc định dạng mật mã và cấu trúc dữ liệu mở khóa pháp y.
3. **Kiểm toán bằng chứng REA:** Tệp `rea_unlocking_modules_ledger.json` lưu mã băm `SHA-256` của toàn bộ `20` tệp kèm hồ sơ `ReconstructionObligationLedger` (`ev_bb57b9e940a6824966404501be535729064a42558200af34116a1458c76c5ba5`) và đánh giá độ phủ `evaluate_reconstruction_coverage` đạt **`ready`** (`reasons: 0`).
