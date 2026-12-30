#requires -Version 5.1
<#
.SYNOPSIS
  Sandboxed installer smoke test for BlakeSetup.exe.

.DESCRIPTION
  Installs into a throw-away folder under %TEMP%, then checks:
    * exit code 0 and every payload file present and byte-identical to native\bin
    * installed Blake.exe and uninstall.exe report the expected version (fixed AND string)
    * uninstall registry entry, browser registration and shortcuts point at the sandbox folder
    * a failed copy (Blake.exe locked) exits 4 and leaves the existing exe untouched
    * re-running with /U upgrades in place and restores damaged payload files
    * an update (/U) recreates a missing Start Menu shortcut (also for installs made before
      shortcut preferences were recorded), never creates a missing desktop shortcut unless
      it was chosen, and respects a Start Menu preference of 0
  The user's HKCU installer/browser keys and the desktop / Start Menu Blake.lnk are backed up
  before the test and restored in a finally block, so an existing Blake install is untouched.
#>
param(
    [string]$RepoRoot = '',
    [string]$Setup = '',
    [switch]$KeepTemp
)

$ErrorActionPreference = 'Stop'
if (-not $RepoRoot) { $RepoRoot = Split-Path -Parent $PSScriptRoot }
if (-not $Setup) { $Setup = Join-Path $RepoRoot 'installer\BlakeSetup.exe' }
if (-not (Test-Path -LiteralPath $Setup)) { throw "Installer not found: $Setup" }
$Setup = (Resolve-Path -LiteralPath $Setup).Path
$BinDir = Join-Path $RepoRoot 'native\bin'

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

# ---------------------------------------------------------------- expected version
$common = [IO.File]::ReadAllText((Join-Path $RepoRoot 'installer\src\common.h'))
$m = [regex]::Match($common, 'kAppVersion\[\]\s*=\s*L"([^"]+)"')
if (-not $m.Success) { throw 'kAppVersion not found in installer\src\common.h' }
$short = $m.Groups[1].Value.Trim()
$dotted = (@($short.Split('.') + @('0', '0', '0', '0'))[0..3]) -join '.'
Write-Host ("Sandbox install test: expected version {0} ({1}), installer {2}" -f $short, $dotted, $Setup)

# ---------------------------------------------------------------- payload list
$nativeFiles = @('Blake.exe', 'WebView2Loader.dll', 'shieldscore.dll', 'wallscore.dll', 'libgcc_s_seh-1.dll',
                 'libwinpthread-1.dll', 'catalog.json', 'resources.json', 'umbra_cavern_knight.jpg')
$payload = $nativeFiles + @('uninstall.exe')

# ---------------------------------------------------------------- registry helpers
$uninstallSub = 'Software\Microsoft\Windows\CurrentVersion\Uninstall\Blake'
$clientSub = 'Software\Clients\StartMenuInternet\Blake'
$clientCmdSub = 'Software\Clients\StartMenuInternet\Blake\shell\open\command'
$htmlCmdSub = 'Software\Classes\BlakeHTML\shell\open\command'
$pdfCmdSub = 'Software\Classes\BlakePDF\shell\open\command'
$littleClientSub = 'Software\Clients\StartMenuInternet\BlakeLittle'
$littleClientCmdSub = 'Software\Clients\StartMenuInternet\BlakeLittle\shell\open\command'
$littleHtmlCmdSub = 'Software\Classes\BlakeLittleHTML\shell\open\command'
$regAppsSub = 'Software\RegisteredApplications'
$subKeys = @($uninstallSub, $clientSub, 'Software\Classes\BlakeHTML', 'Software\Classes\BlakePDF', $littleClientSub, 'Software\Classes\BlakeLittleHTML')

function Test-HkcuKey([string]$Sub) {
    $k = [Microsoft.Win32.Registry]::CurrentUser.OpenSubKey($Sub)
    if ($k) { $k.Close(); return $true }
    return $false
}
function Get-HkcuValue([string]$Sub, [string]$Name) {
    $k = [Microsoft.Win32.Registry]::CurrentUser.OpenSubKey($Sub)
    if (-not $k) { return $null }
    try { return $k.GetValue($Name, $null, [Microsoft.Win32.RegistryValueOptions]::DoNotExpandEnvironmentNames) }
    finally { $k.Close() }
}
function Get-HkcuDefault([string]$Sub) {
    $v = Get-HkcuValue $Sub ''
    if ($null -eq $v) { return '' }
    return [string]$v
}
function Set-HkcuString([string]$Sub, [string]$Name, [string]$Value) {
    $k = [Microsoft.Win32.Registry]::CurrentUser.OpenSubKey($Sub, $true)
    if ($k) { try { $k.SetValue($Name, $Value, [Microsoft.Win32.RegistryValueKind]::String) } finally { $k.Close() } }
}
function Remove-HkcuValue([string]$Sub, [string]$Name) {
    $k = [Microsoft.Win32.Registry]::CurrentUser.OpenSubKey($Sub, $true)
    if ($k) { try { $k.DeleteValue($Name, $false) } finally { $k.Close() } }
}

function Get-PeVersion([string]$Path) {
    if (-not (Test-Path -LiteralPath $Path)) { return $null }
    $vi = [System.Diagnostics.FileVersionInfo]::GetVersionInfo((Resolve-Path -LiteralPath $Path).Path)
    return [pscustomobject]@{
        Fixed   = '{0}.{1}.{2}.{3}' -f $vi.FileMajorPart, $vi.FileMinorPart, $vi.FileBuildPart, $vi.FilePrivatePart
        File    = ([string]$vi.FileVersion).Trim()
        Product = ([string]$vi.ProductVersion).Trim()
    }
}

if (-not ('BlakePath' -as [type])) {
    Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;
using System.Text;
public static class BlakePath {
    [DllImport("kernel32.dll", CharSet = CharSet.Unicode)] static extern uint GetLongPathNameW(string shortPath, StringBuilder longPath, uint size);
    public static string Long(string p) {
        if (string.IsNullOrEmpty(p)) return p;
        StringBuilder sb = new StringBuilder(1024);
        uint n = GetLongPathNameW(p, sb, (uint)sb.Capacity);
        return n > 0 ? sb.ToString() : p;
    }
}
'@
}

function Invoke-Setup {
    param([string]$Arguments, [int]$TimeoutMs = 180000)
    $psi = New-Object System.Diagnostics.ProcessStartInfo
    $psi.FileName = $Setup
    $psi.Arguments = $Arguments
    $psi.UseShellExecute = $false
    $p = [System.Diagnostics.Process]::Start($psi)
    if (-not $p.WaitForExit($TimeoutMs)) {
        try { $p.Kill() } catch { }
        throw ("Installer timed out after {0} ms: {1}" -f $TimeoutMs, $Arguments)
    }
    $rc = $p.ExitCode
    $p.Dispose()
    return $rc
}

function Show-InstallLog {
    $log = Join-Path $env:TEMP 'BlakeUpdate\install.log'
    if (Test-Path -LiteralPath $log) {
        Write-Host ("--- tail of {0} ---" -f $log)
        Get-Content -LiteralPath $log -Encoding Unicode -Tail 12 -ErrorAction SilentlyContinue | ForEach-Object { Write-Host ("  " + $_) }
    }
}

$work = Join-Path $env:TEMP ('blake_verify_' + [Guid]::NewGuid().ToString('N'))
$appDir = Join-Path $work 'app'
$backupDir = Join-Path $work 'backup'
New-Item -ItemType Directory -Force -Path $work, $backupDir | Out-Null
$keep = [bool]$KeepTemp

$regBackup = @()
$shortcutBackup = @()
$shortcutPaths = @(
    (Join-Path ([Environment]::GetFolderPath('Desktop')) 'Blake.lnk'),
    (Join-Path ([Environment]::GetFolderPath('Programs')) 'Blake.lnk')
)
$shortcutLabels = @('Desktop', 'Start Menu')
$regAppsRootExisted = $false
$regAppsExisted = $false
$regAppsValue = $null
$regAppsLittleExisted = $false
$regAppsLittleValue = $null
$restoreNeeded = $false

try {
    # ------------------------------------------------------------ snapshot user state
    foreach ($sub in $subKeys) {
        $existed = Test-HkcuKey $sub
        $file = ''
        if ($existed) {
            $file = Join-Path $backupDir (($sub -replace '[\\]', '_') + '.reg')
            & reg.exe export ('HKCU\' + $sub) $file /y 2>&1 | Out-Null
            if ($LASTEXITCODE -ne 0) { throw "reg export failed for HKCU\$sub" }
        }
        $regBackup += [pscustomobject]@{ Sub = $sub; Existed = $existed; File = $file }
    }
    $regAppsRootExisted = Test-HkcuKey $regAppsSub
    $regAppsValue = Get-HkcuValue $regAppsSub 'Blake'
    $regAppsExisted = ($null -ne $regAppsValue)
    $regAppsLittleValue = Get-HkcuValue $regAppsSub 'Blake Little'
    $regAppsLittleExisted = ($null -ne $regAppsLittleValue)
    for ($si = 0; $si -lt $shortcutPaths.Count; $si++) {
        $sp = $shortcutPaths[$si]
        $existed = Test-Path -LiteralPath $sp
        $bf = ''
        if ($existed) { $bf = Join-Path $backupDir ("shortcut_$si.lnk"); Copy-Item -LiteralPath $sp -Destination $bf -Force }
        $shortcutBackup += [pscustomobject]@{ Path = $sp; Existed = $existed; Backup = $bf; Label = $shortcutLabels[$si] }
    }
    $restoreNeeded = $true

    # ------------------------------------------------------------ 1. fresh silent install
    Write-Host '--- fresh silent install ---'
    $rc = Invoke-Setup ('/S /D="' + $appDir + '"')
    Check 'fresh install exits 0' ($rc -eq 0) ("exit code " + $rc)
    if ($rc -ne 0) { Show-InstallLog; throw ("Fresh install failed with exit code {0}" -f $rc) }

    foreach ($name in $payload) {
        $dst = Join-Path $appDir $name
        $exists = Test-Path -LiteralPath $dst
        Check ("installed file: " + $name) $exists 'missing'
        if ($exists -and ($nativeFiles -contains $name)) {
            $src = Join-Path $BinDir $name
            if (Test-Path -LiteralPath $src) {
                $h1 = (Get-FileHash -LiteralPath $dst -Algorithm SHA256).Hash
                $h2 = (Get-FileHash -LiteralPath $src -Algorithm SHA256).Hash
                Check ($name + ' matches native\bin') ($h1 -eq $h2) ("installed " + $h1 + " vs native " + $h2)
            }
        }
    }

    $v = Get-PeVersion (Join-Path $appDir 'Blake.exe')
    Check 'installed Blake.exe fixed version' ($v -and $v.Fixed -eq $dotted) ("fixed: '" + $(if ($v) { $v.Fixed } else { '' }) + "'")
    Check 'installed Blake.exe FileVersion string' ($v -and $v.File -eq $dotted) ("string: '" + $(if ($v) { $v.File } else { '' }) + "'")
    Check 'installed Blake.exe ProductVersion string' ($v -and $v.Product -eq $dotted) ("string: '" + $(if ($v) { $v.Product } else { '' }) + "'")
    $v = Get-PeVersion (Join-Path $appDir 'uninstall.exe')
    Check 'installed uninstall.exe fixed version' ($v -and $v.Fixed -eq $dotted) ("fixed: '" + $(if ($v) { $v.Fixed } else { '' }) + "'")
    Check 'installed uninstall.exe FileVersion string' ($v -and $v.File -eq $dotted) ("string: '" + $(if ($v) { $v.File } else { '' }) + "'")

    $sandboxExe = Join-Path $appDir 'Blake.exe'
    $dv = Get-HkcuValue $uninstallSub 'DisplayVersion'
    $loc = [string](Get-HkcuValue $uninstallSub 'InstallLocation')
    $icon = [string](Get-HkcuValue $uninstallSub 'DisplayIcon')
    $uninst = [string](Get-HkcuValue $uninstallSub 'UninstallString')
    Check 'uninstall entry DisplayVersion' ($dv -eq $short) ("value '" + $dv + "'")
    Check 'uninstall entry InstallLocation' (($loc.TrimEnd('\') -ieq $appDir.TrimEnd('\')) -and $loc) ("value '" + $loc + "'")
    Check 'uninstall entry DisplayIcon points at sandbox Blake.exe' ($icon.StartsWith($sandboxExe, [StringComparison]::OrdinalIgnoreCase)) ("value '" + $icon + "'")
    Check 'uninstall entry UninstallString quotes sandbox uninstall.exe' ($uninst -eq ('"' + (Join-Path $appDir 'uninstall.exe') + '"')) ("value '" + $uninst + "'")

    $clientCmd = Get-HkcuDefault $clientCmdSub
    Check 'browser client command points at sandbox Blake.exe' ($clientCmd.IndexOf($sandboxExe, [StringComparison]::OrdinalIgnoreCase) -ge 0) ("value '" + $clientCmd + "'")
    $caps = [string](Get-HkcuValue $regAppsSub 'Blake')
    Check 'RegisteredApplications Blake registered' ($caps -ieq ($clientSub + '\Capabilities')) ("value '" + $caps + "'")
    $htmlCmd = Get-HkcuDefault $htmlCmdSub
    Check 'BlakeHTML open command points at sandbox Blake.exe' ($htmlCmd.IndexOf($sandboxExe, [StringComparison]::OrdinalIgnoreCase) -ge 0) ("value '" + $htmlCmd + "'")
    $pdfCmd = Get-HkcuDefault $pdfCmdSub
    Check 'BlakePDF open command points at sandbox Blake.exe' ($pdfCmd.IndexOf($sandboxExe, [StringComparison]::OrdinalIgnoreCase) -ge 0) ("value '" + $pdfCmd + "'")
    $littleCmd = Get-HkcuDefault $littleClientCmdSub
    Check 'Little Blake client command points at sandbox Blake.exe' ($littleCmd.IndexOf($sandboxExe, [StringComparison]::OrdinalIgnoreCase) -ge 0) ("value '" + $littleCmd + "'")
    $littleReg = [string](Get-HkcuValue $regAppsSub 'Blake Little')
    Check 'RegisteredApplications Blake Little registered' ($littleReg -ieq ($littleClientSub + '\Capabilities')) ("value '" + $littleReg + "'")
    $littleHtmlCmd = Get-HkcuDefault $littleHtmlCmdSub
    Check 'BlakeLittleHTML open command runs sandbox Blake.exe with --little' (($littleHtmlCmd.IndexOf($sandboxExe, [StringComparison]::OrdinalIgnoreCase) -ge 0) -and ($littleHtmlCmd -match '--little\s+"%1"')) ("value '" + $littleHtmlCmd + "'")

    $startPref = [string](Get-HkcuValue $uninstallSub 'ShortcutStart')
    $deskPref = [string](Get-HkcuValue $uninstallSub 'ShortcutDesktop')
    Check 'install records Start Menu shortcut preference' ($startPref -eq '1') ("value '" + $startPref + "'")
    Check 'install records Desktop shortcut preference' ($deskPref -eq '1') ("value '" + $deskPref + "'")

    $ws = New-Object -ComObject WScript.Shell
    for ($si = 0; $si -lt $shortcutPaths.Count; $si++) {
        $sp = $shortcutPaths[$si]
        $label = $shortcutLabels[$si]
        $exists = Test-Path -LiteralPath $sp
        Check ($label + ' shortcut exists') $exists 'missing'
        if ($exists) {
            $target = [string]$ws.CreateShortcut($sp).TargetPath
            Check ($label + ' shortcut targets sandbox Blake.exe') ($target -and ([BlakePath]::Long($target).Trim() -ieq [BlakePath]::Long($sandboxExe).Trim())) ("target '" + $target + "'")
        }
    }

    # ------------------------------------------------------------ 2. locked target must fail cleanly
    Write-Host '--- failed copy (Blake.exe locked) leaves the old exe intact ---'
    $beforeHash = (Get-FileHash -LiteralPath $sandboxExe -Algorithm SHA256).Hash
    $lock = [IO.File]::Open($sandboxExe, [IO.FileMode]::Open, [IO.FileAccess]::ReadWrite, [IO.FileShare]::None)
    $rcLocked = -1
    try {
        $rcLocked = Invoke-Setup ('/S /D="' + $appDir + '"')
    } finally {
        $lock.Close()
    }
    Check 'locked Blake.exe makes install fail (exit 4)' ($rcLocked -eq 4) ("exit code " + $rcLocked)
    $afterHash = (Get-FileHash -LiteralPath $sandboxExe -Algorithm SHA256).Hash
    Check 'existing Blake.exe untouched after failed install' ($afterHash -eq $beforeHash) ("hash " + $beforeHash + " -> " + $afterHash)

    # ------------------------------------------------------------ 3. upgrade re-run with /U
    Write-Host '--- upgrade re-run (/U) restores payload and refreshes the uninstall entry ---'
    $catPath = Join-Path $appDir 'catalog.json'
    [IO.File]::WriteAllText($catPath, 'stale')
    $uk = [Microsoft.Win32.Registry]::CurrentUser.OpenSubKey($uninstallSub, $true)
    if ($uk) { $uk.SetValue('DisplayVersion', '0.0.1', [Microsoft.Win32.RegistryValueKind]::String); $uk.Close() }
    $rc = Invoke-Setup ('/S /D="' + $appDir + '" /U')
    Check 'upgrade (/U) exits 0' ($rc -eq 0) ("exit code " + $rc)
    if ($rc -ne 0) { Show-InstallLog }
    $h1 = (Get-FileHash -LiteralPath $catPath -Algorithm SHA256).Hash
    $h2 = (Get-FileHash -LiteralPath (Join-Path $BinDir 'catalog.json') -Algorithm SHA256).Hash
    Check 'upgrade restores stale catalog.json' ($h1 -eq $h2) ("hash " + $h1 + " vs " + $h2)
    $dv = Get-HkcuValue $uninstallSub 'DisplayVersion'
    Check 'upgrade refreshes DisplayVersion' ($dv -eq $short) ("value '" + $dv + "'")
    $h1 = (Get-FileHash -LiteralPath $sandboxExe -Algorithm SHA256).Hash
    $h2 = (Get-FileHash -LiteralPath (Join-Path $BinDir 'Blake.exe') -Algorithm SHA256).Hash
    Check 'upgrade installs the embedded Blake.exe' ($h1 -eq $h2) ("hash " + $h1 + " vs " + $h2)
    $v = Get-PeVersion $sandboxExe
    Check 'Blake.exe after upgrade reports the expected version' ($v -and $v.Fixed -eq $dotted -and $v.File -eq $dotted) ("fixed '" + $(if ($v) { $v.Fixed } else { '' }) + "' string '" + $(if ($v) { $v.File } else { '' }) + "'")

    # ------------------------------------------------------------ 4. update mode and shortcuts
    $deskLnk = $shortcutPaths[0]
    $startLnk = $shortcutPaths[1]
    function Remove-TestShortcuts {
        foreach ($l in @($deskLnk, $startLnk)) {
            if (Test-Path -LiteralPath $l) { Remove-Item -LiteralPath $l -Force -ErrorAction SilentlyContinue }
        }
    }
    function Test-SandboxTarget([string]$Lnk) {
        if (-not (Test-Path -LiteralPath $Lnk)) { return $false }
        $t = [string]$ws.CreateShortcut($Lnk).TargetPath
        return ($t -and ([BlakePath]::Long($t).Trim() -ieq [BlakePath]::Long($sandboxExe).Trim()))
    }

    Write-Host '--- update (/U) recreates a missing Start Menu shortcut (pre-fix install, no preferences) ---'
    Remove-TestShortcuts
    Remove-HkcuValue $uninstallSub 'ShortcutStart'
    Remove-HkcuValue $uninstallSub 'ShortcutDesktop'
    $rc = Invoke-Setup ('/S /D="' + $appDir + '" /U')
    Check 'update without shortcut preferences exits 0' ($rc -eq 0) ("exit code " + $rc)
    if ($rc -ne 0) { Show-InstallLog }
    Check 'update recreates missing Start Menu shortcut' (Test-Path -LiteralPath $startLnk) 'missing'
    Check 'recreated Start Menu shortcut targets sandbox Blake.exe' (Test-SandboxTarget $startLnk) ("target '" + [string]$ws.CreateShortcut($startLnk).TargetPath + "'")
    Check 'update does not create a missing desktop shortcut' (-not (Test-Path -LiteralPath $deskLnk)) 'desktop shortcut was created'
    $startPref = [string](Get-HkcuValue $uninstallSub 'ShortcutStart')
    $deskPref = [string](Get-HkcuValue $uninstallSub 'ShortcutDesktop')
    Check 'update records Start Menu preference as on' ($startPref -eq '1') ("value '" + $startPref + "'")
    Check 'update records Desktop preference' ($deskPref -eq '0') ("value '" + $deskPref + "'")

    Write-Host '--- update (/U) respects Start Menu preference 0 ---'
    Set-HkcuString $uninstallSub 'ShortcutStart' '0'
    Remove-TestShortcuts
    $rc = Invoke-Setup ('/S /D="' + $appDir + '" /U')
    Check 'update with Start Menu preference 0 exits 0' ($rc -eq 0) ("exit code " + $rc)
    if ($rc -ne 0) { Show-InstallLog }
    Check 'update leaves Start Menu shortcut absent when preference is 0' (-not (Test-Path -LiteralPath $startLnk)) 'shortcut was created'
    $startPref = [string](Get-HkcuValue $uninstallSub 'ShortcutStart')
    Check 'update keeps Start Menu preference 0' ($startPref -eq '0') ("value '" + $startPref + "'")

    Write-Host '--- update (/U) recreates both shortcuts when both were chosen ---'
    Set-HkcuString $uninstallSub 'ShortcutStart' '1'
    Set-HkcuString $uninstallSub 'ShortcutDesktop' '1'
    Remove-TestShortcuts
    $rc = Invoke-Setup ('/S /D="' + $appDir + '" /U')
    Check 'update with both preferences on exits 0' ($rc -eq 0) ("exit code " + $rc)
    if ($rc -ne 0) { Show-InstallLog }
    Check 'update recreates Start Menu shortcut when chosen' (Test-SandboxTarget $startLnk) ("target '" + $(if (Test-Path -LiteralPath $startLnk) { [string]$ws.CreateShortcut($startLnk).TargetPath } else { 'missing' }) + "'")
    Check 'update recreates desktop shortcut when chosen' (Test-SandboxTarget $deskLnk) ("target '" + $(if (Test-Path -LiteralPath $deskLnk) { [string]$ws.CreateShortcut($deskLnk).TargetPath } else { 'missing' }) + "'")
}
finally {
    if ($restoreNeeded) {
        Write-Host '--- restoring HKCU keys and shortcuts ---'
        $restoreErrors = 0
        # reg.exe writes its success message to stderr; keep it from becoming a terminating error
        # and make sure one failed item never stops the rest from being restored.
        $ErrorActionPreference = 'Continue'
        foreach ($b in $regBackup) {
            try {
                & reg.exe delete ('HKCU\' + $b.Sub) /f 2>&1 | Out-Null
                if ($b.Existed) {
                    & reg.exe import $b.File 2>&1 | Out-Null
                    if ($LASTEXITCODE -ne 0) { throw ("reg import exit code " + $LASTEXITCODE) }
                }
            } catch {
                $restoreErrors++
                Write-Host ("WARNING: could not restore HKCU\" + $b.Sub + ": " + $_.Exception.Message) -ForegroundColor Yellow
            }
        }
        try {
            if ($regAppsRootExisted) {
                $k = [Microsoft.Win32.Registry]::CurrentUser.OpenSubKey($regAppsSub, $true)
                if ($k) {
                    if ($regAppsExisted) { $k.SetValue('Blake', [string]$regAppsValue, [Microsoft.Win32.RegistryValueKind]::String) }
                    else { $k.DeleteValue('Blake', $false) }
                    if ($regAppsLittleExisted) { $k.SetValue('Blake Little', [string]$regAppsLittleValue, [Microsoft.Win32.RegistryValueKind]::String) }
                    else { $k.DeleteValue('Blake Little', $false) }
                    $k.Close()
                }
            }
        } catch {
            $restoreErrors++
            Write-Host ("WARNING: could not restore RegisteredApplications: " + $_.Exception.Message) -ForegroundColor Yellow
        }
        foreach ($s in $shortcutBackup) {
            try {
                if ($s.Existed) { Copy-Item -LiteralPath $s.Backup -Destination $s.Path -Force }
                elseif (Test-Path -LiteralPath $s.Path) { Remove-Item -LiteralPath $s.Path -Force }
            } catch {
                $restoreErrors++
                Write-Host ("WARNING: could not restore shortcut " + $s.Path + ": " + $_.Exception.Message) -ForegroundColor Yellow
            }
        }
        if ($restoreErrors -gt 0) {
            $script:failed++
            $keep = $true
            Write-Host ("RESTORE FAILED for {0} item(s); backups kept in {1}" -f $restoreErrors, $backupDir) -ForegroundColor Red
        }
    }
    if ($keep) { Write-Host ("Sandbox kept at " + $work) }
    else { Remove-Item -LiteralPath $work -Recurse -Force -ErrorAction SilentlyContinue }
}

Write-Host ("Install verification: {0} failed of {1} checks" -f $script:failed, $script:checked)
if ($script:failed -gt 0) { exit 1 }
exit 0
