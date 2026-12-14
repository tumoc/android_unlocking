# STYLE_GUIDE.md — Quy ước tái tạo C++ từ mã解 dịch Ghidra

Mục tiêu: tái tạo mã **C++ gốc** của `qme\src\qunlocking\*.cpp` (MOBILeditForensic.exe
v9.8.0.34378, MSVC v143 x64, Qt5 + OpenSSL 1.1 + OpenCL) từ các tệp `.c` do Ghidra
xuất trong `../src/`. Trung thành **hành vi + layout bộ nhớ + literal**; đặt lại
**tên lớp/hàm** theo bằng chứng REA (`../include/android_unlocking_structs.h` §7 +
ledger). Đây là *reconstruction để đọc/kiểm toán*, không phải bản dịch 1:1 từng dòng
Ghidra — idiom sinh bộ nhớ của MSVC được thay bằng C++ tương đương.

---

## 1. Bố cục đầu ra

```text
F:\mobile_edit\android_unlocking\cpp\
├── STYLE_GUIDE.md                 (tệp này)
├── README.md                      (bản đồ .c → .cpp, trạng thái)
├── include\
│   └── qunlocking\
│       ├── crypto_engine.h        (CPhysicalCryptoEngine, CKirinCryptoEngine,
│       │                           CAndroidDecryptPlatform)   [ĐÃ VIẾT — dùng chung]
│       ├── android_decrypt_tee.h  (CAndroidDecryptTee base + vft slot map) [ĐÃ VIẾT]
│       └── <Unit>.h               (header riêng của mỗi agent, nếu cần chia sẻ)
├── CryptoEngine.cpp               (01 — đơn vị gốc CryptoEngine.cpp)
├── AndroidDecryptPlatform.cpp     (01 — đơn vị gốc AndroidDecryptPlatform.cpp)
├── AndroidDecrypt.cpp / AndroidDecryptRee.cpp / AndroidDecryptOperations.cpp   (02)
├── AndroidDecryptTrustedCoreTee.cpp                                                     (03)
├── AndroidDecryptKinibiTee.cpp / AndroidDecryptTeegrisTee.cpp
│   AndroidDecryptMdfppKeymaster.cpp / AndroidDecryptTrustonicTrustlets.cpp               (04)
├── AndroidDecryptSoterTee.cpp / AndroidDecryptT6Tee.cpp
│   AndroidDecryptUnisocTrustOsTee.cpp                                                     (05)
├── AndroidDecryptTrustlet.cpp / AndroidDecryptFuchsiaTee.cpp / AndroidDecryptAvb.cpp
│   AndroidDecryptTrustyKeymaster.cpp / AndroidDecryptOpTeeRpmb.cpp                         (06)
├── CFullDisk.cpp / BlockDecryptor.cpp / PhysicalEncryptionInfo.cpp                          (07)
├── CFileBased.cpp / AndroidKeystore.cpp                                                    (08)
├── CryptContext.cpp                                                                         (09)
├── PhysicalCracker.cpp                                                                      (10)
└── AndroidBackupCracker.cpp / CAndroidDeviceCracker.cpp / MiuiAppLockCracker.cpp
    CSmartSwitchBackupCracker.cpp                                                            (11)
```

Một tệp `.cpp` cho **mỗi đơn vị biên dịch gốc**. Tên đơn vị lấy từ literal
`QMessageLogger` trong thân hàm (`...qunlocking\<Unit>.cpp`) hoặc bảng đơn vị trong
`README_MODULES.md` / comment đầu tệp `.c` (`Original Units:`).

## 2. Namespace & tên lớp/hàm

```cpp
namespace qunlocking {
// ... bằng chứng: qunlocking::CKirinCryptoEngine::vftable (Ghidra symbol)
} // namespace qunlocking
```

- Lớp giữ nguyên tên chứng kiến: `CPhysicalCryptoEngine`, `CKirinCryptoEngine`,
  `CAndroidDecryptPlatform`, `CAndroidDecryptTee` + 7 TEE con, `CFullDisk`,
  `CFdeBlockDecryptor`, `CFdeMtkBlockDecryptor`, `CFileBased`, `CCryptContext*`,
  `CPhysicalCracker`, `CAndroidBackupCracker`, `CMiuiPasswordCracker`, ...
- **Alias có sẵn trong structs.h §7** → dùng đúng reconstructed symbol
  (vd. `FUN_1403e7d20` → `CPhysicalCryptoEngine::deriveFromJsonMap`,
  `FUN_1403ecf60` → `AndroidDecrypt::initAndDetectTee`, ...).
- FUN không có alias → đặt tên **mô tả camelCase** theo ngữ cảnh + ghi FUN id gốc
  trong comment header hàm.
- Member: prefix `m_`. Local: tên có nghĩa (không giữ `local_70`, `lVar1`).
- Enum/struct từ structs.h: dùng nguyên (`EAndroidTeeType`, `EAndroidSoCPlatform`,
  `SAndroidCryptMntFtrHeader`, ...).

## 3. Comment header mỗi hàm (BẮT BUỘC)

```cpp
/* [VA: 0x1403e7d20 | MOBILeditForensic.exe.c:634630 | FUN_1403e7d20]
 * Reconstructed: qunlocking::CPhysicalCryptoEngine::deriveFromJsonMap
 *                (vtbl slot [0] deriveHardwareKey)
 * Original unit: CryptoEngine.cpp (theo QMessageLogger line)
 * Evidence:      ev_... (nếu ledger có)
 */
```

Mỗi block `/* [VA: ... */` trong tệp `.c` phải xuất hiện **đúng một lần** trong
output. Xác minh: đếm `/* [VA:` của `.c` == tổng số hàm trong các `.cpp` tương ứng.

## 4. Ánh xạ FUN → đơn vị biên dịch gốc

1. Literal `QMessageLogger` (`"c:\\Build\\...\\qunlocking\\<Unit>.cpp", <line>`)
   trong thân hàm cho biết **đơn vị + dòng gốc** → ghi vào comment.
2. Không có literal: suy theo dải VA, hàm lân cận, và class mà `param_1` thao tác
   (layout +0x00 vftable, offset field theo structs.h).
3. Hàm `dtor/ctor/thunk` không có logger: gán vào đơn vị chứa class của nó.

## 5. Bảng chuyển đổi idiom Ghidra → C++

| Ghidra | Tái tạo |
| :-- | :-- |
| `param_1` là tham số đầu, có `*(code**)*param_1` | `this` (method của class) |
| `(T*)(param_1 + k)` | trường theo layout structs.h (`+0x08` → `m_json`...) |
| `QString::fromAscii_helper("k", n)` | `QString::fromLatin1("k")` / literal key |
| `QJsonObject::value/insert/contains/toObject` | `.value()/.insert()/.contains()/.toObject()` |
| `X::~X(&local)` tường minh từng dòng | RAII — xoá, để scope lo |
| `FUN_140e361a4(n)` / `thunk_FUN_140e3676c(p)` | `operator new/delete` → RAII std::string/QByteArray |
| `_invalid_parameter_noinfo_noreturn()`, `FUN_1400e7ad0`, `FUN_1400eab20` | comment `/* ext: MSVC size/length guard */` |
| `CONCAT11/12/13(a,b,c)` | pack little-endian: `b0 | b1<<8 | b2<<16 ...` |
| `LOCK()/UNLOCK()` quanh `*(int*)(ctrl+8)` | atomic refcount tăng/giảm — giữ comment `/* QAtomicInt _Uses */` |
| vòng lặp giải phóng `QArrayData::allocate/deallocate` + `~QByteArray` từng phần tử | `QList<T>` / `std::vector<T>` |
| `FUN_1400e1f80()` + `FUN_140565240(log,&ts,<type>,file,line)` + `QTextStream::operator<<` | `qWarning()/qCritical() << ...` — **giữ nguyên văn message**; ghi `// unit:line` |
| `QByteArray::toHex/fromHex/toStdString` | giữ nguyên |
| `QCryptographicHash::hash(data, method)` | giữ nguyên (method theo enum Ghidra) |
| `QByteArray::number/toULong` | giữ nguyên |
| `EVP_*`, `AES_*`, `SHA256_*` (OpenSSL) | giữ nguyên tên |
| FUN ngoài tập carved (OpenSSL/Qt/STL chưa tách) | giữ `FUN_xxxxxxxx` + comment `/* ext: <suy đoán> */` |
| `// WARNING: Subroutine does not return` | giữ thành comment |
| `DAT_...`, `CONCAT71`, `undefined1 (*) [32]` | con trỏ/buffer theo ngữ cảnh + comment layout |

**GIỮ nguyên:** control flow, thứ tự gọi, hằng số, string literals, offset layout,
thứ tự vftable slot. **KHÔNG modernize quá mức:** không đổi vtbl thô sang
`std::function`, không thay `MsvcStdString` layout bằng abstractions mới khi bằng
chứng chỉ ra layout đó — chỉ ghi comment `// MSVC std::string (MsvcStdString layout)`.

## 6. Header & include

- Mỗi `.cpp` bắt đầu bằng:
  ```cpp
  #include "qunlocking/<unit>.h"          // nếu tạo header riêng
  #include "../include/android_unlocking_structs.h"
  ```
- Class dùng chung ≥ 2 tệp `.cpp` → đưa vào `cpp/include/qunlocking/<Name>.h`
  (include theo `#include "qunlocking/<Name>.h"`).
- Header phải có: member layout comment (`/* +0x00 */`, `/* +0x08 */`, ...),
  vft slot comment, ghi chú `INFERRED`/`UNKNOWN` cho điểm không chắc.
- Không sửa `../include/android_unlocking_structs.h` và `../../common_ghidra_types.h`
  (SHA-256 đã khoá trong ledger).

## 7. Marker độ chắc chắn

- `// INFERRED: <lý do>` — suy ra từ layout/ngữ cảnh, chưa có bằng chứng trực tiếp.
- `// UNKNOWN: <thiếu gì>` — Ghidra không đủ dữ kiện (vd. FUN ext chưa carve).
- `// EVIDENCE: <ev_... | ledger alias>` — có alias/evidence trong structs.h/ledger.

## 8. Định nghĩa & kiểm tra

- C++17 được phép (nested namespace, `if constexpr`...) nhưng **ưu tiên** phong cách
  MSVC v143 / Qt5 cùng thời (không concept/ranges).
- Comment song ngữ: giữ nguyên literal tiếng Anh trong code; ghi chú giải thích
  tiếng Việt được ở comment block đầu tệp.
- Không tệp output nào được ghi đè tệp của agent khác (mỗi agent sở hữu bộ `.cpp`
  của mình + header riêng của mình).
