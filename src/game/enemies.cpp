#include "mario/game/enemies.hpp"

#include "mario/game/sprite_frames.hpp"
#include "mario/world/world.hpp"

#include <cmath>

namespace mario::game {

void squashEnemy(world::World& world, world::Entity entity, const EnemyTuning& tuning) {
  world::Enemy& enemy = world.enemy(entity);
  enemy.squashed = true;
  enemy.squash_timer = tuning.squash_duration;
  world.velocity(entity).x = 0.0f;
  world.sprite(entity).frame = frames::kGoombaFlat;
}

void updateEnemies(world::World& world, float player_center_x, float dt,
                   const EnemyTuning& tuning) {
  constexpr world::ComponentMask kRequired =
      world::kEnemy | world::kTransform | world::kVelocity | world::kBody | world::kSprite;
  constexpr float kWalkFrameSeconds = 0.18f;

  for (world::Entity e = 0; e < static_cast<world::Entity>(world.entityCount()); ++e) {
    if (!world.has(e, kRequired)) {
      continue;
    }
    world::Enemy& enemy = world.enemy(e);
    const world::Transform& transform = world.transform(e);

    if (transform.y < tuning.fall_out_depth) {
      world.destroyEntity(e);
      continue;
    }
    if (enemy.squashed) {
      enemy.squash_timer -= dt;
      if (enemy.squash_timer <= 0.0f) {
        world.destroyEntity(e);
      }
      continue;
    }

    if (!enemy.active && std::abs(transform.x - player_center_x) < tuning.activation_distance) {
      enemy.active = true;
    }
    if (!enemy.active) {
      continue;
    }

    if (world.body(e).hit_wall) {
      enemy.direction = -enemy.direction;
    }
    world.velocity(e).x = enemy.direction * enemy.walk_speed;

    world::Sprite& sprite = world.sprite(e);
    sprite.anim_time += dt;
    const bool second_frame = static_cast<int>(sprite.anim_time / kWalkFrameSeconds) % 2 == 1;
    sprite.frame = second_frame ? frames::kGoombaWalk1 : frames::kGoombaWalk0;
  }
}

}  // namespace mario::game
