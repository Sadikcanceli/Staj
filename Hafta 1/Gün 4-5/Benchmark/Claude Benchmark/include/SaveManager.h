#pragma once

#include <string>
#include <vector>
#include <memory>
#include "ValidationResult.h"

/**
 * @file SaveManager.h
 * @brief JSON tabanlı kayıt/yükleme sistemi. Çok adımlı validasyon içerir.
 *        Bozuk JSON veya eksik alan uygulamayı çökertemez.
 */

namespace RPG {

class Character;

class SaveManager {
public:
    SaveManager() = default;

    [[nodiscard]] ValidationResult saveCharacter(const Character& ch,
                                                  const std::string& filePath) const;

    [[nodiscard]] std::unique_ptr<Character> loadCharacter(const std::string& filePath,
                                                            ValidationResult& outResult) const;

    [[nodiscard]] std::vector<std::string> listSaveFiles(const std::string& directory) const;

    [[nodiscard]] static std::string defaultSaveDirectory();

private:
    [[nodiscard]] ValidationResult validateJson(const class JsonValue& jv) const;
};

} // namespace RPG
