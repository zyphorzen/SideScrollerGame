#include "ui/Menu.hpp"

namespace {

constexpr float BUTTON_SCALE = 1.f;
constexpr float BUTTON_WIDTH = 400.f;
constexpr float BUTTON_GAP = 12.f;
constexpr float PANEL_WIDTH = 620.f;
constexpr float TITLE_CENTER_OFFSET = 86.f;
constexpr float DIVIDER_TOP_OFFSET = 128.f;
constexpr float FIRST_BUTTON_OFFSET = 184.f;
constexpr float PANEL_BOTTOM_PADDING = 68.f;
constexpr float DIVIDER_WIDTH = 420.f;
constexpr float DIVIDER_SCALE = 1.5f;

void drawShadowedText(sf::RenderTarget &target, const sf::Font &font,
                      const std::string &text, unsigned int size,
                      sf::Color color, sf::Vector2f position,
                      float shadowOffset) {
  sf::Text shadow(font, sf::String(text), size);
  shadow.setOrigin(shadow.getLocalBounds().getCenter());
  shadow.setPosition(position + sf::Vector2f{shadowOffset, shadowOffset});
  shadow.setFillColor(sf::Color(10, 8, 20, 200));
  target.draw(shadow);

  sf::Text main(font, sf::String(text), size);
  main.setOrigin(main.getLocalBounds().getCenter());
  main.setPosition(position);
  main.setFillColor(color);
  target.draw(main);
}

} // namespace

Menu::Menu(const sf::Font &font, const UiTheme &theme, sf::Vector2f screenSize)
    : m_font(&font), m_theme(&theme), m_screenSize(screenSize) {}

void Menu::setTitle(const std::string &title) { m_title = title; }

void Menu::setItems(const std::vector<Item> &items) {
  m_items = items;
  m_selected = 0;
}

void Menu::setSelected(std::size_t index) {
  if (m_items.empty()) {
    m_selected = 0;
    return;
  }
  m_selected = index % m_items.size();
}

std::size_t Menu::selected() const { return m_selected; }

Menu::Action Menu::handleKey(sf::Keyboard::Key key) {
  const std::size_t count = m_items.size();
  if (count == 0) {
    return Action::None;
  }

  switch (key) {
  case sf::Keyboard::Key::Up:
  case sf::Keyboard::Key::W:
    m_selected = (m_selected + count - 1) % count;
    return Action::None;

  case sf::Keyboard::Key::Down:
  case sf::Keyboard::Key::S:
    m_selected = (m_selected + 1) % count;
    return Action::None;

  case sf::Keyboard::Key::Enter:
    return Action::Confirm;

  default:
    return Action::None;
  }
}

void Menu::draw(sf::RenderTarget &target) const {
  sf::RectangleShape dim(m_screenSize);
  dim.setFillColor(sf::Color(9, 7, 20, 120));
  target.draw(dim);

  const float buttonHeight = UiTheme::buttonHeight(BUTTON_SCALE);
  const std::size_t count = m_items.size();
  const float buttonsHeight =
      count == 0 ? 0.f
                 : static_cast<float>(count) * buttonHeight +
                       static_cast<float>(count - 1) * BUTTON_GAP;
  const float panelHeight =
      FIRST_BUTTON_OFFSET + buttonsHeight + PANEL_BOTTOM_PADDING;
  const sf::Vector2f panelPosition{
      (m_screenSize.x - PANEL_WIDTH) / 2.f,
      (m_screenSize.y - panelHeight) / 2.f};
  const sf::FloatRect panelRect{panelPosition,
                                sf::Vector2f{PANEL_WIDTH, panelHeight}};

  m_theme->drawStoneFrame(target, panelRect, 2.f,
                          sf::Color(24, 20, 37, 238));

  const float centerX = m_screenSize.x / 2.f;
  drawShadowedText(target, *m_font, m_title, 52, sf::Color(255, 226, 150),
                   sf::Vector2f{centerX, panelPosition.y + TITLE_CENTER_OFFSET},
                   3.f);
  m_theme->drawDivider(target, centerX,
                       panelPosition.y + DIVIDER_TOP_OFFSET, DIVIDER_WIDTH,
                       DIVIDER_SCALE);

  const float buttonX = centerX - BUTTON_WIDTH / 2.f;

  for (std::size_t i = 0; i < count; ++i) {
    const Item &item = m_items[i];
    const sf::FloatRect buttonRect{
        sf::Vector2f{buttonX, panelPosition.y + FIRST_BUTTON_OFFSET +
                                  static_cast<float>(i) *
                                      (buttonHeight + BUTTON_GAP)},
        sf::Vector2f{BUTTON_WIDTH, buttonHeight}};

    UiTheme::ButtonState state = UiTheme::ButtonState::Normal;
    if (item.locked) {
      state = UiTheme::ButtonState::Locked;
    } else if (i == m_selected) {
      state = UiTheme::ButtonState::Selected;
    }
    m_theme->drawButton(target, buttonRect, BUTTON_SCALE, state);

    const bool showStars = item.stars >= 0 && !item.locked;
    float textCenterX = buttonRect.position.x + BUTTON_WIDTH / 2.f;
    if (showStars) {
      textCenterX -= 18.f;
    }

    sf::Text label(*m_font, sf::String(item.label), 24);
    label.setOrigin(label.getLocalBounds().getCenter());
    label.setPosition(sf::Vector2f{
        textCenterX, buttonRect.position.y + buttonRect.size.y / 2.f});
    label.setFillColor(item.locked ? sf::Color(52, 43, 58)
                                   : sf::Color(24, 20, 37));
    target.draw(label);

    if (showStars) {
      constexpr float starCell = 3.f;
      const float starSize = 9.f * starCell;
      const float starGap = 4.f;
      const float blockWidth = starSize * 3.f + starGap * 2.f;
      const float starsX =
          buttonRect.position.x + BUTTON_WIDTH - 20.f - blockWidth;
      const float starsY = buttonRect.position.y + (buttonHeight - starSize) / 2.f;
      for (int star = 0; star < 3; ++star) {
        const sf::Vector2f starPos{
            starsX + static_cast<float>(star) * (starSize + starGap), starsY};
        m_theme->drawStar(target, starPos + sf::Vector2f{2.f, 2.f}, starCell,
                          sf::Color(24, 20, 37, 170));
        m_theme->drawStar(target, starPos, starCell,
                          star < item.stars ? sf::Color(246, 177, 42)
                                            : sf::Color(176, 155, 140));
      }
    } else if (item.locked) {
      const sf::Vector2f crossSize = UiTheme::iconSize(UiTheme::Icon::Cross);
      const float iconX =
          buttonRect.position.x + BUTTON_WIDTH - 22.f - crossSize.x;
      const float iconY =
          buttonRect.position.y + (buttonHeight - crossSize.y) / 2.f;
      m_theme->drawIcon(target, UiTheme::Icon::Cross,
                        sf::Vector2f{iconX, iconY}, 1.f,
                        sf::Color(90, 76, 86, 230));
    }
  }
}
