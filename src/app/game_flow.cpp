#include "mario/app/game_flow.hpp"

#include "mario/game/camera_follow.hpp"
#include "mario/game/level_draw.hpp"
#include "mario/platform/input.hpp"
#include "mario/render/renderer.hpp"

#include <cmath>
#include <string>
#include <utility>

namespace mario::app {
namespace {

// Menus ignore Enter briefly after a mode change so one press can't skip two screens.
constexpr float kMenuInputDelay = 0.5f;
constexpr float kHudHeight = 30.0f;

std::string twoDigits(int value) {
  std::string text = std::to_string(value);
  return text.size() < 2 ? "0" + text : text;
}

}  // namespace

GameFlow::GameFlow(assets::LevelData level, int starting_lives)
    : session_(std::move(level)), starting_lives_(starting_lives), lives_(starting_lives) {}

void GameFlow::setMode(Mode mode) {
  mode_ = mode;
  mode_time_ = 0.0f;
}

void GameFlow::tick(const platform::InputState& input, float dt) {
  mode_time_ += dt;
  const bool start = input.start.pressed && mode_time_ >= kMenuInputDelay;

  switch (mode_) {
    case Mode::Title:
      if (start) {
        lives_ = starting_lives_;
        coins_ = 0;
        session_.reset();
        setMode(Mode::Playing);
      }
      break;

    case Mode::Playing:
      session_.tick(input, dt);
      coins_ += session_.consumeCoinsCollected();
      if (session_.status() == game::SessionStatus::Dead) {
        --lives_;
        if (lives_ > 0) {
          session_.reset();
        } else {
          setMode(Mode::GameOver);
        }
      } else if (session_.status() == game::SessionStatus::Cleared) {
        setMode(Mode::CourseClear);
      }
      break;

    case Mode::GameOver:
    case Mode::CourseClear:
      if (start) {
        session_.reset();
        setMode(Mode::Title);
      }
      break;
  }
}

void GameFlow::draw(render::Renderer& renderer, const DrawResources& resources,
                    int framebuffer_width, int framebuffer_height, float alpha) {
  const float aspect =
      static_cast<float>(framebuffer_width) / static_cast<float>(framebuffer_height);

  // Following the interpolated position keeps the camera as smooth as the sprite.
  game::updateCameraFollow(camera_, session_.interpolatedPlayerCenter(alpha),
                           static_cast<float>(session_.tiles().width()),
                           static_cast<float>(session_.tiles().height()), aspect);

  renderer.beginFrame(framebuffer_width, framebuffer_height, camera_);
  game::drawLevel(renderer, session_, resources.atlas, camera_.visibleRect(aspect), alpha);
  drawHud(renderer, resources.font, aspect);
  renderer.endFrame();
}

void GameFlow::drawHud(render::Renderer& renderer, const render::BitmapFont& font,
                       float aspect) const {
  // Screen-space camera: (0, 0) bottom-left, kHudHeight units tall.
  render::Camera2D hud;
  hud.view_height = kHudHeight;
  const float width = hud.visibleWidth(aspect);
  hud.x = width * 0.5f;
  hud.y = kHudHeight * 0.5f;
  renderer.setCamera(hud);

  const float center = width * 0.5f;
  const std::string lives = "MARIO x" + std::to_string(lives_);
  const std::string coins = "COINS x" + twoDigits(coins_);

  if (mode_ != Mode::Title) {
    render::drawText(renderer, font, lives, 1.0f, kHudHeight - 2.0f, 1.0f);
    render::drawTextCentered(renderer, font, "WORLD 1-1", center, kHudHeight - 2.0f, 1.0f);
    render::drawText(renderer, font, coins, width - 1.0f - render::textWidth(coins, 1.0f),
                     kHudHeight - 2.0f, 1.0f);
  }
  if (mode_ == Mode::Playing) {
    return;
  }

  renderer.drawRect(render::Rect{0.0f, 0.0f, width, kHudHeight}, {0.0f, 0.0f, 0.0f, 0.55f});
  const bool blink_on = std::fmod(mode_time_, 1.0f) < 0.65f || mode_time_ < kMenuInputDelay;

  switch (mode_) {
    case Mode::Title:
      render::drawTextCentered(renderer, font, "SUPER MARIO STUDY", center, 22.0f, 2.0f);
      render::drawTextCentered(renderer, font, "ARROWS OR A-D MOVE   SPACE JUMP", center, 14.5f,
                               0.75f, {0.85f, 0.85f, 0.85f, 1.0f});
      break;
    case Mode::GameOver:
      render::drawTextCentered(renderer, font, "GAME OVER", center, 22.0f, 2.0f);
      break;
    case Mode::CourseClear:
      render::drawTextCentered(renderer, font, "COURSE CLEAR!", center, 22.0f, 2.0f);
      render::drawTextCentered(renderer, font, coins, center, 19.5f, 1.0f);
      break;
    case Mode::Playing:
      break;
  }
  if (blink_on) {
    render::drawTextCentered(renderer, font, "PRESS ENTER", center, 16.5f, 1.0f,
                             {1.0f, 0.85f, 0.2f, 1.0f});
  }
}

}  // namespace mario::app
