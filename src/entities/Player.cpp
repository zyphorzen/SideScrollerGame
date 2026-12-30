#include "entities/Player.hpp"

#include <algorithm>

Player::Player(sf::Vector2f startPosition, AnimationMap animations)
    : m_position(startPosition), m_velocity(0.f, 0.f),
      m_animations(std::move(animations)) {
  m_fallbackShape.setSize(sf::Vector2f{WIDTH, HEIGHT});
  m_fallbackShape.setFillColor(sf::Color(220, 80, 60));
  m_fallbackShape.setPosition(m_position);
}

void Player::update(sf::Time deltaTime, float groundY, float worldWidth) {
  const float deltaSeconds = deltaTime.asSeconds();

  readInput();
  applyGravity(deltaSeconds);

  m_position += m_velocity * deltaSeconds;

  resolveGroundCollision(groundY);
  clampHorizontal(worldWidth);

  m_fallbackShape.setPosition(m_position);

  updateAnimation(deltaTime);
}

void Player::draw(sf::RenderTarget &target) const {
  const Animation *animation = findAnimation(m_state);
  if (animation == nullptr || !animation->isValid()) {
    target.draw(m_fallbackShape);
    return;
  }

  const float frameWidth = static_cast<float>(animation->frameSize().x);

  sf::Sprite sprite{*animation->texture(), animation->currentFrameRect()};
  sprite.setOrigin(sf::Vector2f{frameWidth / 2.f, 0.f});
  sprite.setPosition(sf::Vector2f{m_position.x + WIDTH / 2.f, m_position.y});
  sprite.setScale(sf::Vector2f{m_facingRight ? 1.f : -1.f, 1.f});

  target.draw(sprite);
}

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

  if (direction < 0.f) {
    m_facingRight = false;
  } else if (direction > 0.f) {
    m_facingRight = true;
  }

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