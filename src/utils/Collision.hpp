#pragma once

#include <SFML/Graphics.hpp>

namespace Collision {
[[nodiscard]] bool overlaps(const sf::FloatRect &a, const sf::FloatRect &b);
} // namespace Collision
