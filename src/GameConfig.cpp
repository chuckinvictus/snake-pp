#include "snakepp/GameConfig.hpp"

#include <algorithm>
#include <cctype>
#include <string>

namespace snakepp {

namespace {

std::string toLower(std::string_view value) {
  std::string lowered;
  lowered.reserve(value.size());

  for (const unsigned char character : value) {
    lowered.push_back(static_cast<char>(std::tolower(character)));
  }

  return lowered;
}

}  // namespace

std::string_view toString(const Difficulty difficulty) noexcept {
  switch (difficulty) {
    case Difficulty::Relaxed:
      return "RELAXED MODE";
    case Difficulty::Classic:
      return "CLASSIC MODE";
    case Difficulty::Rush:
      return "RUSH MODE";
  }

  return "CLASSIC MODE";
}

Difficulty difficultyFromString(const std::string_view value,
                                const Difficulty fallback) noexcept {
  const std::string lowered = toLower(value);

  if (lowered == "relaxed" || lowered == "relaxed mode") {
    return Difficulty::Relaxed;
  }
  if (lowered == "classic" || lowered == "classic mode") {
    return Difficulty::Classic;
  }
  if (lowered == "rush" || lowered == "rush mode") {
    return Difficulty::Rush;
  }

  return fallback;
}

float baseStepSeconds(const Difficulty difficulty) noexcept {
  switch (difficulty) {
    case Difficulty::Relaxed:
      return 0.185f;
    case Difficulty::Classic:
      return 0.145f;
    case Difficulty::Rush:
      return 0.11f;
  }

  return 0.145f;
}

float minimumStepSeconds(const Difficulty difficulty) noexcept {
  switch (difficulty) {
    case Difficulty::Relaxed:
      return 0.09f;
    case Difficulty::Classic:
      return 0.065f;
    case Difficulty::Rush:
      return 0.048f;
  }

  return 0.065f;
}

}  // namespace snakepp
