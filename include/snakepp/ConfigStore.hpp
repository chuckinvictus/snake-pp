#pragma once

#include <filesystem>

#include "snakepp/GameConfig.hpp"

namespace snakepp {

class ConfigStore {
 public:
  [[nodiscard]] static std::filesystem::path configDirectory();
  [[nodiscard]] static std::filesystem::path configFilePath();
  [[nodiscard]] static PersistentData load();
  [[nodiscard]] static PersistentData loadFromFile(const std::filesystem::path& path);
  [[nodiscard]] static bool save(const PersistentData& data);
  [[nodiscard]] static bool saveToFile(const std::filesystem::path& path,
                                       const PersistentData& data);
};

}  // namespace snakepp
