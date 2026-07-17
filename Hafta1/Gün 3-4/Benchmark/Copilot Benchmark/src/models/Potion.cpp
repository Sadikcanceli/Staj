#include "models/Potion.h"

Potion::Potion(int id, const std::string& name, const std::string& description, double weight, int value, int requiredLevel, Rarity rarity,
               int healAmount, int manaRestore, int cooldown)
    : Item(id, name, description, weight, value, requiredLevel, rarity, EquipmentSlot::Weapon)
    , healAmount_(healAmount)
    , manaRestore_(manaRestore)
    , cooldown_(cooldown)
{
}

std::string Potion::typeName() const { return "Potion"; }
int Potion::healAmount() const { return healAmount_; }
int Potion::manaRestore() const { return manaRestore_; }
int Potion::cooldown() const { return cooldown_; }
