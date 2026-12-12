---
name: Mario-like 2D Engine
overview: Build a study-focused 2D game engine in C++ with OpenGL that can run a Mario-style platformer, with architecture documentation and modern C++ application practices.
todos:
  - id: architecture-docs
    content: Write engine architecture documents covering layers, subsystems, data flow, and study goals
    status: completed
  - id: repo-scaffold
    content: Scaffold C++/OpenGL project with CMake, folder layout, and coding standards once a dedicated GitHub repo exists
    status: completed
  - id: core-loop
    content: Implement window, OpenGL context, main loop, timing, and input
    status: completed
  - id: rendering-ecs
    content: Implement 2D sprite rendering and a lightweight entity/component layout for the player and tiles
    status: completed
  - id: platformer-prototype
    content: Build a small Mario-like level slice (run, jump, solid tiles, camera follow)
    status: completed
  - id: build-hardening
    content: Per-layer include folders so upward includes fail to compile; sync assets every build
    status: completed
  - id: gameplay-extensions
    content: Jump buffer + coyote time, ? blocks and bricks, Goombas and coins, flag goal, title/game over/course clear modes with HUD
    status: completed
---

# Mario-like 2D Engine Plan

## Goals
- Study game engine architecture through a working 2D Mario-style game
- C++ and OpenGL only for the runtime
- Durable architecture docs in the Project Library
- Modern C++ practices (CMake, RAII, clear module boundaries, tests where useful)

## Approach
1. Document the intended architecture before locking implementation details
2. Scaffold a clean C++ project in a dedicated repository
3. Grow the engine bottom-up: platform → render → scene/entities → gameplay
4. Keep the first playable slice small so architecture stays visible

## Constraints
- Needs a dedicated GitHub repository (not the existing Grant Management System repo)
- Prefer readable study code over premature optimization
