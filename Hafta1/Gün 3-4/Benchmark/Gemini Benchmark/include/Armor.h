#pragma once
#include "Item.h"

class Armor : public Item {
public:
    Armor(int id, const std::string& name, const std::string& description, int weight, int value, int requiredLevel, Rarity rarity, int defense);

    ItemType getType() const override { return ItemType::Armor; }
    std::map<std::string, std::string> serialize() const override;

    int getDefense() const { return m_defense; }

private:
    int m_defense;
};
