#include "mario/game/camera_follow.hpp"

#include <algorithm>

namespace mario::game {
namespace {

float clampAxis(float target, float half_view, float level_size) {
  if (level_size <= half_view * 2.0f) {
    return level_size * 0.5f;
  }
  return std::clamp(target, half_view, level_size - half_view);
}

}  // namespace

void updateCameraFollow(render::Camera2D& camera, render::Vec2 target, float level_width,
                        float level_height, float aspect) {
  camera.x = clampAxis(target.x, camera.visibleWidth(aspect) * 0.5f, level_width);
  camera.y = clampAxis(target.y, camera.visibleHeight() * 0.5f, level_height);
}

}  // namespace mario::game
