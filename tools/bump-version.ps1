#requires -Version 5.1
<#
.SYNOPSIS
  Bumps Blake's version everywhere it is written, then runs tools\check-version.ps1.

.DESCRIPTION
  Usage:  powershell -ExecutionPolicy Bypass -File tools\bump-version.ps1 -Version 1.0.6

  Accepts X.Y.Z (or X.Y.Z.W / vX.Y.Z). Updates:
    installer\src\common.h                            kAppVersion (X.Y.Z)
    native\assets\app.rc                              FILEVERSION/PRODUCTVERSION tuple + FileVersion/ProductVersion strings
    installer\src\setup.rc, installer\src\uninstall.rc   same
    native\assets\app.manifest                        assemblyIdentity version
    installer\src\setup.manifest, uninstall.manifest  assemblyIdentity version

  The .rc tuple (FILEVERSION 1,0,6,0) is the numeric version resource: Windows file properties,
  the embedded Blake.exe payload and the installer all read it. Bumping only the text fields is
  exactly the 1.0.4 bug, which is why this script updates every site together.

  Afterwards rebuild (native\build.ps1, installer\build_setup.ps1) and run tools\check-version.ps1
  to verify the binaries as well.
#>
param(
    [Parameter(Mandatory = $true)]
    [string]$Version,
    [switch]$NoCheck
)

$ErrorActionPreference = 'Stop'
$repo = Split-Path -Parent $PSScriptRoot
$v = $Version.Trim().TrimStart('v', 'V')
if ($v -notmatch '^\d+\.\d+\.\d+(\.\d+)?$') { throw "Version must look like 1.0.6 (got '$Version')" }
$p = @($v.Split('.') + @('0', '0', '0', '0'))[0..3]
$short = ($p[0..2] -join '.')
$dotted = ($p -join '.')
$comma = ($p -join ',')
Write-Host ("Bumping version to {0} (kAppVersion {1}, file version {2}, rc tuple {3})" -f $v, $short, $dotted, $comma)

function Replace-Required {
    param([string]$Text, [string]$Pattern, [string]$Replacement, [string]$What)
    if (-not [regex]::IsMatch($Text, $Pattern)) { throw "Pattern not found: $What" }
    return [regex]::Replace($Text, $Pattern, $Replacement)
}

function Update-TextFile {
    param([string]$Rel, [scriptblock]$Mutate)
    $path = Join-Path $repo $Rel
    if (-not (Test-Path -LiteralPath $path)) { throw "Missing file: $path" }
    $bytes = [IO.File]::ReadAllBytes($path)
    $bom = ($bytes.Length -ge 3 -and $bytes[0] -eq 0xEF -and $bytes[1] -eq 0xBB -and $bytes[2] -eq 0xBF)
    $enc = New-Object System.Text.UTF8Encoding($bom)
    $old = [IO.File]::ReadAllText($path)
    $new = & $Mutate $old
    if ($null -eq $new -or $new -ceq $old) { Write-Host ("  unchanged  {0}" -f $Rel); return }
    [IO.File]::WriteAllText($path, $new, $enc)
    Write-Host ("  updated    {0}" -f $Rel)
}

# kAppVersion in common.h (three parts: 1.0.6)
Update-TextFile 'installer\src\common.h' {
    param($t)
    Replace-Required $t '(kAppVersion\[\][ \t]*=[ \t]*L")[^"]*(")' ('$' + '{1}' + $short + '$' + '{2}') 'kAppVersion'
}

# Resource files: numeric tuple and text strings.
foreach ($rel in @('native\assets\app.rc', 'installer\src\setup.rc', 'installer\src\uninstall.rc')) {
    $file = $rel
    Update-TextFile $file {
        param($t)
        foreach ($key in @('FILEVERSION', 'PRODUCTVERSION')) {
            $pat = '(?m)^([ \t]*' + $key + '[ \t]+)\d+[ \t]*,[ \t]*\d+[ \t]*,[ \t]*\d+[ \t]*,[ \t]*\d+([ \t]*\r?)$'
            $t = Replace-Required $t $pat ('$' + '{1}' + $comma + '$' + '{2}') ($file + ' ' + $key)
        }
        foreach ($key in @('FileVersion', 'ProductVersion')) {
            $pat = '(VALUE[ \t]+"' + $key + '"[ \t]*,[ \t]*")[^"]*(")'
            $t = Replace-Required $t $pat ('$' + '{1}' + $dotted + '$' + '{2}') ($file + ' VALUE ' + $key)
        }
        return $t
    }
}

# Manifests: the Blake assemblyIdentity version attribute only (not the Common-Controls dependency).
foreach ($rel in @('native\assets\app.manifest', 'installer\src\setup.manifest', 'installer\src\uninstall.manifest')) {
    $file = $rel
    Update-TextFile $file {
        param($t)
        $pat = '(<assemblyIdentity[^>\r\n]*name="Blake[^"]*"[^>\r\n]*version=")[^"]*(")'
        return Replace-Required $t $pat ('$' + '{1}' + $dotted + '$' + '{2}') ($file + ' assemblyIdentity')
    }
}

Write-Host 'Reminder: rebuild Blake (native\build.ps1) and the installer (installer\build_setup.ps1), then run tools\check-version.ps1.'
if (-not $NoCheck) {
    & (Join-Path $PSScriptRoot 'check-version.ps1') -RepoRoot $repo -SkipBinaries
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
}
exit 0
