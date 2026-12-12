#include "mario/game/tile_map.hpp"

#include <catch2/catch_test_macros.hpp>

using mario::game::Tile;
using mario::game::TileMap;

TEST_CASE("TileMap_StoresTilesByCoordinate") {
  TileMap map(4, 3);
  map.setTile(2, 1, Tile::Brick);
  CHECK(map.tileAt(2, 1) == Tile::Brick);
  CHECK(map.isSolid(2, 1));
  CHECK_FALSE(map.isSolid(1, 1));
}

TEST_CASE("TileMap_SidesAreWallsBelowIsPitAboveIsSky") {
  TileMap map(4, 3);
  CHECK(map.isSolid(-1, 0));
  CHECK(map.isSolid(4, 0));
  CHECK_FALSE(map.isSolid(0, -1));
  CHECK_FALSE(map.isSolid(0, 3));
}

TEST_CASE("TileMap_IgnoresOutOfRangeWrites") {
  TileMap map(2, 2);
  map.setTile(5, 5, Tile::Ground);
  CHECK(map.tileAt(5, 5) == Tile::Empty);
}
