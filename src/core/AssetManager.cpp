#include "core/AssetManager.hpp"

#include <iostream>
#include <utility>

AssetManager::AssetManager(std::filesystem::path baseDirectory)
    : m_baseDirectory(std::move(baseDirectory)) {}

bool AssetManager::loadTexture(const std::string &id,
                               const std::filesystem::path &relativePath) {
  const std::filesystem::path fullPath = resolvePath(relativePath);

  sf::Texture texture;
  if (!texture.loadFromFile(fullPath)) {
    std::cerr << "[AssetManager] Gagal memuat texture '" << id
              << "' dari: " << fullPath.string() << '\n';
    return false;
  }

  m_textures.insert_or_assign(id, std::move(texture));
  return true;
}

const sf::Texture *AssetManager::getTexture(const std::string &id) const {
  const auto it = m_textures.find(id);
  if (it == m_textures.end()) {
    return nullptr;
  }
  return &it->second;
}

std::filesystem::path
AssetManager::resolvePath(const std::filesystem::path &relativePath) const {
  return m_baseDirectory / relativePath;
}
