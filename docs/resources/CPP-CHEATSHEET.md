# C++ Cheatsheet

> Code snippets only. No explanation. Find what you need, copy it, adapt it.

---

## Classes (.h + .cpp)

### Header (.h)

```cpp
#ifndef PLAYER_H
#define PLAYER_H

#include <string>

class Player {
public:
    // Constructor
    Player(std::string name, int health);

    // Methods
    void TakeDamage(int amount);
    void Heal(int amount);
    int GetHealth() const;

    // Public member variable
    std::string name;

private:
    // Private member variable
    int health;
};

#endif
```

### Implementation (.cpp)

```cpp
#include "player/Player.h"

// Constructor: initialize members with initializer list
Player::Player(std::string name, int health)
    : name(name), health(health)  // <-- initializer list (preferred)
{
}

// Alternative: assign inside body
Player::Player(std::string name, int health) {
    this->name = name;       // "this->" is the self/this pointer
    this->health = health;   // only needed when names conflict
}

void Player::TakeDamage(int amount) {
    health -= amount;
    if (health < 0) health = 0;
}

void Player::Heal(int amount) {
    health += amount;
}

int Player::GetHealth() const {  // "const" = won't modify the object
    return health;
}
```

### Using It

```cpp
Player player("Hero", 100);       // constructor
player.TakeDamage(25);             // call method
int hp = player.GetHealth();       // call method, store result
std::string n = player.name;       // access public member
```

---

## The `this` Pointer (Python's `self`)

```cpp
class Box {
public:
    float x, y;

    Box(float x, float y) {
        this->x = x;   // this->x = member, x = parameter
        this->y = y;
    }

    void Move(float dx, float dy) {
        this->x += dx;  // optional when names don't conflict
        this->y += dy;
    }
};
```

**Rule:** `this` is always available inside methods. Use it when parameter names shadow member names. Don't use it otherwise.

---

## Constructors

### Default Constructor

```cpp
class Vec2 {
public:
    float x, y;

    Vec2() : x(0.0f), y(0.0f) {}  // default: zero
};
```

### Parameterized Constructor

```cpp
class Vec2 {
public:
    float x, y;

    Vec2(float x, float y) : x(x), y(y) {}
};
```

### Multiple Constructors

```cpp
class Vec2 {
public:
    float x, y;

    Vec2() : x(0.0f), y(0.0f) {}
    Vec2(float x, float y) : x(x), y(y) {}
};
```

### Delegating Constructor

```cpp
class Vec2 {
public:
    float x, y;

    Vec2() : Vec2(0.0f, 0.0f) {}           // delegates to below
    Vec2(float x, float y) : x(x), y(y) {}
};
```

---

## Member Initialization

```cpp
class Player {
public:
    float speed = 5.0f;           // in-class default (C++11)
    int health;                   // uninitialized (dangerous)

    Player() : health(100) {}     // initializer list overrides default

    Player(int h) : health(h) {}  // initializer list sets it
};
```

**Order matters:** Initializer list runs in declaration order, not list order. Declare members in the order you initialize them.

---

## Pointers and References

```cpp
Player player("Hero", 100);    // stack object

Player* ptr = &player;         // pointer (address of)
ptr->GetHealth();              // dereference with ->
(*ptr).GetHealth();            // same thing, uglier

Player& ref = player;          // reference (alias, cannot reseat)
ref.GetHealth();               // use like the original object
```

### When to Use What

```cpp
void DoDamage(Player* p);      // pointer: might be null, might reassign
void DoDamage(Player& p);      // reference: never null, never reassign
void DoDamage(const Player& p);// const ref: read-only, most common for params
```

---

## const

```cpp
class Player {
public:
    int health;

    int GetHealth() const {     // won't modify any members
        return health;
    }

    void Heal(int amount) {     // modifies members, no const
        health += amount;
    }
};

// const reference: can't call non-const methods
const Player& ref = player;
ref.GetHealth();    // OK (const method)
// ref.Heal(10);    // ERROR: Heal() is not const
```

---

## Static Members

```cpp
class Player {
public:
    static int count;           // shared across all instances

    Player() { count++; }
    ~Player() { count--; }      // destructor, runs on destroy
};

int Player::count = 0;          // define static member in .cpp

// Usage:
Player a, b;
int n = Player::count;          // 2
```

---

## Struct vs Class

```cpp
// struct = public by default
struct Vec2 {
    float x, y;                 // public by default
};

// class = private by default
class Vec2 {
public:                         // must say public
    float x, y;
};
```

Use `struct` for plain data. Use `class` when you have invariants.

---

## Enums

```cpp
// Regular enum (leaks into surrounding scope)
enum Direction { UP, DOWN, LEFT, RIGHT };

// Scoped enum (C++11, preferred)
enum class Direction { UP, DOWN, LEFT, RIGHT };

Direction d = Direction::UP;
```

---

## std::vector

```cpp
#include <vector>

std::vector<int> nums = {1, 2, 3};
nums.push_back(4);              // {1, 2, 3, 4}
nums.pop_back();                // {1, 2, 3}
int first = nums[0];           // 1
int size = nums.size();        // 3

// Iterate
for (int n : nums) {           // copy each
    // use n
}
for (const int& n : nums) {    // reference, read-only
    // use n
}
```

---

## Box2D Snippets

### Create World + Body

```cpp
b2Vec2 gravity(0.0f, -9.8f);
b2World world(gravity);

b2BodyDef bodyDef;
bodyDef.type = b2_dynamicBody;
bodyDef.position.Set(10.0f, 5.0f);

b2Body* body = world.CreateBody(&bodyDef);

b2PolygonShape box;
box.SetAsBox(1.0f, 1.0f);  // half-width, half-height

b2FixtureDef fixDef;
fixDef.shape = &box;
fixDef.density = 1.0f;
fixDef.friction = 0.3f;

body->CreateFixture(&fixDef);
```

### Step + Read Position

```cpp
world.Step(1.0f / 60.0f, 8, 3);

b2Vec2 pos = body->GetPosition();
float angle = body->GetAngle();  // radians
```

### Apply Forces

```cpp
body->SetLinearVelocity(b2Vec2(5, 0));        // set directly
body->ApplyLinearImpulse(b2Vec2(0, 10), true); // instant kick
body->ApplyForceToCenter(b2Vec2(0, -20), true); // continuous push
```

### Coordinate Conversion (Box2D → Raylib)

```cpp
#define SCALE 30.0f

float screenX = pos.x * SCALE;
float screenY = GetScreenHeight() - (pos.y * SCALE);  // flip Y
float screenAngle = angle * (180.0f / PI);             // radians → degrees
```

---

## Raylib Snippets

### Basic Loop

```cpp
InitWindow(800, 600, "Game");
SetTargetFPS(60);

while (!WindowShouldClose()) {
    BeginDrawing();
        ClearBackground(BLACK);
        DrawText("Hello", 10, 10, 20, WHITE);
    EndDrawing();
}

CloseWindow();
```

### Draw Sprite from Texture

```cpp
Texture2D tex = LoadTexture("assets/sprite.png");

// In game loop:
DrawTexture(tex, x, y, WHITE);
// or with source rect (sprite sheet):
DrawTexturePro(tex,
    (Rectangle){0, 0, 32, 32},           // source: 32x32 region
    (Rectangle){x, y, 64, 64},           // dest: draw at 64x64
    (Vector2){0, 0}, 0.0f, WHITE);

UnloadTexture(tex);  // when done
```

### Camera2D

```cpp
Camera2D camera = {0};
camera.target = {playerX, playerY};
camera.offset = {GetScreenWidth()/2.0f, GetScreenHeight()/2.0f};
camera.zoom = 1.0f;

BeginMode2D(camera);
    // draw in world coordinates
EndMode2D();
```

### Input

```cpp
if (IsKeyDown(KEY_LEFT))     { /* held */ }
if (IsKeyPressed(KEY_SPACE)) { /* just pressed */ }
if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) { /* clicked */ }
Vector2 mouse = GetMousePosition();  // screen coords
Vector2 world = GetScreenToWorld2D(mouse, camera);  // world coords
```

### Shader

```cpp
Shader shader = LoadShader(NULL, "effect.fs");

BeginShaderMode(shader);
    DrawTexture(tex, x, y, WHITE);
EndShaderMode();

// Set uniform:
int loc = GetShaderLocation(shader, "time");
float t = GetTime();
SetShaderValue(shader, loc, &t, SHADER_UNIFORM_FLOAT);
```

---

## CMake Snippets

### Add a New Module

```cmake
# In CMakeLists.txt, add source files to the target:
add_executable(game
    src/main.cpp
    src/player/Player.cpp    # <-- add new files here
)
```

### Link a Library

```cmake
target_link_libraries(game PRIVATE box2d raylib)
```

### Conditional Build

```cmake
option(BUILD_TESTS "Build tests" ON)
if(BUILD_TESTS)
    add_executable(game_test tests/test_main.cpp)
endif()
```
