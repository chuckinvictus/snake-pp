#pragma once

#include <SDL3/SDL.h>

namespace snakepp {

class App;
class Renderer2D;

enum class ScreenId {
  Title,
  Game,
  Pause,
  Settings,
  GameOver,
};

class Screen {
 public:
  virtual ~Screen() = default;

  virtual void onEnter(App&) {}
  virtual void onExit(App&) {}
  virtual void handleEvent(const SDL_Event& event, App& app) = 0;
  virtual void update(float dt, App& app) = 0;
  virtual void render(Renderer2D& renderer, App& app) = 0;
};

}  // namespace snakepp
