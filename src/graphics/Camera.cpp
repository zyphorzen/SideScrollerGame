#include "graphics/Camera.hpp"

#include <algorithm>

Camera::Camera(sf::Vector2f viewSize, float worldWidth)
    : m_viewSize(viewSize), m_worldWidth(worldWidth),
      m_view(sf::FloatRect{sf::Vector2f{0.f, 0.f}, viewSize}) {
  m_view.setCenter(sf::Vector2f{viewSize.x / 2.f, viewSize.y / 2.f});
}

void Camera::snapTo(sf::Vector2f target) {
  m_view.setCenter(sf::Vector2f{clampCenterX(target.x), m_viewSize.y / 2.f});
}

void Camera::follow(sf::Vector2f target, sf::Time deltaTime) {
  const float currentX = m_view.getCenter().x;
  const float desiredX = clampCenterX(target.x);

  const float t = std::min(1.f, SMOOTHING * deltaTime.asSeconds());

  m_view.setCenter(
      sf::Vector2f{currentX + (desiredX - currentX) * t, m_viewSize.y / 2.f});
}

const sf::View &Camera::view() const { return m_view; }

float Camera::leftEdge() const {
  return m_view.getCenter().x - m_viewSize.x / 2.f;
}

float Camera::clampCenterX(float x) const {
  const float half = m_viewSize.x / 2.f;

  if (m_worldWidth <= m_viewSize.x) {
    return half;
  }
  return std::clamp(x, half, m_worldWidth - half);
}
