#pragma once

#include "models/Item.h"

class Accessory : public Item
{
public:
    Accessory(int id, const std::string& name, const std::string& description, double weight, int value, int requiredLevel, Rarity rarity,
              int statBonus, const std::string& passiveEffect);

    std::string typeName() const override;

    int statBonus() const;
    const std::string& passiveEffect() const;

private:
    int statBonus_;
    std::string passiveEffect_;
};
