#pragma once

#include <SFML/Audio.hpp>

#include <filesystem>
#include <memory>
#include <string>
#include <unordered_map>

class AudioManager {
public:
  explicit AudioManager(std::filesystem::path baseDirectory);

  bool loadSound(const std::string &id,
                 const std::filesystem::path &relativePath);

  bool loadMusic(const std::filesystem::path &relativePath);

  void playSound(const std::string &id);
  void playMusic();
  void stopMusic();

private:
  std::filesystem::path m_baseDirectory;

  std::unordered_map<std::string, sf::SoundBuffer> m_buffers;
  std::unordered_map<std::string, std::unique_ptr<sf::Sound>> m_sounds;

  std::unique_ptr<sf::Music> m_music;
};
