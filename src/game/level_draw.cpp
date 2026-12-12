#include "mario/game/level_draw.hpp"

#include "mario/game/level_session.hpp"
#include "mario/game/sprite_frames.hpp"
#include "mario/render/renderer.hpp"

#include <algorithm>
#include <cmath>

namespace mario::game {
namespace {

int tileFrame(Tile tile) {
  switch (tile) {
    case Tile::Brick:
      return frames::kBrick;
    case Tile::Question:
      return frames::kQuestion;
    case Tile::Used:
      return frames::kUsedBlock;
    case Tile::FlagTop:
      return frames::kFlagTop;
    case Tile::FlagPole:
      return frames::kFlagPole;
    default:
      return frames::kGround;
  }
}

render::Color fallbackColor(int frame) {
  switch (frame) {
    case frames::kGround:
      return {0.78f, 0.30f, 0.05f, 1.0f};
    case frames::kBrick:
      return {0.60f, 0.22f, 0.05f, 1.0f};
    case frames::kQuestion:
      return {0.98f, 0.70f, 0.20f, 1.0f};
    case frames::kUsedBlock:
      return {0.45f, 0.25f, 0.10f, 1.0f};
    case frames::kGoombaWalk0:
    case frames::kGoombaWalk1:
    case frames::kGoombaFlat:
      return {0.50f, 0.28f, 0.10f, 1.0f};
    case frames::kCoin:
      return {1.00f, 0.85f, 0.10f, 1.0f};
    case frames::kFlagTop:
    case frames::kFlagPole:
      return {0.40f, 0.80f, 0.20f, 1.0f};
    default:
      return {0.85f, 0.10f, 0.10f, 1.0f};
  }
}

void drawFrame(render::Renderer& renderer, const render::Texture2D* atlas, int frame,
               const render::Rect& rect, bool flip_x, bool flip_y) {
  if (atlas == nullptr) {
    renderer.drawRect(rect, fallbackColor(frame));
    return;
  }
  render::UvRect uv = render::atlasFrameUv(kAtlasGrid, frame, atlas->width(), atlas->height());
  if (flip_x) {
    uv = render::flippedX(uv);
  }
  if (flip_y) {
    uv = render::flippedY(uv);
  }
  renderer.drawSprite(*atlas, rect, uv);
}

}  // namespace

void drawLevel(render::Renderer& renderer, const LevelSession& session,
               const render::Texture2D* atlas, const render::Rect& visible, float alpha) {
  const TileMap& tiles = session.tiles();
  const int tx0 = std::max(0, static_cast<int>(std::floor(visible.x)));
  const int ty0 = std::max(0, static_cast<int>(std::floor(visible.y)));
  const int tx1 = std::min(tiles.width() - 1, static_cast<int>(std::ceil(visible.x + visible.w)));
  const int ty1 = std::min(tiles.height() - 1, static_cast<int>(std::ceil(visible.y + visible.h)));

  for (int ty = ty0; ty <= ty1; ++ty) {
    for (int tx = tx0; tx <= tx1; ++tx) {
      const Tile tile = tiles.tileAt(tx, ty);
      if (tile == Tile::Empty) {
        continue;
      }
      const float bump = session.tileBumpOffset(tx, ty);
      const render::Rect rect{static_cast<float>(tx), static_cast<float>(ty) + bump, 1.0f, 1.0f};
      drawFrame(renderer, atlas, tileFrame(tile), rect, false, false);
    }
  }

  const world::World& world = session.world();
  const auto draw_entity = [&](world::Entity e) {
    const world::Transform& previous = world.previousTransform(e);
    const world::Transform& current = world.transform(e);
    const float x = previous.x + (current.x - previous.x) * alpha;
    const float y = previous.y + (current.y - previous.y) * alpha;

    const world::Collider& collider = world.collider(e);
    const world::Sprite& sprite = world.sprite(e);
    const render::Rect rect{x + (collider.w - sprite.w) * 0.5f, y, sprite.w, sprite.h};
    if (rect.x + rect.w < visible.x || rect.x > visible.x + visible.w) {
      return;
    }
    drawFrame(renderer, atlas, sprite.frame, rect, sprite.flip_x, sprite.flip_y);
  };

  constexpr world::ComponentMask kDrawable = world::kTransform | world::kCollider | world::kSprite;
  for (world::Entity e = 0; e < static_cast<world::Entity>(world.entityCount()); ++e) {
    if (e != session.player() && world.has(e, kDrawable)) {
      draw_entity(e);
    }
  }
  draw_entity(session.player());
}

}  // namespace mario::game
