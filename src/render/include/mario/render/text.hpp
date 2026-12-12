#pragma once

#include "mario/render/atlas.hpp"
#include "mario/render/types.hpp"

#include <string_view>

namespace mario::render {

class Renderer;
class Texture2D;

/// Fixed-width bitmap font: one square glyph per atlas cell, in `charset`
/// order. Lowercase letters fall back to uppercase glyphs.
struct BitmapFont {
  const Texture2D* texture = nullptr;
  AtlasGrid grid;
  std::string_view charset;
};

/// Atlas cell for `c`, or -1 if the font has no glyph for it (drawn as a gap).
[[nodiscard]] int glyphIndex(const BitmapFont& font, char c);

/// Width of `text` when each glyph is `size` world units square.
[[nodiscard]] float textWidth(std::string_view text, float size);

/// Draws `text` with its bottom-left corner at (x, y). No-op without a texture.
void drawText(Renderer& renderer, const BitmapFont& font, std::string_view text, float x, float y,
              float size, const Color& color = {});

/// Same, horizontally centred on `center_x`.
void drawTextCentered(Renderer& renderer, const BitmapFont& font, std::string_view text,
                      float center_x, float y, float size, const Color& color = {});

}  // namespace mario::render
