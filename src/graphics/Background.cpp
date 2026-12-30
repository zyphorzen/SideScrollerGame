#include "graphics/Background.hpp"

#include <cmath>
#include <utility>

Background::Background(std::vector<Layer> layers, sf::Vector2u viewSize,
                       sf::Color fallbackColor)
    : m_layers(std::move(layers)),
      m_viewSize{static_cast<float>(viewSize.x),
                 static_cast<float>(viewSize.y)},
      m_fallbackColor(fallbackColor) {}

void Background::draw(sf::RenderTarget &target, float cameraX) const {
  bool drewLayer = false;

  for (const Layer &layer : m_layers) {
    if (layer.texture == nullptr) {
      continue;
    }

    const sf::Vector2u textureSize = layer.texture->getSize();
    if (textureSize.x == 0 || textureSize.y == 0) {
      continue;
    }

    const float scale = m_viewSize.y / static_cast<float>(textureSize.y);
    const float tileWidth = static_cast<float>(textureSize.x) * scale;
    if (tileWidth <= 0.f) {
      continue;
    }

    float offset = std::fmod(cameraX * layer.parallax, tileWidth);
    if (offset < 0.f) {
      offset += tileWidth;
    }

    for (float x = -offset; x < m_viewSize.x; x += tileWidth) {
      sf::Sprite sprite{*layer.texture};
      sprite.setScale(sf::Vector2f{scale, scale});
      sprite.setPosition(sf::Vector2f{x, 0.f});
      target.draw(sprite);
    }
    drewLayer = true;
  }

  if (!drewLayer) {
    sf::RectangleShape fallback{m_viewSize};
    fallback.setFillColor(m_fallbackColor);
    target.draw(fallback);
  }
}
