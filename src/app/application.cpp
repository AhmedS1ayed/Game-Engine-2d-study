#include "mario/app/application.hpp"

#include "mario/app/fixed_timestep.hpp"
#include "mario/game/player_controller.hpp"
#include "mario/platform/glfw_runtime.hpp"
#include "mario/platform/input.hpp"
#include "mario/platform/time.hpp"
#include "mario/platform/window.hpp"
#include "mario/render/renderer.hpp"
#include "mario/world/world.hpp"

namespace mario::app {

Application::Application(AppConfig config) : config_(config) {}

int Application::run() {
  // Declaration order = init order; reverse destruction keeps GL alive until
  // higher layers are gone (RAII shutdown).
  platform::GlfwRuntime glfw_runtime;

  platform::Window::Config window_config;
  window_config.width = config_.window_width;
  window_config.height = config_.window_height;
  window_config.title = config_.window_title;

  platform::Window window(window_config);
  platform::Input input;
  render::Renderer renderer;
  renderer.setClearColor(config_.clear_r, config_.clear_g, config_.clear_b);

  world::World world;

  FixedTimestep clock;
  clock.fixed_dt = config_.fixed_dt;

  double previous = platform::nowSeconds();

  while (!window.shouldClose()) {
    window.pollEvents();

    const double now = platform::nowSeconds();
    const double frame_dt = platform::deltaSeconds(previous);
    previous = now;

    const platform::InputState input_state = input.sample(window);
    if (input_state.escape.down) {
      window.setShouldClose(true);
    }

    const int steps = clock.advance(frame_dt);
    const float step_dt = static_cast<float>(clock.fixed_dt);
    platform::InputState step_input = input_state;
    for (int i = 0; i < steps; ++i) {
      // Gameplay systems run on the fixed step; stubs for now.
      game::updatePlayer(world, step_input, step_dt);
      // Edges are per display frame — consume after the first sim step so a
      // jump press does not repeat when several fixed ticks catch up.
      step_input.left.pressed = false;
      step_input.right.pressed = false;
      step_input.jump.pressed = false;
      step_input.escape.pressed = false;
    }

    // Interpolation factor reserved for the rendering milestone.
    (void)clock.alpha();

    renderer.beginFrame(window.framebufferWidth(), window.framebufferHeight());
    renderer.endFrame();
    window.swapBuffers();
  }

  return 0;
}

}  // namespace mario::app
