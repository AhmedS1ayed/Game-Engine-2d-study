#pragma once

#include "mario/render/atlas.hpp"

#include <string_view>

namespace mario::game {

/// Layout of assets/textures/atlas.png (16x16 px frames, one row).
/// Must match tools/make_atlas.py.
inline constexpr render::AtlasGrid kAtlasGrid{16, 1};

namespace frames {
inline constexpr int kGround = 0;
inline constexpr int kBrick = 1;
inline constexpr int kQuestion = 2;
inline constexpr int kPlayerIdle = 3;
inline constexpr int kPlayerRun0 = 4;
inline constexpr int kPlayerRun1 = 5;
inline constexpr int kPlayerJump = 6;
inline constexpr int kUsedBlock = 7;
inline constexpr int kGoombaWalk0 = 8;
inline constexpr int kGoombaWalk1 = 9;
inline constexpr int kGoombaFlat = 10;
inline constexpr int kCoin = 11;
inline constexpr int kFlagTop = 12;
inline constexpr int kFlagPole = 13;
}  // namespace frames

/// Layout of assets/textures/font.png (8x8 px glyphs). Must match tools/make_atlas.py.
inline constexpr render::AtlasGrid kFontGrid{16, 3};
inline constexpr std::string_view kFontCharset = " ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-!:x.";

}  // namespace mario::game
