#pragma once

#include <memory>
#include <optional>

#include <SDL3/SDL.h>

#include "snakepp/ConfigStore.hpp"
#include "snakepp/GameConfig.hpp"
#include "snakepp/GameState.hpp"
#include "snakepp/Screen.hpp"

namespace snakepp {

class AudioSynth;
class Renderer2D;

class App {
 public:
  App();
  ~App();

  int run();

  void startNewGame();
  void requestTitle();
  void requestPause();
  void requestResumeGame();
  void requestSettings(ScreenId returnTo);
  void returnFromSettings();
  void requestGameOver();
  void quit() noexcept;

  [[nodiscard]] GameState& gameState() noexcept;
  [[nodiscard]] const GameState& gameState() const noexcept;
  [[nodiscard]] Renderer2D& renderer();
  [[nodiscard]] AudioSynth& audio();
  [[nodiscard]] const GameConfig& config() const noexcept;
  [[nodiscard]] PersistentData& persistentData() noexcept;
  [[nodiscard]] const PersistentData& persistentData() const noexcept;

  void applyPersistentSettings();
  void savePersistentData();
  void syncHighScore(int score);

  [[nodiscard]] float elapsedSeconds() const noexcept;
  [[nodiscard]] ScreenId currentScreenId() const noexcept;

 private:
  [[nodiscard]] bool initialize();
  void shutdown();
  void queueScreen(ScreenId screenId);
  void applyPendingScreenChange();
  void syncScreenMusic(ScreenId screenId);
  [[nodiscard]] std::unique_ptr<Screen> createScreen(ScreenId screenId);

  SDL_Window* window_{};
  SDL_Renderer* rendererHandle_{};
  std::unique_ptr<Renderer2D> rendererTools_{};
  std::unique_ptr<AudioSynth> audioSynth_{};
  GameConfig config_{};
  PersistentData persistent_{};
  GameState game_{config_};
  bool running_{true};
  ScreenId currentScreenId_{ScreenId::Title};
  std::optional<ScreenId> pendingScreen_{};
  std::optional<ScreenId> settingsReturn_{};
  std::unique_ptr<Screen> currentScreen_{};
  float elapsedSeconds_{0.0f};
};

}  // namespace snakepp
