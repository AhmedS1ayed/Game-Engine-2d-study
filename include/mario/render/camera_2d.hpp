#pragma once

namespace mario::render {

/// Orthographic 2D camera stub (view-projection arrives with sprite rendering).
struct Camera2D {
  float x = 0.0f;
  float y = 0.0f;
  float zoom = 1.0f;
};

}  // namespace mario::render
