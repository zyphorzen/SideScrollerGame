#include "world/Level.hpp"

#include <fstream>
#include <stdexcept>
#include <string>
#include <utility>

Level::Level(int columns, int rows, std::vector<TileType> tiles,
             sf::Vector2f spawn, std::vector<sf::Vector2f> collectibles,
             std::vector<sf::Vector2f> enemies)
    : m_columns(columns), m_rows(rows), m_tiles(std::move(tiles)),
      m_spawn(spawn), m_collectibles(std::move(collectibles)),
      m_enemies(std::move(enemies)) {}

Level Level::loadFromFile(const std::filesystem::path &file) {
  std::ifstream input(file);
  if (!input) {
    throw std::runtime_error("Tidak bisa membuka file level: " + file.string());
  }

  std::vector<std::string> lines;
  std::string line;
  while (std::getline(input, line)) {
    while (!line.empty() &&
           (line.back() == '\r' || line.back() == ' ' || line.back() == '\t')) {
      line.pop_back();
    }

    if (line.empty() || line.starts_with("//")) {
      continue;
    }
    lines.push_back(line);
  }

  if (lines.empty()) {
    throw std::runtime_error("File level kosong: " + file.string());
  }

  const int columns = static_cast<int>(lines.front().size());
  const int rows = static_cast<int>(lines.size());

  std::vector<TileType> tiles;
  tiles.reserve(static_cast<std::size_t>(columns) *
                static_cast<std::size_t>(rows));

  sf::Vector2f spawn{0.f, 0.f};
  bool hasSpawn = false;
  std::vector<sf::Vector2f> collectibles;
  std::vector<sf::Vector2f> enemies;

  for (int row = 0; row < rows; ++row) {
    const std::string &text = lines[static_cast<std::size_t>(row)];
    if (static_cast<int>(text.size()) != columns) {
      throw std::runtime_error(file.string() + ": baris " +
                               std::to_string(row + 1) +
                               " panjangnya tidak sama dengan baris pertama");
    }

    for (int column = 0; column < columns; ++column) {
      const sf::Vector2f position{static_cast<float>(column) * TILE_SIZE,
                                  static_cast<float>(row) * TILE_SIZE};
      const char symbol = text[static_cast<std::size_t>(column)];

      switch (symbol) {
      case '#':
        tiles.push_back(TileType::Solid);
        break;
      case '=':
        tiles.push_back(TileType::OneWay);
        break;
      case '^':
        tiles.push_back(TileType::Hazard);
        break;
      case '*':
        collectibles.push_back(position);
        tiles.push_back(TileType::Empty);
        break;
      case 'E':
        enemies.push_back(position);
        tiles.push_back(TileType::Empty);
        break;
      case '.':
        tiles.push_back(TileType::Empty);
        break;
      case 'P':
        if (hasSpawn) {
          throw std::runtime_error(file.string() +
                                   ": simbol 'P' hanya boleh muncul sekali");
        }
        hasSpawn = true;
        spawn = position;
        tiles.push_back(TileType::Empty);
        break;
      default:
        throw std::runtime_error(file.string() + ": simbol tidak dikenal '" +
                                 std::string(1, symbol) + "' di baris " +
                                 std::to_string(row + 1));
      }
    }
  }

  if (!hasSpawn) {
    throw std::runtime_error(file.string() +
                             ": tidak ada simbol 'P' untuk spawn player");
  }

  return Level{
      columns,           rows, std::move(tiles), spawn, std::move(collectibles),
      std::move(enemies)};
}

float Level::worldWidth() const {
  return static_cast<float>(m_columns) * TILE_SIZE;
}

float Level::worldHeight() const {
  return static_cast<float>(m_rows) * TILE_SIZE;
}

sf::Vector2f Level::spawnPosition() const { return m_spawn; }

const std::vector<sf::Vector2f> &Level::collectiblePositions() const {
  return m_collectibles;
}

const std::vector<sf::Vector2f> &Level::enemyPositions() const {
  return m_enemies;
}

TileType Level::tileAt(int column, int row) const {
  if (column < 0 || row < 0 || column >= m_columns || row >= m_rows) {
    return TileType::Empty;
  }
  return m_tiles[static_cast<std::size_t>(row) *
                     static_cast<std::size_t>(m_columns) +
                 static_cast<std::size_t>(column)];
}

bool Level::isSolid(int column, int row) const {
  return tileAt(column, row) == TileType::Solid;
}

bool Level::isStandable(int column, int row) const {
  const TileType type = tileAt(column, row);
  return type == TileType::Solid || type == TileType::OneWay;
}

bool Level::isHazard(int column, int row) const {
  return tileAt(column, row) == TileType::Hazard;
}

void Level::draw(sf::RenderTarget &target) const {
  sf::RectangleShape ground{sf::Vector2f{TILE_SIZE, TILE_SIZE}};
  ground.setFillColor(sf::Color(60, 120, 60));

  sf::RectangleShape platform{sf::Vector2f{TILE_SIZE, TILE_SIZE / 4.f}};
  platform.setFillColor(sf::Color(140, 100, 60));

  sf::ConvexShape spike{3};
  spike.setPoint(0, sf::Vector2f{0.f, TILE_SIZE});
  spike.setPoint(1, sf::Vector2f{TILE_SIZE / 2.f, 0.f});
  spike.setPoint(2, sf::Vector2f{TILE_SIZE, TILE_SIZE});
  spike.setFillColor(sf::Color(200, 200, 210));

  for (int row = 0; row < m_rows; ++row) {
    for (int column = 0; column < m_columns; ++column) {
      const sf::Vector2f position{static_cast<float>(column) * TILE_SIZE,
                                  static_cast<float>(row) * TILE_SIZE};

      switch (tileAt(column, row)) {
      case TileType::Solid:
        ground.setPosition(position);
        target.draw(ground);
        break;
      case TileType::OneWay:
        platform.setPosition(position);
        target.draw(platform);
        break;
      case TileType::Hazard:
        spike.setPosition(position);
        target.draw(spike);
        break;
      case TileType::Empty:
        break;
      }
    }
  }
}
