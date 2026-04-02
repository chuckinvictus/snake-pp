#include "snakepp/Renderer2D.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdint>

namespace snakepp {

namespace {

using Glyph = std::array<std::uint8_t, 7>;

constexpr Glyph makeGlyph(const std::uint8_t a,
                          const std::uint8_t b,
                          const std::uint8_t c,
                          const std::uint8_t d,
                          const std::uint8_t e,
                          const std::uint8_t f,
                          const std::uint8_t g) {
  return {a, b, c, d, e, f, g};
}

const Glyph& glyphFor(const char character) {
  static const Glyph space = makeGlyph(0b00000, 0b00000, 0b00000, 0b00000, 0b00000, 0b00000,
                                       0b00000);
  static const Glyph plus = makeGlyph(0b00100, 0b00100, 0b11111, 0b00100, 0b00100, 0b00000,
                                      0b00000);
  static const Glyph minus = makeGlyph(0b00000, 0b00000, 0b11111, 0b00000, 0b00000, 0b00000,
                                       0b00000);
  static const Glyph less = makeGlyph(0b00010, 0b00100, 0b01000, 0b10000, 0b01000, 0b00100,
                                      0b00010);
  static const Glyph greater = makeGlyph(0b01000, 0b00100, 0b00010, 0b00001, 0b00010, 0b00100,
                                         0b01000);
  static const Glyph colon = makeGlyph(0b00000, 0b00100, 0b00000, 0b00000, 0b00100, 0b00000,
                                       0b00000);
  static const Glyph dot = makeGlyph(0b00000, 0b00000, 0b00000, 0b00000, 0b00000, 0b00110,
                                     0b00110);
  static const Glyph slash = makeGlyph(0b00001, 0b00010, 0b00100, 0b01000, 0b10000, 0b00000,
                                       0b00000);
  static const Glyph zero = makeGlyph(0b01110, 0b10001, 0b10011, 0b10101, 0b11001, 0b10001,
                                      0b01110);
  static const Glyph one = makeGlyph(0b00100, 0b01100, 0b00100, 0b00100, 0b00100, 0b00100,
                                     0b01110);
  static const Glyph two = makeGlyph(0b01110, 0b10001, 0b00001, 0b00010, 0b00100, 0b01000,
                                     0b11111);
  static const Glyph three = makeGlyph(0b11110, 0b00001, 0b00001, 0b01110, 0b00001, 0b00001,
                                       0b11110);
  static const Glyph four = makeGlyph(0b00010, 0b00110, 0b01010, 0b10010, 0b11111, 0b00010,
                                      0b00010);
  static const Glyph five = makeGlyph(0b11111, 0b10000, 0b10000, 0b11110, 0b00001, 0b00001,
                                      0b11110);
  static const Glyph six = makeGlyph(0b00110, 0b01000, 0b10000, 0b11110, 0b10001, 0b10001,
                                     0b01110);
  static const Glyph seven = makeGlyph(0b11111, 0b00001, 0b00010, 0b00100, 0b01000, 0b01000,
                                       0b01000);
  static const Glyph eight = makeGlyph(0b01110, 0b10001, 0b10001, 0b01110, 0b10001, 0b10001,
                                       0b01110);
  static const Glyph nine = makeGlyph(0b01110, 0b10001, 0b10001, 0b01111, 0b00001, 0b00010,
                                      0b11100);
  static const Glyph A = makeGlyph(0b01110, 0b10001, 0b10001, 0b11111, 0b10001, 0b10001,
                                   0b10001);
  static const Glyph B = makeGlyph(0b11110, 0b10001, 0b10001, 0b11110, 0b10001, 0b10001,
                                   0b11110);
  static const Glyph C = makeGlyph(0b01110, 0b10001, 0b10000, 0b10000, 0b10000, 0b10001,
                                   0b01110);
  static const Glyph D = makeGlyph(0b11100, 0b10010, 0b10001, 0b10001, 0b10001, 0b10010,
                                   0b11100);
  static const Glyph E = makeGlyph(0b11111, 0b10000, 0b10000, 0b11110, 0b10000, 0b10000,
                                   0b11111);
  static const Glyph F = makeGlyph(0b11111, 0b10000, 0b10000, 0b11110, 0b10000, 0b10000,
                                   0b10000);
  static const Glyph G = makeGlyph(0b01110, 0b10001, 0b10000, 0b10000, 0b10011, 0b10001,
                                   0b01110);
  static const Glyph H = makeGlyph(0b10001, 0b10001, 0b10001, 0b11111, 0b10001, 0b10001,
                                   0b10001);
  static const Glyph I = makeGlyph(0b01110, 0b00100, 0b00100, 0b00100, 0b00100, 0b00100,
                                   0b01110);
  static const Glyph J = makeGlyph(0b00111, 0b00010, 0b00010, 0b00010, 0b00010, 0b10010,
                                   0b01100);
  static const Glyph K = makeGlyph(0b10001, 0b10010, 0b10100, 0b11000, 0b10100, 0b10010,
                                   0b10001);
  static const Glyph L = makeGlyph(0b10000, 0b10000, 0b10000, 0b10000, 0b10000, 0b10000,
                                   0b11111);
  static const Glyph M = makeGlyph(0b10001, 0b11011, 0b10101, 0b10101, 0b10001, 0b10001,
                                   0b10001);
  static const Glyph N = makeGlyph(0b10001, 0b11001, 0b10101, 0b10011, 0b10001, 0b10001,
                                   0b10001);
  static const Glyph O = makeGlyph(0b01110, 0b10001, 0b10001, 0b10001, 0b10001, 0b10001,
                                   0b01110);
  static const Glyph P = makeGlyph(0b11110, 0b10001, 0b10001, 0b11110, 0b10000, 0b10000,
                                   0b10000);
  static const Glyph Q = makeGlyph(0b01110, 0b10001, 0b10001, 0b10001, 0b10101, 0b10010,
                                   0b01101);
  static const Glyph R = makeGlyph(0b11110, 0b10001, 0b10001, 0b11110, 0b10100, 0b10010,
                                   0b10001);
  static const Glyph S = makeGlyph(0b01111, 0b10000, 0b10000, 0b01110, 0b00001, 0b00001,
                                   0b11110);
  static const Glyph T = makeGlyph(0b11111, 0b00100, 0b00100, 0b00100, 0b00100, 0b00100,
                                   0b00100);
  static const Glyph U = makeGlyph(0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b10001,
                                   0b01110);
  static const Glyph V = makeGlyph(0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b01010,
                                   0b00100);
  static const Glyph W = makeGlyph(0b10001, 0b10001, 0b10001, 0b10101, 0b10101, 0b10101,
                                   0b01010);
  static const Glyph X = makeGlyph(0b10001, 0b10001, 0b01010, 0b00100, 0b01010, 0b10001,
                                   0b10001);
  static const Glyph Y = makeGlyph(0b10001, 0b10001, 0b01010, 0b00100, 0b00100, 0b00100,
                                   0b00100);
  static const Glyph Z = makeGlyph(0b11111, 0b00001, 0b00010, 0b00100, 0b01000, 0b10000,
                                   0b11111);

  switch (character) {
    case '0':
      return zero;
    case '1':
      return one;
    case '2':
      return two;
    case '3':
      return three;
    case '4':
      return four;
    case '5':
      return five;
    case '6':
      return six;
    case '7':
      return seven;
    case '8':
      return eight;
    case '9':
      return nine;
    case 'A':
      return A;
    case 'B':
      return B;
    case 'C':
      return C;
    case 'D':
      return D;
    case 'E':
      return E;
    case 'F':
      return F;
    case 'G':
      return G;
    case 'H':
      return H;
    case 'I':
      return I;
    case 'J':
      return J;
    case 'K':
      return K;
    case 'L':
      return L;
    case 'M':
      return M;
    case 'N':
      return N;
    case 'O':
      return O;
    case 'P':
      return P;
    case 'Q':
      return Q;
    case 'R':
      return R;
    case 'S':
      return S;
    case 'T':
      return T;
    case 'U':
      return U;
    case 'V':
      return V;
    case 'W':
      return W;
    case 'X':
      return X;
    case 'Y':
      return Y;
    case 'Z':
      return Z;
    case '+':
      return plus;
    case '-':
      return minus;
    case '<':
      return less;
    case '>':
      return greater;
    case ':':
      return colon;
    case '.':
      return dot;
    case '/':
      return slash;
    case ' ':
      return space;
    default:
      return space;
  }
}

SDL_Color withAlpha(SDL_Color color, const float alphaMultiplier) {
  color.a = static_cast<std::uint8_t>(
      std::clamp(alphaMultiplier, 0.0f, 1.0f) * static_cast<float>(color.a));
  return color;
}

}  // namespace

Renderer2D::Renderer2D(SDL_Renderer* renderer) : renderer_(renderer) {
  palette_.backgroundA = {6, 14, 20, 255};
  palette_.backgroundB = {14, 29, 37, 255};
  palette_.panelFill = {9, 22, 29, 210};
  palette_.panelBorder = {57, 163, 147, 255};
  palette_.grid = {27, 93, 84, 120};
  palette_.snake = {86, 246, 199, 255};
  palette_.snakeHead = {220, 255, 230, 255};
  palette_.accent = {255, 164, 61, 255};
  palette_.text = {214, 255, 240, 255};
  palette_.textDim = {118, 181, 172, 255};
  palette_.warning = {255, 95, 95, 255};
}

void Renderer2D::syncOutputSize() {
  int width = outputWidth_;
  int height = outputHeight_;
  if (SDL_GetRenderOutputSize(renderer_, &width, &height)) {
    outputWidth_ = width;
    outputHeight_ = height;
  }
}

void Renderer2D::update(const float dt) {
  flashStrength_ = std::max(0.0f, flashStrength_ - (dt * 1.85f));
  shakeStrength_ = std::max(0.0f, shakeStrength_ - (dt * 2.4f));

  if (shakeStrength_ > 0.0f) {
    std::uniform_real_distribution<float> distribution(-1.0f, 1.0f);
    cameraOffset_.x = distribution(random_) * 8.0f * shakeStrength_;
    cameraOffset_.y = distribution(random_) * 5.0f * shakeStrength_;
  } else {
    cameraOffset_ = {0.0f, 0.0f};
  }

  for (auto& particle : particles_) {
    particle.life -= dt;
    particle.position.x += particle.velocity.x * dt;
    particle.position.y += particle.velocity.y * dt;
  }

  particles_.erase(
      std::remove_if(particles_.begin(), particles_.end(),
                     [](const Particle& particle) { return particle.life <= 0.0f; }),
      particles_.end());
}

void Renderer2D::beginFrame(const float timeSeconds, const bool effectsEnabled) {
  timeSeconds_ = timeSeconds;
  syncOutputSize();

  const float flicker = effectsEnabled ? (0.96f + (0.04f * std::sin(timeSeconds_ * 7.5f))) : 1.0f;
  SDL_SetRenderDrawBlendMode(renderer_, SDL_BLENDMODE_BLEND);
  SDL_SetRenderDrawColor(renderer_,
                         static_cast<std::uint8_t>(palette_.backgroundA.r * flicker),
                         static_cast<std::uint8_t>(palette_.backgroundA.g * flicker),
                         static_cast<std::uint8_t>(palette_.backgroundA.b * flicker), 255);
  SDL_RenderClear(renderer_);

  const int stripeCount = 16;
  for (int stripe = 0; stripe < stripeCount; ++stripe) {
    const float ratio = static_cast<float>(stripe) / static_cast<float>(stripeCount - 1);
    const SDL_FRect band{0.0f,
                         ratio * static_cast<float>(outputHeight_),
                         static_cast<float>(outputWidth_),
                         (static_cast<float>(outputHeight_) / static_cast<float>(stripeCount)) +
                             3.0f};
    SDL_Color color = palette_.backgroundB;
    color.a = static_cast<std::uint8_t>(24 + (ratio * 26.0f));
    fillRect(band, color, SDL_BLENDMODE_BLEND);
  }

  if (flashStrength_ > 0.0f) {
    SDL_Color flash = palette_.accent;
    flash.a = static_cast<std::uint8_t>(flashStrength_ * 120.0f);
    fillRect({0.0f, 0.0f, static_cast<float>(outputWidth_), static_cast<float>(outputHeight_)},
             flash, SDL_BLENDMODE_ADD);
  }
}

void Renderer2D::endFrame(const bool effectsEnabled) {
  drawParticles();

  if (effectsEnabled) {
    drawScanlines();
    drawVignette();
  }

  SDL_RenderPresent(renderer_);
}

Renderer2D::BoardLayout Renderer2D::createBoardLayout(const int columns, const int rows) const {
  const float outerMargin = 34.0f;
  const float hudHeight = 126.0f;
  const float frameWidth = static_cast<float>(outputWidth_) - (outerMargin * 2.0f);
  const float frameHeight = static_cast<float>(outputHeight_) - (outerMargin * 2.0f);
  const SDL_FRect frame{outerMargin, outerMargin, frameWidth, frameHeight};

  const float usableWidth = frame.w - 72.0f;
  const float usableHeight = frame.h - hudHeight - 60.0f;
  const float cellByWidth = usableWidth / static_cast<float>(columns);
  const float cellByHeight = usableHeight / static_cast<float>(rows);
  const float cellSize = std::max(14.0f, std::floor(std::min(cellByWidth, cellByHeight)));
  const float boardWidth = cellSize * static_cast<float>(columns);
  const float boardHeight = cellSize * static_cast<float>(rows);

  BoardLayout layout{};
  layout.frame = frame;
  layout.hud = {frame.x + 24.0f, frame.y + 20.0f, frame.w - 48.0f, hudHeight - 20.0f};
  layout.board = {frame.x + ((frame.w - boardWidth) * 0.5f),
                  frame.y + hudHeight,
                  boardWidth,
                  boardHeight};
  layout.cellSize = cellSize;
  return layout;
}

SDL_FPoint Renderer2D::cellCenter(const BoardLayout& layout, const GridPoint point) const {
  return {layout.board.x + ((static_cast<float>(point.x) + 0.5f) * layout.cellSize),
          layout.board.y + ((static_cast<float>(point.y) + 0.5f) * layout.cellSize)};
}

void Renderer2D::triggerFlash(const float intensity) {
  flashStrength_ = std::max(flashStrength_, intensity);
}

void Renderer2D::addShake(const float amount) {
  shakeStrength_ = std::max(shakeStrength_, amount);
}

void Renderer2D::emitBurst(const float x,
                           const float y,
                           const SDL_Color color,
                           const int count,
                           const float sizeScale) {
  std::uniform_real_distribution<float> direction(-1.0f, 1.0f);
  std::uniform_real_distribution<float> speed(55.0f, 170.0f);
  std::uniform_real_distribution<float> lifetime(0.18f, 0.55f);
  std::uniform_real_distribution<float> size(sizeScale * 0.7f, sizeScale * 1.4f);

  for (int index = 0; index < count; ++index) {
    SDL_FPoint velocity{direction(random_), direction(random_)};
    const float magnitude = std::max(0.15f,
                                     std::sqrt((velocity.x * velocity.x) +
                                               (velocity.y * velocity.y)));
    velocity.x = (velocity.x / magnitude) * speed(random_);
    velocity.y = (velocity.y / magnitude) * speed(random_);

    particles_.push_back(
        Particle{{x, y}, velocity, lifetime(random_), lifetime(random_), size(random_), color});
  }
}

void Renderer2D::drawPanel(const SDL_FRect& rect,
                           const SDL_Color fill,
                           const SDL_Color border,
                           const float glowAlpha) {
  if (glowAlpha > 0.0f) {
    drawGlowRect(rect, withAlpha(border, glowAlpha), glowAlpha);
  }

  fillRect(rect, fill, SDL_BLENDMODE_BLEND);
  strokeRect(rect, border, 2.0f);
}

void Renderer2D::drawGrid(const BoardLayout& layout,
                          const int columns,
                          const int rows,
                          const bool effectsEnabled) {
  fillRect(layout.board, withAlpha(palette_.panelFill, 0.78f), SDL_BLENDMODE_BLEND);

  const float bandAlpha = effectsEnabled ? 0.08f : 0.0f;
  for (int row = 0; row < rows; ++row) {
    for (int column = 0; column < columns; ++column) {
      if (((row + column) % 2) == 0) {
        const SDL_FRect cell{layout.board.x + (static_cast<float>(column) * layout.cellSize),
                             layout.board.y + (static_cast<float>(row) * layout.cellSize),
                             layout.cellSize, layout.cellSize};
        fillRect(cell, withAlpha(palette_.grid, bandAlpha), SDL_BLENDMODE_BLEND);
      }
    }
  }

  for (int column = 0; column <= columns; ++column) {
    const SDL_FRect line{layout.board.x + (static_cast<float>(column) * layout.cellSize), layout.board.y,
                         1.0f, layout.board.h};
    fillRect(line, palette_.grid, SDL_BLENDMODE_BLEND);
  }

  for (int row = 0; row <= rows; ++row) {
    const SDL_FRect line{layout.board.x, layout.board.y + (static_cast<float>(row) * layout.cellSize),
                         layout.board.w, 1.0f};
    fillRect(line, palette_.grid, SDL_BLENDMODE_BLEND);
  }

  strokeRect(layout.board, withAlpha(palette_.panelBorder, 0.9f), 2.0f);
}

void Renderer2D::drawSnakeCell(const BoardLayout& layout,
                               const GridPoint point,
                               const bool isHead,
                               const float pulse) {
  const float padding = layout.cellSize * 0.13f;
  SDL_FRect rect{layout.board.x + (static_cast<float>(point.x) * layout.cellSize) + padding,
                 layout.board.y + (static_cast<float>(point.y) * layout.cellSize) + padding,
                 layout.cellSize - (padding * 2.0f),
                 layout.cellSize - (padding * 2.0f)};

  const float glow = 0.18f + (0.09f * (0.5f + (0.5f * std::sin(pulse))));
  drawGlowRect(rect, isHead ? palette_.snakeHead : palette_.snake, 0.65f + glow);
  fillRect(rect, isHead ? palette_.snakeHead : palette_.snake, SDL_BLENDMODE_BLEND);

  rect.x += 3.0f;
  rect.y += 3.0f;
  rect.w -= 6.0f;
  rect.h -= 6.0f;
  fillRect(rect, isHead ? withAlpha(palette_.snake, 0.88f) : withAlpha(palette_.backgroundB, 0.25f),
           SDL_BLENDMODE_BLEND);
}

void Renderer2D::drawFood(const BoardLayout& layout,
                          const GridPoint point,
                          const float timeSeconds) {
  const float centerPulse = 0.72f + (0.28f * (0.5f + (0.5f * std::sin(timeSeconds * 5.0f))));
  const SDL_FPoint center = cellCenter(layout, point);
  SDL_FRect outer{center.x - (layout.cellSize * 0.30f), center.y - (layout.cellSize * 0.30f),
                  layout.cellSize * 0.60f, layout.cellSize * 0.60f};
  SDL_FRect inner{center.x - (layout.cellSize * 0.16f * centerPulse),
                  center.y - (layout.cellSize * 0.16f * centerPulse),
                  layout.cellSize * 0.32f * centerPulse,
                  layout.cellSize * 0.32f * centerPulse};

  drawGlowRect(outer, palette_.accent, 0.85f);
  fillRect(outer, withAlpha(palette_.accent, 0.65f), SDL_BLENDMODE_ADD);
  fillRect(inner, palette_.accent, SDL_BLENDMODE_BLEND);
}

void Renderer2D::drawText(std::string_view text,
                          const float x,
                          const float y,
                          const float scale,
                          const SDL_Color color,
                          const TextAlign align) {
  float startX = x;
  const float width = measureText(text, scale);
  if (align == TextAlign::Center) {
    startX -= width * 0.5f;
  } else if (align == TextAlign::Right) {
    startX -= width;
  }

  float cursorX = startX;
  for (char character : text) {
    const char uppercase = static_cast<char>(std::toupper(static_cast<unsigned char>(character)));
    drawGlyph(uppercase, cursorX + 2.0f, y + 2.0f, scale, {0, 0, 0, 120});
    drawGlyph(uppercase, cursorX, y, scale, color);
    cursorX += 6.0f * scale;
  }
}

void Renderer2D::drawCenteredText(std::string_view text,
                                  const float centerX,
                                  const float y,
                                  const float scale,
                                  const SDL_Color color) {
  drawText(text, centerX, y, scale, color, TextAlign::Center);
}

int Renderer2D::outputWidth() const noexcept {
  return outputWidth_;
}

int Renderer2D::outputHeight() const noexcept {
  return outputHeight_;
}

const Renderer2D::Palette& Renderer2D::palette() const noexcept {
  return palette_;
}

SDL_FRect Renderer2D::withCamera(const SDL_FRect& rect) const {
  SDL_FRect moved = rect;
  moved.x += cameraOffset_.x;
  moved.y += cameraOffset_.y;
  return moved;
}

SDL_FPoint Renderer2D::withCamera(const SDL_FPoint& point) const {
  return {point.x + cameraOffset_.x, point.y + cameraOffset_.y};
}

void Renderer2D::fillRect(const SDL_FRect& rect,
                          const SDL_Color color,
                          const SDL_BlendMode blendMode) const {
  const SDL_FRect shifted = withCamera(rect);
  SDL_SetRenderDrawBlendMode(renderer_, blendMode);
  SDL_SetRenderDrawColor(renderer_, color.r, color.g, color.b, color.a);
  SDL_RenderFillRect(renderer_, &shifted);
}

void Renderer2D::strokeRect(const SDL_FRect& rect,
                            const SDL_Color color,
                            const float thickness) const {
  fillRect({rect.x, rect.y, rect.w, thickness}, color, SDL_BLENDMODE_BLEND);
  fillRect({rect.x, rect.y + rect.h - thickness, rect.w, thickness}, color,
           SDL_BLENDMODE_BLEND);
  fillRect({rect.x, rect.y, thickness, rect.h}, color, SDL_BLENDMODE_BLEND);
  fillRect({rect.x + rect.w - thickness, rect.y, thickness, rect.h}, color,
           SDL_BLENDMODE_BLEND);
}

void Renderer2D::drawGlowRect(const SDL_FRect& rect,
                              const SDL_Color color,
                              const float intensity) const {
  for (int layer = 0; layer < 3; ++layer) {
    const float expand = static_cast<float>(layer + 1) * 4.0f;
    SDL_FRect glow{rect.x - expand, rect.y - expand, rect.w + (expand * 2.0f),
                   rect.h + (expand * 2.0f)};
    SDL_Color glowColor = color;
    glowColor.a = static_cast<std::uint8_t>((0.22f / static_cast<float>(layer + 1)) *
                                            intensity * 255.0f);
    fillRect(glow, glowColor, SDL_BLENDMODE_ADD);
  }
}

void Renderer2D::drawParticles() const {
  for (const Particle& particle : particles_) {
    const float ratio = particle.life / particle.maxLife;
    SDL_Color color = particle.color;
    color.a = static_cast<std::uint8_t>(ratio * 180.0f);
    const SDL_FPoint shifted = withCamera(particle.position);
    const SDL_FRect rect{shifted.x - (particle.size * 0.5f), shifted.y - (particle.size * 0.5f),
                         particle.size, particle.size};
    fillRect(rect, color, SDL_BLENDMODE_ADD);
  }
}

void Renderer2D::drawScanlines() const {
  for (int y = 0; y < outputHeight_; y += 4) {
    fillRect({0.0f, static_cast<float>(y), static_cast<float>(outputWidth_), 1.0f},
             {0, 0, 0, 32}, SDL_BLENDMODE_BLEND);
  }
}

void Renderer2D::drawVignette() const {
  constexpr float thickness = 28.0f;
  fillRect({0.0f, 0.0f, static_cast<float>(outputWidth_), thickness}, {0, 0, 0, 80},
           SDL_BLENDMODE_BLEND);
  fillRect({0.0f, static_cast<float>(outputHeight_) - thickness,
            static_cast<float>(outputWidth_), thickness},
           {0, 0, 0, 80}, SDL_BLENDMODE_BLEND);
  fillRect({0.0f, 0.0f, thickness, static_cast<float>(outputHeight_)}, {0, 0, 0, 70},
           SDL_BLENDMODE_BLEND);
  fillRect({static_cast<float>(outputWidth_) - thickness, 0.0f, thickness,
            static_cast<float>(outputHeight_)},
           {0, 0, 0, 70}, SDL_BLENDMODE_BLEND);
}

void Renderer2D::drawGlyph(const char character,
                           const float x,
                           const float y,
                           const float scale,
                           const SDL_Color color) const {
  const Glyph& glyph = glyphFor(character);
  for (int row = 0; row < 7; ++row) {
    for (int column = 0; column < 5; ++column) {
      if ((glyph[static_cast<std::size_t>(row)] & (1U << (4 - column))) == 0U) {
        continue;
      }

      SDL_FRect pixel{x + (static_cast<float>(column) * scale),
                      y + (static_cast<float>(row) * scale), scale, scale};
      fillRect(pixel, color, SDL_BLENDMODE_BLEND);
    }
  }
}

float Renderer2D::measureText(std::string_view text, const float scale) const {
  if (text.empty()) {
    return 0.0f;
  }

  return (static_cast<float>(text.size()) * 6.0f * scale) - scale;
}

}  // namespace snakepp
