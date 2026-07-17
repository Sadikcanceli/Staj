#include "managers/CharacterFactory.h"
#include "models/LevelUpStrategy.h"

std::unique_ptr<Character> CharacterFactory::createCharacter(int id, const std::string& name, CharacterClass characterClass)
{
    switch (characterClass) {
    case CharacterClass::Warrior:
        return std::make_unique<Character>(id, name, characterClass, std::make_shared<WarriorLevelUpStrategy>());
    case CharacterClass::Mage:
        return std::make_unique<Character>(id, name, characterClass, std::make_shared<MageLevelUpStrategy>());
    case CharacterClass::Archer:
        return std::make_unique<Character>(id, name, characterClass, std::make_shared<ArcherLevelUpStrategy>());
    }

    return std::make_unique<Character>(id, name, characterClass, std::make_shared<WarriorLevelUpStrategy>());
}
