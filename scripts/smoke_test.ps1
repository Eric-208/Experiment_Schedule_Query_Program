#Requires -Version 5.1
param(
	[string]$ExePath = ""
)

$ErrorActionPreference = "Stop"
$Root = Split-Path -Parent $PSScriptRoot

if ([string]::IsNullOrWhiteSpace($ExePath)) {
	$Candidates = @(
		(Join-Path $Root "build\Release\esqp.exe"),
		(Join-Path $Root "x64\Release\esqp.exe"),
		(Join-Path $Root "build\esqp.exe")
	)
	foreach ($Candidate in $Candidates) {
		if (Test-Path $Candidate) {
			$ExePath = $Candidate
			break
		}
	}
}

if (-not (Test-Path $ExePath)) {
	throw "esqp executable not found. Build first or pass -ExePath."
}

Write-Host "Smoke testing: $ExePath"

function Invoke-Smoke {
	param(
		[string]$Name,
		[string]$InputText,
		[int]$ExpectedExitCode = 0,
		[string]$MustContain = ""
	)

	$PreviousErrorAction = $ErrorActionPreference
	$ErrorActionPreference = "Continue"

	if ($InputText -notmatch "`r?`n$") {
		$InputText = $InputText + [Environment]::NewLine
	}

	$Output = $InputText | & $ExePath 2>&1 | Out-String
	$ExitCode = $LASTEXITCODE

	$ErrorActionPreference = $PreviousErrorAction

	if ($ExitCode -ne $ExpectedExitCode) {
		throw "[$Name] expected exit code $ExpectedExitCode, got $ExitCode"
	}

	if ($MustContain -ne "" -and $Output -notlike "*$MustContain*") {
		throw "[$Name] expected output to contain: $MustContain"
	}

	if ($Output.Length -lt 200) {
		throw "[$Name] output too short to be a successful schedule lookup"
	}

	Write-Host "  [PASS] $Name"
}

& $ExePath --version | Out-Null
if ($LASTEXITCODE -ne 0) {
	throw "[--version] failed"
}
Write-Host "  [PASS] --version"

Invoke-Smoke -Name "exit with 0" -InputText "0"
Invoke-Smoke -Name "group lookup" -InputText ("1" + [Environment]::NewLine + "0") -MustContain "Experiment Schedule Query Program"
Invoke-Smoke -Name "another group lookup" -InputText ("10" + [Environment]::NewLine + "0") -MustContain "Experiment Schedule Query Program"

Write-Host "Smoke tests passed."
