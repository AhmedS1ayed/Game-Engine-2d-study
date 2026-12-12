# C++ Practices for This Codebase

Practical conventions for a solo/study Mario-like engine. Prefer clarity and safety over process theater.

Related: [architecture.md](./architecture.md), [project-context.md](./project-context.md).

## CMake layout, targets, and dependencies

- **C++ standard:** C++20 (`CMAKE_CXX_STANDARD 20`, `CMAKE_CXX_STANDARD_REQUIRED ON`).
- **Root `CMakeLists.txt`:** project name, options, then `add_subdirectory` for libs and the app.
- **One target per layer** (`mario_platform`, `mario_render`, …) as `STATIC` libraries; the executable links the top app library.
- **Public vs private deps:** GLFW/OpenGL headers that consumers need → `PUBLIC`; implementation-only → `PRIVATE`.
- **Dependencies:**
  - Prefer **FetchContent** or a pinned **git submodule** under `external/` for GLFW, glad (or libgl), stb_image.
  - Do not rely on system-wide “whatever is installed” for teaching reproducibility.
  - Vendoring tiny single-header libs (stb) is fine; do not vendor huge trees without need.
- **Assets** are not compiled into the binary in v1; pass an assets root via cwd or a compile/runtime config path.
- Out-of-source builds only (`cmake -S . -B build`).

Example target shape:

```cmake
add_library(mario_platform STATIC src/platform/window.cpp ...)
target_include_directories(mario_platform PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(mario_platform PUBLIC glfw)

add_library(mario_render STATIC ...)
target_link_libraries(mario_render PUBLIC mario_platform)
```

## RAII for OpenGL and window resources

Wrap every OS/GL resource in a type that releases in the destructor and is move-only (delete copy).

| Resource | Owner type (example) | Cleanup |
|----------|----------------------|---------|
| GLFW window + context | `Window` | `glfwDestroyWindow`, terminate only once at process end |
| Shader program | `ShaderProgram` | `glDeleteProgram` |
| Texture | `Texture2D` | `glDeleteTextures` |
| VBO / VAO / EBO | `Buffer` / `VertexArray` | matching `glDelete*` |
| Framebuffer (if any) | same pattern | — |

Rules:

- No naked `GLuint` as long-lived public state without an owning wrapper.
- Initialization failure should not leave half-created objects (factory function returning `std::optional` or throw after cleanup).
- Destruction order: higher layers (game/world) first, then renderer, then window — match reverse of init, or rely on member declaration order in an `App` aggregate.
- Do not call GL after the context is destroyed; shut down systems before `Window` dies.

## Ownership, headers, namespaces, errors

**Ownership**

- Prefer **unique ownership** (`std::unique_ptr`, values in vectors) for world and GPU objects.
- Share immutable assets with `std::shared_ptr` only when lifetimes genuinely fork; often a central `AssetCache` owning textures by id is enough.
- Avoid raw `new`/`delete`. Non-owning observers are raw pointers or references with a documented lifetime (usually “valid for this frame / while World exists”).

**Headers**

- One concept per header when practical (`camera_2d.hpp`, not `misc.hpp`).
- Include what you use; forward-declare in headers when a pointer/reference is enough.
- Keep OpenGL and GLFW includes out of gameplay headers — confine them to `platform/` and `render/`.
- Prefer `#pragma once` or standard include guards; be consistent.

**Namespaces**

- Top-level `mario::` with nested `platform`, `render`, `assets`, `world`, `game`.
- No `using namespace` in headers.

**Error handling**

- **Init / load failures:** return `std::expected` / `std::optional` or throw `std::runtime_error` with a clear message — pick one style for the project and stick to it. Recommendation: exceptions for unrecoverable init; `optional`/`expected` for asset load that the caller might skip.
- **GL errors:** check after shader compile/link and in debug builds (`glGetError` or debug callback). Do not spam checks in the hot path in release.
- Assert invariants in debug (`assert` or a small `MARIO_ASSERT`).

## Build configs, warnings, formatting

- Configurations: **Debug** (symbols, no optimize, asserts, GL debug) and **Release** (optimize, NDEBUG).
- Treat warnings seriously on the compilers you use (Clang/GCC `-Wall -Wextra -Wpedantic`; MSVC `/W4`). Turn selected warnings into errors once the scaffold is clean (`-Werror` as a local/CI option, not forced on every WIP commit if it slows learning).
- Format with **clang-format** (Google or LLVM based style, 100-column is fine); commit a `.clang-format` at the repo root.
- Optional: clang-tidy checks for modernize/ownership — keep the set small so it stays useful.
- No mandatory code-review bot for a solo study repo; still run format + build before merging to main.

## Testing approach

Keep the suite small and high-signal.

**Unit-test (no window / GL required):**

- Tile grid indexing and solid queries
- AABB vs tile resolution helpers (separate X/Y move)
- Level file parse → `TileMap` + spawn point
- Fixed-timestep accumulator math
- Atlas UV rect calculation from frame index

**Integration / smoke (may need GL or headless stubs):**

- Create window + context, clear once, exit (manual or CI with xvfb on Linux)
- Load a PNG through the asset path and create a texture
- Boot into a tiny level and run N simulated ticks without rendering

**Usually skip in v1:**

- Full golden-image screenshot diffs
- UI automation
- Performance benchmarks as gates

Use Catch2 or GoogleTest via FetchContent. Name tests after the behavior (`TileMap_RejectsOutOfRange`, `ResolveX_StopsAtSolid`).

## Practical “good enough” checklist

Before calling a milestone done:

1. Debug and Release both configure and link.
2. New GL resources have RAII owners.
3. Gameplay code does not `#include <GLFW/...>` or `<glad/...>`.
4. At least one automated test for collision or level parse exists when those features land.
5. Warnings introduced by your files are fixed or explicitly justified.
