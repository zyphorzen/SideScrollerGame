#include "core/Game.hpp"

#include "graphics/AnimationLoader.hpp"
#include "utils/Collision.hpp"

#include <array>
#include <cmath>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

Game::Game(const std::filesystem::path &baseDirectory)
    : m_window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}),
               "Side Scroller Game"),
      m_assets(baseDirectory), m_audio(baseDirectory) {
  m_window.setFramerateLimit(FRAME_LIMIT);
  loadAssets();
}

void Game::loadAssets() {

  if (!m_font.openFromFile(m_assets.resolvePath("assets/fonts/font.ttf"))) {
    throw std::runtime_error("Font tidak bisa dimuat: assets/fonts/font.ttf");
  }

  const std::array<std::pair<const char *, float>, 3> backgroundLayers{{
      {"background_0", 0.15f},
      {"background_1", 0.35f},
      {"background_2", 0.60f},
  }};

  std::vector<Background::Layer> layers;
  layers.reserve(backgroundLayers.size());
  for (const auto &[id, parallax] : backgroundLayers) {
    m_assets.loadTexture(id, std::string("assets/backgrounds/") + id + ".png");
    layers.push_back({m_assets.getTexture(id), parallax});
  }

  m_background = std::make_unique<Background>(
      std::move(layers), m_window.getSize(), sf::Color(30, 30, 40));

  const sf::Texture *tilesetTexture = nullptr;
  if (m_assets.loadTexture("tileset",
                           "assets/sprites/environment/tileset.png")) {
    tilesetTexture = m_assets.getTexture("tileset");
  }

  m_level = std::make_unique<Level>(Level::loadFromFile(
      m_assets.resolvePath("assets/levels/level1.txt"), tilesetTexture));

  if (!m_assets.loadTexture("player",
                            "assets/sprites/player/player_sheet.png")) {
    throw std::runtime_error("Spritesheet player tidak bisa dimuat");
  }

  auto playerAnimations = AnimationLoader::load(
      m_assets.resolvePath("assets/sprites/player/animations.cfg"), m_assets);

  m_player = std::make_unique<Player>(playerStartPosition(),
                                      std::move(playerAnimations));

  if (!m_assets.loadTexture("slime",
                            "assets/sprites/enemies/slime_sheet.png")) {
    throw std::runtime_error("Spritesheet enemy tidak bisa dimuat");
  }

  m_enemyAnimations = AnimationLoader::load(
      m_assets.resolvePath("assets/sprites/enemies/animations.cfg"), m_assets);

  const sf::Vector2f screenSize{static_cast<float>(WINDOW_WIDTH),
                                static_cast<float>(WINDOW_HEIGHT)};
  m_camera = std::make_unique<Camera>(screenSize, m_level->worldWidth());
  m_menu = std::make_unique<Menu>(m_font, screenSize);
  m_hud = std::make_unique<Hud>(m_font, screenSize);

  m_audio.loadSound("jump", "assets/audio/jump.wav");
  m_audio.loadSound("collect", "assets/audio/collect.wav");
  m_audio.loadSound("hurt", "assets/audio/hurt.wav");
  m_audio.loadMusic("assets/audio/bgm.wav");

  resetLevelObjects();
}

sf::Vector2f Game::playerStartPosition() const {
  const sf::Vector2f spawn = m_level->spawnPosition();
  return sf::Vector2f{spawn.x, spawn.y + Level::TILE_SIZE - Player::HEIGHT};
}

void Game::resetLevelObjects() {
  m_collectibles.clear();
  for (const sf::Vector2f &position : m_level->collectiblePositions()) {
    m_collectibles.emplace_back(position);
  }

  m_enemies.clear();
  for (const sf::Vector2f &position : m_level->enemyPositions()) {
    m_enemies.emplace_back(position, m_enemyAnimations);
  }
}

void Game::startNewGame() {
  m_score = 0;
  resetLevelObjects();
  m_player->respawn(playerStartPosition());
  m_camera->snapTo(m_player->center());

  m_state = GameState::Playing;
  m_audio.playMusic();
}

void Game::returnToMenu() {
  m_state = GameState::MainMenu;
  m_audio.stopMusic();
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
    } else if (const auto *keyEvent = event->getIf<sf::Event::KeyPressed>()) {
      handleKey(keyEvent->code);
    }
  }
}

void Game::handleKey(sf::Keyboard::Key key) {
  switch (m_state) {
  case GameState::MainMenu:
    switch (m_menu->handleKey(key)) {
    case Menu::Action::Start:
      startNewGame();
      break;
    case Menu::Action::Quit:
      m_window.close();
      break;
    case Menu::Action::None:
      break;
    }
    break;

  case GameState::Playing:
    if (key == sf::Keyboard::Key::Escape) {
      returnToMenu();
    }
    break;

  case GameState::GameOver:
    if (key == sf::Keyboard::Key::Enter) {
      returnToMenu();
    }
    break;
  }
}

void Game::update(sf::Time deltaTime) {
  if (m_state != GameState::Playing) {
    return;
  }

  const sf::Vector2f centerBefore = m_player->center();
  const bool wasOnGround = m_player->isOnGround();

  m_player->update(deltaTime, *m_level);

  if (wasOnGround && !m_player->isOnGround() &&
      m_player->center().y < centerBefore.y) {
    m_audio.playSound("jump");
  }

  updateCollectibles(deltaTime);
  updateEnemies(deltaTime);
  checkPlayerCollisions();

  if (m_player->isDead()) {
    m_state = GameState::GameOver;
    m_audio.stopMusic();
    return;
  }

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
      m_audio.playSound("collect");
    }
  }

  for (const Enemy &enemy : m_enemies) {
    if (Collision::overlaps(playerBounds, enemy.bounds())) {
      const float enemyCenterX = enemy.bounds().position.x + Enemy::WIDTH / 2.f;
      const float direction = m_player->center().x < enemyCenterX ? -1.f : 1.f;
      if (m_player->takeDamage(Enemy::DAMAGE, direction)) {
        m_audio.playSound("hurt");
      }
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
        if (m_player->takeDamage(1, direction)) {
          m_audio.playSound("hurt");
        }
        return;
      }
    }
  }
}

void Game::render() {
  m_window.clear(sf::Color(30, 30, 40));
  m_window.setView(m_window.getDefaultView());

  if (m_state == GameState::MainMenu) {
    if (m_background) {
      m_background->draw(m_window, 0.f);
    }
    m_menu->draw(m_window);
    m_window.display();
    return;
  }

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
  m_hud->drawHud(m_window, m_score, m_player->health(), Player::MAX_HEALTH);

  if (m_state == GameState::GameOver) {
    m_hud->drawGameOver(m_window, m_score);
  }

  m_window.display();
}
