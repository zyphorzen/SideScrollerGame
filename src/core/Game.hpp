#pragma once

#include "audio/AudioManager.hpp"
#include "core/AssetManager.hpp"
#include "entities/Enemy.hpp"
#include "entities/Player.hpp"
#include "graphics/AnimationLoader.hpp"
#include "graphics/Background.hpp"
#include "graphics/Camera.hpp"
#include "ui/Hud.hpp"
#include "ui/Menu.hpp"
#include "world/Collectible.hpp"
#include "world/Level.hpp"

#include <SFML/Graphics.hpp>

#include <filesystem>
#include <memory>
#include <vector>

enum class GameState { MainMenu, Playing, GameOver };

class Game {
public:
  explicit Game(const std::filesystem::path &baseDirectory);

  void run();

private:
  void loadAssets();
  void processEvents();
  void handleKey(sf::Keyboard::Key key);
  void update(sf::Time deltaTime);
  void updateCollectibles(sf::Time deltaTime);
  void updateEnemies(sf::Time deltaTime);
  void checkPlayerCollisions();
  void resetLevelObjects();
  void startNewGame();
  void returnToMenu();
  [[nodiscard]] sf::Vector2f playerStartPosition() const;
  void render();

  static constexpr unsigned int WINDOW_WIDTH = 1280;
  static constexpr unsigned int WINDOW_HEIGHT = 720;
  static constexpr unsigned int FRAME_LIMIT = 60;
  static constexpr float MAX_DELTA_SECONDS = 0.05f;

  sf::RenderWindow m_window;
  sf::Clock m_clock;
  AssetManager m_assets;
  AudioManager m_audio;
  sf::Font m_font;

  GameState m_state = GameState::MainMenu;
  int m_score = 0;

  std::unique_ptr<Background> m_background;
  std::unique_ptr<Level> m_level;
  std::unique_ptr<Camera> m_camera;
  std::unique_ptr<Player> m_player;
  std::unique_ptr<Menu> m_menu;
  std::unique_ptr<Hud> m_hud;

  std::vector<Collectible> m_collectibles;
  std::vector<Enemy> m_enemies;
  AnimationLoader::AnimationMap m_enemyAnimations;
};
