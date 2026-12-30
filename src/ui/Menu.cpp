#include "ui/Menu.hpp"

#include <array>
#include <string>

Menu::Menu(const sf::Font &font, sf::Vector2f screenSize)
    : m_title(font, "SIDE SCROLLER", 64) {
  m_title.setFillColor(sf::Color::White);
  m_title.setOrigin(m_title.getLocalBounds().getCenter());
  m_title.setPosition(sf::Vector2f{screenSize.x / 2.f, screenSize.y * 0.3f});

  const std::array<std::string, 2> labels{"Mulai", "Keluar"};

  m_items.reserve(labels.size());
  for (std::size_t i = 0; i < labels.size(); ++i) {
    m_items.emplace_back(font, sf::String(labels[i]), 36);
    sf::Text &item = m_items.back();
    item.setOrigin(item.getLocalBounds().getCenter());
    item.setPosition(
        sf::Vector2f{screenSize.x / 2.f,
                     screenSize.y * 0.55f + static_cast<float>(i) * 60.f});
  }

  refreshHighlight();
}

Menu::Action Menu::handleKey(sf::Keyboard::Key key) {
  const std::size_t count = m_items.size();

  switch (key) {
  case sf::Keyboard::Key::Up:
  case sf::Keyboard::Key::W:
    m_selected = (m_selected + count - 1) % count;
    refreshHighlight();
    return Action::None;

  case sf::Keyboard::Key::Down:
  case sf::Keyboard::Key::S:
    m_selected = (m_selected + 1) % count;
    refreshHighlight();
    return Action::None;

  case sf::Keyboard::Key::Enter:
    return m_selected == 0 ? Action::Start : Action::Quit;

  default:
    return Action::None;
  }
}

void Menu::draw(sf::RenderTarget &target) const {
  target.draw(m_title);
  for (const sf::Text &item : m_items) {
    target.draw(item);
  }
}

void Menu::refreshHighlight() {
  for (std::size_t i = 0; i < m_items.size(); ++i) {
    m_items[i].setFillColor(i == m_selected ? sf::Color(255, 220, 80)
                                            : sf::Color(160, 160, 160));
  }
}
