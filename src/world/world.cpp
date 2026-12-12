#include "mario/world/world.hpp"

namespace mario::world {

Entity World::createEntity(ComponentMask components) {
  const auto id = static_cast<Entity>(masks_.size());
  masks_.push_back(components);
  transforms_.emplace_back();
  previous_transforms_.emplace_back();
  velocities_.emplace_back();
  colliders_.emplace_back();
  sprites_.emplace_back();
  bodies_.emplace_back();
  player_states_.emplace_back();
  enemies_.emplace_back();
  effects_.emplace_back();
  return id;
}

void World::clear() {
  masks_.clear();
  transforms_.clear();
  previous_transforms_.clear();
  velocities_.clear();
  colliders_.clear();
  sprites_.clear();
  bodies_.clear();
  player_states_.clear();
  enemies_.clear();
  effects_.clear();
}

std::optional<Entity> World::findFirst(ComponentMask components) const {
  for (Entity e = 0; e < static_cast<Entity>(masks_.size()); ++e) {
    if (has(e, components)) {
      return e;
    }
  }
  return std::nullopt;
}

}  // namespace mario::world
