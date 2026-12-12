FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG v3.7.1
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(Catch2)

# Everything here is pure logic: no window or GL context is created.
add_executable(mario_tests
  test_fixed_timestep.cpp
  test_tile_map.cpp
  test_tile_collision.cpp
  test_level_loader.cpp
  test_level_session.cpp
  test_atlas.cpp
  test_camera.cpp
  test_world.cpp
  test_player_feel.cpp
  test_blocks_enemies.cpp
  test_game_flow.cpp
  test_text.cpp
)
target_link_libraries(mario_tests PRIVATE mario_app Catch2::Catch2WithMain)
mario_set_warnings(mario_tests)

include(Catch)
catch_discover_tests(mario_tests)
