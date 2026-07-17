#include "models/Weapon.h"

Weapon::Weapon(int id, const std::string& name, const std::string& description, double weight, int value, int requiredLevel, Rarity rarity,
               int attackBonus, int criticalChance, double attackSpeed)
    : Item(id, name, description, weight, value, requiredLevel, rarity, EquipmentSlot::Weapon)
    , attackBonus_(attackBonus)
    , criticalChance_(criticalChance)
    , attackSpeed_(attackSpeed)
{
}

std::string Weapon::typeName() const { return "Weapon"; }
int Weapon::attackBonus() const { return attackBonus_; }
int Weapon::criticalChance() const { return criticalChance_; }
double Weapon::attackSpeed() const { return attackSpeed_; }
