#pragma once

#include <SFML/Graphics.hpp>

class Camera {
public:
  Camera(sf::Vector2f viewSize, float worldWidth);

  void snapTo(sf::Vector2f target);

  void follow(sf::Vector2f target, sf::Time deltaTime);

  [[nodiscard]] const sf::View &view() const;

  [[nodiscard]] float leftEdge() const;

private:
  [[nodiscard]] float clampCenterX(float x) const;

  static constexpr float SMOOTHING = 8.f;

  sf::Vector2f m_viewSize;
  float m_worldWidth;
  sf::View m_view;
};
