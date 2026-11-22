$ErrorActionPreference = 'Stop'

$faustDir = if ($env:FAUST_INSTALL_DIR) { $env:FAUST_INSTALL_DIR } else { Join-Path $env:LOCALAPPDATA "Faust" }
$faustExe = Join-Path $faustDir "bin\faust.exe"
$url = "https://github.com/grame-cncm/faust/releases/download/2.88.0/Faust-2.88.0-win64.exe"
$installer = Join-Path $env:TEMP "Faust-2.88.0-win64.exe"

if (Test-Path $faustExe) {
    Write-Output "Faust already installed at $faustExe"
    & $faustExe --version
    exit 0
}

Write-Output "Downloading Faust 2.88.0 Windows x64 from $url..."
Invoke-WebRequest -Uri $url -OutFile $installer -UseBasicParsing

Write-Output "Installing silently into $faustDir..."
$proc = Start-Process -FilePath $installer -ArgumentList "/S", "/D=$faustDir" -Wait -PassThru
if ($proc.ExitCode -ne 0) {
    throw "Faust installer failed with exit code $($proc.ExitCode)"
}

if (-not (Test-Path $faustExe)) {
    throw "Faust installation completed, but $faustExe was not found."
}

& $faustExe --version
