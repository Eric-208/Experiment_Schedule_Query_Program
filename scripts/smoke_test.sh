#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
EXE_PATH="${1:-}"

if [[ -z "$EXE_PATH" ]]; then
	for candidate in \
		"$ROOT/build/esqp" \
		"$ROOT/build/Release/esqp.exe" \
		"$ROOT/build/Release/esqp"
	do
		if [[ -x "$candidate" ]]; then
			EXE_PATH="$candidate"
			break
		fi
	done
fi

if [[ -z "$EXE_PATH" || ! -x "$EXE_PATH" ]]; then
	echo "Error: esqp executable not found. Build first or pass the path." >&2
	exit 1
fi

echo "Smoke testing: $EXE_PATH"

run_smoke() {
	local name="$1"
	local input="$2"
	local must_contain="${3:-}"

	local output
	output="$(printf '%s' "$input" | "$EXE_PATH" 2>&1 || true)"

	if [[ -n "$must_contain" && "$output" != *"$must_contain"* ]]; then
		echo "[FAIL] $name: output did not contain: $must_contain" >&2
		exit 1
	fi

	if [[ ${#output} -lt 200 ]]; then
		echo "[FAIL] $name: output too short to be a successful schedule lookup" >&2
		exit 1
	fi

	echo "  [PASS] $name"
}

"$EXE_PATH" --version >/dev/null
echo "  [PASS] --version"

printf '0\n' | "$EXE_PATH" >/dev/null
echo "  [PASS] exit with 0"

run_smoke "group lookup" $'1\n0' "Experiment Schedule Query Program"
run_smoke "another group lookup" $'10\n0' "Experiment Schedule Query Program"

echo "Smoke tests passed."
