#include "graphics/AnimationLoader.hpp"

#include <fstream>
#include <map>
#include <stdexcept>

namespace {
using Section = std::map<std::string, std::string>;

std::string trim(const std::string &text) {
  const auto first = text.find_first_not_of(" \t\r\n");
  if (first == std::string::npos) {
    return {};
  }
  const auto last = text.find_last_not_of(" \t\r\n");
  return text.substr(first, last - first + 1);
}

const std::string &requireKey(const Section &section, const std::string &name,
                              const std::string &key) {
  const auto it = section.find(key);
  if (it == section.end()) {
    throw std::runtime_error("Animasi '" + name + "' tidak memiliki key '" +
                             key + "'");
  }
  return it->second;
}

Animation buildAnimation(const std::string &name, const Section &section,
                         const AssetManager &assets) {
  const std::string textureId = requireKey(section, name, "texture");
  const sf::Texture *texture = assets.getTexture(textureId);
  if (texture == nullptr) {
    throw std::runtime_error("Animasi '" + name + "' memakai texture '" +
                             textureId + "' yang belum dimuat");
  }

  const int frameWidth = std::stoi(requireKey(section, name, "frame_width"));
  const int frameHeight = std::stoi(requireKey(section, name, "frame_height"));
  const int row = std::stoi(requireKey(section, name, "row"));
  const int frameCount = std::stoi(requireKey(section, name, "frame_count"));
  const float frameDuration =
      std::stof(requireKey(section, name, "frame_duration"));
  const bool looping = requireKey(section, name, "loop") == "true";

  if (frameWidth <= 0 || frameHeight <= 0 || frameCount <= 0 ||
      frameDuration <= 0.f) {
    throw std::runtime_error("Animasi '" + name +
                             "' memiliki nilai tidak valid");
  }

  return Animation{texture,       sf::Vector2i{frameWidth, frameHeight},
                   row,           frameCount,
                   frameDuration, looping};
}
} // namespace

AnimationLoader::AnimationMap
AnimationLoader::load(const std::filesystem::path &configFile,
                      const AssetManager &assets) {
  std::ifstream input(configFile);
  if (!input) {
    throw std::runtime_error("Tidak bisa membuka file animasi: " +
                             configFile.string());
  }

  std::map<std::string, Section> sections;
  std::string currentSection;
  std::string line;
  int lineNumber = 0;

  while (std::getline(input, line)) {
    ++lineNumber;
    line = trim(line);

    if (line.empty() || line.front() == '#') {
      continue;
    }

    if (line.front() == '[' && line.back() == ']') {
      currentSection = trim(line.substr(1, line.size() - 2));
      sections.try_emplace(currentSection);
      continue;
    }

    const auto equals = line.find('=');
    if (currentSection.empty() || equals == std::string::npos) {
      throw std::runtime_error(configFile.string() + ":" +
                               std::to_string(lineNumber) +
                               ": format tidak valid");
    }

    sections[currentSection][trim(line.substr(0, equals))] =
        trim(line.substr(equals + 1));
  }

  AnimationMap animations;
  for (const auto &[name, section] : sections) {
    animations.emplace(name, buildAnimation(name, section, assets));
  }
  return animations;
}
