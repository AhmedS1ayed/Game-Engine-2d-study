#pragma once

#include <array>

namespace mario::render {

struct Vec2 {
  float x = 0.0f;
  float y = 0.0f;
};

struct Color {
  float r = 1.0f;
  float g = 1.0f;
  float b = 1.0f;
  float a = 1.0f;
};

/// Axis-aligned rectangle in world units, origin at the bottom-left corner.
struct Rect {
  float x = 0.0f;
  float y = 0.0f;
  float w = 0.0f;
  float h = 0.0f;
};

/// Texture coordinates of a sub-image. (u0, v0) is bottom-left.
struct UvRect {
  float u0 = 0.0f;
  float v0 = 0.0f;
  float u1 = 1.0f;
  float v1 = 1.0f;
};

[[nodiscard]] constexpr UvRect flippedX(UvRect uv) {
  return UvRect{uv.u1, uv.v0, uv.u0, uv.v1};
}

[[nodiscard]] constexpr UvRect flippedY(UvRect uv) {
  return UvRect{uv.u0, uv.v1, uv.u1, uv.v0};
}

/// Column-major 4x4 matrix, laid out the way OpenGL uniforms expect.
struct Mat4 {
  std::array<float, 16> m{};

  [[nodiscard]] static Mat4 identity() {
    Mat4 out;
    out.m[0] = out.m[5] = out.m[10] = out.m[15] = 1.0f;
    return out;
  }
};

/// Maps the box [left, right] x [bottom, top] to normalized device coordinates.
[[nodiscard]] inline Mat4 orthographic(float left, float right, float bottom, float top) {
  Mat4 out = Mat4::identity();
  out.m[0] = 2.0f / (right - left);
  out.m[5] = 2.0f / (top - bottom);
  out.m[10] = -1.0f;
  out.m[12] = -(right + left) / (right - left);
  out.m[13] = -(top + bottom) / (top - bottom);
  return out;
}

}  // namespace mario::render
