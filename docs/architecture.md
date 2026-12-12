# Engine Architecture

Study-focused architecture for a Mario-like 2D platformer built with C++ and OpenGL. The goal is a readable layered design you can learn from, not a commercial engine.

Related docs: [project-context.md](./project-context.md), [cpp-practices.md](./cpp-practices.md), [subsystem-map.md](./subsystem-map.md). Plan: [plan.md](./plan.md).

## High-level layers

Dependencies point downward only. Gameplay never talks to OpenGL or GLFW directly.

```
┌─────────────────────────────────────────┐
│  Application (loop, config, modes)      │
├─────────────────────────────────────────┤
│  Gameplay (player, camera, levels)      │
├─────────────────────────────────────────┤
│  Scene / World (entities, components)   │
├─────────────────────────────────────────┤
│  Assets (textures, levels, audio stubs) │
├─────────────────────────────────────────┤
│  Renderer (OpenGL 2D sprites, batches)  │
├─────────────────────────────────────────┤
│  Platform (window, context, input, time)│
└─────────────────────────────────────────┘
```

| Layer | Responsibility |
|-------|----------------|
| **Platform** | Window/OpenGL context (GLFW), keyboard/gamepad input, high-resolution clock, filesystem paths |
| **Renderer** | Shader programs, texture upload, sprite batching, orthographic camera matrices |
| **Assets** | Load PNG/atlas metadata and simple level files; cache handles; free on shutdown |
| **Scene / World** | Entity IDs, component stores, simple systems that iterate components |
| **Gameplay** | Player controller, tile collision, camera follow, win/lose, level load |
| **Application** | Init order, fixed-timestep loop, scene transitions (menu → play), clean shutdown |

## Recommended folder / module layout

CMake root with one executable and small static libraries per layer:

```
mario-2d-engine/
├── CMakeLists.txt
├── cmake/                  # Find modules, warnings helpers
├── external/               # Vendored or FetchContent deps (GLFW, glad, stb)
├── assets/                 # Runtime data (textures, levels) — not compiled in
│   ├── textures/
│   └── levels/
├── src/
│   ├── main.cpp
│   ├── app/                # Application loop, config, GameFlow (modes + HUD)
│   ├── platform/           # Window, Input, Time
│   ├── render/             # Shader, Texture, SpriteBatch, Camera2D, text
│   ├── assets/             # TextureCache, LevelLoader
│   ├── world/              # Entity, Component stores
│   └── game/               # PlayerController, TileMap, collision, enemies, LevelSession
│       (each layer: *.cpp plus include/mario/<layer>/*.hpp public headers)
├── tests/                  # Catch2
├── tools/                  # Asset generators
└── docs/                   # Architecture docs (this folder)
```

CMake targets:

- `mario_platform` → `mario_render` → `mario_assets` → `mario_world` → `mario_game` → `mario_app` → executable `mario`

Each target exposes only its own `src/<layer>/include` folder and links the layer below
`PUBLIC`, so `#include` edges are forced to follow that graph: including a higher layer's
header is a compile error. Third-party libraries (GLFW, glad, stb) are linked `PRIVATE` to the
lowest layer that needs them.

## Main loop and frame data flow

Use a **fixed simulation timestep** with interpolated (or last-state) rendering so physics stays stable at variable FPS.

```
init platform → create GL context → load assets → build world/level
while running:
  poll input
  accumulate real dt
  while accumulator >= FIXED_DT:
    gameplay systems (input → movement → collision → camera target)
    accumulator -= FIXED_DT
  build sprite draw list from world state
  clear → batch draw → swap buffers
shutdown (destroy GL resources via RAII, close window)
```

Typical per-frame data flow:

1. **Input** writes a snapshot (`InputState`: keys down/pressed this frame).
2. **PlayerController** reads input + tile map → updates `Transform` / `Velocity`.
3. **Collision** resolves AABB vs solid tiles; clamps position/velocity.
4. **CameraFollow** updates orthographic view from player position + level bounds.
5. **SpriteSystem** (or gameplay draw) emits `SpriteDraw` commands (texture, UV rect, world transform, layer).
6. **SpriteBatch** sorts by texture/layer, uploads vertex buffer, draws with one (or few) GL calls.

Frame data should be plain structs where possible; avoid hidden global mutable state beyond a single `AppContext` owned by `main`.

## Mapping a Mario-like game onto the engine

| Game concern | Engine mapping |
|--------------|----------------|
| Mario (player) | Entity with `Transform`, `Velocity`, `AABB`, `Sprite`, `PlayerTag` + `PlayerController` system |
| Ground / bricks / pipes | `TileMap` grid of solid/empty (and later decorative) cells; collision against solid cells |
| Camera | `Camera2D` orthographic; follow player X (and optionally Y) with clamp to level bounds |
| Sprites / animation | Texture atlas + frame UVs; simple flipbook component driven by facing/airborne state |
| Level | Text or JSON grid (e.g. characters → tile ids); loaded once into `TileMap` + spawn points |
| Enemies / coins (later) | Same entity model; separate systems; keep out of v1 if they clutter the architecture |

**Simple level format (v1 recommendation):** a line-oriented text grid:

```
################
#..............#
#..P...........#
#.####....##...#
################
```

- `#` solid, `.` empty, `P` player spawn. Extend with more glyphs only when needed.
- Store tile size in pixels (e.g. 16 or 32) as level metadata.

**Collision:** axis-aligned boxes. Move on X then Y separately against the tile grid (classic platformer approach). No continuous collision detection in v1.

## Entity / component model

**Choice:** a lightweight **entity-ID + contiguous component arrays** (struct-of-arrays), not a full ECS framework and not a deep inheritance tree of `GameObject` subclasses.

Rationale for a 2D platformer study:

- Inheritance (`Player : Entity`) teaches little about data flow and becomes painful for mixed behaviors.
- A heavy ECS library hides the architecture you are trying to learn.
- Dense arrays of `Transform`, `Sprite`, etc. are easy to debug, serialize in tests, and iterate in systems.
- Mario-like games have few entity types; a small set of components is enough.

Sketch:

```cpp
using Entity = uint32_t;

struct World {
  std::vector<Transform> transforms;   // indexed by entity or sparse map
  std::vector<Velocity>  velocities;
  std::vector<AABB>      colliders;
  std::vector<Sprite>    sprites;
  // bitsets or optional tags for Player, SolidTile proxy, etc.
};
```

Start with **dense parallel vectors** if entity count is tiny and IDs are recycled carefully, or a simple `unordered_map<Entity, T>` until profiling says otherwise. Prefer systems as free functions or small classes that take `World&` + `InputState` + `TileMap&`.

Tiles can stay **outside** the ECS as a grid — they are not individual entities in v1.

## Rendering approach (2D sprites + OpenGL)

- One orthographic projection in pixel or world units (world units = tile size is fine).
- Textured quads; prefer a **texture atlas** per character/tileset to reduce binds.
- **Sprite batch:** accumulate quads in CPU memory; flush when texture changes or at end of frame; one VBO/VAO dynamically updated (`GL_DYNAMIC_DRAW` or orphaning).
- Shaders: minimal vertex (pos + UV + optional color) and fragment (sample atlas). No lighting in v1.
- Draw order: background tiles → entities → HUD (HUD can be a second pass with screen-space camera).
- Do **not** create one draw call per sprite in the teaching path once batching exists; a non-batched path is OK only as a stepping stone.

## Deliberately out of scope for v1

- 3D, deferred rendering, post-processing, particle systems
- Physics engine integration (Box2D etc.) — use custom tile AABB instead
- Networking, save systems beyond level reload
- Full audio middleware (optional stub only)
- Scripting language binding
- Editor / visual level tools (hand-authored text levels are enough)
- Mobile / consoles; target desktop (Linux/macOS/Windows) via GLFW
- Advanced animation state machines, cutscenes, UI framework
- Premature multithreading of the render or simulation loop

## Glossary

| Term | Meaning here |
|------|----------------|
| **Entity** | Opaque ID that owns a set of components in the world |
| **Component** | POD-like data (`Transform`, `Sprite`, …) stored in arrays |
| **System** | Code that updates or draws a subset of components each tick |
| **TileMap** | 2D grid of tile ids; solid tiles participate in collision |
| **Sprite batch** | Grouped quad draws sharing a texture/shader to cut GL calls |
| **Fixed timestep** | Simulation advances in constant `dt` slices independent of frame rate |
| **Atlas** | Single texture packing many sprite frames / tiles |
| **AABB** | Axis-aligned bounding box used for player vs tile collision |
| **Platform layer** | OS/window/input abstraction below the renderer |
| **RAII** | Resource lifetime tied to C++ object lifetime (see cpp-practices) |
