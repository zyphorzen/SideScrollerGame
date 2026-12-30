#pragma once

#include "graphics/Animation.hpp"
#include "world/Level.hpp"

#include <SFML/Graphics.hpp>

#include <string>
#include <unordered_map>

class Enemy {
public:
  using AnimationMap = std::unordered_map<std::string, Animation>;

  static constexpr float WIDTH = 40.f;
  static constexpr float HEIGHT = 40.f;
  static constexpr float SPEED = 80.f;
  static constexpr int DAMAGE = 1;

  Enemy(sf::Vector2f position, AnimationMap animations);

  void update(sf::Time deltaTime, const Level &level);
  void draw(sf::RenderTarget &target) const;

  [[nodiscard]] sf::FloatRect bounds() const;

private:
  void applyGravity(float deltaSeconds, const Level &level);
  [[nodiscard]] bool hasGroundAhead(const Level &level) const;
  Animation *findAnimation();
  [[nodiscard]] const Animation *findAnimation() const;

  static constexpr float GRAVITY = 1800.f;
  static constexpr float MAX_FALL_SPEED = 900.f;

  sf::Vector2f m_position;
  float m_direction = 1.f;
  float m_verticalSpeed = 0.f;
  AnimationMap m_animations;
  sf::RectangleShape m_shape;
};
