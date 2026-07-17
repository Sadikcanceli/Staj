#pragma once

#include "Character.h"
#include "SimpleJson.h"

#include <memory>
#include <string>

namespace rpg {

class CharacterSerializer {
public:
    static bool saveToFile(const Character& character, const std::string& filePath, std::string& error);
    static std::unique_ptr<Character> loadFromFile(const std::string& filePath, std::string& error);
    static json::Value toJson(const Character& character);
    static std::unique_ptr<Character> fromJson(const json::Value& value, std::string& error);
};

} // namespace rpg
