#!/bin/bash
# Build ProjectBootstrap for WebAssembly via Emscripten SDK
#
# Usage: ./scripts/build-wasm.sh
#
# Requirements:
#   EMSDK -- path to Emscripten SDK (default: $HOME/emsdk)
#   ninja -- build system (sudo apt install ninja-build)
#
# Before running:
#   cd emsdk && ./emsdk install latest && ./emsdk activate latest
#   source ./emsdk_env.sh
set -e

EMSDK="${EMSDK:-$HOME/emsdk}"
BUILD_DIR="build-wasm"

if [ ! -f "$EMSDK/upstream/emscripten/cmake/Modules/Platform/Emscripten.cmake" ]; then
    echo "Error: Emscripten SDK not found at $EMSDK"
    echo "Set EMSDK environment variable or install from https://emscripten.org"
    exit 1
fi

echo "=== Configuring WASM build ==="
cmake -B "$BUILD_DIR" \
    -DCMAKE_TOOLCHAIN_FILE="$EMSDK/upstream/emscripten/cmake/Modules/Platform/Emscripten.cmake" \
    -DCMAKE_BUILD_TYPE=Release \
    -G "Ninja"

echo "=== Building ==="
cmake --build "$BUILD_DIR" --parallel

echo "=== Output ==="
ls -lh "$BUILD_DIR"/game.html "$BUILD_DIR"/game.js "$BUILD_DIR"/game.wasm "$BUILD_DIR"/game.data 2>/dev/null
echo ""
echo "Serve with: python3 -m http.server 8080 -d $BUILD_DIR"
