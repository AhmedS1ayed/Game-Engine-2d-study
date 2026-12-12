# Game Engine 2D Study

Study-focused **Mario-like 2D engine** in C++20 and OpenGL. The goal is a readable layered architecture you can learn from — not a commercial engine.

This repository has a **playable level**: a batched OpenGL sprite renderer, PNG textures through an atlas, bitmap-font text, a text level format, a lightweight entity/component world, run + jump (with jump buffering and coyote time), tile collision, `?` blocks and bricks, Goombas and coins, a flag to finish, lives, and a title / game over / course clear flow — all on an interpolated fixed-timestep loop with a following camera.

## Architecture (layers)

Dependencies point downward only. Gameplay never talks to OpenGL or GLFW directly.

```
Application  →  Gameplay  →  Scene/World  →  Assets  →  Renderer  →  Platform
```

| CMake target       | Folder                         | Role                                      |
|--------------------|--------------------------------|-------------------------------------------|
| `mario_platform`   | `src/platform`                 | Window, context, input, time, asset path (GLFW) |
| `mario_render`     | `src/render`                   | Shader, Texture2D, SpriteBatch, Camera2D, atlas UVs, bitmap text |
| `mario_assets`     | `src/assets`                   | PNG → texture cache (stb_image), text level parser |
| `mario_world`      | `src/world`                    | Entity ids + dense component arrays       |
| `mario_game`       | `src/game`                     | Player controller, tile collision, enemies, contacts, camera follow, level session, draw |
| `mario_app`        | `src/app`                      | Init order, fixed timestep, main loop, game modes + HUD (`GameFlow`) |
| `mario` (exe)      | `src/main.cpp`                 | Entry point                               |

Each layer keeps its public headers in its own `src/<layer>/include/mario/<layer>/` folder and
exposes only that folder. Layer-to-layer links are `PUBLIC`, so a layer can include headers of the
layers below it but never above; GLFW, glad and stb are linked `PRIVATE`, so nothing above
`assets` can include them. Both rules are compile errors, not conventions.

## Requirements

- CMake **3.20+**
- A C++20 compiler (GCC 10+, Clang 12+, or MSVC 2019+)
- OpenGL 3.3 capable drivers
- On Linux: **X11** development packages so GLFW can build (Wayland is disabled
  in this repo’s CMake to avoid a `wayland-scanner` dependency)  
  Example (Debian/Ubuntu):  
  `sudo apt install build-essential cmake libgl1-mesa-dev xorg-dev`

GLFW and Catch2 are fetched automatically via CMake `FetchContent`. Glad (OpenGL 3.3 Core loader) and `stb_image.h` are vendored under `external/`.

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

CMake writes `build/compile_commands.json` (`CMAKE_EXPORT_COMPILE_COMMANDS` is on).
**clangd** uses that file for go-to-definition, hover, and diagnostics.

### Editor (Cursor / VS Code)

1. Install the **clangd** extension (`llvm-vs-code-extensions.vscode-clangd`). The workspace
   recommends it via `.vscode/extensions.json`.
2. Open this folder as the workspace root (so `.clangd` and `.vscode/settings.json` apply).
3. Configure and build once so `build/compile_commands.json` exists (commands above).
4. Reload the window if go-to-definition still misses symbols after the first build.

Workspace settings disable Microsoft **C/C++** IntelliSense to avoid conflicting with clangd.
`.clangd` points the language server at the `build/` compilation database.

## Run

```bash
./build/mario
```

You start on the title screen; press **Enter** to play. Controls: **A/←** left, **D/→** right,
**Space/W/↑** jump (release early for a shorter jump), **Esc** quit.

Stomp Goombas from above; touching one from the side, or falling into a pit, costs a life
(3 per game). Hit `?` blocks from below for coins and touch the flag to clear the course.

If `assets/textures/atlas.png` is missing, the game falls back to coloured rectangles; without
`font.png` it just skips text.

## Tests

Unit tests cover pure logic only (no window or GL): fixed timestep, tile map, collision,
level parsing, jump feel, blocks, enemies and contacts, a headless level session, game-mode
transitions, atlas UVs, text, camera, and the world store.

```bash
ctest --test-dir build --output-on-failure
```

Disable with `-DMARIO_BUILD_TESTS=OFF` to skip fetching Catch2.

## Assets

- `assets/levels/level1.txt` — hand-authored grid: `#` ground, `B` brick, `?` question block,
  `G` Goomba, `o` coin, `F` flag top, `|` flagpole, `P` player spawn, `.` empty, `;` comment
  lines. The bottom line is y = 0.
- `assets/textures/atlas.png` (16×16 frames) and `font.png` (8×8 glyphs) — generated by
  `python3 tools/make_atlas.py`. Frame order and charset live in
  `src/game/include/mario/game/sprite_frames.hpp`.

Every build syncs `assets/` next to the binary, so after editing a level just rebuild.

## Layout

```
.
├── CMakeLists.txt
├── cmake/                 # Shared CMake helpers (warnings)
├── external/              # Vendored glad (GL loader) and stb_image
├── assets/                # Runtime data (textures, levels) — not compiled in
├── src/<layer>/           # One folder per layer: .cpp files + include/mario/<layer>/ headers
├── src/main.cpp           # Entry point
├── tests/                 # Catch2 unit tests (no GL needed)
├── tools/                 # Asset generators (atlas, font)
└── docs/                  # Architecture, practices, context, subsystem map, plan
```

## Coding conventions

- Format with the root `.clang-format` (LLVM-based, 100 columns, C++20).
- Prefer RAII for window and GPU resources; move-only owners.
- Keep GLFW/OpenGL `#include`s out of `game/` and `world/` headers.
- See [`docs/architecture.md`](docs/architecture.md) and [`docs/cpp-practices.md`](docs/cpp-practices.md) for the full design.

## Status

All milestones in [`docs/plan.md`](docs/plan.md) are done: scaffold, core loop, sprite rendering +
entity/component layout, the playable slice, and the gameplay extensions (jump assists, blocks,
enemies and coins, game modes).
