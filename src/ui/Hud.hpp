#pragma once

#include <SFML/Graphics.hpp>

class Hud {
public:
  Hud(const sf::Font &font, sf::Vector2f screenSize);
  void drawHud(sf::RenderTarget &target, int score, int health, int maxHealth);
  void drawGameOver(sf::RenderTarget &target, int score);

private:
  sf::Text m_score;
  sf::Text m_health;
  sf::Text m_gameOverTitle;
  sf::Text m_gameOverScore;
  sf::Text m_gameOverHint;
  sf::Vector2f m_screenSize;
};
