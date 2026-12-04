#include "mario/app/application.hpp"

#include "mario/platform/glfw_runtime.hpp"
#include "mario/platform/input.hpp"
#include "mario/platform/time.hpp"
#include "mario/platform/window.hpp"
#include "mario/render/renderer.hpp"

namespace mario::app {

Application::Application(AppConfig config) : config_(config) {}

int Application::run() {
  platform::GlfwRuntime glfw_runtime;

  platform::Window::Config window_config;
  window_config.width = config_.window_width;
  window_config.height = config_.window_height;
  window_config.title = config_.window_title;

  platform::Window window(window_config);

  render::Renderer renderer;
  renderer.setClearColor(config_.clear_r, config_.clear_g, config_.clear_b);

  double previous = platform::nowSeconds();
  (void)previous;

  while (!window.shouldClose()) {
    window.pollEvents();

    const platform::InputState input = platform::pollInput(window);
    if (input.escape) {
      window.setShouldClose(true);
    }

    renderer.beginFrame(window.framebufferWidth(), window.framebufferHeight());
    renderer.endFrame();
    window.swapBuffers();
  }

  return 0;
}

}  // namespace mario::app
