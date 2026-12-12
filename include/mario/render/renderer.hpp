#pragma once

namespace mario::render {

/// Minimal clear-color path for the scaffold. Sprite batching lands later.
class Renderer {
public:
  Renderer() = default;

  void setClearColor(float r, float g, float b, float a = 1.0f);
  void beginFrame(int framebuffer_width, int framebuffer_height);
  void endFrame();

private:
  float clear_r_ = 0.12f;
  float clear_g_ = 0.18f;
  float clear_b_ = 0.28f;
  float clear_a_ = 1.0f;
};

}  // namespace mario::render
