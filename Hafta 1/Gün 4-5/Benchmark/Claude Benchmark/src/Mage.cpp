#include "Mage.h"
#include "Constants.h"

namespace RPG {

Mage::Mage() : Character(CharacterClass::Mage) {
    applyStatBonus(getInitialStats());
}

Stats Mage::getInitialStats() const {
    return Stats{
        Constants::MAGE_INIT_HP, Constants::MAGE_INIT_MAX_HP,
        Constants::MAGE_INIT_MANA, Constants::MAGE_INIT_MAX_MANA,
        Constants::MAGE_INIT_STRENGTH, Constants::MAGE_INIT_DEXTERITY,
        Constants::MAGE_INIT_INTELLIGENCE, Constants::MAGE_INIT_DEFENSE
    };
}

void Mage::applyLevelUpStats() {
    modifyMaxMana(Constants::MAGE_LEVEL_MANA);
    restoreMana(Constants::MAGE_LEVEL_MANA);
    modifyIntelligence(Constants::MAGE_LEVEL_INTELLIGENCE);
    modifyMaxHp(Constants::MAGE_LEVEL_HP);
    restoreHp(Constants::MAGE_LEVEL_HP);
}

} // namespace RPG
