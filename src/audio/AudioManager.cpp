#include "audio/AudioManager.hpp"

#include <iostream>
#include <utility>

AudioManager::AudioManager(std::filesystem::path baseDirectory)
    : m_baseDirectory(std::move(baseDirectory)) {}

bool AudioManager::loadSound(const std::string &id,
                             const std::filesystem::path &relativePath) {
  const std::filesystem::path fullPath = m_baseDirectory / relativePath;

  sf::SoundBuffer buffer;
  if (!buffer.loadFromFile(fullPath)) {
    std::cerr << "[AudioManager] Gagal memuat suara '" << id
              << "' dari: " << fullPath.string() << '\n';
    return false;
  }

  sf::SoundBuffer &storedBuffer =
      m_buffers.insert_or_assign(id, std::move(buffer)).first->second;
  m_sounds.insert_or_assign(id, std::make_unique<sf::Sound>(storedBuffer));
  return true;
}

bool AudioManager::loadMusic(const std::filesystem::path &relativePath) {
  const std::filesystem::path fullPath = m_baseDirectory / relativePath;

  auto music = std::make_unique<sf::Music>();
  if (!music->openFromFile(fullPath)) {
    std::cerr << "[AudioManager] Gagal memuat musik dari: " << fullPath.string()
              << '\n';
    return false;
  }

  music->setLooping(true);
  m_music = std::move(music);
  return true;
}

void AudioManager::playSound(const std::string &id) {
  const auto it = m_sounds.find(id);
  if (it != m_sounds.end()) {
    it->second->play();
  }
}

void AudioManager::playMusic() {
  if (m_music) {
    m_music->play();
  }
}

void AudioManager::stopMusic() {
  if (m_music) {
    m_music->stop();
  }
}
