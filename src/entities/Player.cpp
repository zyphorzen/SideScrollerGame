#include "entities/Player.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

namespace {
constexpr float EPSILON = 0.01f;

int tileIndex(float value) {
  return static_cast<int>(std::floor(value / Level::TILE_SIZE));
}

float tileEdge(int index) {
  return static_cast<float>(index) * Level::TILE_SIZE;
}

bool hasStandableTile(const Level &level, int row, int firstColumn,
                      int lastColumn) {
  for (int column = firstColumn; column <= lastColumn; ++column) {
    if (level.isStandable(column, row)) {
      return true;
    }
  }
  return false;
}
} // namespace

Player::Player(sf::Vector2f startPosition, AnimationMap animations)
    : m_position(startPosition), m_velocity(0.f, 0.f),
      m_animations(std::move(animations)) {
  m_fallbackShape.setSize(sf::Vector2f{WIDTH, HEIGHT});
  m_fallbackShape.setFillColor(sf::Color(220, 80, 60));
  m_fallbackShape.setPosition(m_position);
}

void Player::update(sf::Time deltaTime, const Level &level) {
  const float deltaSeconds = deltaTime.asSeconds();

  updateInvulnerability(deltaTime);

  readInput();
  applyGravity(deltaSeconds);
  moveHorizontal(deltaSeconds, level);
  moveVertical(deltaSeconds, level);

  m_fallbackShape.setPosition(m_position);
  updateAnimation(deltaTime);
}

void Player::draw(sf::RenderTarget &target) const {

  const bool blink = m_invulnerableTimer > 0.f &&
                     static_cast<int>(m_invulnerableTimer * 10.f) % 2 == 0;

  const Animation *animation = findAnimation(m_state);
  if (animation == nullptr || !animation->isValid()) {
    if (!blink) {
      target.draw(m_fallbackShape);
    }
    return;
  }

  const float frameWidth = static_cast<float>(animation->frameSize().x);

  sf::Sprite sprite{*animation->texture(), animation->currentFrameRect()};
  sprite.setOrigin(sf::Vector2f{frameWidth / 2.f, 0.f});
  sprite.setPosition(sf::Vector2f{m_position.x + WIDTH / 2.f, m_position.y});
  sprite.setScale(sf::Vector2f{m_facingRight ? 1.f : -1.f, 1.f});

  if (!blink) {
    target.draw(sprite);
  }
}

bool Player::isOnGround() const { return m_onGround; }

sf::FloatRect Player::bounds() const {
  return sf::FloatRect{m_position, sf::Vector2f{WIDTH, HEIGHT}};
}

int Player::health() const { return m_health; }

bool Player::isDead() const { return m_health <= 0; }

bool Player::takeDamage(int amount, float knockbackDirection) {
  if (m_invulnerableTimer > 0.f || isDead()) {
    return false;
  }

  m_health = std::max(0, m_health - amount);
  m_invulnerableTimer = INVULNERABLE_SECONDS;

  m_velocity.x = knockbackDirection * KNOCKBACK_SPEED_X;
  m_velocity.y = KNOCKBACK_SPEED_Y;
  m_onGround = false;
  return true;
}

void Player::respawn(sf::Vector2f position) {
  m_position = position;
  m_velocity = sf::Vector2f{0.f, 0.f};
  m_health = MAX_HEALTH;
  m_invulnerableTimer = 0.f;
  m_onGround = false;
  m_state = State::Idle;

  if (Animation *animation = findAnimation(m_state)) {
    animation->reset();
  }
}

void Player::updateInvulnerability(sf::Time deltaTime) {
  if (m_invulnerableTimer > 0.f) {
    m_invulnerableTimer =
        std::max(0.f, m_invulnerableTimer - deltaTime.asSeconds());
  }
}

void Player::readInput() {

  const bool inKnockback = m_invulnerableTimer > INVULNERABLE_SECONDS * 0.6f;

  float direction = 0.f;
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) ||
      sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
    direction -= 1.f;
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) ||
      sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
    direction += 1.f;
  }

  if (!inKnockback) {
    m_velocity.x = direction * MOVE_SPEED;

    if (direction < 0.f) {
      m_facingRight = false;
    } else if (direction > 0.f) {
      m_facingRight = true;
    }
  }

  const bool jumpHeld = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) ||
                        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) ||
                        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up);

  if (jumpHeld && !m_jumpWasHeld && m_onGround && !inKnockback) {
    m_velocity.y = JUMP_SPEED;
    m_onGround = false;
  }

  m_jumpWasHeld = jumpHeld;
}

void Player::applyGravity(float deltaSeconds) {
  m_velocity.y =
      std::min(m_velocity.y + GRAVITY * deltaSeconds, MAX_FALL_SPEED);
}

void Player::moveHorizontal(float deltaSeconds, const Level &level) {
  m_position.x += m_velocity.x * deltaSeconds;
  m_position.x = std::clamp(m_position.x, 0.f, level.worldWidth() - WIDTH);

  const int firstRow = tileIndex(m_position.y);
  const int lastRow = tileIndex(m_position.y + HEIGHT - EPSILON);
  const int firstColumn = tileIndex(m_position.x);
  const int lastColumn = tileIndex(m_position.x + WIDTH - EPSILON);

  if (m_velocity.x > 0.f) {
    for (int column = firstColumn; column <= lastColumn; ++column) {
      for (int row = firstRow; row <= lastRow; ++row) {
        if (level.isSolid(column, row)) {
          m_position.x = tileEdge(column) - WIDTH;
          m_velocity.x = 0.f;
          return;
        }
      }
    }
  } else if (m_velocity.x < 0.f) {
    for (int column = lastColumn; column >= firstColumn; --column) {
      for (int row = firstRow; row <= lastRow; ++row) {
        if (level.isSolid(column, row)) {
          m_position.x = tileEdge(column + 1);
          m_velocity.x = 0.f;
          return;
        }
      }
    }
  }
}

void Player::moveVertical(float deltaSeconds, const Level &level) {
  const float previousBottom = m_position.y + HEIGHT;
  m_position.y += m_velocity.y * deltaSeconds;

  const float currentTop = m_position.y;
  const float currentBottom = m_position.y + HEIGHT;
  const int firstColumn = tileIndex(m_position.x);
  const int lastColumn = tileIndex(m_position.x + WIDTH - EPSILON);

  m_onGround = false;

  if (m_velocity.y >= 0.f) {
    const int firstRow = tileIndex(previousBottom);
    const int lastRow = tileIndex(currentBottom - EPSILON);

    for (int row = firstRow; row <= lastRow; ++row) {
      const float rowTop = tileEdge(row);
      if (rowTop + EPSILON < previousBottom) {
        continue;
      }

      if (hasStandableTile(level, row, firstColumn, lastColumn)) {
        m_position.y = rowTop - HEIGHT;
        m_velocity.y = 0.f;
        m_onGround = true;
        return;
      }
    }
  } else {
    const int firstRow = tileIndex(currentTop);
    const int lastRow = tileIndex(currentBottom - EPSILON);

    for (int row = firstRow; row <= lastRow; ++row) {
      for (int column = firstColumn; column <= lastColumn; ++column) {
        if (level.isSolid(column, row)) {
          m_position.y = tileEdge(row + 1);
          m_velocity.y = 0.f;
          return;
        }
      }
    }
  }
}

void Player::updateAnimation(sf::Time deltaTime) {
  const State newState = determineState();
  if (newState != m_state) {
    m_state = newState;
    if (Animation *animation = findAnimation(m_state)) {
      animation->reset();
    }
  }

  if (Animation *animation = findAnimation(m_state)) {
    animation->update(deltaTime);
  }
}

Player::State Player::determineState() const {
  if (!m_onGround) {
    return State::Jump;
  }
  if (m_velocity.x != 0.f) {
    return State::Walk;
  }
  return State::Idle;
}

const char *Player::animationKey(State state) {
  switch (state) {
  case State::Idle:
    return "idle";
  case State::Walk:
    return "walk";
  case State::Jump:
    return "jump";
  }
  return "idle";
}

Animation *Player::findAnimation(State state) {
  const auto it = m_animations.find(animationKey(state));
  return it == m_animations.end() ? nullptr : &it->second;
}

const Animation *Player::findAnimation(State state) const {
  const auto it = m_animations.find(animationKey(state));
  return it == m_animations.end() ? nullptr : &it->second;
}
