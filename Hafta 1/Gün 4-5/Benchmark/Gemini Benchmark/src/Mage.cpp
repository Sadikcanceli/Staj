#include "Mage.h"

Mage::Mage(int id, const std::string& name, int level, int experience, int gold)
    : Character(id, name, "Mage", level, experience, 80, 100, 5, 10, 25, 5, gold)
{
    for (int i = 1; i < level; ++i) {
        applyLevelUpBonus();
    }
}

void Mage::applyLevelUpBonus() {
    m_hp += 10;
    m_mana += 20;
    m_strength += 1;
    m_dexterity += 2;
    m_intelligence += 6;
    m_defense += 1;
}
