# Project State

> Last updated: 2026-07-27

## Version

- **Current**: `0.0.0`
- **Latest tag**: `v0.0.0`

## Build Status

| Platform | Status | Notes |
|----------|--------|-------|
| Linux (desktop) | ✅ Builds + runs | GCC/C++17, raylib 5.0 |
| Android (APK) | ⏳ Not verified | NDK toolchain configured |
| Windows (cross) | ⏳ Not verified | MinGW toolchain configured |
| WASM | ⏳ Not verified | Emscripten toolchain configured |

## Tests

- **Framework**: doctest (header-only, fetched by CMake)
- **Run**: `./build/game_test`

## Known Issues

- None yet.

## Active Decisions

| Decision | Rationale |
|----------|-----------|
| FetchContent for raylib | Zero system dependency; version pinned in CMake |
| Object library pattern | Shared sources compiled once for both game + test targets |
| Platform abstraction in core/ | InitPlatform isolates raylib init for testability |
