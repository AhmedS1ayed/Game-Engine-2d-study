#pragma once

#include "mario/world/world.hpp"

namespace mario::game {

struct EnemyTuning {
  /// Enemies wake up when the player is this close horizontally (about a screen).
  float activation_distance = 16.0f;
  float squash_duration = 0.5f;
  float fall_out_depth = -3.0f;
};

/// Goomba behaviour: wait until the player is near, walk, turn around at
/// walls (using last step's Body::hit_wall), animate, and clean up squashed or
/// fallen enemies. Runs before physics each tick.
void updateEnemies(world::World& world, float player_center_x, float dt,
                   const EnemyTuning& tuning = {});

/// Marks an enemy as defeated: it stops, shows the flat frame, and is removed
/// after EnemyTuning::squash_duration.
void squashEnemy(world::World& world, world::Entity entity, const EnemyTuning& tuning = {});

}  // namespace mario::game
