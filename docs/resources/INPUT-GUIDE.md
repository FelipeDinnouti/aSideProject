# Input: Keyboard and Mouse Handling

> How Raylib reports input, and how to turn raw events into game actions.

## Overview

Raylib's input system is **polled**, not event-driven. Every frame, you ask
"what is the state right now?" rather than registering callbacks that fire
when keys are pressed. This means input handling is just a series of function
calls inside your game loop — no queues, no dispatch tables, no subscription
model.

The mental model: each frame, Raylib snapshots the entire keyboard and mouse
state. You query that snapshot. The snapshot resets at the end of the frame.

## The Model

| Part | Role |
|------|------|
| Key state | Is a key currently held down, just pressed, or just released? |
| Mouse position | Where is the cursor, in screen pixels? |
| Mouse button state | Is a mouse button held, pressed, or released? |
| Mouse wheel | How much did the wheel scroll this frame? |
| Gamepad state | Analog sticks, triggers, and buttons on connected controllers. |
| Text input | Unicode characters from keyboard events (for typing). |

## Phase 1: Keyboard

### Checking a Key

Three functions, three meanings:

| Function | Returns true when... |
|----------|---------------------|
| `IsKeyDown(KEY_A)` | The key is held down right now. True for every frame it's held. |
| `IsKeyPressed(KEY_A)` | The key was **just pressed** this frame. True for exactly one frame. |
| `IsKeyReleased(KEY_A)` | The key was **just released** this frame. True for exactly one frame. |

The difference matters:

- **`IsKeyDown`** — continuous actions. Moving a character, holding fire,
  scrolling while a key is pressed.
- **`IsKeyPressed`** — discrete actions. Jumping, pausing, opening a menu.
  One press = one action.
- **`IsKeyReleased`** — transition detection. Stopping a charge attack,
  releasing a grab.

### Key Constants

Keys are named constants, not character codes:

| Category | Examples |
|----------|----------|
| Letters | `KEY_A` through `KEY_Z` |
| Numbers | `KEY_ZERO` through `KEY_NINE` |
| Arrow keys | `KEY_UP`, `KEY_DOWN`, `KEY_LEFT`, `KEY_RIGHT` |
| Modifiers | `KEY_LEFT_SHIFT`, `KEY_LEFT_CONTROL`, `KEY_LEFT_ALT` |
| Function | `KEY_F1` through `KEY_F12` |
| Navigation | `KEY_HOME`, `KEY_END`, `KEY_PAGE_UP`, `KEY_PAGE_DOWN` |
| Editing | `KEY_BACKSPACE`, `KEY_DELETE`, `KEY_ENTER`, `KEY_TAB` |
| Space | `KEY_SPACE` |

The full list is in `raylib.h`. Search for `KEY_` to find them.

### Modifier Keys

Check modifiers independently:

```cpp
if (IsKeyDown(KEY_LEFT_SHIFT)) { /* shift held */ }
if (IsKeyDown(KEY_LEFT_CONTROL)) { /* ctrl held */ }
```

Modifiers are separate keys. Holding Shift+A reports both `KEY_LEFT_SHIFT`
and `KEY_A` as down. There is no combined "Shift+A" key — you check both.

### Typing and Text Input

For text fields, name constants aren't enough. You need the actual character.
Raylib provides text input mode:

```cpp
SetExitKey(KEY_NULL);  // disable Escape closing the window
```

Then poll character input:

```cpp
int key = GetCharPressed();
while (key != 0) {
    // key is a Unicode codepoint (e.g., 'a', 'Z', '3')
    // append to your text buffer
    key = GetCharPressed();
}
```

`GetCharPressed()` returns one character per call, or 0 when there are no
more. Call it in a loop until you get 0. This handles key repeat, shifted
characters, and Unicode correctly.

For cursor behavior (insertion point, backspace, deletion):

```cpp
if (IsKeyPressed(KEY_BACKSPACE)) {
    // remove last character from buffer
}
if (IsKeyPressed(KEY_LEFT)) {
    // move cursor left
}
```

Text input and key input coexist. `GetCharPressed()` gives you characters.
`IsKeyPressed()` gives you navigation. You need both for a text field.

## Phase 2: Mouse

### Position

```cpp
Vector2 mousePos = GetMousePosition();  // screen pixels, origin top-left
```

The position is in screen coordinates. If you're using `Camera2D`, convert
to world coordinates:

```cpp
Vector2 worldPos = GetScreenToWorld2D(mousePos, camera);
```

This is essential for clicking on objects in a scrolled/zoomed world.

### Button State

Same pattern as keyboard:

| Function | Returns true when... |
|----------|---------------------|
| `IsMouseButtonDown(MOUSE_BUTTON_LEFT)` | Button held down. |
| `IsMouseButtonPressed(MOUSE_BUTTON_LEFT)` | Just clicked this frame. |
| `IsMouseButtonReleased(MOUSE_BUTTON_LEFT)` | Just released this frame. |

Button constants:

| Constant | Button |
|----------|--------|
| `MOUSE_BUTTON_LEFT` | Left click |
| `MOUSE_BUTTON_RIGHT` | Right click |
| `MOUSE_BUTTON_MIDDLE` | Middle click / scroll wheel press |
| `MOUSE_BUTTON_SIDE` | Extra button (back) |
| `MOUSE_BUTTON_EXTRA` | Extra button (forward) |

### Click Detection

A "click" is a press followed by a release. Detect it with:

```cpp
if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
    // click started — check if cursor is over something
}
```

For drag operations:

```cpp
if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
    dragStart = GetMousePosition();  // record where drag began
    isDragging = true;
}
if (isDragging) {
    dragCurrent = GetMousePosition();  // track movement
}
if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
    isDragging = false;  // drag ended
}
```

### Scroll Wheel

```cpp
float scroll = GetMouseWheelMove();  // returns -1, 0, or 1 per frame
```

Positive is scroll up (toward you), negative is scroll down (away). On some
platforms, the value can be fractional for high-precision trackpads.

Use scroll for zooming, inventory cycling, or menu navigation:

```cpp
camera.zoom += GetMouseWheelMove() * 0.1f;
camera.zoom = Clamp(camera.zoom, 0.25f, 4.0f);
```

### Cursor Visibility

By default, the OS cursor is visible. You can hide it for custom cursors:

```cpp
HideCursor();
// draw your own cursor at GetMousePosition()
```

Or lock it for first-person-style camera control (less common in 2D):

```cpp
DisableCursor();  // locks cursor to window center
```

Re-enable with `ShowCursor()` / `EnableCursor()`.

## Phase 3: Gamepads

### Detecting a Gamepad

```cpp
if (IsGamepadAvailable(0)) {
    // gamepad 0 is connected
}
```

Up to 4 gamepads are supported (indices 0–3).

### Axes (Sticks and Triggers)

```cpp
float leftX = GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X);   // -1 to 1
float leftY = GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_Y);   // -1 to 1
float rightX = GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_X);  // -1 to 1
float triggerR = GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_TRIGGER);  // 0 to 1
```

Axes return a float from -1.0 to 1.0 (sticks) or 0.0 to 1.0 (triggers).
Apply a dead zone to ignore stick drift:

```cpp
float deadZone = 0.15f;
float x = GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X);
if (fabsf(x) < deadZone) x = 0.0f;
```

### Buttons

```cpp
IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN);   // A / Cross
IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_RIGHT); // B / Circle
```

Button names follow the Xbox layout:

| Constant | Xbox | PlayStation |
|----------|------|-------------|
| `GAMEPAD_BUTTON_LEFT_FACE_UP` | D-pad Up | D-pad Up |
| `GAMEPAD_BUTTON_RIGHT_FACE_DOWN` | A | Cross |
| `GAMEPAD_BUTTON_RIGHT_FACE_RIGHT` | B | Circle |
| `GAMEPAD_BUTTON_MIDDLE_LEFT` | Back / View | Select |
| `GAMEPAD_BUTTON_MIDDLE_RIGHT` | Start / Menu | Start |

### Gamepad Name

```cpp
const char* name = GetGamepadName(0);  // e.g., "Xbox Wireless Controller"
```

Useful for displaying to the user or adjusting button prompts.

## Phase 4: Building an Input Abstraction

Raw input functions are fine for prototypes. For anything larger, abstract
them into game actions:

### Action Mapping

Define actions, not keys:

```cpp
struct InputState {
    bool moveLeft;
    bool moveRight;
    bool jump;
    bool fire;
    Vector2 aimDirection;
};

InputState ReadInput() {
    InputState input = {};

    // Keyboard
    input.moveLeft = IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT);
    input.moveRight = IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT);
    input.jump = IsKeyPressed(KEY_SPACE);
    input.fire = IsMouseButtonDown(MOUSE_BUTTON_LEFT);

    // Gamepad (override if connected)
    if (IsGamepadAvailable(0)) {
        float lx = GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X);
        if (fabsf(lx) > 0.15f) {
            input.moveLeft = lx < -0.15f;
            input.moveRight = lx > 0.15f;
        }
        if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))
            input.jump = true;
    }

    return input;
}
```

The game logic reads `input.jump`, not `IsKeyPressed(KEY_SPACE)`. This
decouples your game from the physical input device and makes remapping
trivial.

### Why This Matters

- **Remapping**: Change one function, all keys update.
- **Multiple devices**: Keyboard and gamepad coexist seamlessly.
- **Testing**: Mock the input state for automated tests.
- **Replay**: Record input states per frame, replay them later.

### Frame vs. Continuous

Some actions fire once per press (jump). Others are continuous (movement).
Separate them clearly:

```cpp
struct InputState {
    // Continuous (held)
    bool moveLeft;
    bool moveRight;
    bool aimUp;
    bool aimDown;

    // Discrete (pressed this frame)
    bool jump;
    bool fire;
    bool pause;
};
```

Use `IsKeyDown` for continuous, `IsKeyPressed` for discrete. Mixing them up
causes bugs: holding jump makes you jump every frame instead of once.

## Phase 5: Common Patterns

### Double Tap

```cpp
static float lastTapTime = 0.0f;
float currentTime = GetTime();

if (IsKeyPressed(KEY_SPACE)) {
    if (currentTime - lastTapTime < 0.3f) {
        // double tap detected
    }
    lastTapTime = currentTime;
}
```

Track the time of the last press. If the next press comes within a threshold,
it's a double tap.

### Hold and Charge

```cpp
static bool holding = false;
static float holdStart = 0.0f;

if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
    holding = true;
    holdStart = GetTime();
}
if (holding && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
    float holdDuration = GetTime() - holdStart;
    if (holdDuration < 0.3f) {
        // quick tap — light attack
    } else {
        // held — charged attack
    }
    holding = false;
}
```

### Key Buffer (Input Echo)

For fighting games or rhythm games, buffer recent inputs:

```cpp
struct InputEvent {
    int key;
    float time;
};

std::vector<InputEvent> inputBuffer;

// Each frame:
if (IsKeyPressed(KEY_UP)) {
    inputBuffer.push_back({KEY_UP, GetTime()});
}

// Clean old entries (e.g., older than 0.5s)
inputBuffer.erase(
    std::remove_if(inputBuffer.begin(), inputBuffer.end(),
        [](const InputEvent& e) { return GetTime() - e.time > 0.5f; }),
    inputBuffer.end()
);

// Check for buffered sequences (e.g., down, forward, punch)
```

### Consuming Input

Some actions should only trigger once even if the player holds the key.
"Consume" the input:

```cpp
bool jumpPressed = IsKeyPressed(KEY_SPACE);

// Use it in one place only:
if (jumpPressed && player.IsOnGround()) {
    player.Jump();
    jumpPressed = false;  // consumed
}

// Later code sees jumpPressed as false
```

Or use a flag that resets each frame:

```cpp
struct InputState {
    bool jump;
    bool consumed;
};

// When jump is used:
input.jump = false;
input.consumed = true;
```

## Common Mistakes

- **Mistake**: Jump fires every frame while holding the key.
  **Why it happens**: Using `IsKeyDown` instead of `IsKeyPressed` for
  an action that should fire once.
  **Fix**: Use `IsKeyPressed` for discrete actions. Reserve `IsKeyDown`
  for continuous movement.

- **Mistake**: Input feels laggy or unresponsive.
  **Why it happens**: Input is read after the physics step, or the game
  loop has extra logic between input and response.
  **Fix**: Read input at the **top** of the frame, before everything else.
  Respond immediately.

- **Mistake**: Clicking on a UI element in a scrolled/zoomed world hits
  the wrong spot.
  **Why it happens**: Using screen coordinates instead of world coordinates.
  **Fix**: Convert with `GetScreenToWorld2D(mousePos, camera)` before
  hit-testing.

- **Mistake**: Gamepad stick returns small values when at rest.
  **Why it happens**: Stick drift — hardware imprecision.
  **Fix**: Apply a dead zone (0.1–0.2). Values below the threshold become 0.

- **Mistake**: Text input doesn't handle shifted characters or Unicode.
  **Why it happens**: Using `IsKeyPressed` to type characters.
  **Fix**: Use `GetCharPressed()` for text entry. It returns the actual
  character, accounting for keyboard layout and modifiers.

- **Mistake**: Input state leaks between frames.
  **Why it happens**: Storing `IsKeyPressed` results in a variable and
  reading it later in the frame after it's already been consumed.
  **Fix**: Read input once, use it in one place, or use a consumed flag.

## See Also

- `[Raylib Guide](RAYLIB-GUIDE.md)` — drawing, textures, cameras, and shaders.
- `[Box2D Integration](BOX2D-GUIDE.md)` — translating input into forces on bodies.
- `[CMake Guide](CMAKE-GUIDE.md)` — build system setup.
