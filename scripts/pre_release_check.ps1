#Requires -Version 5.1
$ErrorActionPreference = "Stop"

$Root = Split-Path -Parent $PSScriptRoot
Set-Location $Root

$Failures = @()

function Add-Failure {
	param([string]$Message)
	$script:Failures += $Message
	Write-Host "[FAIL] $Message" -ForegroundColor Red
}

function Add-Pass {
	param([string]$Message)
	Write-Host "[PASS] $Message" -ForegroundColor Green
}

Write-Host "ESQP pre-release check"
Write-Host "======================"
Write-Host ""

# 1. Project naming (EQSP is a common typo)
if ((Split-Path -Leaf $Root) -eq "EQSP") {
	Add-Failure "Root folder is named 'EQSP'; rename to 'ESQP' before publishing."
}
else {
	Add-Pass "Root folder name is not the common EQSP typo."
}

# 2. No EQSP typo in project files (except intentional naming warnings)
$ScanFiles = Get-ChildItem -Recurse -File -Include *.md,*.c,*.h,*.yml,*.json,*.txt,*.ps1,*.sh |
	Where-Object { $_.FullName -notmatch '\\build\\|\\dist\\|\\.git\\' }

$EqspTypoFound = $false
foreach ($File in $ScanFiles) {
	$Hits = Select-String -Path $File.FullName -Pattern "EQSP" -SimpleMatch -ErrorAction SilentlyContinue
	foreach ($Hit in $Hits) {
		if ($Hit.Line -match "rename|命名|Naming|typo|混淆|common typo|EQSP typo") {
			continue
		}
		Add-Failure "EQSP typo in $($Hit.Path):$($Hit.LineNumber) — use ESQP"
		$EqspTypoFound = $true
	}
}
if (-not $EqspTypoFound) {
	Add-Pass "No stray EQSP typo in project files."
}

# 3. Student data uses placeholders only
$StudentLines = Get-Content "data\students.txt" | Where-Object {
	$_ -notmatch '^\s*#' -and $_ -match '\S'
}
$BadStudents = $StudentLines | Where-Object { $_ -notmatch '^同学\d+\|\d+$' }
if ($BadStudents) {
	Add-Failure "data/students.txt contains non-placeholder entries: $($BadStudents -join '; ')"
}
else {
	Add-Pass "data/students.txt uses placeholder names (同学N)."
}

# 4. No obvious PII patterns in data/
$DataFiles = Get-ChildItem "data" -File
$PiiPatterns = @(
	'\b1[3-9]\d{9}\b',
	'[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}',
	'学号',
	'身份证'
)
foreach ($File in $DataFiles) {
	$Content = Get-Content $File.FullName -Raw
	foreach ($Pattern in $PiiPatterns) {
		if ($Content -match $Pattern) {
			Add-Failure "Possible PII pattern '$Pattern' in $($File.Name)"
		}
	}
}
if ($Failures.Count -eq 0 -or ($Failures | Where-Object { $_ -like "Possible PII*" }).Count -eq 0) {
	Add-Pass "No obvious PII patterns in data/ files."
}

# 5. dist/ should not be committed
if (Test-Path ".git") {
	$TrackedDist = git ls-files dist 2>$null
	if ($TrackedDist) {
		Add-Failure "dist/ is tracked by git; remove from index before release."
	}
	else {
		Add-Pass "dist/ is not tracked by git."
	}
}

# 6. Build + tests
Write-Host ""
Write-Host "Running build and tests..."
try {
	& (Join-Path $Root "scripts\build.ps1")
	Add-Pass "Build, unit tests, and smoke tests succeeded."
}
catch {
	Add-Failure "Build or tests failed: $($_.Exception.Message)"
}

Write-Host ""
if ($Failures.Count -gt 0) {
	Write-Host "Pre-release check FAILED ($($Failures.Count) issue(s)):" -ForegroundColor Red
	$Failures | ForEach-Object { Write-Host "  - $_" }
	exit 1
}

Write-Host "Pre-release check passed." -ForegroundColor Green
exit 0
