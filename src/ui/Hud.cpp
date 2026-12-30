#include "ui/Hud.hpp"

#include <string>

Hud::Hud(const sf::Font &font, sf::Vector2f screenSize)
    : m_score(font, "", 28), m_health(font, "", 28),
      m_gameOverTitle(font, "GAME OVER", 72), m_gameOverScore(font, "", 36),
      m_gameOverHint(font, "Tekan Enter untuk kembali ke menu", 24),
      m_screenSize(screenSize) {
  m_score.setPosition(sf::Vector2f{20.f, 16.f});
  m_score.setFillColor(sf::Color::White);

  m_health.setPosition(sf::Vector2f{20.f, 52.f});
  m_health.setFillColor(sf::Color(255, 120, 120));

  m_gameOverTitle.setFillColor(sf::Color(255, 90, 90));
  m_gameOverTitle.setOrigin(m_gameOverTitle.getLocalBounds().getCenter());
  m_gameOverTitle.setPosition(
      sf::Vector2f{screenSize.x / 2.f, screenSize.y * 0.35f});

  m_gameOverScore.setFillColor(sf::Color::White);

  m_gameOverHint.setFillColor(sf::Color(200, 200, 200));
  m_gameOverHint.setOrigin(m_gameOverHint.getLocalBounds().getCenter());
  m_gameOverHint.setPosition(
      sf::Vector2f{screenSize.x / 2.f, screenSize.y * 0.65f});
}

void Hud::drawHud(sf::RenderTarget &target, int score, int health,
                  int maxHealth) {
  m_score.setString(sf::String("Skor: " + std::to_string(score)));
  m_health.setString(sf::String("HP: " + std::to_string(health) + " / " +
                                std::to_string(maxHealth)));

  target.draw(m_score);
  target.draw(m_health);
}

void Hud::drawGameOver(sf::RenderTarget &target, int score) {
  sf::RectangleShape overlay{m_screenSize};
  overlay.setFillColor(sf::Color(0, 0, 0, 160));
  target.draw(overlay);

  m_gameOverScore.setString(sf::String("Skor akhir: " + std::to_string(score)));
  m_gameOverScore.setOrigin(m_gameOverScore.getLocalBounds().getCenter());
  m_gameOverScore.setPosition(
      sf::Vector2f{m_screenSize.x / 2.f, m_screenSize.y * 0.5f});

  target.draw(m_gameOverTitle);
  target.draw(m_gameOverScore);
  target.draw(m_gameOverHint);
}
