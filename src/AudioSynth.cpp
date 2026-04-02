#include "snakepp/AudioSynth.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>
#include <vector>

namespace snakepp {

namespace {

float midiToHz(const int noteNumber) {
  return 440.0f * std::pow(2.0f, (static_cast<float>(noteNumber) - 69.0f) / 12.0f);
}

const std::array<AudioSynth::MusicStep, 16>& titleTrack() {
  static const std::array<AudioSynth::MusicStep, 16> track{
      AudioSynth::MusicStep{midiToHz(72), midiToHz(76), midiToHz(48), 0.22f},
      AudioSynth::MusicStep{midiToHz(76), midiToHz(79), midiToHz(48), 0.22f},
      AudioSynth::MusicStep{midiToHz(79), midiToHz(76), midiToHz(48), 0.22f},
      AudioSynth::MusicStep{midiToHz(76), midiToHz(72), midiToHz(48), 0.22f},
      AudioSynth::MusicStep{midiToHz(74), midiToHz(79), midiToHz(43), 0.22f},
      AudioSynth::MusicStep{midiToHz(79), midiToHz(83), midiToHz(43), 0.22f},
      AudioSynth::MusicStep{midiToHz(81), midiToHz(74), midiToHz(43), 0.22f},
      AudioSynth::MusicStep{midiToHz(79), midiToHz(74), midiToHz(43), 0.22f},
      AudioSynth::MusicStep{midiToHz(76), midiToHz(81), midiToHz(45), 0.22f},
      AudioSynth::MusicStep{midiToHz(81), midiToHz(84), midiToHz(45), 0.22f},
      AudioSynth::MusicStep{midiToHz(84), midiToHz(76), midiToHz(45), 0.22f},
      AudioSynth::MusicStep{midiToHz(81), midiToHz(76), midiToHz(45), 0.22f},
      AudioSynth::MusicStep{midiToHz(77), midiToHz(81), midiToHz(41), 0.22f},
      AudioSynth::MusicStep{midiToHz(81), midiToHz(84), midiToHz(41), 0.22f},
      AudioSynth::MusicStep{midiToHz(79), midiToHz(83), midiToHz(43), 0.22f},
      AudioSynth::MusicStep{midiToHz(76), midiToHz(72), midiToHz(43), 0.22f},
  };

  return track;
}

const std::array<AudioSynth::MusicStep, 16>& gameTrack() {
  static const std::array<AudioSynth::MusicStep, 16> track{
      AudioSynth::MusicStep{midiToHz(69), midiToHz(72), midiToHz(45), 0.20f},
      AudioSynth::MusicStep{midiToHz(76), midiToHz(81), midiToHz(45), 0.20f},
      AudioSynth::MusicStep{midiToHz(72), midiToHz(76), midiToHz(45), 0.20f},
      AudioSynth::MusicStep{midiToHz(67), midiToHz(72), midiToHz(45), 0.20f},
      AudioSynth::MusicStep{midiToHz(72), midiToHz(76), midiToHz(48), 0.20f},
      AudioSynth::MusicStep{midiToHz(79), midiToHz(84), midiToHz(48), 0.20f},
      AudioSynth::MusicStep{midiToHz(76), midiToHz(79), midiToHz(48), 0.20f},
      AudioSynth::MusicStep{midiToHz(71), midiToHz(74), midiToHz(48), 0.20f},
      AudioSynth::MusicStep{midiToHz(74), midiToHz(77), midiToHz(50), 0.20f},
      AudioSynth::MusicStep{midiToHz(81), midiToHz(86), midiToHz(50), 0.20f},
      AudioSynth::MusicStep{midiToHz(77), midiToHz(81), midiToHz(50), 0.20f},
      AudioSynth::MusicStep{midiToHz(72), midiToHz(76), midiToHz(50), 0.20f},
      AudioSynth::MusicStep{midiToHz(76), midiToHz(79), midiToHz(52), 0.20f},
      AudioSynth::MusicStep{midiToHz(83), midiToHz(88), midiToHz(52), 0.20f},
      AudioSynth::MusicStep{midiToHz(79), midiToHz(83), midiToHz(52), 0.20f},
      AudioSynth::MusicStep{midiToHz(76), midiToHz(81), midiToHz(52), 0.20f},
  };

  return track;
}

void resetLoopState(AudioSynth::LoopMusicState& state) {
  state.stepIndex = 0;
  state.stepElapsedSeconds = 0.0f;
  state.leadPhaseA = 0.0f;
  state.leadPhaseB = 0.0f;
  state.bassPhase = 0.0f;
}

}  // namespace

AudioSynth::~AudioSynth() {
  if (stream_ != nullptr) {
    SDL_DestroyAudioStream(stream_);
    stream_ = nullptr;
  }
}

bool AudioSynth::initialize() {
  SDL_AudioSpec spec{};
  spec.format = SDL_AUDIO_F32;
  spec.channels = 1;
  spec.freq = sampleRate_;

  stream_ = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec,
                                      &AudioSynth::streamCallback, this);
  if (stream_ == nullptr) {
    return false;
  }

  return SDL_ResumeAudioStreamDevice(stream_);
}

void AudioSynth::setMuted(const bool muted) noexcept {
  muted_ = muted;
}

bool AudioSynth::isAvailable() const noexcept {
  return stream_ != nullptr;
}

void AudioSynth::startTitleMusic() {
  std::scoped_lock lock(audioMutex_);
  if (musicMode_ == MusicMode::Title) {
    return;
  }
  musicMode_ = MusicMode::Title;
  resetLoopState(titleMusic_);
}

void AudioSynth::startGameMusic() {
  std::scoped_lock lock(audioMutex_);
  if (musicMode_ == MusicMode::Game) {
    return;
  }
  musicMode_ = MusicMode::Game;
  resetLoopState(gameMusic_);
}

void AudioSynth::stopMusic() {
  std::scoped_lock lock(audioMutex_);
  musicMode_ = MusicMode::None;
}

void AudioSynth::playMenuMove() {
  queueTone(540.0f, 640.0f, 0.06f, 0.10f, Waveform::Square);
}

void AudioSynth::playMenuSelect() {
  queueTone(660.0f, 920.0f, 0.085f, 0.13f, Waveform::Triangle);
}

void AudioSynth::playStart() {
  queueTone(420.0f, 760.0f, 0.15f, 0.12f, Waveform::Triangle);
}

void AudioSynth::playFood() {
  queueTone(700.0f, 1120.0f, 0.07f, 0.15f, Waveform::Sine);
}

void AudioSynth::playCrash() {
  queueTone(230.0f, 90.0f, 0.22f, 0.16f, Waveform::Square);
}

void SDLCALL AudioSynth::streamCallback(void* userdata,
                                        SDL_AudioStream*,
                                        const int additionalAmount,
                                        const int) {
  auto* synth = static_cast<AudioSynth*>(userdata);
  if (synth != nullptr) {
    synth->renderStream(additionalAmount);
  }
}

void AudioSynth::renderStream(const int additionalAmount) {
  if (stream_ == nullptr || additionalAmount <= 0) {
    return;
  }

  const int sampleCount = additionalAmount / static_cast<int>(sizeof(float));
  if (sampleCount <= 0) {
    return;
  }

  std::vector<float> samples(static_cast<std::size_t>(sampleCount), 0.0f);
  const float dt = 1.0f / static_cast<float>(sampleRate_);

  {
    std::scoped_lock lock(audioMutex_);

    for (int index = 0; index < sampleCount; ++index) {
      float musicSample = 0.0f;
      if (musicMode_ == MusicMode::Title) {
        musicSample = renderTitleMusicSample(dt);
      } else if (musicMode_ == MusicMode::Game) {
        musicSample = renderGameMusicSample(dt);
      }
      const float voiceSample = renderVoicesSample(dt);

      if (!activeVoices_.empty()) {
        musicSample *= 0.74f;
      }

      const float mixed = muted_ ? 0.0f : std::clamp(musicSample + voiceSample, -0.92f, 0.92f);
      samples[static_cast<std::size_t>(index)] = mixed;
    }
  }

  (void)SDL_PutAudioStreamData(stream_, samples.data(),
                               static_cast<int>(samples.size() * sizeof(float)));
}

void AudioSynth::queueTone(const float startFrequency,
                           const float endFrequency,
                           const float durationSeconds,
                           const float volume,
                           const Waveform waveform) {
  if (stream_ == nullptr) {
    return;
  }

  if (durationSeconds <= 0.0f) {
    return;
  }

  std::scoped_lock lock(audioMutex_);
  activeVoices_.push_back(Voice{startFrequency, endFrequency, durationSeconds, volume, 0.0f, 0.0f,
                                waveform});
}

float AudioSynth::renderTitleMusicSample(const float dt) noexcept {
  const auto& track = titleTrack();
  const MusicStep& step = track[titleMusic_.stepIndex];
  const float stepProgress = step.durationSeconds <= 0.0f
                                 ? 0.0f
                                 : titleMusic_.stepElapsedSeconds / step.durationSeconds;
  const float attack = std::min(1.0f, stepProgress * 7.0f);
  const float release = std::min(
      1.0f, std::max(0.0f, step.durationSeconds - titleMusic_.stepElapsedSeconds) / 0.05f);
  const float envelope = attack * release;

  float sample = 0.0f;
  sample += sampleOscillator(step.leadFrequencyA, titleMusic_.leadPhaseA, Waveform::Pulse25) *
            (0.11f * envelope);
  sample += sampleOscillator(step.leadFrequencyB, titleMusic_.leadPhaseB, Waveform::Square) *
            (0.05f * envelope);
  sample += sampleOscillator(step.bassFrequency, titleMusic_.bassPhase, Waveform::Triangle) *
            (0.10f * (0.55f + (0.45f * envelope)));

  titleMusic_.stepElapsedSeconds += dt;
  if (titleMusic_.stepElapsedSeconds >= step.durationSeconds) {
    titleMusic_.stepElapsedSeconds -= step.durationSeconds;
    titleMusic_.stepIndex = (titleMusic_.stepIndex + 1U) % track.size();
  }

  return sample;
}

float AudioSynth::renderGameMusicSample(const float dt) noexcept {
  const auto& track = gameTrack();
  const MusicStep& step = track[gameMusic_.stepIndex];
  const float stepProgress =
      step.durationSeconds <= 0.0f ? 0.0f : gameMusic_.stepElapsedSeconds / step.durationSeconds;
  const float attack = std::min(1.0f, stepProgress * 10.0f);
  const float release =
      std::min(1.0f, std::max(0.0f, step.durationSeconds - gameMusic_.stepElapsedSeconds) / 0.035f);
  const float envelope = attack * release;

  float sample = 0.0f;
  sample += sampleOscillator(step.leadFrequencyA, gameMusic_.leadPhaseA, Waveform::Pulse25) *
            (0.085f * envelope);
  sample += sampleOscillator(step.leadFrequencyB, gameMusic_.leadPhaseB, Waveform::Square) *
            (0.045f * envelope);
  sample += sampleOscillator(step.bassFrequency, gameMusic_.bassPhase, Waveform::Triangle) *
            (0.11f * (0.62f + (0.38f * envelope)));

  gameMusic_.stepElapsedSeconds += dt;
  if (gameMusic_.stepElapsedSeconds >= step.durationSeconds) {
    gameMusic_.stepElapsedSeconds -= step.durationSeconds;
    gameMusic_.stepIndex = (gameMusic_.stepIndex + 1U) % track.size();
  }

  return sample;
}

float AudioSynth::renderVoicesSample(const float dt) noexcept {
  float sample = 0.0f;

  for (Voice& voice : activeVoices_) {
    const float progress = voice.durationSeconds <= 0.0f ? 1.0f
                                                         : voice.elapsedSeconds / voice.durationSeconds;
    const float frequency =
        voice.startFrequency + ((voice.endFrequency - voice.startFrequency) * progress);
    const float attack = std::min(1.0f, progress * 40.0f);
    const float release =
        std::min(1.0f, std::max(0.0f, voice.durationSeconds - voice.elapsedSeconds) / 0.04f);
    sample += sampleOscillator(frequency, voice.phase, voice.waveform) *
              (voice.volume * attack * release);
    voice.elapsedSeconds += dt;
  }

  activeVoices_.erase(std::remove_if(activeVoices_.begin(), activeVoices_.end(),
                                     [](const Voice& voice) {
                                       return voice.elapsedSeconds >= voice.durationSeconds;
                                     }),
                      activeVoices_.end());

  return sample;
}

float AudioSynth::sampleOscillator(const float frequency,
                                   float& phase,
                                   const Waveform waveform) const noexcept {
  phase += (2.0f * std::numbers::pi_v<float> * frequency) / static_cast<float>(sampleRate_);
  if (phase > (2.0f * std::numbers::pi_v<float>)) {
    phase -= 2.0f * std::numbers::pi_v<float>;
  }

  return sampleWave(waveform, phase);
}

float AudioSynth::sampleWave(const Waveform waveform, const float phase) const noexcept {
  switch (waveform) {
    case Waveform::Sine:
      return std::sin(phase);
    case Waveform::Square:
      return std::sin(phase) >= 0.0f ? 1.0f : -1.0f;
    case Waveform::Pulse25: {
      const float cycle = phase / (2.0f * std::numbers::pi_v<float>);
      return cycle < 0.25f ? 1.0f : -1.0f;
    }
    case Waveform::Triangle:
      return std::asin(std::sin(phase)) * (2.0f / std::numbers::pi_v<float>);
  }

  return 0.0f;
}

}  // namespace snakepp
