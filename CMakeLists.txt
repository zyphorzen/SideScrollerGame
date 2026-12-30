cmake_minimum_required(VERSION 3.16)
project(SideScrollerGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

find_package(SFML 3 COMPONENTS Graphics Window System Audio REQUIRED)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/core/Game.cpp
    src/core/AssetManager.cpp
    src/audio/AudioManager.cpp
    src/ui/Hud.cpp
    src/ui/Menu.cpp
    src/ui/UiTheme.cpp
    src/graphics/Background.cpp
    src/graphics/Animation.cpp
    src/graphics/AnimationLoader.cpp
    src/graphics/Camera.cpp
    src/world/Level.cpp
    src/world/Collectible.cpp
    src/entities/Player.cpp
    src/entities/Enemy.cpp
    src/utils/Collision.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE src)

target_link_libraries(${PROJECT_NAME} PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
    SFML::Audio
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets
    COMMENT "Menyalin folder assets ke output build"
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)
endif()
