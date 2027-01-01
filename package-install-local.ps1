[CmdletBinding()]
param(
    [switch]$Installer,   # install the generated NSIS setup instead of the developer install path
    [switch]$NoInstall,   # build and package only
    [switch]$NoPause      # do not wait for Enter at the end (for automation)
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

$root = Split-Path -Parent $MyInvocation.MyCommand.Path
Set-Location -LiteralPath $root
$buildDir = Join-Path $root 'build'
New-Item -ItemType Directory -Force -Path $buildDir | Out-Null
$buildLog = Join-Path $buildDir 'package-install-build.log'
$packageLog = Join-Path $buildDir 'package-install-nsis.log'
$installLog = Join-Path $buildDir 'package-install-install.log'

function Fail([string]$message) {
    Write-Host ''
    Write-Host "[FAIL] $message" -ForegroundColor Red
    if (-not $NoPause) { Read-Host 'Press Enter to close' | Out-Null }
    exit 1
}

function Show-LogTail([string]$path, [int]$lines = 30) {
    if (Test-Path -LiteralPath $path) {
        Write-Host "--- tail of $path ---"
        Get-Content -LiteralPath $path -Tail $lines | ForEach-Object { Write-Host $_ }
    }
}

function Find-Tool([string]$name, [string[]]$candidates) {
    $cmd = Get-Command $name -ErrorAction SilentlyContinue | Select-Object -First 1
    if ($cmd -and $cmd.Source) { return $cmd.Source }
    foreach ($candidate in $candidates) {
        if ($candidate -and (Test-Path -LiteralPath $candidate -PathType Leaf)) { return $candidate }
    }
    return $null
}

$watch = [System.Diagnostics.Stopwatch]::StartNew()

# --- locate Visual Studio, CMake and Ninja -------------------------------------------------------
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
if (-not (Test-Path -LiteralPath $vswhere -PathType Leaf)) {
    Fail 'Visual Studio Installer (vswhere.exe) not found. Install Visual Studio 2022 Build Tools with the C++ workload.'
}
$vsRoot = (& $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath 2>$null | Select-Object -First 1)
if ($vsRoot) { $vsRoot = $vsRoot.Trim() }
if (-not $vsRoot -or -not (Test-Path -LiteralPath $vsRoot -PathType Container)) {
    $fallback = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\2022\BuildTools'
    if (Test-Path -LiteralPath $fallback -PathType Container) { $vsRoot = $fallback }
}
if (-not $vsRoot -or -not (Test-Path -LiteralPath $vsRoot -PathType Container)) {
    Fail 'Visual Studio C++ Build Tools not found. Install the Desktop development with C++ workload.'
}

$cmakeCandidates = @(
    (Join-Path $vsRoot 'Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe')
)
$ninjaCandidates = @(
    (Join-Path $vsRoot 'Common7\IDE\CommonExtensions\Microsoft\CMake\Ninja\ninja.exe')
)
foreach ($base in @(${env:ProgramFiles}, ${env:ProgramFiles(x86)}, 'D:\Program Files')) {
    if ($base -and (Test-Path -LiteralPath $base -PathType Container)) {
        $clionDirs = Get-ChildItem -LiteralPath $base -Directory -Filter 'CLion*' -ErrorAction SilentlyContinue
        foreach ($clion in $clionDirs) {
            $cmakeCandidates += Join-Path $clion.FullName 'bin\cmake\win\x64\bin\cmake.exe'
            $ninjaCandidates += Join-Path $clion.FullName 'bin\ninja\win\x64\ninja.exe'
        }
    }
}
$cmake = Find-Tool 'cmake.exe' $cmakeCandidates
$ninja = Find-Tool 'ninja.exe' $ninjaCandidates
if (-not $cmake) { Fail 'cmake.exe not found. Install CMake 3.20+ or the Visual Studio CMake tools component.' }
if (-not $ninja) { Fail 'ninja.exe not found. Install Ninja or the Visual Studio CMake tools component.' }
$env:Path = (Split-Path -Parent $cmake) + ';' + (Split-Path -Parent $ninja) + ';' + $env:Path

$makensis = Find-Tool 'makensis.exe' @(
    (Join-Path ${env:ProgramFiles(x86)} 'NSIS\makensis.exe'),
    (Join-Path ${env:ProgramFiles} 'NSIS\makensis.exe'),
    (Join-Path $env:USERPROFILE 'scoop\apps\nsis\current\makensis.exe')
)
if (-not $makensis) { Fail 'makensis.exe not found. Install NSIS 3 (winget install --id NSIS.NSIS -e).' }

Write-Host "Visual Studio : $vsRoot"
Write-Host "CMake         : $cmake"
Write-Host "Ninja         : $ninja"
Write-Host "NSIS          : $makensis"
Write-Host ''

# --- 1. build Release ----------------------------------------------------------------------------
Write-Host '[1/4] Building Release...'
$buildCmd = Join-Path $root 'build.cmd'
& cmd.exe /d /c "`"$buildCmd`" > `"$buildLog`" 2>&1"
if ($LASTEXITCODE -ne 0) {
    Show-LogTail $buildLog
    Fail "Build failed (exit $LASTEXITCODE). Full log: $buildLog"
}
$binDir = Join-Path $root 'build\bin\Release'
foreach ($file in @('STLPreview.dll', 'stlprev-setup.exe', 'stlprev-test.exe')) {
    if (-not (Test-Path -LiteralPath (Join-Path $binDir $file) -PathType Leaf)) {
        Fail "Build finished but $file is missing from $binDir"
    }
}
Write-Host "      OK (binaries in $binDir)"

# --- 2. package the NSIS installer ---------------------------------------------------------------
Write-Host '[2/4] Packaging installer (NSIS)...'
$nsiPath = Join-Path $root 'installer\STLPreview.nsi'
$nsiText = Get-Content -LiteralPath $nsiPath -Raw
if ($nsiText -notmatch '!define\s+APP_VERSION\s+"([^"]+)"') { Fail "APP_VERSION not found in $nsiPath" }
$appVersion = $Matches[1]
$distDir = Join-Path $root 'dist'
New-Item -ItemType Directory -Force -Path $distDir | Out-Null
& $makensis /V2 "/DSOURCE_DIR=$binDir" "/DOUT_DIR=$distDir" $nsiPath *> $packageLog
if ($LASTEXITCODE -ne 0) {
    Show-LogTail $packageLog
    Fail "NSIS packaging failed (exit $LASTEXITCODE). Full log: $packageLog"
}
$installerPath = Join-Path $distDir "SquarePeek-Setup-$appVersion.exe"
if (-not (Test-Path -LiteralPath $installerPath -PathType Leaf)) {
    Fail "Installer was not created: $installerPath"
}
Write-Host "      OK ($installerPath)"

# --- 3. install locally --------------------------------------------------------------------------
if ($NoInstall) {
    Write-Host '[3/4] Skipped install (-NoInstall)'
    Write-Host '[4/4] Skipped verification (-NoInstall)'
} else {
    $useInstaller = [bool]$Installer
    if ($useInstaller) {
        Write-Host '[3/4] Installing the packaged installer silently (UAC may prompt)...'
        try {
            $elevatedArgs = '/d /c ""' + $installerPath + '" /S"'
            $proc = Start-Process -FilePath $env:ComSpec -ArgumentList $elevatedArgs -Verb RunAs -PassThru -Wait
        } catch {
            Fail "Could not start the installer: $($_.Exception.Message)"
        }
        if ($proc.ExitCode -ne 0) { Fail "Installer failed (exit $($proc.ExitCode))" }
    } else {
        Write-Host '[3/4] Installing the build machine-wide (UAC may prompt)...'
        $installCmd = Join-Path $root 'install-machine.cmd'
        & cmd.exe /d /c "`"$installCmd`" > `"$installLog`" 2>&1"
        if ($LASTEXITCODE -ne 0) {
            Show-LogTail $installLog
            Fail "Local install failed (exit $LASTEXITCODE). Full log: $installLog"
        }
    }

    # Explorer's preview host keeps the previous DLL loaded until it restarts.
    $prevhosts = Get-Process prevhost -ErrorAction SilentlyContinue
    if ($prevhosts) {
        $prevhosts | Stop-Process -Force -ErrorAction SilentlyContinue
        Start-Sleep -Milliseconds 800
    }

    Write-Host '[4/4] Verifying installed files...'
    $installDir = Join-Path ${env:ProgramW6432} 'STLPreview'
    if (-not (Test-Path -LiteralPath $installDir -PathType Container)) {
        $installDir = 'C:\Program Files\STLPreview'
    }
    $srcHash = (Get-FileHash -LiteralPath (Join-Path $binDir 'STLPreview.dll') -Algorithm SHA256).Hash
    $dstDll = Join-Path $installDir 'STLPreview.dll'
    if (-not (Test-Path -LiteralPath $dstDll -PathType Leaf)) { Fail "Installed DLL not found: $dstDll" }
    $dstHash = (Get-FileHash -LiteralPath $dstDll -Algorithm SHA256).Hash
    if ($srcHash -ne $dstHash) { Fail "Installed DLL hash differs from the build ($dstDll)" }
    Write-Host "      OK ($dstDll)"
    Write-Host "      SHA256 $dstHash"
}

$watch.Stop()
Write-Host ''
Write-Host ("[DONE] {0:N1}s  installer: {1}" -f $watch.Elapsed.TotalSeconds, $installerPath)
Write-Host 'Select an STL/3MF file in Explorer and press Alt+P to test the preview pane.'
if (-not $NoPause) { Read-Host 'Press Enter to close' | Out-Null }
