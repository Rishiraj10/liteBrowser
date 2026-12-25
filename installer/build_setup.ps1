param(
    [string]$OutFile = ''
)

# Builds installer\BlakeSetup.exe.
# 1. Compiles the Blake uninstaller (src\uninstall.cpp).
# 2. Embeds the uninstaller and the runtime files from native\bin as RCDATA resources.
# 3. Links the setup wizard (src\setup.cpp) around them, so one executable installs Blake.

$ErrorActionPreference = 'Stop'
$src = Join-Path $PSScriptRoot 'src'
$repo = Split-Path -Parent $PSScriptRoot
$bin = Join-Path $repo 'native\bin'
$outExe = if ($OutFile) { [System.IO.Path]::GetFullPath($OutFile) } else { Join-Path $PSScriptRoot 'BlakeSetup.exe' }

function Find-Toolchain {
    $candidates = @()
    if ($env:W64DEVKIT_HOME) { $candidates += $env:W64DEVKIT_HOME }
    $candidates += (Join-Path $env:LOCALAPPDATA 'w64devkit')
    $candidates += 'C:\w64devkit'
    foreach ($dir in $candidates) {
        if ($dir -and (Test-Path (Join-Path $dir 'bin\g++.exe'))) { return $dir }
    }
    $gppCmd = Get-Command g++ -ErrorAction SilentlyContinue
    if ($gppCmd) { return (Split-Path -Parent (Split-Path -Parent $gppCmd.Source)) }
    throw 'w64devkit not found. Set W64DEVKIT_HOME to the w64devkit folder (the one containing bin\g++.exe).'
}

$payload = @(
    @(101, 'Blake.exe'),
    @(102, 'WebView2Loader.dll'),
    @(103, 'shieldscore.dll'),
    @(104, 'wallscore.dll'),
    @(105, 'libgcc_s_seh-1.dll'),
    @(106, 'libwinpthread-1.dll'),
    @(107, 'catalog.json'),
    @(108, 'resources.json'),
    @(109, 'umbra_cavern_knight.jpg')
)
foreach ($p in $payload) {
    if (-not (Test-Path (Join-Path $bin $p[1]))) {
        throw "Missing $($p[1]) in $bin. Run native\build.ps1 first."
    }
}

$kit = Find-Toolchain
$gpp = Join-Path $kit 'bin\g++.exe'
$windres = Join-Path $kit 'bin\windres.exe'

$work = Join-Path $env:TEMP 'blake_setup_build'
if (Test-Path $work) { Remove-Item $work -Recurse -Force }
New-Item -ItemType Directory -Force -Path $work | Out-Null
Copy-Item (Join-Path $src '*') $work -Force
Copy-Item (Join-Path $repo 'native\assets\app.ico') (Join-Path $work 'app.ico') -Force

$cxx = @('-std=c++17', '-Os', '-municode', '-mwindows', '-fno-exceptions', '-fno-rtti', '-DUNICODE', '-D_UNICODE',
         '-Wall', '-Wextra', '-Wno-unused-parameter', '-s')
$links = @('-static', '-lole32', '-luuid', '-lshell32', '-lshlwapi', '-ladvapi32', '-luser32',
           '-lgdi32', '-lcomctl32', '-lversion', '-Wl,--nxcompat', '-Wl,--dynamicbase', '-Wl,--high-entropy-va')

Push-Location $work
try {
    & $windres 'uninstall.rc' -O coff -o 'uninstall.res.o'
    if ($LASTEXITCODE -ne 0) { throw 'windres failed for uninstall.rc' }
    & $gpp @cxx '-o' 'uninstall.exe' (Join-Path $src 'uninstall.cpp') 'uninstall.res.o' @links
    if ($LASTEXITCODE -ne 0) { throw 'Compiling the uninstaller failed' }
    if (-not (Test-Path 'uninstall.exe')) { throw 'uninstall.exe was not produced' }

    $lines = @()
    foreach ($p in $payload) {
        $lines += ('{0} RCDATA "{1}"' -f $p[0], ((Join-Path $bin $p[1]) -replace '\\', '/'))
    }
    $lines += ('110 RCDATA "{0}"' -f ((Join-Path $work 'uninstall.exe') -replace '\\', '/'))
    Set-Content (Join-Path $work 'payload.rc') -Value $lines -Encoding ASCII
    & $windres 'payload.rc' -O coff -o 'payload.res.o'
    if ($LASTEXITCODE -ne 0) { throw 'windres failed for payload.rc' }

    & $windres 'setup.rc' -O coff -o 'setup.res.o'
    if ($LASTEXITCODE -ne 0) { throw 'windres failed for setup.rc' }

    & $gpp @cxx '-o' 'BlakeSetup.exe' (Join-Path $src 'setup.cpp') 'setup.res.o' 'payload.res.o' @links
    if ($LASTEXITCODE -ne 0) { throw 'Compiling Blake Setup failed' }

    Copy-Item 'BlakeSetup.exe' $outExe -Force
} finally {
    Pop-Location
}
Remove-Item $work -Recurse -Force -ErrorAction SilentlyContinue

$item = Get-Item $outExe
Write-Host ("Built {0} ({1} MB)" -f $item.FullName, [math]::Round($item.Length / 1MB, 2))
Write-Host ("SHA256 " + (Get-FileHash $outExe -Algorithm SHA256).Hash)
