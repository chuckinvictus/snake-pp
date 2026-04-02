#include "snakepp/Screens.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <memory>
#include <string>
#include <string_view>

#include "snakepp/App.hpp"
#include "snakepp/AudioSynth.hpp"
#include "snakepp/GameConfig.hpp"
#include "snakepp/GameState.hpp"
#include "snakepp/Renderer2D.hpp"

namespace snakepp {

namespace {

bool isKeyDown(const SDL_Event& event) {
  return event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat;
}

bool isConfirm(const SDL_Scancode scancode) {
  return scancode == SDL_SCANCODE_RETURN || scancode == SDL_SCANCODE_SPACE;
}

bool isBack(const SDL_Scancode scancode) {
  return scancode == SDL_SCANCODE_ESCAPE || scancode == SDL_SCANCODE_P;
}

bool isUp(const SDL_Scancode scancode) {
  return scancode == SDL_SCANCODE_UP || scancode == SDL_SCANCODE_W;
}

bool isDown(const SDL_Scancode scancode) {
  return scancode == SDL_SCANCODE_DOWN || scancode == SDL_SCANCODE_S;
}

bool isLeft(const SDL_Scancode scancode) {
  return scancode == SDL_SCANCODE_LEFT || scancode == SDL_SCANCODE_A;
}

bool isRight(const SDL_Scancode scancode) {
  return scancode == SDL_SCANCODE_RIGHT || scancode == SDL_SCANCODE_D;
}

void renderMenu(Renderer2D& renderer,
                const float centerX,
                const float startY,
                const std::initializer_list<std::string_view> labels,
                const int selectedIndex) {
  int index = 0;
  for (const std::string_view label : labels) {
    const bool selected = index == selectedIndex;
    const SDL_Color color = selected ? renderer.palette().accent : renderer.palette().text;
    const float scale = selected ? 4.2f : 3.4f;
    renderer.drawCenteredText(label, centerX, startY + (static_cast<float>(index) * 42.0f),
                              scale, color);
    ++index;
  }
}

void renderChevronEntry(Renderer2D& renderer,
                        const float centerX,
                        const float y,
                        const std::string_view label,
                        const bool selected,
                        const float labelScale,
                        const float chevronOffset,
                        const SDL_Color textColor,
                        const SDL_Color selectedTextColor,
                        const SDL_Color selectorColor) {
  renderer.drawCenteredText(label, centerX, y, labelScale,
                            selected ? selectedTextColor : textColor);

  if (!selected) {
    return;
  }

  renderer.drawText(">>", centerX - chevronOffset, y, labelScale, selectorColor,
                    TextAlign::Right);
  renderer.drawText("<<", centerX + chevronOffset, y, labelScale, selectorColor,
                    TextAlign::Left);
}

void renderGameScene(Renderer2D& renderer, App& app) {
  const GameState& state = app.gameState();
  const auto& palette = renderer.palette();
  auto layout = renderer.createBoardLayout(state.boardWidth(), state.boardHeight());
  layout.board.y += 10.0f;
  layout.hud.y -= 4.0f;

  renderer.drawGrid(layout, state.boardWidth(), state.boardHeight(), app.config().effectsEnabled);

  if (state.food().has_value()) {
    renderer.drawFood(layout, *state.food(), app.elapsedSeconds());
  }

  int index = 0;
  for (const GridPoint segment : state.snake()) {
    renderer.drawSnakeCell(layout, segment, index == 0,
                           (app.elapsedSeconds() * 6.0f) - (static_cast<float>(index) * 0.45f));
    ++index;
  }

  const float centerX = static_cast<float>(renderer.outputWidth()) * 0.5f;
  const float topLabelY = 28.0f;
  const float topValueY = 58.0f;
  const float leftX = 56.0f;
  const float rightX = static_cast<float>(renderer.outputWidth()) - 56.0f;

  renderer.drawText("SCORE", leftX, topLabelY, 2.4f, palette.textDim);
  renderer.drawText(std::to_string(state.score()), leftX, topValueY, 5.2f, palette.text);

  renderer.drawCenteredText("HIGH SCORE " + std::to_string(app.persistentData().highScore),
                            centerX, topLabelY + 4.0f, 2.5f, palette.accent);

  renderer.drawText(toString(app.config().difficulty), rightX, topLabelY, 2.6f, palette.accent,
                    TextAlign::Right);
  renderer.drawText("LENGTH " + std::to_string(state.snake().size()), rightX, topValueY, 2.8f,
                    palette.textDim, TextAlign::Right);

  renderer.drawCenteredText("P PAUSE", centerX,
                            static_cast<float>(renderer.outputHeight()) - 58.0f, 2.2f,
                            palette.textDim);
}

Difficulty cycleDifficulty(const Difficulty current, const int delta) {
  constexpr std::array<Difficulty, 3> values{Difficulty::Relaxed, Difficulty::Classic,
                                             Difficulty::Rush};

  auto iterator = std::find(values.begin(), values.end(), current);
  int index =
      iterator == values.end() ? 1 : static_cast<int>(std::distance(values.begin(), iterator));
  index = (index + delta + static_cast<int>(values.size())) % static_cast<int>(values.size());
  return values[static_cast<std::size_t>(index)];
}

class TitleScreen final : public Screen {
 public:
  void handleEvent(const SDL_Event& event, App& app) override {
    if (!isKeyDown(event)) {
      return;
    }

    const SDL_Scancode scancode = event.key.scancode;
    if (isUp(scancode)) {
      selected_ = (selected_ + 2) % 3;
      app.audio().playMenuMove();
    } else if (isDown(scancode)) {
      selected_ = (selected_ + 1) % 3;
      app.audio().playMenuMove();
    } else if (isConfirm(scancode)) {
      activate(app);
    } else if (scancode == SDL_SCANCODE_Q) {
      app.quit();
    } else if (scancode == SDL_SCANCODE_S) {
      app.requestSettings(ScreenId::Title);
    }
  }

  void update(float, App&) override {}

  void render(Renderer2D& renderer, App& app) override {
    const auto& palette = renderer.palette();
    const float centerX = static_cast<float>(renderer.outputWidth()) * 0.5f;
    const float titleY = 92.0f;
    const float menuY = 296.0f;
    const SDL_Color selectorColor{255, 118, 74, 255};

    renderer.drawCenteredText("HIGH SCORE " + std::to_string(app.persistentData().highScore),
                              centerX, 30.0f, 2.7f, palette.accent);

    renderer.drawCenteredText("SNAKE++", centerX + 6.0f, titleY + 6.0f, 10.2f,
                              {22, 78, 72, 210});
    renderer.drawCenteredText("SNAKE++", centerX, titleY, 10.2f, palette.text);

    const std::array<std::string_view, 3> titleItems{"START RUN", "SETTINGS", "QUIT"};
    for (std::size_t index = 0; index < titleItems.size(); ++index) {
      renderChevronEntry(renderer, centerX, menuY + (index * 60.0f), titleItems[index],
                         static_cast<int>(index) == selected_, 4.6f, 206.0f, palette.text,
                         palette.accent, selectorColor);
    }

    renderer.drawCenteredText(std::string(toString(app.config().difficulty)), centerX,
                              menuY + 202.0f, 2.5f, palette.textDim);

    auto accentLayout = renderer.createBoardLayout(26, 8);
    accentLayout.board.y += 214.0f;
    accentLayout.board.x -= 8.0f;

    const std::array<GridPoint, 15> attractSnake{
        GridPoint{3, 5},  GridPoint{4, 5},  GridPoint{5, 5},  GridPoint{6, 5},  GridPoint{7, 5},
        GridPoint{8, 4},  GridPoint{9, 4},  GridPoint{10, 4}, GridPoint{11, 4}, GridPoint{12, 5},
        GridPoint{13, 5}, GridPoint{14, 5}, GridPoint{15, 5}, GridPoint{16, 4}, GridPoint{17, 4},
    };

    for (std::size_t index = 0; index < attractSnake.size(); ++index) {
      renderer.drawSnakeCell(accentLayout, attractSnake[index], index == attractSnake.size() - 1,
                             (app.elapsedSeconds() * 4.2f) - (static_cast<float>(index) * 0.3f));
    }
    renderer.drawFood(accentLayout, {22, 4}, app.elapsedSeconds());

    if (std::fmod(app.elapsedSeconds(), 1.0f) < 0.55f) {
      renderer.drawCenteredText("PRESS START", centerX,
                                static_cast<float>(renderer.outputHeight()) - 92.0f, 3.4f,
                                palette.warning);
    }
  }

 private:
  void activate(App& app) const {
    switch (selected_) {
      case 0:
        app.startNewGame();
        break;
      case 1:
        app.requestSettings(ScreenId::Title);
        break;
      case 2:
        app.quit();
        break;
      default:
        break;
    }

    app.audio().playMenuSelect();
  }

  int selected_{0};
};

class GameScreen final : public Screen {
 public:
  void onEnter(App&) override {
    accumulator_ = 0.0f;
  }

  void handleEvent(const SDL_Event& event, App& app) override {
    if (!isKeyDown(event)) {
      return;
    }

    const SDL_Scancode scancode = event.key.scancode;
    if (isBack(scancode)) {
      app.requestPause();
      app.audio().playMenuMove();
      return;
    }

    if (isUp(scancode)) {
      (void)app.gameState().queueDirection(Direction::Up);
    } else if (isDown(scancode)) {
      (void)app.gameState().queueDirection(Direction::Down);
    } else if (isLeft(scancode)) {
      (void)app.gameState().queueDirection(Direction::Left);
    } else if (isRight(scancode)) {
      (void)app.gameState().queueDirection(Direction::Right);
    }
  }

  void update(const float dt, App& app) override {
    accumulator_ += dt;
    GameState& state = app.gameState();

    while (accumulator_ >= state.stepIntervalSeconds() && state.isAlive()) {
      accumulator_ -= state.stepIntervalSeconds();
      const GameState::StepResult result = state.step();
      const auto layout = app.renderer().createBoardLayout(state.boardWidth(), state.boardHeight());
      const SDL_FPoint center = app.renderer().cellCenter(layout, result.head);

      if (result.event == GameState::Event::AteFood) {
        app.audio().playFood();
        app.renderer().triggerFlash(0.32f);
        app.renderer().emitBurst(center.x, center.y, app.renderer().palette().accent, 18,
                                 layout.cellSize * 0.16f);
        app.syncHighScore(state.score());
      } else if (result.event == GameState::Event::HitWall ||
                 result.event == GameState::Event::HitSelf) {
        app.audio().playCrash();
        app.renderer().addShake(1.0f);
        app.renderer().triggerFlash(0.7f);
        app.renderer().emitBurst(center.x, center.y, app.renderer().palette().warning, 30,
                                 layout.cellSize * 0.20f);
        app.requestGameOver();
        break;
      } else if (result.event == GameState::Event::Victory) {
        app.audio().playMenuSelect();
        app.renderer().triggerFlash(0.45f);
        app.renderer().emitBurst(center.x, center.y, app.renderer().palette().snakeHead, 36,
                                 layout.cellSize * 0.20f);
        app.requestGameOver();
        break;
      }
    }
  }

  void render(Renderer2D& renderer, App& app) override {
    renderGameScene(renderer, app);
  }

 private:
  float accumulator_{0.0f};
};

class PauseScreen final : public Screen {
 public:
  void handleEvent(const SDL_Event& event, App& app) override {
    if (!isKeyDown(event)) {
      return;
    }

    const SDL_Scancode scancode = event.key.scancode;
    if (isUp(scancode)) {
      selected_ = (selected_ + 2) % 3;
      app.audio().playMenuMove();
    } else if (isDown(scancode)) {
      selected_ = (selected_ + 1) % 3;
      app.audio().playMenuMove();
    } else if (isConfirm(scancode)) {
      activate(app);
    } else if (isBack(scancode)) {
      app.audio().playMenuSelect();
      app.requestResumeGame();
    }
  }

  void update(float, App&) override {}

  void render(Renderer2D& renderer, App& app) override {
    const auto& palette = renderer.palette();
    const float centerX = static_cast<float>(renderer.outputWidth()) * 0.5f;
    const float titleY = 136.0f;
    const float menuY = 286.0f;
    const SDL_Color selectorColor{255, 118, 74, 255};

    renderGameScene(renderer, app);
    renderer.drawPanel({0.0f, 0.0f, static_cast<float>(renderer.outputWidth()),
                        static_cast<float>(renderer.outputHeight())},
                       {0, 0, 0, 120}, {0, 0, 0, 0}, 0.0f);

    renderer.drawCenteredText("PAUSED", centerX + 5.0f, titleY + 5.0f, 8.2f, {58, 34, 28, 220});
    renderer.drawCenteredText("PAUSED", centerX, titleY, 8.2f, palette.warning);
    renderer.drawCenteredText("SESSION HALTED", centerX, titleY + 92.0f, 2.8f, palette.textDim);

    const std::array<std::string_view, 3> pauseItems{"RESUME", "SETTINGS", "TITLE"};
    for (std::size_t index = 0; index < pauseItems.size(); ++index) {
      renderChevronEntry(renderer, centerX, menuY + (index * 68.0f), pauseItems[index],
                         static_cast<int>(index) == selected_, 4.9f, 186.0f, palette.text,
                         palette.accent, selectorColor);
    }

    renderer.drawCenteredText("ESC RESUMES IMMEDIATELY", centerX,
                              static_cast<float>(renderer.outputHeight()) - 88.0f, 2.6f,
                              palette.textDim);
  }

 private:
  void activate(App& app) const {
    app.audio().playMenuSelect();
    switch (selected_) {
      case 0:
        app.requestResumeGame();
        break;
      case 1:
        app.requestSettings(ScreenId::Pause);
        break;
      case 2:
        app.requestTitle();
        break;
      default:
        break;
    }
  }

  int selected_{0};
};

class SettingsScreen final : public Screen {
 public:
  void handleEvent(const SDL_Event& event, App& app) override {
    if (!isKeyDown(event)) {
      return;
    }

    const SDL_Scancode scancode = event.key.scancode;
    if (isUp(scancode)) {
      selected_ = (selected_ + 4) % 5;
      app.audio().playMenuMove();
    } else if (isDown(scancode)) {
      selected_ = (selected_ + 1) % 5;
      app.audio().playMenuMove();
    } else if (isLeft(scancode)) {
      adjust(app, -1);
    } else if (isRight(scancode) || isConfirm(scancode)) {
      adjust(app, 1);
    } else if (isBack(scancode)) {
      app.audio().playMenuSelect();
      app.returnFromSettings();
    }
  }

  void update(float, App&) override {}

  void render(Renderer2D& renderer, App& app) override {
    const auto& palette = renderer.palette();
    const float centerX = static_cast<float>(renderer.outputWidth()) * 0.5f;
    const float titleY = 86.0f;
    const float listY = 232.0f;
    const SDL_Color selectorColor{255, 118, 74, 255};

    renderer.drawCenteredText("SETTINGS", centerX + 5.0f, titleY + 5.0f, 8.1f,
                              {22, 78, 72, 210});
    renderer.drawCenteredText("SETTINGS", centerX, titleY, 8.1f, palette.text);
    renderer.drawCenteredText("SYSTEM SETUP", centerX, titleY + 82.0f, 2.6f, palette.textDim);

    const auto& data = app.persistentData();
    const std::array<std::pair<std::string, std::string>, 5> lines{
        std::pair<std::string, std::string>{"DIFFICULTY", std::string(toString(data.difficulty))},
        std::pair<std::string, std::string>{"AUDIO", data.audioEnabled ? "ON" : "OFF"},
        std::pair<std::string, std::string>{"EFFECTS", data.effectsEnabled ? "ON" : "OFF"},
        std::pair<std::string, std::string>{"FULLSCREEN", data.fullscreen ? "ON" : "OFF"},
        std::pair<std::string, std::string>{"BACK", ""},
    };

    for (std::size_t index = 0; index < lines.size(); ++index) {
      const bool selected = static_cast<int>(index) == selected_;
      const float rowY = listY + (index * 58.0f);
      const float labelScale = selected ? 4.2f : 3.6f;

      renderer.drawText(lines[index].first, centerX - 330.0f, rowY, labelScale,
                        selected ? palette.accent : palette.text);
      if (!lines[index].second.empty()) {
        renderer.drawText(lines[index].second, centerX + 330.0f, rowY, labelScale,
                          selected ? palette.text : palette.textDim, TextAlign::Right);
      }

      if (selected) {
        renderer.drawText(">>", centerX - 430.0f, rowY, labelScale, selectorColor,
                          TextAlign::Right);
        renderer.drawText("<<", centerX + 430.0f, rowY, labelScale, selectorColor,
                          TextAlign::Left);
      }
    }

    auto accentLayout = renderer.createBoardLayout(24, 8);
    accentLayout.board.y += 260.0f;
    accentLayout.board.x += 8.0f;

    const std::array<GridPoint, 13> accentSnake{
        GridPoint{4, 4},  GridPoint{5, 4},  GridPoint{6, 4},  GridPoint{7, 5},  GridPoint{8, 5},
        GridPoint{9, 5},  GridPoint{10, 5}, GridPoint{11, 4}, GridPoint{12, 4}, GridPoint{13, 4},
        GridPoint{14, 4}, GridPoint{15, 5}, GridPoint{16, 5},
    };

    for (std::size_t index = 0; index < accentSnake.size(); ++index) {
      renderer.drawSnakeCell(accentLayout, accentSnake[index], index == accentSnake.size() - 1,
                             (app.elapsedSeconds() * 3.7f) - (static_cast<float>(index) * 0.25f));
    }
    renderer.drawFood(accentLayout, {19, 5}, app.elapsedSeconds());

  }

 private:
  void adjust(App& app, const int delta) const {
    auto& data = app.persistentData();

    switch (selected_) {
      case 0:
        data.difficulty = cycleDifficulty(data.difficulty, delta);
        break;
      case 1:
        data.audioEnabled = !data.audioEnabled;
        break;
      case 2:
        data.effectsEnabled = !data.effectsEnabled;
        break;
      case 3:
        data.fullscreen = !data.fullscreen;
        break;
      case 4:
        app.audio().playMenuSelect();
        app.returnFromSettings();
        return;
      default:
        return;
    }

    app.applyPersistentSettings();
    app.savePersistentData();
    app.audio().playMenuMove();
  }

  int selected_{0};
};

class GameOverScreen final : public Screen {
 public:
  void handleEvent(const SDL_Event& event, App& app) override {
    if (!isKeyDown(event)) {
      return;
    }

    const SDL_Scancode scancode = event.key.scancode;
    if (isUp(scancode)) {
      selected_ = (selected_ + 2) % 3;
      app.audio().playMenuMove();
    } else if (isDown(scancode)) {
      selected_ = (selected_ + 1) % 3;
      app.audio().playMenuMove();
    } else if (isConfirm(scancode)) {
      activate(app);
    } else if (scancode == SDL_SCANCODE_T) {
      app.requestTitle();
    }
  }

  void update(float, App&) override {}

  void render(Renderer2D& renderer, App& app) override {
    const auto& palette = renderer.palette();
    const float centerX = static_cast<float>(renderer.outputWidth()) * 0.5f;
    const float titleY = 118.0f;
    const float statsY = 244.0f;
    const float menuY = 376.0f;
    const SDL_Color selectorColor{255, 118, 74, 255};

    renderGameScene(renderer, app);
    renderer.drawPanel({0.0f, 0.0f, static_cast<float>(renderer.outputWidth()),
                        static_cast<float>(renderer.outputHeight())},
                       {0, 0, 0, 148}, {0, 0, 0, 0}, 0.0f);

    const bool won = app.gameState().hasWon();
    renderer.drawCenteredText(won ? "GRID CLEARED" : "GAME OVER", centerX + 5.0f, titleY + 5.0f,
                              8.0f, won ? SDL_Color{40, 88, 70, 220} : SDL_Color{58, 34, 28, 220});
    renderer.drawCenteredText(won ? "GRID CLEARED" : "GAME OVER", centerX, titleY, 8.0f,
                              won ? palette.snakeHead : palette.warning);

    renderer.drawCenteredText(std::string("FINAL SCORE ") +
                                  std::to_string(app.gameState().score()),
                              centerX, statsY, 4.0f, palette.text);
    renderer.drawCenteredText(std::string("HIGH SCORE ") +
                                  std::to_string(app.persistentData().highScore),
                              centerX, statsY + 54.0f, 3.1f, palette.accent);

    const std::array<std::string_view, 3> gameOverItems{"PLAY AGAIN", "SETTINGS", "TITLE"};
    for (std::size_t index = 0; index < gameOverItems.size(); ++index) {
      renderChevronEntry(renderer, centerX, menuY + (index * 68.0f), gameOverItems[index],
                         static_cast<int>(index) == selected_, 4.7f, 216.0f, palette.text,
                         palette.accent, selectorColor);
    }
  }

 private:
  void activate(App& app) const {
    app.audio().playMenuSelect();
    switch (selected_) {
      case 0:
        app.startNewGame();
        break;
      case 1:
        app.requestSettings(ScreenId::GameOver);
        break;
      case 2:
        app.requestTitle();
        break;
      default:
        break;
    }
  }

  int selected_{0};
};

}  // namespace

std::unique_ptr<Screen> createTitleScreen() {
  return std::make_unique<TitleScreen>();
}

std::unique_ptr<Screen> createGameScreen() {
  return std::make_unique<GameScreen>();
}

std::unique_ptr<Screen> createPauseScreen() {
  return std::make_unique<PauseScreen>();
}

std::unique_ptr<Screen> createSettingsScreen() {
  return std::make_unique<SettingsScreen>();
}

std::unique_ptr<Screen> createGameOverScreen() {
  return std::make_unique<GameOverScreen>();
}

}  // namespace snakepp
