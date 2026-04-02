#pragma once

#include <string_view>

namespace snakepp {

enum class Difficulty {
  Relaxed,
  Classic,
  Rush,
};

struct GameConfig {
  int windowWidth{1366};
  int windowHeight{820};
  int boardWidth{28};
  int boardHeight{18};
  int targetFps{60};
  float speedupPerFood{0.004f};
  bool audioEnabled{true};
  bool effectsEnabled{true};
  bool fullscreen{false};
  Difficulty difficulty{Difficulty::Classic};
};

struct PersistentData {
  int highScore{0};
  Difficulty difficulty{Difficulty::Classic};
  bool audioEnabled{true};
  bool effectsEnabled{true};
  bool fullscreen{false};
};

std::string_view toString(Difficulty difficulty) noexcept;
Difficulty difficultyFromString(std::string_view value,
                                Difficulty fallback = Difficulty::Classic) noexcept;
float baseStepSeconds(Difficulty difficulty) noexcept;
float minimumStepSeconds(Difficulty difficulty) noexcept;

}  // namespace snakepp
