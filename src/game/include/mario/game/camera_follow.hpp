#pragma once

#include "mario/render/camera_2d.hpp"
#include "mario/render/types.hpp"

namespace mario::game {

/// Centres the camera on `target` but keeps the view inside the level box
/// [0, level_width] x [0, level_height]. A level smaller than the view on an
/// axis is centred on that axis instead.
void updateCameraFollow(render::Camera2D& camera, render::Vec2 target, float level_width,
                        float level_height, float aspect);

}  // namespace mario::game
