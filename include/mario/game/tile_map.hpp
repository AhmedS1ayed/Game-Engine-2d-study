#pragma once

#include <vector>

namespace mario::game {

/// Solid/empty tile grid kept outside the entity stores (see architecture docs).
class TileMap {
public:
  TileMap() = default;
  TileMap(int width, int height, int tile_size_px);

  [[nodiscard]] int width() const { return width_; }
  [[nodiscard]] int height() const { return height_; }
  [[nodiscard]] int tileSize() const { return tile_size_px_; }
  [[nodiscard]] bool isSolid(int tx, int ty) const;

  void setSolid(int tx, int ty, bool solid);

private:
  int width_ = 0;
  int height_ = 0;
  int tile_size_px_ = 16;
  std::vector<bool> solid_;
};

}  // namespace mario::game
