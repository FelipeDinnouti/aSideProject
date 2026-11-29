# A Side Game

I'm doing this as a time burner when I don't feel like studying or doing anything else. This is one of my handcrafted projects, on which I do not use or strongly limit the use of agentic coding and AI in general. In this case, I am not using AI to write any code, only asking it for explanations and directions when I need to, as a method to learn cpp. 

Built with **Raylib 5.0** and **C++20**.

## Quick Start

```bash
cmake --preset default     # configure once (Ninja, Release)
ninja -C build             # build
./build/game
```

## Daily Loop

Ninja is the generator everywhere. Configure once, then only ever build.

```bash
ninja -C build                              # build the game
ninja -C build game_test && ./build/game_test   # build + run tests
ninja -C build-debug                        # debug config (after: cmake --preset debug)
```

`ninja -C build` and `cmake --build --preset default` are the same thing; the
former is shorter, the latter is what the scripts use.

| Command | What it gives you |
|---------|-------------------|
| `ninja -C build -k 0` | Keep going after errors — see every broken file in one pass |
| `ninja -C build -v` | Full compiler command line per step (check `-Wall`, `-std`, include dirs) |
| `ninja -C build -t targets all` | List every buildable target |
| `ninja -C build -d explain` | Why a target rebuilt |
| `ninja -C build -t clean` | Remove build outputs, keep the cache |
| `ninja -C build -j2` | Limit parallelism for readable error output |

Rules of thumb:

- **Configure only when `CMakeLists.txt` or a preset changes.** Everything else is a build.
- **Never reuse a build directory across generators.** Add a preset with a new
  `binaryDir` instead; a `CMakeCache.txt` is locked to the generator that wrote it.
- **Reset with `rm -rf build`.** Local CMake is 3.22, which has no `cmake --fresh` (3.24+).
- **`game_test` builds independently of `game`**, so tests stay runnable while game
  code is mid-refactor and doesn't compile.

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
