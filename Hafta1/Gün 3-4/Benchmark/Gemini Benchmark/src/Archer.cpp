#include "Archer.h"

Archer::Archer(int id, const std::string& name, int level, int experience, int gold)
    : Character(id, name, "Archer", level, experience, 110, 40, 12, 25, 10, 10, gold)
{
    for (int i = 1; i < level; ++i) {
        applyLevelUpBonus();
    }
}

void Archer::applyLevelUpBonus() {
    m_hp += 15;
    m_mana += 8;
    m_strength += 2;
    m_dexterity += 6;
    m_intelligence += 2;
    m_defense += 2;
}
