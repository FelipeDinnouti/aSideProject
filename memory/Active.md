# Active

> Current version: v0.0.0

## Workstream: Initial Bootstrap

**Theme:** Project scaffolding, build system, documentation

### Implementation Order

| # | Feature | Status |
|---|---------|--------|
| 1 | CMake build system (multi-platform) | ✅ Complete |
| 2 | Build scripts (Linux/Android/WASM/Windows) | ✅ Complete |
| 3 | Android + WASM support files | ✅ Complete |
| 4 | Testing infrastructure (doctest + integration) | ✅ Complete |
| 5 | Platform abstraction (core/ scaffold) | ✅ Complete |
| 6 | Agent/memory system (AGENTS.md, memory/) | ✅ Complete |
| 7 | Documentation (docs/ restructured) | ✅ Complete |
| 8 | opencode config | ✅ Complete |

### Next Steps

- Clone this bootstrap for a new project:
  ```bash
  cp -r ProjectBootstrap ../MyNewProject
  cd ../MyNewProject
  # Edit project() name in CMakeLists.txt
  # Edit package name in AndroidManifest.xml
  # Start coding in src/
  ```
