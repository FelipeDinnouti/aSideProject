# Raylib: From Basics to Advanced 2D Rendering

> How Raylib draws things, and how to make it draw things well.

## Overview

Raylib is a C library for game programming. It gives you a window, a render
loop, input handling, and drawing primitives — all in a single header and a
single library. No engine, no editor, no magic. You call functions, things
appear on screen.

The render loop is the heartbeat of every Raylib program:

```
InitWindow → while (!WindowShouldClose) { BeginDrawing; ... draw calls ... EndDrawing } → CloseWindow
```

Everything in Raylib happens inside this loop. Understanding it means
understanding Raylib.

## The Model

| Part | Role |
|------|------|
| `InitWindow()` | Creates the OS window and OpenGL context. Call once at start. |
| `WindowShouldClose()` | Returns true when the user closes the window or presses Escape. |
| `BeginDrawing()` / `EndDrawing()` | Frame brackets. All draw calls go between them. |
| `ClearBackground()` | Wipes the screen to a color. Do this first every frame. |
| Camera2D | A 2D viewpoint — position, zoom, rotation. Controls what you see. |
| Textures | GPU-resident images. Fast to draw, expensive to create. |
| Shaders | GPU programs that run per-pixel or per-vertex. Modify rendering. |
| `DrawTexture()` | The workhorse — puts a texture on screen at a position. |

## Phase 1: Window and Frame

The simplest Raylib program:

```c
InitWindow(800, 600, "Title");
SetTargetFPS(60);

while (!WindowShouldClose()) {
    BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Hello", 10, 10, 20, DARKGRAY);
    EndDrawing();
}

CloseWindow();
```

Key points:

- **`SetTargetFPS(60)`** caps the frame rate. Without it, the loop runs as
  fast as the hardware allows. Always set this for predictable behavior.
- **`ClearBackground()`** must come first. If you skip it, you get ghosting
  artifacts — the previous frame's content bleeds through.
- **`BeginDrawing()` and `EndDrawing()`** are not optional bookkeeping. They
  manage OpenGL state. Drawing outside them is undefined behavior.

## Phase 2: Primitives and Shapes

Raylib provides immediate-mode 2D drawing:

| Function | What it draws |
|----------|---------------|
| `DrawRectangle()` | Filled rectangle at position with color. |
| `DrawCircle()` | Filled circle from center with radius. |
| `DrawLine()` | Line between two points. |
| `DrawTriangle()` | Filled triangle from three vertices. |
| `DrawPoly()` | Regular polygon from center, sides, and radius. |
| `DrawRectangleLines()` | Rectangle outline (unfilled). |
| `DrawCircleLines()` | Circle outline (unfilled). |

All coordinates are in **screen pixels** from the top-left corner. Y increases
downward. This is standard for 2D rendering.

For more complex shapes, Raylib provides `DrawTriangleFan()`, `DrawTriangleStrip()`,
and `DrawLinesEx()` with configurable thickness. These are useful for
procedural geometry.

### Colors

Colors in Raylib are `Color` structs with `r, g, b, a` (0–255 each).
Raylib ships with 20 named colors (`RAYWHITE`, `DARKGRAY`, `RED`, etc.)
and provides helper functions:

- `ColorFromHSV(hue, saturation, value)` — create from HSV.
- `ColorFade(color, alpha)` — set the alpha channel.
- `ColorLerp(a, b, t)` — interpolate between two colors.

## Phase 3: Textures

A texture is an image loaded onto the GPU. Once there, drawing it is fast —
just a single function call with a position.

### Loading

```c
Texture2D tex = LoadTexture("assets/sprite.png");
```

This loads from disk into CPU memory, uploads to GPU, and frees the CPU copy.
The returned `Texture2D` handle is lightweight — it's just an ID and dimensions.

### Drawing

```c
DrawTexture(tex, x, y, WHITE);
```

The `WHITE` tint means "draw as-is." Any other color tints the texture —
multiply the pixel color by the tint color. This is how you do color overlays
without a shader.

### Slicing

To draw a sub-region of a texture (sprite sheet):

```c
Rectangle source = {0, 0, 32, 32};       // top-left 32×32 region
Rectangle dest = {100, 100, 64, 64};      // draw it at 100,100 scaled to 64×64
Vector2 origin = {0, 0};                   // rotation pivot
DrawTexturePro(tex, source, dest, origin, 0.0f, WHITE);
```

`DrawTexturePro()` is the most powerful draw function. It handles source
rect, destination rect, rotation, and tint in one call. Most sprite rendering
boils down to this.

### Unloading

Textures live on the GPU. When you're done:

```c
UnloadTexture(tex);
```

Forgetting this leaks GPU memory. There is no garbage collector.

## Phase 4: Camera

`Camera2D` is a viewpoint. It defines what part of the world you see and at
what zoom level.

```c
Camera2D camera = {0};
camera.target = (Vector2){400, 300};  // center of view
camera.offset = (Vector2){400, 300};  // screen position of target
camera.zoom = 1.0f;                    // 1.0 = 1:1, 2.0 = zoomed in
```

To use it:

```c
BeginMode2D(camera);
    // All draw calls here are in WORLD coordinates
    DrawTexture(playerTexture, playerX, playerY, WHITE);
EndMode2D();
```

The camera converts world coordinates to screen coordinates automatically.
This means your game logic doesn't need to know about scrolling or zooming —
it just works in world space, and the camera handles the rest.

### Camera Tips

- **`camera.offset`** controls where the target appears on screen. Setting it
  to `{screenWidth/2, screenHeight/2}` centers the target.
- **`camera.zoom`** is a multiplier. 1.0 is normal, 0.5 is zoomed out (you
  see more), 2.0 is zoomed in (you see less).
- Smooth camera movement by lerping `camera.target` toward the player each
  frame rather than snapping it.

## Phase 5: Fonts and Text

Raylib can render text using TrueType fonts:

```c
Font font = LoadFontEx("assets/font.ttf", 48, NULL, 0);
```

Then draw it:

```c
DrawTextEx(font, "Score: 100", position, 24.0f, 1.0f, WHITE);
```

- The size parameter in `DrawTextEx` is independent of the font's loading size.
  You can render at any size from a single font load.
- `DrawText()` (without `Ex`) uses a built-in pixel font. Fine for debugging,
  not for production.

### Text Measurement

Before placing text, measure it:

```c
Vector2 size = MeasureTextEx(font, "Hello", 24.0f, 1.0f);
```

This returns the width and height in pixels. Use it to center text, align it,
or lay out UI elements.

## Phase 6: Shaders

Shaders are programs that run on the GPU. In Raylib, they come in pairs:
a **vertex shader** (runs per vertex) and a **fragment shader** (runs per
pixel). You almost always only change the fragment shader.

### What a Shader Does

The fragment shader receives the current pixel's color and UV coordinates,
and returns a (possibly modified) color. It runs for **every pixel** the
shape covers. This is why shaders are fast — the GPU runs thousands of them
in parallel.

### Loading and Applying

```c
Shader shader = LoadShader("base.vs", "effect.fs");
// ...
BeginShaderMode(shader);
    DrawTexture(tex, x, y, WHITE);
EndShaderMode();
```

Everything drawn between `BeginShaderMode` and `EndShaderMode` uses that
shader. You can switch shaders mid-frame for different effects.

### Uniform Variables

Shaders read configuration from **uniforms** — values you set from CPU code
that the shader sees for every pixel/vertex.

```c
int timeLoc = GetShaderLocation(shader, "time");
float time = (float)GetTime();
SetShaderValue(shader, timeLoc, &time, SHADER_UNIFORM_FLOAT);
```

Common uniform types:

| Constant | C type | Use case |
|----------|--------|----------|
| `SHADER_UNIFORM_FLOAT` | `float` | Time, alpha, intensity |
| `SHADER_UNIFORM_VEC2` | `float[2]` | Resolution, mouse position |
| `SHADER_UNIFORM_VEC3` | `float[3]` | Color, light direction |
| `SHADER_UNIFORM_VEC4` | `float[4]` | RGBA color |
| `SHADER_UNIFORM_INT` | `int` | Texture unit, mode flag |

### RenderTexture for Post-Processing

To apply a shader to the entire frame (post-processing):

1. Create a `RenderTexture2D` at screen resolution.
2. Draw everything into it using `BeginTextureMode()`.
3. Draw the render texture to screen using the shader via `BeginShaderMode()`.

```c
RenderTexture2D target = LoadRenderTexture(screenWidth, screenHeight);

// In the game loop:
BeginTextureMode(target);
    ClearBackground(RAYWHITE);
    // ... all game drawing ...
EndTextureMode();

BeginDrawing();
    BeginShaderMode(shader);
        DrawTextureRec(target.texture,
            (Rectangle){0, 0, screenWidth, -screenHeight},  // flip Y
            (Vector2){0, 0}, WHITE);
    EndShaderMode();
EndDrawing();
```

The Y-flip is necessary because OpenGL textures have the origin at the bottom-left,
but Raylib draws with origin at the top-left.

### Shader File Format

Raylib shaders use GLSL. A minimal fragment shader:

```glsl
#version 330
in vec2 fragTexCoord;
in vec4 fragColor;
uniform sampler2D texture0;
uniform float time;
out vec4 finalColor;

void main() {
    vec4 texColor = texture(texture0, fragTexCoord);
    finalColor = texColor * fragColor;
}
```

- `fragTexCoord` — UV coordinates (0,0 to 1,1) across the texture.
- `texture0` — the texture being drawn.
- `fragColor` — the tint color passed to `DrawTexture*()`.
- `finalColor` — the output color.

Modify `finalColor` to create effects: desaturation, distortion, outlines,
color grading, etc.

## Phase 7: Rendering Order and Batching

Raylib uses immediate-mode rendering. Each `Draw*()` call is a separate
draw call. This means:

- **Order matters.** Things drawn later appear on top.
- **State changes are expensive.** Switching textures or shaders between
  draws forces the GPU to flush a batch and start a new one.
- **Group by texture.** Draw all sprites from the same texture together
  to minimize batch breaks.

For most 2D games (under a few thousand draws per frame), immediate mode is
fine. If you hit performance limits, consider:

- `DrawTexturePro()` for sprite sheets (fewer texture switches).
- `DrawTriangleFan()` for procedural shapes (one draw call for many polygons).
- Batching systems that group draws by texture yourself.

## Common Mistakes

- **Mistake**: Screen flickering or ghosting.
  **Why it happens**: Missing `ClearBackground()` at the start of the frame.
  **Fix**: Always call `ClearBackground()` as the first thing after `BeginDrawing()`.

- **Mistake**: Texture appears stretched or distorted.
  **Why it happens**: Source and destination rectangles don't match the
  texture's aspect ratio.
  **Fix**: Use `DrawTexturePro()` with correctly sized source/dest rects.

- **Mistake**: Shader doesn't apply.
  **Why it happens**: `BeginShaderMode()` called outside `BeginDrawing()`/`EndDrawing()`.
  **Fix**: All shader calls must be within frame brackets.

- **Mistake**: Memory usage grows over time.
  **Why it happens**: Textures or fonts loaded repeatedly without unloading.
  **Fix**: Load once, unload when done. Use `LoadTexture()` once per image.

- **Mistake**: Camera shows nothing or wrong area.
  **Why it happens**: `camera.target` and `camera.offset` are confused.
  **Fix**: `target` is the world point you want to see. `offset` is where
  on screen that point appears. For centering: offset = screen center.

## See Also

- `[CMake Guide](CMAKE-GUIDE.md)` — setting up the build system for Raylib.
- `[Box2D Integration](BOX2D-GUIDE.md)` — adding physics and drawing debug shapes.
