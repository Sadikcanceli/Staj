#pragma once

#include <vector>
#include <memory>
#include <string>
#include "Enums.h"

/**
 * @file CharacterManager.h
 * @brief Singleton — karakter listesini merkezi olarak yönetir.
 */

namespace RPG {

class Character;

class CharacterManager {
public:
    static CharacterManager& instance();

    CharacterManager(const CharacterManager&)            = delete;
    CharacterManager& operator=(const CharacterManager&) = delete;

    Character* createCharacter(const std::string& name, CharacterClass cls);
    bool addCharacter(std::unique_ptr<Character> ch);
    bool removeCharacter(const std::string& id);

    [[nodiscard]] Character* findCharacter(const std::string& id) const;
    [[nodiscard]] std::vector<Character*> allCharacters() const;
    [[nodiscard]] int  count()   const;
    [[nodiscard]] bool isEmpty() const;
    void clear();

private:
    CharacterManager() = default;
    std::vector<std::unique_ptr<Character>> m_characters;
};

} // namespace RPG
