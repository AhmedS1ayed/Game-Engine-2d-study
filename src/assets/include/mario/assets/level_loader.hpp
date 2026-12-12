#pragma once

#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace mario::assets {

/// Raw level grid as authored on disk. Assets sits below gameplay, so this is
/// plain data; gameplay turns it into a TileMap and spawns entities.
///
/// Glyphs: `.` or space empty, `#` ground, `B` brick, `?` question block,
/// `G` goomba, `o` coin, `F` flag top, `|` flagpole, `P` player spawn
/// (exactly one). Lines starting with `;` are comments.
struct LevelData {
  int width = 0;
  int height = 0;
  std::vector<char> cells;  // row-major, row 0 is the BOTTOM row of the file
  int spawn_x = 0;          // tile coordinates, y up
  int spawn_y = 0;

  [[nodiscard]] char at(int x, int y) const {
    return cells[static_cast<std::size_t>(y * width + x)];
  }
};

/// Parses level text. On failure returns nullopt and writes a reason to `error`.
std::optional<LevelData> parseLevel(std::string_view text, std::string* error = nullptr);

/// Reads and parses a level file.
std::optional<LevelData> loadLevel(const std::filesystem::path& path,
                                   std::string* error = nullptr);

}  // namespace mario::assets
