#pragma once

#include <cstdint>
#include <deque>
#include <optional>
#include <random>

#include "snakepp/GameConfig.hpp"
#include "snakepp/Types.hpp"

namespace snakepp {

class GameState {
 public:
  enum class Event {
    None,
    Moved,
    AteFood,
    HitWall,
    HitSelf,
    Victory,
  };

  struct StepResult {
    Event event{Event::None};
    GridPoint head{};
    std::optional<GridPoint> consumedFood{};
    int scoreDelta{};

    [[nodiscard]] bool gameOver() const noexcept {
      return event == Event::HitWall || event == Event::HitSelf || event == Event::Victory;
    }
  };

  explicit GameState(const GameConfig& config, std::uint32_t seed = 0U);

  void applyConfig(const GameConfig& config);
  void reset();
  [[nodiscard]] bool queueDirection(Direction direction);
  [[nodiscard]] StepResult step();
  [[nodiscard]] bool forceFood(GridPoint point);

  [[nodiscard]] float stepIntervalSeconds() const noexcept;
  [[nodiscard]] int score() const noexcept;
  [[nodiscard]] int foodsEaten() const noexcept;
  [[nodiscard]] bool isAlive() const noexcept;
  [[nodiscard]] bool hasWon() const noexcept;
  [[nodiscard]] int boardWidth() const noexcept;
  [[nodiscard]] int boardHeight() const noexcept;
  [[nodiscard]] Direction currentDirection() const noexcept;
  [[nodiscard]] const std::deque<GridPoint>& snake() const noexcept;
  [[nodiscard]] const std::optional<GridPoint>& food() const noexcept;
  [[nodiscard]] bool occupiesCell(GridPoint point) const noexcept;

 private:
  [[nodiscard]] bool isInside(GridPoint point) const noexcept;
  [[nodiscard]] bool collidesWithSnake(GridPoint point, bool ignoreTail) const noexcept;
  [[nodiscard]] std::uint32_t initialSeed() const noexcept;
  void spawnFood();

  int boardWidth_{};
  int boardHeight_{};
  Difficulty difficulty_{Difficulty::Classic};
  float speedupPerFood_{0.004f};
  std::deque<GridPoint> snake_{};
  std::deque<Direction> pendingDirections_{};
  std::optional<GridPoint> food_{};
  Direction currentDirection_{Direction::Right};
  int score_{};
  int foodsEaten_{};
  bool alive_{true};
  bool won_{false};
  std::uint32_t configuredSeed_{};
  std::mt19937 random_{};
};

}  // namespace snakepp
