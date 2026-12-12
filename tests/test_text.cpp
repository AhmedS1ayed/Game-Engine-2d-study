#include "mario/render/text.hpp"

#include <catch2/catch_test_macros.hpp>

using mario::render::BitmapFont;
using mario::render::glyphIndex;
using mario::render::textWidth;

TEST_CASE("Text_GlyphIndexFollowsCharset") {
  const BitmapFont font{nullptr, {16, 3}, " AB0x"};
  CHECK(glyphIndex(font, ' ') == 0);
  CHECK(glyphIndex(font, 'B') == 2);
  CHECK(glyphIndex(font, '0') == 3);
}

TEST_CASE("Text_LowercaseFallsBackToUppercaseUnlessPresent") {
  const BitmapFont font{nullptr, {16, 3}, " AB0x"};
  CHECK(glyphIndex(font, 'a') == 1);
  CHECK(glyphIndex(font, 'x') == 4);
  CHECK(glyphIndex(font, '?') == -1);
}

TEST_CASE("Text_WidthIsFixedPerGlyph") {
  CHECK(textWidth("ABC", 2.0f) == 6.0f);
}
