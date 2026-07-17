#include "Accessory.h"

Accessory::Accessory(int id, const std::string& name, const std::string& description, int weight, int value, int requiredLevel, Rarity rarity, int bonusStr, int bonusDex, int bonusInt)
    : Item(id, name, description, weight, value, requiredLevel, rarity), m_bonusStr(bonusStr), m_bonusDex(bonusDex), m_bonusInt(bonusInt)
{
}

std::map<std::string, std::string> Accessory::serialize() const {
    auto data = Item::serialize();
    data["type"] = "Accessory";
    data["bonusStr"] = std::to_string(m_bonusStr);
    data["bonusDex"] = std::to_string(m_bonusDex);
    data["bonusInt"] = std::to_string(m_bonusInt);
    return data;
}
