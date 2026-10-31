# Architecture

## Module Organization

```
src/
├── main.cpp             # Entry point
├── core/                # Cross-cutting utilities (Platform, Config, Theme, etc.)
└── ...                  # Add your modules here as the project grows
```

## Dependency Direction

```
main.cpp
  └── core/Platform   -> raylib
  └── core/Config     -> (constants only)
```

## Conventions

- One class per file: `ClassName.h` + `ClassName.cpp`
- Acyclic dependency graph
- Platform abstractions in `core/` (e.g. `IAssetProvider`, `IHttpClient`)
- Zero `#ifdef` in business logic — isolate platform code in `Platform.cpp`

## Adding a New Module

1. Create `src/<module>/<Class>.h` and `src/<module>/<Class>.cpp`
2. Add to the corresponding source list in `CMakeLists.txt`
3. `./scripts/build-linux.sh --clean` to reconfigure
