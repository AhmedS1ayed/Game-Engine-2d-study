#include "mario/render/atlas.hpp"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

using Catch::Approx;
using mario::render::AtlasGrid;
using mario::render::atlasFrameUv;

TEST_CASE("AtlasUv_FrameIndexMapsToColumn") {
  const auto uv = atlasFrameUv(AtlasGrid{8, 1}, 3, 128, 16);
  CHECK(uv.u0 == Approx(3.0f / 8.0f).margin(1e-3));
  CHECK(uv.u1 == Approx(4.0f / 8.0f).margin(1e-3));
  CHECK(uv.v0 == Approx(0.0f).margin(1e-3));
  CHECK(uv.v1 == Approx(1.0f).margin(1e-3));
}

TEST_CASE("AtlasUv_FirstRowIsAtTopOfTexture") {
  const auto top = atlasFrameUv(AtlasGrid{2, 2}, 1, 32, 32);
  CHECK(top.v0 == Approx(0.5f).margin(1e-3));
  CHECK(top.v1 == Approx(1.0f).margin(1e-3));

  const auto bottom = atlasFrameUv(AtlasGrid{2, 2}, 2, 32, 32);
  CHECK(bottom.u0 == Approx(0.0f).margin(1e-3));
  CHECK(bottom.v1 == Approx(0.5f).margin(1e-3));
}

TEST_CASE("AtlasUv_InsetStaysInsideFrame") {
  const auto uv = atlasFrameUv(AtlasGrid{8, 1}, 0, 128, 16);
  CHECK(uv.u0 > 0.0f);
  CHECK(uv.u1 < 1.0f / 8.0f);
}
