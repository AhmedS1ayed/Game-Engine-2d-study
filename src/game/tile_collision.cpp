#include "mario/game/tile_collision.hpp"

#include "mario/game/tile_map.hpp"
#include "mario/world/world.hpp"

#include <algorithm>
#include <cmath>

namespace mario::game {
namespace {

// Keeps a box that exactly touches a tile edge from counting as overlapping it.
constexpr float kEdgeEpsilon = 1e-4f;

int tileFloor(float v) {
  return static_cast<int>(std::floor(v));
}

}  // namespace

CollisionResult moveAndCollide(world::Transform& transform, world::Velocity& velocity,
                               const world::Collider& collider, const TileMap& tiles, float dt) {
  CollisionResult result;

  // X axis: test the column the leading edge moved into, across the box's rows.
  transform.x += velocity.x * dt;
  if (velocity.x != 0.0f) {
    const int ty0 = tileFloor(transform.y);
    const int ty1 = tileFloor(transform.y + collider.h - kEdgeEpsilon);
    const bool moving_right = velocity.x > 0.0f;
    const int tx = moving_right ? tileFloor(transform.x + collider.w - kEdgeEpsilon)
                                : tileFloor(transform.x);
    for (int ty = ty0; ty <= ty1; ++ty) {
      if (tiles.isSolid(tx, ty)) {
        transform.x = moving_right ? static_cast<float>(tx) - collider.w
                                   : static_cast<float>(tx + 1);
        velocity.x = 0.0f;
        result.hit_wall = true;
        break;
      }
    }
  }

  // Y axis: same idea with the row the leading edge moved into.
  transform.y += velocity.y * dt;
  if (velocity.y != 0.0f) {
    const int tx0 = tileFloor(transform.x);
    const int tx1 = tileFloor(transform.x + collider.w - kEdgeEpsilon);
    const bool moving_up = velocity.y > 0.0f;
    const int ty = moving_up ? tileFloor(transform.y + collider.h - kEdgeEpsilon)
                             : tileFloor(transform.y);
    const float center_x = transform.x + collider.w * 0.5f;
    bool hit = false;
    int hit_tx = 0;
    for (int tx = tx0; tx <= tx1; ++tx) {
      if (!tiles.isSolid(tx, ty)) {
        continue;
      }
      const float distance = std::abs(static_cast<float>(tx) + 0.5f - center_x);
      if (!hit || distance < std::abs(static_cast<float>(hit_tx) + 0.5f - center_x)) {
        hit_tx = tx;
      }
      hit = true;
    }
    if (hit) {
      if (moving_up) {
        transform.y = static_cast<float>(ty) - collider.h;
        result.hit_ceiling = true;
        result.ceiling_tx = hit_tx;
        result.ceiling_ty = ty;
      } else {
        transform.y = static_cast<float>(ty + 1);
        result.landed = true;
      }
      velocity.y = 0.0f;
    }
  }

  return result;
}

void stepBodies(world::World& world, const TileMap& tiles, float dt, const PhysicsParams& params) {
  constexpr world::ComponentMask kRequired =
      world::kTransform | world::kVelocity | world::kCollider | world::kBody;

  for (world::Entity e = 0; e < static_cast<world::Entity>(world.entityCount()); ++e) {
    if (!world.has(e, kRequired)) {
      continue;
    }
    world::Velocity& velocity = world.velocity(e);
    velocity.y = std::max(velocity.y - params.gravity * dt, -params.max_fall_speed);

    const CollisionResult hit =
        moveAndCollide(world.transform(e), velocity, world.collider(e), tiles, dt);
    world::Body& body = world.body(e);
    body.grounded = hit.landed;
    body.hit_wall = hit.hit_wall;
    body.hit_ceiling = hit.hit_ceiling;
    body.ceiling_tx = hit.ceiling_tx;
    body.ceiling_ty = hit.ceiling_ty;
  }
}

}  // namespace mario::game
