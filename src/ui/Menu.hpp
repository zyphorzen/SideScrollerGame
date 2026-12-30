#pragma once

#include <SFML/Graphics.hpp>

#include <cstddef>
#include <vector>

class Menu {
public:
  enum class Action { None, Start, Quit };

  Menu(const sf::Font &font, sf::Vector2f screenSize);

  Action handleKey(sf::Keyboard::Key key);

  void draw(sf::RenderTarget &target) const;

private:
  void refreshHighlight();

  sf::Text m_title;
  std::vector<sf::Text> m_items;
  std::size_t m_selected = 0;
};
