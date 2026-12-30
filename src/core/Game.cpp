#include "core/Game.hpp"

#include "graphics/AnimationLoader.hpp"

#include <stdexcept>

Game::Game(const std::filesystem::path &baseDirectory)
    : m_window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}),
               "Side Scroller Game"),
      m_assets(baseDirectory),
      m_camera(sf::Vector2f{static_cast<float>(WINDOW_WIDTH),
                            static_cast<float>(WINDOW_HEIGHT)},
               WORLD_WIDTH) {
  m_window.setFramerateLimit(FRAME_LIMIT);

  buildGround();
  loadAssets();

  m_camera.snapTo(m_player->center());
}

void Game::buildGround() {

  constexpr float TILE_WIDTH = 80.f;

  const float groundHeight = static_cast<float>(WINDOW_HEIGHT) - GROUND_Y;
  const int tileCount = static_cast<int>(WORLD_WIDTH / TILE_WIDTH);

  for (int i = 0; i < tileCount; ++i) {
    sf::RectangleShape tile{sf::Vector2f{TILE_WIDTH, groundHeight}};
    tile.setPosition(
        sf::Vector2f{static_cast<float>(i) * TILE_WIDTH, GROUND_Y});
    tile.setFillColor(i % 2 == 0 ? sf::Color(60, 120, 60)
                                 : sf::Color(50, 100, 50));
    m_groundTiles.push_back(tile);
  }
}

void Game::loadAssets() {

  const bool backgroundLoaded =
      m_assets.loadTexture("background", "assets/backgrounds/background.png");

  const sf::Texture *backgroundTexture =
      backgroundLoaded ? m_assets.getTexture("background") : nullptr;

  m_background = std::make_unique<Background>(
      backgroundTexture, m_window.getSize(), sf::Color(30, 30, 40));

  if (!m_assets.loadTexture("player",
                            "assets/sprites/player/player_sheet.png")) {
    throw std::runtime_error("Spritesheet player tidak bisa dimuat");
  }

  auto playerAnimations = AnimationLoader::load(
      m_assets.resolvePath("assets/sprites/player/animations.cfg"), m_assets);

  m_player = std::make_unique<Player>(sf::Vector2f{100.f, GROUND_Y - 64.f},
                                      std::move(playerAnimations));
}

void Game::run() {
  while (m_window.isOpen()) {
    sf::Time deltaTime = m_clock.restart();
    if (deltaTime.asSeconds() > MAX_DELTA_SECONDS) {
      deltaTime = sf::seconds(MAX_DELTA_SECONDS);
    }

    processEvents();
    update(deltaTime);
    render();
  }
}

void Game::processEvents() {
  while (const std::optional<sf::Event> event = m_window.pollEvent()) {
    if (event->is<sf::Event::Closed>()) {
      m_window.close();
    }
  }
}

void Game::update(sf::Time deltaTime) {
  m_player->update(deltaTime, GROUND_Y, WORLD_WIDTH);
  m_camera.follow(m_player->center(), deltaTime);
}

void Game::render() {
  m_window.clear(sf::Color(30, 30, 40));

  m_window.setView(m_window.getDefaultView());
  if (m_background) {
    m_background->draw(m_window, m_camera.leftEdge());
  }

  m_window.setView(m_camera.view());
  for (const auto &tile : m_groundTiles) {
    m_window.draw(tile);
  }
  m_player->draw(m_window);

  m_window.setView(m_window.getDefaultView());

  m_window.display();
}