#pragma once

#include "graphics/Animation.hpp"
#include "world/Level.hpp"

#include <SFML/Graphics.hpp>

#include <string>
#include <unordered_map>

class Player {
public:
  using AnimationMap = std::unordered_map<std::string, Animation>;

  static constexpr float WIDTH = 48.f;
  static constexpr float HEIGHT = 64.f;
  static constexpr int MAX_HEALTH = 3;

  Player(sf::Vector2f startPosition, AnimationMap animations);

  void update(sf::Time deltaTime, const Level &level);

  void draw(sf::RenderTarget &target) const;

  [[nodiscard]] bool isOnGround() const;

  [[nodiscard]] sf::Vector2f center() const {
    return sf::Vector2f{m_position.x + WIDTH / 2.f,
                        m_position.y + HEIGHT / 2.f};
  }

  [[nodiscard]] sf::FloatRect bounds() const;

  [[nodiscard]] int health() const;
  [[nodiscard]] bool isDead() const;

  bool takeDamage(int amount, float knockbackDirection);

  void respawn(sf::Vector2f position);

private:
  enum class State { Idle, Walk, Jump };

  void readInput();
  void applyGravity(float deltaSeconds);
  void moveHorizontal(float deltaSeconds, const Level &level);
  void moveVertical(float deltaSeconds, const Level &level);
  void updateAnimation(sf::Time deltaTime);
  void updateInvulnerability(sf::Time deltaTime);

  [[nodiscard]] State determineState() const;
  [[nodiscard]] static const char *animationKey(State state);
  Animation *findAnimation(State state);
  [[nodiscard]] const Animation *findAnimation(State state) const;

  static constexpr float MOVE_SPEED = 300.f;
  static constexpr float GRAVITY = 1800.f;
  static constexpr float MAX_FALL_SPEED = 900.f;
  static constexpr float JUMP_SPEED = -650.f;
  static constexpr float INVULNERABLE_SECONDS = 1.0f;
  static constexpr float KNOCKBACK_SPEED_X = 250.f;
  static constexpr float KNOCKBACK_SPEED_Y = -300.f;

  sf::Vector2f m_position;
  sf::Vector2f m_velocity;
  bool m_onGround = false;
  bool m_jumpWasHeld = false;
  bool m_facingRight = true;

  int m_health = MAX_HEALTH;
  float m_invulnerableTimer = 0.f;

  State m_state = State::Idle;
  AnimationMap m_animations;

  sf::RectangleShape m_fallbackShape;
};
