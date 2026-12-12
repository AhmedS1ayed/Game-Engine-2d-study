#pragma once

#include <cstdint>
#include <vector>

namespace mario::game {

enum class Tile : std::uint8_t {
  Empty,
  Ground,
  Brick,
  Question,
  Used,      // a question block after it has been hit
  FlagTop,   // decoration, not solid; touching it clears the level
  FlagPole,  // same
};

[[nodiscard]] constexpr bool isSolidTile(Tile tile) {
  return tile == Tile::Ground || tile == Tile::Brick || tile == Tile::Question ||
         tile == Tile::Used;
}

[[nodiscard]] constexpr bool isGoalTile(Tile tile) {
  return tile == Tile::FlagTop || tile == Tile::FlagPole;
}

/// Grid of tiles kept outside the entity stores (see architecture docs).
/// Tile (tx, ty) covers world box [tx, tx+1) x [ty, ty+1); ty = 0 is the bottom row.
class TileMap {
public:
  TileMap() = default;
  TileMap(int width, int height);

  [[nodiscard]] int width() const { return width_; }
  [[nodiscard]] int height() const { return height_; }

  /// Empty outside the grid.
  [[nodiscard]] Tile tileAt(int tx, int ty) const;
  void setTile(int tx, int ty, Tile tile);

  /// Left/right of the grid are walls; below is a bottomless pit; above is open sky.
  [[nodiscard]] bool isSolid(int tx, int ty) const;

private:
  [[nodiscard]] bool inBounds(int tx, int ty) const {
    return tx >= 0 && ty >= 0 && tx < width_ && ty < height_;
  }

  int width_ = 0;
  int height_ = 0;
  std::vector<Tile> tiles_;
};

}  // namespace mario::game
