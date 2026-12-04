#include "mario/assets/texture_cache.hpp"

namespace mario::assets {

TextureCache::TextureId TextureCache::load(const std::string& path) {
  const auto it = by_path_.find(path);
  if (it != by_path_.end()) {
    return it->second;
  }

  const TextureId id = next_id_++;
  by_path_.emplace(path, id);
  // PNG decode + GPU upload arrive with the rendering milestone.
  return id;
}

void TextureCache::clear() {
  by_path_.clear();
  next_id_ = 1;
}

}  // namespace mario::assets
