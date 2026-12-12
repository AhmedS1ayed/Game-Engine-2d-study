#include "mario/assets/level_loader.hpp"

#include <algorithm>
#include <fstream>
#include <sstream>

namespace mario::assets {
namespace {

void fail(std::string* error, std::string message) {
  if (error != nullptr) {
    *error = std::move(message);
  }
}

bool isKnownGlyph(char c) {
  switch (c) {
    case '.':
    case ' ':
    case '#':
    case 'B':
    case '?':
    case 'P':
    case 'G':
    case 'o':
    case 'F':
    case '|':
      return true;
    default:
      return false;
  }
}

}  // namespace

std::optional<LevelData> parseLevel(std::string_view text, std::string* error) {
  std::vector<std::string_view> rows;
  while (!text.empty()) {
    const std::size_t newline = text.find('\n');
    std::string_view line = text.substr(0, newline);
    text = newline == std::string_view::npos ? std::string_view{} : text.substr(newline + 1);

    if (!line.empty() && line.back() == '\r') {
      line.remove_suffix(1);
    }
    if (!line.empty() && line.front() == ';') {
      continue;
    }
    rows.push_back(line);
  }
  while (!rows.empty() && rows.back().empty()) {
    rows.pop_back();
  }

  if (rows.empty()) {
    fail(error, "level is empty");
    return std::nullopt;
  }

  LevelData level;
  level.height = static_cast<int>(rows.size());
  for (const std::string_view row : rows) {
    level.width = std::max(level.width, static_cast<int>(row.size()));
  }
  level.cells.assign(static_cast<std::size_t>(level.width * level.height), '.');

  bool found_spawn = false;
  for (int file_row = 0; file_row < level.height; ++file_row) {
    const std::string_view row = rows[static_cast<std::size_t>(file_row)];
    const int y = level.height - 1 - file_row;
    for (int x = 0; x < static_cast<int>(row.size()); ++x) {
      char glyph = row[static_cast<std::size_t>(x)];
      if (!isKnownGlyph(glyph)) {
        fail(error, "unknown glyph '" + std::string(1, glyph) + "' at line " +
                        std::to_string(file_row + 1) + ", column " + std::to_string(x + 1));
        return std::nullopt;
      }
      if (glyph == 'P') {
        if (found_spawn) {
          fail(error, "more than one player spawn 'P'");
          return std::nullopt;
        }
        found_spawn = true;
        level.spawn_x = x;
        level.spawn_y = y;
        glyph = '.';
      }
      if (glyph == ' ') {
        glyph = '.';
      }
      level.cells[static_cast<std::size_t>(y * level.width + x)] = glyph;
    }
  }

  if (!found_spawn) {
    fail(error, "level has no player spawn 'P'");
    return std::nullopt;
  }
  return level;
}

std::optional<LevelData> loadLevel(const std::filesystem::path& path, std::string* error) {
  std::ifstream file(path, std::ios::binary);
  if (!file) {
    fail(error, "cannot open level file '" + path.string() + "'");
    return std::nullopt;
  }
  std::ostringstream contents;
  contents << file.rdbuf();
  return parseLevel(contents.str(), error);
}

}  // namespace mario::assets
