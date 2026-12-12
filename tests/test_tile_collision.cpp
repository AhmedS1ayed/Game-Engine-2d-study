#include "mario/game/tile_collision.hpp"
#include "mario/game/tile_map.hpp"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

using Catch::Approx;
using mario::game::moveAndCollide;
using mario::game::Tile;
using mario::game::TileMap;
using mario::world::Collider;
using mario::world::Transform;
using mario::world::Velocity;

namespace {

TileMap floorMap() {
  TileMap map(10, 6);
  for (int x = 0; x < 10; ++x) {
    map.setTile(x, 0, Tile::Ground);
  }
  return map;
}

}  // namespace

TEST_CASE("ResolveY_LandsOnTopOfSolid") {
  const TileMap map = floorMap();
  Transform t{2.0f, 1.1f};
  Velocity v{0.0f, -10.0f};
  const auto hit = moveAndCollide(t, v, Collider{0.75f, 0.95f}, map, 1.0f / 60.0f);
  CHECK(hit.landed);
  CHECK(t.y == Approx(1.0f));
  CHECK(v.y == 0.0f);
}

TEST_CASE("ResolveY_StopsAtCeiling") {
  TileMap map = floorMap();
  map.setTile(2, 3, Tile::Brick);
  Transform t{2.1f, 2.0f};
  Velocity v{0.0f, 10.0f};
  const auto hit = moveAndCollide(t, v, Collider{0.75f, 0.95f}, map, 1.0f / 60.0f);
  CHECK(hit.hit_ceiling);
  CHECK(t.y == Approx(3.0f - 0.95f));
  CHECK(v.y == 0.0f);
}

TEST_CASE("ResolveX_StopsAtSolid") {
  TileMap map = floorMap();
  map.setTile(4, 1, Tile::Brick);
  Transform t{3.2f, 1.0f};
  Velocity v{6.0f, 0.0f};
  const auto hit = moveAndCollide(t, v, Collider{0.75f, 0.95f}, map, 1.0f / 60.0f);
  CHECK(hit.hit_wall);
  CHECK(t.x == Approx(4.0f - 0.75f));
  CHECK(v.x == 0.0f);
}

TEST_CASE("ResolveX_StandingOnFloorIsNotAWall") {
  const TileMap map = floorMap();
  Transform t{2.0f, 1.0f};
  Velocity v{6.0f, 0.0f};
  const auto hit = moveAndCollide(t, v, Collider{0.75f, 0.95f}, map, 1.0f / 60.0f);
  CHECK_FALSE(hit.hit_wall);
  CHECK(t.x == Approx(2.1f));
}

TEST_CASE("ResolveX_LevelEdgeIsAWall") {
  const TileMap map = floorMap();
  Transform t{0.05f, 1.0f};
  Velocity v{-6.0f, 0.0f};
  const auto hit = moveAndCollide(t, v, Collider{0.75f, 0.95f}, map, 1.0f / 60.0f);
  CHECK(hit.hit_wall);
  CHECK(t.x == Approx(0.0f));
}
