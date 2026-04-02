#pragma once

#include <memory>

#include "snakepp/Screen.hpp"

namespace snakepp {

std::unique_ptr<Screen> createTitleScreen();
std::unique_ptr<Screen> createGameScreen();
std::unique_ptr<Screen> createPauseScreen();
std::unique_ptr<Screen> createSettingsScreen();
std::unique_ptr<Screen> createGameOverScreen();

}  // namespace snakepp
