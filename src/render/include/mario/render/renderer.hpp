#pragma once

#include "mario/render/camera_2d.hpp"
#include "mario/render/shader_program.hpp"
#include "mario/render/sprite_batch.hpp"
#include "mario/render/texture_2d.hpp"
#include "mario/render/types.hpp"

namespace mario::render {

/// Frame-level 2D renderer: one sprite shader, one batch, and a 1x1 white
/// texture so solid-colour rectangles go through the same batched path as
/// textured sprites. Construct after the GL context exists.
class Renderer {
public:
  Renderer();

  void setClearColor(float r, float g, float b, float a = 1.0f);

  void beginFrame(int framebuffer_width, int framebuffer_height, const Camera2D& camera);
  /// Flushes what was queued so far and switches the camera for the rest of
  /// the frame (e.g. world pass, then a screen-space HUD pass).
  void setCamera(const Camera2D& camera);
  [[nodiscard]] float aspect() const { return aspect_; }
  void drawSprite(const Texture2D& texture, const Rect& rect, const UvRect& uv,
                  const Color& tint = {});
  void drawRect(const Rect& rect, const Color& color);
  void endFrame();

  [[nodiscard]] int lastFrameDrawCalls() const { return last_draw_calls_; }

private:
  ShaderProgram shader_;
  SpriteBatch batch_;
  Texture2D white_;
  Color clear_{0.12f, 0.18f, 0.28f, 1.0f};
  float aspect_ = 1.0f;
  int last_draw_calls_ = 0;
};

}  // namespace mario::render
