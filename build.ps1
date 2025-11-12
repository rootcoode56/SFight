# Shadow Fight Build Script
# This script automates the build process for Windows

param(
    [string]$Config = "Release",
    [switch]$Clean,
    [switch]$Run,
    [string]$VcpkgToolchain = ""
)

$ErrorActionPreference = "Stop"

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Shadow Fight Build Script" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan

$ProjectDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$BuildDir = Join-Path $ProjectDir "build"

# Clean build directory if requested
if ($Clean -and (Test-Path $BuildDir)) {
    Write-Host "Cleaning build directory..." -ForegroundColor Yellow
    Remove-Item -Recurse -Force $BuildDir
}

# Create build directory
if (-not (Test-Path $BuildDir)) {
    Write-Host "Creating build directory..." -ForegroundColor Green
    New-Item -ItemType Directory -Path $BuildDir | Out-Null
}

# Configure CMake
Write-Host "`nConfiguring CMake..." -ForegroundColor Green
Set-Location $BuildDir

$CmakeArgs = @("..")

if ($VcpkgToolchain -ne "") {
    Write-Host "Using vcpkg toolchain: $VcpkgToolchain" -ForegroundColor Cyan
    $CmakeArgs += "-DCMAKE_TOOLCHAIN_FILE=$VcpkgToolchain"
} elseif ($env:VCPKG_ROOT) {
    $ToolchainPath = Join-Path $env:VCPKG_ROOT "scripts\buildsystems\vcpkg.cmake"
    if (Test-Path $ToolchainPath) {
        Write-Host "Found vcpkg toolchain at: $ToolchainPath" -ForegroundColor Cyan
        $CmakeArgs += "-DCMAKE_TOOLCHAIN_FILE=$ToolchainPath"
    }
}

& cmake @CmakeArgs

if ($LASTEXITCODE -ne 0) {
    Write-Host "`nCMake configuration failed!" -ForegroundColor Red
    Write-Host "Make sure SFML is installed and CMake can find it." -ForegroundColor Yellow
    Write-Host "`nTry installing SFML with vcpkg:" -ForegroundColor Yellow
    Write-Host "  vcpkg install sfml:x64-windows" -ForegroundColor White
    exit 1
}

# Build
Write-Host "`nBuilding ($Config)..." -ForegroundColor Green
& cmake --build . --config $Config

if ($LASTEXITCODE -ne 0) {
    Write-Host "`nBuild failed!" -ForegroundColor Red
    exit 1
}

Write-Host "`nBuild successful!" -ForegroundColor Green

# Run if requested
if ($Run) {
    $ExePath = Join-Path $BuildDir "$Config\ShadowFight.exe"
    if (Test-Path $ExePath) {
        Write-Host "`nRunning Shadow Fight..." -ForegroundColor Cyan
        Write-Host "========================================`n" -ForegroundColor Cyan
        & $ExePath
    } else {
        Write-Host "`nExecutable not found at: $ExePath" -ForegroundColor Red
    }
}

Set-Location $ProjectDir

Write-Host "`nDone! Executable location:" -ForegroundColor Green
Write-Host "  $BuildDir\$Config\ShadowFight.exe" -ForegroundColor White
Write-Host "`nTo run the game:" -ForegroundColor Cyan
Write-Host "  cd build\$Config" -ForegroundColor White
Write-Host "  .\ShadowFight.exe" -ForegroundColor White
Write-Host "`nOr use:" -ForegroundColor Cyan
Write-Host "  .\build.ps1 -Run" -ForegroundColor White
