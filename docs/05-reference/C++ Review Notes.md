# C++ Review Notes — First Build Failure

> Status: Reference

I read `AGENTS.md`, the docs, all sources, and ran the build. Here's what happened and what it's teaching you.

---

# Part 0 — The build itself

Two separate things went wrong before any C++ was even examined.

### 0.1 The generator mismatch (build dir is stale)

```
cmake --preset default
CMake Error: generator : Ninja
Does not match the generator used previously: Unix Makefiles
```

Your `README.md` says `cmake -B build -G "Unix Makefiles"`, your `CMakePresets.json` says `"generator": "Ninja"`. Both want `build/`. The `CMakeCache.txt` inside `build/` locks the directory to whichever generator created it.

**The good practice:** a build directory is a *disposable artifact*, not part of the project. It is bound to one generator, one compiler, one build type, forever. Rules:

- One canonical way to build, documented once. Yours should be the presets — they're already the more complete description of the project.
- `build*` is gitignored (✅ you did that). So deleting `build/` costs nothing but a re-download.
- If you must switch, `cmake --fresh` or `rm -rf build` — never hand-edit the cache.
- Separate dirs per configuration: `build/` and `build-debug/` (✅ you already do this in presets).

So my `cmake --preset default` failed, and I fell back to `cmake --build build`, which uses your existing Makefiles cache. That's where the real errors are.

### 0.2 The compiler output, grouped

```
src/player/Player.cpp:11..22: error: 'b2BodyDef BaseObject::m_bodyDef' is private within this context   (×11)
src/player/Player.cpp:29:      error: 'b2Body* BaseObject::m_body' is private within this context        (×2)
src/player/Player.cpp:32:      error: no declaration matches 'void Player::Update()'
```

And a fourth one that is *waiting* behind these, which you haven't seen yet:

```
undefined reference to `BaseObject::BaseObject(b2World&)'
```

`BaseObject.cpp` and `Wall.cpp` are not in any source list in `CMakeLists.txt`, so they are never compiled. Your `compile_commands.json` proves it — it contains `Platform.cpp`, `main.cpp`, `Player.cpp`, `test_main.cpp`. No `BaseObject.cpp`, no `Wall.cpp`.

---

# Part 1 — The three real bugs

## Bug 1: `private` does not mean "private to me and my children"

This is the single most common misconception for people coming from other languages.

There is no "protected by accident". `private` means **only `BaseObject`'s own member functions may touch it**. `Player` is a *different class*. Being derived buys you nothing.

But look at *why* you hit this. You didn't want to reach into the base for no reason — you wanted to re-use the constructor body:

```cpp
// BaseObject.cpp
BaseObject::BaseObject(b2World &world) {
    size = b2Vec2(2.0f, 2.0f);       // hardcoded
    position = b2Vec2(4.0f, 4.0f);   // hardcoded
    m_bodyDef.type = b2_dynamicBody; // hardcoded
    ...
}

// Player.cpp — a copy-paste, because the base wouldn't let you configure it
Player::Player(b2World &world) : BaseObject(world) {
    this->size = ...;   // you're trying to overwrite what the base just did
    ...
}
```

So the compiler error is only the symptom. **The real mistake is that the base constructor hardcodes decisions that belong to the derived class.** A base class that hardcodes its own configuration forces every derived class to either duplicate it (what you did) or live with wrong values.

The C++ answer is: **constructors take parameters.**

```cpp
// BaseObject.h
class BaseObject {
public:
    struct Desc {                 // everything a body needs to exist
        b2Vec2 position;
        b2Vec2 halfSize;          // see Bug 5 below — half, not full
        b2BodyType type = b2_dynamicBody;
        float density = 1.0f;
        float restitution = 0.2f;
    };

    BaseObject(b2World& world, const Desc& desc);
    virtual ~BaseObject() = default;

protected:
    b2Body* m_body = nullptr;     // non-owning: the world owns it
};
```

```cpp
// Player.cpp
Player::Player(b2World& world)
    : BaseObject(world, Desc{ .position{b2Vec2{4.0f, 4.0f}},
                              .halfSize{b2Vec2{1.0f, 1.0f}},
                              .type = b2_dynamicBody }) {}
```

Now `Player` says *what it is*, `BaseObject` says *how to build a body*. No duplication, no `private`-access gymnastics, and `Wall` becomes trivial (`.type = b2_staticBody`).

Two more things to internalize here:

- **A base constructor runs first and only once.** By the time `Player::Player`'s body executes, the base has already created a body in the world. You cannot "redo" it. Only the base's own parameter list can influence it. (Assigning in the derived body would also mean creating a body twice — a leaked body sitting in the world forever.)
- Prefer **protected accessors over protected data**. Even in the fixed version, expose `b2Body& body()` / `b2Vec2 halfSize() const` rather than handing out the pointer. Then you can later change representation without breaking every child. Full `protected` fields are a trap; you've just seen why.

## Bug 2: `void Player::Update()` does not exist, because you never declared it

```
error: no declaration matches 'void Player::Update()'
note: 'class Player' defined here
```

`Player.h` declares only `Player(b2World&)` and `Draw()`. Then `Player.cpp` writes `void Player::Update()`. That is not an override — it's a definition of a member that was never declared.

The fix is mechanical:

```cpp
class Player : public BaseObject {
public:
    explicit Player(b2World& world);
    void Update();               // declare it
    void Draw() override;        // 'override' = compiler checks it really overrides
private:
    int m_health = 100;          // see Bug 6: initialized, m_ prefix
};
```

But the **lesson** is bigger than the fix:

`void Update();` in `BaseObject.h` is *not* `virtual`. Yet you wrote `Player::Update()` as if it were — clearly you intended it to be. If you had written `void Player::Update() override` and `BaseObject::Update()` were non-virtual, the compiler would have told you immediately: *"Update does not override"*. Since neither is marked, you got a confusing "no declaration matches" instead of "you forgot virtual".

**This is exactly what `override` is for.** It converts "silently created a new unrelated function" into a compile error. Always write `override`. Never write `virtual` in a derived class without `override`. And always put `virtual` on the base.

Also note the shape of the trap you just walked into. If `BaseObject::Update()` were non-virtual and `Player::Update()` existed, then:

```cpp
std::vector<std::unique_ptr<BaseObject>> objs;
objs.push_back(std::make_unique<Player>(world));
objs[0]->Update();   // calls BaseObject::Update, NOT Player's. Silently. No warning.
```

That's called **name hiding**, and it is one of C++'s most expensive footguns. `override` is your seatbelt.

## Bug 3: files you wrote but never told CMake about

`CMakeLists.txt`:

```cmake
set(CORE_SOURCES src/core/Platform.cpp src/core/Platform.h src/core/Config.h)
set(GAME_SOURCES src/main.cpp src/player/Player.cpp)
```

`src/base_object/BaseObject.cpp` and `src/wall/Wall.cpp` are missing. Your own `docs/02-architecture/Architecture.md` step 2 says *"Add to the corresponding source list in CMakeLists.txt"* — you wrote the rule and then skipped it. That's fine, but notice the *cost*: the compiler never complained about those files. A file that isn't compiled can contain anything, including nothing (`Wall.cpp` is literally empty and nobody noticed).

The failing symbol only surfaces at **link** time, and only after the compile errors are gone — which is why you'd have stared at a second round of confusion.

Good practices here:

- **Understand the two phases.** *Compile* = one `.cpp` at a time, needs headers only. *Link* = glue all `.o` files, needs every definition. "It compiled" ≠ "it works". Most beginner confusion lives in the gap.
- CMake needs an explicit list. There's no auto-discovery. (You *can* `file(GLOB ...)`, but it's discouraged: adding a file doesn't retrigger CMake, so you get silent "why is my code not running" moments. Explicit lists are better — they just need discipline.)
- Putting `.h` files in the source list is harmless (IDEs use it) but they are not compiled. Don't think of them as "the header is compiled with its cpp" — it's compiled *by* whoever includes it, possibly dozens of times.
- Build *early and often*, after every file you add. Three seconds of `cmake --build build` beats twenty minutes of confusion.

---

# Part 2 — Design problems the compiler can't catch

These don't stop the build. They will stop you in 300 lines.

### 4. Virtual function, no virtual destructor

`BaseObject` has `virtual void Draw()` and a compiler-generated **non-virtual** destructor. The moment anyone does:

```cpp
BaseObject* p = new Player(world);
delete p;   // undefined behaviour — Player's destructor never runs
```

**Rule:** if a class has any virtual function and can be deleted through a base pointer, give it `virtual ~BaseObject() = default;`. Consider it mandatory. (Alternative: `protected` non-virtual destructor to *forbid* deletion through base — but for a game entity hierarchy, virtual dtor is what you want.)

### 5. `SetAsBox` takes **half**-extents — your drawing disagrees with your physics

```cpp
this->m_polygonShape.SetAsBox(this->size.x, this->size.y);  // size = 2 → body is 4×4 units
DrawRectangle(..., this->size.x*SCALE, this->size.y*SCALE, ...);  // draws 2×2 units
```

Your box is twice as wide as it looks, collides 2 units outside its own sprite, and `position - size/2` (your draw origin) is the *center minus half*, i.e. you're drawing the corner using a half-size that isn't half. Standardize one meaning — I'd store `halfSize` and say so in the name, then `SetAsBox(halfSize.x, halfSize.y)` and draw `2*halfSize.x*SCALE`. Naming the units is what prevents this class of bug.

### 6. Uninitialized member

```cpp
private:
    int health;   // indeterminate value; reading it is UB
```

Always initialize at declaration (`int m_health = 100;`). C++ doesn't zero-init members of a class with a user-provided constructor. This is the kind of bug that "works" for months.

Related: `[[maybe_unused]]` or delete it. Clang will warn you about unused private fields — and your Android build *is* clang, so this would have surfaced there.

### 7. `m_body` is a non-owning pointer, but your class is copyable

`m_body` is created by `world.CreateBody(...)`. The **world** owns it. Your class owns nothing.

Default copy constructor will happily copy the pointer:

```cpp
Player a(world);
Player b = a;      // b.m_body == a.m_body — two objects, one physics body
```

Two `Draw()` calls, one body. And when `a` dies, `b` points at a body whose owner is confused.

**Rule:** state ownership explicitly and mechanically.

```cpp
BaseObject(const BaseObject&) = delete;
BaseObject& operator=(const BaseObject&) = delete;
```

Or, if you need copies, use `std::unique_ptr` for owned things and a documented raw pointer for non-owning things. Here: non-owning → `b2Body*` is correct, non-copyable is correct.

### 8. Destruction order — you got it right by accident, know why

```cpp
b2World world(gravity);   // constructed 1st, destroyed LAST
Player player(world);     // constructed 2nd, destroyed FIRST
```

Locals are destroyed in **reverse** order of declaration. So `player` dies while `world` is still alive — correct. Reverse those two lines and you have a dangling body living inside the world. This "declaration order = lifetime" rule is the reason C++ code often looks oddly ordered. It's not arbitrary.

### 9. `Player::Draw` is a copy of `BaseObject::Draw`

Byte-for-byte identical. If you want the base behavior, don't redefine it — and if you redefine it to extend it, call the parent:

```cpp
void Player::Draw() {
    BaseObject::Draw();               // then, e.g.
    DrawRectangleRec(healthbar, GREEN);
}
```
Or delete `Player::Draw` entirely. Duplication today = two places to fix the y-flip bug tomorrow.

### 10. `#define SCALE 50.0f` in `main.cpp` — unused, and wrong tool

You defined it, never used it (you use `config::SCALE` from `core/Config.h`, which is the *right* thing). Delete it. Macros ignore scope, ignore namespaces, ignore types, and can't be debugged. C++ exists partly to replace them: `inline constexpr float SCALE = 50.0f;` in a header.

Same for `main(void)` → `int main()`. `(void)` is C idiom; in C++ an empty parameter list already means "no parameters".

### 11. `using namespace bootstrap::core::config;` *inside a function*

Today: harmless. The habit is what matters — in a header at file scope it poisons every file that includes it, and `config` is a name you'll eventually collide with. Write `config::SCALE`, `config::WINDOW_HEIGHT`. Six extra characters, zero surprises.

### 12. `this->` on every member

`this->size`, `this->m_body->GetPosition()`. `this->` is only needed when a parameter or local shadows the member (`void SetPosition(b2Vec2 position) { this->position = position; }`). Everywhere else it's visual noise that hides the real problem: the members are public and being poked from outside.

### 13. Magic numbers scattered in logic

`100.0f`, `-100.0f`, `10000`, `0.2f`, `1.0f`, `8`, `3`, `1.0f/60.0f`. Put tuning values in `core/Config.h` (or better, a `config::physics` sub-namespace once there are more than a handful). You will tune these a hundred times; hunting them across files is pure tax.

Also: `b2Vec2(0, 10000)` — integer literals converting to float. Harmless, but write `0.0f` / `10000.0f`. Turn on `-Wconversion` later and it becomes silence instead of a warning storm.

### 14. Force vs impulse for a jump

```cpp
if (IsKeyPressed(KEY_SPACE))
    m_body->ApplyForceToCenter(b2Vec2(0, 10000), true);
```

`IsKeyPressed` is true for **one frame**. A force is meant to be applied continuously over time; applying it for one frame is really an impulse. Use `ApplyLinearImpulseToCenter(b2Vec2{0.0f, +J}, true)` — and note an impulse of `10` on a 1 kg body gives the same velocity as `20` on a 2 kg body, while `ApplyForce` produces an acceleration that *doesn't* depend on mass. That difference is the whole point of physics engines; it's worth internalizing now rather than after your jump feels wrong for heavy objects.

### 15. Fixed timestep vs frame time

```cpp
float timeStep = 1.0f / 60.0f;
world.Step(timeStep, 8, 3);
```

`SetTargetFPS(60)` is a *request*. A slow frame (shader compile, window drag, GC-free but still) means real time advanced more than your step. Box2D wants a **fixed** step for stability, so the correct pattern is an accumulator:

```cpp
constexpr float FIXED_DT = 1.0f / 60.0f;
float accumulator = 0.0f;
...
accumulator += GetFrameTime();
while (accumulator >= FIXED_DT) { world.Step(FIXED_DT, 8, 3); accumulator -= FIXED_DT; }
```

(Clamp `GetFrameTime()` to something like 0.25 s so a debugger breakpoint doesn't trigger 400 steps and a spiral of death.) Also move `timeStep`/`velocityIterations`/`positionIterations` out of the loop — they're constant. Declaring constants inside a hot loop that never changes is a smell that says "I haven't thought about which values are data and which are configuration".

### 16. `std::cout << "roblox"` in the input path

Debug prints inside a per-frame input handler will spam the terminal and, on some platforms, tank your frame rate. Use raylib's `TraceLog(LOG_DEBUG, ...)` (compiled out-ish by level, goes through the same pipeline as everything else) and delete the joke prints before they become permanent. Constructor prints are useful while learning — just keep them behind a level you can turn off.

### 17. Include hygiene

```cpp
// BaseObject.cpp
#include <iostream>
#include "player/Player.h"     // <-- why?
#include "raylib.h"
```

`BaseObject.cpp` includes `Player.h` but never mentions `Player`. That's a copy-paste leftover, and it's dangerous: it creates a *fake* dependency that will later cause include cycles. The rule that prevents 90% of this:

> **Every `.cpp` includes its own header first, then whatever else it needs, alphabetically or grouped.**

```cpp
#include "base_object/BaseObject.h"
```

Own-header-first is self-checking: if the header isn't self-sufficient (missing an `#include`), you find out instantly instead of in some other translation unit.

And `main.cpp` includes `<iostream>` but never uses it. Cheap to remove; free compile time.

Choices like `#pragma once` vs include guards: you mix both (`#pragma once` in new files, `#ifndef` in `Platform.h`/`Config.h`). Pick one. `#pragma once` is supported by every compiler you target (GCC/Clang/MSVC) and can't produce typo-bugs like mismatched guard names.

---

# Part 3 — Build system issues (these will hurt you silently)

### 18. Your warnings are not on for your own game code

This is the most impactful finding of the whole review:

```
Platform.cpp -> -Wall -Wextra -Wpedantic -std=gnu++17
main.cpp     -> -std=gnu++17        ← no warnings
Player.cpp   -> -std=gnu++17        ← no warnings
```

You put `-Wall -Wextra -Wpedantic` on `game_objects`, which contains `Platform.cpp` only. `main.cpp`, `Player.cpp`, and every future entity file compile **silent**. A C++ compiler with warnings off is not "C++ without nagging" — it's "C++ without the error messages you paid for".

Fix properly with an interface target so it can never be forgotten again:

```cmake
add_library(project_warnings INTERFACE)
if(NOT MSVC)
    target_compile_options(project_warnings INTERFACE -Wall -Wextra -Wpedantic -Wshadow)
endif()
target_link_libraries(game PRIVATE project_warnings)
target_link_libraries(game_objects PRIVATE project_warnings)
```

### 19. `-std=gnu++17` instead of `-std=c++17`

`set(CMAKE_CXX_STANDARD 17)` without `set(CMAKE_CXX_EXTENSIONS OFF)` gives you **GNU** C++: non-standard extensions leak in, code compiles on GCC and dies on MSVC. Add:

```cmake
set(CMAKE_CXX_EXTENSIONS OFF)
```

### 20. Two sources of truth for the version

`configure_file(Version.h.in)` generates `APP_VERSION` from `project(... VERSION 0.0.0)`. Then separately:

```cmake
target_compile_definitions(game PRIVATE APP_VERSION="0.0.0")
```

Two independent "0.0.0"s. Bump the project version, forget the define, and a stale value silently wins in some TUs. Delete the `compile_definitions` line — `Version.h` already exists and is tested.

Also dead leftovers: `THEWORD_VERSION_SUFFIX` and `project(ProjectBootstrap)` in a repo called `aSideProject` — copy-paste from `TheWord`. Cheap to clean, and it teaches you to read your own CMake as prose.

### 21. `cmake_minimum_required(3.16)` vs presets requiring 3.21 vs `DOWNLOAD_EXTRACT_TIMESTAMP` needing 3.24

Three different minimums in one project. That means someone on 3.16 passes configuration and then behaves differently. Pick the real minimum (your presets already say 3.21/3.24 — so say 3.24) and let it fail loudly and early instead of mysteriously.

### 22. `game_test` doesn't link box2d

`link.txt` for `game_test` contains `-lraylib` and no box2d. It links today only because your tests don't touch physics. The moment you write a test for `BaseObject` or `Player`, you get undefined references to `b2World`. Your `docs/` calls the object-library pattern "shared sources compiled once for both targets" — the *usage requirements* need to match too, so put `box2d` and `raylib` on `game_objects` as `PUBLIC`, or repeat them for both executables.

---

# Part 4 — Build the feedback loop (this is the actual skill)

Being new to C++ is mostly about *not* having feedback. Everything above is cheap to prevent and expensive to discover. Concretely, in priority order:

1. **Compile after every meaningful edit.** `cmake --build build` on a warm Ninja dir is ~1 s. The longer you go without compiling, the more unrelated errors pile up and the harder each one is to attribute. You just experienced a 14-error wall whose cause was one design decision.
2. **Warnings on, everywhere**, and treat them as errors in debug (`-Werror` at least in `build-debug`). If your own build nags you into fixing things immediately, you never carry debt.
3. **Sanitizers in the debug preset** — your docs say "optional AddressSanitizer" but nothing wires it. It's four lines and it turns "mysterious crash / garbage value" into a precise report with a line number:
   ```cmake
   target_compile_options(game PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
   target_link_options(game PRIVATE -fsanitize=address,undefined)
   ```
   Do this *before* you have 2000 lines. Then `delete p` through a base without a virtual destructor is a loud error, not a coin flip.
4. **`clang-tidy`** — you already export `compile_commands.json`, which is exactly what it needs. It catches the "copyable class holding a raw owning-ish pointer", the uninitialized member, the unnecessary `this->`, the implicit int→float. That's a reviewer for free, and it's *your* code being reviewed, which is the whole spirit of this project.
5. **Declare things where they're checked**: `override`, `const`, `explicit` on single-arg constructors (`explicit Player(b2World&)`), `constexpr` instead of `#define`, `const` on methods that don't mutate. Each of these is you asking the compiler to catch a specific mistake.
6. **Test the headless logic, not the window.** `tests/test_main.cpp` opens a raylib window and skips via `$DISPLAY` — a smell. Physics math (world→screen transform, health, spawn positions) should be testable with no window at all. Keep the raylib-dependent code thin enough (it already is, in `core/Platform.cpp`) that tests never need a display. `CHECK(1 + 1 == 2)` is not a test; delete it.
7. **Turn off the AI for this and keep it off** — per your own AGENTS.md. The value here is exactly the loop of *guess → compile → be wrong → understand*. Everything above is learnable in a weekend at this pace.

---

# Part 5 — Suggested fix order

Do it in this sequence; each step unlocks the next.

1. `rm -rf build`, then `cmake --preset default && cmake --build --preset default`. Decides the generator question permanently.
2. Add `src/base_object/BaseObject.cpp` and `src/wall/Wall.cpp` to `CMakeLists.txt`. (Expect the linker to now complain about `BaseObject` — no, that's step 2 fixing it. But expect *new* warnings once step 3 is done.)
3. Wire `-Wall -Wextra -Wpedantic` onto **every** target via the interface library, `CMAKE_CXX_EXTENSIONS OFF`. Rebuild and read the warnings — they'll corroborate items 6, 10, 12, 13 above.
4. Redesign `BaseObject`'s constructor to take a description parameter (Bug 1), add `virtual ~BaseObject() = default;`, delete copy operations. Rewrite `Player` and `Wall` on top of it. This is the big one; take your time, it's the lesson.
5. Declare `void Update() override;` in `Player.h`, make `BaseObject::Update()` virtual (or drop it).
6. Delete duplicated `Player::Draw`, the unused `#define SCALE`, `#include "player/Player.h"` in `BaseObject.cpp`, unused `<iostream>`, the `APP_VERSION` compile definition, `THEWORD_VERSION_SUFFIX`.
7. Fix the half-extent vs full-size mismatch (item 5) — expect your collision box to shrink by half, that's correct.
8. Then, and only then, gameplay: give `Wall` a real body so the player has a floor, and replace the force-jump with an impulse + a ground check.

I haven't modified anything — both because `AGENTS.md` forbids me writing non-`.md` files, and because I'm in Plan mode. And honestly, step 4 is the one thing you should type yourself. Want me to go deeper on any single item — the ownership/pointer model, the fixed-timestep loop, or the CMake target structure?
