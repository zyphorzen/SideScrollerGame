#pragma once

#include <SFML/Graphics.hpp>

class Animation {
public:
  Animation(const sf::Texture *texture, sf::Vector2i frameSize, int row,
            int frameCount, float frameDuration, bool looping);

  void update(sf::Time deltaTime);

  void reset();

  [[nodiscard]] sf::IntRect currentFrameRect() const;

  [[nodiscard]] const sf::Texture *texture() const;
  [[nodiscard]] sf::Vector2i frameSize() const;
  [[nodiscard]] bool isValid() const;

private:
  const sf::Texture *m_texture;
  sf::Vector2i m_frameSize;
  int m_row;
  int m_frameCount;
  float m_frameDuration;
  bool m_looping;

  int m_currentFrame = 0;
  float m_elapsed = 0.f;
};
