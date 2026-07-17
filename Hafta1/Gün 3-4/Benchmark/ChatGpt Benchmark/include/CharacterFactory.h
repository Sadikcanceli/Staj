#pragma once

#include "Character.h"

#include <memory>
#include <string>

namespace rpg {

class CharacterFactory {
public:
    static std::unique_ptr<Character> create(CharacterClass characterClass, const std::string& name);
    static void addStarterItems(Character& character);
    static std::string createId(const std::string& prefix);
};

} // namespace rpg
