#pragma once

namespace mario::platform {
struct InputState;
}

namespace mario::world {
class World;
}

namespace mario::game {

/// Movement feel, in tiles and seconds.
struct PlayerTuning {
  float ground_accel = 45.0f;
  float air_accel = 28.0f;
  float ground_friction = 35.0f;
  float max_run_speed = 7.0f;
  float jump_speed = 18.0f;
  /// Releasing jump while rising multiplies upward speed by this (variable jump height).
  float jump_release_factor = 0.45f;
  /// Grace period to still jump after running off a ledge.
  float coyote_time = 0.08f;
  /// A jump pressed this long before landing still fires on landing.
  float jump_buffer_time = 0.12f;
  /// Upward speed after stomping an enemy.
  float stomp_bounce_speed = 12.0f;
};

/// Input → velocity for entities tagged kPlayer. Runs before physics each tick.
/// No GLFW/OpenGL includes on purpose: input arrives as a plain snapshot.
void updatePlayerIntent(world::World& world, const platform::InputState& input, float dt,
                        const PlayerTuning& tuning = {});

/// Picks idle / run / jump frames and facing from the physics result.
void updatePlayerAnimation(world::World& world, float dt);

}  // namespace mario::game
