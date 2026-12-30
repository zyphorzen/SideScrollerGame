#pragma once

#include "ui/UiTheme.hpp"

#include <SFML/Graphics.hpp>

#include <cstddef>
#include <string>
#include <vector>

class Menu {
public:
  enum class Action { None, Confirm };

  struct Item {
    std::string label;
    bool locked = false;
    int stars = -1;
  };

  Menu(const sf::Font &font, const UiTheme &theme, sf::Vector2f screenSize);

  void setTitle(const std::string &title);
  void setItems(const std::vector<Item> &items);
  void setSelected(std::size_t index);
  [[nodiscard]] std::size_t selected() const;

  Action handleKey(sf::Keyboard::Key key);

  void draw(sf::RenderTarget &target) const;

private:
  const sf::Font *m_font;
  const UiTheme *m_theme;
  sf::Vector2f m_screenSize;
  std::string m_title;
  std::vector<Item> m_items;
  std::size_t m_selected = 0;
};
