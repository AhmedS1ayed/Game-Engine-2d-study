#pragma once

#include "mario/render/types.hpp"

#include <cstdint>

namespace mario::render {

/// RAII owner of a linked GL program. Move-only. Throws on compile/link error.
/// Requires a current GL context for its whole lifetime.
class ShaderProgram {
public:
  ShaderProgram(const char* vertex_source, const char* fragment_source);
  ~ShaderProgram();

  ShaderProgram(const ShaderProgram&) = delete;
  ShaderProgram& operator=(const ShaderProgram&) = delete;
  ShaderProgram(ShaderProgram&& other) noexcept;
  ShaderProgram& operator=(ShaderProgram&& other) noexcept;

  void bind() const;
  void setMat4(const char* name, const Mat4& value) const;
  void setInt(const char* name, int value) const;

  [[nodiscard]] std::uint32_t id() const { return program_; }

private:
  std::uint32_t program_ = 0;
};

}  // namespace mario::render
