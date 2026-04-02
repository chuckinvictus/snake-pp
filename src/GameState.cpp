#include "snakepp/GameState.hpp"

#include <algorithm>
#include <chrono>
#include <iterator>
#include <vector>

namespace snakepp {

GameState::GameState(const GameConfig& config, const std::uint32_t seed)
    : boardWidth_(config.boardWidth),
      boardHeight_(config.boardHeight),
      difficulty_(config.difficulty),
      speedupPerFood_(config.speedupPerFood),
      configuredSeed_(seed == 0U ? initialSeed() : seed),
      random_(configuredSeed_) {
  reset();
}

void GameState::applyConfig(const GameConfig& config) {
  boardWidth_ = config.boardWidth;
  boardHeight_ = config.boardHeight;
  difficulty_ = config.difficulty;
  speedupPerFood_ = config.speedupPerFood;
}

void GameState::reset() {
  snake_.clear();
  pendingDirections_.clear();

  const int centerY = boardHeight_ / 2;
  const int centerX = std::max(3, boardWidth_ / 2);

  snake_.push_back({centerX, centerY});
  snake_.push_back({centerX - 1, centerY});
  snake_.push_back({centerX - 2, centerY});
  snake_.push_back({centerX - 3, centerY});

  currentDirection_ = Direction::Right;
  score_ = 0;
  foodsEaten_ = 0;
  alive_ = true;
  won_ = false;
  food_.reset();

  spawnFood();
}

bool GameState::queueDirection(const Direction direction) {
  if (!alive_ || won_) {
    return false;
  }

  const Direction tailDirection =
      pendingDirections_.empty() ? currentDirection_ : pendingDirections_.back();

  if (direction == tailDirection || direction == opposite(tailDirection)) {
    return false;
  }

  if (pendingDirections_.size() >= 2) {
    return false;
  }

  pendingDirections_.push_back(direction);
  return true;
}

GameState::StepResult GameState::step() {
  StepResult result{};
  result.head = snake_.front();

  if (!alive_ || won_) {
    return result;
  }

  if (!pendingDirections_.empty()) {
    currentDirection_ = pendingDirections_.front();
    pendingDirections_.pop_front();
  }

  const GridPoint offset = directionVector(currentDirection_);
  const GridPoint nextHead{snake_.front().x + offset.x, snake_.front().y + offset.y};
  result.head = nextHead;

  if (!isInside(nextHead)) {
    alive_ = false;
    result.event = Event::HitWall;
    return result;
  }

  const bool grows = food_.has_value() && nextHead == *food_;
  if (collidesWithSnake(nextHead, !grows)) {
    alive_ = false;
    result.event = Event::HitSelf;
    return result;
  }

  snake_.push_front(nextHead);

  if (grows) {
    result.event = Event::AteFood;
    result.consumedFood = food_;
    result.scoreDelta = 10;
    score_ += result.scoreDelta;
    ++foodsEaten_;

    if (static_cast<int>(snake_.size()) == boardWidth_ * boardHeight_) {
      won_ = true;
      alive_ = false;
      food_.reset();
      result.event = Event::Victory;
      return result;
    }

    spawnFood();
    return result;
  }

  snake_.pop_back();
  result.event = Event::Moved;
  return result;
}

bool GameState::forceFood(const GridPoint point) {
  if (!isInside(point) || occupiesCell(point)) {
    return false;
  }

  food_ = point;
  return true;
}

float GameState::stepIntervalSeconds() const noexcept {
  const float interval =
      baseStepSeconds(difficulty_) - (static_cast<float>(foodsEaten_) * speedupPerFood_);
  return std::max(interval, minimumStepSeconds(difficulty_));
}

int GameState::score() const noexcept {
  return score_;
}

int GameState::foodsEaten() const noexcept {
  return foodsEaten_;
}

bool GameState::isAlive() const noexcept {
  return alive_;
}

bool GameState::hasWon() const noexcept {
  return won_;
}

int GameState::boardWidth() const noexcept {
  return boardWidth_;
}

int GameState::boardHeight() const noexcept {
  return boardHeight_;
}

Direction GameState::currentDirection() const noexcept {
  return currentDirection_;
}

const std::deque<GridPoint>& GameState::snake() const noexcept {
  return snake_;
}

const std::optional<GridPoint>& GameState::food() const noexcept {
  return food_;
}

bool GameState::occupiesCell(const GridPoint point) const noexcept {
  return std::find(snake_.begin(), snake_.end(), point) != snake_.end();
}

bool GameState::isInside(const GridPoint point) const noexcept {
  return point.x >= 0 && point.y >= 0 && point.x < boardWidth_ && point.y < boardHeight_;
}

bool GameState::collidesWithSnake(const GridPoint point, const bool ignoreTail) const noexcept {
  auto end = snake_.end();
  if (ignoreTail && !snake_.empty()) {
    end = std::prev(snake_.end());
  }

  return std::find(snake_.begin(), end, point) != end;
}

std::uint32_t GameState::initialSeed() const noexcept {
  const auto now = std::chrono::high_resolution_clock::now().time_since_epoch().count();
  return static_cast<std::uint32_t>(now);
}

void GameState::spawnFood() {
  std::vector<GridPoint> availableCells;
  availableCells.reserve(static_cast<std::size_t>(boardWidth_ * boardHeight_));

  for (int y = 0; y < boardHeight_; ++y) {
    for (int x = 0; x < boardWidth_; ++x) {
      const GridPoint point{x, y};
      if (!occupiesCell(point)) {
        availableCells.push_back(point);
      }
    }
  }

  if (availableCells.empty()) {
    food_.reset();
    return;
  }

  std::uniform_int_distribution<std::size_t> distribution(0, availableCells.size() - 1U);
  food_ = availableCells[distribution(random_)];
}

}  // namespace snakepp
