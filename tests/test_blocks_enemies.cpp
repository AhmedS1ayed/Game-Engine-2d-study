#include "mario/assets/level_loader.hpp"
#include "mario/game/contacts.hpp"
#include "mario/game/enemies.hpp"
#include "mario/game/level_session.hpp"
#include "mario/platform/input.hpp"

#include <catch2/catch_test_macros.hpp>

using mario::game::LevelSession;
using mario::game::SessionStatus;
using mario::game::Tile;
using mario::platform::InputState;
using namespace mario::world;

namespace {

constexpr float kDt = 1.0f / 60.0f;

LevelSession makeSession(const char* text) {
  auto level = mario::assets::parseLevel(text);
  REQUIRE(level);
  return LevelSession(*level);
}

InputState jump() {
  InputState input;
  input.jump.down = true;
  input.jump.pressed = true;
  return input;
}

InputState held() {
  InputState input;
  input.jump.down = true;
  return input;
}

void settle(LevelSession& session, int ticks = 30) {
  for (int i = 0; i < ticks; ++i) {
    session.tick(InputState{}, kDt);
  }
}

int countAlive(const World& world, ComponentMask mask) {
  int count = 0;
  for (Entity e = 0; e < static_cast<Entity>(world.entityCount()); ++e) {
    count += world.has(e, mask) ? 1 : 0;
  }
  return count;
}

}  // namespace

TEST_CASE("Blocks_QuestionBlockHitFromBelowBecomesUsedAndGivesCoin") {
  LevelSession session = makeSession(".....\n"
                                     ".?...\n"
                                     ".....\n"
                                     ".P...\n"
                                     "#####\n");
  settle(session);
  session.tick(jump(), kDt);
  for (int i = 0; i < 30; ++i) {
    session.tick(held(), kDt);
  }
  CHECK(session.tiles().tileAt(1, 3) == Tile::Used);
  CHECK(session.consumeCoinsCollected() == 1);
  CHECK(session.consumeCoinsCollected() == 0);
}

TEST_CASE("Blocks_BrickBumpsButStays") {
  LevelSession session = makeSession(".....\n"
                                     ".B...\n"
                                     ".....\n"
                                     ".P...\n"
                                     "#####\n");
  settle(session);
  session.tick(jump(), kDt);
  bool bumped = false;
  for (int i = 0; i < 30; ++i) {
    session.tick(held(), kDt);
    bumped = bumped || session.tileBumpOffset(1, 3) > 0.0f;
  }
  CHECK(bumped);
  CHECK(session.tiles().tileAt(1, 3) == Tile::Brick);
  CHECK(session.tileBumpOffset(1, 3) == 0.0f);  // bump finished
}

TEST_CASE("Contacts_LandingOnEnemySquashesItAndBounces") {
  World world;
  const Entity player = world.createEntity(kTransform | kVelocity | kCollider | kPlayer);
  world.collider(player) = {0.75f, 0.95f};
  world.transform(player) = {2.0f, 2.1f};
  world.snapshotTransforms();
  world.transform(player) = {2.0f, 1.7f};  // moved down onto the enemy this step
  world.velocity(player).y = -6.0f;

  const Entity goomba = world.createEntity(kTransform | kVelocity | kCollider | kSprite | kEnemy);
  world.collider(goomba) = {0.8f, 0.8f};
  world.transform(goomba) = {2.0f, 1.0f};

  const auto result = mario::game::resolvePlayerContacts(world, player);
  CHECK(result.stomps == 1);
  CHECK_FALSE(result.hurt);
  CHECK(world.enemy(goomba).squashed);
  CHECK(world.velocity(player).y > 0.0f);
}

TEST_CASE("Contacts_TouchingEnemyFromSideHurts") {
  World world;
  const Entity player = world.createEntity(kTransform | kVelocity | kCollider | kPlayer);
  world.collider(player) = {0.75f, 0.95f};
  world.transform(player) = {2.0f, 1.0f};
  world.snapshotTransforms();

  const Entity goomba = world.createEntity(kTransform | kVelocity | kCollider | kSprite | kEnemy);
  world.collider(goomba) = {0.8f, 0.8f};
  world.transform(goomba) = {2.5f, 1.0f};

  const auto result = mario::game::resolvePlayerContacts(world, player);
  CHECK(result.hurt);
  CHECK_FALSE(world.enemy(goomba).squashed);
}

TEST_CASE("Contacts_TouchingCoinCollectsIt") {
  World world;
  const Entity player = world.createEntity(kTransform | kVelocity | kCollider | kPlayer);
  world.transform(player) = {2.0f, 1.0f};
  world.snapshotTransforms();
  const Entity coin = world.createEntity(kTransform | kCollider | kCoin);
  world.transform(coin) = {2.2f, 1.2f};

  const auto result = mario::game::resolvePlayerContacts(world, player);
  CHECK(result.coins == 1);
  CHECK_FALSE(world.alive(coin));
}

TEST_CASE("Enemies_WaitUntilPlayerIsNear") {
  LevelSession session = makeSession("#.................................#\n"
                                     "#P...............................G#\n"
                                     "###################################\n");
  settle(session, 5);
  const World& world = session.world();
  const auto goomba = world.findFirst(kEnemy);
  REQUIRE(goomba);
  const float start_x = world.transform(*goomba).x;
  CHECK_FALSE(world.enemy(*goomba).active);  // 32 tiles away
  CHECK(world.transform(*goomba).x == start_x);

  InputState right;
  right.right.down = true;
  for (int i = 0; i < 300 && !world.enemy(*goomba).active; ++i) {
    session.tick(right, kDt);
  }
  CHECK(world.enemy(*goomba).active);
  session.tick(InputState{}, kDt);
  CHECK(world.transform(*goomba).x < start_x);
}

TEST_CASE("Enemies_TurnAroundAfterHittingWall") {
  World world;
  const Entity goomba =
      world.createEntity(kTransform | kVelocity | kCollider | kSprite | kBody | kEnemy);
  world.enemy(goomba).active = true;
  mario::game::updateEnemies(world, 0.0f, kDt);
  CHECK(world.velocity(goomba).x < 0.0f);

  world.body(goomba).hit_wall = true;
  mario::game::updateEnemies(world, 0.0f, kDt);
  CHECK(world.velocity(goomba).x > 0.0f);
}

TEST_CASE("Enemies_SquashedEnemyIsRemovedAfterDelay") {
  World world;
  const Entity goomba =
      world.createEntity(kTransform | kVelocity | kCollider | kSprite | kBody | kEnemy);
  mario::game::squashEnemy(world, goomba);
  for (int i = 0; i < 40; ++i) {
    mario::game::updateEnemies(world, 0.0f, kDt);
  }
  CHECK_FALSE(world.alive(goomba));
  CHECK(countAlive(world, kEnemy) == 0);
}

TEST_CASE("Session_RunningIntoGoombaKillsPlayer") {
  LevelSession session = makeSession("........\n"
                                     ".P...G..\n"
                                     "########\n");
  InputState right;
  right.right.down = true;
  for (int i = 0; i < 120 && session.status() == SessionStatus::Playing; ++i) {
    session.tick(right, kDt);
  }
  CHECK(session.status() == SessionStatus::Dying);
}
