#include "snakepp/App.hpp"

#include <algorithm>
#include <memory>

#include "snakepp/AudioSynth.hpp"
#include "snakepp/Renderer2D.hpp"
#include "snakepp/Screens.hpp"

namespace snakepp {

App::App() = default;

App::~App() {
  shutdown();
}

int App::run() {
  if (!initialize()) {
    shutdown();
    return 1;
  }

  Uint64 previousCounter = SDL_GetPerformanceCounter();
  const double counterFrequency = static_cast<double>(SDL_GetPerformanceFrequency());

  while (running_) {
    SDL_Event event{};
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        running_ = false;
        break;
      }

      if (currentScreen_ != nullptr) {
        currentScreen_->handleEvent(event, *this);
      }
    }

    applyPendingScreenChange();
    rendererTools_->syncOutputSize();

    const Uint64 currentCounter = SDL_GetPerformanceCounter();
    const double deltaSeconds =
        static_cast<double>(currentCounter - previousCounter) / counterFrequency;
    previousCounter = currentCounter;

    const float dt = static_cast<float>(std::min(deltaSeconds, 0.05));
    elapsedSeconds_ += dt;
    rendererTools_->update(dt);

    if (currentScreen_ != nullptr) {
      currentScreen_->update(dt, *this);
    }

    applyPendingScreenChange();

    rendererTools_->beginFrame(elapsedSeconds_, config_.effectsEnabled);
    if (currentScreen_ != nullptr) {
      currentScreen_->render(*rendererTools_, *this);
    }
    rendererTools_->endFrame(config_.effectsEnabled);
  }

  shutdown();
  return 0;
}

void App::startNewGame() {
  game_.applyConfig(config_);
  game_.reset();
  audio().playStart();
  queueScreen(ScreenId::Game);
}

void App::requestTitle() {
  queueScreen(ScreenId::Title);
}

void App::requestPause() {
  queueScreen(ScreenId::Pause);
}

void App::requestResumeGame() {
  queueScreen(ScreenId::Game);
}

void App::requestSettings(const ScreenId returnTo) {
  settingsReturn_ = returnTo;
  queueScreen(ScreenId::Settings);
}

void App::returnFromSettings() {
  queueScreen(settingsReturn_.value_or(ScreenId::Title));
}

void App::requestGameOver() {
  queueScreen(ScreenId::GameOver);
}

void App::quit() noexcept {
  running_ = false;
}

GameState& App::gameState() noexcept {
  return game_;
}

const GameState& App::gameState() const noexcept {
  return game_;
}

Renderer2D& App::renderer() {
  return *rendererTools_;
}

AudioSynth& App::audio() {
  return *audioSynth_;
}

const GameConfig& App::config() const noexcept {
  return config_;
}

PersistentData& App::persistentData() noexcept {
  return persistent_;
}

const PersistentData& App::persistentData() const noexcept {
  return persistent_;
}

void App::applyPersistentSettings() {
  config_.difficulty = persistent_.difficulty;
  config_.audioEnabled = persistent_.audioEnabled;
  config_.effectsEnabled = persistent_.effectsEnabled;
  config_.fullscreen = persistent_.fullscreen;
  game_.applyConfig(config_);

  if (audioSynth_ != nullptr) {
    audioSynth_->setMuted(!config_.audioEnabled);
  }

  if (window_ != nullptr) {
    (void)SDL_SetWindowFullscreen(window_, config_.fullscreen);
    (void)SDL_SyncWindow(window_);
  }
}

void App::savePersistentData() {
  (void)ConfigStore::save(persistent_);
}

void App::syncHighScore(const int score) {
  if (score > persistent_.highScore) {
    persistent_.highScore = score;
    savePersistentData();
  }
}

float App::elapsedSeconds() const noexcept {
  return elapsedSeconds_;
}

ScreenId App::currentScreenId() const noexcept {
  return currentScreenId_;
}

bool App::initialize() {
  persistent_ = ConfigStore::load();
  config_.difficulty = persistent_.difficulty;
  config_.audioEnabled = persistent_.audioEnabled;
  config_.effectsEnabled = persistent_.effectsEnabled;
  config_.fullscreen = persistent_.fullscreen;
  game_.applyConfig(config_);

  if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_EVENTS)) {
    return false;
  }

  if (!SDL_CreateWindowAndRenderer("Snake++", config_.windowWidth, config_.windowHeight,
                                   SDL_WINDOW_RESIZABLE, &window_, &rendererHandle_)) {
    return false;
  }

  (void)SDL_SetRenderVSync(rendererHandle_, 1);

  rendererTools_ = std::make_unique<Renderer2D>(rendererHandle_);
  audioSynth_ = std::make_unique<AudioSynth>();
  (void)audioSynth_->initialize();
  audioSynth_->setMuted(!config_.audioEnabled);

  applyPersistentSettings();

  currentScreen_ = createScreen(ScreenId::Title);
  currentScreenId_ = ScreenId::Title;
  syncScreenMusic(currentScreenId_);
  currentScreen_->onEnter(*this);
  return true;
}

void App::shutdown() {
  if (currentScreen_ != nullptr) {
    currentScreen_->onExit(*this);
    currentScreen_.reset();
  }

  audioSynth_.reset();
  rendererTools_.reset();

  if (rendererHandle_ != nullptr) {
    SDL_DestroyRenderer(rendererHandle_);
    rendererHandle_ = nullptr;
  }

  if (window_ != nullptr) {
    SDL_DestroyWindow(window_);
    window_ = nullptr;
  }

  if (SDL_WasInit(0) != 0U) {
    SDL_Quit();
  }
}

void App::queueScreen(const ScreenId screenId) {
  pendingScreen_ = screenId;
}

void App::applyPendingScreenChange() {
  if (!pendingScreen_.has_value()) {
    return;
  }

  const ScreenId target = *pendingScreen_;
  pendingScreen_.reset();

  if (currentScreen_ != nullptr) {
    currentScreen_->onExit(*this);
  }

  currentScreen_ = createScreen(target);
  currentScreenId_ = target;
  syncScreenMusic(currentScreenId_);

  if (currentScreen_ != nullptr) {
    currentScreen_->onEnter(*this);
  }
}

void App::syncScreenMusic(const ScreenId screenId) {
  if (audioSynth_ == nullptr) {
    return;
  }

  switch (screenId) {
    case ScreenId::Title:
      audioSynth_->startTitleMusic();
      return;
    case ScreenId::Game:
    case ScreenId::Pause:
      audioSynth_->startGameMusic();
      return;
    case ScreenId::Settings:
      if (settingsReturn_.has_value()) {
        if (*settingsReturn_ == ScreenId::Title) {
          audioSynth_->startTitleMusic();
          return;
        }
        if (*settingsReturn_ == ScreenId::Game || *settingsReturn_ == ScreenId::Pause) {
          audioSynth_->startGameMusic();
          return;
        }
      }
      audioSynth_->stopMusic();
      return;
    case ScreenId::GameOver:
      audioSynth_->stopMusic();
      return;
  }
}

std::unique_ptr<Screen> App::createScreen(const ScreenId screenId) {
  switch (screenId) {
    case ScreenId::Title:
      return createTitleScreen();
    case ScreenId::Game:
      return createGameScreen();
    case ScreenId::Pause:
      return createPauseScreen();
    case ScreenId::Settings:
      return createSettingsScreen();
    case ScreenId::GameOver:
      return createGameOverScreen();
  }

  return createTitleScreen();
}

}  // namespace snakepp
