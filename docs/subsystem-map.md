# Subsystem Map

Companion to [architecture.md](./architecture.md). Shows how major pieces talk to each other in the Mario-like study engine.

## Dependency diagram

```
                    ┌──────────┐
                    │   main   │
                    └────┬─────┘
                         │
                    ┌────▼─────┐
                    │   App    │  modes, loop, shutdown
                    └────┬─────┘
           ┌─────────────┼─────────────┐
           │             │             │
      ┌────▼────┐   ┌────▼────┐   ┌────▼────┐
      │ Gameplay│   │  World  │   │ Assets  │
      │ systems │──▶│ entities│◀──│ cache   │
      └────┬────┘   └────┬────┘   └────┬────┘
           │             │             │
           │        ┌────▼────┐        │
           └───────▶│ Renderer│◀───────┘
                    └────┬────┘
                         │
                    ┌────▼────┐
                    │Platform │  Window, Input, Time
                    └─────────┘
```

Arrows mean “uses / depends on.” Gameplay and World never depend on Platform types directly except through input/time snapshots produced by App.

## Subsystems

### Platform

- **Window:** create/resize, vsync, swap, close flag.
- **Input:** poll keyboard (and optional gamepad); expose edge-triggered “pressed this frame.”
- **Time:** monotonic clock; frame delta in seconds.

### Renderer

- **ShaderProgram:** compile/link; bind; set MVP uniform.
- **Texture2D:** upload RGBA; bind to unit.
- **SpriteBatch:** queue quads; flush draws.
- **Camera2D:** view-projection matrix for world or screen space.

### Assets

- **TextureCache:** path → texture id/handle; atlas metadata optional.
- **LevelLoader:** text/JSON grid → `TileMap` + spawn `Entity` or position.

### World

- **Entity** ids and component stores (`Transform`, `Velocity`, `AABB`, `Sprite`, tags).
- No gameplay rules here — only storage and generic helpers (create/destroy).

### Gameplay

- **PlayerController:** input → intent → velocity, with jump buffering and coyote time.
- **TileCollision:** resolve movement against `TileMap`; report walls, landing, and the tile hit from below.
- **Enemies:** wake when the player is near, walk, turn at walls, get squashed.
- **Contacts:** player vs enemies (stomp or hurt) and coins.
- **CameraFollow:** update `Camera2D` from player + bounds.
- **LevelSession:** load/reset level, own `World` + `TileMap` for a run, run the systems in order,
  handle block hits, effects, death animation and the goal; reports a `SessionStatus`.

### Application

- Owns init order and the loop described in architecture.md.
- **GameFlow:** mode state machine (title → playing → game over / course clear → title),
  lives and coin total across attempts, and the screen-space HUD pass.

## Frame collaboration (play mode)

```
InputState ──▶ Enemies + PlayerController ──▶ Velocity
                      │
                      ▼
               TileCollision ◀── TileMap ──▶ Body (grounded / wall / ceiling tile)
                      │
                      ▼
               Block hits, Contacts (stomp / hurt / coins), Effects, Goal
                      │
                      ▼
               CameraFollow ──▶ Camera2D
                      │
                      ▼
               Sprite gather ──▶ SpriteBatch ──▶ OpenGL   (then HUD pass, screen camera)
```

## Ownership sketch

```
App
 ├── Window (platform)
 ├── Input / Time helpers
 ├── Renderer (shaders, batch, white texture)
 ├── TextureCache (atlas, font)
 └── GameFlow (mode, lives, coins)
        └── LevelSession
               ├── World (player timers, enemies, coins, effects as components)
               ├── TileMap
               └── block bump animations
```

Members are declared in this order so destruction runs in reverse: gameplay state first, then
textures, renderer and window — GL objects always die while the context still exists.
