#include "mario/game/contacts.hpp"

#include "mario/world/world.hpp"

namespace mario::game {
namespace {

// How far below an enemy's top the feet may have been last step and still count
// as landing on it; about one step of maximum fall speed.
constexpr float kStompTolerance = 0.35f;

}  // namespace

bool overlaps(const world::Transform& a, const world::Collider& ca, const world::Transform& b,
              const world::Collider& cb) {
  return a.x < b.x + cb.w && b.x < a.x + ca.w && a.y < b.y + cb.h && b.y < a.y + ca.h;
}

ContactResult resolvePlayerContacts(world::World& world, world::Entity player,
                                    const PlayerTuning& player_tuning,
                                    const EnemyTuning& enemy_tuning) {
  ContactResult result;
  const world::Transform& player_t = world.transform(player);
  const world::Collider& player_c = world.collider(player);
  const float previous_feet = world.previousTransform(player).y;

  for (world::Entity e = 0; e < static_cast<world::Entity>(world.entityCount()); ++e) {
    if (e == player || !world.has(e, world::kTransform | world::kCollider)) {
      continue;
    }
    if (!overlaps(player_t, player_c, world.transform(e), world.collider(e))) {
      continue;
    }

    if (world.has(e, world::kCoin)) {
      world.destroyEntity(e);
      ++result.coins;
      continue;
    }

    if (world.has(e, world::kEnemy) && !world.enemy(e).squashed) {
      const float enemy_top = world.transform(e).y + world.collider(e).h;
      const bool falling = world.velocity(player).y <= 0.0f;
      if (falling && previous_feet >= enemy_top - kStompTolerance) {
        squashEnemy(world, e, enemy_tuning);
        world.velocity(player).y = player_tuning.stomp_bounce_speed;
        world.playerState(player).can_cut_jump = false;
        ++result.stomps;
      } else {
        result.hurt = true;
      }
    }
  }

  if (result.stomps > 0) {
    result.hurt = false;
  }
  return result;
}

}  // namespace mario::game
