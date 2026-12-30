#pragma once

#include <SFML/Graphics.hpp>

class Background {
public:
  Background(const sf::Texture *texture, sf::Vector2u viewSize,
             sf::Color fallbackColor);

  void draw(sf::RenderTarget &target, float cameraX) const;

private:
  static constexpr float PARALLAX_FACTOR = 0.3f;

  const sf::Texture *m_texture;
  sf::Vector2f m_viewSize;
  sf::Color m_fallbackColor;
};
