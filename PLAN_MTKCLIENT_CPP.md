# PLAN —Port mtkclient (Python) → C++17 trong `qunlocking`

> Mục tiêu: thay thế `/usr/bin/python3 -m mtkclient` bằng bản địa hoá C++17 trong
> `android_unlocking/cpp/` (namespace `qunlocking::mtk`), giữ nguyên **hành vi luồng
> BROM → Preloader → Auth → DA → đọc/ghi flash → exploit bypass** của mtkclient,
> theo `STYLE_GUIDE.md` + convention sẵn có của các file `mtk/` hiện tại
> (`S*` struct, `C*` class, `m_` member, header comment ánh xạ Python → C++).

---

## 1. Hiện trạng & bảng ánh xạ Python → C++

Nguồn Python: `F:\tools\mtkclient\mtkclient\` (Library/, config/, payloads/).
Đích C++: `android_unlocking/cpp/{include/qunlocking/mtk, mtk, tools, tests, loaders}`.

| Python | C++ (đích) | Trạng thái |
| :-- | :-- | :-- |
| `Library/Port.py` | `mtk/mtk_transport.h` + `MtkTransport.cpp` | ✅ đã có |
| `Library/mtk_preloader.py` (phần lệnh BROM: echo/handshake, get_hw_sw_ver, target_config, meid/socid, send_da/jump_da, AUTH/CERT/SLA 0xE2/0xE0/0xE3) | `mtk/mtk_xflash.h` (`CMtkBromSession`, `CMtkDaContainer`, SLA signers) | ✅ đã có |
| `Library/DA/xflash/xflash_lib.py` + `xflash_param.py` | `MtkXflashProtocol.cpp` (`CMtkXflashSession`) | ✅ đã có |
| `Library/DA/xmlflash/xml_lib.py` + `xml_cmd.py` | `mtk_xmlflash.h` + `MtkXmlFlashProtocol.cpp` | ✅ đã có |
| `Library/DA/legacy/dalegacy_lib.py` + `dalegacy_param.py` | `mtk_legacy_da.h` + `MtkLegacyDaProtocol.cpp` | ✅ đã có |
| `Library/Auth/sla.py` + `sla_keys.py` | signer CNG trong `MtkXflashProtocol.cpp` + `loaders/auth/{brom,da}/*.pem` | ✅ đã có |
| `config/brom_config.py` (~10k dòng: `DAmodes`, `Efuse`, `Chipconfig`, `hwconfig`) | **P1**: `mtk_brom_config.h` + `MtkBromConfig.cpp` + data sinh tự động `tools/gen_mtk_brom_config.py` | 🔨 P1 |
| `config/mtk_config.py` (`MtkConfig`) + `usb_ids.py` + `payloads.py` (PathConfig) | **P1**: `mtk_config.h` + `MtkConfig.cpp` | 🔨 P1 |
| `Library/DA/daconfig.py` (`EntryRegion`, `DA`, `DAconfig`, EMI) + `Library/DA/storage.py` | **P2**: `mtk_daconfig.h` + `MtkDaConfig.cpp` + `mtk_storage.h/.cpp` | ✅ P2 |
| `Library/DA/mtk_daloader.py` (`DAloader`: set_da/upload/boot_to/peek/poke/read_rpmb/nvitem/seccfg/shutdown…) | **P2**: `mtk_daloader.h` + `MtkDaLoader.cpp` | 🔨 P2 |
| `Library/mtk_preloader.py` (phần còn lại: `init`/stage2, `reset_to_brom`, `brom_register_access`, `run_ext_cmd`, `jump_bl`, `jump_to_partition`, `uart1_log`, `get_plcap`, `dump_brom/preloader`, `brom_log`, `upload_data`, `send_env_prepare`) | **P2**: `mtk_preloader.h` + `MtkPreloader.cpp` (compose `CMtkBromSession`) | 🔨 P2 |
| `Library/mtk_class.py` (`Mtk`: setup, crasher, bypass_security, patch_preloader_security_da1/da2, parse_preloader) | **P3**: `mtk_client.h` + `MtkClient.cpp` | 🔨 P3 |
| `Library/pltools.py` (`PLTools`: runpayload, runbrute, crash, crasher, run_dump_brom/preloader, run_crypto) | **P3**: `mtk_pltools.h` + `MtkPlTools.cpp` | 🔨 P3 |
| `Library/mtk_main.py` (`ArgHandler`, `Main.run` dispatcher, cmd_stage/peek/log/payload) + `Library/DA/mtk_da_handler.py` (handle_da_cmds: info/readflash/writeflash/erase/gpt/reset…) | **P5**: nhóm lệnh `qunlocking_cli mtk …` + `mtk_da_handler.h/.cpp` | 🔨 P5 |
| `Library/exploit_handler.py` (`Exploitation` base: fix_payload, da_payload, runpayload, crash) | **P4**: `mtk_exploit_handler.h` + `MtkExploitHandler.cpp` | 🔨 P4 |
| `Library/Exploit/exptools/{arch,arm_tools,aarch_tools}.py` | **P4**: `mtk_exptools.h` + `MtkExpTools.cpp` (decode bitmask thuần, không cần Capstone) | 🔨 P4 |
| `Library/Exploit/{amonet,carbonara,hashimoto,heapbait,kamakiri,kamakiri2,kamakiripl}.py` | **P4**: `mtk_exploits.h` + `MtkExploits.cpp` (hoặc tách file) | 🔨 P4 |
| `Library/Hardware/hwcrypto.py` + engines (`hwcrypto_gcpu/cqdma/sej/ssr/dxcc`, `seccfg.py`) | **P4**: `mtk_hwcrypto.h` + `MtkHwCrypto.cpp` — port đủ cho exploit path (`init/acquire`, `disable_range_blacklist`, `aes_read_cbc/ecb`, `mem_read`) + key-extraction engines theo mức cần | 🔨 P4 |
| `payloads/*.bin` (heapbait_arm/arm64, generic_*_payload, pl.bin, stage2.bin, mt*_payload…) | `loaders/Payloads/` (copy) + resolve qua `SMtkPathConfig` | 🔨 P4 |
| `Library/meta.py` (META modes), `ebr.py`, `realtime.py`, `cryptutils.py`, `mtk_crypto.py`, `partition.py`, `error.py`, `utils.py` | port khi module chủ chạm tới (P2–P5), theo nhu cầu | 🔨 P2–P5 |

> Ghi chú quirk Python cần trung thực hoá: `Chipconfig.__init__` bọc tuple
> `self.send_ptr = send_ptr,` (tuple 1 phần tử) → consumer dùng `send_ptr[0][1]`;
> tương tự `brom_register_access[0][1]`, `ctrl_buffer[0]`. Bản C++ giữ semantic
> (`pair.first/.second`, scalar) và ghi chú quirk trong header.

---

## 2. Quy ước kiến trúc

- **Namespace**: `qunlocking::mtk` (như các file mtk hiện có).
- **Naming**: struct `SMtk*`, class `CMtk*`, enum `EMtk*`, hằng `k*`, member `m_`,
  method `camelCase`. Header có block comment ánh xạ file Python gốc.
- **Optional semantics**: field `None` trong Python → `std::optional<T>` trong C++
  (đúng các chỗ code phân nhánh `is not None`: var1, watchdog, uart,
  brom/da/pl_payload_addr, cqdma/sej/dxcc/ssr/gcpu_base, meid_addr, socid_addr,
  prov_addr, misc_lock, efuse_addr, damode…).
- **Dữ liệu lớn** (`hwconfig` ~700 chip,Efuse layout): sinh bằng script Python
  (`tools/gen_mtk_brom_config.py` đọc trực tiếp `F:\tools\mtkclient`) → `.inc`
  generated, không hand-edit; tái sinh khi brom_config.py upstream đổi.
- **Payload/loader files**: copy sang `loaders/Payloads/`; `SMtkPathConfig`
  (port `PathConfig`) resolve `loaders/`, `loaders/Payloads/`, `loaders/auth/`
  tương đối exe hoặc theo cấu hình (override bằng CLI).
- **Build**: thêm source vào `QUNLOCKING_SOURCES` trong `mtk/`; test mới vào
  `qunlocking_e2e_tests` (suite mới `mtk_<phase>_*`) hoặc suite riêng nếu cần
  transport loopback. Preset: `windows-msvc-x64` (Ninja + MSVC v143).
- **Crypto**: dùng Windows CNG (bcrypt.lib) như runtime sẵn có — AES/SHA/RSA đã
  có signer; không thêm OpenSSL trừ khi cần.
- **Không cần Keystone/Capstone/Unicorn**: `exptools` chỉ decode bitmask;
  heapbait dùng payload blob dựng sẵn (`heapbait_arm*.bin`) + vá placeholder.

---

## 3. Các giai đoạn

### P1 — Config layer (nền tảng cho mọi thứ) ✅
- [x] `tools/gen_mtk_brom_config.py` → sinh `mtk/mtk_brom_config_data.inc`
      (bảng `hwconfig` 89 entry, `EfuseRows()` 37 layout, `DAmodes`).
- [x] `include/qunlocking/mtk/mtk_brom_config.h` + `mtk/MtkBromConfig.cpp`:
      `EMtkDaMode`, `SMtkChipConfig`, `findChipConfig(hwcode)`,
      `defaultChipConfig()`, `buildEfuseLayout(base, hwcode)`.
- [x] `include/qunlocking/mtk/mtk_config.h` + `mtk/MtkConfig.cpp`:
      `SMtkClientConfig` (port `MtkConfig`), `initHwcode()`, `getWatchdogAddr()`,
      `applyBmtSettings()`, `getOtp()`, `defaultUsbIdEntries()` (= `usb_ids.py`),
      `SMtkPathConfig` (= `PathConfig`), `SMtkGptSettings` (= `GptSettings`).
- [x] CMake: thêm 2 source; CTest suite `mtk_config` (11 nhóm assertion:
      bảng 89 entry, lookup MT6580/MT6765/MT6739/MT6886, default_values,
      watchdog table, bmtsettings + quirk, efuse 37 layout, getOtp/hwparam,
      peek fallbacks, usb_ids 23 entry, PathConfig).
- **Acceptance**: build xanh + ctest 19/19 xanh; `findChipConfig(0x6580)` trả
  "MT6580", `findChipConfig(0x0766)` = MT6765 (hwcode thật của MT6765).

### P2 — DA layer (nạp DA + preloader đầy đủ)
- [x] `mtk_daconfig.h/.cpp`: `CDaConfig` compose `CMtkDaContainer` (quét thư mục
      loader `MTK_AllInOne_DA*`/`MTK_DA*` + `sorted()[::-1]`, filter 0x65xx
      (chỉ giữ 0x6580/mt6590), dedup (hw_version, sw_version, hw_sub_code),
      `extract_emi` GFH `MMM\x01\x38` + `MTK_BLOADER_INFO_v`/`MTK_BIN` với
      `wholeBufferWhenTagAtStart` theo damode, `setup()` chọn DA theo
      dacode/hwver/swver, v6→damode=XML, exempt 0x6261). CTest `mtk_daconfig`:
      87 keys/102 entries khớp Python, thứ tự scan, filter, setup 0x6765/0x907,
      EMI 1616/1504 bytes.
- [x] `mtk_storage.h/.cpp`: `CStorage`/`CLegacyStorage` (port `DA/storage.py`:
     flashtype/flashsize, partitionTypeAndSize emmc/ufs/nand/nor + XML parttype
      string, quirk UFS-LUA2/boot2→lu0, rpmb-không-clamp legacy, `return []`
      invalid) + 7 parser `dalegacy_flash_param.py` big-endian zero-fill.
      CTest `mtk_storage` (14 nhóm assertion).
- [x] `mtk_preloader.h/.cpp`: `CMtkPreloader` (compose `CMtkBromSession`):
      `init()`全流程 (hwcode→chipconfig→watchdog→auth/cert/sla→stage2),
      `reset_to_brom`, `brom_register_access`, `run_ext_cmd`, `jump_bl`,
      `jump_to_partition`, `send_partition_data`, `uart1_log_enable/set_baud`,
      `get_plcap`, `get_brom_log(_new)`, `dump_brom/dump_preloader`,
      `upload_data`, `send_env_prepare`, `read/write/writemem`, `read_a2`.
- [x] `mtk_daloader.h/.cpp`: `CDaLoader` (port `DAloader`: `set_da`,
      `compute_hash_pos/find_da_hash_v5/v6/calc_da_hash/fix_hash`, `patch_da2`,
      `upload`, `boot_to`, `writeflash/readflash/formatflash`, `peek/peek_reg/poke`,
      `detect_partition/get_partition_data/get_gpt`, `read/write/erase_rpmb`,
      `nvitem`, `seccfg`, `keys/keyserver`, `dump_brom`, `setmetamode`, state
      persistence).
- [x] CTest `mtk_preloader_loopback` (loopback transport).

### P3 — Client orchestration
- [x] `mtk_client.h/.cpp`: `CMtkClient` (port `Mtk`): `setup()` (port + preloader
      + daloader), `crasher()`, `bypass_security()`,
      `patch_preloader_security_da1/da2` (bảng patch hex), `parse_preloader`
      (magic `MMM\x01\x4D`, jump_offset→daaddr/dadata).
- [x] `mtk_pltools.h/.cpp`: `CMtkPlTools` (port `PLTools`): `runpayload`
      (ack 0xA1A2A3A4 / 0xC1C2C3C4 dump), `runbrute`, `crash`, `crasher`,
      `run_dump_brom/run_dump_preloader`, `run_crypto`.
- [x] `mtk_da_handler.h/.cpp`: `CDaHandler` (port `mtk_da_handler.py` subset):
      `connect()` (BROM→preloader→DA auto), `configure_da()`, `handle_da_cmds()`
      cho các lệnh chính: `info`, `readflash`, `writeflash`, `erase`, `gpt`,
      `reset`, `meta`, `payload`, `peek/poke`, `dumpbrom/dumppreloader`,
      `sla`, `nvitem`, `keys`, `rpmb`… (ưu tiên theo nhu cầu dùng).
- [x] CTest `mtk_client` (patch table, parse_preloader trên preloader mẫu trong
      `loaders/Preloader/`).

### P4 — Exploit branch
- [x] `mtk_exptools.h/.cpp`: `CArchTools`/`CArmTools`/`CAarch64Tools`
      (port `exptools/arch.py`, `arm_tools.py`, `aarch_tools.py`:
      decode BL/MOVW/MOVT/ADD/SUB/LDR-pc/ADRP, force_return, find_string(_xref),
      resolve_register_value(_back), find_function_*…).
- [x] `mtk_exploit_handler.h/.cpp`: `CExploitation` base (port
      `exploit_handler.py`: `fix_payload`, `da_payload`, `payload`, `runpayload`,
      `crash`, `da_read/da_write`).
- [x] `mtk_hwcrypto.h/.cpp` (+ engines): `SCryptoSetup`, `CHwCrypto`
      (`aes_hwcrypt`, `disable_range_blacklist`, `orval/andval`,
      `disable_hypervisor`, `mtee`), engines `CGcpu/CCqdma/CSej/CSsr/CDxcc`
      (mức port: `init/acquire/disable_range_blacklist/aes_read_cbc/ecb/mem_read`
      + `generate_rpmb` key-extraction nếu cần cho `keys/nvitem`).
- [ ] `mtk_exploits.h/.cpp`: `CKamakiri`, `CKamakiri2`, `CKamakiriPl`,
      `CAmonet`, `CCarbonara`, `CHashimoto`, `CHeapbait`
      (heapbait: `parse_heap_init`, `find_dpc_address`, `extract_heap_params`,
      `find_uart_base`, `find_free_func`, … `extract_haku_params`,
      `extract_patch_params`, `find_heap_struct`, `is_vulnerable`, `patch_da`,
      `build_shellcode_payload` (vá placeholder 0x11..0x88 + NOP sled),
      `run_exploit` 3 stage, `self_test` với 2 bộ giá trị expectations ARM32/ARM64
      trong `self_test()` làm test vector).
- [x] Copy `payloads/*.bin` → `loaders/Payloads/` (heapbait_arm/arm64,
      generic_dump/sram/preloader_dump/patcher/reboot/stage1/uart_dump, pl.bin,
      stage2.bin, da_x/da_xml/da_xml_64, mt*_payload).
- [ ] CTest `mtk_exptools` (decode vectors) + `mtk_heapbait_selftest`
      (dùng test data MT6886/DA_BR trong `Exploit/test/` nếu chạy offline được).

### P5 — CLI & wiring cuối
- [x] `mtk_main` equivalence: thêm nhóm lệnh `qunlocking_cli mtk <cmd>`
      (port `Main.run` + `ArgHandler`): `devices`, `stage`, `peek`, `log`,
      `payload`, `dumpbrom`, `dumppreloader`, `dumpsram`, `brute`, `crash`,
      `plstage`, `readflash`, `writeflash`, `erase`, `info`, `gpt`, `reset`,
      `meta`, `sla`, `keys`, `nvitem`, `rpmb`… + script/multi mode.
- [x] README_MODULES.md / ledger cập nhật mục MTK-client port; `_inc` generated
      documented trong `tools/`.
- [x] Chạy toàn bộ `ctest` xanh (27/27); smoke test với thiết bị thật
      (`--soc mtk` acquire-device không regression) khi gắn thiết bị vật lý.

---

## 4. Lệnh build/test (Windows x64)

```bat
cd android_unlocking\cpp
cmake --preset windows-msvc-x64
cmake --build --preset windows-msvc-x64
ctest --preset windows-msvc-x64 --output-on-failure
```

Sinh lại data brom_config khi `F:\tools\mtkclient` cập nhật:

```powershell
python android_unlocking\cpp\tools\gen_mtk_brom_config.py --mtk-root F:\tools\mtkclient
```
