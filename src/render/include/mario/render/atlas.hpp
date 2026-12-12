#pragma once

#include "mario/render/types.hpp"

namespace mario::render {

/// Grid texture atlas: equally sized frames, numbered left-to-right then
/// top-to-bottom. Assumes the image was uploaded bottom row first (v = 0 at
/// the bottom), which is how TextureCache loads PNGs.
struct AtlasGrid {
  int columns = 1;
  int rows = 1;
};

/// UV rect of `frame`, inset by a tiny fraction of a texel so nearest sampling
/// at quad edges never picks up the neighbouring frame.
[[nodiscard]] UvRect atlasFrameUv(const AtlasGrid& grid, int frame, int texture_width,
                                  int texture_height);

}  // namespace mario::render
