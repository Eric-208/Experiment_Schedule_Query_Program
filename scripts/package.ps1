#Requires -Version 5.1
$ErrorActionPreference = "Stop"

$Root = Split-Path -Parent $PSScriptRoot
Set-Location $Root

$Version = "1.0.0"
$ExePath = "build\Release\esqp.exe"

if (-not (Test-Path $ExePath)) {
	$ExePath = "x64\Release\esqp.exe"
}

if (-not (Test-Path $ExePath)) {
	throw "Release binary not found. Run scripts\build.ps1 first."
}

$DistDir = Join-Path $Root "dist\ESQP-$Version-win64"
$ZipPath = Join-Path $Root "dist\ESQP-$Version-win64.zip"

if (Test-Path $DistDir) {
	Remove-Item -Recurse -Force $DistDir
}
New-Item -ItemType Directory -Path $DistDir | Out-Null

Copy-Item $ExePath (Join-Path $DistDir "esqp.exe")
Copy-Item -Recurse "data" (Join-Path $DistDir "data")
Copy-Item "README.md" $DistDir
Copy-Item "LICENSE" $DistDir

if (Test-Path $ZipPath) {
	Remove-Item -Force $ZipPath
}

Compress-Archive -Path $DistDir -DestinationPath $ZipPath
Write-Host "Created: $ZipPath"
