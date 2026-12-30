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
#include "ui/UiTheme.hpp"
#include "world/Collectible.hpp"
#include "world/Level.hpp"

#include <SFML/Graphics.hpp>

#include <array>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

enum class GameState { MainMenu, Playing, LevelComplete, GameOver };

class Game {
public:
  explicit Game(const std::filesystem::path &baseDirectory);

  void run();

private:
  static constexpr int LEVEL_COUNT = 5;

  void loadAssets();
  void loadLevel(int index);
  void startLevel(int index);
  void completeLevel();
  void returnToMenu();
  void showMainMenu();
  void showLevelSelect();

  void processEvents();
  void handleKey(sf::Keyboard::Key key);
  void update(sf::Time deltaTime);
  void updateCollectibles(sf::Time deltaTime);
  void updateEnemies(sf::Time deltaTime);
  void checkPlayerCollisions();
  void resetLevelObjects();
  [[nodiscard]] sf::Vector2f playerStartPosition() const;
  [[nodiscard]] std::vector<Menu::Item> levelMenuItems() const;
  [[nodiscard]] std::vector<std::string> completionOptions() const;
  [[nodiscard]] int currentStars() const;
  [[nodiscard]] static std::filesystem::path levelPath(int index);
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
  bool m_levelSelectOpen = false;
  int m_currentLevel = 0;
  int m_unlockedLevels = 1;
  std::array<int, LEVEL_COUNT> m_bestStars{};
  int m_score = 0;
  int m_collectedCoins = 0;
  int m_totalCoins = 0;
  int m_damageTaken = 0;
  std::size_t m_completeOption = 0;

  std::unique_ptr<Background> m_background;
  std::unique_ptr<Level> m_level;
  std::unique_ptr<Camera> m_camera;
  std::unique_ptr<Player> m_player;
  std::unique_ptr<UiTheme> m_theme;
  std::unique_ptr<Menu> m_menu;
  std::unique_ptr<Hud> m_hud;

  std::vector<Collectible> m_collectibles;
  std::vector<Enemy> m_enemies;
  AnimationLoader::AnimationMap m_enemyAnimations;
};
