#include "Archer.h"
#include "../../common/Constants.h"

namespace RPG {

Archer::Archer(QObject* parent)
    : Character{CharacterClass::Archer, parent}
{
    applyStatBonus(getInitialStats());
}

Stats Archer::getInitialStats() const
{
    return Stats{
        .hp           = Constants::ARCHER_INIT_HP,
        .maxHp        = Constants::ARCHER_INIT_MAX_HP,
        .mana         = Constants::ARCHER_INIT_MANA,
        .maxMana      = Constants::ARCHER_INIT_MAX_MANA,
        .strength     = Constants::ARCHER_INIT_STRENGTH,
        .dexterity    = Constants::ARCHER_INIT_DEXTERITY,
        .intelligence = Constants::ARCHER_INIT_INTELLIGENCE,
        .defense      = Constants::ARCHER_INIT_DEFENSE
    };
}

void Archer::applyLevelUpStats()
{
    modifyDexterity(Constants::ARCHER_LEVEL_DEXTERITY);
    modifyStrength(Constants::ARCHER_LEVEL_STRENGTH);
    modifyMaxHp(Constants::ARCHER_LEVEL_HP);
    restoreHp(Constants::ARCHER_LEVEL_HP);
}

} // namespace RPG
