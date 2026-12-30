#include "ui/Hud.hpp"

namespace {

const sf::Color TEXT_CREAM(245, 234, 212);
const sf::Color TEXT_GOLD(254, 231, 97);
const sf::Color TEXT_DARK(24, 20, 37);
const sf::Color SHADOW_COLOR(8, 6, 16, 190);
const sf::Color PANEL_FILL(24, 20, 37, 238);

void drawTextLeft(sf::RenderTarget &target, const sf::Font &font,
                  const std::string &text, unsigned int size, sf::Color color,
                  sf::Vector2f leftCenter, bool shadow = true) {
  auto place = [&](sf::Text &label, sf::Vector2f position, sf::Color fill) {
    const sf::FloatRect bounds = label.getLocalBounds();
    label.setOrigin(sf::Vector2f{bounds.position.x,
                                 bounds.position.y + bounds.size.y / 2.f});
    label.setPosition(position);
    label.setFillColor(fill);
  };

  if (shadow) {
    sf::Text shadowText(font, sf::String(text), size);
    place(shadowText, leftCenter + sf::Vector2f{2.f, 2.f}, SHADOW_COLOR);
    target.draw(shadowText);
  }

  sf::Text label(font, sf::String(text), size);
  place(label, leftCenter, color);
  target.draw(label);
}

void drawTextCentered(sf::RenderTarget &target, const sf::Font &font,
                      const std::string &text, unsigned int size,
                      sf::Color color, sf::Vector2f center,
                      bool shadow = true) {
  if (shadow) {
    sf::Text shadowText(font, sf::String(text), size);
    shadowText.setOrigin(shadowText.getLocalBounds().getCenter());
    shadowText.setPosition(center + sf::Vector2f{2.f, 2.f});
    shadowText.setFillColor(SHADOW_COLOR);
    target.draw(shadowText);
  }

  sf::Text label(font, sf::String(text), size);
  label.setOrigin(label.getLocalBounds().getCenter());
  label.setPosition(center);
  label.setFillColor(color);
  target.draw(label);
}

void drawIconTextRow(sf::RenderTarget &target, const sf::Font &font,
                     const UiTheme &theme, UiTheme::Icon icon,
                     const std::string &text, unsigned int fontSize,
                     sf::Color color, sf::Vector2f center) {
  sf::Text measure(font, sf::String(text), fontSize);
  const sf::FloatRect textBounds = measure.getLocalBounds();
  const sf::Vector2f iconBox = UiTheme::iconSize(icon);
  const float gap = 10.f;
  const float totalWidth = iconBox.x + gap + textBounds.size.x;
  const float startX = center.x - totalWidth / 2.f;

  theme.drawIcon(target, icon, sf::Vector2f{startX, center.y - iconBox.y / 2.f},
                 1.f);
  drawTextLeft(target, font, text, fontSize, color,
               sf::Vector2f{startX + iconBox.x + gap, center.y});
}

void drawButtonLabel(sf::RenderTarget &target, const sf::Font &font,
                     const std::string &text, unsigned int size,
                     sf::FloatRect button) {
  sf::Text label(font, sf::String(text), size);
  label.setOrigin(label.getLocalBounds().getCenter());
  label.setPosition(button.getCenter());
  label.setFillColor(TEXT_DARK);
  target.draw(label);
}

} // namespace

Hud::Hud(const sf::Font &font, const UiTheme &theme, sf::Vector2f screenSize)
    : m_font(&font), m_theme(&theme), m_screenSize(screenSize) {}

void Hud::drawHud(sf::RenderTarget &target, int score, int health,
                  int maxHealth, int collectedCoins, int totalCoins,
                  int levelNumber) {
  const sf::FloatRect hudPanel{sf::Vector2f{16.f, 16.f},
                               sf::Vector2f{440.f, 88.f}};
  m_theme->drawBlueFrame(target, hudPanel, 1.f, sf::Color(24, 20, 37, 225));

  const float centerY = hudPanel.position.y + hudPanel.size.y / 2.f;
  for (int i = 0; i < maxHealth; ++i) {
    const sf::Vector2f iconPos{40.f + static_cast<float>(i) * 36.f,
                               centerY - 16.f};
    m_theme->drawIcon(target, UiTheme::Icon::Heart, iconPos, 1.f,
                      i < health ? sf::Color::White
                                 : sf::Color(255, 255, 255, 85));
  }

  drawTextLeft(target, *m_font, "Skor: " + std::to_string(score), 24,
               TEXT_CREAM, sf::Vector2f{170.f, centerY});

  m_theme->drawIcon(target, UiTheme::Icon::Coin,
                    sf::Vector2f{322.f, centerY - 16.f}, 1.f);
  drawTextLeft(target, *m_font,
               std::to_string(collectedCoins) + " / " +
                   std::to_string(totalCoins),
               24, TEXT_GOLD, sf::Vector2f{352.f, centerY});

  const sf::FloatRect levelPanel{
      sf::Vector2f{m_screenSize.x - 16.f - 176.f, 16.f},
      sf::Vector2f{176.f, 56.f}};
  m_theme->drawBlueFrame(target, levelPanel, 1.f, sf::Color(24, 20, 37, 225));
  drawTextCentered(target, *m_font, "LEVEL " + std::to_string(levelNumber), 22,
                   TEXT_CREAM, levelPanel.getCenter());
}

void Hud::drawGameOver(sf::RenderTarget &target, int score) {
  sf::RectangleShape overlay(m_screenSize);
  overlay.setFillColor(sf::Color(8, 6, 16, 175));
  target.draw(overlay);

  const sf::Vector2f panelSize{620.f, 448.f};
  const sf::FloatRect panel{sf::Vector2f{(m_screenSize.x - panelSize.x) / 2.f,
                                         (m_screenSize.y - panelSize.y) / 2.f},
                            panelSize};
  m_theme->drawStoneFrame(target, panel, 2.f, PANEL_FILL);

  const float centerX = m_screenSize.x / 2.f;
  const float panelTop = panel.position.y;

  m_theme->drawIcon(target, UiTheme::Icon::Skull,
                    sf::Vector2f{centerX - 32.f, panelTop + 34.f}, 2.f);

  drawTextCentered(target, *m_font, "GAME OVER", 56, sf::Color(255, 108, 110),
                   sf::Vector2f{centerX, panelTop + 152.f});

  m_theme->drawDivider(target, centerX, panelTop + 200.f, 360.f, 1.5f);

  drawTextCentered(target, *m_font, "Skor akhir: " + std::to_string(score), 30,
                   TEXT_CREAM, sf::Vector2f{centerX, panelTop + 268.f});

  const sf::Vector2f buttonSize{248.f, 56.f};
  const float gap = 14.f;
  const float startX = centerX - (buttonSize.x * 2.f + gap) / 2.f;
  const sf::FloatRect retryButton{sf::Vector2f{startX, panelTop + 330.f},
                                  buttonSize};
  const sf::FloatRect menuButton{
      sf::Vector2f{startX + buttonSize.x + gap, panelTop + 330.f}, buttonSize};

  m_theme->drawButton(target, retryButton, 1.f, UiTheme::ButtonState::Bright);
  drawButtonLabel(target, *m_font, "Enter: Coba Lagi", 20, retryButton);
  m_theme->drawButton(target, menuButton, 1.f, UiTheme::ButtonState::Bright);
  drawButtonLabel(target, *m_font, "Esc: Menu", 20, menuButton);
}

void Hud::drawLevelComplete(sf::RenderTarget &target, int score,
                            int collectedCoins, int totalCoins, int damage,
                            int stars, const std::vector<std::string> &options,
                            std::size_t selectedOption) {
  sf::RectangleShape overlay(m_screenSize);
  overlay.setFillColor(sf::Color(8, 6, 16, 175));
  target.draw(overlay);

  const sf::Vector2f panelSize{680.f, 540.f};
  const sf::FloatRect panel{sf::Vector2f{(m_screenSize.x - panelSize.x) / 2.f,
                                         (m_screenSize.y - panelSize.y) / 2.f},
                            panelSize};
  m_theme->drawStoneFrame(target, panel, 2.f, PANEL_FILL);

  const float centerX = m_screenSize.x / 2.f;
  const float panelTop = panel.position.y;

  drawTextCentered(target, *m_font, "LEVEL SELESAI!", 50,
                   sf::Color(255, 226, 150),
                   sf::Vector2f{centerX, panelTop + 84.f});

  constexpr float starCell = 4.f;
  const float starSize = 9.f * starCell;
  const float starGap = 18.f;
  const float starsWidth = starSize * 3.f + starGap * 2.f;
  const float starsStartX = centerX - starsWidth / 2.f;
  const float starsY = panelTop + 126.f;
  for (int star = 0; star < 3; ++star) {
    const sf::Vector2f position{
        starsStartX + static_cast<float>(star) * (starSize + starGap), starsY};
    m_theme->drawStar(target, position + sf::Vector2f{2.f, 2.f}, starCell,
                      sf::Color(10, 8, 20, 190));
    m_theme->drawStar(target, position, starCell,
                      star < stars ? sf::Color(254, 231, 97)
                                   : sf::Color(78, 68, 98));
  }

  drawTextCentered(target, *m_font, "Skor: " + std::to_string(score), 28,
                   TEXT_CREAM, sf::Vector2f{centerX, panelTop + 204.f});

  drawIconTextRow(target, *m_font, *m_theme, UiTheme::Icon::Coin,
                  "Koin: " + std::to_string(collectedCoins) + " / " +
                      std::to_string(totalCoins),
                  28, TEXT_CREAM, sf::Vector2f{centerX, panelTop + 250.f});

  drawIconTextRow(target, *m_font, *m_theme, UiTheme::Icon::Heart,
                  "Damage: " + std::to_string(damage), 28, TEXT_CREAM,
                  sf::Vector2f{centerX, panelTop + 296.f});

  const sf::Vector2f buttonSize{420.f, 56.f};
  const float buttonGap = 12.f;
  const float firstButtonY = panelTop + (options.size() > 1 ? 356.f : 384.f);
  for (std::size_t i = 0; i < options.size(); ++i) {
    const sf::FloatRect buttonRect{
        sf::Vector2f{centerX - buttonSize.x / 2.f,
                     firstButtonY +
                         static_cast<float>(i) * (buttonSize.y + buttonGap)},
        buttonSize};
    const UiTheme::ButtonState state = i == selectedOption
                                           ? UiTheme::ButtonState::Selected
                                           : UiTheme::ButtonState::Normal;
    m_theme->drawButton(target, buttonRect, 1.f, state);
    drawButtonLabel(target, *m_font, options[i], 24, buttonRect);
  }
}
