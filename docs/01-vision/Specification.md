# Project Specification

## Overview

I want to build a very simple game with few mechanics and try to make as small and polished as possible. 
My first idea is to make a 2D roguelike game where you fight and dodge enemies. No upgrades, no boosts, no weapons. The difference would be to make it a vertical 2D platformer instead of top down like most roguelikes are.

The enemies however would just fly straight towards the player.
To attack enemies, one button, one attack that can be directed 8 way.
One dash as a double jump
Procedurally generated platforms that go up to a certain height and infinite horizontal world.

I will pivot a little more towards the titanfall/intertia shooter where movement and physics actually plays a big role. It would be at least nice to have a destructable environment or interactible stuff since we have Box2D, but the general idea is to have good feeling movement and feedback. If I can make something very simple fun, thats good game design

For example, using inertia as a weapon, having some melee attack that scales with speed. That's interesting. A powerup/mechanic that makes you heavier, but since you're haevier you have more inertia, it just takes more time to build it up. These are just interesting ideas.
;


## Overview

**ProjectBootstrap** is a starter template for Raylib + C++20 projects with cross-platform build targets (Linux desktop, Android, WebAssembly, Windows).

**Tech Stack:** C++20, Raylib 5.0, CMake, doctest

## Design Goals

1. **Zero system dependencies** for core rendering — raylib fetched via CMake FetchContent
2. **Multi-platform from day one** — single codebase, six build presets
3. **Testable** — doctest unit tests + xdotool integration tests
4. **AI-friendly** — structured docs, memory system, agent workflow conventions
5. **Mobile-first mindset** — Android NDK + WASM builds ready to go

## Build Targets

| Platform | Target | Output |
|----------|--------|--------|
| Linux Desktop | `cmake --preset default` | `build/game` |
| Linux Debug | `cmake --preset debug` | `build-debug/game` |
| Android x86_64 | `cmake --preset android-x86_64` | `libgame.so` -> APK |
| Android arm64 | `cmake --preset android-arm64` | `libgame.so` -> APK |
| WebAssembly | `cmake --preset wasm` | `build-wasm/game.html` |
| Windows MinGW | `cmake --preset windows-mingw` | `build-windows/game.exe` |
