#pragma once
#include "Item.h"

class Potion : public Item {
public:
    Potion(int id, const std::string& name, const std::string& description, int weight, int value, int requiredLevel, Rarity rarity, int healAmount, int manaAmount);

    ItemType getType() const override { return ItemType::Potion; }
    std::map<std::string, std::string> serialize() const override;

    int getHealAmount() const { return m_healAmount; }
    int getManaAmount() const { return m_manaAmount; }

private:
    int m_healAmount;
    int m_manaAmount;
};
