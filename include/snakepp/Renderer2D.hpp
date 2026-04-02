#pragma once

#include <SDL3/SDL.h>

#include <random>
#include <string_view>
#include <vector>

#include "snakepp/Types.hpp"

namespace snakepp {

enum class TextAlign {
  Left,
  Center,
  Right,
};

class Renderer2D {
 public:
  struct Palette {
    SDL_Color backgroundA{};
    SDL_Color backgroundB{};
    SDL_Color panelFill{};
    SDL_Color panelBorder{};
    SDL_Color grid{};
    SDL_Color snake{};
    SDL_Color snakeHead{};
    SDL_Color accent{};
    SDL_Color text{};
    SDL_Color textDim{};
    SDL_Color warning{};
  };

  struct BoardLayout {
    SDL_FRect frame{};
    SDL_FRect hud{};
    SDL_FRect board{};
    float cellSize{};
  };

  explicit Renderer2D(SDL_Renderer* renderer);

  void syncOutputSize();
  void update(float dt);
  void beginFrame(float timeSeconds, bool effectsEnabled);
  void endFrame(bool effectsEnabled);

  [[nodiscard]] BoardLayout createBoardLayout(int columns, int rows) const;
  [[nodiscard]] SDL_FPoint cellCenter(const BoardLayout& layout, GridPoint point) const;

  void triggerFlash(float intensity);
  void addShake(float amount);
  void emitBurst(float x, float y, SDL_Color color, int count, float sizeScale);

  void drawPanel(const SDL_FRect& rect, SDL_Color fill, SDL_Color border, float glowAlpha);
  void drawGrid(const BoardLayout& layout, int columns, int rows, bool effectsEnabled);
  void drawSnakeCell(const BoardLayout& layout, GridPoint point, bool isHead, float pulse);
  void drawFood(const BoardLayout& layout, GridPoint point, float timeSeconds);

  void drawText(std::string_view text,
                float x,
                float y,
                float scale,
                SDL_Color color,
                TextAlign align = TextAlign::Left);
  void drawCenteredText(std::string_view text,
                        float centerX,
                        float y,
                        float scale,
                        SDL_Color color);

  [[nodiscard]] int outputWidth() const noexcept;
  [[nodiscard]] int outputHeight() const noexcept;
  [[nodiscard]] const Palette& palette() const noexcept;

 private:
  struct Particle {
    SDL_FPoint position{};
    SDL_FPoint velocity{};
    float life{};
    float maxLife{};
    float size{};
    SDL_Color color{};
  };

  [[nodiscard]] SDL_FRect withCamera(const SDL_FRect& rect) const;
  [[nodiscard]] SDL_FPoint withCamera(const SDL_FPoint& point) const;
  void fillRect(const SDL_FRect& rect, SDL_Color color, SDL_BlendMode blendMode) const;
  void strokeRect(const SDL_FRect& rect, SDL_Color color, float thickness) const;
  void drawGlowRect(const SDL_FRect& rect, SDL_Color color, float intensity) const;
  void drawParticles() const;
  void drawScanlines() const;
  void drawVignette() const;
  void drawGlyph(char character, float x, float y, float scale, SDL_Color color) const;
  [[nodiscard]] float measureText(std::string_view text, float scale) const;

  SDL_Renderer* renderer_{};
  int outputWidth_{1280};
  int outputHeight_{720};
  Palette palette_{};
  float timeSeconds_{0.0f};
  float flashStrength_{0.0f};
  float shakeStrength_{0.0f};
  SDL_FPoint cameraOffset_{};
  mutable std::mt19937 random_{1337U};
  std::vector<Particle> particles_{};
};

}  // namespace snakepp
