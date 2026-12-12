#include "mario/game/tile_map.hpp"

namespace mario::game {

TileMap::TileMap(int width, int height, int tile_size_px)
    : width_(width), height_(height), tile_size_px_(tile_size_px),
      solid_(static_cast<std::size_t>(width * height), false) {}

bool TileMap::isSolid(int tx, int ty) const {
  if (tx < 0 || ty < 0 || tx >= width_ || ty >= height_) {
    return true;
  }
  return solid_[static_cast<std::size_t>(ty * width_ + tx)];
}

void TileMap::setSolid(int tx, int ty, bool solid) {
  if (tx < 0 || ty < 0 || tx >= width_ || ty >= height_) {
    return;
  }
  solid_[static_cast<std::size_t>(ty * width_ + tx)] = solid;
}

}  // namespace mario::game
