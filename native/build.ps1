param(
    [switch]$Debug,
    [switch]$Clean,
    [string]$OutDir = ''
)

# Builds Blake.exe (C++ host, w64devkit) and the two Rust cores (shieldscore, wallscore),
# then copies the runtime files into native\bin (or -OutDir).

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $MyInvocation.MyCommand.Path
$repo = Split-Path -Parent $root
$buildDir = Join-Path $root 'build'
$binDir = if ($OutDir) { $OutDir } else { Join-Path $root 'bin' }

Stop-Process -Name Blake -Force -ErrorAction SilentlyContinue

if ($Clean) {
    Remove-Item -Recurse -Force $buildDir -ErrorAction SilentlyContinue
    if (Test-Path $binDir) {
        Get-ChildItem -LiteralPath $binDir -Force | Remove-Item -Recurse -Force -ErrorAction SilentlyContinue
    }
}
New-Item -ItemType Directory -Force -Path $buildDir, $binDir | Out-Null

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
    throw "w64devkit not found. Set W64DEVKIT_HOME to the w64devkit folder (the one containing bin\g++.exe)."
}

function Find-Cargo {
    $exe = Join-Path $env:USERPROFILE '.cargo\bin\cargo.exe'
    if (Test-Path $exe) { return $exe }
    $cmd = Get-Command cargo -ErrorAction SilentlyContinue
    if ($cmd) { return $cmd.Source }
    return $null
}

# Builds one Rust crate and returns the DLL path, or $null when it could not be built or found.
function Build-RustCore([string]$name, [string]$crateDir, [string]$dllName) {
    if (-not (Test-Path $crateDir)) {
        Write-Warning "$name crate not found at $crateDir; skipping."
        return $null
    }
    $dll = Join-Path $crateDir "target\release\$dllName"
    $cargo = Find-Cargo
    if ($cargo) {
        $log = Join-Path $env:TEMP "blake-$name-build.log"
        $manifest = Join-Path $crateDir 'Cargo.toml'
        $prevEap = $ErrorActionPreference
        $ErrorActionPreference = 'Continue'
        # The GNU toolchain produces DLLs that run without the MSVC runtime; fall back to the default toolchain.
        & $cargo '+stable-x86_64-pc-windows-gnu' build --release --manifest-path $manifest *> $log
        $code = $LASTEXITCODE
        if ($code -ne 0 -or -not (Test-Path $dll)) {
            & $cargo build --release --manifest-path $manifest *> $log
            $code = $LASTEXITCODE
        }
        $ErrorActionPreference = $prevEap
        if ($code -eq 0 -and (Test-Path $dll)) {
            Write-Host "Built $name ($dll)"
            return $dll
        }
        Get-Content $log -Tail 12 | ForEach-Object { Write-Host $_ }
    }
    if (Test-Path $dll) {
        Write-Warning "$name was not rebuilt; using the existing $dll"
        return $dll
    }
    Write-Warning "$name could not be built. Install Rust (cargo) and run: cargo +stable-x86_64-pc-windows-gnu build --release --manifest-path `"$crateDir\Cargo.toml`""
    return $null
}

$kit = Find-Toolchain
$gpp = Join-Path $kit 'bin\g++.exe'
$windres = Join-Path $kit 'bin\windres.exe'
Write-Host "Toolchain: $kit"

$resObj = Join-Path $buildDir 'app.res.o'
& $windres -I (Join-Path $root 'src') -I (Join-Path $root 'assets') (Join-Path $root 'assets\app.rc') -O coff -o $resObj
if ($LASTEXITCODE -ne 0) { throw 'windres failed' }

$sources = @('app.cpp', 'filters.cpp', 'util.cpp', 'extensions.cpp', 'chrome_ext.cpp', 'shields_bridge.cpp', 'wall_bridge.cpp', 'cloud_sync.cpp', 'split_layout.cpp', 'theme_palette.cpp', 'audio_engine.cpp', 'music_yt.cpp') | ForEach-Object {
    Join-Path $root "src\$_"
}

$wv2Include = Join-Path $root 'third_party\webview2\include'
$wv2Loader = Join-Path $root 'third_party\webview2\x64\WebView2Loader.dll'
if (-not (Test-Path $wv2Loader)) { throw "Missing WebView2Loader.dll at $wv2Loader" }
Copy-Item $wv2Loader (Join-Path $binDir 'WebView2Loader.dll') -Force

$cxxFlags = @(
    '-std=c++17', '-Os', '-municode', '-mwindows',
    "-I$wv2Include",
    '-fno-exceptions', '-fno-rtti', '-fno-asynchronous-unwind-tables',
    '-ffunction-sections', '-fdata-sections',
    '-DUNICODE', '-D_UNICODE',
    # Blake targets Windows 10/11; without this the MSYS2 headers hide GetDpiForWindow and friends.
    '-D_WIN32_WINNT=0x0A00', '-DWINVER=0x0A00',
    '-Wall', '-Wextra', '-Wno-unused-parameter'
)
$ldFlags = @('-static', '-Wl,--gc-sections', '-Wl,--nxcompat', '-Wl,--dynamicbase', '-Wl,--high-entropy-va')
$outExe = Join-Path $binDir 'Blake.exe'
if ($Debug) {
    $cxxFlags += @('-DLB_DEBUG', '-g')
} else {
    $cxxFlags += @('-s')
}

$libs = @(
    '-lole32', '-loleaut32', '-lstrmiids', '-luuid', '-lshlwapi', '-lurlmon',
    '-lwinhttp', '-lcrypt32', '-lws2_32', '-lbcrypt', '-lcomdlg32',
    '-luser32', '-lgdi32', '-lcomctl32', '-lpsapi',
    '-ladvapi32', '-lshell32', '-ldwmapi', '-lwindowscodecs', '-lversion', '-lwinmm',
    # Background music: Media Foundation decoders + WASAPI renderer (audio_engine.cpp)
    '-lmfplat', '-lmfreadwrite', '-lmfuuid', '-lmf' 
)

$gppArgs = @() + $cxxFlags + @('-o', $outExe) + $sources + @($resObj) + $ldFlags + $libs
& $gpp @gppArgs
if ($LASTEXITCODE -ne 0) { throw 'Compilation failed' }

# Rust cores: Shields (shieldscore.dll) and wallpaper engine (wallscore.dll).
$shieldDll = Build-RustCore 'shieldscore' (Join-Path $repo 'shieldscore') 'shieldscore.dll'
if ($shieldDll) { Copy-Item $shieldDll (Join-Path $binDir 'shieldscore.dll') -Force }

$wallDll = Build-RustCore 'wallscore' (Join-Path $repo 'wallscore') 'wallscore.dll'
if ($wallDll) { Copy-Item $wallDll (Join-Path $binDir 'wallscore.dll') -Force }

# MinGW runtime DLLs needed by shieldscore.dll.
$rustBinCandidates = @()
$rustc = Join-Path $env:USERPROFILE '.cargo\bin\rustc.exe'
if (Test-Path $rustc) {
    $prevEap = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    $sysroot = & $rustc '+stable-x86_64-pc-windows-gnu' --print sysroot 2>$null
    $ErrorActionPreference = $prevEap
    if ($LASTEXITCODE -eq 0 -and $sysroot) {
        $rustBinCandidates += (Join-Path $sysroot 'lib\rustlib\x86_64-pc-windows-gnu\bin')
    }
}
$rustBinCandidates += (Join-Path $env:USERPROFILE '.rustup\toolchains\stable-x86_64-pc-windows-gnu\lib\rustlib\x86_64-pc-windows-gnu\bin')
$rustBinCandidates += (Join-Path $kit 'bin')
foreach ($dll in @('libwinpthread-1.dll', 'libgcc_s_seh-1.dll')) {
    $copied = $false
    foreach ($dir in $rustBinCandidates) {
        $src = Join-Path $dir $dll
        if ($dir -and (Test-Path $src)) {
            Copy-Item $src (Join-Path $binDir $dll) -Force
            $copied = $true
            break
        }
    }
    if (-not $copied -and -not (Test-Path (Join-Path $binDir $dll))) {
        Write-Warning "$dll not found; shieldscore.dll may fail to load."
    }
}

# Runtime data files placed next to the executable.
$catSrc = Join-Path $root 'assets\shield_catalog.json'
if (Test-Path $catSrc) {
    Copy-Item $catSrc (Join-Path $binDir 'catalog.json') -Force
} else {
    Write-Warning "Shields catalog not found at $catSrc"
}
$resCandidates = @(
    (Join-Path $root 'assets\resources.json'),
    (Join-Path $repo '..\reference\adblock-resources\dist\resources.json'),
    (Join-Path $repo 'reference\adblock-resources\dist\resources.json')
)
$resCopied = $false
foreach ($resSrc in $resCandidates) {
    if (Test-Path $resSrc) {
        Copy-Item $resSrc (Join-Path $binDir 'resources.json') -Force
        $resCopied = $true
        break
    }
}
if (-not $resCopied) { Write-Warning 'Shields resources.json not found; redirect and cosmetic resources will be limited.' }

$wallpaper = Join-Path $root 'assets\umbra_cavern_knight.jpg'
if (Test-Path $wallpaper) { Copy-Item $wallpaper (Join-Path $binDir 'umbra_cavern_knight.jpg') -Force }

$item = Get-Item $outExe
$kb = [math]::Round($item.Length / 1KB, 1)
$sha = (Get-FileHash $outExe -Algorithm SHA256).Hash
Write-Host ("Built {0} ({1} KB) [{2}]" -f $item.FullName, $kb, $(if ($Debug) { 'debug logging on' } else { 'release' }))
Write-Host "SHA256 $sha"
