#pragma once

#include "core/AssetManager.hpp"
#include "entities/Player.hpp"
#include "graphics/Background.hpp"
#include "graphics/Camera.hpp"

#include <SFML/Graphics.hpp>

#include <filesystem>
#include <memory>
#include <vector>

class Game {
public:
  explicit Game(const std::filesystem::path &baseDirectory);
  void run();

private:
  void buildGround();
  void loadAssets();
  void processEvents();
  void update(sf::Time deltaTime);
  void render();

  static constexpr unsigned int WINDOW_WIDTH = 1280;
  static constexpr unsigned int WINDOW_HEIGHT = 720;
  static constexpr unsigned int FRAME_LIMIT = 60;
  static constexpr float MAX_DELTA_SECONDS = 0.05f;
  static constexpr float GROUND_Y = 600.f;
  static constexpr float WORLD_WIDTH = 3200.f;

  sf::RenderWindow m_window;
  sf::Clock m_clock;
  AssetManager m_assets;
  std::unique_ptr<Background> m_background;
  Camera m_camera;
  std::vector<sf::RectangleShape> m_groundTiles;
  std::unique_ptr<Player> m_player;
};