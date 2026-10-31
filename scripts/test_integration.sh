#!/bin/bash
# ============================================================================
# ProjectBootstrap Integration Test Runner
# ============================================================================
# Example runner that sources test_helpers.sh and exercises basic flow.
# Usage:
#   ./scripts/test_integration.sh [build_dir]
# ============================================================================
set -euo pipefail

cd "$(dirname "$0")/.."
source scripts/test_helpers.sh

BUILD_DIR="${1:-build}"

test_init

if [ ! -f "$BUILD_DIR/game" ]; then
    echo "Building $BUILD_DIR ..."
    cmake -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE=Release -G "Unix Makefiles" 2>/dev/null
    cmake --build "$BUILD_DIR" --parallel 2>/dev/null
fi

echo "=== Test: Launch and verify window appears ==="
app_start "$BUILD_DIR/game"
sleep 2

app_assert_no_crash && TEST_PASS=$((TEST_PASS+1)) || TEST_FAIL=$((TEST_FAIL+1))

app_stop

test_report
test_cleanup
