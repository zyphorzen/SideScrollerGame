#include "graphics/Background.hpp"

Background::Background(const sf::Texture *texture, sf::Vector2u targetSize,
                       sf::Color fallbackColor)
    : m_texture(texture), m_targetSize(targetSize),
      m_fallbackColor(fallbackColor) {}

void Background::draw(sf::RenderTarget &target) const {
  if (m_texture == nullptr) {
    const sf::Vector2f size{static_cast<float>(m_targetSize.x),
                            static_cast<float>(m_targetSize.y)};

    sf::RectangleShape fallback{size};
    fallback.setFillColor(m_fallbackColor);
    target.draw(fallback);
    return;
  }

  sf::Sprite sprite{*m_texture};

  const sf::Vector2u textureSize = m_texture->getSize();
  const float scaleX =
      static_cast<float>(m_targetSize.x) / static_cast<float>(textureSize.x);
  const float scaleY =
      static_cast<float>(m_targetSize.y) / static_cast<float>(textureSize.y);
  sprite.setScale(sf::Vector2f{scaleX, scaleY});

  target.draw(sprite);
}