# CMake: Using and Configuring

> How CMake organizes builds, and how to speak its language without fighting it.

## Overview

CMake is a build system generator. You write a declarative description of your
project — what files exist, what they produce, what they depend on — and CMake
generates the actual build files for your platform (Makefiles, Ninja, Visual
Studio projects, Xcode). You never invoke the compiler directly; CMake does
that for you, based on your description.

The key insight: CMake scripts are **not** a programming language in the
traditional sense. They are configuration files with some logic. Thinking of
them as "code" leads to overengineering. Thinking of them as "build recipes"
leads to clarity.

## Quick Reference (This Project)

```bash
# Release build (default)
cmake --preset default && cmake --build --preset default

# Debug build
cmake --preset debug && cmake --build --preset debug

# Clean rebuild (delete build/ and start fresh)
rm -rf build/ && cmake --preset default && cmake --build --preset default

# Build + run tests
cmake --preset default && cmake --build --preset default && ./build/game_test

# List available presets
cmake --list-presets
```

## The Model

| Part | Role |
|------|------|
| `CMakeLists.txt` | The recipe file. Lives in every directory that has source files. |
| `project()` | Names your project and sets its language (C, CXX, etc.). |
| `add_executable()` | Declares a program target — a file that runs. |
| `add_library()` | Declares a library target — a file that other targets use. |
| `target_sources()` | Lists the `.cpp` / `.c` files that belong to a target. |
| `target_link_libraries()` | Declares what a target depends on (other targets or system libs). |
| `find_package()` | Asks CMake to locate an external dependency on the system. |
| `option()` | Declares a user-facing toggle (e.g., `BUILD_TESTS`). |
| `set()` | Assigns a variable. Scope matters — more below. |
| `if()` / `endif()` | Conditional logic in CMake scripts. |
| Build directory | Where CMake puts generated files. Typically `build/`. Never edit it. |

## Project Structure

A minimal CMake project has one file:

```
my-project/
├── CMakeLists.txt
├── src/
│   └── main.cpp
└── build/          ← generated, gitignored
```

The `CMakeLists.txt` at the root is the entry point. If your project grows
subdirectories with their own sources, each gets its own `CMakeLists.txt`,
and the parent calls `add_subdirectory()` to include it.

```
my-project/
├── CMakeLists.txt          ← root
├── src/
│   ├── CMakeLists.txt      ← src targets
│   ├── main.cpp
│   └── core/
│       ├── CMakeLists.txt  ← core library targets
│       ├── Config.h
│       └── Config.cpp
└── build/
```

This tree mirrors your source tree. Each `CMakeLists.txt` only knows about
its own directory.

## Anatomy of a CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.20)
project(MyProject VERSION 1.0.0 LANGUAGES C CXX)

add_executable(game
    src/main.cpp
    src/core/Config.cpp
)

target_include_directories(game PRIVATE src/)
target_link_libraries(game PRIVATE raylib)
```

Line by line:

1. **`cmake_minimum_required`** — Tells CMake the minimum version needed.
   Always put this first. It prevents cryptic errors from old CMake versions.

2. **`project()`** — Names the project. The `LANGUAGES` field matters:
   if you compile C++ files, you **must** list `CXX`. Missing this causes
   the infamous `CMAKE_CXX_COMPILE_OBJECT not set` error.

3. **`add_executable()`** — Declares a build target that produces a
   runnable binary. The first argument is the target name, followed by
   its source files (paths relative to this `CMakeLists.txt`).

4. **`target_include_directories()`** — Tells the compiler where to find
   headers. `PRIVATE` means only this target sees them, not things that
   link against it.

5. **`target_link_libraries()`** — Declares dependencies. If `raylib` is
   a target created by `find_package`, CMake handles include paths,
   library paths, and compiler flags automatically.

## Key Concepts

### Targets Are Everything

CMake revolves around **targets**. A target is either an executable or a
library. Everything else — sources, includes, dependencies, compile flags —
is a property of a target. Think of it as:

```
target → has → sources
target → has → include dirs
target → has → link libraries
target → has → compile options
```

When you call `target_link_libraries(A PRIVATE B)`, CMake doesn't just link
`B` into `A`. It also propagates `B`'s include directories and compile
definitions to `A`. This is why modern CMake avoids manual include paths
for dependencies — linking handles it.

### Visibility: PRIVATE / PUBLIC / INTERFACE

These keywords control propagation:

| Keyword | Meaning |
|---------|---------|
| `PRIVATE` | Only this target uses it. Doesn't propagate to consumers. |
| `PUBLIC` | This target and anything linking against it use it. |
| `INTERFACE` | Only consumers use it, not this target itself. |

Rule of thumb: **use `PRIVATE` unless you have a reason not to.** If you're
building an executable, everything is `PRIVATE`. Libraries that export headers
use `PUBLIC` for include directories.

### Variables vs. Properties

CMake has two ways to store state:

- **Variables**: scoped to the directory (or function/block). Set with
  `set(VAR value)`, read with `${VAR}`. Good for local convenience.
- **Properties**: attached to targets or directories. Set with
  `set_target_properties(target PROPERTIES PROP value)`. Good for
  build behavior that should travel with the target.

For most projects, variables are sufficient. Properties matter when you're
building reusable libraries.

### find_package()

When you need an external library (raylib, SDL2, OpenGL, etc.), you ask
CMake to find it:

```cmake
find_package(raylib REQUIRED)
```

This searches system paths, CMake prefix paths, or the build directory for
a file called `raylib-config.cmake` (or `Findraylib.ccmake`). If found,
it creates an imported target you can link against. If not found, it errors
out with a message (or you can provide a custom message).

For libraries that don't ship CMake configs, you have options:

1. **FetchContent** — Downloads and builds the dependency as part of your
   project. Convenient but adds build time.
2. **find_library()** — Manual search for the `.so`/`.a` file. Lower level.
3. **Submodule + add_subdirectory()** — Vendor the source and build it yourself.
4. **vcpkg / Conan** — Package managers that provide CMake integration.

## Building

### Configure (with presets)

If the project has `CMakePresets.json`, use presets — they encode the generator,
build type, and output directory:

```bash
cmake --preset default     # Release build → build/
cmake --preset debug       # Debug build → build-debug/
```

### Configure (without presets)

```bash
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
```

- `-B build` — Create and configure into the `build/` directory.
- `-G Ninja` — Generate Ninja build files. Ninja is faster than Make for
  incremental builds. Install with `sudo apt install ninja-build`.
- `-DCMAKE_BUILD_TYPE=Release` — Optimization level. Common values:
  `Debug`, `Release`, `RelWithDebInfo`, `MinSizeRel`.

### Build

```bash
cmake --build --preset default    # if using presets
cmake --build build --parallel    # if using -B build directly
```

### Run

```bash
./build/game
```

### Clean Reconfigure

When you add new `.cpp` files, change the CMake structure, or encounter
weird build errors:

```bash
rm -rf build/
cmake --preset default
cmake --build --preset default
```

CMake caches aggressively. A clean reconfigure is the universal fix.

### CMakePresets.json

Presets encode build configuration in a JSON file so everyone on the team
builds the same way. The file defines configure presets (generator, build
type, output directory) and build presets (which configure preset to use).

```json
{
    "version": 3,
    "configurePresets": [
        {
            "name": "default",
            "generator": "Ninja",
            "binaryDir": "${sourceDir}/build",
            "cacheVariables": {
                "CMAKE_BUILD_TYPE": "Release"
            }
        }
    ],
    "buildPresets": [
        {
            "name": "default",
            "configurePreset": "default"
        }
    ]
}
```

- **`version`**: Must match your CMake version. Version 3 requires CMake 3.21+.
  Version 6 requires CMake 3.25+.
- **`generator`**: `"Ninja"` for fast builds, `"Unix Makefiles"` for maximum
  compatibility.
- **`binaryDir`**: Where build output goes. `${sourceDir}` is the project root.
- **`cacheVariables`**: Same as `-D` flags on the command line.

List presets with `cmake --list-presets`. Run with `cmake --preset <name>`.

## Common Patterns

### Adding New Source Files

1. Create the `.h` and `.cpp` files in the appropriate `src/` subdirectory.
2. Add the `.cpp` file(s) to the relevant `add_executable()` or
   `target_sources()` call in that directory's `CMakeLists.txt`.
3. Run a clean reconfigure (`rm -rf build && cmake -B build ...`).

If the new file is not listed in CMake, it will not be compiled. There is
no automatic source detection.

### Conditional Compilation

```cmake
option(BUILD_TESTS "Build unit tests" ON)

if(BUILD_TESTS)
    add_subdirectory(tests)
endif()
```

The user controls this at configure time:

```bash
cmake -B build -DBUILD_TESTS=OFF
```

### Platform-Specific Code

```cmake
if(ANDROID)
    target_link_libraries(game PRIVATE android log)
elseif(EMSCRIPTEN)
    target_link_libraries(game PRIVATE "-sUSE_GLFW=3")
elseif(UNIX)
    target_link_libraries(game PRIVATE m pthread dl rt X11 Xcursor Xrandr Xi)
endif()
```

Keep platform logic in the root `CMakeLists.txt` or a dedicated platform file.
Source code should handle platform differences at the C++ level with
`#ifdef`, not in CMake.

### Generator Expressions

For conditional behavior that depends on build type or target properties:

```cmake
target_compile_definitions(game PRIVATE
    $<$<CONFIG:Debug>:GAME_DEBUG>
)
```

This adds `-DGAME_DEBUG` only in Debug builds. Generator expressions are
evaluated at build time, not configure time — which is why they look
backward but aren't.

## Common Mistakes

- **Mistake**: `CMAKE_CXX_COMPILE_OBJECT not set` or C++ files silently
  not compiling.
  **Why it happens**: `project(MyProject C)` only enables the C language.
  **Fix**: Always include `CXX` in `LANGUAGES` if you have `.cpp` files.

- **Mistake**: New `.cpp` file doesn't appear in the build.
  **Why it happens**: CMake doesn't auto-discover sources. You must list it.
  **Fix**: Add the file to `add_executable()` or `target_sources()`, then
  clean reconfigure.

- **Mistake**: Header not found during compilation.
  **Why it happens**: Include path not set, or relative path wrong.
  **Fix**: Check `target_include_directories()`. Paths are relative to the
  `CMakeLists.txt` that declares them.

- **Mistake**: Linker errors about undefined symbols.
  **Why it happens**: The target that defines the symbols isn't linked.
  **Fix**: Add it to `target_link_libraries()`.

- **Mistake**: Build works locally but fails on CI or another machine.
  **Why it happens**: Hardcoded paths, missing `find_package`, or implicit
  dependencies.
  **Fix**: Never hardcode paths. Use `find_package()` or `FetchContent()`.

## See Also

- `[Raylib Basics](RAYLIB-GUIDE.md)` — using CMake to build a Raylib project.
- `[Box2D Integration](BOX2D-GUIDE.md)` — adding a physics library to the build.
