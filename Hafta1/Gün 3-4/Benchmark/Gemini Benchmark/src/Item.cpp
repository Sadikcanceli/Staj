#include "Item.h"

Item::Item(int id, const std::string& name, const std::string& description, int weight, int value, int requiredLevel, Rarity rarity)
    : m_id(id), m_name(name), m_description(description), m_weight(weight), m_value(value), m_requiredLevel(requiredLevel), m_rarity(rarity)
{
}

int Item::getId() const { return m_id; }
std::string Item::getName() const { return m_name; }
std::string Item::getDescription() const { return m_description; }
int Item::getWeight() const { return m_weight; }
int Item::getValue() const { return m_value; }
int Item::getRequiredLevel() const { return m_requiredLevel; }
Rarity Item::getRarity() const { return m_rarity; }

std::map<std::string, std::string> Item::serialize() const {
    std::map<std::string, std::string> data;
    data["id"] = std::to_string(m_id);
    data["name"] = m_name;
    data["description"] = m_description;
    data["weight"] = std::to_string(m_weight);
    data["value"] = std::to_string(m_value);
    data["requiredLevel"] = std::to_string(m_requiredLevel);
    data["rarity"] = rarityToString(m_rarity);
    return data;
}

std::string Item::rarityToString(Rarity rarity) {
    switch(rarity) {
        case Rarity::Common: return "Common";
        case Rarity::Uncommon: return "Uncommon";
        case Rarity::Rare: return "Rare";
        case Rarity::Epic: return "Epic";
        case Rarity::Legendary: return "Legendary";
    }
    return "Common";
}

Rarity Item::stringToRarity(const std::string& str) {
    if (str == "Uncommon") return Rarity::Uncommon;
    if (str == "Rare") return Rarity::Rare;
    if (str == "Epic") return Rarity::Epic;
    if (str == "Legendary") return Rarity::Legendary;
    return Rarity::Common;
}
