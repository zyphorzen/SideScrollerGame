#pragma once

#include <SFML/Graphics.hpp>

class UiTheme {
public:
  enum class Icon { Heart, Coin, Skull, Check, Cross, Play };

  enum class ButtonState { Normal, Selected, Locked, Bright };

  UiTheme(const sf::Texture &guiSheet, const sf::Texture &buttonSheet);

  void drawStoneFrame(sf::RenderTarget &target, sf::FloatRect bounds,
                      float scale, sf::Color fill) const;

  void drawBlueFrame(sf::RenderTarget &target, sf::FloatRect bounds,
                     float scale, sf::Color fill) const;

  void drawButton(sf::RenderTarget &target, sf::FloatRect bounds, float scale,
                  ButtonState state) const;

  void drawDivider(sf::RenderTarget &target, float centerX, float topY,
                   float width, float scale) const;

  void drawIcon(sf::RenderTarget &target, Icon icon, sf::Vector2f position,
                float scale, sf::Color tint = sf::Color::White) const;

  void drawStar(sf::RenderTarget &target, sf::Vector2f position, float cellSize,
                sf::Color color) const;

  [[nodiscard]] static sf::Vector2f iconSize(Icon icon);
  [[nodiscard]] static float buttonHeight(float scale) { return 56.f * scale; }

private:
  const sf::Texture *m_gui;
  const sf::Texture *m_buttons;
};
