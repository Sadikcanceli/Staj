#pragma once
#include "Item.h"

class Accessory : public Item {
public:
    Accessory(int id, const std::string& name, const std::string& description, int weight, int value, int requiredLevel, Rarity rarity, int bonusStr, int bonusDex, int bonusInt);

    ItemType getType() const override { return ItemType::Accessory; }
    std::map<std::string, std::string> serialize() const override;

    int getBonusStr() const { return m_bonusStr; }
    int getBonusDex() const { return m_bonusDex; }
    int getBonusInt() const { return m_bonusInt; }

private:
    int m_bonusStr;
    int m_bonusDex;
    int m_bonusInt;
};
