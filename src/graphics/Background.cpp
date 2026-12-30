#include "graphics/Background.hpp"

#include <cmath>

Background::Background(const sf::Texture *texture, sf::Vector2u viewSize,
                       sf::Color fallbackColor)
    : m_texture(texture), m_viewSize{static_cast<float>(viewSize.x),
                                     static_cast<float>(viewSize.y)},
      m_fallbackColor(fallbackColor) {}

void Background::draw(sf::RenderTarget &target, float cameraX) const {
  if (m_texture == nullptr) {
    sf::RectangleShape fallback{m_viewSize};
    fallback.setFillColor(m_fallbackColor);
    target.draw(fallback);
    return;
  }

  const sf::Vector2u textureSize = m_texture->getSize();
  const float scale = m_viewSize.y / static_cast<float>(textureSize.y);
  const float tileWidth = static_cast<float>(textureSize.x) * scale;

  const float offset = std::fmod(cameraX * PARALLAX_FACTOR, tileWidth);

  for (float x = -offset; x < m_viewSize.x; x += tileWidth) {
    sf::Sprite sprite{*m_texture};
    sprite.setScale(sf::Vector2f{scale, scale});
    sprite.setPosition(sf::Vector2f{x, 0.f});
    target.draw(sprite);
  }
}
