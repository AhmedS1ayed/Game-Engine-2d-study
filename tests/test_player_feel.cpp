#include "mario/game/player_controller.hpp"
#include "mario/platform/input.hpp"
#include "mario/world/world.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace mario::world;
using mario::game::PlayerTuning;
using mario::game::updatePlayerIntent;
using mario::platform::InputState;

namespace {

constexpr float kDt = 1.0f / 60.0f;

Entity makePlayer(World& world, bool grounded) {
  const Entity e = world.createEntity(kTransform | kVelocity | kBody | kPlayer);
  world.body(e).grounded = grounded;
  return e;
}

InputState jumpPress() {
  InputState input;
  input.jump.down = true;
  input.jump.pressed = true;
  return input;
}

InputState jumpHeld() {
  InputState input;
  input.jump.down = true;
  return input;
}

}  // namespace

TEST_CASE("JumpBuffer_PressJustBeforeLandingStillJumps") {
  World world;
  const Entity p = makePlayer(world, false);
  world.velocity(p).y = -5.0f;

  updatePlayerIntent(world, jumpPress(), kDt);  // airborne: buffered, no jump yet
  CHECK(world.velocity(p).y < 0.0f);

  world.body(p).grounded = true;  // lands a few ticks later
  world.velocity(p).y = 0.0f;
  updatePlayerIntent(world, jumpHeld(), kDt);
  updatePlayerIntent(world, jumpHeld(), kDt);
  CHECK(world.velocity(p).y == PlayerTuning{}.jump_speed);
}

TEST_CASE("JumpBuffer_ExpiresAfterBufferTime") {
  World world;
  const Entity p = makePlayer(world, false);
  updatePlayerIntent(world, jumpPress(), kDt);
  for (int i = 0; i < 20; ++i) {  // well past 0.12 s
    updatePlayerIntent(world, InputState{}, kDt);
  }
  world.body(p).grounded = true;
  world.velocity(p).y = 0.0f;
  updatePlayerIntent(world, InputState{}, kDt);
  CHECK(world.velocity(p).y == 0.0f);
}

TEST_CASE("CoyoteTime_CanJumpJustAfterLeavingLedge") {
  World world;
  const Entity p = makePlayer(world, true);
  updatePlayerIntent(world, InputState{}, kDt);  // on ground: coyote timer full

  world.body(p).grounded = false;  // walked off the edge
  updatePlayerIntent(world, InputState{}, kDt);
  updatePlayerIntent(world, jumpPress(), kDt);
  CHECK(world.velocity(p).y == PlayerTuning{}.jump_speed);
}

TEST_CASE("CoyoteTime_ExpiresAfterGracePeriod") {
  World world;
  const Entity p = makePlayer(world, true);
  updatePlayerIntent(world, InputState{}, kDt);
  world.body(p).grounded = false;
  for (int i = 0; i < 10; ++i) {  // past 0.08 s
    updatePlayerIntent(world, InputState{}, kDt);
  }
  updatePlayerIntent(world, jumpPress(), kDt);
  CHECK(world.velocity(p).y <= 0.0f);
}

TEST_CASE("VariableJump_ReleasingEarlyCutsUpwardSpeedOnce") {
  World world;
  const Entity p = makePlayer(world, true);
  updatePlayerIntent(world, jumpPress(), kDt);
  world.body(p).grounded = false;
  const float jump = world.velocity(p).y;

  updatePlayerIntent(world, InputState{}, kDt);  // released
  const float cut = world.velocity(p).y;
  CHECK(cut == jump * PlayerTuning{}.jump_release_factor);

  updatePlayerIntent(world, InputState{}, kDt);  // no second cut
  CHECK(world.velocity(p).y == cut);
}
