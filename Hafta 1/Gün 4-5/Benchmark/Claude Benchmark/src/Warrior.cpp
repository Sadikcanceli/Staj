#include "Warrior.h"
#include "Constants.h"

namespace RPG {

Warrior::Warrior() : Character(CharacterClass::Warrior) {
    applyStatBonus(getInitialStats());
}

Stats Warrior::getInitialStats() const {
    return Stats{
        Constants::WARRIOR_INIT_HP, Constants::WARRIOR_INIT_MAX_HP,
        Constants::WARRIOR_INIT_MANA, Constants::WARRIOR_INIT_MAX_MANA,
        Constants::WARRIOR_INIT_STRENGTH, Constants::WARRIOR_INIT_DEXTERITY,
        Constants::WARRIOR_INIT_INTELLIGENCE, Constants::WARRIOR_INIT_DEFENSE
    };
}

void Warrior::applyLevelUpStats() {
    modifyMaxHp(Constants::WARRIOR_LEVEL_HP);
    restoreHp(Constants::WARRIOR_LEVEL_HP);
    modifyStrength(Constants::WARRIOR_LEVEL_STRENGTH);
    modifyDefense(Constants::WARRIOR_LEVEL_DEFENSE);
}

} // namespace RPG
