#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

#include "snakepp/ConfigStore.hpp"
#include "snakepp/GameState.hpp"

namespace {

using snakepp::ConfigStore;
using snakepp::Difficulty;
using snakepp::Direction;
using snakepp::GameConfig;
using snakepp::GameState;
using snakepp::GridPoint;
using snakepp::PersistentData;

void expect(const bool condition, const std::string& message) {
  if (!condition) {
    throw std::runtime_error(message);
  }
}

GameConfig makeTestConfig() {
  GameConfig config;
  config.boardWidth = 12;
  config.boardHeight = 12;
  config.difficulty = Difficulty::Classic;
  return config;
}

void testDirectionQueuePreventsImmediateReverse() {
  GameState state(makeTestConfig(), 7U);
  const GridPoint initialHead = state.snake().front();

  expect(!state.queueDirection(Direction::Left), "Reverse turn should be rejected.");
  expect(state.queueDirection(Direction::Up), "Up turn should be accepted.");
  expect(state.queueDirection(Direction::Left), "Buffered left turn should be accepted.");

  const auto firstStep = state.step();
  expect(firstStep.event == GameState::Event::Moved, "First step should move normally.");
  expect(state.currentDirection() == Direction::Up, "Direction should now be up.");
  expect(state.snake().front() == GridPoint{initialHead.x, initialHead.y - 1},
         "Head should move up.");

  const auto secondStep = state.step();
  expect(secondStep.event == GameState::Event::Moved, "Second step should move normally.");
  expect(state.currentDirection() == Direction::Left, "Buffered left turn should apply.");
}

void testFoodNeverSpawnsInsideSnake() {
  GameState state(makeTestConfig(), 11U);
  expect(state.food().has_value(), "Food should exist after reset.");
  expect(!state.occupiesCell(*state.food()), "Food must not spawn inside the snake.");
}

void testWallCollisionEndsGame() {
  GameState state(makeTestConfig(), 13U);

  GameState::StepResult result{};
  for (int step = 0; step < 12; ++step) {
    result = state.step();
    if (result.gameOver()) {
      break;
    }
  }

  expect(result.event == GameState::Event::HitWall, "Moving into the wall should end the game.");
  expect(!state.isAlive(), "State should be marked dead after a wall collision.");
}

void testSelfCollisionEndsGame() {
  GameState state(makeTestConfig(), 17U);

  expect(state.forceFood({7, 6}), "Food placement 1 should succeed.");
  auto result = state.step();
  expect(result.event == GameState::Event::AteFood, "First forced food should be eaten.");

  expect(state.queueDirection(Direction::Up), "Turn up should succeed.");
  expect(state.forceFood({7, 5}), "Food placement 2 should succeed.");
  result = state.step();
  expect(result.event == GameState::Event::AteFood, "Second forced food should be eaten.");

  expect(state.queueDirection(Direction::Left), "Turn left should succeed.");
  expect(state.forceFood({6, 5}), "Food placement 3 should succeed.");
  result = state.step();
  expect(result.event == GameState::Event::AteFood, "Third forced food should be eaten.");

  expect(state.queueDirection(Direction::Down), "Turn down should succeed.");
  result = state.step();
  expect(result.event == GameState::Event::HitSelf, "Turning into the body should kill the snake.");
}

void testScoreAndSpeedProgression() {
  GameState state(makeTestConfig(), 21U);
  const float initialInterval = state.stepIntervalSeconds();

  expect(state.forceFood({7, 6}), "Forced food should be placeable.");
  const auto result = state.step();

  expect(result.event == GameState::Event::AteFood, "Food should be eaten.");
  expect(state.score() == 10, "Eating once should award ten points.");
  expect(state.stepIntervalSeconds() < initialInterval,
         "Game speed should increase after eating.");
}

void testConfigStoreRoundtrip() {
  const auto root =
      std::filesystem::temp_directory_path() / "snakepp_config_roundtrip_test";
  const auto filePath = root / "config.txt";

  std::filesystem::remove_all(root);

  PersistentData written{};
  written.highScore = 420;
  written.difficulty = Difficulty::Rush;
  written.audioEnabled = false;
  written.effectsEnabled = false;
  written.fullscreen = true;

  expect(ConfigStore::saveToFile(filePath, written), "Config save should succeed.");
  const PersistentData loaded = ConfigStore::loadFromFile(filePath);

  expect(loaded.highScore == written.highScore, "High score should roundtrip.");
  expect(loaded.difficulty == written.difficulty, "Difficulty should roundtrip.");
  expect(loaded.audioEnabled == written.audioEnabled, "Audio setting should roundtrip.");
  expect(loaded.effectsEnabled == written.effectsEnabled, "Effects setting should roundtrip.");
  expect(loaded.fullscreen == written.fullscreen, "Fullscreen setting should roundtrip.");

  std::filesystem::remove_all(root);
}

void testConfigStoreCorruptFileFallsBackToDefaults() {
  const auto root = std::filesystem::temp_directory_path() / "snakepp_config_corrupt_test";
  const auto filePath = root / "config.txt";

  std::filesystem::remove_all(root);
  std::filesystem::create_directories(root);

  {
    std::ofstream output(filePath);
    output << "high_score=nan\n";
    output << "difficulty=warp-speed\n";
    output << "audio_enabled=maybe\n";
    output << "effects_enabled=true\n";
  }

  const PersistentData loaded = ConfigStore::loadFromFile(filePath);
  expect(loaded.highScore == 0, "Corrupt score should fall back to zero.");
  expect(loaded.difficulty == Difficulty::Classic,
         "Unknown difficulty should fall back to classic.");
  expect(loaded.audioEnabled, "Unknown audio flag should keep the default true value.");
  expect(loaded.effectsEnabled, "Valid settings should still be parsed.");
  expect(!loaded.fullscreen, "Missing fullscreen should keep the default false value.");

  std::filesystem::remove_all(root);
}

}  // namespace

int main() {
  try {
    testDirectionQueuePreventsImmediateReverse();
    testFoodNeverSpawnsInsideSnake();
    testWallCollisionEndsGame();
    testSelfCollisionEndsGame();
    testScoreAndSpeedProgression();
    testConfigStoreRoundtrip();
    testConfigStoreCorruptFileFallsBackToDefaults();
  } catch (const std::exception& error) {
    std::cerr << "Test failure: " << error.what() << '\n';
    return 1;
  }

  std::cout << "All Snake++ core tests passed.\n";
  return 0;
}
