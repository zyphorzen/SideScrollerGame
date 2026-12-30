#include "world/Collectible.hpp"

#include <cmath>

Collectible::Collectible(sf::Vector2f position)
    : m_position(position), m_shape(SIZE / 2.f) {
  m_shape.setFillColor(sf::Color(255, 215, 0));
  m_shape.setOutlineColor(sf::Color(180, 130, 0));
  m_shape.setOutlineThickness(2.f);
}

sf::FloatRect Collectible::bounds() const {
  return sf::FloatRect{m_position, sf::Vector2f{SIZE, SIZE}};
}

bool Collectible::isCollected() const { return m_collected; }

void Collectible::collect() { m_collected = true; }

void Collectible::update(sf::Time deltaTime) {
  m_bobTimer += deltaTime.asSeconds();
}

void Collectible::draw(sf::RenderTarget &target) const {
  if (m_collected) {
    return;
  }

  const float bob = std::sin(m_bobTimer * 4.f) * 3.f;
  sf::CircleShape shape = m_shape;
  shape.setPosition(sf::Vector2f{m_position.x, m_position.y + bob});
  target.draw(shape);
}
