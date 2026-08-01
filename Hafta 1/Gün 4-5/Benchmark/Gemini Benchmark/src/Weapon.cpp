#include "Weapon.h"

Weapon::Weapon(int id, const std::string& name, const std::string& description, int weight, int value, int requiredLevel, Rarity rarity, int damage)
    : Item(id, name, description, weight, value, requiredLevel, rarity), m_damage(damage)
{
}

std::map<std::string, std::string> Weapon::serialize() const {
    auto data = Item::serialize();
    data["type"] = "Weapon";
    data["damage"] = std::to_string(m_damage);
    return data;
}
