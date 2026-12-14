<#
.SYNOPSIS
    gen_device_manifest.ps1 - Build `device_manifest.json` from
    Danh_Sach_Thiet_Bi_Va_Chip_Mo_Khoa.xlsx (3 sheets) for the Phase 1 harness.

.DESCRIPTION
    Reads the two data sheets:
      1_Ma_Tran_Chip_SoC_TEE  -> soc_matrix[]  (31 SoC/TEE families -> EAndroidTeeType -> engine -> mechanisms)
      2_Danh_Sach_Thiet_Bi    -> devices[]      (54 devices -> brand/name/model/SoC/TEE/status)
    Derives (best-effort) per row:
      tee_type_codes[]  (int EAndroidTeeType 0..9; empty for weaver/SEP/N/A)
      engine            (MOBILedit source class, e.g. CMtkCryptoEngine)
      mechanisms[]      (FDE / FBE / FBE2 / FSCRYPT / BACKUP / SCRYPT / LIVE_ADB / NONE)
      status            (applies / applies_plugin / limited / none / unknown)
    Writes UTF-8 (no BOM) so the runtime QJsonDocument can parse it.

.NOTES
    Self-contained: copies + Expand-Archive the .xlsx into temp. ASCII-only source
    (diacritics normalized at match time) so it parses under PS 5.1 regardless of codepage.
    Usage:  powershell -File gen_device_manifest.ps1 [-Xlsx <path>] [-OutPath <path>]
#>
[CmdletBinding()]
param(
    [string]$Xlsx    = '',
    [string]$OutPath = '',
    [string]$TmpDir  = ''
)

$ErrorActionPreference = 'Stop'

if (-not $Xlsx) {
    $Xlsx = Join-Path (Resolve-Path (Join-Path $PSScriptRoot '..\..\..')).Path 'Danh_Sach_Thiet_Bi_Va_Chip_Mo_Khoa.xlsx'
}
if (-not $OutPath) {
    $OutPath = Join-Path (Resolve-Path (Join-Path $PSScriptRoot '..')).Path 'tests\device_manifest.json'
}
if (-not $TmpDir) {
    $TmpDir = Join-Path ([System.IO.Path]::GetTempPath()) 'qunlocking_gen_manifest'
}

# ---------------------------------------------------------------------------
# 0. Unzip .xlsx into temp
# ---------------------------------------------------------------------------
if (Test-Path $TmpDir) { Remove-Item $TmpDir -Recurse -Force }
New-Item -ItemType Directory -Path $TmpDir -Force | Out-Null
$zip = Join-Path $TmpDir 'wb.zip'
Copy-Item $Xlsx $zip -Force
Expand-Archive $zip -DestinationPath $TmpDir -Force
$xl = Join-Path $TmpDir 'xl'

# ---------------------------------------------------------------------------
# 1. Shared strings (index -> text)
# ---------------------------------------------------------------------------
$ssRaw = Get-Content (Join-Path $xl 'sharedStrings.xml') -Raw -Encoding UTF8
$strings = New-Object System.Collections.ArrayList
foreach ($m in [regex]::Matches($ssRaw, '<si>(.*?)</si>', 'Singleline')) {
    $txt = ''
    foreach ($t in [regex]::Matches($m.Groups[1].Value, '<t[^>]*>(.*?)</t>', 'Singleline')) {
        $txt += $t.Groups[1].Value
    }
    $txt = $txt -replace '&lt;','<' -replace '&gt;','>' -replace '&quot;','"' -replace '&apos;',"'" -replace '&amp;','&'
    [void]$strings.Add($txt)
}

function ColIndex([string]$ref) {
    $letters = ($ref -replace '\d','')
    $idx = 0
    foreach ($ch in $letters.ToCharArray()) { $idx = $idx * 26 + ([int][char]$ch - 64) }
    return $idx - 1
}

# Normalize Vietnamese -> ASCII lowercase (strip diacritics) for matching.
function Norm([string]$s) {
    if ([string]::IsNullOrEmpty($s)) { return '' }
    $n = $s.Normalize([System.Text.NormalizationForm]::FormD)
    $sb = New-Object System.Text.StringBuilder
    foreach ($ch in $n.ToCharArray()) {
        $code = [int][char]$ch
        if ($code -ge 0x0300 -and $code -le 0x036F) { continue }   # combining marks
        if ($ch -eq ([char]0x0111)) { [void]$sb.Append('d'); continue }  # d stroke
        if ($ch -eq ([char]0x0110)) { [void]$sb.Append('D'); continue }  # D stroke
        [void]$sb.Append($ch)
    }
    return $sb.ToString().ToLowerInvariant()
}

# Parse 1 worksheet -> hashtable[rowNum][colIndex] = text (original Unicode preserved)
function Parse-Sheet([string]$path) {
    $raw = Get-Content $path -Raw -Encoding UTF8
    $rows = @{}
    foreach ($rm in [regex]::Matches($raw, '<row[^>]*r="(\d+)"[^>]*>(.*?)</row>', 'Singleline')) {
        $rowNum = [int]$rm.Groups[1].Value
        $cells = $rm.Groups[2].Value
        $rowObj = @{}
        foreach ($cm in [regex]::Matches($cells, '<c[^>]*r="([A-Z]+\d+)"([^>]*)>(.*?)</c>', 'Singleline')) {
            $ci = ColIndex $cm.Groups[1].Value
            $attrs = $cm.Groups[2].Value
            $body  = $cm.Groups[3].Value
            $isStr = $attrs -match 't="s"'
            $isInl = $attrs -match 't="inlineStr"'
            $val = ''
            if ($isInl) {
                $tm = [regex]::Match($body, '<t[^>]*>(.*?)</t>', 'Singleline'); if ($tm.Success) { $val = $tm.Groups[1].Value }
            } else {
                $vm = [regex]::Match($body, '<v>(.*?)</v>', 'Singleline')
                if ($vm.Success) {
                    $val = $vm.Groups[1].Value
                    if ($isStr) { $si = [int]$val; if ($si -lt $strings.Count) { $val = $strings[$si] } }
                }
            }
            $val = $val -replace '&lt;','<' -replace '&gt;','>' -replace '&quot;','"' -replace '&apos;',"'" -replace '&amp;','&'
            $val = ($val -replace '\s+',' ').Trim()
            $rowObj[$ci] = $val
        }
        $rows[$rowNum] = $rowObj
    }
    return $rows
}

function Cell($rows, [int]$r, [int]$c) {
    if ($rows.ContainsKey($r) -and $rows[$r].ContainsKey($c)) { return $rows[$r][$c] } else { return '' }
}

# ---------------------------------------------------------------------------
# 2. Derivation helpers (operate on NORMALIZED text; patterns are ASCII)
# ---------------------------------------------------------------------------
function Get-TeeCodes([string]$codeColRaw, [string]$teeHwRaw) {
    $codeCol = Norm $codeColRaw
    $codes = New-Object System.Collections.Generic.List[int]
    foreach ($m in [regex]::Matches($codeCol, '\b(\d)\b')) {
        $v = [int]$m.Groups[1].Value
        if ($v -ge 0 -and $v -le 9 -and $codes -notcontains $v) { $codes.Add($v) }
    }
    if ($codes.Count -gt 0) {
        $script:LastTeeSource = 'explicit'   # so tu cot "Ma EAndroidTeeType"
        return ($codes | Sort-Object -Unique)
    }
    # fallback: keyword-map from TEE hardware text (normalized) -> "keyword"
    $t = Norm $teeHwRaw
    $set = New-Object System.Collections.Generic.List[int]
    if ($t -match 'trustedcore') {
        $hasV1 = $t -match 'trustedcore v1'
        $hasV2 = ($t -match 'trustedcore v2') -or ($t -match 'v1/v2')
        if ($hasV1) { $set.Add(1) }
        if ($hasV2) { $set.Add(2) }
        if (-not $hasV1 -and -not $hasV2) { $set.Add(1); $set.Add(2) }  # generic
    }
    if ($t -match 'soter')             { $set.Add(3) }
    if ($t -match 'trustkernel|fss|(?<![a-z0-9])t6(?![0-9])') { $set.Add(4) }
    if ($t -match 'kinibi|t-base|trustonic') { $set.Add(5) }
    if ($t -match 'op-?tee|beanpod|fuchsia|trusty') { $set.Add(7) }
    if ($t -match 'trustos|unisoc trust')      { $set.Add(8) }
    if ($t -match 'teegris')           { $set.Add(9) }
    if ($t -match 'qsee|sahara|firehose|(?<![a-z])edl(?![a-z])') { $set.Add(0) }
    $res = @($set | Sort-Object -Unique)
    if ($res.Count -gt 0) { $script:LastTeeSource = 'keyword' } else { $script:LastTeeSource = 'none' }
    return $res
}

function Get-Mechanisms([string]$mechRaw) {
    $m = Norm $mechRaw
    $list = New-Object System.Collections.Generic.List[string]
    if ($m -match 'fbe2|fbe v2|fbev2|fbe v1/v2|ufs|30-slot|30 kh') { $list.Add('FBE2') }
    if ($m -match 'fscrypt')                              { $list.Add('FSCRYPT') }
    if ($m -match '(?<![a-z])fde(?![a-z])|dm-crypt|crypt_mnt') { $list.Add('FDE') }
    if ($m -match '(?<![a-z])fbe(?![a-z0-9])|vold|\.spblob|\.secdis|user_keys') { $list.Add('FBE') }
    if ($m -match 'backup|(?<![a-z])\.ab\b|adb backup')   { $list.Add('BACKUP') }
    if ($m -match 'scrypt')                              { $list.Add('SCRYPT') }
    if ($m -match 'live|adb song|device cracker')        { $list.Add('LIVE_ADB') }
    if ($list.Count -eq 0) { $list.Add('NONE') }
    return $list.ToArray()
}

function Get-Status([string]$statusRaw) {
    $t = Norm $statusRaw
    if ($t -match 'khong|n/?a|chi ben|chip rieng|khong ho tro|khong lay duoc') { return 'none' }
    if ($t -match 'gioi han')                                            { return 'limited' }
    if ($t -match 'plugin|can plugin')                                   { return 'applies_plugin' }
    if ($t -match 'ap dung|duoc|ho tro|day du|.support')                { return 'applies' }
    return 'unknown'
}

function Get-EngineNorm([string]$engineRaw) {
    $e = Norm $engineRaw
    if ($e -match 'mtk')            { return 'CMtkCryptoEngine' }
    if ($e -match 'kirin|huawei')   { return 'CKirinCryptoEngine' }
    if ($e -match 'spreadtrum|unisoc') { return 'CSpreadtrumCryptoEngine' }
    if ($e -match 'exynos|samsung') { return 'CExynosSource' }
    if ($e -match 'edl|qualcomm')   { return 'CEdlSource' }
    if ($e -match 'keybag|apple|itunes') { return 'CKeyBag' }
    if ($e -match 'khong|n/?a')     { return '' }
    return $engineRaw
}

# ---------------------------------------------------------------------------
# 3. Parse sheet1 (SoC/TEE matrix) + sheet2 (devices)
# ---------------------------------------------------------------------------
$sheet1 = Parse-Sheet (Join-Path $xl 'worksheets\sheet1.xml')
$sheet2 = Parse-Sheet (Join-Path $xl 'worksheets\sheet2.xml')

$socMatrix = New-Object System.Collections.ArrayList
foreach ($rn in ($sheet1.Keys | Sort-Object)) {
    $stt = Cell $sheet1 $rn 0
    if ($stt -notmatch '^\d+$') { continue }
    $codes = Get-TeeCodes (Cell $sheet1 $rn 5) (Cell $sheet1 $rn 4)
    $teeSrc = $script:LastTeeSource
    $engine = Cell $sheet1 $rn 6
    [void]$socMatrix.Add([pscustomobject]@{
        idx             = [int]$stt
        vendor          = (Cell $sheet1 $rn 1)
        soc             = (Cell $sheet1 $rn 2)
        era             = (Cell $sheet1 $rn 3)
        tee_hw          = (Cell $sheet1 $rn 4)
        tee_type_codes  = @($codes)
        tee_codes_source= $teeSrc
        engine          = $engine
        engine_norm     = (Get-EngineNorm $engine)
        engine_status   = (Get-Status (Cell $sheet1 $rn 7))
        mechanisms      = @(Get-Mechanisms (Cell $sheet1 $rn 8))
        note            = (Cell $sheet1 $rn 9)
    })
}

$devices = New-Object System.Collections.ArrayList
foreach ($rn in ($sheet2.Keys | Sort-Object)) {
    $stt = Cell $sheet2 $rn 0
    if ($stt -notmatch '^\d+$') { continue }
    $codes = Get-TeeCodes '' (Cell $sheet2 $rn 6)
    $teeSrc = $script:LastTeeSource
    $teeHw = Cell $sheet2 $rn 6
    [void]$devices.Add([pscustomobject]@{
        idx             = [int]$stt
        brand           = (Cell $sheet2 $rn 1)
        name            = (Cell $sheet2 $rn 2)
        model           = (Cell $sheet2 $rn 3)
        soc             = (Cell $sheet2 $rn 4)
        chip_vendor     = (Cell $sheet2 $rn 5)
        tee_hw          = $teeHw
        tee_type_codes  = @($codes)
        tee_codes_source= $teeSrc
        status          = (Get-Status (Cell $sheet2 $rn 7))
        status_raw      = (Cell $sheet2 $rn 7)
        note            = (Cell $sheet2 $rn 8)
    })
}

# ---------------------------------------------------------------------------
# 4. Coverage aggregate
# ---------------------------------------------------------------------------
$byTee = @{}
$byStatus = @{ applies=0; applies_plugin=0; limited=0; none=0; unknown=0 }
foreach ($d in $devices) {
    if ($d.tee_type_codes.Count -eq 0) {
        $k = '(none/weaver)'
        if (-not $byTee.ContainsKey($k)) { $byTee[$k] = 0 }
        $byTee[$k] = $byTee[$k] + 1
    }
    foreach ($c in $d.tee_type_codes) {
        $k = [string]$c
        if (-not $byTee.ContainsKey($k)) { $byTee[$k] = 0 }
        $byTee[$k] = $byTee[$k] + 1
    }
    if ($byStatus.ContainsKey($d.status)) { $byStatus[$d.status] = $byStatus[$d.status] + 1 }
    else { $byStatus[$d.status] = 1 }
}
$bySource = @{ explicit=0; keyword=0; none=0 }
foreach ($row in (@($devices) + @($socMatrix))) {
    $s = [string]$row.tee_codes_source
    if (-not $bySource.ContainsKey($s)) { $bySource[$s] = 0 }
    $bySource[$s] = $bySource[$s] + 1
}

# ---------------------------------------------------------------------------
# 5. EAndroidTeeType reference (from android_unlocking_structs.h)
# ---------------------------------------------------------------------------
$teeTypes = [ordered]@{
    '0' = 'NONE / REE (software-only)'
    '1' = 'HUAWEI TrustedCore v1 (HIKM)'
    '2' = 'HUAWEI TrustedCore v2'
    '3' = 'MediaTek/Tencent Soter'
    '4' = 'TrustKernel T6'
    '5' = 'Trustonic Kinibi / t-base'
    '6' = 'Fallback None'
    '7' = 'OP-TEE / Fuchsia / Trusty / Beanpod'
    '8' = 'Unisoc / Spreadtrum TrustOS'
    '9' = 'Samsung Teegris (Knox MDFPP)'
}

# ---------------------------------------------------------------------------
# 6. Emit JSON (UTF-8 no BOM)
# ---------------------------------------------------------------------------
$manifest = [pscustomobject]@{
    schema_version = 1
    generated_by   = 'cpp/tools/gen_device_manifest.ps1'
    source_xlsx    = (Split-Path $Xlsx -Leaf)
    note           = 'Phase 1 device manifest (generated from xlsx). Harness reads this to build the dispatch plan.'
    tee_types      = $teeTypes
    soc_matrix     = $socMatrix
    devices        = $devices
    coverage       = [pscustomobject]@{
        total_devices = $devices.Count
        total_soc     = $socMatrix.Count
        by_tee_type   = $byTee
        by_status     = $byStatus
        by_tee_source = $bySource
    }
}

$json = $manifest | ConvertTo-Json -Depth 12
# PS 5.1 ConvertTo-Json escapes & ' > as \uXXXX; the runtime's minimal JSON
# parser lacks \u support, so decode these three (safe: not delimiters).
$json = $json -replace '\\u0026','&' -replace '\\u0027',"'" -replace '\\u003e','>'
$enc = New-Object System.Text.UTF8Encoding($false)
[System.IO.File]::WriteAllText($OutPath, $json, $enc)

$statusStr = ($byStatus.GetEnumerator() | ForEach-Object { "$($_.Key)=$($_.Value)" }) -join ', '
$teeStr    = ($byTee.GetEnumerator()    | ForEach-Object { "$($_.Key)=$($_.Value)" }) -join ', '
$srcStr    = ($bySource.GetEnumerator() | ForEach-Object { "$($_.Key)=$($_.Value)" }) -join ', '
Write-Host ("Wrote {0}" -f $OutPath)
Write-Host ("  devices   : {0}" -f $devices.Count)
Write-Host ("  soc_matrix: {0}" -f $socMatrix.Count)
Write-Host ("  by_status : {0}" -f $statusStr)
Write-Host ("  by_tee    : {0}" -f $teeStr)
Write-Host ("  by_source : {0}" -f $srcStr)