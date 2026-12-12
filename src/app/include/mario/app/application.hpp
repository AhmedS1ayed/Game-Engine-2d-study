#pragma once

namespace mario::app {

struct AppConfig {
  int window_width = 1280;
  int window_height = 720;
  const char* window_title = "Mario 2D Engine Study";
  float clear_r = 0.36f;
  float clear_g = 0.58f;
  float clear_b = 0.99f;
  /// Fixed simulation step (seconds). 60 Hz matches common platformer feel.
  double fixed_dt = 1.0 / 60.0;
  /// argv[0]; used to find the assets folder next to the executable.
  const char* executable_path = nullptr;
  /// Paths relative to the assets folder.
  const char* level_path = "levels/level1.txt";
  const char* atlas_path = "textures/atlas.png";
  const char* font_path = "textures/font.png";
};

/// Owns init order, fixed-timestep loop, and clean RAII shutdown.
class Application {
public:
  explicit Application(AppConfig config = {});
  int run();

private:
  AppConfig config_;
};

}  // namespace mario::app
