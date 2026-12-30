#include "entities/Enemy.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

namespace {
int tileIndex(float value) {
  return static_cast<int>(std::floor(value / Level::TILE_SIZE));
}
} // namespace

Enemy::Enemy(sf::Vector2f position, AnimationMap animations)
    : m_position(position), m_animations(std::move(animations)) {
  m_shape.setSize(sf::Vector2f{WIDTH, HEIGHT});
  m_shape.setFillColor(sf::Color(90, 60, 160));
  m_shape.setOutlineColor(sf::Color(40, 20, 80));
  m_shape.setOutlineThickness(2.f);
}

void Enemy::update(sf::Time deltaTime, const Level &level) {
  const float deltaSeconds = deltaTime.asSeconds();

  const float nextX = m_position.x + m_direction * SPEED * deltaSeconds;

  const int frontColumn = tileIndex(m_direction > 0.f ? nextX + WIDTH : nextX);
  const int row = tileIndex(m_position.y + HEIGHT / 2.f);
  const bool blockedByWall = level.isSolid(frontColumn, row);
  const bool blockedByHazard = level.isHazard(frontColumn, row);

  if (blockedByWall || blockedByHazard || !hasGroundAhead(level)) {
    m_direction = -m_direction;
  } else {
    m_position.x = nextX;
  }

  applyGravity(deltaSeconds, level);
  m_shape.setPosition(m_position);

  if (Animation *animation = findAnimation()) {
    animation->update(deltaTime);
  }
}

void Enemy::draw(sf::RenderTarget &target) const {
  const Animation *animation = findAnimation();
  if (animation == nullptr || !animation->isValid()) {
    target.draw(m_shape);
    return;
  }

  sf::Sprite sprite{*animation->texture(), animation->currentFrameRect()};
  sprite.setOrigin(
      sf::Vector2f{static_cast<float>(animation->frameSize().x) / 2.f,
                   static_cast<float>(animation->frameSize().y)});
  sprite.setPosition(
      sf::Vector2f{m_position.x + WIDTH / 2.f, m_position.y + HEIGHT});
  sprite.setScale(sf::Vector2f{m_direction >= 0.f ? 1.f : -1.f, 1.f});
  target.draw(sprite);
}

Animation *Enemy::findAnimation() {
  const auto it = m_animations.find("walk");
  return it == m_animations.end() ? nullptr : &it->second;
}

const Animation *Enemy::findAnimation() const {
  const auto it = m_animations.find("walk");
  return it == m_animations.end() ? nullptr : &it->second;
}

sf::FloatRect Enemy::bounds() const {
  return sf::FloatRect{m_position, sf::Vector2f{WIDTH, HEIGHT}};
}

void Enemy::applyGravity(float deltaSeconds, const Level &level) {
  m_verticalSpeed =
      std::min(m_verticalSpeed + GRAVITY * deltaSeconds, MAX_FALL_SPEED);
  const float nextY = m_position.y + m_verticalSpeed * deltaSeconds;

  const int column = tileIndex(m_position.x + WIDTH / 2.f);
  const int feetRow = tileIndex(nextY + HEIGHT);
  if (m_verticalSpeed >= 0.f && level.isStandable(column, feetRow)) {
    m_position.y = static_cast<float>(feetRow) * Level::TILE_SIZE - HEIGHT;
    m_verticalSpeed = 0.f;
  } else {
    m_position.y = nextY;
  }
}

bool Enemy::hasGroundAhead(const Level &level) const {
  const float probeX =
      m_direction > 0.f ? m_position.x + WIDTH + 1.f : m_position.x - 1.f;
  const int column = tileIndex(probeX);
  const int row = tileIndex(m_position.y + HEIGHT + 1.f);
  return level.isStandable(column, row);
}
