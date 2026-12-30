#include "ui/UiTheme.hpp"

#include <algorithm>
#include <cmath>

namespace {

sf::IntRect makeRect(int x, int y, int width, int height) {
  return sf::IntRect{sf::Vector2i{x, y}, sf::Vector2i{width, height}};
}

void drawPiece(sf::RenderTarget &target, const sf::Texture &texture,
               const sf::IntRect &source, sf::Vector2f position, float scale,
               sf::Color tint) {
  sf::Sprite sprite(texture, source);
  sprite.setPosition(position);
  sprite.setScale(sf::Vector2f{scale, scale});
  sprite.setColor(tint);
  target.draw(sprite);
}

void drawTiledX(sf::RenderTarget &target, const sf::Texture &texture,
                const sf::IntRect &strip, float startX, float y, float width,
                float scale, sf::Color tint) {
  float x = startX;
  float remaining = width;
  while (remaining > 0.01f) {
    int sourceWidth = strip.size.x;
    if (remaining < static_cast<float>(sourceWidth) * scale) {
      sourceWidth = std::max(
          1, static_cast<int>(std::ceil(remaining / scale - 0.001f)));
    }
    const sf::IntRect piece{
        sf::Vector2i{strip.position.x, strip.position.y},
        sf::Vector2i{sourceWidth, strip.size.y}};
    drawPiece(target, texture, piece, sf::Vector2f{x, y}, scale, tint);
    const float drawn = static_cast<float>(sourceWidth) * scale;
    x += drawn;
    remaining -= drawn;
  }
}

void drawTiledY(sf::RenderTarget &target, const sf::Texture &texture,
                const sf::IntRect &strip, float x, float startY, float height,
                float scale, sf::Color tint) {
  float y = startY;
  float remaining = height;
  while (remaining > 0.01f) {
    int sourceHeight = strip.size.y;
    if (remaining < static_cast<float>(sourceHeight) * scale) {
      sourceHeight = std::max(
          1, static_cast<int>(std::ceil(remaining / scale - 0.001f)));
    }
    const sf::IntRect piece{
        sf::Vector2i{strip.position.x, strip.position.y},
        sf::Vector2i{strip.size.x, sourceHeight}};
    drawPiece(target, texture, piece, sf::Vector2f{x, y}, scale, tint);
    const float drawn = static_cast<float>(sourceHeight) * scale;
    y += drawn;
    remaining -= drawn;
  }
}

void drawFilledRect(sf::RenderTarget &target, sf::FloatRect rect,
                    sf::Color color) {
  if (color.a == 0 || rect.size.x <= 0.f || rect.size.y <= 0.f) {
    return;
  }
  sf::RectangleShape shape(rect.size);
  shape.setPosition(rect.position);
  shape.setFillColor(color);
  target.draw(shape);
}

sf::IntRect itemSource(UiTheme::Icon icon) {
  switch (icon) {
  case UiTheme::Icon::Heart:
    return makeRect(0, 544, 32, 32);
  case UiTheme::Icon::Coin:
    return makeRect(40, 580, 24, 32);
  case UiTheme::Icon::Skull:
    return makeRect(144, 580, 32, 32);
  case UiTheme::Icon::Check:
    return makeRect(336, 4, 24, 28);
  case UiTheme::Icon::Cross:
    return makeRect(368, 4, 24, 28);
  case UiTheme::Icon::Play:
    return makeRect(432, 4, 24, 28);
  }
  return makeRect(0, 0, 0, 0);
}

} // namespace

UiTheme::UiTheme(const sf::Texture &guiSheet, const sf::Texture &buttonSheet)
    : m_gui(&guiSheet), m_buttons(&buttonSheet) {}

void UiTheme::drawStoneFrame(sf::RenderTarget &target, sf::FloatRect bounds,
                             float scale, sf::Color fill) const {
  const float x = bounds.position.x;
  const float y = bounds.position.y;
  const float width = bounds.size.x;
  const float height = bounds.size.y;
  if (width < 48.f * scale || height < 48.f * scale) {
    return;
  }

  drawFilledRect(target,
                 sf::FloatRect{sf::Vector2f{x + 20.f * scale, y + 20.f * scale},
                               sf::Vector2f{width - 40.f * scale,
                                            height - 40.f * scale}},
                 fill);

  drawPiece(target, *m_gui, makeRect(8, 168, 24, 24), {x, y}, scale,
            sf::Color::White);
  drawPiece(target, *m_gui, makeRect(72, 168, 24, 24),
            {x + width - 24.f * scale, y}, scale, sf::Color::White);
  drawPiece(target, *m_gui, makeRect(8, 232, 24, 24),
            {x, y + height - 24.f * scale}, scale, sf::Color::White);
  drawPiece(target, *m_gui, makeRect(72, 232, 24, 24),
            {x + width - 24.f * scale, y + height - 24.f * scale}, scale,
            sf::Color::White);

  const float middleWidth = width - 48.f * scale;
  drawTiledX(target, *m_gui, makeRect(36, 172, 32, 20), x + 24.f * scale,
             y + 4.f * scale, middleWidth, scale, sf::Color::White);
  drawTiledX(target, *m_gui, makeRect(36, 232, 32, 20), x + 24.f * scale,
             y + height - 24.f * scale, middleWidth, scale, sf::Color::White);

  const float middleHeight = height - 48.f * scale;
  drawTiledY(target, *m_gui, makeRect(12, 196, 20, 32), x + 4.f * scale,
             y + 24.f * scale, middleHeight, scale, sf::Color::White);
  drawTiledY(target, *m_gui, makeRect(72, 196, 20, 32),
             x + width - 24.f * scale, y + 24.f * scale, middleHeight, scale,
             sf::Color::White);
}

void UiTheme::drawBlueFrame(sf::RenderTarget &target, sf::FloatRect bounds,
                            float scale, sf::Color fill) const {
  const float x = bounds.position.x;
  const float y = bounds.position.y;
  const float width = bounds.size.x;
  const float height = bounds.size.y;
  if (width < 56.f * scale || height < 56.f * scale) {
    return;
  }

  drawFilledRect(target,
                 sf::FloatRect{sf::Vector2f{x + 4.f * scale, y + 4.f * scale},
                               sf::Vector2f{width - 8.f * scale,
                                            height - 8.f * scale}},
                 fill);

  drawPiece(target, *m_gui, makeRect(296, 260, 28, 28), {x, y}, scale,
            sf::Color::White);
  drawPiece(target, *m_gui, makeRect(328, 260, 28, 28),
            {x + width - 28.f * scale, y}, scale, sf::Color::White);
  drawPiece(target, *m_gui, makeRect(296, 292, 28, 28),
            {x, y + height - 28.f * scale}, scale, sf::Color::White);
  drawPiece(target, *m_gui, makeRect(328, 292, 28, 28),
            {x + width - 28.f * scale, y + height - 28.f * scale}, scale,
            sf::Color::White);

  const float horizontalSpan = width - 56.f * scale;
  drawTiledX(target, *m_gui, makeRect(304, 260, 16, 4), x + 28.f * scale, y,
             horizontalSpan, scale, sf::Color::White);
  drawTiledX(target, *m_gui, makeRect(304, 316, 16, 4), x + 28.f * scale,
             y + height - 4.f * scale, horizontalSpan, scale,
             sf::Color::White);

  const float verticalSpan = height - 56.f * scale;
  drawTiledY(target, *m_gui, makeRect(296, 268, 4, 16), x, y + 28.f * scale,
             verticalSpan, scale, sf::Color::White);
  drawTiledY(target, *m_gui, makeRect(352, 268, 4, 16),
             x + width - 4.f * scale, y + 28.f * scale, verticalSpan, scale,
             sf::Color::White);
}

void UiTheme::drawButton(sf::RenderTarget &target, sf::FloatRect bounds,
                         float scale, ButtonState state) const {
  const float x = bounds.position.x;
  const float y = bounds.position.y;
  const float width = bounds.size.x;
  const float height = bounds.size.y;
  if (width < 88.f * scale || height < 56.f * scale) {
    return;
  }

  sf::Color tint = sf::Color::White;
  bool showArrow = false;
  switch (state) {
  case ButtonState::Selected:
    tint = sf::Color::White;
    showArrow = true;
    break;
  case ButtonState::Normal:
    tint = sf::Color(212, 198, 184, 245);
    break;
  case ButtonState::Locked:
    tint = sf::Color(128, 118, 122, 220);
    break;
  case ButtonState::Bright:
    tint = sf::Color::White;
    break;
  }

  const float horizontalSpan = width - 56.f * scale;
  drawTiledX(target, *m_buttons, makeRect(164, 4, 32, 28), x + 28.f * scale, y,
             horizontalSpan, scale, tint);
  drawTiledX(target, *m_buttons, makeRect(164, 36, 32, 28), x + 28.f * scale,
             y + 28.f * scale, horizontalSpan, scale, tint);

  drawPiece(target, *m_buttons, makeRect(132, 4, 28, 28), {x, y}, scale, tint);
  drawPiece(target, *m_buttons, makeRect(200, 4, 28, 28),
            {x + width - 28.f * scale, y}, scale, tint);
  drawPiece(target, *m_buttons, makeRect(132, 36, 28, 28),
            {x, y + 28.f * scale}, scale, tint);
  drawPiece(target, *m_buttons, makeRect(200, 36, 28, 28),
            {x + width - 28.f * scale, y + 28.f * scale}, scale, tint);

  if (showArrow) {
    const float arrowScale = 1.5f * scale;
    const float arrowHeight = 28.f * arrowScale;
    drawIcon(target, Icon::Play,
             {x + 14.f * scale, y + (height - arrowHeight) / 2.f}, arrowScale);
  }
}

void UiTheme::drawDivider(sf::RenderTarget &target, float centerX, float topY,
                          float width, float scale) const {
  const float side = 28.f * scale;
  if (width < side * 2.f) {
    return;
  }

  const float x = centerX - width / 2.f;
  drawPiece(target, *m_gui, makeRect(220, 116, 28, 24), {x, topY}, scale,
            sf::Color::White);
  drawTiledX(target, *m_gui, makeRect(252, 128, 32, 4), x + side,
             topY + 12.f * scale, width - side * 2.f, scale, sf::Color::White);
  drawPiece(target, *m_gui, makeRect(288, 116, 28, 24),
            {x + width - side, topY}, scale, sf::Color::White);
}

void UiTheme::drawIcon(sf::RenderTarget &target, Icon icon,
                       sf::Vector2f position, float scale,
                       sf::Color tint) const {
  const bool fromButtons =
      icon == Icon::Check || icon == Icon::Cross || icon == Icon::Play;
  drawPiece(target, fromButtons ? *m_buttons : *m_gui, itemSource(icon),
            position, scale, tint);
}

void UiTheme::drawStar(sf::RenderTarget &target, sf::Vector2f position,
                       float cellSize, sf::Color color) const {
  static constexpr const char *PATTERN[9] = {
      "....#....", "...###...", "...###...", "#########", ".#######.",
      "..#####..", "..#####..", ".##...##.", ".#.....#.",
  };

  for (int row = 0; row < 9; ++row) {
    for (int column = 0; column < 9; ++column) {
      if (PATTERN[row][column] != '#') {
        continue;
      }
      sf::RectangleShape cell(
          sf::Vector2f{cellSize, cellSize});
      cell.setPosition(
          sf::Vector2f{position.x + static_cast<float>(column) * cellSize,
                       position.y + static_cast<float>(row) * cellSize});
      cell.setFillColor(color);
      target.draw(cell);
    }
  }
}

sf::Vector2f UiTheme::iconSize(Icon icon) {
  const sf::IntRect source = itemSource(icon);
  return sf::Vector2f{static_cast<float>(source.size.x),
                      static_cast<float>(source.size.y)};
}
