#pragma once

#include "ui/UiTheme.hpp"

#include <SFML/Graphics.hpp>

#include <cstddef>
#include <string>
#include <vector>

class Hud {
public:
  Hud(const sf::Font &font, const UiTheme &theme, sf::Vector2f screenSize);

  void drawHud(sf::RenderTarget &target, int score, int health, int maxHealth,
               int collectedCoins, int totalCoins, int levelNumber);

  void drawGameOver(sf::RenderTarget &target, int score);

  void drawLevelComplete(sf::RenderTarget &target, int score, int collectedCoins,
                         int totalCoins, int damage, int stars,
                         const std::vector<std::string> &options,
                         std::size_t selectedOption);

private:
  const sf::Font *m_font;
  const UiTheme *m_theme;
  sf::Vector2f m_screenSize;
};
