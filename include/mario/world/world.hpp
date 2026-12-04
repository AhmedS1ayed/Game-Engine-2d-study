#pragma once

#include <cstdint>
#include <vector>

namespace mario::world {

using Entity = std::uint32_t;

struct Transform {
  float x = 0.0f;
  float y = 0.0f;
};

/// Dense entity + component stores (scaffold). Systems arrive with gameplay.
class World {
public:
  Entity createEntity();
  void clear();

  [[nodiscard]] std::size_t entityCount() const { return transforms_.size(); }
  std::vector<Transform>& transforms() { return transforms_; }
  const std::vector<Transform>& transforms() const { return transforms_; }

private:
  std::vector<Transform> transforms_;
};

}  // namespace mario::world
