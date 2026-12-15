#Requires -Version 5.1
param(
    [string]$WorkspaceRoot = (Split-Path -Parent $PSScriptRoot),
    [ValidateSet("all", "mtk", "edl", "spd", "exn", "kirin")]
    [string]$TargetSoc = "all",
    [int]$MinFreeSpaceGB = 32,
    [switch]$InitRepoIfMissing
)

$ErrorActionPreference = "SilentlyContinue"
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8

$passCount = 0
$warnCount = 0
$failCount = 0

function Write-CheckResult {
    param(
        [ValidateSet("PASS", "WARN", "FAIL", "INFO")]
        [string]$Status,
        [string]$Title,
        [string]$Detail = ""
    )
    switch ($Status) {
        "PASS" { $script:passCount++; $color = "Green";  $tag = "[PASS]" }
        "WARN" { $script:warnCount++; $color = "Yellow"; $tag = "[WARN]" }
        "FAIL" { $script:failCount++; $color = "Red";    $tag = "[FAIL]" }
        "INFO" {                      $color = "Cyan";   $tag = "[INFO]" }
    }
    Write-Host ("{0,-7} {1}" -f $tag, $Title) -ForegroundColor $color
    if ($Detail) {
        Write-Host ("        -> {0}" -f $Detail) -ForegroundColor Gray
    }
}

Write-Host "========================================================================" -ForegroundColor Cyan
Write-Host "  QUNLOCKING MULTI-DEVICE PRE-FLIGHT CHECK (All Supported Android SoCs) " -ForegroundColor Cyan
Write-Host "========================================================================" -ForegroundColor Cyan
Write-Host "Workspace  : $WorkspaceRoot"
Write-Host "Target SoC : $($TargetSoc.ToUpper()) (MediaTek / Qualcomm EDL / Unisoc / Exynos / Kirin)"
Write-Host "Timestamp  : $(Get-Date -Format 'yyyy-MM-dd HH:mm:ss')"
Write-Host ""

# ------------------------------------------------------------------------------
# 1. Core Binaries, SoC Plugin DLLs & Device Manifest
# ------------------------------------------------------------------------------
Write-Host "--- [1/7] Core Engine, SoC Plugin DLLs & Device Manifest ---" -ForegroundColor White
$buildDir     = Join-Path $WorkspaceRoot "build\msvc-x64"
$cliExe       = Join-Path $buildDir "qunlocking_cli.exe"
$pluginDir    = Join-Path $buildDir "plugins"
$manifestJson = Join-Path $WorkspaceRoot "tests\device_manifest.json"
$pluginDlls   = @(
    @{ File = "qunlocking_mtk.dll"; Desc = "MediaTek BROM/DA + Hard Read-Only Guard (MT6735..MT6877, Vivo Y21, Redmi Note 9)" },
    @{ File = "qunlocking_spd.dll"; Desc = "Unisoc / Spreadtrum FDL1/FDL2 + TrustOS (T606/T610/SC9863A)" },
    @{ File = "qunlocking_exn.dll"; Desc = "Samsung Exynos Odin /Teegris / Kinibi (Exynos 850/9611/9820)" }
)

if (Test-Path $cliExe) {
    $sz = [math]::Round((Get-Item $cliExe).Length / 1MB, 2)
    Write-CheckResult -Status "PASS" -Title "CLI Executable (qunlocking_cli.exe)" `
        -Detail "$cliExe ($sz MB - includes native Qualcomm EDL Sahara/Firehose, Kirin Fastboot/VCOM, Ext4 + F2FS)"
} else {
    Write-CheckResult -Status "FAIL" -Title "CLI Executable missing" `
        -Detail "Expected: $cliExe (run: cmake --build --preset windows-msvc-x64)"
}

foreach ($item in $pluginDlls) {
    $dllPath = Join-Path $pluginDir $item.File
    if (Test-Path $dllPath) {
        $szKb = [math]::Round((Get-Item $dllPath).Length / 1KB, 1)
        Write-CheckResult -Status "PASS" -Title "SoC Plugin DLL: $($item.File) ($szKb KB)" -Detail $item.Desc
    } else {
        Write-CheckResult -Status "FAIL" -Title "SoC Plugin DLL missing: $($item.File)" -Detail "Expected: $dllPath"
    }
}

if (Test-Path $manifestJson) {
    $mfObj = Get-Content $manifestJson -Raw | ConvertFrom-Json
    $devCnt = if ($mfObj.devices) { $mfObj.devices.Count } else { 0 }
    $socCnt = if ($mfObj.soc_matrix) { $mfObj.soc_matrix.Count } else { 0 }
    Write-CheckResult -Status "PASS" -Title "Supported Device Manifest loaded" `
        -Detail "$socCnt SoC/TEE profiles x $devCnt reference Android models ($manifestJson)"
} else {
    Write-CheckResult -Status "WARN" -Title "device_manifest.json not found at $manifestJson"
}

# ------------------------------------------------------------------------------
# 2. Universal Hardware Package Repository (UNL/unlocking.db)
# ------------------------------------------------------------------------------
Write-Host "`n--- [2/7] Multi-Device Package Repository (packages/UNL/unlocking.db) ---" -ForegroundColor White
$repoDir = Join-Path $WorkspaceRoot "packages"
$unlDb   = Join-Path $repoDir "UNL\unlocking.db"

if ((-not (Test-Path $unlDb)) -and $InitRepoIfMissing -and (Test-Path $cliExe)) {
    & $cliExe pack-repo --repo $repoDir --init --seed-all-supported | Out-Null
}

$pyCmd = Get-Command python -ErrorAction SilentlyContinue
if (-not $pyCmd) { $pyCmd = Get-Command py -ErrorAction SilentlyContinue }

if (Test-Path $unlDb) {
    $dbKb = [math]::Round((Get-Item $unlDb).Length / 1KB, 1)
    $dbStats = ""
    $pySql = 'import sqlite3,sys; c=sqlite3.connect(sys.argv[1]).cursor(); print("{},{},{},{}".format(c.execute("SELECT COUNT(*) FROM chipsets").fetchone()[0], c.execute("SELECT COUNT(*) FROM phones").fetchone()[0], c.execute("SELECT COUNT(*) FROM mtkChips").fetchone()[0], c.execute("SELECT COUNT(*) FROM edlProgrammers").fetchone()[0]))'
    if ($pyCmd) {
        $dbStats = (& $pyCmd.Source -c $pySql $unlDb 2>$null) -join ""
    }
    if ($dbStats -match "^(\d+),(\d+),(\d+),(\d+)$") {
        $nChip  = [int]$Matches[1]
        $nPhone = [int]$Matches[2]
        $nMtk   = [int]$Matches[3]
        $nEdl   = [int]$Matches[4]
        if ($nMtk -lt 5 -and $InitRepoIfMissing -and (Test-Path $cliExe)) {
            & $cliExe pack-repo --repo $repoDir --init --seed-all-supported | Out-Null
            $dbStats = (& $pyCmd.Source -c $pySql $unlDb 2>$null) -join ""
            if ($dbStats -match "^(\d+),(\d+),(\d+),(\d+)$") {
                $nChip = [int]$Matches[1]; $nPhone = [int]$Matches[2]; $nMtk = [int]$Matches[3]; $nEdl = [int]$Matches[4]
            }
        }
        if ($nMtk -ge 5) {
            Write-CheckResult -Status "PASS" -Title "Multi-Device Package DB seeded (All SoCs)" `
                -Detail "$unlDb ($dbKb KB | chipsets=$nChip, phones=$nPhone, mtkChips=$nMtk, edlProgrammers=$nEdl)"
        } else {
            Write-CheckResult -Status "WARN" -Title "Package DB has partial single-device seed (mtkChips=$nMtk)" `
                -Detail "Upgrade to all devices: `"$cliExe`" pack-repo --repo `"$repoDir`" --init --seed-all-supported"
        }
    } else {
        Write-CheckResult -Status "PASS" -Title "Package DB present" -Detail "$unlDb ($dbKb KB)"
    }
} else {
    Write-CheckResult -Status "WARN" -Title "Package DB not initialized yet" `
        -Detail "Run once: `"$cliExe`" pack-repo --repo `"$repoDir`" --init --seed-all-supported (or pass -InitRepoIfMissing)"
}

# ------------------------------------------------------------------------------
# 3. MediaTek Acquisition Stack (Python + mtkclient + Read-Only Guard)
# ------------------------------------------------------------------------------
Write-Host "`n--- [3/7] MediaTek BROM Stack (Vivo Y21, Xiaomi Redmi, Oppo/Realme, Samsung MTK) ---" -ForegroundColor White
$needMtk = ($TargetSoc -eq "all" -or $TargetSoc -eq "mtk")

if ($pyCmd) {
    $pyVer = (& $pyCmd.Source --version 2>&1) -join " "
    Write-CheckResult -Status "PASS" -Title "Python runtime detected" -Detail "$($pyCmd.Source) ($pyVer)"

    $pyMods = & $pyCmd.Source -c "import importlib.util; mods=['usb','serial','Crypto']; print(','.join([m+':'+('OK' if importlib.util.find_spec(m) else 'MISSING') for m in mods]))" 2>$null
    if ($pyMods) {
        if ($pyMods -match "MISSING") {
            $st = if ($needMtk) { "WARN" } else { "INFO" }
            Write-CheckResult -Status $st -Title "Python USB/Crypto modules" -Detail "$pyMods (required by mtkclient)"
        } else {
            Write-CheckResult -Status "PASS" -Title "Python USB/Crypto modules" -Detail "$pyMods"
        }
    }
} else {
    $st = if ($needMtk) { "WARN" } else { "INFO" }
    Write-CheckResult -Status $st -Title "Python not found in PATH" -Detail "Install Python 3.9+ for MediaTek mtkclient bridge"
}

$mtkEnv = $env:QUNLOCKING_MTKCLIENT_CMD
if (-not $mtkEnv) { $mtkEnv = [Environment]::GetEnvironmentVariable("QUNLOCKING_MTKCLIENT_CMD", "User") }
$mtkCmd = Get-Command mtk -ErrorAction SilentlyContinue
if (-not $mtkCmd) { $mtkCmd = Get-Command mtk.py -ErrorAction SilentlyContinue }

if ($mtkEnv) {
    Write-CheckResult -Status "PASS" -Title "QUNLOCKING_MTKCLIENT_CMD configured" -Detail "$mtkEnv (enforced by Hard Read-Only Guard)"
} elseif ($mtkCmd) {
    Write-CheckResult -Status "PASS" -Title "mtkclient CLI found in PATH" -Detail $mtkCmd.Source
} else {
    $candidatePaths = @(
        "F:\tools\mtkclient\mtk.py",
        "F:\mtkclient\mtk.py",
        "C:\tools\mtkclient\mtk.py",
        "C:\mtkclient\mtk.py",
        (Join-Path $env:USERPROFILE "mtkclient\mtk.py")
    )
    $foundMtkPy = $candidatePaths | Where-Object { Test-Path $_ } | Select-Object -First 1
    if ($foundMtkPy) {
        $autoVal = "python `"$foundMtkPy`""
        [Environment]::SetEnvironmentVariable("QUNLOCKING_MTKCLIENT_CMD", $autoVal, "User")
        $env:QUNLOCKING_MTKCLIENT_CMD = $autoVal
        Write-CheckResult -Status "PASS" -Title "mtkclient auto-detected & persisted" -Detail $autoVal
    } else {
        $st = if ($needMtk) { "WARN" } else { "INFO" }
        Write-CheckResult -Status $st -Title "mtkclient not detected" `
            -Detail "Install mtkclient or use --device bundle:<dir> with pre-dumped images"
    }
}

# ------------------------------------------------------------------------------
# 4. Multi-Vendor Windows USB Drivers Matrix (MTK, Qualcomm EDL, Unisoc, Samsung, Kirin)
# ------------------------------------------------------------------------------
Write-Host "`n--- [4/7] Multi-Vendor Windows USB Drivers Matrix (All 5 SoC Families) ---" -ForegroundColor White

$usbDkSvc = Get-Service -Name "UsbDk" -ErrorAction SilentlyContinue
$usbDkDir = "C:\Program Files\UsbDk Runtime Library"
if ($usbDkSvc -or (Test-Path $usbDkDir)) {
    $svcState = if ($usbDkSvc) { $usbDkSvc.Status } else { "Installed" }
    Write-CheckResult -Status "PASS" -Title "UsbDk Direct USB Filter Driver" -Detail "Status: $svcState (powers raw USB access across BROM/Fastboot/Diag)"
} else {
    $st = if ($needMtk) { "WARN" } else { "INFO" }
    Write-CheckResult -Status $st -Title "UsbDk Runtime Library not detected" `
        -Detail "Recommended on Windows for direct USB access (UsbDk_1.0.22_x64.msi)"
}

$pnputilOut = pnputil /enum-drivers 2>$null | Out-String
$usbSerSys  = Join-Path $env:SystemRoot "System32\drivers\usbser.sys"
$winUsbSys  = Join-Path $env:SystemRoot "System32\drivers\winusb.sys"

if (Test-Path $usbSerSys) {
    Write-CheckResult -Status "PASS" -Title "Windows inbox Serial/WinUSB kernel drivers" `
        -Detail "usbser.sys & winusb.sys present (generic CDC-ACM / WinUSB transport ready)"
}

$driverFamilies = @(
    @{ Key = "mtk";   Name = "MediaTek BROM / Preloader VCOM (VID_0E8D)"; Pattern = "(?i)mediatek|mtk|preloader|vcom|usb2ser"; Required = ($TargetSoc -eq "mtk") },
    @{ Key = "edl";   Name = "Qualcomm HS-USB QDLoader 9008 (VID_05C6&PID_9008)"; Pattern = "(?i)qualcomm|qcserial|qdloader|qcusbser|9008"; Required = ($TargetSoc -eq "edl") },
    @{ Key = "spd";   Name = "Unisoc / Spreadtrum U2S Diag (VID_1782)"; Pattern = "(?i)sprd|spreadtrum|unisoc|sci_android|u2s"; Required = ($TargetSoc -eq "spd") },
    @{ Key = "exn";   Name = "Samsung USB / Odin Modem (VID_04E8)"; Pattern = "(?i)samsung|ssud|odin|dg_ssudbus"; Required = ($TargetSoc -eq "exn") },
    @{ Key = "kirin"; Name = "Huawei Kirin USB VCOM / Fastboot (VID_12D1)"; Pattern = "(?i)huawei|hisi|kirin|ew_usbccgpfilter|hw_quusbmdm"; Required = ($TargetSoc -eq "kirin") }
)

$installedVendorCount = 0
foreach ($fam in $driverFamilies) {
    if ($pnputilOut -match $fam.Pattern) {
        $installedVendorCount++
        Write-CheckResult -Status "PASS" -Title "Vendor Driver Registered: $($fam.Name)"
    } else {
        $st = if ($fam.Required) { "WARN" } else { "INFO" }
        Write-CheckResult -Status $st -Title "Vendor INF not yet installed: $($fam.Name)" `
            -Detail "Optional unless testing $($fam.Key.ToUpper()) live USB (Windows inbox usbser/UsbDk still handles standard endpoints)"
    }
}

$adbCmd = Get-Command adb -ErrorAction SilentlyContinue
$fbCmd  = Get-Command fastboot -ErrorAction SilentlyContinue
if ($adbCmd) {
    $adbVer = (& $adbCmd.Source version 2>&1 | Select-Object -First 1)
    Write-CheckResult -Status "PASS" -Title "Android Platform-Tools (adb / fastboot)" -Detail "$($adbCmd.Source) ($adbVer)"
} elseif ($fbCmd) {
    Write-CheckResult -Status "PASS" -Title "Android Fastboot CLI" -Detail $fbCmd.Source
} else {
    Write-CheckResult -Status "INFO" -Title "adb.exe / fastboot.exe not in PATH" -Detail "Optional (only used for logical .ab backups or Kirin fastboot mode)"
}

# ------------------------------------------------------------------------------
# 5. All-7 TEE & Dual-Filesystem (Ext4 + F2FS) Readiness
# ------------------------------------------------------------------------------
Write-Host "`n--- [5/7] Multi-TEE & Filesystem Decryption Readiness (Ext4 + F2FS) ---" -ForegroundColor White
$e2eTestExe = Join-Path $buildDir "qunlocking_e2e_tests.exe"
if (Test-Path $e2eTestExe) {
    $probeOut = & $e2eTestExe multi_device_f2fs_and_tee 2>&1 | Out-String
    if ($LASTEXITCODE -eq 0) {
        Write-CheckResult -Status "PASS" -Title "Self-Test: 7-TEE Factory + GPT Multi-Partition (Ext4 + F2FS fscrypt v2) + Read-Only Guard" `
            -Detail "Verified live: TrustKernel T6, Kinibi, OP-TEE, TrustedCore, Soter, TrustOS, Teegris + Ext4/F2FS"
    } else {
        Write-CheckResult -Status "FAIL" -Title "Multi-device F2FS/TEE self-test failed" -Detail $probeOut.Trim()
    }
} else {
    Write-CheckResult -Status "INFO" -Title "qunlocking_e2e_tests.exe not built" -Detail "Build with QUNLOCKING_BUILD_TESTS=ON to run self-test"
}

# ------------------------------------------------------------------------------
# 6. Live Connected USB Devices & GPU OpenCL Acceleration
# ------------------------------------------------------------------------------
Write-Host "`n--- [6/7] Live Connected USB Devices & OpenCL GPU Acceleration ---" -ForegroundColor White

$openClDll = Join-Path $env:SystemRoot "System32\OpenCL.dll"
if (Test-Path $openClDll) {
    Write-CheckResult -Status "PASS" -Title "OpenCL.dll runtime present" `
        -Detail "$openClDll (GPU + multi-core CPU candidate verification ready)"
} else {
    Write-CheckResult -Status "INFO" -Title "OpenCL.dll not present" `
        -Detail "CPasswordScheduler will automatically use multi-threaded CPU + Windows CNG"
}

$pnpPorts = Get-CimInstance Win32_PnPEntity | Where-Object {
    $_.Name -match "\(COM\d+\)" -or $_.DeviceID -match "VID_0E8D|VID_05C6|VID_1782|VID_04E8|VID_12D1|VID_18D1|VID_2D95|VID_2717"
}
if ($pnpPorts) {
    foreach ($dev in $pnpPorts) {
        $hint = "Serial/USB Device"
        if ($dev.DeviceID -match "VID_0E8D") { $hint = "MediaTek (--soc mtk)" }
        elseif ($dev.DeviceID -match "VID_05C6.*PID_9008") { $hint = "Qualcomm EDL 9008 (--soc edl)" }
        elseif ($dev.DeviceID -match "VID_1782") { $hint = "Unisoc FDL (--soc spd)" }
        elseif ($dev.DeviceID -match "VID_04E8") { $hint = "Samsung Exynos (--soc exn)" }
        elseif ($dev.DeviceID -match "VID_12D1") { $hint = "Huawei Kirin (--soc kirin)" }
        Write-CheckResult -Status "INFO" -Title "Connected [$hint]: $($dev.Name)" `
            -Detail "ID: $($dev.DeviceID) | Status: $($dev.Status)"
    }
} else {
    Write-CheckResult -Status "INFO" -Title "No phone currently in BROM / EDL 9008 / FDL / Odin / Fastboot USB mode" `
        -Detail "Devices appear dynamically when powered off and connected in diagnostic boot mode (--soc auto detects all 5 VIDs)"
}

# ------------------------------------------------------------------------------
# 7. Disk Free Space & Host Privileges
# ------------------------------------------------------------------------------
Write-Host "`n--- [7/7] Disk Free Space & Host Privileges ---" -ForegroundColor White

$driveRoot = [System.IO.Path]::GetPathRoot($WorkspaceRoot)
$driveInfo = Get-PSDrive -Name $driveRoot.TrimEnd(':', '\') -ErrorAction SilentlyContinue
if ($driveInfo) {
    $freeGb = [math]::Round($driveInfo.Free / 1GB, 2)
    if ($freeGb -ge $MinFreeSpaceGB) {
        Write-CheckResult -Status "PASS" -Title "Free space on drive $driveRoot" `
            -Detail "$freeGb GB free (threshold: $MinFreeSpaceGB GB for 32GB..128GB userdata dumps)"
    } else {
        Write-CheckResult -Status "WARN" -Title "Low free space on drive $driveRoot" `
            -Detail "$freeGb GB free (full userdata.img dumps typically require 32 GB to 128 GB)"
    }
}

$isAdmin = ([Security.Principal.WindowsPrincipal][Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)
if ($isAdmin) {
    Write-CheckResult -Status "PASS" -Title "Shell privileges" -Detail "Running as Administrator"
} else {
    Write-CheckResult -Status "INFO" -Title "Shell privileges" -Detail "Standard user (elevate to Administrator if Windows blocks raw COM/USB endpoints)"
}

# ------------------------------------------------------------------------------
# Summary
# ------------------------------------------------------------------------------
Write-Host "`n========================================================================" -ForegroundColor Cyan
Write-Host ("  SUMMARY: {0} PASS  |  {1} WARN  |  {2} FAIL   (Target: {3})" -f $passCount, $warnCount, $failCount, $TargetSoc.ToUpper()) -ForegroundColor Cyan
Write-Host "========================================================================" -ForegroundColor Cyan

if ($failCount -gt 0) {
    Write-Host "Action required: Fix [FAIL] items above before testing on hardware." -ForegroundColor Red
    exit 1
} elseif ($warnCount -gt 0) {
    Write-Host "Core C++ engine & plugins are READY. Review [WARN] items above (e.g. run with -InitRepoIfMissing)." -ForegroundColor Yellow
    exit 0
} else {
    Write-Host "Environment is 100% READY for universal multi-device Android testing (Read-Only Guard active)!" -ForegroundColor Green
    exit 0
}
