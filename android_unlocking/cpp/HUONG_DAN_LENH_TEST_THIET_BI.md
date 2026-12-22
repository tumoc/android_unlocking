# Cẩm Nang Lệnh Thử Nghiệm Thiết Bị Thực Tế (`HUONG_DAN_LENH_TEST_THIET_BI.md`)

Tài liệu tra cứu nhanh toàn bộ các lệnh chuẩn của **`qunlocking_cli.exe`** theo **từng dòng chip (SoC)**, **từng loại mật khẩu khóa màn hình**, và **quy trình đảm bảo an toàn Chỉ Đọc (`100% Read-Only`)** cho thiết bị và dữ liệu.

> **Nguyên tắc an toàn cốt lõi:**
> - Giai đoạn cắm cáp (`acquire-device`) được bảo vệ bởi **Chốt khóa cứng Chỉ Đọc (`Hard Read-Only Acquisition Guard`)**: chỉ cho phép lệnh đọc bảng phân vùng (`printgpt`) và đọc dữ liệu ra máy tính (`r`), chặn cứng mọi lệnh ghi/xóa/format/unlock, đồng thời xuất nhật ký kiểm toán `readonly_audit.log`.
> - Giai đoạn thử mật khẩu & giải mã (`unlock-fbe`, `mount-image`) chạy **100% Offline trên máy tính** sau khi đã rút cáp điện thoại — không tăng bộ đếm nhập sai, không bị khóa thời gian chờ và không làm thay đổi bất kỳ bit dữ liệu nào trên điện thoại.

---

## Bước 0 — Khởi tạo Môi trường & Kho Gói Phần cứng (Chỉ chạy 1 lần duy nhất)

Mở **PowerShell** và di chuyển vào thư mục gốc C++:

```powershell
cd F:\mobile_edit\android_unlocking\cpp

# 1. Kiểm tra môi trường (MSVC, UsbDk, MediaTek VCOM Driver, mtkclient, OpenCL GPU)
powershell -ExecutionPolicy Bypass -File .\tools\check_test_env.ps1

# 2. Khởi tạo kho packages/UNL/unlocking.db nạp sẵn toàn bộ danh sách SoC & điện thoại hỗ trợ
.\build\msvc-x64\qunlocking_cli.exe pack-repo --repo packages --init --seed-all-supported
```

---

## Bước 1 — Thu thập Dữ liệu Chỉ Đọc Theo Từng Dòng Máy (`acquire-device`)

### 0. Xem trước kế hoạch lệnh mà KHÔNG chạm vào USB (`--dry-run`)
Luôn có thể chạy trước lệnh này để kiểm tra danh sách lệnh sẽ thực thi:

```powershell
.\build\msvc-x64\qunlocking_cli.exe acquire-device --soc auto --repo packages --out-dir bundles\preview_check --dry-run
Get-Content bundles\preview_check\readonly_audit.log
```

---

### 1A. Dòng máy MediaTek (`Vivo Y21 MT6765`, `Vivo Y21s`, `Redmi Note 9 MT6769Z`, `Redmi 9C`, `Redmi 6A`, `Galaxy A12`...)

1. Sạc pin thiết bị `>= 50%`, chọn **Tắt nguồn (Power off)** hoàn toàn (đợi 5 giây sau khi màn hình tắt hẳn).
2. **Chạy lệnh chờ tự động trên PC TRƯỚC** (công cụ tự canh quét cổng USB mỗi `120ms` trong 120 giây):

```powershell
# Gộp trọn bộ trong 1 lần cắm (tự nhận diện chip + tự nhận diện TEE + đọc các phân vùng khóa + userdata F2FS/Ext4):
.\build\msvc-x64\qunlocking_cli.exe acquire-device --soc auto --repo packages --out-dir bundles\vivo_y21 --dump-userdata

# (Hoặc nếu chỉ muốn đọc nhanh các phân vùng khóa nhỏ vài MB trong vài giây, bỏ cờ --dump-userdata):
.\build\msvc-x64\qunlocking_cli.exe acquire-device --soc auto --repo packages --out-dir bundles\vivo_y21

# (Muốn chạy "sạch" 1 luồng: xóa toàn bộ artifact cũ trong out-dir — *.img, rpmb.bin, keys.json,
#  hwparam.json, unlocked_keys.json — và giữ lại readonly_audit.log, rồi đọc lại TRỌN BỘ phân vùng
#  từ đầu trong 1 phiên BROM duy nhất. Không truyền --fresh thì lệnh vẫn resume từ file dở dang):
.\build\msvc-x64\qunlocking_cli.exe acquire-device --soc auto --repo packages --out-dir bundles\vivo_y21 --fresh
```

3. Khi màn hình hiện `[AUTO-WAIT] Dang canh cong USB...`, trên điện thoại giữ đồng thời **`Vol+` và `Vol-`** rồi cắm cáp USB vào PC:
   - Ngay giây đầu tiên bắt được cổng (`< 0.15s`), màn hình máy tính sẽ đồng thời:
     1. **Bật hộp thoại Popup nổi giữa màn hình** (*tự động đóng sau 4 giây, không làm gián đoạn quá trình đọc*): **`>>> THẢ NGAY PHÍM VOL+ / VOL- TRÊN ĐIỆN THOẠI! <<<`**
     2. **Đổi màu dải chữ trên cửa sổ PowerShell sang nền XANH LÁ RỰC RỠ** + nháy cam thanh Taskbar.
   - **Thả ngay 2 phím `Vol+` & `Vol-`** khi thấy bảng Popup / dải màu xanh lá hiện lên và để máy nằm yên cho tới khi đọc xong.
4. **Ngay khi lệnh đọc xong:**
   - **Rút cáp USB ra khỏi điện thoại.**
   - Nhấn giữ nút **Nguồn liên tục 12–15 giây** (hoặc `Nguồn + Giảm âm lượng` ~15 giây trên Vivo) để thoát chế độ chờ BROM và khởi động lại điện thoại bình thường.

---

### 1B. Dòng máy Qualcomm Snapdragon — Chế độ EDL `9008` (`Vivo Y21T SM6225`, `Redmi Note 7`, `Redmi Note 9S`, `POCO M3`...)

```powershell
# (Nếu hãng yêu cầu tệp Firehose Programmer .elf/.mbn riêng cho mã MSM của máy, nạp vào kho trước):
.\build\msvc-x64\qunlocking_cli.exe pack-repo --repo packages --add-edl prog_firehose_sm6225.elf --msm 0x001B80E1

# Đưa máy vào chế độ Qualcomm HS-USB QDLoader 9008 (VID_05C6&PID_9008) và thu thập:
.\build\msvc-x64\qunlocking_cli.exe acquire-device --soc auto --repo packages --out-dir bundles\qcom_device
```

---

### 1C. Dòng máy Unisoc / Spreadtrum — Chế độ FDL Diag (`Realme C21Y`, `Realme C31 T606/T610`, `SC9863A`...)

```powershell
# Tắt nguồn, giữ phím giảm âm lượng cắm cáp vào cổng SPRD U2S Diag (VID_1782):
.\build\msvc-x64\qunlocking_cli.exe acquire-device --soc auto --repo packages --out-dir bundles\unisoc_device
```

---

### 1D. Dòng máy Samsung Exynos — Chế độ Download / Odin (`Galaxy A50`, `S9`, `S10`...)

```powershell
# Đưa máy vào Download Mode (VID_04E8&PID_685D):
.\build\msvc-x64\qunlocking_cli.exe acquire-device --soc auto --repo packages --out-dir bundles\exynos_device
```

---

### 1E. Trường hợp Đã Có Sẵn File Dump (`userdata.img`, `metadata.img` / `physical.img`, `keys.json`...)
Chỉ cần đặt các tệp vào cùng một thư mục (ví dụ `bundles\my_dump\`) và chuyển thẳng sang **Bước 2** (công cụ tự hỗ trợ cả ảnh rời `metadata.img` + `userdata.img` lẫn ảnh đĩa GPT gộp `physical.img`, tự nhận diện cả **F2FS** lẫn **Ext4**).

---

## Bước 2 — Lệnh Mở Khóa Offline Theo Từng Loại Mật Khẩu (`unlock-fbe`)

> **Lưu ý:** Tất cả các lệnh dưới đây chạy **100% Offline trên PC** sau khi đã rút cáp điện thoại. Tham số `--threads 0` tự động sử dụng tối đa số luồng CPU hiện có.

### 1. Đã biết trước mã PIN / Mật khẩu (Kiểm chứng giải mã tức thì `< 0.1s`)
```powershell
.\build\msvc-x64\qunlocking_cli.exe unlock-fbe --bundle bundles\vivo_y21 --passcode 123456 --ls /
```

### 2. Mã PIN 4 chữ số (`0000` .. `9999` — `10,000` mẫu)
```powershell
.\build\msvc-x64\qunlocking_cli.exe unlock-fbe --bundle bundles\vivo_y21 --pin-len 4 --threads 0 --ls /
```

### 3. Mã PIN 6 chữ số (`000000` .. `999999` — `1,000,000` mẫu, phổ biến trên Vivo Y21 & Xiaomi)
```powershell
.\build\msvc-x64\qunlocking_cli.exe unlock-fbe --bundle bundles\vivo_y21 --pin-len 6 --threads 0 --ls /
```

### 4. Chưa rõ độ dài mã PIN (Quét liên hoàn dải `4-6` chữ số hoặc danh sách `4,6`)
```powershell
# Thử lần lượt 4 số -> 5 số -> 6 số:
.\build\msvc-x64\qunlocking_cli.exe unlock-fbe --bundle bundles\vivo_y21 --pin-len 4-6 --threads 0 --ls /

# Hoặc chỉ thử 4 số rồi nhảy sang 6 số (bỏ qua 5 số):
.\build\msvc-x64\qunlocking_cli.exe unlock-fbe --bundle bundles\vivo_y21 --pin-len 4,6 --threads 0 --ls /
```

### 5. Mã PIN biết trước một vài chữ số theo mặt nạ (`--mask`, ký tự `?` là chữ số chưa biết)
```powershell
# Ví dụ nhớ đầu '12' và đuôi '99' (chỉ quét đúng 100 mẫu từ 120099 đến 129999):
.\build\msvc-x64\qunlocking_cli.exe unlock-fbe --bundle bundles\vivo_y21 --mask 12??99 --threads 0 --ls /
```

### 6. Khóa Hình vẽ nối điểm trên lưới 3×3 (`--pattern` / Gesture `4..9` điểm — `389,112` mẫu hợp lệ)
```powershell
.\build\msvc-x64\qunlocking_cli.exe unlock-fbe --bundle bundles\vivo_y21 --pattern --threads 0 --ls /
```
*(Kết quả `credential` trả về theo thứ tự ô số `1..9` từ trái qua phải, từ trên xuống dưới: hàng 1 = `1 2 3`, hàng 2 = `4 5 6`, hàng 3 = `7 8 9`).*

### 7. Mật khẩu Chữ + Số theo danh sách từ điển (`--wordlist`)
```powershell
.\build\msvc-x64\qunlocking_cli.exe unlock-fbe --bundle bundles\vivo_y21 --wordlist wordlists\candidates.txt --threads 0 --ls /
```

---

## Bước 3 — Duyệt Thư mục & Trích xuất Tệp Đã Giải Mã (`mount-image`)

Khi Bước 2 thành công, khóa gốc 64-byte (`128` ký tự hex) được tự động lưu vào **`bundles\vivo_y21\unlocked_keys.json`**:
- `credential`: Mã PIN / Pattern / Mật khẩu tìm được.
- `ce0_master_key_hex`: Khóa chủ giải mã dữ liệu người dùng (`User 0 CE` — ảnh, tin nhắn, tài liệu).
- `de0_master_key_hex`: Khóa chủ giải mã dữ liệu hệ thống trước khi mở máy (`User 0 DE`).

Dùng `ce0_master_key_hex` để duyệt nhanh mọi thư mục/tệp trên ảnh `userdata.img` (**F2FS** hoặc **Ext4**) mà **không cần quét lại mật khẩu**:

```powershell
# Xem nội dung khóa đã lưu
Get-Content bundles\vivo_y21\unlocked_keys.json

# Liệt kê thư mục gốc và thư mục ảnh Camera của User 0
.\build\msvc-x64\qunlocking_cli.exe mount-image bundles\vivo_y21\userdata.img --fbe-key-hex <DÁN_CE0_MASTER_KEY_HEX_128_KÝ_TỰ> --ls /media/0/DCIM/Camera

# Đọc / trích xuất nội dung một tệp đã giải mã
.\build\msvc-x64\qunlocking_cli.exe mount-image bundles\vivo_y21\userdata.img --fbe-key-hex <DÁN_CE0_MASTER_KEY_HEX_128_KÝ_TỰ> --cat /media/0/Download/test.txt
```

---

## Phụ lục — Các Lệnh Chuyên Biệt Khác (Android Backup `.ab`, MIUI AppLock, FDE Đời Cũ)

```powershell
# 1. Kiểm chứng mật khẩu bản sao lưu Android Backup (.ab mã hóa AES-256)
.\build\msvc-x64\qunlocking_cli.exe verify-ab backup_test.ab MyPassword123

# 2. Quét mã PIN 4 số khóa ứng dụng Xiaomi MIUI AppLock
.\build\msvc-x64\qunlocking_cli.exe verify-miui --type pin --key-hex <HEX_KEY> --salt <SALT_STR> --crack-pin 4

# 3. Giải mã phân vùng Full-Disk Encryption (FDE Android 5..8) theo sector
.\build\msvc-x64\qunlocking_cli.exe decrypt-fde --in userdata_fde.img --out userdata_plain.img --key-hex <32_HOẶC_64_HEX> --lba 0
```
