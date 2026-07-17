#include "models/Item.h"

#include <stdexcept>

Item::Item(int id, const std::string& name, const std::string& description, double weight, int value, int requiredLevel, Rarity rarity, EquipmentSlot slot)
    : id_(id)
    , name_(name)
    , description_(description)
    , weight_(weight)
    , value_(value)
    , requiredLevel_(requiredLevel)
    , rarity_(rarity)
    , slot_(slot)
{
    if (id < 0 || value < 0 || requiredLevel < 0 || weight < 0.0) {
        throw std::invalid_argument("Item values cannot be negative.");
    }
}

int Item::id() const { return id_; }
const std::string& Item::name() const { return name_; }
const std::string& Item::description() const { return description_; }
double Item::weight() const { return weight_; }
int Item::value() const { return value_; }
int Item::requiredLevel() const { return requiredLevel_; }
Rarity Item::rarity() const { return rarity_; }
EquipmentSlot Item::slot() const { return slot_; }

std::string Item::rarityText() const
{
    return rarityToString(rarity_);
}

std::string Item::slotText() const
{
    return equipmentSlotToString(slot_);
}

std::string rarityToString(Rarity rarity)
{
    switch (rarity) {
    case Rarity::Common:
        return "Common";
    case Rarity::Uncommon:
        return "Uncommon";
    case Rarity::Rare:
        return "Rare";
    case Rarity::Epic:
        return "Epic";
    case Rarity::Legendary:
        return "Legendary";
    }
    return "Common";
}

Rarity stringToRarity(const std::string& text)
{
    if (text == "Uncommon") return Rarity::Uncommon;
    if (text == "Rare") return Rarity::Rare;
    if (text == "Epic") return Rarity::Epic;
    if (text == "Legendary") return Rarity::Legendary;
    return Rarity::Common;
}

std::string equipmentSlotToString(EquipmentSlot slot)
{
    switch (slot) {
    case EquipmentSlot::Weapon:
        return "Weapon";
    case EquipmentSlot::Helmet:
        return "Helmet";
    case EquipmentSlot::Chest:
        return "Chest";
    case EquipmentSlot::Gloves:
        return "Gloves";
    case EquipmentSlot::Boots:
        return "Boots";
    case EquipmentSlot::Ring1:
        return "Ring1";
    case EquipmentSlot::Ring2:
        return "Ring2";
    case EquipmentSlot::Necklace:
        return "Necklace";
    }
    return "Unknown";
}

EquipmentSlot stringToEquipmentSlot(const std::string& text)
{
    if (text == "Helmet") return EquipmentSlot::Helmet;
    if (text == "Chest") return EquipmentSlot::Chest;
    if (text == "Gloves") return EquipmentSlot::Gloves;
    if (text == "Boots") return EquipmentSlot::Boots;
    if (text == "Ring1") return EquipmentSlot::Ring1;
    if (text == "Ring2") return EquipmentSlot::Ring2;
    if (text == "Necklace") return EquipmentSlot::Necklace;
    return EquipmentSlot::Weapon;
}
