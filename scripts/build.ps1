#Requires -Version 5.1
$ErrorActionPreference = "Stop"

$Root = Split-Path -Parent $PSScriptRoot
Set-Location $Root

function Find-CMake {
	if (Get-Command cmake -ErrorAction SilentlyContinue) {
		return "cmake"
	}

	$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
	if (Test-Path $vswhere) {
		$vsPath = & $vswhere -latest -products * -requires Microsoft.Component.MSBuild -property installationPath
		if ($vsPath) {
			$cmake = Join-Path $vsPath "Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
			if (Test-Path $cmake) {
				return $cmake
			}
		}
	}

	throw "CMake not found. Install CMake or Visual Studio with the 'Desktop development with C++' workload."
}

function Invoke-CMake {
	param(
		[string]$Cmake,
		[string[]]$CMakeArgs
	)

	& $Cmake @CMakeArgs
	if ($LASTEXITCODE -ne 0) {
		throw "CMake failed: $Cmake $($CMakeArgs -join ' ')"
	}
}

function Clear-BuildDirectory {
	param([string]$BuildDir)

	if (-not (Test-Path $BuildDir)) {
		return
	}

	try {
		Remove-Item -Recurse -Force $BuildDir
	}
	catch {
		Write-Host "Could not remove $BuildDir; stopping running esqp processes and retrying..."
		Get-Process esqp -ErrorAction SilentlyContinue | Stop-Process -Force
		Start-Sleep -Seconds 1
		Remove-Item -Recurse -Force $BuildDir
	}
}

function Try-ConfigurePreset {
	param(
		[string]$Cmake,
		[string]$PresetName
	)

	try {
		Invoke-CMake $Cmake @("--preset", $PresetName)
		return $true
	}
	catch {
		Write-Host "Preset '$PresetName' unavailable: $($_.Exception.Message)"
		return $false
	}
}

$Cmake = Find-CMake
Write-Host "Using CMake: $Cmake"

$ExePath = $null
$Preset = $env:ESQP_CMAKE_PRESET

if ($Preset) {
	Write-Host "Preset: $Preset"
	Invoke-CMake $Cmake @("--preset", $Preset)
	if ($Preset -match "^vs20") {
		Invoke-CMake $Cmake @("--build", "--preset", "$Preset-release")
		$ExePath = "build\Release\esqp.exe"
	}
	else {
		Invoke-CMake $Cmake @("--build", "--preset", $Preset)
		$ExePath = "build\esqp.exe"
	}
}
else {
	$Configured = $false
	foreach ($Candidate in @("vs2026", "vs2022")) {
		Write-Host "Trying CMake preset: $Candidate"
		Clear-BuildDirectory "build"
		if (Try-ConfigurePreset $Cmake $Candidate) {
			Invoke-CMake $Cmake @("--build", "--preset", "$Candidate-release")
			$ExePath = "build\Release\esqp.exe"
			$Configured = $true
			break
		}
	}

	if (-not $Configured) {
		Write-Host "No VS preset worked; using the latest installed Visual Studio generator."
		Clear-BuildDirectory "build"
		Invoke-CMake $Cmake @("-S", ".", "-B", "build", "-A", "x64")
		Invoke-CMake $Cmake @("--build", "build", "--config", "Release")
		$ExePath = "build\Release\esqp.exe"
	}
}

if (-not $ExePath -or -not (Test-Path $ExePath)) {
	throw "Build did not produce an executable at $ExePath"
}

Write-Host ""
Write-Host "Built: $ExePath"

Write-Host ""
Write-Host "Running unit tests..."
$TestExe = Join-Path (Split-Path $ExePath) "esqp_tests.exe"
if (Test-Path $TestExe) {
	& $TestExe
	if ($LASTEXITCODE -ne 0) {
		throw "Unit tests failed."
	}
}
else {
	Write-Host "esqp_tests.exe not found; run cmake with ESQP_BUILD_TESTS=ON."
}

Write-Host ""
Write-Host "Running smoke tests..."
& (Join-Path $Root "scripts\smoke_test.ps1") -ExePath $ExePath
