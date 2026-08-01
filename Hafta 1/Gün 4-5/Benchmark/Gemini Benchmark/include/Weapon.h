#pragma once
#include "Item.h"

class Weapon : public Item {
public:
    Weapon(int id, const std::string& name, const std::string& description, int weight, int value, int requiredLevel, Rarity rarity, int damage);

    ItemType getType() const override { return ItemType::Weapon; }
    std::map<std::string, std::string> serialize() const override;

    int getDamage() const { return m_damage; }

private:
    int m_damage;
};
