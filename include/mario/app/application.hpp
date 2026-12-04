#pragma once

namespace mario::app {

struct AppConfig {
  int window_width = 1280;
  int window_height = 720;
  const char* window_title = "Mario 2D Engine Study";
  float clear_r = 0.15f;
  float clear_g = 0.35f;
  float clear_b = 0.55f;
};

/// Owns init order and the scaffold main loop (clear-color window).
class Application {
public:
  explicit Application(AppConfig config = {});
  int run();

private:
  AppConfig config_;
};

}  // namespace mario::app
