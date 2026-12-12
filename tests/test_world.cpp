#include "mario/world/world.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace mario::world;

TEST_CASE("World_CreateEntityGivesSequentialIdsAndMasks") {
  World world;
  const Entity a = world.createEntity(kTransform);
  const Entity b = world.createEntity(kTransform | kVelocity | kPlayer);
  CHECK(a == 0);
  CHECK(b == 1);
  CHECK(world.entityCount() == 2);
  CHECK(world.has(b, kVelocity | kPlayer));
  CHECK_FALSE(world.has(a, kVelocity));
}

TEST_CASE("World_FindFirstMatchesAllBits") {
  World world;
  world.createEntity(kTransform);
  const Entity player = world.createEntity(kTransform | kPlayer);
  CHECK(world.findFirst(kPlayer) == player);
  CHECK_FALSE(world.findFirst(kBody).has_value());
}

TEST_CASE("World_SnapshotKeepsPreviousTransform") {
  World world;
  const Entity e = world.createEntity(kTransform);
  world.transform(e) = {1.0f, 2.0f};
  world.snapshotTransforms();
  world.transform(e) = {3.0f, 4.0f};
  CHECK(world.previousTransform(e).x == 1.0f);
  CHECK(world.transform(e).x == 3.0f);
}
