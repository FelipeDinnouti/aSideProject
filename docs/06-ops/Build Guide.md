# Build Guide

## Build Artifacts Overview

| Platform | Build Directory | Command | Output |
|----------|----------------|---------|--------|
| Linux Desktop | `build/` | `./scripts/build-linux.sh` | `game` (executable), `game_test` |
| Linux Debug | `build-debug/` | `./scripts/build-linux.sh --debug` | `game`, `game_test` |
| Android (x86_64) | `build-android-x86_64/` | `./scripts/build-android.sh x86_64` | `libgame.so` -> APK |
| Android (arm64) | `build-android-arm64/` | `./scripts/build-android.sh arm64-v8a` | `libgame.so` -> APK |
| WebAssembly | `build-wasm/` | `./scripts/build-wasm.sh` | `game.html`, `.js`, `.wasm`, `.data` |
| Windows (cross) | `build-windows/` | `./scripts/build-windows.sh` | `game.exe` |

## Prerequisites

### Linux
```bash
sudo apt install build-essential cmake git
sudo apt install libgl1-mesa-dev libx11-dev libxcursor-dev libxi-dev pkg-config
```

### Android NDK + SDK
```bash
export ANDROID_NDK=$HOME/Android/Sdk/ndk/25.2.9519653
export ANDROID_SDK=$HOME/Android/Sdk
```

### WebAssembly (Emscripten)
```bash
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk && ./emsdk install latest && ./emsdk activate latest
source ./emsdk_env.sh
```

### Windows (MinGW cross-compile from Linux)
```bash
sudo apt install g++-x86-64-linux-gnu binutils-x86-64-linux-gnu
```

## Build & Run

### Quick Reference — Build Scripts

```bash
# Linux (Release)
./scripts/build-linux.sh

# Linux (Debug)
./scripts/build-linux.sh --debug

# Linux (clean reconfigure)
./scripts/build-linux.sh --clean

# Linux (build + run tests)
./scripts/build-linux.sh --test

# Android
./scripts/build-android.sh arm64-v8a

# WebAssembly
./scripts/build-wasm.sh

# Windows (cross-compile)
./scripts/build-windows.sh

# Run
./build/game
```

## Testing

```bash
./scripts/build-linux.sh --test
# or step-by-step:
./build/game_test
```

## Adding New Source Files

CMake uses explicit file lists (no GLOB_RECURSE). After adding a new `.cpp`:
1. Add the file to the corresponding source list in CMakeLists.txt
2. `./scripts/build-linux.sh --clean`
