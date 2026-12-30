#include "graphics/Animation.hpp"

Animation::Animation(const sf::Texture *texture, sf::Vector2i frameSize,
                     int row, int frameCount, float frameDuration, bool looping)
    : m_texture(texture), m_frameSize(frameSize), m_row(row),
      m_frameCount(frameCount), m_frameDuration(frameDuration),
      m_looping(looping) {}

void Animation::update(sf::Time deltaTime) {
  if (!isValid()) {
    return;
  }

  m_elapsed += deltaTime.asSeconds();

  while (m_elapsed >= m_frameDuration) {
    m_elapsed -= m_frameDuration;

    if (m_currentFrame + 1 < m_frameCount) {
      ++m_currentFrame;
    } else if (m_looping) {
      m_currentFrame = 0;
    } else {
      m_elapsed = 0.f;
      break;
    }
  }
}

void Animation::reset() {
  m_currentFrame = 0;
  m_elapsed = 0.f;
}

sf::IntRect Animation::currentFrameRect() const {
  return sf::IntRect{
      sf::Vector2i{m_currentFrame * m_frameSize.x, m_row * m_frameSize.y},
      m_frameSize};
}

const sf::Texture *Animation::texture() const { return m_texture; }

sf::Vector2i Animation::frameSize() const { return m_frameSize; }

bool Animation::isValid() const {
  return m_texture != nullptr && m_frameCount > 0 && m_frameDuration > 0.f;
}
