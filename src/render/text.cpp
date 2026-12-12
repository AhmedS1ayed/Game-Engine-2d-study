#include "mario/render/text.hpp"

#include "mario/render/renderer.hpp"

namespace mario::render {

int glyphIndex(const BitmapFont& font, char c) {
  std::size_t at = font.charset.find(c);
  if (at == std::string_view::npos && c >= 'a' && c <= 'z') {
    at = font.charset.find(static_cast<char>(c - 'a' + 'A'));
  }
  return at == std::string_view::npos ? -1 : static_cast<int>(at);
}

float textWidth(std::string_view text, float size) {
  return static_cast<float>(text.size()) * size;
}

void drawText(Renderer& renderer, const BitmapFont& font, std::string_view text, float x, float y,
              float size, const Color& color) {
  if (font.texture == nullptr) {
    return;
  }
  for (const char c : text) {
    const int glyph = glyphIndex(font, c);
    if (glyph >= 0 && c != ' ') {
      const UvRect uv =
          atlasFrameUv(font.grid, glyph, font.texture->width(), font.texture->height());
      renderer.drawSprite(*font.texture, Rect{x, y, size, size}, uv, color);
    }
    x += size;
  }
}

void drawTextCentered(Renderer& renderer, const BitmapFont& font, std::string_view text,
                      float center_x, float y, float size, const Color& color) {
  drawText(renderer, font, text, center_x - textWidth(text, size) * 0.5f, y, size, color);
}

}  // namespace mario::render
