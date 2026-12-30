#include "core/Game.hpp"

#include "graphics/AnimationLoader.hpp"
#include "utils/Collision.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

Game::Game(const std::filesystem::path &baseDirectory)
    : m_window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}),
               "Side Scroller Game"),
      m_assets(baseDirectory) {
  m_window.setFramerateLimit(FRAME_LIMIT);
  loadAssets();
  m_camera->snapTo(m_player->center());
}

void Game::loadAssets() {
  const bool backgroundLoaded =
      m_assets.loadTexture("background", "assets/backgrounds/background.png");
  const sf::Texture *backgroundTexture =
      backgroundLoaded ? m_assets.getTexture("background") : nullptr;

  m_background = std::make_unique<Background>(
      backgroundTexture, m_window.getSize(), sf::Color(30, 30, 40));

  m_level = std::make_unique<Level>(
      Level::loadFromFile(m_assets.resolvePath("assets/levels/level1.txt")));

  if (!m_assets.loadTexture("player",
                            "assets/sprites/player/player_sheet.png")) {
    throw std::runtime_error("Spritesheet player tidak bisa dimuat");
  }

  auto playerAnimations = AnimationLoader::load(
      m_assets.resolvePath("assets/sprites/player/animations.cfg"), m_assets);

  const sf::Vector2f spawn = m_level->spawnPosition();
  const sf::Vector2f start{spawn.x,
                           spawn.y + Level::TILE_SIZE - Player::HEIGHT};
  m_player = std::make_unique<Player>(start, std::move(playerAnimations));

  m_camera =
      std::make_unique<Camera>(sf::Vector2f{static_cast<float>(WINDOW_WIDTH),
                                            static_cast<float>(WINDOW_HEIGHT)},
                               m_level->worldWidth());

  for (const sf::Vector2f &position : m_level->collectiblePositions()) {
    m_collectibles.emplace_back(position);
  }
  for (const sf::Vector2f &position : m_level->enemyPositions()) {
    m_enemies.emplace_back(position);
  }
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
  m_player->update(deltaTime, *m_level);
  updateCollectibles(deltaTime);
  updateEnemies(deltaTime);
  checkPlayerCollisions();
  handlePlayerDeath();

  m_camera->follow(m_player->center(), deltaTime);
}

void Game::updateCollectibles(sf::Time deltaTime) {
  for (Collectible &collectible : m_collectibles) {
    collectible.update(deltaTime);
  }
}

void Game::updateEnemies(sf::Time deltaTime) {
  for (Enemy &enemy : m_enemies) {
    enemy.update(deltaTime, *m_level);
  }
}

void Game::checkPlayerCollisions() {
  const sf::FloatRect playerBounds = m_player->bounds();

  for (Collectible &collectible : m_collectibles) {
    if (!collectible.isCollected() &&
        Collision::overlaps(playerBounds, collectible.bounds())) {
      collectible.collect();
      m_score += Collectible::POINTS;
    }
  }

  for (const Enemy &enemy : m_enemies) {
    if (Collision::overlaps(playerBounds, enemy.bounds())) {

      const float direction =
          m_player->center().x < enemy.bounds().position.x + Enemy::WIDTH / 2.f
              ? -1.f
              : 1.f;
      m_player->takeDamage(Enemy::DAMAGE, direction);
    }
  }

  const int firstColumn =
      static_cast<int>(std::floor(playerBounds.position.x / Level::TILE_SIZE));
  const int lastColumn = static_cast<int>(
      std::floor((playerBounds.position.x + playerBounds.size.x - 0.01f) /
                 Level::TILE_SIZE));
  const int firstRow =
      static_cast<int>(std::floor(playerBounds.position.y / Level::TILE_SIZE));
  const int lastRow = static_cast<int>(
      std::floor((playerBounds.position.y + playerBounds.size.y - 0.01f) /
                 Level::TILE_SIZE));

  for (int row = firstRow; row <= lastRow; ++row) {
    for (int column = firstColumn; column <= lastColumn; ++column) {
      if (m_level->isHazard(column, row)) {
        const float direction =
            m_player->center().x < (column + 0.5f) * Level::TILE_SIZE ? -1.f
                                                                      : 1.f;
        m_player->takeDamage(1, direction);
        return;
      }
    }
  }
}

void Game::handlePlayerDeath() {
  if (!m_player->isDead()) {
    return;
  }

  const sf::Vector2f spawn = m_level->spawnPosition();
  m_player->respawn(
      sf::Vector2f{spawn.x, spawn.y + Level::TILE_SIZE - Player::HEIGHT});
  m_score = 0;

  m_collectibles.clear();
  for (const sf::Vector2f &position : m_level->collectiblePositions()) {
    m_collectibles.emplace_back(position);
  }
  m_enemies.clear();
  for (const sf::Vector2f &position : m_level->enemyPositions()) {
    m_enemies.emplace_back(position);
  }
}

void Game::render() {
  m_window.clear(sf::Color(30, 30, 40));

  m_window.setView(m_window.getDefaultView());
  if (m_background) {
    m_background->draw(m_window, m_camera->leftEdge());
  }

  m_window.setView(m_camera->view());
  m_level->draw(m_window);

  for (const Collectible &collectible : m_collectibles) {
    collectible.draw(m_window);
  }
  for (const Enemy &enemy : m_enemies) {
    enemy.draw(m_window);
  }
  m_player->draw(m_window);

  m_window.setView(m_window.getDefaultView());
  m_window.display();
}
