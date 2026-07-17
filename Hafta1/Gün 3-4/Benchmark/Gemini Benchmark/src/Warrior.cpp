#include "Warrior.h"

Warrior::Warrior(int id, const std::string& name, int level, int experience, int gold)
    : Character(id, name, "Warrior", level, experience, 150, 20, 20, 10, 5, 15, gold)
{
    for (int i = 1; i < level; ++i) {
        applyLevelUpBonus();
    }
}

void Warrior::applyLevelUpBonus() {
    m_hp += 25;
    m_mana += 5;
    m_strength += 5;
    m_dexterity += 2;
    m_intelligence += 1;
    m_defense += 3;
}
