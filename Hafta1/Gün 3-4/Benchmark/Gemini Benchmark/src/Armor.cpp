#include "Armor.h"

Armor::Armor(int id, const std::string& name, const std::string& description, int weight, int value, int requiredLevel, Rarity rarity, int defense)
    : Item(id, name, description, weight, value, requiredLevel, rarity), m_defense(defense)
{
}

std::map<std::string, std::string> Armor::serialize() const {
    auto data = Item::serialize();
    data["type"] = "Armor";
    data["defense"] = std::to_string(m_defense);
    return data;
}
