#include "mario/game/player_controller.hpp"

#include "mario/platform/input.hpp"
#include "mario/world/world.hpp"

namespace mario::game {

void updatePlayer(mario::world::World& /*world*/, const mario::platform::InputState& /*input*/,
                  float /*dt*/) {
  // Run / jump / facing arrive with the platformer slice.
}

}  // namespace mario::game
