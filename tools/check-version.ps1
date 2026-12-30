#requires -Version 5.1
<#
.SYNOPSIS
  Verifies that every place Blake's version is written agrees with installer\src\common.h.

.DESCRIPTION
  Checks the source version sites (numeric FILEVERSION/PRODUCTVERSION comma tuples, the
  FileVersion/ProductVersion strings in the .rc files, the manifests and kAppVersion), and,
  unless -SkipBinaries is given, the built Blake.exe, BlakeSetup.exe and the Blake.exe and
  uninstall.exe payloads embedded in BlakeSetup.exe (fixed VS_FIXEDFILEINFO version AND string).

  Exits non-zero when anything disagrees. This is the check that would have caught 1.0.4
  shipping with FILEVERSION 1,0,3,0.
#>
param(
    [string]$RepoRoot = '',
    [string]$Setup = '',
    [string]$BinDir = '',
    [string]$Tag = '',
    [switch]$SkipBinaries
)

$ErrorActionPreference = 'Stop'
if (-not $RepoRoot) { $RepoRoot = Split-Path -Parent $PSScriptRoot }
if (-not $Setup) { $Setup = Join-Path $RepoRoot 'installer\BlakeSetup.exe' }
if (-not $BinDir) { $BinDir = Join-Path $RepoRoot 'native\bin' }

$script:failed = 0
$script:checked = 0
function Check {
    param([string]$Name, [bool]$Ok, [string]$Detail = '')
    $script:checked++
    if ($Ok) { Write-Host ("  OK    {0}" -f $Name) }
    else {
        Write-Host ("  FAIL  {0}  [{1}]" -f $Name, $Detail) -ForegroundColor Red
        $script:failed++
    }
}

function Read-Text([string]$Rel) {
    $p = Join-Path $RepoRoot $Rel
    if (-not (Test-Path -LiteralPath $p)) { throw "Missing file: $p" }
    return [IO.File]::ReadAllText($p)
}

function Get-CommaTuples([string]$Text, [string]$Key) {
    $pat = '(?m)^\s*' + [regex]::Escape($Key) + '\s+(\d+)\s*,\s*(\d+)\s*,\s*(\d+)\s*,\s*(\d+)\s*$'
    return @([regex]::Matches($Text, $pat) | ForEach-Object {
        '{0},{1},{2},{3}' -f $_.Groups[1].Value, $_.Groups[2].Value, $_.Groups[3].Value, $_.Groups[4].Value
    })
}

function Get-RcString([string]$Text, [string]$Key) {
    $pat = 'VALUE\s+"' + [regex]::Escape($Key) + '"\s*,\s*"([^"]*)"'
    $m = [regex]::Match($Text, $pat)
    if ($m.Success) { return $m.Groups[1].Value }
    return ''
}

# ---------------------------------------------------------------- expected version
$common = Read-Text 'installer\src\common.h'
$m = [regex]::Match($common, 'kAppVersion\[\]\s*=\s*L"([^"]+)"')
if (-not $m.Success) { Write-Host 'FAIL: could not find kAppVersion in installer\src\common.h' -ForegroundColor Red; exit 1 }
$short = $m.Groups[1].Value.Trim().TrimStart('v', 'V')
if ($short -notmatch '^\d+\.\d+\.\d+(\.\d+)?$') { Write-Host "FAIL: kAppVersion '$short' is not dotted numeric" -ForegroundColor Red; exit 1 }
$parts = @($short.Split('.') + @('0', '0', '0', '0'))[0..3]
$dotted = ($parts -join '.')
$comma = ($parts -join ',')
Write-Host ("Version under check: kAppVersion={0}  files={1}  rc-tuple={2}" -f $short, $dotted, $comma)

if ($Tag) {
    $tagVer = $Tag.Trim().TrimStart('v', 'V')
    $tagParts = @($tagVer.Split('.') + @('0', '0', '0', '0'))[0..3]
    Check "tag '$Tag' matches kAppVersion '$short'" (($tagParts -join '.') -eq $dotted) "tag gives $(($tagParts -join '.'))"
}

# ---------------------------------------------------------------- .rc files
$rcFiles = @('native\assets\app.rc', 'installer\src\setup.rc', 'installer\src\uninstall.rc')
foreach ($rel in $rcFiles) {
    $t = Read-Text $rel
    foreach ($key in @('FILEVERSION', 'PRODUCTVERSION')) {
        $vals = @(Get-CommaTuples $t $key)
        Check "$rel $key = $comma" (($vals.Count -ge 1) -and (@($vals | Where-Object { $_ -ne $comma }).Count -eq 0)) ("found: " + ($vals -join ' | '))
    }
    foreach ($key in @('FileVersion', 'ProductVersion')) {
        $v = Get-RcString $t $key
        Check ($rel + ' VALUE "' + $key + '" = ' + $dotted) ($v -eq $dotted) "found: '$v'"
    }
}

# ---------------------------------------------------------------- manifests
$manifests = @('native\assets\app.manifest', 'installer\src\setup.manifest', 'installer\src\uninstall.manifest')
foreach ($rel in $manifests) {
    $t = Read-Text $rel
    $vals = @([regex]::Matches($t, '<assemblyIdentity[^>]*name="Blake[^"]*"[^>]*version="([^"]+)"') | ForEach-Object { $_.Groups[1].Value })
    Check "$rel assembly version = $dotted" (($vals.Count -ge 1) -and (@($vals | Where-Object { $_ -ne $dotted }).Count -eq 0)) ("found: " + ($vals -join ' | '))
}

# ---------------------------------------------------------------- app.cpp must not hardcode a release version fallback
$appCpp = Read-Text 'native\src\app.cpp'
$m = [regex]::Match($appCpp, 'std::wstring AppVersionString\(\)\s*\{[\s\S]{0,500}?cached\s*=\s*L"([^"]+)"')
$found = ''
if ($m.Success) { $found = $m.Groups[1].Value }
Check 'native\src\app.cpp AppVersionString fallback is neutral (0.0.0.0)' (($found) -eq '0.0.0.0') ("found: '$found'")

if ($SkipBinaries) {
    Write-Host ("Source version check: {0} failed of {1}" -f $script:failed, $script:checked)
    if ($script:failed -gt 0) { exit 1 }
    exit 0
}

# ---------------------------------------------------------------- helper: PE version
function Get-PeVersion([string]$Path) {
    if (-not (Test-Path -LiteralPath $Path)) { return $null }
    $vi = [System.Diagnostics.FileVersionInfo]::GetVersionInfo((Resolve-Path -LiteralPath $Path).Path)
    return [pscustomobject]@{
        Fixed   = '{0}.{1}.{2}.{3}' -f $vi.FileMajorPart, $vi.FileMinorPart, $vi.FileBuildPart, $vi.FilePrivatePart
        File    = ([string]$vi.FileVersion).Trim()
        Product = ([string]$vi.ProductVersion).Trim()
    }
}

function Check-PeVersion([string]$Label, [string]$Path) {
    $v = Get-PeVersion $Path
    if (-not $v) { Check "$Label exists" $false "missing: $Path"; return }
    Check "$Label fixed version = $dotted" ($v.Fixed -eq $dotted) "fixed: $($v.Fixed)  string: $($v.File)"
    Check "$Label FileVersion string = $dotted" ($v.File -eq $dotted) "string: '$($v.File)'"
    Check "$Label ProductVersion string = $dotted" ($v.Product -eq $dotted) "string: '$($v.Product)'"
}

# ---------------------------------------------------------------- built binaries
$blakeExe = Join-Path $BinDir 'Blake.exe'
$blakeVer = Get-PeVersion $blakeExe
if (-not $blakeVer) { Check 'native Blake.exe exists' $false "missing: $blakeExe" }
else {
    Check 'native Blake.exe fixed version' ($blakeVer.Fixed -eq $dotted) "fixed: $($blakeVer.Fixed)  string: $($blakeVer.File)"
    Check 'native Blake.exe FileVersion string' ($blakeVer.File -eq $dotted) "string: '$($blakeVer.File)'"
    Check 'native Blake.exe ProductVersion string' ($blakeVer.Product -eq $dotted) "string: '$($blakeVer.Product)'"
}
if (-not (Test-Path -LiteralPath $Setup)) { Check 'installer\BlakeSetup.exe exists' $false "missing: $Setup"; $Setup = '' }
if ($Setup) {
    Check-PeVersion 'BlakeSetup.exe' $Setup

    # Embedded payload: RCDATA 101 = Blake.exe, 110 = uninstall.exe.
    if (-not ('BlakeRc' -as [type])) {
        Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;
public static class BlakeRc {
    [DllImport("kernel32.dll", SetLastError=true, CharSet=CharSet.Unicode)] static extern IntPtr LoadLibraryExW(string f, IntPtr h, uint flags);
    [DllImport("kernel32.dll", SetLastError=true)] static extern IntPtr FindResourceW(IntPtr m, IntPtr name, IntPtr type);
    [DllImport("kernel32.dll", SetLastError=true)] static extern IntPtr LoadResource(IntPtr m, IntPtr res);
    [DllImport("kernel32.dll", SetLastError=true)] static extern IntPtr LockResource(IntPtr res);
    [DllImport("kernel32.dll", SetLastError=true)] static extern uint SizeofResource(IntPtr m, IntPtr res);
    [DllImport("kernel32.dll")] static extern bool FreeLibrary(IntPtr m);
    public static byte[] Read(string file, int id) {
        IntPtr m = LoadLibraryExW(file, IntPtr.Zero, 2);
        if (m == IntPtr.Zero) return null;
        try {
            IntPtr r = FindResourceW(m, (IntPtr)id, (IntPtr)10);
            if (r == IntPtr.Zero) return null;
            uint size = SizeofResource(m, r);
            IntPtr d = LockResource(LoadResource(m, r));
            if (d == IntPtr.Zero || size == 0) return null;
            byte[] buf = new byte[size];
            Marshal.Copy(d, buf, 0, (int)size);
            return buf;
        } finally { FreeLibrary(m); }
    }
}
'@
    }
    $tmp = Join-Path ([IO.Path]::GetTempPath()) ('blake_vercheck_' + [Guid]::NewGuid().ToString('N'))
    New-Item -ItemType Directory -Force -Path $tmp | Out-Null
    try {
        foreach ($pair in @(@(101, 'embedded payload Blake.exe'), @(110, 'embedded payload uninstall.exe'))) {
            $bytes = [BlakeRc]::Read((Resolve-Path -LiteralPath $Setup).Path, $pair[0])
            if (-not $bytes) { Check ($pair[1] + ' present') $false "RCDATA $($pair[0]) not found"; continue }
            $tmpExe = Join-Path $tmp ("payload_$($pair[0]).exe")
            [IO.File]::WriteAllBytes($tmpExe, $bytes)
            $v = Get-PeVersion $tmpExe
            Check ("{0} fixed version = {1}" -f $pair[1], $dotted) ($v.Fixed -eq $dotted) "fixed: $($v.Fixed)"
            Check ("{0} FileVersion string = {1}" -f $pair[1], $dotted) ($v.File -eq $dotted) "string: '$($v.File)'"
            if ($pair[0] -eq 101 -and (Test-Path -LiteralPath $blakeExe)) {
                $h1 = (Get-FileHash -LiteralPath $blakeExe -Algorithm SHA256).Hash
                $h2 = (Get-FileHash -LiteralPath $tmpExe -Algorithm SHA256).Hash
                Check 'embedded Blake.exe is byte-identical to native\bin\Blake.exe' ($h1 -eq $h2) "bin $h1 vs embedded $h2"
            }
        }
    } finally {
        Remove-Item -LiteralPath $tmp -Recurse -Force -ErrorAction SilentlyContinue
    }
}

Write-Host ("Version check: {0} failed of {1} checks" -f $script:failed, $script:checked)
if ($script:failed -gt 0) { exit 1 }
exit 0
