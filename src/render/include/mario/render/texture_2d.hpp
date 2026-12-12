#pragma once

#include <cstdint>

namespace mario::render {

/// RAII owner of an RGBA8 GL texture with nearest filtering (pixel art).
/// Move-only. Requires a current GL context for its whole lifetime.
class Texture2D {
public:
  /// `rgba` holds width * height * 4 bytes, bottom row first.
  Texture2D(int width, int height, const std::uint8_t* rgba);
  ~Texture2D();

  Texture2D(const Texture2D&) = delete;
  Texture2D& operator=(const Texture2D&) = delete;
  Texture2D(Texture2D&& other) noexcept;
  Texture2D& operator=(Texture2D&& other) noexcept;

  void bind(int unit = 0) const;

  [[nodiscard]] std::uint32_t id() const { return texture_; }
  [[nodiscard]] int width() const { return width_; }
  [[nodiscard]] int height() const { return height_; }

private:
  std::uint32_t texture_ = 0;
  int width_ = 0;
  int height_ = 0;
};

}  // namespace mario::render
