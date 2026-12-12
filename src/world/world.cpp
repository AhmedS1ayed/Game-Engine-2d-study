#include "mario/world/world.hpp"

namespace mario::world {

Entity World::createEntity() {
  const Entity id = static_cast<Entity>(transforms_.size());
  transforms_.push_back(Transform{});
  return id;
}

void World::clear() {
  transforms_.clear();
}

}  // namespace mario::world
