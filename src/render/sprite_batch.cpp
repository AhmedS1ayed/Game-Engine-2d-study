#include "mario/render/sprite_batch.hpp"

#include "mario/render/texture_2d.hpp"

#include <glad/glad.h>

#include <cstddef>
#include <utility>

namespace mario::render {

SpriteBatch::SpriteBatch(int max_quads) : max_quads_(max_quads) {
  vertices_.reserve(static_cast<std::size_t>(max_quads_) * 4);

  // Every quad uses the same index pattern, so the index buffer is static.
  std::vector<GLuint> indices;
  indices.reserve(static_cast<std::size_t>(max_quads_) * 6);
  for (GLuint quad = 0; quad < static_cast<GLuint>(max_quads_); ++quad) {
    const GLuint base = quad * 4;
    indices.insert(indices.end(), {base, base + 1, base + 2, base + 2, base + 3, base});
  }

  glGenVertexArrays(1, &vao_);
  glGenBuffers(1, &vbo_);
  glGenBuffers(1, &ebo_);

  glBindVertexArray(vao_);

  glBindBuffer(GL_ARRAY_BUFFER, vbo_);
  glBufferData(GL_ARRAY_BUFFER,
               static_cast<GLsizeiptr>(static_cast<std::size_t>(max_quads_) * 4 * sizeof(Vertex)),
               nullptr, GL_DYNAMIC_DRAW);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER,
               static_cast<GLsizeiptr>(indices.size() * sizeof(GLuint)), indices.data(),
               GL_STATIC_DRAW);

  constexpr GLsizei stride = sizeof(Vertex);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, stride,
                        reinterpret_cast<const void*>(offsetof(Vertex, x)));
  glEnableVertexAttribArray(1);
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, stride,
                        reinterpret_cast<const void*>(offsetof(Vertex, u)));
  glEnableVertexAttribArray(2);
  glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, stride,
                        reinterpret_cast<const void*>(offsetof(Vertex, r)));

  glBindVertexArray(0);
}

SpriteBatch::~SpriteBatch() {
  release();
}

SpriteBatch::SpriteBatch(SpriteBatch&& other) noexcept
    : vao_(std::exchange(other.vao_, 0)),
      vbo_(std::exchange(other.vbo_, 0)),
      ebo_(std::exchange(other.ebo_, 0)),
      max_quads_(other.max_quads_),
      vertices_(std::move(other.vertices_)),
      current_texture_(std::exchange(other.current_texture_, nullptr)),
      draw_calls_(other.draw_calls_) {}

SpriteBatch& SpriteBatch::operator=(SpriteBatch&& other) noexcept {
  if (this != &other) {
    release();
    vao_ = std::exchange(other.vao_, 0);
    vbo_ = std::exchange(other.vbo_, 0);
    ebo_ = std::exchange(other.ebo_, 0);
    max_quads_ = other.max_quads_;
    vertices_ = std::move(other.vertices_);
    current_texture_ = std::exchange(other.current_texture_, nullptr);
    draw_calls_ = other.draw_calls_;
  }
  return *this;
}

void SpriteBatch::release() {
  if (ebo_ != 0) {
    glDeleteBuffers(1, &ebo_);
    ebo_ = 0;
  }
  if (vbo_ != 0) {
    glDeleteBuffers(1, &vbo_);
    vbo_ = 0;
  }
  if (vao_ != 0) {
    glDeleteVertexArrays(1, &vao_);
    vao_ = 0;
  }
}

void SpriteBatch::begin() {
  vertices_.clear();
  current_texture_ = nullptr;
  draw_calls_ = 0;
}

void SpriteBatch::draw(const Texture2D& texture, const Rect& rect, const UvRect& uv,
                       const Color& tint) {
  const bool texture_changed = current_texture_ != nullptr && current_texture_ != &texture;
  const bool full = vertices_.size() >= static_cast<std::size_t>(max_quads_) * 4;
  if (texture_changed || full) {
    flush();
  }
  current_texture_ = &texture;

  const float x0 = rect.x;
  const float y0 = rect.y;
  const float x1 = rect.x + rect.w;
  const float y1 = rect.y + rect.h;
  vertices_.push_back({x0, y0, uv.u0, uv.v0, tint.r, tint.g, tint.b, tint.a});
  vertices_.push_back({x1, y0, uv.u1, uv.v0, tint.r, tint.g, tint.b, tint.a});
  vertices_.push_back({x1, y1, uv.u1, uv.v1, tint.r, tint.g, tint.b, tint.a});
  vertices_.push_back({x0, y1, uv.u0, uv.v1, tint.r, tint.g, tint.b, tint.a});
}

void SpriteBatch::end() {
  flush();
}

void SpriteBatch::flush() {
  if (vertices_.empty() || current_texture_ == nullptr) {
    return;
  }

  current_texture_->bind(0);
  glBindVertexArray(vao_);
  glBindBuffer(GL_ARRAY_BUFFER, vbo_);
  glBufferSubData(GL_ARRAY_BUFFER, 0,
                  static_cast<GLsizeiptr>(vertices_.size() * sizeof(Vertex)), vertices_.data());

  const auto quad_count = static_cast<GLsizei>(vertices_.size() / 4);
  glDrawElements(GL_TRIANGLES, quad_count * 6, GL_UNSIGNED_INT, nullptr);
  glBindVertexArray(0);

  ++draw_calls_;
  vertices_.clear();
}

}  // namespace mario::render
