param(
    [string]$Tag = '',
    [string]$Repo = 'Rishiraj10/liteBrowser',
    [string]$Notes = '',
    [string]$NotesFile = '',
    [switch]$Publish,
    [switch]$AllowPrivate
)

# Prepares a Blake release from the current build.
#
# Without -Publish it only validates the build (version metadata agrees between
# native\bin\Blake.exe and installer\src\common.h, and BlakeSetup.exe is newer
# than every file in native\bin), prints the installer SHA-256 and the release
# steps (pushing to main releases automatically through .github\workflows\auto-release.yml).
#
# With -Publish it uses the GitHub CLI (gh) to create the GitHub release with the
# installer attached under its versioned name (Blake_Setup_<tag>.exe, a copy of
# installer\BlakeSetup.exe). The in-app updater reads the repository's
# "latest release" feed, so the repository must be public for end users to
# check for and download updates.

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$binDir = Join-Path $root 'native\bin'
$exe = Join-Path $binDir 'Blake.exe'
$setup = Join-Path $root 'installer\BlakeSetup.exe'
$common = Join-Path $root 'installer\src\common.h'
$feedUrl = "https://api.github.com/repos/$Repo/releases/latest"

if (-not (Test-Path $exe)) { throw "Missing $exe. Run native\build.ps1 first." }
if (-not (Test-Path $setup)) { throw "Missing $setup. Run installer\build_setup.ps1 first." }

# 1. Version metadata: VERSIONINFO (native\assets\app.rc) vs kAppVersion in common.h.
$vi = [System.Diagnostics.FileVersionInfo]::GetVersionInfo($exe)
$product = $vi.ProductVersion
$m = [regex]::Match($product, '^(\d+)\.(\d+)\.(\d+)')
if (-not $m.Success) { throw "Could not read a version number from $exe (ProductVersion was '$product')." }
$version = "$($m.Groups[1].Value).$($m.Groups[2].Value).$($m.Groups[3].Value)"
$fileVer = $vi.FileVersion

$commonText = [System.IO.File]::ReadAllText($common)
$m = [regex]::Match($commonText, 'kAppVersion\[\]\s*=\s*L"([^"]+)"')
if (-not $m.Success) { throw "Could not find kAppVersion in $common." }
$installerVer = $m.Groups[1].Value
if ($installerVer -ne $version) {
    $msg = ("Version mismatch: native\bin\Blake.exe is {0} but installer\src\common.h kAppVersion is {1}. " +
            "Run tools\bump-version.ps1 -Version <x.y.z> so every version site agrees, then rebuild Blake.exe and BlakeSetup.exe.") -f $version, $installerVer
    throw $msg
}

# 2. Freshness: BlakeSetup.exe embeds everything in native\bin, so it must not be older than that folder.
$setupTime = (Get-Item $setup).LastWriteTimeUtc
$newer = @(Get-ChildItem $binDir -File | Where-Object { $_.LastWriteTimeUtc -gt $setupTime.AddSeconds(2) })
if ($newer.Count -gt 0) {
    $names = ($newer | ForEach-Object { $_.Name }) -join ', '
    throw "installer\BlakeSetup.exe is older than files in native\bin ($names). Rebuild it with installer\build_setup.ps1 first."
}

if (-not $Tag) { $Tag = "v$version" }
if ($Tag -notmatch '^v?\d+\.\d+') {
    Write-Host "Warning: tag '$Tag' does not look like a version number; the in-app updater compares the tag with the installed version."
}

# 3. Full version check: every source site, the built binaries, the payload embedded in
#    BlakeSetup.exe and (when a tag is known) that the tag matches the built version.
$checkScript = Join-Path $root 'tools\check-version.ps1'
if (-not (Test-Path -LiteralPath $checkScript)) { throw "Missing $checkScript." }
& powershell -NoProfile -ExecutionPolicy Bypass -File $checkScript -RepoRoot $root -Tag $Tag
if ($LASTEXITCODE -ne 0) { throw "tools\check-version.ps1 failed (exit code $LASTEXITCODE)." }
Write-Host ''

$sha = (Get-FileHash $setup -Algorithm SHA256).Hash.ToLowerInvariant()
$size = (Get-Item $setup).Length
$sig = Get-AuthenticodeSignature $setup

Write-Host "Blake release $Tag"
Write-Host ("  app version   : {0} (FileVersion {1})" -f $version, $fileVer)
Write-Host ("  installer ver : {0}" -f $installerVer)
Write-Host ("  installer     : {0} ({1} bytes)" -f $setup, $size)
Write-Host ("  SHA-256       : {0}" -f $sha)
if ($sig.Status -ne 'Valid') {
    Write-Host ("  signature     : not code-signed ({0}); Windows SmartScreen may warn people who download it" -f $sig.Status)
}
Write-Host ("  update feed   : {0}" -f $feedUrl)
Write-Host ''

# 4. Repo state (warning only; a release should be cut from committed sources).
$git = Get-Command git -ErrorAction SilentlyContinue
$dirty = $false
if ($git) {
    $st = & git -C $root status --porcelain 2>$null
    if ($LASTEXITCODE -eq 0 -and $st) { $dirty = $true }
}
if ($dirty) {
    Write-Host 'Note: the working tree has uncommitted changes. Commit them before publishing so the tag matches the build.'
    Write-Host ''
}

function Show-ManualSteps {
    Write-Host 'Publishing (automatic):'
    Write-Host '  1. Commit and push your changes to main.'
    Write-Host '  2. The Auto Release workflow (.github\workflows\auto-release.yml) bumps the patch version,'
    Write-Host '     commits the bump, pushes the version tag and calls the Release workflow, which builds,'
    Write-Host '     verifies and publishes the GitHub release with Blake_Setup_<tag>.exe as the single installer asset.'
    Write-Host '     Add [skip release] to the commit message to push without releasing; start Auto Release'
    Write-Host '     from the Actions tab to bump minor or major instead.'
    Write-Host ''
    Write-Host 'Manual alternative (the sources must already carry the version in the tag):'
    Write-Host ("  git tag -a {0} -m ""Blake {0}""" -f $Tag)
    Write-Host ("  git push origin {0}" -f $Tag)
    Write-Host '  The Release workflow runs on v* tags too, or can be started from the Actions tab with the tag.'
    Write-Host '  Or on GitHub open Releases > Draft a new release, choose the tag,'
    Write-Host '  attach the versioned copy (Blake_Setup_<tag>.exe, a copy of installer\BlakeSetup.exe) and publish.'
    Write-Host '  Do not rebuild afterwards, or the published SHA-256 changes.'
    Write-Host '  3. The repository must be public. For a private repository the update feed returns HTTP 404 and people cannot download the asset.'
    Write-Host ''
    Write-Host 'Alternative feed: host a JSON manifest anywhere over HTTPS:'
    Write-Host '  {"version":"1.2.0","url":"https://example.com/BlakeSetup.exe","sha256":"<64 hex chars>"}'
    Write-Host 'Set LB_UPDATE_URL to that address, or change kUpdateFeedUrl in native\src\app.cpp for a different default.'
}

if (-not $Publish) {
    Show-ManualSteps
    exit 0
}

if (-not $git) { throw 'git was not found on PATH.' }
if ($dirty) { throw 'The working tree has uncommitted changes. Commit them before using -Publish, or run without -Publish to only validate.' }
$gh = Get-Command gh -ErrorAction SilentlyContinue
if (-not $gh) {
    Write-Host 'GitHub CLI (gh) was not found on PATH, so the release cannot be published automatically.'
    Write-Host 'Install it from https://cli.github.com/ and run "gh auth login", then rerun with -Publish, or follow these steps:'
    Write-Host ''
    Show-ManualSteps
    exit 1
}

$vis = ''
& gh repo view $Repo --json visibility -q '.visibility' 2>$null | ForEach-Object { $vis = "$_".Trim() }
if ($vis -eq 'PRIVATE' -and -not $AllowPrivate) {
    throw "Repository $Repo is private. The in-app updater and anonymous downloads only work with a public repository and release. Make it public first, or pass -AllowPrivate to publish anyway (in-app updates will not work for end users)."
}

& gh release view $Tag --repo $Repo 2>$null | Out-Null
if ($LASTEXITCODE -eq 0) { throw "Release $Tag already exists in $Repo. Bump the version or choose another -Tag." }

# Upload the installer only as Blake_Setup_<tag>.exe, exactly like the Release workflow does.
# The in-app updater prefers this versioned asset and falls back to any other .exe asset.
$versionedName = "Blake_Setup_$Tag.exe"
$versioned = Join-Path ([IO.Path]::GetTempPath()) $versionedName
Copy-Item -LiteralPath $setup -Destination $versioned -Force
$ghArgs = @('release', 'create', $Tag, $versioned, '--repo', $Repo, '--title', "Blake $Tag")
if ($NotesFile) {
    if (-not (Test-Path $NotesFile)) { throw "Notes file not found: $NotesFile" }
    $ghArgs += @('--notes-file', (Resolve-Path $NotesFile).Path)
} elseif ($Notes) {
    $ghArgs += @('--notes', $Notes)
} else {
    $ghArgs += @('--notes', "Blake $Tag")
}
& gh @ghArgs
$code = $LASTEXITCODE
Remove-Item -LiteralPath $versioned -Force -ErrorAction SilentlyContinue
if ($code -ne 0) { throw "gh release create failed (exit code $code)." }
Write-Host ("Published {0} with {1} attached (single installer asset). Installer SHA-256: {2}" -f $Tag, $versionedName, $sha)
