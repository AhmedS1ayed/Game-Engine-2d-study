#include "mario/assets/texture_cache.hpp"

#include <stb_image.h>

#include <iostream>
#include <memory>

namespace mario::assets {

const render::Texture2D* TextureCache::load(const std::filesystem::path& path) {
  const std::string key = path.lexically_normal().string();
  if (const auto it = by_path_.find(key); it != by_path_.end()) {
    return &it->second;
  }

  // GL expects the bottom row first; PNGs store the top row first.
  stbi_set_flip_vertically_on_load(1);
  int width = 0;
  int height = 0;
  int channels = 0;
  const std::unique_ptr<stbi_uc, decltype(&stbi_image_free)> pixels(
      stbi_load(key.c_str(), &width, &height, &channels, STBI_rgb_alpha), &stbi_image_free);
  if (!pixels) {
    std::cerr << "TextureCache: failed to load '" << key << "': " << stbi_failure_reason()
              << '\n';
    return nullptr;
  }

  const auto [it, inserted] = by_path_.emplace(key, render::Texture2D(width, height, pixels.get()));
  return &it->second;
}

void TextureCache::clear() {
  by_path_.clear();
}

}  // namespace mario::assets
