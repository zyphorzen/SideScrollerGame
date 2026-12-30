#pragma once

#include <SFML/Graphics.hpp>

#include <vector>

class Background {
public:
  struct Layer {
    const sf::Texture *texture;
    float parallax;
  };

  Background(std::vector<Layer> layers, sf::Vector2u viewSize,
             sf::Color fallbackColor);

  void draw(sf::RenderTarget &target, float cameraX) const;

private:
  std::vector<Layer> m_layers;
  sf::Vector2f m_viewSize;
  sf::Color m_fallbackColor;
};
