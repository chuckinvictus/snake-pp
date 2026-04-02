#pragma once

#include <SDL3/SDL.h>

#include <cstddef>
#include <mutex>
#include <vector>

namespace snakepp {

class AudioSynth {
 public:
  AudioSynth() = default;
  ~AudioSynth();

  [[nodiscard]] bool initialize();
  void setMuted(bool muted) noexcept;
  [[nodiscard]] bool isAvailable() const noexcept;
  void startTitleMusic();
  void startGameMusic();
  void stopMusic();

  void playMenuMove();
 void playMenuSelect();
  void playStart();
  void playFood();
  void playCrash();

 public:
  enum class MusicMode {
    None,
    Title,
    Game,
  };

  enum class Waveform {
    Sine,
    Square,
    Pulse25,
    Triangle,
  };

  struct Voice {
    float startFrequency{};
    float endFrequency{};
    float durationSeconds{};
    float volume{};
    float elapsedSeconds{};
    float phase{};
    Waveform waveform{Waveform::Square};
  };

  struct MusicStep {
    float leadFrequencyA{};
    float leadFrequencyB{};
    float bassFrequency{};
    float durationSeconds{};
  };

  struct LoopMusicState {
    std::size_t stepIndex{0};
    float stepElapsedSeconds{0.0f};
    float leadPhaseA{0.0f};
    float leadPhaseB{0.0f};
    float bassPhase{0.0f};
  };

 private:
  static void SDLCALL streamCallback(void* userdata,
                                     SDL_AudioStream* stream,
                                     int additionalAmount,
                                     int totalAmount);
  void renderStream(int additionalAmount);
  void queueTone(float startFrequency,
                 float endFrequency,
                 float durationSeconds,
                 float volume,
                 Waveform waveform);
  [[nodiscard]] float renderTitleMusicSample(float dt) noexcept;
  [[nodiscard]] float renderGameMusicSample(float dt) noexcept;
  [[nodiscard]] float renderVoicesSample(float dt) noexcept;
  [[nodiscard]] float sampleOscillator(float frequency, float& phase, Waveform waveform) const
      noexcept;
  [[nodiscard]] float sampleWave(Waveform waveform, float phase) const noexcept;

  SDL_AudioStream* stream_{};
  int sampleRate_{48000};
  bool muted_{false};
  std::mutex audioMutex_{};
  std::vector<Voice> activeVoices_{};
  MusicMode musicMode_{MusicMode::None};
  LoopMusicState titleMusic_{};
  LoopMusicState gameMusic_{};
};

}  // namespace snakepp
