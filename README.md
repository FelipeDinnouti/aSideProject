# A Side Game

I'm doing this as a time burner when I don't feel like studying or doing anything else. This is one of my handcrafted projects, on which I do not use or strongly limit the use of agentic coding and AI in general 

Built with **Raylib 5.0** and **C++17**.

## Quick Start

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release -G "Unix Makefiles"
cmake --build build --parallel
./build/game
```

## Build Platforms

| Platform | Command | Output |
|----------|---------|--------|
| Linux | `cmake --preset default && cmake --build --preset default` | `build/game` |
| Linux (debug) | `cmake --preset debug && cmake --build --preset debug` | `build-debug/game` |
| Android (arm64) | `./scripts/build-android.sh arm64-v8a` | `game-arm64-v8a.apk` |
| Android (x86_64) | `./scripts/build-android.sh x86_64` | `game-x86_64.apk` |
| WebAssembly | `./scripts/build-wasm.sh` | `build-wasm/game.html` |
| Windows (cross) | `cmake --preset windows-mingw` | `build-windows/game.exe` |

## Project Structure

```
aSideProject/
├── AGENTS.md              # AI agent instructions
├── CMakeLists.txt         # Multi-platform build system
├── CMakePresets.json      # Build presets (6 platforms)
├── src/                   # Source files
│   ├── main.cpp
│   └── core/              # Platform abstraction
├── include/common/        # Application headers
├── assets/                # Game assets
├── tests/                 # Unit tests (doctest)
├── scripts/               # Build and test scripts
├── docs/                  # Documentation
├── memory/                # Agent session memory
└── cmake/                 # Toolchains and patches
```

## Documentation

All design docs, architecture, and planning are in `docs/`. Start at `docs/00-INDEX.md`.

## License

MIT
