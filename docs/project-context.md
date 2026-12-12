# Project Context

Lasting goals, constraints, and decisions for Ahmed Sayed’s study-focused Mario-like 2D game engine.

Plan: [plan.md](./plan.md). Architecture: [architecture.md](./architecture.md). C++ practices: [cpp-practices.md](./cpp-practices.md). Subsystems: [subsystem-map.md](./subsystem-map.md).

## Goals

- Learn **game engine architecture** by building a small, working 2D Mario-style platformer.
- Prefer **readable structure and teaching clarity** over feature completeness or commercial polish.
- Produce **durable Project Library docs** (this folder) that stay accurate as code grows.
- Apply **modern C++** habits: CMake modules, RAII, clear boundaries, light tests where they teach.

## Tech stack

| Area | Choice |
|------|--------|
| Language | C++ (target C++20) |
| Graphics | OpenGL (desktop), 2D orthographic sprites |
| Window / input | GLFW (expected) |
| Build | CMake, out-of-source builds |
| Assets | External files (PNG / atlas, text levels); stb_image or equivalent for decode |

Runtime stays C++ + OpenGL. No scripting language and no alternate renderer in v1.

## Constraints

- This is a **learning project**, not a shipping commercial engine.
- Needs a **dedicated GitHub repository** when code is scaffolded — do not place the engine inside an unrelated existing repo (e.g. Grant Management System).
- Prefer **study-visible code** over premature optimization, multithreading, or large third-party frameworks that hide the architecture.
- First playable slice stays small: run, jump, solid tiles, camera follow.

## Decisions captured so far

| Decision | Choice | Why |
|----------|--------|-----|
| Doc-first | Architecture and practices written before locking implementation | Keeps layers intentional; matches the plan’s approach |
| Layering | Platform → Render → Assets → World → Gameplay → App | Clear dependency direction for teaching |
| Object model | Lightweight entity + component arrays, not inheritance trees or a full ECS library | Fits a 2D platformer study; data flow stays visible |
| Tiles | Grid / `TileMap` outside ECS | Solid collision stays simple and fast to reason about |
| Simulation | Fixed timestep | Stable platformer feel under variable FPS |
| Rendering | Batched textured quads + atlas | Honest OpenGL practice without overbuilding |
| Physics | Custom AABB vs tiles | Avoids Box2D complexity in v1 |
| Scope | No 3D, netcode, editor, or heavy audio in v1 | Protects focus on architecture |
| Repo | Dedicated repo when scaffolding starts | Clean history and CMake root |

## Planned work (from plan)

1. Architecture docs (this effort)
2. CMake / folder scaffold in a dedicated repo
3. Window, context, main loop, timing, input
4. 2D sprite rendering + lightweight entity/component layout
5. Small Mario-like level slice (run, jump, solids, camera)

## Non-goals (v1)

See [architecture.md](./architecture.md#deliberately-out-of-scope-for-v1) for the full list. In short: no commercial feature chase, no premature engine “platform,” no unrelated product code in the same repo.

## How to use these docs

- Update **architecture.md** when layer boundaries or the object model change.
- Update **cpp-practices.md** when CMake or tooling conventions settle in the real repo.
- Update **this file** when goals, stack, or hard constraints change — keep it short and factual.
