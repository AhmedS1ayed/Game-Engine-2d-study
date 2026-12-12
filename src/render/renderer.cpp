#include "mario/render/renderer.hpp"

#include <glad/glad.h>

#include <array>
#include <cstdint>

namespace mario::render {
namespace {

constexpr const char* kVertexShader = R"(#version 330 core
layout(location = 0) in vec2 a_position;
layout(location = 1) in vec2 a_uv;
layout(location = 2) in vec4 a_color;

uniform mat4 u_view_projection;

out vec2 v_uv;
out vec4 v_color;

void main() {
  v_uv = a_uv;
  v_color = a_color;
  gl_Position = u_view_projection * vec4(a_position, 0.0, 1.0);
}
)";

constexpr const char* kFragmentShader = R"(#version 330 core
in vec2 v_uv;
in vec4 v_color;

uniform sampler2D u_texture;

out vec4 frag_color;

void main() {
  vec4 texel = texture(u_texture, v_uv) * v_color;
  if (texel.a < 0.01) {
    discard;
  }
  frag_color = texel;
}
)";

constexpr std::array<std::uint8_t, 4> kWhitePixel{255, 255, 255, 255};

}  // namespace

Renderer::Renderer()
    : shader_(kVertexShader, kFragmentShader), batch_(), white_(1, 1, kWhitePixel.data()) {
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void Renderer::setClearColor(float r, float g, float b, float a) {
  clear_ = Color{r, g, b, a};
}

void Renderer::beginFrame(int framebuffer_width, int framebuffer_height, const Camera2D& camera) {
  glViewport(0, 0, framebuffer_width, framebuffer_height);
  glClearColor(clear_.r, clear_.g, clear_.b, clear_.a);
  glClear(GL_COLOR_BUFFER_BIT);

  aspect_ = framebuffer_height > 0 ? static_cast<float>(framebuffer_width) /
                                         static_cast<float>(framebuffer_height)
                                   : 1.0f;
  shader_.bind();
  shader_.setMat4("u_view_projection", camera.viewProjection(aspect_));
  shader_.setInt("u_texture", 0);
  batch_.begin();
}

void Renderer::setCamera(const Camera2D& camera) {
  batch_.end();
  shader_.setMat4("u_view_projection", camera.viewProjection(aspect_));
}

void Renderer::drawSprite(const Texture2D& texture, const Rect& rect, const UvRect& uv,
                          const Color& tint) {
  batch_.draw(texture, rect, uv, tint);
}

void Renderer::drawRect(const Rect& rect, const Color& color) {
  batch_.draw(white_, rect, UvRect{}, color);
}

void Renderer::endFrame() {
  batch_.end();
  last_draw_calls_ = batch_.drawCalls();
}

}  // namespace mario::render
