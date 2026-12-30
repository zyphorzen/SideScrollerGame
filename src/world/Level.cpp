#include "world/Level.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <utility>

namespace {
constexpr float PIXEL_SCALE = 3.f; // Tileset 16 px -> tile game 48 px.
constexpr int TILESET_TILE = 16;

struct Decoration {
  int sourceX;
  int sourceY;
  int sourceWidth;
  int sourceHeight;
  float worldX;
};

constexpr Decoration DECORATIONS[] = {
    // Pohon besar.
    {165, 12, 123, 132, 760.f},
    {165, 12, 123, 132, 2180.f},
    // Pohon kecil.
    {6, 81, 50, 63, 18.f},
    {6, 81, 50, 63, 1180.f},
    {6, 81, 50, 63, 2690.f},
    // Gundukan tanah.
    {73, 125, 67, 19, 480.f},
    {73, 125, 67, 19, 1440.f},
    {73, 125, 67, 19, 2380.f},
    // Semak, batu, dan tanaman kecil.
    {116, 92, 41, 20, 240.f},
    {116, 92, 41, 20, 1020.f},
    {116, 92, 41, 20, 1680.f},
    {116, 92, 41, 20, 2570.f},
    {48, 59, 32, 21, 900.f},
    {64, 86, 16, 10, 1320.f},
    {147, 120, 13, 8, 420.f},
    {146, 133, 9, 11, 390.f},
    {147, 120, 13, 8, 2060.f},
    {146, 133, 9, 11, 2820.f},
};

// Pola spike pixel-art 16x16 memakai palet tileset.
constexpr const char *SPIKE_PATTERN[16] = {
    "................", "................", "................",
    "................", "........D.......", ".......DMD......",
    ".......DMD......", ".......DMD..DD..", "..DDD.DHMSD.DD..",
    "..DMD.DHMSD.DSD.", "..DMD.DHMMSDHMD.", "..DMSDHHMMSHHMD.",
    ".DHMSHHHMMHHHMD.", ".DHMSHHHMMHHHMSD", "DHHMHHHHMMHHMMSD",
    "DDDDDDDDDDDDDDDD",
};

void addVertex(sf::VertexArray &vertices, sf::Vector2f position,
               sf::Color color) {
  sf::Vertex vertex;
  vertex.position = position;
  vertex.color = color;
  vertices.append(vertex);
}

void appendQuad(sf::VertexArray &vertices, float x, float y, float width,
                float height, sf::Color color) {
  const sf::Vector2f topLeft{x, y};
  const sf::Vector2f topRight{x + width, y};
  const sf::Vector2f bottomRight{x + width, y + height};
  const sf::Vector2f bottomLeft{x, y + height};

  addVertex(vertices, topLeft, color);
  addVertex(vertices, topRight, color);
  addVertex(vertices, bottomRight, color);

  addVertex(vertices, topLeft, color);
  addVertex(vertices, bottomRight, color);
  addVertex(vertices, bottomLeft, color);
}

void appendSpike(sf::VertexArray &vertices, float x, float y, float size,
                 sf::Color color) {
  addVertex(vertices, sf::Vector2f{x, y + size}, color);
  addVertex(vertices, sf::Vector2f{x + size / 2.f, y}, color);
  addVertex(vertices, sf::Vector2f{x + size, y + size}, color);
}

void appendTexturedQuad(sf::VertexArray &vertices, const sf::IntRect &source,
                        const sf::FloatRect &destination) {
  // SFML memakai koordinat tekstur dalam satuan pixel, bukan 0..1.
  const float u0 = static_cast<float>(source.position.x);
  const float v0 = static_cast<float>(source.position.y);
  const float u1 = static_cast<float>(source.position.x + source.size.x);
  const float v1 = static_cast<float>(source.position.y + source.size.y);

  const float x0 = destination.position.x;
  const float y0 = destination.position.y;
  const float x1 = destination.position.x + destination.size.x;
  const float y1 = destination.position.y + destination.size.y;

  const auto add = [&](float x, float y, float u, float v) {
    sf::Vertex vertex;
    vertex.position = sf::Vector2f{x, y};
    vertex.color = sf::Color::White;
    vertex.texCoords = sf::Vector2f{u, v};
    vertices.append(vertex);
  };

  add(x0, y0, u0, v0);
  add(x1, y0, u1, v0);
  add(x1, y1, u1, v1);

  add(x0, y0, u0, v0);
  add(x1, y1, u1, v1);
  add(x0, y1, u0, v1);
}

sf::Color spikeColor(char symbol) {
  switch (symbol) {
  case 'D':
    return sf::Color(0, 27, 35);
  case 'H':
    return sf::Color(203, 112, 83);
  case 'M':
    return sf::Color(180, 79, 62);
  case 'S':
    return sf::Color(99, 40, 42);
  default:
    return sf::Color::Transparent;
  }
}

void appendSpikeTile(sf::VertexArray &vertices, float tileX, float tileY) {
  const float pixel = Level::TILE_SIZE / static_cast<float>(TILESET_TILE);

  for (int row = 0; row < 16; ++row) {
    for (int column = 0; column < 16; ++column) {
      const char symbol = SPIKE_PATTERN[row][column];
      if (symbol == '.') {
        continue;
      }
      appendQuad(vertices, tileX + static_cast<float>(column) * pixel,
                 tileY + static_cast<float>(row) * pixel, pixel, pixel,
                 spikeColor(symbol));
    }
  }
}
} // namespace

Level::Level(int columns, int rows, std::vector<TileType> tiles,
             sf::Vector2f spawn, std::vector<sf::Vector2f> collectibles,
             std::vector<sf::Vector2f> enemies, const sf::Texture *tileset)
    : m_columns(columns), m_rows(rows), m_tiles(std::move(tiles)),
      m_spawn(spawn), m_collectibles(std::move(collectibles)),
      m_enemies(std::move(enemies)), m_tilesetTexture(tileset) {
  buildVertices();
}

Level Level::loadFromFile(const std::filesystem::path &file,
                          const sf::Texture *tileset) {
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

  return Level{columns,           rows,
               std::move(tiles),  spawn,
               std::move(collectibles), std::move(enemies),
               tileset};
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

float Level::groundSurfaceY() const {
  // Permukaan tanah utama = baris pertama yang solid di mayoritas kolom,
  // supaya pilar/tembok di atas tanah tidak menggeser posisi dekorasi.
  std::vector<int> counts(static_cast<std::size_t>(m_rows), 0);

  for (int column = 0; column < m_columns; ++column) {
    for (int row = 0; row < m_rows; ++row) {
      if (isSolid(column, row)) {
        ++counts[static_cast<std::size_t>(row)];
        break;
      }
    }
  }

  int bestRow = 0;
  int bestCount = 0;
  for (int row = 0; row < m_rows; ++row) {
    if (counts[static_cast<std::size_t>(row)] > bestCount) {
      bestCount = counts[static_cast<std::size_t>(row)];
      bestRow = row;
    }
  }

  return bestCount > 0 ? static_cast<float>(bestRow) * TILE_SIZE
                       : worldHeight();
}

void Level::buildVertices() {
  m_vertices.clear();
  m_spikeVertices.clear();

  if (m_tilesetTexture != nullptr) {
    buildTilesetVertices();
  } else {
    buildFallbackVertices();
  }
}

void Level::buildTilesetVertices() {
  // Dekorasi digambar lebih dulu supaya berada di belakang tile.
  const float groundY = groundSurfaceY();
  for (const Decoration &decoration : DECORATIONS) {
    const float width =
        static_cast<float>(decoration.sourceWidth) * PIXEL_SCALE;
    const float height =
        static_cast<float>(decoration.sourceHeight) * PIXEL_SCALE;

    appendTexturedQuad(
        m_vertices,
        sf::IntRect{sf::Vector2i{decoration.sourceX, decoration.sourceY},
                    sf::Vector2i{decoration.sourceWidth,
                                 decoration.sourceHeight}},
        sf::FloatRect{sf::Vector2f{decoration.worldX, groundY - height},
                      sf::Vector2f{width, height}});
  }

  constexpr int topVariants[] = {0, 1, 2, 3, 4, 5, 12, 13, 14, 15, 16, 17};

  for (int row = 0; row < m_rows; ++row) {
    for (int column = 0; column < m_columns; ++column) {
      if (tileAt(column, row) != TileType::Solid) {
        continue;
      }

      int sourceX = 0;
      int sourceY = 160;
      if (tileAt(column, row - 1) != TileType::Solid) {
        const int variant =
            topVariants[(column * 5 + row * 3) %
                        static_cast<int>(std::size(topVariants))];
        sourceX = variant * TILESET_TILE;
        sourceY = 144;
      } else {
        const int variant = (column * 7 + row * 3) % 10;
        sourceX = variant * TILESET_TILE;
        sourceY = 160;
      }

      appendTexturedQuad(
          m_vertices,
          sf::IntRect{sf::Vector2i{sourceX, sourceY},
                      sf::Vector2i{TILESET_TILE, TILESET_TILE}},
          sf::FloatRect{
              sf::Vector2f{static_cast<float>(column) * TILE_SIZE,
                           static_cast<float>(row) * TILE_SIZE},
              sf::Vector2f{TILE_SIZE, TILE_SIZE}});
    }
  }

  // Platform satu arah: cap kiri/kanan 8 px + bagian tengah dari strip 80 px.
  for (int row = 0; row < m_rows; ++row) {
    int column = 0;
    while (column < m_columns) {
      if (tileAt(column, row) != TileType::OneWay) {
        ++column;
        continue;
      }

      const int startColumn = column;
      while (column < m_columns &&
             tileAt(column, row) == TileType::OneWay) {
        ++column;
      }

      const int count = column - startColumn;
      const float x = static_cast<float>(startColumn) * TILE_SIZE;
      const float y = static_cast<float>(row) * TILE_SIZE;
      const float totalWidth = static_cast<float>(count) * TILE_SIZE;

      appendTexturedQuad(
          m_vertices,
          sf::IntRect{sf::Vector2i{80, 64},
                      sf::Vector2i{8, TILESET_TILE}},
          sf::FloatRect{sf::Vector2f{x, y},
                        sf::Vector2f{24.f, TILE_SIZE}});

      const int middleWidth = (count - 1) * TILESET_TILE;
      if (middleWidth > 0) {
        const int middleX = 88 + (64 - middleWidth) / 2;
        appendTexturedQuad(
            m_vertices,
            sf::IntRect{sf::Vector2i{middleX, 64},
                        sf::Vector2i{middleWidth, TILESET_TILE}},
            sf::FloatRect{sf::Vector2f{x + 24.f, y},
                          sf::Vector2f{totalWidth - 48.f, TILE_SIZE}});
      }

      appendTexturedQuad(
          m_vertices,
          sf::IntRect{sf::Vector2i{152, 64},
                      sf::Vector2i{8, TILESET_TILE}},
          sf::FloatRect{sf::Vector2f{x + totalWidth - 24.f, y},
                        sf::Vector2f{24.f, TILE_SIZE}});
    }
  }

  buildSpikeVertices();
}

void Level::buildSpikeVertices() {
  m_spikeVertices.clear();
  for (int row = 0; row < m_rows; ++row) {
    for (int column = 0; column < m_columns; ++column) {
      if (tileAt(column, row) == TileType::Hazard) {
        appendSpikeTile(m_spikeVertices,
                        static_cast<float>(column) * TILE_SIZE,
                        static_cast<float>(row) * TILE_SIZE);
      }
    }
  }
}

void Level::buildFallbackVertices() {
  const sf::Color groundColor(60, 120, 60);
  const sf::Color platformColor(140, 100, 60);
  const sf::Color spikeColorFallback(200, 200, 210);

  for (int row = 0; row < m_rows; ++row) {
    for (int column = 0; column < m_columns; ++column) {
      const float x = static_cast<float>(column) * TILE_SIZE;
      const float y = static_cast<float>(row) * TILE_SIZE;

      switch (tileAt(column, row)) {
      case TileType::Solid:
        appendQuad(m_vertices, x, y, TILE_SIZE, TILE_SIZE, groundColor);
        break;
      case TileType::OneWay:
        appendQuad(m_vertices, x, y, TILE_SIZE, TILE_SIZE / 4.f,
                   platformColor);
        break;
      case TileType::Hazard:
        appendSpike(m_vertices, x, y, TILE_SIZE, spikeColorFallback);
        break;
      case TileType::Empty:
        break;
      }
    }
  }
}

void Level::draw(sf::RenderTarget &target) const {
  if (m_tilesetTexture != nullptr) {
    sf::RenderStates states;
    states.texture = m_tilesetTexture;
    target.draw(m_vertices, states);
  } else {
    target.draw(m_vertices);
  }

  if (m_spikeVertices.getVertexCount() > 0) {
    target.draw(m_spikeVertices);
  }
}
