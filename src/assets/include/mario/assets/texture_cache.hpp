#pragma once

#include "mario/render/texture_2d.hpp"

#include <filesystem>
#include <string>
#include <unordered_map>

namespace mario::assets {

/// Path → GPU texture cache. Owns every texture it loads; destroy it before
/// the window so the GL context outlives the textures.
class TextureCache {
public:
  /// Decodes a PNG and uploads it once. Returns nullptr (and logs) if the file
  /// is missing or invalid so callers can fall back gracefully. The pointer
  /// stays valid until clear() or destruction.
  const render::Texture2D* load(const std::filesystem::path& path);
  void clear();

  [[nodiscard]] std::size_t size() const { return by_path_.size(); }

private:
  std::unordered_map<std::string, render::Texture2D> by_path_;
};

}  // namespace mario::assets
