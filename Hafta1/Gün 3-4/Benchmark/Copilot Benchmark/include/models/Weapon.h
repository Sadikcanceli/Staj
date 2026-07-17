#pragma once

#include "models/Item.h"

class Weapon : public Item
{
public:
    Weapon(int id, const std::string& name, const std::string& description, double weight, int value, int requiredLevel, Rarity rarity,
           int attackBonus, int criticalChance, double attackSpeed);

    std::string typeName() const override;

    int attackBonus() const;
    int criticalChance() const;
    double attackSpeed() const;

private:
    int attackBonus_;
    int criticalChance_;
    double attackSpeed_;
};
