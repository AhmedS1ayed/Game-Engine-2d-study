#pragma once

namespace mario::platform {
struct InputState;
}

namespace mario::world {
class World;
}

namespace mario::game {

/// Player movement system stub — no GLFW/OpenGL includes on purpose.
void updatePlayer(mario::world::World& world, const mario::platform::InputState& input,
                  float dt);

}  // namespace mario::game
