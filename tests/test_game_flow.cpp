#include "mario/app/game_flow.hpp"
#include "mario/assets/level_loader.hpp"
#include "mario/platform/input.hpp"

#include <catch2/catch_test_macros.hpp>

using mario::app::GameFlow;
using mario::app::Mode;
using mario::platform::InputState;

namespace {

constexpr float kDt = 1.0f / 60.0f;

GameFlow makeFlow(const char* text, int lives) {
  auto level = mario::assets::parseLevel(text);
  REQUIRE(level);
  return GameFlow(*level, lives);
}

void run(GameFlow& flow, const InputState& input, int ticks) {
  for (int i = 0; i < ticks; ++i) {
    flow.tick(input, kDt);
  }
}

InputState enter() {
  InputState input;
  input.start.down = true;
  input.start.pressed = true;
  return input;
}

// Player spawns over a pit and dies on every attempt.
constexpr const char* kPitLevel = ".P..\n"
                                  "....\n";

}  // namespace

TEST_CASE("GameFlow_StartsOnTitleAndEnterBeginsPlay") {
  GameFlow flow = makeFlow(kPitLevel, 3);
  CHECK(flow.mode() == Mode::Title);
  run(flow, InputState{}, 40);
  flow.tick(enter(), kDt);
  CHECK(flow.mode() == Mode::Playing);
}

TEST_CASE("GameFlow_EnterIgnoredRightAfterModeChange") {
  GameFlow flow = makeFlow(kPitLevel, 3);
  flow.tick(enter(), kDt);
  CHECK(flow.mode() == Mode::Title);
}

TEST_CASE("GameFlow_DeathCostsALifeAndLastLifeIsGameOver") {
  GameFlow flow = makeFlow(kPitLevel, 2);
  run(flow, InputState{}, 40);
  flow.tick(enter(), kDt);

  // Fall + death animation, then a fresh attempt.
  for (int i = 0; i < 600 && flow.lives() == 2; ++i) {
    flow.tick(InputState{}, kDt);
  }
  CHECK(flow.mode() == Mode::Playing);
  CHECK(flow.lives() == 1);
  CHECK(flow.session().status() == mario::game::SessionStatus::Playing);

  for (int i = 0; i < 600 && flow.mode() == Mode::Playing; ++i) {
    flow.tick(InputState{}, kDt);
  }
  CHECK(flow.mode() == Mode::GameOver);
  CHECK(flow.lives() == 0);

  run(flow, InputState{}, 40);
  flow.tick(enter(), kDt);
  CHECK(flow.mode() == Mode::Title);
}

TEST_CASE("GameFlow_CoinsAccumulateAndFlagClearsCourse") {
  GameFlow flow = makeFlow("......F\n"
                           ".P.oo.|\n"
                           "#######\n",
                           3);
  run(flow, InputState{}, 40);
  flow.tick(enter(), kDt);

  InputState right;
  right.right.down = true;
  run(flow, right, 180);
  CHECK(flow.coins() == 2);
  CHECK(flow.mode() == Mode::CourseClear);
}
