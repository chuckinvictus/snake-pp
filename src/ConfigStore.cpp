#include "snakepp/ConfigStore.hpp"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <optional>
#include <sstream>
#include <string>

namespace snakepp {

namespace {

std::string trim(std::string value) {
  auto isWhitespace = [](const unsigned char character) {
    return std::isspace(character) != 0;
  };

  value.erase(value.begin(),
              std::find_if(value.begin(), value.end(),
                           [&](const unsigned char character) {
                             return !isWhitespace(character);
                           }));

  value.erase(std::find_if(value.rbegin(), value.rend(),
                           [&](const unsigned char character) {
                             return !isWhitespace(character);
                           })
                  .base(),
              value.end());

  return value;
}

bool parseBool(const std::string_view value, const bool fallback) {
  if (value == "true" || value == "1" || value == "on") {
    return true;
  }
  if (value == "false" || value == "0" || value == "off") {
    return false;
  }
  return fallback;
}

std::optional<std::string> readEnvironmentVariable(const char* name) {
#if defined(_WIN32)
  char* rawValue = nullptr;
  std::size_t size = 0;
  if (_dupenv_s(&rawValue, &size, name) != 0 || rawValue == nullptr) {
    return std::nullopt;
  }

  std::string value(rawValue);
  std::free(rawValue);
  return value;
#else
  if (const char* value = std::getenv(name)) {
    return std::string(value);
  }

  return std::nullopt;
#endif
}

}  // namespace

std::filesystem::path ConfigStore::configDirectory() {
#if defined(_WIN32)
  if (const auto appData = readEnvironmentVariable("APPDATA")) {
    return std::filesystem::path(*appData) / "snake++";
  }
#else
  if (const auto xdgConfigHome = readEnvironmentVariable("XDG_CONFIG_HOME")) {
    return std::filesystem::path(*xdgConfigHome) / "snake++";
  }
  if (const auto home = readEnvironmentVariable("HOME")) {
    return std::filesystem::path(*home) / ".config" / "snake++";
  }
#endif

  return std::filesystem::current_path() / ".snakepp";
}

std::filesystem::path ConfigStore::configFilePath() {
  return configDirectory() / "config.txt";
}

PersistentData ConfigStore::load() {
  return loadFromFile(configFilePath());
}

PersistentData ConfigStore::loadFromFile(const std::filesystem::path& path) {
  PersistentData data{};

  std::ifstream input(path);
  if (!input.is_open()) {
    return data;
  }

  std::string line;
  while (std::getline(input, line)) {
    line = trim(line);
    if (line.empty() || line.starts_with('#')) {
      continue;
    }

    const std::size_t separator = line.find('=');
    if (separator == std::string::npos) {
      continue;
    }

    const std::string key = trim(line.substr(0, separator));
    const std::string value = trim(line.substr(separator + 1));

    if (key == "high_score") {
      try {
        data.highScore = std::max(0, std::stoi(value));
      } catch (...) {
        data.highScore = 0;
      }
    } else if (key == "difficulty") {
      data.difficulty = difficultyFromString(value, data.difficulty);
    } else if (key == "audio_enabled") {
      data.audioEnabled = parseBool(value, data.audioEnabled);
    } else if (key == "effects_enabled") {
      data.effectsEnabled = parseBool(value, data.effectsEnabled);
    } else if (key == "fullscreen") {
      data.fullscreen = parseBool(value, data.fullscreen);
    }
  }

  return data;
}

bool ConfigStore::save(const PersistentData& data) {
  return saveToFile(configFilePath(), data);
}

bool ConfigStore::saveToFile(const std::filesystem::path& path, const PersistentData& data) {
  std::error_code error;
  std::filesystem::create_directories(path.parent_path(), error);

  std::ofstream output(path, std::ios::trunc);
  if (!output.is_open()) {
    return false;
  }

  output << "# Snake++ persistent settings\n";
  output << "high_score=" << data.highScore << '\n';
  output << "difficulty=" << toString(data.difficulty) << '\n';
  output << "audio_enabled=" << (data.audioEnabled ? "true" : "false") << '\n';
  output << "effects_enabled=" << (data.effectsEnabled ? "true" : "false") << '\n';
  output << "fullscreen=" << (data.fullscreen ? "true" : "false") << '\n';
  return output.good();
}

}  // namespace snakepp
