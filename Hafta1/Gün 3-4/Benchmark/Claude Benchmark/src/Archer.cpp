#include "Archer.h"
#include "Constants.h"

namespace RPG {

Archer::Archer() : Character(CharacterClass::Archer) {
    applyStatBonus(getInitialStats());
}

Stats Archer::getInitialStats() const {
    return Stats{
        Constants::ARCHER_INIT_HP, Constants::ARCHER_INIT_MAX_HP,
        Constants::ARCHER_INIT_MANA, Constants::ARCHER_INIT_MAX_MANA,
        Constants::ARCHER_INIT_STRENGTH, Constants::ARCHER_INIT_DEXTERITY,
        Constants::ARCHER_INIT_INTELLIGENCE, Constants::ARCHER_INIT_DEFENSE
    };
}

void Archer::applyLevelUpStats() {
    modifyDexterity(Constants::ARCHER_LEVEL_DEXTERITY);
    modifyStrength(Constants::ARCHER_LEVEL_STRENGTH);
    modifyMaxHp(Constants::ARCHER_LEVEL_HP);
    restoreHp(Constants::ARCHER_LEVEL_HP);
}

} // namespace RPG
