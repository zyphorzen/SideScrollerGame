#pragma once

#include "core/AssetManager.hpp"
#include "graphics/Animation.hpp"

#include <filesystem>
#include <string>
#include <unordered_map>

class AnimationLoader {
public:
  using AnimationMap = std::unordered_map<std::string, Animation>;
  static AnimationMap load(const std::filesystem::path &configFile,
                           const AssetManager &assets);
};
