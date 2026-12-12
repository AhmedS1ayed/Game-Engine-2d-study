#include "mario/render/camera_2d.hpp"

namespace mario::render {

Rect Camera2D::visibleRect(float aspect) const {
  const float w = visibleWidth(aspect);
  const float h = visibleHeight();
  return Rect{x - w * 0.5f, y - h * 0.5f, w, h};
}

Mat4 Camera2D::viewProjection(float aspect) const {
  const Rect view = visibleRect(aspect);
  return orthographic(view.x, view.x + view.w, view.y, view.y + view.h);
}

}  // namespace mario::render
