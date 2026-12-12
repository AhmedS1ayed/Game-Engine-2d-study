#include "mario/app/application.hpp"

#include "mario/app/fixed_timestep.hpp"
#include "mario/app/game_flow.hpp"
#include "mario/assets/level_loader.hpp"
#include "mario/assets/texture_cache.hpp"
#include "mario/game/sprite_frames.hpp"
#include "mario/platform/glfw_runtime.hpp"
#include "mario/platform/input.hpp"
#include "mario/platform/paths.hpp"
#include "mario/platform/time.hpp"
#include "mario/platform/window.hpp"
#include "mario/render/renderer.hpp"

#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

namespace mario::app {
namespace {

void clearEdges(platform::ButtonState& button) {
  button.pressed = false;
  button.released = false;
}

void clearEdges(platform::InputState& input) {
  clearEdges(input.left);
  clearEdges(input.right);
  clearEdges(input.jump);
  clearEdges(input.escape);
  clearEdges(input.start);
}

/// Takes the latest held state but keeps edges that no tick has consumed yet.
void mergeSample(platform::ButtonState& pending, const platform::ButtonState& sample) {
  pending.down = sample.down;
  pending.pressed = pending.pressed || sample.pressed;
  pending.released = pending.released || sample.released;
}

void mergeSample(platform::InputState& pending, const platform::InputState& sample) {
  mergeSample(pending.left, sample.left);
  mergeSample(pending.right, sample.right);
  mergeSample(pending.jump, sample.jump);
  mergeSample(pending.escape, sample.escape);
  mergeSample(pending.start, sample.start);
}

}  // namespace

Application::Application(AppConfig config) : config_(config) {}

int Application::run() {
  const auto asset_root = platform::findAssetRoot(config_.executable_path);

  std::string level_error;
  auto level = assets::loadLevel(asset_root / config_.level_path, &level_error);
  if (!level) {
    throw std::runtime_error("Failed to load level: " + level_error);
  }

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

  assets::TextureCache textures;
  DrawResources resources;
  resources.atlas = textures.load(asset_root / config_.atlas_path);
  if (resources.atlas == nullptr) {
    std::cerr << "Atlas missing; drawing coloured rectangles instead.\n";
  }
  resources.font = render::BitmapFont{textures.load(asset_root / config_.font_path),
                                      game::kFontGrid, game::kFontCharset};

  GameFlow flow(std::move(*level));

  FixedTimestep clock;
  clock.fixed_dt = config_.fixed_dt;

  double previous = platform::nowSeconds();
  platform::InputState pending_input;

  while (!window.shouldClose()) {
    window.pollEvents();

    const double now = platform::nowSeconds();
    const double frame_dt = now - previous;
    previous = now;

    const platform::InputState input_state = input.sample(window);
    if (input_state.escape.down) {
      window.setShouldClose(true);
    }

    // Edges must reach exactly one tick: kept across frames that run no tick
    // (displays above 60 Hz), and cleared after the first tick so a press does
    // not repeat when several ticks catch up.
    mergeSample(pending_input, input_state);
    const int steps = clock.advance(frame_dt);
    const auto step_dt = static_cast<float>(clock.fixed_dt);
    for (int i = 0; i < steps; ++i) {
      flow.tick(pending_input, step_dt);
      clearEdges(pending_input);
    }

    const int fb_width = window.framebufferWidth();
    const int fb_height = window.framebufferHeight();
    if (fb_width <= 0 || fb_height <= 0) {
      window.swapBuffers();
      continue;  // minimised
    }
    flow.draw(renderer, resources, fb_width, fb_height, static_cast<float>(clock.alpha()));
    window.swapBuffers();
  }

  return 0;
}

}  // namespace mario::app
