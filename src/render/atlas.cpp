#include "mario/render/atlas.hpp"

namespace mario::render {

UvRect atlasFrameUv(const AtlasGrid& grid, int frame, int texture_width, int texture_height) {
  const int column = frame % grid.columns;
  const int row = frame / grid.columns;

  const float frame_w = 1.0f / static_cast<float>(grid.columns);
  const float frame_h = 1.0f / static_cast<float>(grid.rows);
  const float inset_u = texture_width > 0 ? 0.01f / static_cast<float>(texture_width) : 0.0f;
  const float inset_v = texture_height > 0 ? 0.01f / static_cast<float>(texture_height) : 0.0f;

  UvRect uv;
  uv.u0 = static_cast<float>(column) * frame_w + inset_u;
  uv.u1 = static_cast<float>(column + 1) * frame_w - inset_u;
  uv.v1 = 1.0f - static_cast<float>(row) * frame_h - inset_v;
  uv.v0 = 1.0f - static_cast<float>(row + 1) * frame_h + inset_v;
  return uv;
}

}  // namespace mario::render
