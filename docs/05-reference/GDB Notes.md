# GDB Notes

> Status: Reference

## What GDB is

**GDB** (GNU Debugger) is a program that runs another program under observation. It can
stop that program at any instruction, show you the source line it is on, print the value
of any variable, and then let it continue.

It matters because of what a crash gives you on its own:

```
Segmentation fault (core dumped)
```

That is all. No file, no line, no variable. GDB turns that into:

```
Program received signal SIGSEGV, Segmentation fault.
0x0000555555558d19 in b2Body::CreateFixture (this=0x0, def=0x7fffffffd8a0)
    at b2_body.cpp:672
672         if (m_world->IsLocked() == true)
```

Now you know *where* it died and *what* the pointer was. That is the whole value.

GDB does **not** read your source. It reads the compiled binary and its **debug symbols**.
That is why the build matters:

```bash
cmake --preset debug          # Debug: -g, no optimization
ninja -C build-debug
gdb -q ./build-debug/game
```

| Build | What gdb can show you |
|-------|----------------------|
| `build-debug/` (`-g`, `-O0`) | file, line, variable names and values, clean backtraces |
| `build/` (`-O3`, no `-g`) | raw addresses, `??`, `<optimized out>` |

**Debug the unoptimized build.** With `-O3` the compiler inlines your constructor into
`main` and deletes variables it considers unused, so the debugger shows you a program
that no longer resembles your source.

---

## The mental model

GDB gives you three verbs. Every command belongs to one of them.

| Verb | Question it answers | Commands |
|------|--------------------|----------|
| **Control** | "run / keep running / advance one step" | `run`, `continue`, `next`, `step`, `finish` |
| **Locate** | "where am I, and who called me?" | `bt`, `frame`, `up`, `down`, `list` |
| **Inspect** | "what is the value of this?" | `p`, `info locals`, `info args`, `x` |

The workflow is always the same shape: **locate → inspect → conclude → fix**. Not guess.

---

## The five commands that solve most crashes

Start with `run`. When it stops:

```
(gdb) bt              # 1. the call chain
(gdb) frame 0         # 2. the frame where it died
(gdb) info args       # 3. what did it receive?
(gdb) up              # 4. one frame up — usually where the bug lives
(gdb) p m_body        # 5. what is the value?
```

Then `q` to quit.

### Worked example: a null pointer

```cpp
// BaseObject.cpp
19:  b2Body* body = world.CreateBody(&bodyDef);   // result stored in a LOCAL
31:  m_body->CreateFixture(&fixtureDef);          // m_body is still nullptr
```

```
$ gdb -q ./build-debug/game
(gdb) run
Program received signal SIGSEGV, Segmentation fault.
0x0000555555558d19 in b2Body::CreateFixture (this=0x0, def=0x7fffffffd8a0)
    at b2_body.cpp:672
672         if (m_world->IsLocked() == true)

(gdb) bt
#0  b2Body::CreateFixture (this=0x0, def=0x7fffffffd8a0) at b2_body.cpp:672
#1  BaseObject::BaseObject (this=0x7fffffffd910, world=..., desc=...) at BaseObject.cpp:31
#2  Player::Player (this=0x7fffffffd910, world=...) at Player.cpp:9
#3  main () at main.cpp:54

(gdb) frame 1
#1  BaseObject::BaseObject (...) at BaseObject.cpp:31
31          m_body->CreateFixture(&fixtureDef);

(gdb) p m_body
$1 = (b2Body *) 0x0
```

Read the backtrace as a sentence: *main called Player's constructor, which called
BaseObject's constructor, which called CreateFixture with `this=0x0`.* The crash site
(frame 0) is where the mistake **detonated**. The mistake is in **frame 1**.

A null `this` is the giveaway: a member function was called through a null pointer.

---

## Locate: `bt`, `frame`, `up`, `down`, `list`

### `bt` — backtrace

Prints the **call stack**: every active function call, innermost first.

```
(gdb) bt
#0  b2Body::CreateFixture (this=0x0, ...) at b2_body.cpp:672     ← innermost: where it stopped
#1  BaseObject::BaseObject (...) at BaseObject.cpp:31
#2  Player::Player (...) at Player.cpp:9
#3  main () at main.cpp:54                                       ← outermost: where it started
```

- **Frame numbers start at 0 = the innermost call.**
- Each line shows: `#N` · address · function name · arguments · `file:line`.
- Read it **bottom-up** to reconstruct the story: how did execution get here?
- Arguments are printed for you — often the answer is already visible (`this=0x0`).

Variants:

| Command | Use |
|---------|-----|
| `bt` | the usual: full chain, one line per frame |
| `bt 5` | only the innermost 5 frames |
| `bt full` | every frame **plus all its local variables** — heavy, but complete |
| `bt -` | only the outermost frames (bottom of the stack) |

### `frame N` — switch to a frame

Every other inspection command (`p`, `list`, `info locals`) works on the **selected
frame**. `bt` doesn't change it; `frame` does.

```
(gdb) frame 1          # select BaseObject's constructor
(gdb) p m_body         # now reads frame 1's m_body
```

Shorthand: `f 1`.

### `up` / `down` — move one frame

`up` = toward the caller (older frame). `down` = toward the callee (newer frame).

```
(gdb) frame 0
(gdb) up            # → frame 1
(gdb) up            # → frame 2
(gdb) down          # → back to frame 1
```

`up`/`down` are exactly `frame N±1`. Learn `up` first: **when you land in a library
function, `up` is how you get back to your own code.** You will use it in almost every
crash.

### `list` — show source

Prints ~10 lines around the **selected frame's** current line. This is how you see the
code without leaving the debugger.

| Command | Shows |
|---------|-------|
| `list` | around the current line |
| `list -` | the 10 lines **before** the previous `list` window |
| `list 25,40` | an explicit line range in the current file |
| `list BaseObject.cpp:31` | a specific location |
| `list BaseObject::Draw` | a function by name |

`list` follows `frame`/`up`/`down`, so the sequence `bt` → `up` → `list` is the fastest
way to go from "crash in a library" to "the offending line of my code".

---

## Inspect: `p` and friends

| Command | Meaning |
|---------|---------|
| `p m_body` | print a variable |
| `p *this` | dump the whole object |
| `p desc.halfSize` | member of a struct |
| `p/x value` | print in hex |
| `p arr[3]` | element of an array |
| `info locals` | **all** locals of the current frame |
| `info args` | the parameters of the current frame |
| `x/4gx $rsp` | read 4 8-byte words of raw memory from the stack pointer |
| `x/i $pc` | disassemble the faulting instruction |

`info locals` is the workhorse when you don't yet know which variable to blame.

To call a function while stopped (careful, side effects are real): `p player.Health()`.

---

## Breakpoints: stopping *before* the crash

`run` alone only stops when something goes wrong. Breakpoints stop it on purpose.

```
(gdb) break BaseObject.cpp:31        # stop at a line
(gdb) break BaseObject::Draw         # stop at a function
(gdb) break main                     # stop at program start
(gdb) run                            # runs until the first breakpoint
```

Then move through the program:

| Command | Does |
|---------|------|
| `next` (`n`) | execute the next line, **over** function calls |
| `step` (`s`) | execute the next line, **into** function calls |
| `finish` | run until the current function returns |
| `continue` (`c`) | resume until the next breakpoint or crash |
| `delete 1` | remove breakpoint 1 |
| `info break` | list breakpoints |
| `disable 1` / `enable 1` | toggle without deleting |

**`watch` — the command people forget and shouldn't.** It stops the moment a value
changes, no matter who changes it:

```
(gdb) watch m_body
(gdb) run
Hardware watchpoint 2: m_body
Old value = (b2Body *) 0x0
New value = (b2Body *) 0x5555557a1b40
```

For "who overwrote this?" there is nothing better. In the null-pointer example above,
`watch m_body` + `run` would have shown that `m_body` is **never** written at all —
which is exactly the bug.

---

## Quality of life

```
gdb -q ./build-debug/game      # -q: skip the banner
gdb -tui ./build-debug/game    # split screen: source above, prompt below
```

Inside gdb:

| Command | Does |
|---------|------|
| `set print pretty on` | indent structs and arrays |
| `set pagination off` | no `--More--` prompts |
| `set confirm off` | don't ask before quitting |
| `help <command>` | built-in docs, e.g. `help bt` |
| `q` | quit |

Put the first three in `~/.gdbinit` so they are always on.

---

## Crashes you can't reproduce under gdb

Enable core dumps, then inspect the corpse:

```bash
ulimit -c unlimited            # per shell, allow core files
./build-debug/game             # crashes, writes ./core
gdb ./build-debug/game core    # same bt/frame/p workflow, after the fact
```

On systemd systems you don't need the file:

```bash
coredumpctl list               # recent crashes
coredumpctl gdb                # open the newest under gdb
```

## When gdb isn't the right tool: AddressSanitizer

GDB only helps if the program **crashes**. Many memory bugs don't — they corrupt
something quietly and surface later, or never. AddressSanitizer (enabled in the Debug
build) catches the illegal access at the moment it happens, with the allocation and free
history:

```
==12345==ERROR: AddressSanitizer: heap-use-after-free on address 0x602000000010
READ of size 8 at 0x602000000010 thread T0
    #0 0x... in Player::Update() player/Player.cpp:28
freed by thread T0 here:
    #0 0x... in operator delete
    #1 0x... in Scene::~Scene() scene/Scene.cpp:12
```

Rule of thumb: **run under ASan first** (it reports precisely), use **gdb when ASan
reports nothing** or when you need to step through logic.

---

## Cheat sheet

```
BUILD      cmake --preset debug && ninja -C build-debug
START      gdb -q ./build-debug/game

CONTROL    run (r)   continue (c)   next (n)   step (s)   finish
LOCATE     bt        bt full        frame N (f)   up   down   list   list -
INSPECT    p X       p *this        info locals   info args   x/4gx $rsp
STOP       break file:line   break func   watch X   delete N   info break
QUIT       q

CRASH      run → bt → frame 0 → info args → up → p <suspect> → list
```

## See Also

- `docs/06-ops/Build Guide.md` — build presets and flags
- `docs/05-reference/C++ Review Notes.md` — the build/warning/sanitizer setup these notes assume
- `docs/05-reference/Raylib Notes.md` — raylib APIs used by the game loop
