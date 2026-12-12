#pragma once

#include "mario/world/components.hpp"

namespace mario::world {
class World;
}

namespace mario::game {

class TileMap;

struct CollisionResult {
  bool hit_wall = false;
  bool landed = false;
  bool hit_ceiling = false;
  int ceiling_tx = 0;  // when the head spans two tiles, the one nearer the box centre
  int ceiling_ty = 0;
};

/// Moves a box by velocity * dt against solid tiles, one axis at a time
/// (X, then Y), snapping to the tile edge and zeroing velocity on contact.
/// Assumes a step moves less than one tile (no continuous collision).
CollisionResult moveAndCollide(world::Transform& transform, world::Velocity& velocity,
                               const world::Collider& collider, const TileMap& tiles, float dt);

struct PhysicsParams {
  float gravity = 45.0f;         // tiles / s^2
  float max_fall_speed = 20.0f;  // tiles / s, keeps steps under one tile at 60 Hz
};

/// Gravity + tile collision for every entity with Transform, Velocity, Collider and Body.
void stepBodies(world::World& world, const TileMap& tiles, float dt,
                const PhysicsParams& params = {});

}  // namespace mario::game
