#include "core/Game.hpp"

#include <exception>
#include <filesystem>
#include <iostream>

int main(int argc, char *argv[]) {
  try {
    std::filesystem::path baseDirectory = std::filesystem::current_path();
    if (argc > 0) {
      const std::filesystem::path executablePath(argv[0]);
      if (!executablePath.parent_path().empty()) {
        baseDirectory = executablePath.parent_path();
      }
    }

    Game game(baseDirectory);
    game.run();
  } catch (const std::exception &e) {
    std::cerr << "Fatal error: " << e.what() << '\n';
    return 1;
  }

  return 0;
}
