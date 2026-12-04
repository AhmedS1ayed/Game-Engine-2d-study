#pragma once

#include <optional>
#include <string>

namespace mario::assets {

struct LevelData {
  int width = 0;
  int height = 0;
  // Grid payload filled when the text level format is implemented.
};

/// Loads a line-oriented level grid. Stub returns nullopt until gameplay lands.
std::optional<LevelData> loadLevel(const std::string& path);

}  // namespace mario::assets
