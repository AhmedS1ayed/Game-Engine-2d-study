#pragma once

#include "mario/world/components.hpp"

#include <cstdint>
#include <optional>
#include <vector>

namespace mario::world {

using Entity = std::uint32_t;

/// Entity storage as dense parallel arrays indexed by Entity id. Every entity
/// has a slot in every array; `mask(e)` says which slots are meaningful.
/// Destroyed entities keep their slot with an empty mask; ids are never reused,
/// so a stored id can't silently start pointing at a different entity.
/// Storage only: gameplay rules live in game/ systems.
class World {
public:
  Entity createEntity(ComponentMask components);
  void destroyEntity(Entity e) { masks_[e] = 0; }
  void clear();

  /// Number of slots, including destroyed ones; iterate with has().
  [[nodiscard]] std::size_t entityCount() const { return masks_.size(); }
  [[nodiscard]] ComponentMask mask(Entity e) const { return masks_[e]; }
  [[nodiscard]] bool alive(Entity e) const { return masks_[e] != 0; }
  [[nodiscard]] bool has(Entity e, ComponentMask components) const {
    return components != 0 && (masks_[e] & components) == components;
  }
  void addComponents(Entity e, ComponentMask components) { masks_[e] |= components; }
  void removeComponents(Entity e, ComponentMask components) { masks_[e] &= ~components; }

  /// First entity having all of `components`, if any.
  [[nodiscard]] std::optional<Entity> findFirst(ComponentMask components) const;

  /// Copy current transforms into previousTransform() before a simulation step
  /// so rendering can interpolate between the last two steps.
  void snapshotTransforms() { previous_transforms_ = transforms_; }
  /// Makes one entity's previous transform equal its current one (after a teleport).
  void snapshotTransform(Entity e) { previous_transforms_[e] = transforms_[e]; }

  Transform& transform(Entity e) { return transforms_[e]; }
  const Transform& transform(Entity e) const { return transforms_[e]; }
  const Transform& previousTransform(Entity e) const { return previous_transforms_[e]; }
  Velocity& velocity(Entity e) { return velocities_[e]; }
  const Velocity& velocity(Entity e) const { return velocities_[e]; }
  Collider& collider(Entity e) { return colliders_[e]; }
  const Collider& collider(Entity e) const { return colliders_[e]; }
  Sprite& sprite(Entity e) { return sprites_[e]; }
  const Sprite& sprite(Entity e) const { return sprites_[e]; }
  Body& body(Entity e) { return bodies_[e]; }
  const Body& body(Entity e) const { return bodies_[e]; }
  PlayerState& playerState(Entity e) { return player_states_[e]; }
  const PlayerState& playerState(Entity e) const { return player_states_[e]; }
  Enemy& enemy(Entity e) { return enemies_[e]; }
  const Enemy& enemy(Entity e) const { return enemies_[e]; }
  Effect& effect(Entity e) { return effects_[e]; }
  const Effect& effect(Entity e) const { return effects_[e]; }

private:
  std::vector<ComponentMask> masks_;
  std::vector<Transform> transforms_;
  std::vector<Transform> previous_transforms_;
  std::vector<Velocity> velocities_;
  std::vector<Collider> colliders_;
  std::vector<Sprite> sprites_;
  std::vector<Body> bodies_;
  std::vector<PlayerState> player_states_;
  std::vector<Enemy> enemies_;
  std::vector<Effect> effects_;
};

}  // namespace mario::world
