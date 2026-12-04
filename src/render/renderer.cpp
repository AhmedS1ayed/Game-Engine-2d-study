#include "mario/render/renderer.hpp"

#include <glad/glad.h>

namespace mario::render {

void Renderer::setClearColor(float r, float g, float b, float a) {
  clear_r_ = r;
  clear_g_ = g;
  clear_b_ = b;
  clear_a_ = a;
}

void Renderer::beginFrame(int framebuffer_width, int framebuffer_height) {
  glViewport(0, 0, framebuffer_width, framebuffer_height);
  glClearColor(clear_r_, clear_g_, clear_b_, clear_a_);
  glClear(GL_COLOR_BUFFER_BIT);
}

void Renderer::endFrame() {
  // Sprite batch flush will live here later.
}

}  // namespace mario::render
