#include "mario/assets/level_loader.hpp"
#include "mario/game/level_session.hpp"
#include "mario/platform/input.hpp"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

using Catch::Approx;
using mario::game::LevelSession;
using mario::platform::InputState;

namespace {

constexpr float kDt = 1.0f / 60.0f;

LevelSession makeSession(const char* text) {
  auto level = mario::assets::parseLevel(text);
  REQUIRE(level);
  return LevelSession(*level);
}

void run(LevelSession& session, const InputState& input, int ticks) {
  for (int i = 0; i < ticks; ++i) {
    session.tick(input, kDt);
  }
}

}  // namespace

TEST_CASE("Session_PlayerFallsAndLandsOnGround") {
  LevelSession session = makeSession("..........\n"
                                     ".P........\n"
                                     "..........\n"
                                     "##########\n");
  run(session, InputState{}, 120);
  const auto& world = session.world();
  CHECK(world.transform(session.player()).y == Approx(1.0f));
  CHECK(world.body(session.player()).grounded);
}

TEST_CASE("Session_JumpLeavesGroundOnlyWhenGrounded") {
  LevelSession session = makeSession("..........\n"
                                     "..........\n"
                                     "..........\n"
                                     "..........\n"
                                     ".P........\n"
                                     "##########\n");
  run(session, InputState{}, 10);

  InputState jump;
  jump.jump.down = true;
  jump.jump.pressed = true;
  session.tick(jump, kDt);
  const float vy = session.world().velocity(session.player()).y;
  CHECK(vy > 0.0f);

  session.tick(jump, kDt);  // still airborne: a second press must not re-jump
  CHECK(session.world().velocity(session.player()).y < vy);
}

TEST_CASE("Session_RunningRightIsStoppedByWall") {
  LevelSession session = makeSession(".....#\n"
                                     ".P...#\n"
                                     "######\n");
  InputState right;
  right.right.down = true;
  run(session, right, 180);
  const auto& t = session.world().transform(session.player());
  CHECK(t.x + session.world().collider(session.player()).w == Approx(5.0f));
}

TEST_CASE("Session_FallingIntoPitKillsPlayer") {
  LevelSession session = makeSession(".P..\n"
                                     "....\n");
  run(session, InputState{}, 60);
  CHECK(session.status() == mario::game::SessionStatus::Dying);
  run(session, InputState{}, 120);
  CHECK(session.status() == mario::game::SessionStatus::Dead);

  session.reset();
  CHECK(session.status() == mario::game::SessionStatus::Playing);
}

TEST_CASE("Session_TouchingFlagClearsLevel") {
  LevelSession session = makeSession("....F\n"
                                     ".P..|\n"
                                     "#####\n");
  InputState right;
  right.right.down = true;
  run(session, right, 120);
  CHECK(session.status() == mario::game::SessionStatus::Cleared);
}
