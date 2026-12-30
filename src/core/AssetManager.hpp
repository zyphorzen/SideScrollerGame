#pragma once

#include <SFML/Graphics.hpp>

#include <filesystem>
#include <string>
#include <unordered_map>

class AssetManager {
public:
  explicit AssetManager(std::filesystem::path baseDirectory);

  bool loadTexture(const std::string &id,
                   const std::filesystem::path &relativePath);

  const sf::Texture *getTexture(const std::string &id) const;

  [[nodiscard]] std::filesystem::path
  resolvePath(const std::filesystem::path &relativePath) const;

private:
  std::filesystem::path m_baseDirectory;
  std::unordered_map<std::string, sf::Texture> m_textures;
};
