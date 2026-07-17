#include "models/Armor.h"

Armor::Armor(int id, const std::string& name, const std::string& description, double weight, int value, int requiredLevel, Rarity rarity,
             int defenseBonus, int magicResistance, int durability)
    : Item(id, name, description, weight, value, requiredLevel, rarity, EquipmentSlot::Chest)
    , defenseBonus_(defenseBonus)
    , magicResistance_(magicResistance)
    , durability_(durability)
{
}

std::string Armor::typeName() const { return "Armor"; }
int Armor::defenseBonus() const { return defenseBonus_; }
int Armor::magicResistance() const { return magicResistance_; }
int Armor::durability() const { return durability_; }
