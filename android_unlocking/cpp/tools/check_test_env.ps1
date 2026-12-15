#Requires -Version 5.1
param(
    [string]$WorkspaceRoot = (Split-Path -Parent $PSScriptRoot),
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
Write-Host "  QUNLOCKING PRE-FLIGHT ENVIRONMENT CHECK (Windows x64 / Redmi Note 9)  " -ForegroundColor Cyan
Write-Host "========================================================================" -ForegroundColor Cyan
Write-Host "Workspace : $WorkspaceRoot"
Write-Host "Timestamp : $(Get-Date -Format 'yyyy-MM-dd HH:mm:ss')"
Write-Host ""

# ------------------------------------------------------------------------------
# 1. Binary & Plugin DLLs Check
# ------------------------------------------------------------------------------
Write-Host "--- [1/6] Compiled Binaries & SoC Plugin DLLs ---" -ForegroundColor White
$buildDir   = Join-Path $WorkspaceRoot "build\msvc-x64"
$cliExe     = Join-Path $buildDir "qunlocking_cli.exe"
$pluginDir  = Join-Path $buildDir "plugins"
$pluginDlls = @("qunlocking_mtk.dll", "qunlocking_spd.dll", "qunlocking_exn.dll")

if (Test-Path $cliExe) {
    $sz = [math]::Round((Get-Item $cliExe).Length / 1MB, 2)
    Write-CheckResult -Status "PASS" -Title "CLI Executable found" -Detail "$cliExe ($sz MB)"
} else {
    Write-CheckResult -Status "FAIL" -Title "CLI Executable missing" -Detail "Expected: $cliExe (run cmake --build --preset windows-msvc-x64)"
}

foreach ($dll in $pluginDlls) {
    $dllPath = Join-Path $pluginDir $dll
    if (Test-Path $dllPath) {
        $szKb = [math]::Round((Get-Item $dllPath).Length / 1KB, 1)
        Write-CheckResult -Status "PASS" -Title "SoC Plugin DLL: $dll" -Detail "$dllPath ($szKb KB)"
    } else {
        Write-CheckResult -Status "FAIL" -Title "SoC Plugin DLL missing: $dll" -Detail "Expected: $dllPath"
    }
}

# ------------------------------------------------------------------------------
# 2. Package Repository (UNL/unlocking.db)
# ------------------------------------------------------------------------------
Write-Host "`n--- [2/6] Hardware Package Repository (UNL/unlocking.db) ---" -ForegroundColor White
$repoDir = Join-Path $WorkspaceRoot "packages"
$unlDb   = Join-Path $repoDir "UNL\unlocking.db"

if ((-not (Test-Path $unlDb)) -and $InitRepoIfMissing -and (Test-Path $cliExe)) {
    & $cliExe pack-repo --repo $repoDir --init --seed-redmi-note9 | Out-Null
}

if (Test-Path $unlDb) {
    $dbKb = [math]::Round((Get-Item $unlDb).Length / 1KB, 1)
    Write-CheckResult -Status "PASS" -Title "Package DB ready" -Detail "$unlDb ($dbKb KB)"
} else {
    Write-CheckResult -Status "WARN" -Title "Package DB not initialized yet" `
        -Detail "Run: `"$cliExe`" pack-repo --repo `"$repoDir`" --init --seed-redmi-note9 (or pass -InitRepoIfMissing)"
}

# ------------------------------------------------------------------------------
# 3. Python & mtkclient Acquisition Bridge (for MediaTek MT6769Z BROM)
# ------------------------------------------------------------------------------
Write-Host "`n--- [3/6] Python & mtkclient Bridge (MediaTek BROM Transport) ---" -ForegroundColor White
$pyCmd = Get-Command python -ErrorAction SilentlyContinue
if (-not $pyCmd) { $pyCmd = Get-Command py -ErrorAction SilentlyContinue }

if ($pyCmd) {
    $pyVer = (& $pyCmd.Source --version 2>&1) -join " "
    Write-CheckResult -Status "PASS" -Title "Python runtime detected" -Detail "$($pyCmd.Source) ($pyVer)"

    # Check key Python modules used by mtkclient (pyusb, pyserial, pycryptodome)
    $pyMods = & $pyCmd.Source -c "import importlib.util; mods=['usb','serial','Crypto']; print(','.join([m+':'+('OK' if importlib.util.find_spec(m) else 'MISSING') for m in mods]))" 2>$null
    if ($pyMods) {
        if ($pyMods -match "MISSING") {
            Write-CheckResult -Status "WARN" -Title "Python USB/Crypto dependencies" -Detail "$pyMods (needed if running mtkclient from source)"
        } else {
            Write-CheckResult -Status "PASS" -Title "Python USB/Crypto dependencies" -Detail "$pyMods"
        }
    }
} else {
    Write-CheckResult -Status "WARN" -Title "Python not found in PATH" -Detail "Install Python 3.9+ if using mtkclient for MTK BROM acquisition"
}

$mtkEnv = $env:QUNLOCKING_MTKCLIENT_CMD
if (-not $mtkEnv) { $mtkEnv = [Environment]::GetEnvironmentVariable("QUNLOCKING_MTKCLIENT_CMD", "User") }
$mtkCmd = Get-Command mtk -ErrorAction SilentlyContinue
if (-not $mtkCmd) { $mtkCmd = Get-Command mtk.py -ErrorAction SilentlyContinue }

if ($mtkEnv) {
    Write-CheckResult -Status "PASS" -Title "QUNLOCKING_MTKCLIENT_CMD configured" -Detail $mtkEnv
} elseif ($mtkCmd) {
    Write-CheckResult -Status "PASS" -Title "mtkclient CLI found in PATH" -Detail $mtkCmd.Source
} else {
    # Probe common lab locations (also auto-probed directly by qunlocking_mtk.dll!)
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
        Write-CheckResult -Status "PASS" -Title "mtkclient auto-detected & persisted to User QUNLOCKING_MTKCLIENT_CMD" `
            -Detail $autoVal
    } else {
        Write-CheckResult -Status "WARN" -Title "mtkclient not detected" `
            -Detail "Install mtkclient and set QUNLOCKING_MTKCLIENT_CMD, or dump partitions separately and use --device bundle:<dir>"
    }
}

# ------------------------------------------------------------------------------
# 4. Windows USB Drivers (MediaTek VCOM / UsbDk / libusb / ADB)
# ------------------------------------------------------------------------------
Write-Host "`n--- [4/6] Windows USB Drivers (UsbDk / MediaTek VCOM / ADB) ---" -ForegroundColor White

$usbDkSvc = Get-Service -Name "UsbDk" -ErrorAction SilentlyContinue
$usbDkDir = "C:\Program Files\UsbDk Runtime Library"
if ($usbDkSvc -or (Test-Path $usbDkDir)) {
    $svcState = if ($usbDkSvc) { $usbDkSvc.Status } else { "Installed" }
    Write-CheckResult -Status "PASS" -Title "UsbDk Runtime Library" -Detail "Status: $svcState"
} else {
    Write-CheckResult -Status "WARN" -Title "UsbDk Runtime Library not detected" `
        -Detail "Recommended on Windows for direct MediaTek BROM USB access with mtkclient (UsbDk_1.0.22_x64.msi)"
}

# Check driver store for MediaTek VCOM / Preloader INF packages
$pnputilOut = pnputil /enum-drivers 2>$null | Out-String
if ($pnputilOut -match "(?i)mediatek|mtk|preloader|vcom|usb2ser") {
    Write-CheckResult -Status "PASS" -Title "MediaTek / USB VCOM driver package registered in Windows Driver Store"
} else {
    Write-CheckResult -Status "WARN" -Title "MediaTek USB VCOM driver not seen in pnputil store" `
        -Detail "Install MediaTek USB VCOM / Preloader driver so VID_0E8D (PID_0003 BROM / PID_2000 Preloader) binds cleanly"
}

$adbCmd = Get-Command adb -ErrorAction SilentlyContinue
if ($adbCmd) {
    $adbVer = (& $adbCmd.Source version 2>&1 | Select-Object -First 1)
    Write-CheckResult -Status "PASS" -Title "Android Platform-Tools (adb)" -Detail "$($adbCmd.Source) ($adbVer)"
} else {
    Write-CheckResult -Status "INFO" -Title "adb.exe not in PATH" -Detail "Optional (not required for offline BROM / physical dump mode)"
}

# ------------------------------------------------------------------------------
# 5. Live Connected USB / Serial Ports & GPU OpenCL Acceleration
# ------------------------------------------------------------------------------
Write-Host "`n--- [5/6] Live Connected Ports & OpenCL Acceleration ---" -ForegroundColor White

$openClDll = Join-Path $env:SystemRoot "System32\OpenCL.dll"
if (Test-Path $openClDll) {
    Write-CheckResult -Status "PASS" -Title "OpenCL.dll runtime present" -Detail "$openClDll (GPU / multi-core hardware acceleration available)"
} else {
    Write-CheckResult -Status "INFO" -Title "OpenCL.dll not present" -Detail "CPasswordScheduler will automatically use multi-threaded CPU + Windows CNG"
}

$pnpPorts = Get-CimInstance Win32_PnPEntity | Where-Object {
    $_.Name -match "\(COM\d+\)" -or $_.DeviceID -match "VID_0E8D|VID_05C6|VID_1782|VID_04E8|VID_18D1"
}
if ($pnpPorts) {
    foreach ($dev in $pnpPorts) {
        Write-CheckResult -Status "INFO" -Title "Detected Device: $($dev.Name)" -Detail "ID: $($dev.DeviceID) | Status: $($dev.Status)"
    }
} else {
    Write-CheckResult -Status "INFO" -Title "No mobile USB VCOM / BROM / EDL device plugged in right now" `
        -Detail "Note: MediaTek BROM (VID_0E8D&PID_0003) only appears when phone is powered off and connected while holding Vol+ & Vol-"
}

# ------------------------------------------------------------------------------
# 6. Disk Free Space & Privileges (64GB/128GB userdata dump check)
# ------------------------------------------------------------------------------
Write-Host "`n--- [6/6] Disk Free Space & Host Readiness ---" -ForegroundColor White

$driveRoot = [System.IO.Path]::GetPathRoot($WorkspaceRoot)
$driveInfo = Get-PSDrive -Name $driveRoot.TrimEnd(':', '\') -ErrorAction SilentlyContinue
if ($driveInfo) {
    $freeGb = [math]::Round($driveInfo.Free / 1GB, 2)
    if ($freeGb -ge $MinFreeSpaceGB) {
        Write-CheckResult -Status "PASS" -Title "Free space on drive $driveRoot" -Detail "$freeGb GB free (threshold: $MinFreeSpaceGB GB for userdata image)"
    } else {
        Write-CheckResult -Status "WARN" -Title "Low free space on drive $driveRoot" -Detail "$freeGb GB free (Redmi Note 9 userdata.img is typically 64 GB or 128 GB; consider dumping to a larger drive)"
    }
}

$isAdmin = ([Security.Principal.WindowsPrincipal][Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)
if ($isAdmin) {
    Write-CheckResult -Status "PASS" -Title "Shell privileges" -Detail "Running as Administrator"
} else {
    Write-CheckResult -Status "INFO" -Title "Shell privileges" -Detail "Standard user (run as Administrator if Windows restricts raw USB / COM access)"
}

# ------------------------------------------------------------------------------
# Summary
# ------------------------------------------------------------------------------
Write-Host "`n========================================================================" -ForegroundColor Cyan
Write-Host ("  SUMMARY: {0} PASS  |  {1} WARN  |  {2} FAIL" -f $passCount, $warnCount, $failCount) -ForegroundColor Cyan
Write-Host "========================================================================" -ForegroundColor Cyan

if ($failCount -gt 0) {
    Write-Host "Action required: Fix [FAIL] items above before testing on device." -ForegroundColor Red
    exit 1
} elseif ($warnCount -gt 0) {
    Write-Host "Core C++ engine & plugins are 100% READY. Review [WARN] items for live BROM USB capture." -ForegroundColor Yellow
    exit 0
} else {
    Write-Host "Environment is 100% READY for direct Redmi Note 9 (MT6769Z) testing!" -ForegroundColor Green
    exit 0
}
