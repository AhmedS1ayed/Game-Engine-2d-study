#pragma once

#include "mario/render/types.hpp"

namespace mario::render {
class Renderer;
class Texture2D;
}  // namespace mario::render

namespace mario::game {

class LevelSession;

/// Emits draw commands for the visible tiles, then sprites, interpolated by
/// `alpha` between the last two ticks. With no atlas, everything is drawn as
/// coloured rectangles (the untextured fallback path).
void drawLevel(render::Renderer& renderer, const LevelSession& session,
               const render::Texture2D* atlas, const render::Rect& visible, float alpha);

}  // namespace mario::game
