#!/bin/bash
# Build ProjectBootstrap for Linux Desktop (Release or Debug)
#
# Usage: ./scripts/build-linux.sh [--debug] [--clean] [--test]
#
#   --debug    Build Debug configuration (default: Release)
#   --clean    Delete build directory before reconfiguring
#   --test     Run tests after build (Release only)
set -e

BUILD_TYPE="Release"
BUILD_DIR="build"
CLEAN=false
RUN_TESTS=false

while [ $# -gt 0 ]; do
    case "$1" in
        --debug)   BUILD_TYPE="Debug"; BUILD_DIR="build-debug"; shift ;;
        --clean)   CLEAN=true; shift ;;
        --test)    RUN_TESTS=true; shift ;;
        --help|-h) head -15 "$0"; exit 0 ;;
        *)         echo "Unknown option: $1"; exit 1 ;;
    esac
done

PRESET="default"
[ "$BUILD_TYPE" = "Debug" ] && PRESET="debug"

echo "=== Configuring for ${BUILD_TYPE} ==="
if $CLEAN; then
    echo "Removing ${BUILD_DIR}/"
    rm -rf "$BUILD_DIR"
fi

cmake --preset "$PRESET" > /dev/null && echo "Config OK" || { echo "Config FAILED"; exit 1; }

echo "=== Building ==="
cmake --build --preset "$PRESET"

echo "=== Build complete: ${BUILD_DIR}/game ==="

if $RUN_TESTS; then
    echo "=== Running tests ==="
    "./${BUILD_DIR}/game_test"
    echo "=== Tests OK ==="
fi
