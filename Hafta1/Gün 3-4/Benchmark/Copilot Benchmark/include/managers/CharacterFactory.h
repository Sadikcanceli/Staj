#pragma once

#include <memory>
#include <string>

#include "models/Character.h"

class CharacterFactory
{
public:
    static std::unique_ptr<Character> createCharacter(int id, const std::string& name, CharacterClass characterClass);
};
