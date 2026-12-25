# Android Unlocking & Forensic Decryption Engine (`qunlocking` C++ Reconstruction)

Tái tạo mã nguồn C++17 hoàn chỉnh cùng hệ thống build **CMake + MSVC v143 x64** và bộ kiểm thử **27 CTest suites** cho toàn bộ **17 phân hệ** mở khóa / giải mã Android (`qunlocking`) và nhánh **port C++17 `mtkclient`** (`qunlocking::mtk`), đi kèm bộ tệp C giải dịch đã làm sạch và sổ cái bằng chứng **REA + Ghidra**.

---

## Cấu trúc Repository

```text
.
├── common_ghidra_types.h                        # Kiểu nguyên thủy Ghidra C & layout ABI MSVC x64 STL (MsvcStdString, map, shared_ptr)
├── Danh_Sach_Thiet_Bi_Va_Chip_Mo_Khoa.xlsx      # Ma trận 31 họ SoC/TEE & 54 thiết bị tham chiếu (nguồn sinh device_manifest.json)
├── rea_unlocking_modules_ledger.json            # Sổ cái bằng chứng REA v3 (26 bề mặt, 44 nghĩa vụ, status: ready)
├── README_MODULES.md                            # Sổ tay chỉ mục địa chỉ ảo (VA) và mô tả 17 cụm mô-đun Android đầu-cuối
└── android_unlocking/
    ├── include/
    │   └── android_unlocking_structs.h          # Struct, enum EAndroidTeeType, CDeviceCryptoEngineLayout, crypt_mnt_ftr, fscrypt, HIKM & 46 aliases
    ├── src/                                     # 17 tệp nguồn C giải dịch từ Ghidra khép kín trọn luồng đầu-cuối (3.874 hàm)
    └── cpp/                                     # Mã nguồn C++17 tái tạo, nhánh port mtkclient (mtk/), CMake build, runtime tự chứa & 27 CTest suites
        ├── CMakeLists.txt                       # Cấu hình CMake (qunlocking_objs, qunlocking.lib, plugins, qunlocking_cli, tests)
        ├── CMakePresets.json                    # Preset windows-msvc-x64 (Ninja + cl.exe x64)
        ├── vcpkg.json                           # Manifest tùy chọn khi tắt QUNLOCKING_USE_BUNDLED_RUNTIME
        ├── include/qunlocking/                  # Header class hierarchy, Qt5 x64 ABI stand-in & mtk/ headers
        ├── mtk/                                 # Port C++17 mtkclient (BROM, Preloader, XFlash/XML/Legacy DA, SLA, ExpTools, SurgicalUserdata)
        ├── plugins/                             # Plugin DLL rời cho SoC (qunlocking_mtk, qunlocking_spd, qunlocking_exn)
        ├── runtime/                             # Runtime tự chứa trên Windows CNG (bcrypt.lib, crypt32.lib) + winsqlite3.lib + Qt5 minimal ABI
        ├── tools/                               # CLI qunlocking_cli (read-only guard mặc định), gen_device_manifest.ps1, gen_mtk_*.py
        └── tests/                               # Kiểm tra tĩnh ABI layout + 27 CTest suites mật mã, E2E FBE/F2FS/Ext4 & MTK loopback
```

Chi tiết ánh xạ từng đơn vị `.c` sang `.cpp` và kiến trúc runtime xem tại [`android_unlocking/cpp/README.md`](android_unlocking/cpp/README.md).

---

## Yêu cầu & Hướng dẫn Build nhanh (Windows x64)

- **Visual Studio 2022** (MSVC v143 `cl.exe` x64 + Windows 10/11 SDK — sử dụng sẵn `bcrypt.lib` và `winsqlite3.lib`, **không cần cài đặt thêm thư viện ngoài**).
- **CMake >= 3.20** và **Ninja**.

Mở **x64 Native Tools Command Prompt for VS 2022** và chạy:

```bat
cd android_unlocking\cpp
cmake --preset windows-msvc-x64
cmake --build --preset windows-msvc-x64
ctest --preset windows-msvc-x64 --output-on-failure
```

Để tái sinh `tests/device_manifest.json` từ `Danh_Sach_Thiet_Bi_Va_Chip_Mo_Khoa.xlsx`:

```powershell
powershell -ExecutionPolicy Bypass -File android_unlocking\cpp\tools\gen_device_manifest.ps1
```
