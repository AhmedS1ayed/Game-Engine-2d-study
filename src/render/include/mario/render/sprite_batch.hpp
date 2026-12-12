#pragma once

#include "mario/render/types.hpp"

#include <cstdint>
#include <vector>

namespace mario::render {

class Texture2D;

/// Collects textured quads on the CPU and draws them with as few GL calls as
/// possible: one draw per run of quads sharing a texture. Quads are drawn in
/// submission order, so callers submit back-to-front (tiles, then entities).
/// Move-only owner of one VAO/VBO/EBO. Requires a current GL context.
class SpriteBatch {
public:
  explicit SpriteBatch(int max_quads = 4096);
  ~SpriteBatch();

  SpriteBatch(const SpriteBatch&) = delete;
  SpriteBatch& operator=(const SpriteBatch&) = delete;
  SpriteBatch(SpriteBatch&& other) noexcept;
  SpriteBatch& operator=(SpriteBatch&& other) noexcept;

  /// Expects the sprite shader to be bound already.
  void begin();
  void draw(const Texture2D& texture, const Rect& rect, const UvRect& uv, const Color& tint);
  void end();

  /// GL draw calls issued since the last begin().
  [[nodiscard]] int drawCalls() const { return draw_calls_; }

private:
  struct Vertex {
    float x, y;
    float u, v;
    float r, g, b, a;
  };

  void flush();
  void release();

  std::uint32_t vao_ = 0;
  std::uint32_t vbo_ = 0;
  std::uint32_t ebo_ = 0;
  int max_quads_ = 0;
  std::vector<Vertex> vertices_;
  const Texture2D* current_texture_ = nullptr;
  int draw_calls_ = 0;
};

}  // namespace mario::render
