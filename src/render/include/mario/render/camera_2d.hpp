#pragma once

#include "mario/render/types.hpp"

namespace mario::render {

/// Orthographic 2D camera in world units (1 unit = 1 tile, +y up).
/// The visible height is fixed; the visible width follows the window aspect
/// so resizing never stretches the image.
struct Camera2D {
  float x = 0.0f;  // view center
  float y = 0.0f;
  float view_height = 15.0f;
  float zoom = 1.0f;

  [[nodiscard]] float visibleHeight() const { return view_height / zoom; }
  [[nodiscard]] float visibleWidth(float aspect) const { return visibleHeight() * aspect; }

  /// World-space box currently on screen.
  [[nodiscard]] Rect visibleRect(float aspect) const;

  [[nodiscard]] Mat4 viewProjection(float aspect) const;
};

}  // namespace mario::render
