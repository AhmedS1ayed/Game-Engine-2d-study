#include "mario/assets/level_loader.hpp"

namespace mario::assets {

std::optional<LevelData> loadLevel(const std::string& /*path*/) {
  // Text-grid parser lands with the platformer prototype.
  return std::nullopt;
}

}  // namespace mario::assets
