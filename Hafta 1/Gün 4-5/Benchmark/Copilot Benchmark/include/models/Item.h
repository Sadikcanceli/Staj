#pragma once

#include <memory>
#include <string>

enum class Rarity
{
    Common,
    Uncommon,
    Rare,
    Epic,
    Legendary
};

enum class EquipmentSlot
{
    Weapon,
    Helmet,
    Chest,
    Gloves,
    Boots,
    Ring1,
    Ring2,
    Necklace
};

class Item
{
public:
    Item(int id, const std::string& name, const std::string& description, double weight, int value, int requiredLevel, Rarity rarity, EquipmentSlot slot);
    virtual ~Item() = default;

    virtual std::string typeName() const = 0;

    int id() const;
    const std::string& name() const;
    const std::string& description() const;
    double weight() const;
    int value() const;
    int requiredLevel() const;
    Rarity rarity() const;
    EquipmentSlot slot() const;

    std::string rarityText() const;
    std::string slotText() const;

protected:
    int id_;
    std::string name_;
    std::string description_;
    double weight_;
    int value_;
    int requiredLevel_;
    Rarity rarity_;
    EquipmentSlot slot_;
};

std::string rarityToString(Rarity rarity);
Rarity stringToRarity(const std::string& text);
std::string equipmentSlotToString(EquipmentSlot slot);
EquipmentSlot stringToEquipmentSlot(const std::string& text);
