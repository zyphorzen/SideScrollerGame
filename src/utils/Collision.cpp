#include "utils/Collision.hpp"

namespace Collision {
bool overlaps(const sf::FloatRect &a, const sf::FloatRect &b) {
  return a.position.x < b.position.x + b.size.x &&
         a.position.x + a.size.x > b.position.x &&
         a.position.y < b.position.y + b.size.y &&
         a.position.y + a.size.y > b.position.y;
}
} // namespace Collision
