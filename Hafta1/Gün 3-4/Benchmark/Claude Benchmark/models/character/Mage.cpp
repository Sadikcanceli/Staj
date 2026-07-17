#include "Mage.h"
#include "../../common/Constants.h"

namespace RPG {

Mage::Mage(QObject* parent)
    : Character{CharacterClass::Mage, parent}
{
    applyStatBonus(getInitialStats());
}

Stats Mage::getInitialStats() const
{
    return Stats{
        .hp           = Constants::MAGE_INIT_HP,
        .maxHp        = Constants::MAGE_INIT_MAX_HP,
        .mana         = Constants::MAGE_INIT_MANA,
        .maxMana      = Constants::MAGE_INIT_MAX_MANA,
        .strength     = Constants::MAGE_INIT_STRENGTH,
        .dexterity    = Constants::MAGE_INIT_DEXTERITY,
        .intelligence = Constants::MAGE_INIT_INTELLIGENCE,
        .defense      = Constants::MAGE_INIT_DEFENSE
    };
}

void Mage::applyLevelUpStats()
{
    modifyMaxMana(Constants::MAGE_LEVEL_MANA);
    restoreMana(Constants::MAGE_LEVEL_MANA);
    modifyIntelligence(Constants::MAGE_LEVEL_INTELLIGENCE);
    modifyMaxHp(Constants::MAGE_LEVEL_HP);
    restoreHp(Constants::MAGE_LEVEL_HP);
}

} // namespace RPG
