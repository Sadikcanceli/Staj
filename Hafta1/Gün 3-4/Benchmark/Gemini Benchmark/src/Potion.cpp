#include "Potion.h"

Potion::Potion(int id, const std::string& name, const std::string& description, int weight, int value, int requiredLevel, Rarity rarity, int healAmount, int manaAmount)
    : Item(id, name, description, weight, value, requiredLevel, rarity), m_healAmount(healAmount), m_manaAmount(manaAmount)
{
}

std::map<std::string, std::string> Potion::serialize() const {
    auto data = Item::serialize();
    data["type"] = "Potion";
    data["healAmount"] = std::to_string(m_healAmount);
    data["manaAmount"] = std::to_string(m_manaAmount);
    return data;
}
