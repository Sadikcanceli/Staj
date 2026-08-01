#pragma once

#include "models/Item.h"

class Potion : public Item
{
public:
    Potion(int id, const std::string& name, const std::string& description, double weight, int value, int requiredLevel, Rarity rarity,
           int healAmount, int manaRestore, int cooldown);

    std::string typeName() const override;

    int healAmount() const;
    int manaRestore() const;
    int cooldown() const;

private:
    int healAmount_;
    int manaRestore_;
    int cooldown_;
};
