#include "mario/game/tile_map.hpp"

namespace mario::game {

TileMap::TileMap(int width, int height)
    : width_(width), height_(height),
      tiles_(static_cast<std::size_t>(width * height), Tile::Empty) {}

Tile TileMap::tileAt(int tx, int ty) const {
  if (!inBounds(tx, ty)) {
    return Tile::Empty;
  }
  return tiles_[static_cast<std::size_t>(ty * width_ + tx)];
}

void TileMap::setTile(int tx, int ty, Tile tile) {
  if (!inBounds(tx, ty)) {
    return;
  }
  tiles_[static_cast<std::size_t>(ty * width_ + tx)] = tile;
}

bool TileMap::isSolid(int tx, int ty) const {
  if (tx < 0 || tx >= width_) {
    return true;
  }
  if (ty < 0 || ty >= height_) {
    return false;
  }
  return isSolidTile(tileAt(tx, ty));
}

}  // namespace mario::game
