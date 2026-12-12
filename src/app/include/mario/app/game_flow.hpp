#pragma once

#include "mario/assets/level_loader.hpp"
#include "mario/game/level_session.hpp"
#include "mario/render/camera_2d.hpp"
#include "mario/render/text.hpp"

namespace mario::platform {
struct InputState;
}

namespace mario::render {
class Renderer;
class Texture2D;
}  // namespace mario::render

namespace mario::app {

enum class Mode {
  Title,
  Playing,
  GameOver,
  CourseClear,
};

/// Textures the flow draws with; either may be null (fallback / no text).
struct DrawResources {
  const render::Texture2D* atlas = nullptr;
  render::BitmapFont font;
};

/// Mode state machine above a LevelSession: title → playing → game over /
/// course clear → title. Owns lives and the coin total, which outlive a
/// single attempt. tick() is headless, so transitions are unit-testable.
class GameFlow {
public:
  explicit GameFlow(assets::LevelData level, int starting_lives = 3);

  void tick(const platform::InputState& input, float dt);

  /// Whole frame: world pass with the follow camera, then the screen-space HUD.
  void draw(render::Renderer& renderer, const DrawResources& resources, int framebuffer_width,
            int framebuffer_height, float alpha);

  [[nodiscard]] Mode mode() const { return mode_; }
  [[nodiscard]] int lives() const { return lives_; }
  [[nodiscard]] int coins() const { return coins_; }
  [[nodiscard]] const game::LevelSession& session() const { return session_; }

private:
  void setMode(Mode mode);
  void drawHud(render::Renderer& renderer, const render::BitmapFont& font, float aspect) const;

  game::LevelSession session_;
  Mode mode_ = Mode::Title;
  float mode_time_ = 0.0f;
  int starting_lives_ = 3;
  int lives_ = 3;
  int coins_ = 0;
  render::Camera2D camera_;
};

}  // namespace mario::app
