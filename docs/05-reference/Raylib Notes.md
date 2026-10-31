# Raylib Notes

> Status: Reference

## Version

Raylib 5.0 (via FetchContent in CMake).

## Key APIs Used

- `InitWindow()`, `CloseWindow()`, `WindowShouldClose()` — Window management
- `SetTargetFPS()` — Frame rate control
- `LoadFontEx()`, `UnloadFont()` — Font management
- `SetConfigFlags()` — Must set `FLAG_WINDOW_HIGHDPI` before `InitWindow()`
- `GetWindowScaleDPI()` — Query monitor content scale
- `SetTextureFilter()` — Texture filtering (`TEXTURE_FILTER_POINT` for crisp fonts)
- `MeasureTextEx()` — Text measurement
- `DrawTextEx()` / `DrawText()` — Text rendering
- `DrawRectangle()` — Primitive drawing
- `GetMouseWheelMove()` — Scroll input
- `IsKeyDown()` — Keyboard input
- `GetScreenWidth()`, `GetScreenHeight()` — Window dimensions
- `BeginDrawing()`, `EndDrawing()` — Render loop
- `ClearBackground()` — Background fill

## Types Used

- `Font` — Font resource
- `Vector2` — 2D coordinates
- `Color` — RGBA colors

## FetchContent Configuration

```cmake
FetchContent_Declare(
    raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/5.0.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(BUILD_GAMES OFF)
set(BUILD_EXAMPLES OFF)
FetchContent_MakeAvailable(raylib)
```

## Platform-Specific Linking

**Linux:**
```cmake
target_link_libraries(game PRIVATE raylib m pthread dl rt X11 Xcursor Xrandr Xi)
```

**Windows:**
```cmake
target_link_libraries(game PRIVATE raylib opengl32 gdi32 winmm)
```

**Android:**
```cmake
target_link_libraries(game PRIVATE raylib android EGL GLESv2 log)
```

## Crisp Font Rendering — Directives

> Raylib renders fonts via stb_truetype. Glyph coverage is stored in the alpha channel
> of a GRAY_ALPHA atlas. For the **crispest possible text**, follow these directives.

### Directive 1 — Atlas pixel size must match rendered pixel size

```cpp
Font f = LoadFontEx("path.ttf", 28, codepoints, count);
DrawTextEx(f, text, pos, 28, 1, color);   // 28/28 = 1.0 -> crisp
```

### Directive 2 — Load one font atlas per distinct rendered size

Every unique fontSize gets its own Font loaded at that exact pixel size.

### Directive 3 — Always use TEXTURE_FILTER_POINT

```cpp
SetTextureFilter(font.texture, TEXTURE_FILTER_POINT);
```

### Directive 4 — Reload font atlases on font size change

Unload old fonts, load new ones at the new size, invalidate layout cache.

### Directive 5 — Scale font atlas size by display DPI

```cpp
SetConfigFlags(FLAG_WINDOW_HIGHDPI);
Vector2 dpi = GetWindowScaleDPI();
float dpiScale = std::max(dpi.x, dpi.y);
int atlasSize = (int)(logicalSize * dpiScale);
```

### Directive 6 — Enable FLAG_WINDOW_HIGHDPI

Required for physical-resolution framebuffer on HiDPI displays.
