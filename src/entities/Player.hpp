#pragma once

#include <SFML/Graphics.hpp>

class Player {
public:
  explicit Player(sf::Vector2f startPosition);
  void update(sf::Time deltaTime, float groundY, float worldWidth);

  void draw(sf::RenderTarget &target) const;

  [[nodiscard]] bool isOnGround() const;

private:
  void readInput();
  void applyGravity(float deltaSeconds);
  void resolveGroundCollision(float groundY);
  void clampHorizontal(float worldWidth);

  static constexpr float WIDTH = 48.f;
  static constexpr float HEIGHT = 64.f;
  static constexpr float MOVE_SPEED = 300.f;
  static constexpr float GRAVITY = 1800.f;
  static constexpr float MAX_FALL_SPEED = 900.f;
  static constexpr float JUMP_SPEED = -650.f;

  sf::Vector2f m_position;
  sf::Vector2f m_velocity;
  bool m_onGround = false;
  bool m_jumpWasHeld = false;

  sf::RectangleShape m_shape;
};