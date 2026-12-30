#include "entities/Player.hpp"

#include <algorithm>

Player::Player(sf::Vector2f startPosition)
    : m_position(startPosition), m_velocity(0.f, 0.f) {
  m_shape.setSize(sf::Vector2f{WIDTH, HEIGHT});
  m_shape.setFillColor(sf::Color(220, 80, 60));
  m_shape.setPosition(m_position);
}

void Player::update(sf::Time deltaTime, float groundY, float worldWidth) {
  const float deltaSeconds = deltaTime.asSeconds();

  readInput();
  applyGravity(deltaSeconds);

  m_position += m_velocity * deltaSeconds;

  resolveGroundCollision(groundY);
  clampHorizontal(worldWidth);

  m_shape.setPosition(m_position);
}

void Player::draw(sf::RenderTarget &target) const { target.draw(m_shape); }

bool Player::isOnGround() const { return m_onGround; }

void Player::readInput() {
  float direction = 0.f;
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) ||
      sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
    direction -= 1.f;
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) ||
      sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
    direction += 1.f;
  }
  m_velocity.x = direction * MOVE_SPEED;

  const bool jumpHeld = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) ||
                        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) ||
                        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up);

  if (jumpHeld && !m_jumpWasHeld && m_onGround) {
    m_velocity.y = JUMP_SPEED;
    m_onGround = false;
  }

  m_jumpWasHeld = jumpHeld;
}

void Player::applyGravity(float deltaSeconds) {
  m_velocity.y =
      std::min(m_velocity.y + GRAVITY * deltaSeconds, MAX_FALL_SPEED);
}

void Player::resolveGroundCollision(float groundY) {
  const float feetY = m_position.y + HEIGHT;

  if (feetY >= groundY && m_velocity.y >= 0.f) {
    m_position.y = groundY - HEIGHT;
    m_velocity.y = 0.f;
    m_onGround = true;
  } else {
    m_onGround = false;
  }
}

void Player::clampHorizontal(float worldWidth) {
  m_position.x = std::clamp(m_position.x, 0.f, worldWidth - WIDTH);
}