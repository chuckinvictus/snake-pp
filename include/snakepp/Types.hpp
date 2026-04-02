#pragma once

#include <compare>

namespace snakepp {

struct GridPoint {
  int x{};
  int y{};

  auto operator<=>(const GridPoint&) const = default;
};

enum class Direction {
  Up,
  Down,
  Left,
  Right,
};

constexpr Direction opposite(Direction direction) noexcept {
  switch (direction) {
    case Direction::Up:
      return Direction::Down;
    case Direction::Down:
      return Direction::Up;
    case Direction::Left:
      return Direction::Right;
    case Direction::Right:
      return Direction::Left;
  }

  return Direction::Right;
}

constexpr GridPoint directionVector(Direction direction) noexcept {
  switch (direction) {
    case Direction::Up:
      return {0, -1};
    case Direction::Down:
      return {0, 1};
    case Direction::Left:
      return {-1, 0};
    case Direction::Right:
      return {1, 0};
  }

  return {1, 0};
}

}  // namespace snakepp
