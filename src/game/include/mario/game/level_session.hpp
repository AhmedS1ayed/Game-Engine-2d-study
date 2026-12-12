#pragma once

#include "mario/assets/level_loader.hpp"
#include "mario/game/enemies.hpp"
#include "mario/game/player_controller.hpp"
#include "mario/game/tile_collision.hpp"
#include "mario/game/tile_map.hpp"
#include "mario/render/types.hpp"
#include "mario/world/world.hpp"

#include <vector>

namespace mario::platform {
struct InputState;
}

namespace mario::game {

enum class SessionStatus {
  Playing,
  Dying,    // death animation running; input ignored
  Dead,     // animation finished; the caller decides: retry or game over
  Cleared,  // player touched the flag
};

/// One run of a level: owns the TileMap and World built from LevelData and
/// runs the gameplay systems in order each fixed tick. Holds no GL resources,
/// so it can be ticked headless in tests.
class LevelSession {
public:
  explicit LevelSession(assets::LevelData level);

  /// Rebuilds tiles and entities from the level data (fresh attempt).
  void reset();

  /// One fixed simulation step:
  /// enemies → player input → physics → block hits → contacts → effects → goal.
  void tick(const platform::InputState& input, float dt);

  [[nodiscard]] SessionStatus status() const { return status_; }
  [[nodiscard]] const TileMap& tiles() const { return tiles_; }
  [[nodiscard]] const world::World& world() const { return world_; }
  [[nodiscard]] world::Entity player() const { return player_; }

  /// Coins collected since the last call (coins persist across attempts, so
  /// the caller keeps the running total).
  int consumeCoinsCollected();

  /// Vertical draw offset of a tile currently bouncing after a hit from below.
  [[nodiscard]] float tileBumpOffset(int tx, int ty) const;

  /// Player box centre blended between the last two ticks (alpha in [0, 1]).
  [[nodiscard]] render::Vec2 interpolatedPlayerCenter(float alpha) const;

private:
  struct BlockBump {
    int tx = 0;
    int ty = 0;
    float time = 0.0f;
  };

  void spawnEntities();
  void hitBlockFromBelow(int tx, int ty);
  void updateEffects(float dt);
  void updateBumps(float dt);
  void startDying(bool hop);
  void tickDying(float dt);
  [[nodiscard]] bool playerTouchesGoal() const;

  assets::LevelData level_;
  TileMap tiles_;
  world::World world_;
  world::Entity player_ = 0;
  std::vector<BlockBump> bumps_;
  SessionStatus status_ = SessionStatus::Playing;
  float dying_time_ = 0.0f;
  int coins_collected_ = 0;
  PlayerTuning tuning_;
  PhysicsParams physics_;
  EnemyTuning enemy_tuning_;
};

}  // namespace mario::game
