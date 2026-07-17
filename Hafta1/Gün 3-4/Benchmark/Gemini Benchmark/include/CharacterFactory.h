#pragma once
#include "Character.h"
#include <memory>
#include <map>
#include <string>

class CharacterFactory {
public:
    static std::shared_ptr<Character> createCharacter(const std::string& charClass, const std::string& name, int id = 1);
    static std::shared_ptr<Character> createCharacterFromMap(const std::map<std::string, std::string>& data);
};
