# Game Engine 2D Study

Study-focused **Mario-like 2D engine** in C++20 and OpenGL. The goal is a readable layered architecture you can learn from — not a commercial engine.

This repository has the **scaffold** plus an **engine core loop**: CMake layer libraries, RAII window/context, fixed-timestep simulation ticks, and keyboard input with edge detection. The window still clears to a solid color; sprites and the Mario slice come later.

## Architecture (layers)

Dependencies point downward only. Gameplay never talks to OpenGL or GLFW directly.

```
Application  →  Gameplay  →  Scene/World  →  Assets  →  Renderer  →  Platform
```

| CMake target       | Folder                         | Role                                      |
|--------------------|--------------------------------|-------------------------------------------|
| `mario_platform`   | `src/platform`, `include/mario/platform` | Window, context, input, time (GLFW) |
| `mario_render`     | `src/render`                   | Clear / future sprite batch + shaders     |
| `mario_assets`     | `src/assets`                   | Texture/level load stubs                  |
| `mario_world`      | `src/world`                    | Entity + component stores                 |
| `mario_game`       | `src/game`                     | Player / tile map stubs                   |
| `mario_app`        | `src/app`                      | Init order, fixed timestep, main loop     |
| `mario` (exe)      | `src/main.cpp`                 | Entry point                               |

## Requirements

- CMake **3.20+**
- A C++20 compiler (GCC 10+, Clang 12+, or MSVC 2019+)
- OpenGL 3.3 capable drivers
- On Linux: **X11** development packages so GLFW can build (Wayland is disabled
  in this repo’s CMake to avoid a `wayland-scanner` dependency)  
  Example (Debian/Ubuntu):  
  `sudo apt install build-essential cmake libgl1-mesa-dev xorg-dev`

GLFW is fetched automatically via CMake `FetchContent`. Glad (OpenGL 3.3 Core loader) is vendored under `external/glad/`.

## Build

Out-of-source builds only. If a previous configure failed (e.g. missing
`wayland-scanner`), delete that build directory first and re-run cmake:

```bash
rm -rf build build-release
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j
```

Release:

```bash
cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release
cmake --build build-release -j
```

## Run

```bash
./build/mario
```

You should see a window cleared to a solid blue-ish color. Press **Escape** or close the window to exit.

Input (core loop; gameplay not wired yet): **A/←** left, **D/→** right, **Space/W/↑** jump, **Esc** quit.

## Layout

```
.
├── CMakeLists.txt
├── cmake/                 # Shared CMake helpers (warnings)
├── external/glad/         # Vendored OpenGL loader
├── assets/                # Runtime data (textures, levels) — not compiled in
├── include/mario/         # Public headers per layer
├── src/                   # Implementations + main.cpp
├── tests/                 # Reserved for Catch2/GoogleTest later
└── docs/                  # Local notes / links to Project architecture docs
```

## Coding conventions

- Format with the root `.clang-format` (LLVM-based, 100 columns, C++20).
- Prefer RAII for window and GPU resources; move-only owners.
- Keep GLFW/OpenGL `#include`s out of `game/` and `world/` headers.
- See Project Library docs (`architecture.md`, `cpp-practices.md`) for the full design.

## Status

Core loop is in place (fixed timestep + input edges). Not yet implemented: sprite batching, texture loading, tile collision, camera follow, or a playable level.
