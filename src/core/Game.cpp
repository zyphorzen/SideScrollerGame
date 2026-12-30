#include "core/Game.hpp"
#include <stdexcept>

#include "graphics/AnimationLoader.hpp"

Game::Game(const std::filesystem::path &baseDirectory)
    : m_window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}),
               "Side Scroller Game"),
      m_assets(baseDirectory) {
  m_window.setFramerateLimit(FRAME_LIMIT);

  m_ground.setSize(sf::Vector2f{static_cast<float>(WINDOW_WIDTH),
                                static_cast<float>(WINDOW_HEIGHT) - GROUND_Y});
  m_ground.setPosition(sf::Vector2f{0.f, GROUND_Y});
  m_ground.setFillColor(sf::Color(60, 120, 60));

  loadAssets();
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

  m_player = std::make_unique<Player>(sf::Vector2f{100.f, 100.f},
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
  m_player->update(deltaTime, GROUND_Y, static_cast<float>(WINDOW_WIDTH));
}

void Game::render() {
  m_window.clear(sf::Color(30, 30, 40));

  if (m_background) {
    m_background->draw(m_window);
  }

  m_window.draw(m_ground);
  m_player->draw(m_window);

  m_window.display();
}