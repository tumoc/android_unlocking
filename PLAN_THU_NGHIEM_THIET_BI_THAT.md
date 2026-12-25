# Kế hoạch Triển khai & Thử nghiệm Thực tế trên Thiết bị Android Thật (`PLAN_THU_NGHIEM_THIET_BI_THAT.md`)

Tài liệu này hoạch định lộ trình kỹ thuật chi tiết để đưa thư viện tái tạo **`qunlocking.lib`** (từ trạng thái kiểm thử unit test hiện tại) sang **chạy thử nghiệm thực tế với dữ liệu và thiết bị Android thật** trong môi trường phòng lab nghiên cứu / pháp y số.

---

## 1. Kiến trúc Tổng thể: Điểm Đã Có vs. Mảnh Ghép Cần Xây

Hiện tại, toàn bộ **lõi mật mã và máy trạng thái mở khóa** (`29` đơn vị `.cpp` + Windows CNG runtime) đã biên dịch sạch và vượt qua `9/9` bộ CTest. Để nối với thiết bị thật, cần bổ sung **4 tầng giao tiếp (Adapters)** đang được để trống hoặc nối tạm vào `c_ext_noop_ret0`:

```mermaid
flowchart LR
    subgraph Input["Nguồn Thiết bị / Dữ liệu Thật"]
        D1["1. Logical Backup (.ab / MIUI / Keystore)"]
        D2["2. Thư mục / Ảnh Dump Phân vùng (userdata, metadata)"]
        D3["3. Hồ sơ Khóa Phần cứng SoC (crypto_engine.json + rpmb)"]
        D4["4. Thiết bị Android Đang Bật (Live ADB USB)"]
    end

    subgraph Adapters["Các Tầng Adapter Cần Xây Dựng (Giai đoạn 1 → 4)"]
        A1["GĐ 1: CLI Runner (qunlocking_cli.exe)"]
        A2["GĐ 2: Host Filesystem Bridge (std::filesystem -> FUN_14041a*)"]
        A3["GĐ 3: JSON Hardware Oracle Loader & TEE Cross-TU Wiring"]
        A4["GĐ 4: ADB Transport Shim (CDeviceSource -> adb.exe)"]
    end

    subgraph Core["Lõi Đã Có Sẵn Trong Repo (qunlocking.lib)"]
        C1["Module 10-11: Backup, MIUI & Physical CPU Verifiers"]
        C2["Module 07-09: FDE, FBE Synthetic Password & 8 fscrypt"]
        C3["Module 01-06: CPhysicalCryptoEngine + 7 TEE Emulators"]
    end

    D1 --> A1 --> C1
    D2 --> A2 --> C2
    D3 --> A3 --> C3
    D4 --> A4 --> C1
    C3 --> C2
```

---

## 2. Lộ trình Triển khai 4 Giai đoạn (Từ Dễ Đến Khó)

### Giai đoạn 1: Xây dựng CLI Tool (`qunlocking_cli.exe`) & Thử nghiệm trên File Trích xuất Thật
> **Mục tiêu:** Chạy thử nghiệm thành công ngay với máy Android thật (qua bản sao lưu `adb backup` hoặc máy test đã root/TWRP) mà chưa cần viết trình đọc phân vùng hay trích xuất khóa TrustZone.

1. **Tạo target thực thi `qunlocking_cli`** trong [CMakeLists.txt](android_unlocking/cpp/CMakeLists.txt):
   - Thêm tệp nguồn mới `android_unlocking/cpp/tools/qunlocking_cli.cpp` liên kết trực tiếp với `qunlocking.lib`.
2. **Hỗ trợ 4 lệnh CLI đầu tiên (sử dụng trực tiếp các hàm đã chạy thật 100% trên CPU/CNG):**
   - `verify-ab --input <backup.ab> --wordlist <passwords.txt>`:
     - Đọc header tệp Android Backup (`ANDROID BACKUP\n`), trích `user-salt`, `cksum-salt`, `rounds`, `iv`, `master-key-blob`.
     - Nạp trực tiếp vào các trường của `qunlocking::CAndroidBackupCracker` ([android_backup_cracker.h](android_unlocking/cpp/include/qunlocking/android_backup_cracker.h)) và gọi `verifyCandidate()` (cần nối thêm hàm giải bọc blob `FUN_1403d19c0` trong `ext_symbols_runtime.cpp` bằng `qunlocking_cng::aesCbcCrypt`).
   - `verify-miui --type-file <access_control_password_type.key> --key-file <access_control.key> --salt <int64> --wordlist <pins.txt>`:
     - Nạp byte trực tiếp vào `CMiuiPasswordCracker` ([miui_password_cracker.h](android_unlocking/cpp/include/qunlocking/miui_password_cracker.h)) để kiểm chứng PIN / Pattern khóa ứng dụng Xiaomi thật.
   - `decrypt-fde --footer <footer.bin> --partition <userdata.img> --password <pin> [--mtk-lba <offset>] --out <plain.img>`:
     - Gọi `filesystem_library::parseCryptoFooter` + `parseFdeKdfSpecFromFooter` ([CFullDisk.cpp](android_unlocking/cpp/CFullDisk.cpp)).
     - Giải mã từng sector `512B`/`4096B` qua `CFdeBlockDecryptor` hoặc `CFdeMtkBlockDecryptor` ([BlockDecryptor.cpp](android_unlocking/cpp/BlockDecryptor.cpp)).
   - `decrypt-fscrypt --variant <0..7> --master-key <hex> --xattr <xattr.bin> [--in-file <enc> | --in-name <b32>]`:
     - Gọi factory `cryptContextCreateFromXattrType`, `decryptContentXts`, và `decryptFilenameCts` ([CryptContext.cpp](android_unlocking/cpp/CryptContext.cpp)).
3. **Quy trình lấy mẫu từ thiết bị thật ở Giai đoạn 1:**
   - **Máy không root (Android <= 11):** Cắm cáp bật USB Debugging → chạy `adb backup -f real_test.ab com.android.providers.settings` (đặt mật khẩu kiểm thử) → chạy `qunlocking_cli verify-ab`.
   - **Máy test đã root / cài TWRP:** `adb pull` một thư mục mã hóa `fscrypt` kèm `getfattr -d -e hex` và khóa từ keyring hoặc `access_control.key` (Xiaomi) để đối chiếu kết quả giải mã byte-chính-xác với bản rõ trên máy.

---

### Giai đoạn 2: Cầu nối Hệ thống Tệp (`Filesystem Bridge`) & Nối Kín Luồng FBE 4 Tầng
> **Mục tiêu:** Cho phép truyền vào một thư mục chứa ảnh giải nén của phân vùng `userdata` + `metadata` từ máy thật, để bộ điều phối `AndroidDecrypt::unlockFbeHierarchy` tự động quét khóa `/data/misc/vold/user_keys/...` và `/data/system_de/0/spblob/...`.

1. **Thay thế các stub đọc tệp đang trỏ vào `c_ext_noop_ret0`** trong [ext_alternatenames.inc](android_unlocking/cpp/runtime/ext_alternatenames.inc) bằng cài đặt thật trên `std::filesystem` trong [ext_symbols_runtime.cpp](android_unlocking/cpp/runtime/ext_symbols_runtime.cpp):
   - `FUN_14041a850`: Trả về danh sách cặp mount point `{"/data", "<host_dir>/userdata"}`, `{"/metadata", "<host_dir>/metadata"}` dưới dạng `SMsvcStringPairVector` (`0x40` B/phần tử).
   - `FUN_14041a3c0`: Duyệt danh sách tệp trong thư mục (`std::filesystem::directory_iterator`) và điền vào `MsvcStdVector` các `MsvcStdString`.
   - `FUN_14041bb10`: Đọc toàn bộ nội dung tệp nhị phân trên đĩa vào `MsvcStdString` (đảm bảo dùng `qunlocking_abi::msvcStrAssign` để tương thích cơ chế giải phóng `[ptr - 8]` cho tệp `> 4KB`).
   - `FUN_14041b2b0`: Đọc phân vùng thô theo nhãn (`"teecfg"`, `"vbmeta"`, `"tz"`...) từ `<host_dir>/partitions/<tag>.bin`.
2. **Nối kín các hàm liên đơn vị (Cross-TU) đang bị stub giữa `AndroidDecrypt.cpp` ↔ `CFileBased.cpp` / `CFullDisk.cpp`:**
   - Kiểm toán và nối toàn bộ nhóm hàm `FUN_14044c*` .. `FUN_140456*` trong [ext_alternatenames.inc](android_unlocking/cpp/runtime/ext_alternatenames.inc#L365-L380) (`FUN_14044deb0`, `FUN_14044e830`, `FUN_14044f0f0`, `FUN_14044f190`, `FUN_14044ffc0`, `FUN_1404508a0`, `FUN_140450970`, `FUN_1404524a0`, `FUN_140452ba0`, `FUN_140453e30`, `FUN_1404548f0`, `FUN_1404552d0`, `FUN_140456150`, `FUN_1404564a0`, `FUN_140456590`) sang đúng symbol đã tái tạo trong `CFileBased.cpp` và `CFullDisk.cpp` (giống cách đã nối `FUN_140455f60` và `FUN_140413530..FUN_1404145d0`).
3. **Thử nghiệm thực tế với Mode 6 (Synthetic Password không cần Gatekeeper TEE) trên máy thật:**
   - Trên thiết bị test chạy Android 8–11 có khóa phần mềm hoặc đã trích xuất được `.spblob` + `.secdis` + `.pwd`:
   - Chạy `unlockFbeHierarchy` → sinh `SPhysicalVerifyParams0x1A8` (Mode 6) → truyền vào `CPhysicalCracker::verifyCandidateCpu` ([PhysicalCracker.cpp](android_unlocking/cpp/PhysicalCracker.cpp)) để kiểm chứng mã PIN thật và thu về khóa CE/DE 64-byte.

---

### Giai đoạn 3: Thử nghiệm Offline với 7 Môi trường TEE Phần cứng (`crypto_engine.json`)
> **Mục tiêu:** Mở khóa và giải bọc Keymaster blob gắn với phần cứng (Hardware-bound) cho 47/54 dòng máy nằm trong diện `dispatchable` của [device_manifest.json](android_unlocking/cpp/tests/device_manifest.json).

1. **Chuẩn hóa định dạng gói Artifact đầu vào cho mỗi thiết bị test (`device_bundle/`):**
   ```text
   device_bundle/
   ├── crypto_engine.json       # Hồ sơ CPhysicalCryptoEngine theo schema structs.h §1A
   ├── partitions/
   │   ├── vbmeta.img           # Dùng cho AVB Root-of-Trust (m06)
   │   ├── teecfg.img           # Cho Unisoc TrustOS (TEE=8)
   │   └── trustlets/           # UUID .tlbin / TA binaries cho Kinibi/Teegris/T6/OP-TEE
   ├── metadata/                # Cây thư mục /metadata/vold/...
   └── userdata/                # Cây thư mục /data/misc/vold/..., /data/system_de/0/spblob/...
   ```
2. **Schema chuẩn của `crypto_engine.json` (nạp vào `CPhysicalCryptoEngine::fromJson`):**
   ```json
   {
     "type": 7,
     "version": 1,
     "crypto_engine": {
       "<algo_id_le32_plus_input_hex>": "<derived_hw_key_hex>"
     },
     "rpmb": "<hex_raw_256B_jedec_frames>",
     "ufs_keys": "<hex_1920B_kirin_30_slots>",
     "ufs_master_key": "<hex_kirin_master>",
     "ufs_keys_algorithm": 0,
     "fbe2_ca_mk": true
   }
   ```
3. **Nối thực thi vào `qunlocking_device_tests` (Hoàn thiện `[STUB] artifact load` trong [device_harness.cpp](android_unlocking/cpp/tests/device_harness.cpp)):**
   - Thay thế phần stub trong `device_harness.cpp` để khi truyền cờ `--bundle <path>`, harness tự động khởi tạo `CPhysicalCryptoEngine` từ `crypto_engine.json`, gọi `AndroidDecrypt::initAndDetectTee` (`FUN_1403ecf60`) để dựng đúng 1 trong 7 lớp TEE (`TrustedCore`, `Soter`, `T6`, `Kinibi`, `Fuchsia/OP-TEE`, `UnisocTrustOs`, `Teegris`) và chạy thử thách PIN/Password thật.
4. **Thứ tự chọn máy thật khuyên dùng khi test Giai đoạn 3:**
   - **Ưu tiên 1 (Dễ lấy mẫu nhất):** Máy chip **MediaTek** tầm trung đời Android 9–11 (vd. Redmi 6A / Redmi 9 / Redmi Note 8 Pro — `EAndroidTeeType` `{3, 4, 5, 7}`) hoặc **Unisoc** (Tiger T606/SC9863A — `TEE=8`), có sẵn môi trường dump phân vùng `rpmb` + `userdata` trong phòng lab.
   - **Ưu tiên 2:** Máy **Huawei Kirin** cũ (Kirin 710 / 960 / 980 — `TEE=1,2`, kiểm thử `HIKM` + FBE2 30-slot UFS) và **Samsung Exynos** đời S8–S10/A50 (`TEE=5,9`, kiểm thử `MDFPP`).
   - **Không dùng để test offline dump:** Google Pixel 3–9 (Titan M/M2), Samsung S21+ (Knox Vault), flagship Qualcomm đời mới có Weaver (đã được đánh dấu `blocked` trong manifest).

---

### Giai đoạn 4: Thử nghiệm Trực tiếp qua Cáp USB (`Live-ADB Transport`)
> **Mục tiêu:** Hỗ trợ kịch bản Trường hợp 1B — thiết bị đang bật và đã ủy quyền ADB (`adb devices`), phục vụ trích xuất/giải mã `CAndroidDeviceKeystore` và `CAndroidDeviceCracker`.

1. **Cài đặt lớp giả lập `qsources::CDeviceSource` tối giản trong `runtime/`:**
   - Bọc lệnh gọi tiến trình `adb.exe shell ...` / `adb.exe pull ...` của Android SDK Platform-Tools.
   - Cài đặt các hàm cầu nối `FUN_140111d50` (resolve device source), `FUN_140bd48a0` (lấy handle thiết bị), `FUN_140bba4b0` (thực thi truy vấn trên thiết bị) và nối RTTI `qsources_CDeviceSource_RTTI_Type_Descriptor` để `__RTDynamicCast` trong `CAndroidDeviceCracker` nhận diện đúng nguồn thiết bị sống.
2. **Tích hợp vào CLI:**
   - `qunlocking_cli live-keystore --serial <adb_serial>` → khởi tạo `CAndroidDeviceKeystore` ([AndroidKeystore.cpp](android_unlocking/cpp/AndroidKeystore.cpp)) để kiểm thử đọc và giải mã kho khóa trên thiết bị thật đang kết nối USB.

---

## 3. Danh mục Kiểm tra (Checklist) Theo Từng Mốc Bàn Giao

| Mốc (Milestone) | Tệp cần tạo mới / chỉnh sửa | Tiêu chí Hoàn thành (Definition of Done) |
| :--- | :--- | :--- |
| **M1 — CLI & Logical/FDE/fscrypt Thật** | `cpp/tools/qunlocking_cli.cpp`, `cpp/CMakeLists.txt`, `cpp/runtime/ext_symbols_runtime.cpp` (`FUN_1403d19c0`) | Mở khóa thành công file `.ab` tạo từ lệnh `adb backup` trên máy thật; giải mã đúng 100% file & tên file `fscrypt` lấy từ máy test đã root. |
| **M2 — Host Filesystem & FBE 4-Tier** | `cpp/runtime/ext_symbols_runtime.cpp` (`FUN_14041a*`), `cpp/runtime/ext_alternatenames.inc` (nối `FUN_14044c*..456*`) | Chạy `qunlocking_cli unlock-fbe --root-dir <dump_dir> --pin <pin>` đi qua trọn vẹn 4 tầng Metadata → Global DE → User 0 DE → User 0 CE không rơi vào bất kỳ hàm `c_ext_noop_ret0` nào. |
| **M3 — Hardware TEE Offline Bundle** | `cpp/tests/device_harness.cpp`, `cpp/runtime/ext_symbols_runtime.cpp` (`FUN_1403e7960` Kirin UFS unwrap) | Nạp gói `device_bundle/` (gồm `crypto_engine.json` + `rpmb` + `userdata`) của ít nhất 1 máy MediaTek/Kirin thật, giả lập TEE trả về đúng khóa Gatekeeper/Keymaster và mở khóa thành công CE key. |
| **M4 — Live ADB Integration** | `cpp/runtime/adb_device_source.cpp`, `cpp/tools/qunlocking_cli.cpp` | Cắm điện thoại test bật USB Debugging, liệt kê và kiểm thử thành công đường `CAndroidDeviceKeystore` / `CAndroidDeviceCracker` qua `adb.exe`. |

---

## 4. Rủi ro Kỹ thuật & Lưu ý Quan trọng Khi Thực hiện

1. **Ràng buộc ABI Chuỗi 32-byte (`MsvcStdString`):**
   - Mọi dữ liệu bạn nạp từ file thật vào các hàm tái tạo **bắt buộc** phải khởi tạo qua `qunlocking_abi::msvcStrConstruct` / `msvcStrAssign` (trong [msvc_string_abi.h](android_unlocking/cpp/runtime/msvc_string_abi.h)). Tuyệt đối không ép kiểu trực tiếp `std::string` chuẩn của Debug CRT hoặc `malloc` thường cho các buffer `> 4095 bytes`, vì mã giải dịch của các hàm tái tạo sẽ đọc con trỏ gốc tại `[heap_ptr - 8]` và gọi `_invalid_parameter_noinfo_noreturn()` nếu lệch căn chỉnh 32-byte.
2. **Kiểm toán Stub `c_ext_noop_ret0` trước khi chạy luồng mới:**
   - Khi mở rộng sang luồng mới ở Giai đoạn 2 & 3, nên tạm thời thêm một dòng log cảnh báo (hoặc breakpoint) bên trong hàm `c_ext_noop_ret0()` tại [ext_symbols_runtime.cpp](android_unlocking/cpp/runtime/ext_symbols_runtime.cpp#L1028). Bất kỳ hàm ngoại vi nào thực sự được gọi ở runtime sẽ lập tức lộ diện trên stack trace để nối nốt thay vì âm thầm trả về `0`.
3. **Tuân thủ Pháp lý & Phạm vi Phòng Lab:**
   - Chỉ thực hiện trích xuất và thử nghiệm trên thiết bị thuộc quyền sở hữu của phòng lab / dự án nghiên cứu với mật khẩu kiểm thử tự đặt để đối chiếu độ chính xác của thuật toán.

---

## 5. Quy trình Thực thi Tổng hợp trên Xiaomi Redmi Note 9 (`merlin` / MediaTek Helio G85 `MT6769Z`, `hwCode=0x0707`)

Hiện tại toàn bộ **17 cụm (`77` đơn vị biên dịch `qunlocking.lib`)**, **3 plugin DLL SoC độc lập** (`plugins/qunlocking_mtk.dll`, `qunlocking_spd.dll`, `qunlocking_exn.dll`), kho gói `CHostDirPackageRepository` (`UNL/unlocking.db`), và hệ thống nối khít hàm liên đơn vị (**`16/16` CTest PASS — `stub_hits == 0`**) đã hoàn tất. Quy trình 3 bước đầu-cuối cho chiếc **Redmi Note 9** cắm cáp USB trực tiếp như sau:

### Bước 1: Khởi tạo Kho Gói Phần cứng (`packages/UNL/unlocking.db`) & Đóng gói DA/Config
Khởi tạo schema SQLite chuẩn (`chipsets`, `phones`, `unlockings`, `unlockingsData`, `mtkChips`, `mtkDownloadAgents`, `edlProgrammers`) kèm hồ sơ sẵn cho **Xiaomi Redmi Note 9 (`merlin`, `MT6769Z`, `hwCode=0x0707`)**:

```bat
build\msvc-x64\qunlocking_cli.exe pack-repo --repo packages --init --seed-redmi-note9
```

Nếu phòng lab có tệp Download Agent / chip config riêng cho `MT6769Z`, đóng gói thêm vào kho (tùy chọn mã hóa `AES-256-CBC` theo khóa dẫn xuất `SHA-256(unlockingId + "Compelson")`):

```bat
build\msvc-x64\qunlocking_cli.exe pack-repo --repo packages --add-file MTK_AllInOne_DA.bin --rel UNL/mtk/MT6769Z_DA.bin --encrypt --unlocking-id 70701
```

### Bước 2: Kết nối Thiết bị & Thu thập Gói Phân vùng + Khóa Phần cứng (`acquire-device`)
`CMTKSource` tự động nạp động `plugins/qunlocking_mtk.dll` qua `LoadLibraryW`, hỗ trợ 3 chế độ kết nối (`--device`):
- `COMx` (ví dụ `COM5`): Giao tiếp trực tiếp cổng USB VCOM MediaTek BROM (`0xA0 0x0A 0x50 0x05` + lệnh `0xFD` đọc `hwCode = 0x0707`).
- `mtkclient` (hoặc đặt biến môi trường `QUNLOCKING_MTKCLIENT_CMD`): Cầu nối tự động sang công cụ `mtk` Python trong phòng lab để dump phân vùng `metadata`, `userdata`, `vbmeta`, `rpmb` và trích khóa SEJ/HUK.
- `bundle:<thư_mục>` hoặc `mock:mt6769z`: Nạp từ thư mục dump sẵn hoặc chạy kiểm thử mô phỏng `MT6769Z`.

```bat
build\msvc-x64\qunlocking_cli.exe acquire-device --soc mtk --repo packages --device COM5 --out-dir redmi_note9_bundle
```
Kết quả sinh ra trong `redmi_note9_bundle/` gồm `keys.json` (`CHardwareKeyManager` format) và ảnh phân vùng vật lý.

### Bước 3: Mở khóa Cây Khóa FBE 4 Tầng & Giải mã Phân vùng `userdata` (`unlock-fbe`)
Chạy lệnh tổng hợp `unlock-fbe` để đi xuyên suốt 4 tầng (`Metadata` → `Global DE` → `User 0 DE` → truy vấn SQLite `locksettings.db` tìm `sp-handle`, đọc `.pwd`/`.secdis`/`.spblob`, điều phối `CPasswordScheduler` khôi phục mã PIN 4–6 chữ số → giải bọc khóa gốc `User 0 CE` 64-byte → giải mã trực tiếp cây thư mục `Ext4` / `F2FS` qua `CPhysicalImageSource`):

```bat
build\msvc-x64\qunlocking_cli.exe unlock-fbe --bundle redmi_note9_bundle --userdata redmi_note9_bundle\userdata.img --pin-len 4 --ls / --out-keys redmi_note9_bundle\recovered_fbe_keys.json
```

---

## 6. Quy trình Chung Linh Hoạt Cho Mọi Thiết Bị Được Hỗ Trợ (Vivo Y21 `MT6765` F2FS, Redmi Note 9, Samsung, Unisoc, Qualcomm EDL)

Hệ thống hiện đạt **`17/17` CTest PASS (`100%`)** và hỗ trợ **mọi dòng máy nằm trong danh sách hỗ trợ** ([device_manifest.json](android_unlocking/cpp/tests/device_manifest.json)) mà **không cần sửa mã hay biên dịch lại cho từng máy**:

### Bước 1 (Chỉ chạy 1 lần duy nhất): Nạp Toàn bộ Danh mục Chip & Thiết bị Hỗ trợ vào `packages/`
```bat
build\msvc-x64\qunlocking_cli.exe pack-repo --repo packages --init --seed-all-supported
```
Lệnh này khởi tạo `packages/UNL/unlocking.db` với đầy đủ họ MediaTek (`0x0321`..`0x0959`, bao gồm **Vivo Y21 `MT6765` `hwCode=0x0766`**, **Redmi Note 9 `MT6769Z` `hwCode=0x0707`**, **Samsung Galaxy A12**, **Redmi 9C**), Qualcomm EDL (`MSM8953`, `SDM660`, `SM6115`, **`SM6225` Vivo Y21T**, `SM7125`), Unisoc (`T606`/`SC9863A`), Kirin (`710`/`980`) và Exynos (`9611`/`9820`), đồng thời tự chép 3 plugin `qunlocking_mtk.dll`, `qunlocking_spd.dll`, `qunlocking_exn.dll` vào kho.

### Bước 2: Cắm Bất kỳ Thiết bị Nào & Tự động Nhận diện USB (`--soc auto`)
- Với **Vivo Y21 (`MT6765`)** hoặc máy MediaTek bất kỳ: tắt nguồn hoàn toàn → giữ **Vol+ và Vol-** rồi cắm cáp USB (hoặc vào chế độ EDL 9008 / Unisoc FDL / Samsung Odin trên các dòng chip tương ứng):
```bat
build\msvc-x64\qunlocking_cli.exe acquire-device --soc auto --repo packages --out-dir vivo_y21_bundle
```
- `qunlocking_cli` tự động quét Win32 PnP USB VID/PID (`VID_0E8D` → MediaTek, `VID_05C6&PID_9008` → Qualcomm EDL, `VID_1782` → Unisoc, `VID_04E8` → Exynos, `VID_12D1` → Kirin).
- Trên MediaTek, `qunlocking_mtk.dll` tự đọc `hwCode` thực tế của máy (ví dụ `0x0766` trên Vivo Y21), trích xuất các phân vùng khóa (`metadata.img`, `tee1.img`, `vbmeta.img`, `nvcfg.img`, `protect1.img`, `rpmb.bin`) và quét chữ ký nhị phân trong `tee1.img` (`BF_TRUSTKERNEL` → `TrustKernel T6` `TEE=4`, `MCLF`/`Kinibi` → `TEE=5`, `OPTE`/`beanpod` → `TEE=7`, `soter` → `TEE=3`) để ghi chính xác `"type"` vào `keys.json`.
- Để dump thêm phân vùng `userdata.img` (định dạng **F2FS** trên Vivo Y21 hoặc **Ext4** trên Redmi Note 9): đặt `set QUNLOCKING_MTK_DUMP_USERDATA=1` hoặc chạy `python F:\tools\mtkclient\mtk.py r userdata vivo_y21_bundle\userdata.img`.

### Bước 3: Xác minh PIN / Pattern / Passcode & Giải mã Tự động (Ext4 / F2FS + 7-TEE Factory)
```bat
:: Thử dải mã PIN từ 4 đến 6 chữ số (phổ biến trên Vivo Y21 & Xiaomi):
build\msvc-x64\qunlocking_cli.exe unlock-fbe --bundle vivo_y21_bundle --pin-len 4-6 --threads 0 --ls /

:: Hoặc thử khóa hình vẽ 3x3 (Pattern), Mask biết trước một phần, hoặc Wordlist:
build\msvc-x64\qunlocking_cli.exe unlock-fbe --bundle vivo_y21_bundle --pattern --ls /
build\msvc-x64\qunlocking_cli.exe unlock-fbe --bundle vivo_y21_bundle --mask 19??88 --ls /
build\msvc-x64\qunlocking_cli.exe unlock-fbe --bundle vivo_y21_bundle --wordlist candidates.txt --ls /
```
`unlock-fbe` tự động nhận diện cả ảnh rời (`metadata.img` + `userdata.img`) lẫn ảnh đĩa GPT gộp (`physical.img`), tự động mount cả **F2FS (`0xF2F52010`)** và **Ext4 (`0xEF53`)**, khởi tạo đúng lớp TEE phần cứng từ `keys.json`, và xuất toàn bộ khóa khôi phục ra `unlocked_keys.json` (hoặc đường dẫn chỉ định qua `--out-keys`).
