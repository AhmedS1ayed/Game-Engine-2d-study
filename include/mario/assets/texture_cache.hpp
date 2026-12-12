#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>

namespace mario::assets {

/// Path → texture handle cache stub. Real GPU upload comes with rendering.
class TextureCache {
public:
  using TextureId = std::uint32_t;

  TextureId load(const std::string& path);
  void clear();

private:
  std::unordered_map<std::string, TextureId> by_path_;
  TextureId next_id_ = 1;
};

}  // namespace mario::assets
