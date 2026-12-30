#pragma once

#include <SFML/Graphics.hpp>

#include <filesystem>
#include <vector>

enum class TileType { Empty, Solid, OneWay, Hazard };

class Level {
public:
  static constexpr float TILE_SIZE = 48.f;

  static Level loadFromFile(const std::filesystem::path &file);

  [[nodiscard]] float worldWidth() const;
  [[nodiscard]] float worldHeight() const;

  [[nodiscard]] sf::Vector2f spawnPosition() const;

  [[nodiscard]] const std::vector<sf::Vector2f> &collectiblePositions() const;
  [[nodiscard]] const std::vector<sf::Vector2f> &enemyPositions() const;

  [[nodiscard]] TileType tileAt(int column, int row) const;

  [[nodiscard]] bool isSolid(int column, int row) const;

  [[nodiscard]] bool isStandable(int column, int row) const;

  [[nodiscard]] bool isHazard(int column, int row) const;

  void draw(sf::RenderTarget &target) const;

private:
  Level(int columns, int rows, std::vector<TileType> tiles, sf::Vector2f spawn,
        std::vector<sf::Vector2f> collectibles,
        std::vector<sf::Vector2f> enemies);

  void buildVertices();

  int m_columns;
  int m_rows;
  std::vector<TileType> m_tiles;
  sf::Vector2f m_spawn;
  std::vector<sf::Vector2f> m_collectibles;
  std::vector<sf::Vector2f> m_enemies;
  sf::VertexArray m_vertices{sf::PrimitiveType::Triangles};
};
