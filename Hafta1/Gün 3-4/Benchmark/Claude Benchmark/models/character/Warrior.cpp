#include "Warrior.h"
#include "../../common/Constants.h"

namespace RPG {

Warrior::Warrior(QObject* parent)
    : Character{CharacterClass::Warrior, parent}
{
    // Constructor'dan sonra stat başlatma güvenlidir çünkü
    // applyStatBonus signal emit etmez (QObject tam hazır)
    applyStatBonus(getInitialStats());
}

Stats Warrior::getInitialStats() const
{
    return Stats{
        .hp           = Constants::WARRIOR_INIT_HP,
        .maxHp        = Constants::WARRIOR_INIT_MAX_HP,
        .mana         = Constants::WARRIOR_INIT_MANA,
        .maxMana      = Constants::WARRIOR_INIT_MAX_MANA,
        .strength     = Constants::WARRIOR_INIT_STRENGTH,
        .dexterity    = Constants::WARRIOR_INIT_DEXTERITY,
        .intelligence = Constants::WARRIOR_INIT_INTELLIGENCE,
        .defense      = Constants::WARRIOR_INIT_DEFENSE
    };
}

void Warrior::applyLevelUpStats()
{
    // HP ve MaxHP artırılır; mevcut HP'yi de artırıyoruz (full restore hissi)
    modifyMaxHp(Constants::WARRIOR_LEVEL_HP);
    restoreHp(Constants::WARRIOR_LEVEL_HP);
    modifyStrength(Constants::WARRIOR_LEVEL_STRENGTH);
    modifyDefense(Constants::WARRIOR_LEVEL_DEFENSE);
}

} // namespace RPG
