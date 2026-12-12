#pragma once

#include "mario/game/enemies.hpp"
#include "mario/game/player_controller.hpp"
#include "mario/world/world.hpp"

namespace mario::game {

[[nodiscard]] bool overlaps(const world::Transform& a, const world::Collider& ca,
                            const world::Transform& b, const world::Collider& cb);

struct ContactResult {
  bool hurt = false;
  int stomps = 0;
  int coins = 0;
};

/// Player vs enemies and coins, after physics. Landing on an enemy from above
/// (falling, and last step's feet were near its top) squashes it and bounces
/// the player; any other touch hurts. Touching a coin collects it.
ContactResult resolvePlayerContacts(world::World& world, world::Entity player,
                                    const PlayerTuning& player_tuning = {},
                                    const EnemyTuning& enemy_tuning = {});

}  // namespace mario::game
