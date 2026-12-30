#pragma once

#include <SFML/Graphics.hpp>

class Background {
public:
  Background(const sf::Texture *texture, sf::Vector2u targetSize,
             sf::Color fallbackColor);

  void draw(sf::RenderTarget &target) const;

private:
  const sf::Texture *m_texture;
  sf::Vector2u m_targetSize;
  sf::Color m_fallbackColor;
};