#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"

PRESET="${ESQP_CMAKE_PRESET:-default}"

if ! command -v cmake >/dev/null 2>&1; then
	echo "Error: cmake not found. Install build-essential / CMake." >&2
	exit 1
fi

echo "Preset: $PRESET"
cmake --preset "$PRESET"
cmake --build --preset "$PRESET"

EXE_PATH="$ROOT/build/esqp"
if [[ ! -x "$EXE_PATH" ]]; then
	EXE_PATH="$ROOT/build/Release/esqp"
fi

if [[ ! -x "$EXE_PATH" ]]; then
	echo "Error: esqp executable not found after build." >&2
	exit 1
fi

echo ""
echo "Built: $EXE_PATH"

echo ""
echo "Running unit tests..."
if [[ -x "$ROOT/build/esqp_tests" ]]; then
	"$ROOT/build/esqp_tests"
elif [[ -x "$ROOT/build/Release/esqp_tests.exe" ]]; then
	"$ROOT/build/Release/esqp_tests.exe"
else
	echo "esqp_tests not found; run cmake with ESQP_BUILD_TESTS=ON."
fi

echo ""
echo "Running smoke tests..."
bash "$ROOT/scripts/smoke_test.sh" "$EXE_PATH"
