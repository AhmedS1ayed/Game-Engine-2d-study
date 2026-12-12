#include "mario/game/level_session.hpp"

#include "mario/game/contacts.hpp"
#include "mario/game/sprite_frames.hpp"
#include "mario/platform/input.hpp"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <utility>

namespace mario::game {
namespace {

constexpr float kPlayerWidth = 0.75f;
constexpr float kPlayerHeight = 0.95f;
constexpr float kFallOutDepth = -3.0f;

constexpr float kBumpDuration = 0.15f;
constexpr float kBumpHeight = 0.35f;
constexpr float kCoinPopSpeed = 13.0f;
constexpr float kCoinPopSeconds = 0.55f;

constexpr float kDeathPause = 0.4f;
constexpr float kDeathHopSpeed = 14.0f;
constexpr float kDeathHopSeconds = 2.4f;
constexpr float kDeathFallSeconds = 1.0f;

Tile tileFromGlyph(char glyph) {
  switch (glyph) {
    case '#':
      return Tile::Ground;
    case 'B':
      return Tile::Brick;
    case '?':
      return Tile::Question;
    case 'F':
      return Tile::FlagTop;
    case '|':
      return Tile::FlagPole;
    default:
      return Tile::Empty;
  }
}

}  // namespace

LevelSession::LevelSession(assets::LevelData level) : level_(std::move(level)) {
  reset();
}

void LevelSession::reset() {
  tiles_ = TileMap(level_.width, level_.height);
  for (int y = 0; y < level_.height; ++y) {
    for (int x = 0; x < level_.width; ++x) {
      tiles_.setTile(x, y, tileFromGlyph(level_.at(x, y)));
    }
  }
  world_.clear();
  bumps_.clear();
  status_ = SessionStatus::Playing;
  dying_time_ = 0.0f;
  coins_collected_ = 0;
  spawnEntities();
  world_.snapshotTransforms();
}

void LevelSession::spawnEntities() {
  player_ = world_.createEntity(world::kTransform | world::kVelocity | world::kCollider |
                                world::kSprite | world::kBody | world::kPlayer);
  world_.collider(player_) = world::Collider{kPlayerWidth, kPlayerHeight};
  world_.sprite(player_).frame = frames::kPlayerIdle;
  world_.transform(player_) = world::Transform{
      static_cast<float>(level_.spawn_x) + (1.0f - kPlayerWidth) * 0.5f,
      static_cast<float>(level_.spawn_y)};

  for (int y = 0; y < level_.height; ++y) {
    for (int x = 0; x < level_.width; ++x) {
      const char glyph = level_.at(x, y);
      if (glyph == 'G') {
        const world::Entity goomba =
            world_.createEntity(world::kTransform | world::kVelocity | world::kCollider |
                                world::kSprite | world::kBody | world::kEnemy);
        world_.collider(goomba) = world::Collider{0.8f, 0.8f};
        world_.transform(goomba) =
            world::Transform{static_cast<float>(x) + 0.1f, static_cast<float>(y)};
        world_.sprite(goomba).frame = frames::kGoombaWalk0;
      } else if (glyph == 'o') {
        const world::Entity coin =
            world_.createEntity(world::kTransform | world::kCollider | world::kSprite | world::kCoin);
        world_.collider(coin) = world::Collider{0.5f, 0.875f};
        world_.transform(coin) =
            world::Transform{static_cast<float>(x) + 0.25f, static_cast<float>(y)};
        world_.sprite(coin).frame = frames::kCoin;
      }
    }
  }
}

int LevelSession::consumeCoinsCollected() {
  return std::exchange(coins_collected_, 0);
}

void LevelSession::tick(const platform::InputState& input, float dt) {
  if (status_ == SessionStatus::Dead || status_ == SessionStatus::Cleared) {
    return;
  }
  world_.snapshotTransforms();
  if (status_ == SessionStatus::Dying) {
    tickDying(dt);
    return;
  }

  const float player_center_x =
      world_.transform(player_).x + world_.collider(player_).w * 0.5f;
  updateEnemies(world_, player_center_x, dt, enemy_tuning_);
  updatePlayerIntent(world_, input, dt, tuning_);
  stepBodies(world_, tiles_, dt, physics_);

  const world::Body& body = world_.body(player_);
  if (body.hit_ceiling) {
    hitBlockFromBelow(body.ceiling_tx, body.ceiling_ty);
  }

  const ContactResult contacts = resolvePlayerContacts(world_, player_, tuning_, enemy_tuning_);
  coins_collected_ += contacts.coins;

  updateEffects(dt);
  updateBumps(dt);

  if (contacts.hurt) {
    startDying(true);
    return;
  }
  if (world_.transform(player_).y < kFallOutDepth) {
    startDying(false);
    return;
  }
  if (playerTouchesGoal()) {
    status_ = SessionStatus::Cleared;
    world_.velocity(player_) = {};
    return;
  }
  updatePlayerAnimation(world_, dt);
}

void LevelSession::hitBlockFromBelow(int tx, int ty) {
  const Tile tile = tiles_.tileAt(tx, ty);
  if (tile != Tile::Question && tile != Tile::Brick) {
    return;
  }
  bumps_.push_back(BlockBump{tx, ty, 0.0f});

  if (tile == Tile::Question) {
    tiles_.setTile(tx, ty, Tile::Used);
    ++coins_collected_;
    const world::Entity coin = world_.createEntity(
        world::kTransform | world::kVelocity | world::kCollider | world::kSprite | world::kEffect);
    world_.transform(coin) = world::Transform{static_cast<float>(tx) + 0.25f,
                                              static_cast<float>(ty + 1)};
    world_.snapshotTransform(coin);
    world_.collider(coin) = world::Collider{0.5f, 0.875f};
    world_.velocity(coin).y = kCoinPopSpeed;
    world_.sprite(coin).frame = frames::kCoin;
    world_.effect(coin).time_left = kCoinPopSeconds;
  }

  // An enemy standing on the bumped block is knocked out.
  const world::Transform block{static_cast<float>(tx), static_cast<float>(ty + 1)};
  const world::Collider block_top{1.0f, 0.1f};
  for (world::Entity e = 0; e < static_cast<world::Entity>(world_.entityCount()); ++e) {
    if (world_.has(e, world::kEnemy) && !world_.enemy(e).squashed &&
        overlaps(block, block_top, world_.transform(e), world_.collider(e))) {
      squashEnemy(world_, e, enemy_tuning_);
    }
  }
}

void LevelSession::updateEffects(float dt) {
  for (world::Entity e = 0; e < static_cast<world::Entity>(world_.entityCount()); ++e) {
    if (!world_.has(e, world::kEffect | world::kTransform | world::kVelocity)) {
      continue;
    }
    world::Effect& effect = world_.effect(e);
    effect.time_left -= dt;
    if (effect.time_left <= 0.0f) {
      world_.destroyEntity(e);
      continue;
    }
    world::Velocity& velocity = world_.velocity(e);
    velocity.y -= physics_.gravity * dt;
    world_.transform(e).x += velocity.x * dt;
    world_.transform(e).y += velocity.y * dt;
  }
}

void LevelSession::updateBumps(float dt) {
  for (BlockBump& bump : bumps_) {
    bump.time += dt;
  }
  std::erase_if(bumps_, [](const BlockBump& bump) { return bump.time >= kBumpDuration; });
}

float LevelSession::tileBumpOffset(int tx, int ty) const {
  for (const BlockBump& bump : bumps_) {
    if (bump.tx == tx && bump.ty == ty) {
      return std::sin(std::numbers::pi_v<float> * bump.time / kBumpDuration) * kBumpHeight;
    }
  }
  return 0.0f;
}

void LevelSession::startDying(bool hop) {
  status_ = SessionStatus::Dying;
  dying_time_ = hop ? 0.0f : kDeathHopSeconds - kDeathFallSeconds;
  // Without a Body the player is skipped by input, physics and animation.
  world_.removeComponents(player_, world::kBody);
  world_.velocity(player_) = world::Velocity{0.0f, hop ? kDeathHopSpeed : 0.0f};
  world::Sprite& sprite = world_.sprite(player_);
  sprite.frame = frames::kPlayerIdle;
  sprite.flip_y = hop;
}

void LevelSession::tickDying(float dt) {
  dying_time_ += dt;
  if (dying_time_ >= kDeathHopSeconds) {
    status_ = SessionStatus::Dead;
    return;
  }
  if (dying_time_ < kDeathPause) {
    return;
  }
  world::Velocity& velocity = world_.velocity(player_);
  velocity.y = std::max(velocity.y - physics_.gravity * dt, -physics_.max_fall_speed);
  world_.transform(player_).y += velocity.y * dt;
}

bool LevelSession::playerTouchesGoal() const {
  const world::Transform& t = world_.transform(player_);
  const world::Collider& c = world_.collider(player_);
  const int tx0 = static_cast<int>(std::floor(t.x));
  const int tx1 = static_cast<int>(std::floor(t.x + c.w));
  const int ty0 = static_cast<int>(std::floor(t.y));
  const int ty1 = static_cast<int>(std::floor(t.y + c.h));
  for (int ty = ty0; ty <= ty1; ++ty) {
    for (int tx = tx0; tx <= tx1; ++tx) {
      if (isGoalTile(tiles_.tileAt(tx, ty))) {
        return true;
      }
    }
  }
  return false;
}

render::Vec2 LevelSession::interpolatedPlayerCenter(float alpha) const {
  const world::Transform& previous = world_.previousTransform(player_);
  const world::Transform& current = world_.transform(player_);
  const world::Collider& collider = world_.collider(player_);
  const float x = previous.x + (current.x - previous.x) * alpha;
  const float y = previous.y + (current.y - previous.y) * alpha;
  return render::Vec2{x + collider.w * 0.5f, y + collider.h * 0.5f};
}

}  // namespace mario::game
