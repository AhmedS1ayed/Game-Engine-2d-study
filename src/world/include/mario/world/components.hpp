#pragma once

#include <cstdint>

namespace mario::world {

/// Bottom-left corner of the entity in world units (1 unit = 1 tile, +y up).
struct Transform {
  float x = 0.0f;
  float y = 0.0f;
};

/// World units per second.
struct Velocity {
  float x = 0.0f;
  float y = 0.0f;
};

/// Axis-aligned box anchored at Transform (bottom-left), in world units.
struct Collider {
  float w = 1.0f;
  float h = 1.0f;
};

/// Atlas frame to draw; the quad is `w` x `h`, centred horizontally on the
/// collider and resting on its bottom edge.
struct Sprite {
  int frame = 0;
  float w = 1.0f;
  float h = 1.0f;
  bool flip_x = false;
  bool flip_y = false;
  float anim_time = 0.0f;
};

/// Result of the last physics step for entities that collide with tiles.
struct Body {
  bool grounded = false;
  bool hit_wall = false;
  bool hit_ceiling = false;
  int ceiling_tx = 0;  // tile the head hit, valid when hit_ceiling
  int ceiling_ty = 0;
};

/// Jump-assist timers for the player (seconds remaining).
struct PlayerState {
  float coyote_timer = 0.0f;       // can still jump after leaving a ledge
  float jump_buffer_timer = 0.0f;  // jump pressed slightly before landing
  bool can_cut_jump = false;       // releasing jump may still shorten this jump
};

struct Enemy {
  float walk_speed = 2.0f;
  float direction = -1.0f;
  bool active = false;  // starts walking once the player gets near
  bool squashed = false;
  float squash_timer = 0.0f;
};

/// Short-lived visual (e.g. a coin popping out of a block), removed at zero.
struct Effect {
  float time_left = 0.0f;
};

using ComponentMask = std::uint32_t;

enum ComponentBit : ComponentMask {
  kTransform = 1u << 0,
  kVelocity = 1u << 1,
  kCollider = 1u << 2,
  kSprite = 1u << 3,
  kBody = 1u << 4,
  kPlayer = 1u << 5,  // data: PlayerState
  kEnemy = 1u << 6,   // data: Enemy
  kCoin = 1u << 7,    // tag, no data
  kEffect = 1u << 8,  // data: Effect
};

}  // namespace mario::world
