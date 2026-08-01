#pragma once

#include "models/Item.h"

class Armor : public Item
{
public:
    Armor(int id, const std::string& name, const std::string& description, double weight, int value, int requiredLevel, Rarity rarity,
          int defenseBonus, int magicResistance, int durability);

    std::string typeName() const override;

    int defenseBonus() const;
    int magicResistance() const;
    int durability() const;

private:
    int defenseBonus_;
    int magicResistance_;
    int durability_;
};
