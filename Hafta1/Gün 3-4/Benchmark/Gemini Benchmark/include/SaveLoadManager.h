#pragma once
#include <string>
#include <memory>
#include "Character.h"

class SaveLoadManager {
public:
    static bool saveCharacter(std::shared_ptr<Character> character, const std::string& filepath);
    static std::shared_ptr<Character> loadCharacter(const std::string& filepath);
};
