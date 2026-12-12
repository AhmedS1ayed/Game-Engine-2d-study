#include "mario/game/player_controller.hpp"

#include "mario/game/sprite_frames.hpp"
#include "mario/platform/input.hpp"
#include "mario/world/world.hpp"

#include <algorithm>
#include <cmath>

namespace mario::game {
namespace {

float approach(float value, float target, float max_delta) {
  if (value < target) {
    return std::min(value + max_delta, target);
  }
  return std::max(value - max_delta, target);
}

}  // namespace

void updatePlayerIntent(world::World& world, const platform::InputState& input, float dt,
                        const PlayerTuning& tuning) {
  constexpr world::ComponentMask kRequired = world::kPlayer | world::kVelocity | world::kBody;

  for (world::Entity e = 0; e < static_cast<world::Entity>(world.entityCount()); ++e) {
    if (!world.has(e, kRequired)) {
      continue;
    }
    world::Velocity& velocity = world.velocity(e);
    world::PlayerState& state = world.playerState(e);
    const bool grounded = world.body(e).grounded;

    const float direction = (input.right.down ? 1.0f : 0.0f) - (input.left.down ? 1.0f : 0.0f);
    if (direction != 0.0f) {
      const float accel = grounded ? tuning.ground_accel : tuning.air_accel;
      velocity.x = approach(velocity.x, direction * tuning.max_run_speed, accel * dt);
    } else if (grounded) {
      velocity.x = approach(velocity.x, 0.0f, tuning.ground_friction * dt);
    }

    state.coyote_timer = grounded ? tuning.coyote_time : state.coyote_timer - dt;
    state.jump_buffer_timer =
        input.jump.pressed ? tuning.jump_buffer_time : state.jump_buffer_timer - dt;

    if (state.jump_buffer_timer > 0.0f && state.coyote_timer > 0.0f) {
      velocity.y = tuning.jump_speed;
      state.jump_buffer_timer = 0.0f;
      state.coyote_timer = 0.0f;
      state.can_cut_jump = true;
    }
    if (state.can_cut_jump && !input.jump.down && velocity.y > 0.0f) {
      velocity.y *= tuning.jump_release_factor;
      state.can_cut_jump = false;
    }
    if (velocity.y <= 0.0f) {
      state.can_cut_jump = false;
    }
  }
}

void updatePlayerAnimation(world::World& world, float dt) {
  constexpr world::ComponentMask kRequired =
      world::kPlayer | world::kVelocity | world::kBody | world::kSprite;
  constexpr float kRunFramesPerTile = 1.6f;

  for (world::Entity e = 0; e < static_cast<world::Entity>(world.entityCount()); ++e) {
    if (!world.has(e, kRequired)) {
      continue;
    }
    const world::Velocity& velocity = world.velocity(e);
    world::Sprite& sprite = world.sprite(e);

    if (velocity.x > 0.05f) {
      sprite.flip_x = false;
    } else if (velocity.x < -0.05f) {
      sprite.flip_x = true;
    }

    if (!world.body(e).grounded) {
      sprite.frame = frames::kPlayerJump;
    } else if (std::abs(velocity.x) > 0.3f) {
      sprite.anim_time += dt * std::abs(velocity.x) * kRunFramesPerTile;
      const int step = static_cast<int>(sprite.anim_time) % 2;
      sprite.frame = step == 0 ? frames::kPlayerRun0 : frames::kPlayerRun1;
    } else {
      sprite.anim_time = 0.0f;
      sprite.frame = frames::kPlayerIdle;
    }
  }
}

}  // namespace mario::game
