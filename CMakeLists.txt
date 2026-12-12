cmake_minimum_required(VERSION 3.20)

project(mario-2d-engine
  VERSION 0.1.0
  DESCRIPTION "Study-focused Mario-like 2D engine (C++ / OpenGL)"
  LANGUAGES C CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(MARIO_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)
option(MARIO_BUILD_TESTS "Build unit tests (fetches Catch2)" ON)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(CompilerWarnings)

# --- Dependencies (FetchContent keeps the teaching build reproducible) ---
include(FetchContent)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
# Prefer X11 on Linux. Wayland needs wayland-scanner + protocols and often
# breaks fresh Ubuntu/desktop setups that only have X11/-dev packages.
set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_X11 ON CACHE BOOL "" FORCE)

FetchContent_Declare(
  glfw
  GIT_REPOSITORY https://github.com/glfw/glfw.git
  GIT_TAG 3.4
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(glfw)

add_library(glad STATIC external/glad/src/glad.c)
add_library(mario::glad ALIAS glad)
target_include_directories(glad PUBLIC
  "${CMAKE_CURRENT_SOURCE_DIR}/external/glad/include"
)
set_target_properties(glad PROPERTIES C_STANDARD 99)

add_library(stb STATIC external/stb/stb_image_impl.c)
target_include_directories(stb PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/external/stb")
set_target_properties(stb PROPERTIES C_STANDARD 99)

find_package(OpenGL REQUIRED)

# --- Layer libraries (dependencies point downward only) ---
# Each layer exposes only its own src/<layer>/include folder. Layer-to-layer
# links are PUBLIC, so a layer sees the headers of the layers below it and
# never those above. GLFW, glad and stb are PRIVATE so their headers are not
# reachable from world/ or game/ code.
add_library(mario_platform STATIC
  src/platform/window.cpp
  src/platform/input.cpp
  src/platform/time.cpp
  src/platform/paths.cpp
)
add_library(mario::platform ALIAS mario_platform)
target_include_directories(mario_platform PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src/platform/include")
target_link_libraries(mario_platform PRIVATE glfw glad OpenGL::GL)
mario_set_warnings(mario_platform)

add_library(mario_render STATIC
  src/render/renderer.cpp
  src/render/camera_2d.cpp
  src/render/shader_program.cpp
  src/render/texture_2d.cpp
  src/render/sprite_batch.cpp
  src/render/atlas.cpp
  src/render/text.cpp
)
add_library(mario::render ALIAS mario_render)
target_include_directories(mario_render PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src/render/include")
target_link_libraries(mario_render PUBLIC mario_platform PRIVATE glad)
mario_set_warnings(mario_render)

add_library(mario_assets STATIC
  src/assets/texture_cache.cpp
  src/assets/level_loader.cpp
)
add_library(mario::assets ALIAS mario_assets)
target_include_directories(mario_assets PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src/assets/include")
target_link_libraries(mario_assets PUBLIC mario_render PRIVATE stb)
mario_set_warnings(mario_assets)

add_library(mario_world STATIC
  src/world/world.cpp
)
add_library(mario::world ALIAS mario_world)
target_include_directories(mario_world PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src/world/include")
target_link_libraries(mario_world PUBLIC mario_assets)
mario_set_warnings(mario_world)

add_library(mario_game STATIC
  src/game/player_controller.cpp
  src/game/tile_map.cpp
  src/game/tile_collision.cpp
  src/game/camera_follow.cpp
  src/game/level_session.cpp
  src/game/level_draw.cpp
  src/game/enemies.cpp
  src/game/contacts.cpp
)
add_library(mario::game ALIAS mario_game)
target_include_directories(mario_game PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src/game/include")
target_link_libraries(mario_game PUBLIC mario_world)
mario_set_warnings(mario_game)

add_library(mario_app STATIC
  src/app/application.cpp
  src/app/fixed_timestep.cpp
  src/app/game_flow.cpp
)
add_library(mario::app ALIAS mario_app)
target_include_directories(mario_app PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src/app/include")
target_link_libraries(mario_app PUBLIC mario_game)
mario_set_warnings(mario_app)

add_executable(mario src/main.cpp)
target_link_libraries(mario PRIVATE mario_app)
mario_set_warnings(mario)

# Sync runtime assets next to the binary on every build (not only when mario
# re-links), so edited levels and textures are never stale.
add_custom_target(mario_sync_assets ALL
  COMMAND ${CMAKE_COMMAND} -E copy_directory
          "${CMAKE_SOURCE_DIR}/assets"
          "$<TARGET_FILE_DIR:mario>/assets"
  COMMENT "Syncing runtime assets next to mario"
  VERBATIM
)
add_dependencies(mario mario_sync_assets)

if(MARIO_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
