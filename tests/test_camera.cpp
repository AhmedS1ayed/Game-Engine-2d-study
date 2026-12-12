#include "mario/game/camera_follow.hpp"
#include "mario/render/camera_2d.hpp"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <utility>

using Catch::Approx;
using mario::render::Camera2D;

namespace {

/// Applies a column-major matrix to (x, y, 0, 1) and returns clip-space x, y.
std::pair<float, float> project(const mario::render::Mat4& m, float x, float y) {
  return {m.m[0] * x + m.m[4] * y + m.m[12], m.m[1] * x + m.m[5] * y + m.m[13]};
}

}  // namespace

TEST_CASE("Camera_VisibleEdgesMapToNdcEdges") {
  Camera2D camera;
  camera.x = 10.0f;
  camera.y = 7.5f;
  camera.view_height = 15.0f;
  const float aspect = 2.0f;  // 30 x 15 tiles visible

  const auto vp = camera.viewProjection(aspect);
  const auto [left, bottom] = project(vp, -5.0f, 0.0f);
  const auto [right, top] = project(vp, 25.0f, 15.0f);
  CHECK(left == Approx(-1.0f));
  CHECK(bottom == Approx(-1.0f));
  CHECK(right == Approx(1.0f));
  CHECK(top == Approx(1.0f));
}

TEST_CASE("Camera_WiderWindowShowsMoreWorldNotStretched") {
  Camera2D camera;
  CHECK(camera.visibleHeight() == Approx(15.0f));
  CHECK(camera.visibleWidth(16.0f / 9.0f) > camera.visibleWidth(4.0f / 3.0f));
}

TEST_CASE("CameraFollow_ClampsToLevelBounds") {
  Camera2D camera;  // 15 tall
  const float aspect = 2.0f;  // 30 wide

  mario::game::updateCameraFollow(camera, {2.0f, 3.0f}, 100.0f, 15.0f, aspect);
  CHECK(camera.x == Approx(15.0f));
  CHECK(camera.y == Approx(7.5f));

  mario::game::updateCameraFollow(camera, {50.0f, 3.0f}, 100.0f, 15.0f, aspect);
  CHECK(camera.x == Approx(50.0f));

  mario::game::updateCameraFollow(camera, {99.0f, 3.0f}, 100.0f, 15.0f, aspect);
  CHECK(camera.x == Approx(85.0f));
}

TEST_CASE("CameraFollow_CentresLevelSmallerThanView") {
  Camera2D camera;
  mario::game::updateCameraFollow(camera, {1.0f, 1.0f}, 10.0f, 15.0f, 2.0f);
  CHECK(camera.x == Approx(5.0f));
}
