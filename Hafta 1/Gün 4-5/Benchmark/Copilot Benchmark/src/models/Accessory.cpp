#include "models/Accessory.h"

Accessory::Accessory(int id, const std::string& name, const std::string& description, double weight, int value, int requiredLevel, Rarity rarity,
                     int statBonus, const std::string& passiveEffect)
    : Item(id, name, description, weight, value, requiredLevel, rarity, EquipmentSlot::Ring1)
    , statBonus_(statBonus)
    , passiveEffect_(passiveEffect)
{
}

std::string Accessory::typeName() const { return "Accessory"; }
int Accessory::statBonus() const { return statBonus_; }
const std::string& Accessory::passiveEffect() const { return passiveEffect_; }
