# Elevated System-Wide VST3 & CLAP Installer for Stoneridge Vibreit v2.0.0
# Run from an Administrator PowerShell prompt:
#   powershell -ExecutionPolicy Bypass -File scripts\install_system_plugins.ps1

$ErrorActionPreference = "Stop"
$root = Split-Path -Parent $PSScriptRoot
$vst3Bundle = "$root\build\Release\vst3\VibreitVST3.vst3"
$vst3Dll    = "$root\build\Release\VibreitVST3.vst3"
$clapFile   = "$root\build\Release\Vibreit.clap"

$sysVst3 = "C:\Program Files\Common Files\VST3"
$sysClap = "C:\Program Files\Common Files\CLAP"

New-Item -ItemType Directory -Force -Path $sysVst3, $sysClap | Out-Null

if (Test-Path $vst3Bundle) {
    Copy-Item -Path $vst3Bundle -Destination "$sysVst3\Vibreit.vst3" -Recurse -Force
    Write-Host "Installed VST3 bundle -> $sysVst3\Vibreit.vst3"
} elseif (Test-Path $vst3Dll) {
    Copy-Item -Path $vst3Dll -Destination "$sysVst3\Vibreit.vst3" -Force
    Write-Host "Installed VST3 binary -> $sysVst3\Vibreit.vst3"
}

if (Test-Path $clapFile) {
    Copy-Item -Path $clapFile -Destination "$sysClap\Vibreit.clap" -Force
    Write-Host "Installed CLAP binary -> $sysClap\Vibreit.clap"
}
