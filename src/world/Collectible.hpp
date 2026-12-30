#pragma once

#include <SFML/Graphics.hpp>

class Collectible {
public:
  static constexpr float SIZE = 24.f;
  static constexpr int POINTS = 10;

  explicit Collectible(sf::Vector2f position);

  [[nodiscard]] sf::FloatRect bounds() const;

  [[nodiscard]] bool isCollected() const;
  void collect();

  void update(sf::Time deltaTime);
  void draw(sf::RenderTarget &target) const;

private:
  sf::Vector2f m_position;
  bool m_collected = false;

  float m_bobTimer = 0.f;
  sf::CircleShape m_shape;
};
