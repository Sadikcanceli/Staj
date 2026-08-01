#pragma once

#include "SimpleJson.h"
#include "Stats.h"

#include <memory>
#include <string>

namespace rpg {

enum class ItemType {
    Weapon,
    Armor,
    Potion,
    Accessory
};

enum class EquipmentSlot {
    Weapon,
    Helmet,
    Chest,
    Gloves,
    Boots,
    Ring1,
    Ring2,
    Necklace
};

enum class Rarity {
    Common,
    Uncommon,
    Rare,
    Epic,
    Legendary
};

std::string toString(ItemType type);
std::string toString(EquipmentSlot slot);
std::string toString(Rarity rarity);
bool itemTypeFromString(const std::string& value, ItemType& type);
bool equipmentSlotFromString(const std::string& value, EquipmentSlot& slot);
bool rarityFromString(const std::string& value, Rarity& rarity);

class Item {
public:
    Item(std::string id,
         std::string name,
         std::string description,
         double weight,
         int value,
         int requiredLevel,
         Rarity rarity);
    virtual ~Item() = default;

    const std::string& id() const;
    const std::string& name() const;
    const std::string& description() const;
    double weight() const;
    int value() const;
    int requiredLevel() const;
    Rarity rarity() const;

    virtual ItemType type() const = 0;
    virtual Stats statBonus() const;
    virtual bool isEquippable() const;
    virtual bool canEquipTo(EquipmentSlot slot) const;
    virtual json::Value toJson() const = 0;
    virtual std::string details() const;

protected:
    json::Value::Object baseJson() const;

private:
    std::string id_;
    std::string name_;
    std::string description_;
    double weight_;
    int value_;
    int requiredLevel_;
    Rarity rarity_;
};

class Weapon final : public Item {
public:
    Weapon(std::string id,
           std::string name,
           std::string description,
           double weight,
           int value,
           int requiredLevel,
           Rarity rarity,
           int damage,
           Stats bonus);

    int damage() const;
    ItemType type() const override;
    Stats statBonus() const override;
    bool isEquippable() const override;
    bool canEquipTo(EquipmentSlot slot) const override;
    json::Value toJson() const override;
    std::string details() const override;

private:
    int damage_;
    Stats bonus_;
};

class Armor final : public Item {
public:
    Armor(std::string id,
          std::string name,
          std::string description,
          double weight,
          int value,
          int requiredLevel,
          Rarity rarity,
          EquipmentSlot slot,
          int armorRating,
          Stats bonus);

    EquipmentSlot slot() const;
    int armorRating() const;
    ItemType type() const override;
    Stats statBonus() const override;
    bool isEquippable() const override;
    bool canEquipTo(EquipmentSlot slot) const override;
    json::Value toJson() const override;
    std::string details() const override;

private:
    EquipmentSlot slot_;
    int armorRating_;
    Stats bonus_;
};

class Potion final : public Item {
public:
    Potion(std::string id,
           std::string name,
           std::string description,
           double weight,
           int value,
           int requiredLevel,
           Rarity rarity,
           int restoreHp,
           int restoreMana);

    int restoreHp() const;
    int restoreMana() const;
    ItemType type() const override;
    json::Value toJson() const override;
    std::string details() const override;

private:
    int restoreHp_;
    int restoreMana_;
};

class Accessory final : public Item {
public:
    Accessory(std::string id,
              std::string name,
              std::string description,
              double weight,
              int value,
              int requiredLevel,
              Rarity rarity,
              EquipmentSlot slot,
              Stats bonus);

    EquipmentSlot slot() const;
    ItemType type() const override;
    Stats statBonus() const override;
    bool isEquippable() const override;
    bool canEquipTo(EquipmentSlot slot) const override;
    json::Value toJson() const override;
    std::string details() const override;

private:
    EquipmentSlot slot_;
    Stats bonus_;
};

std::unique_ptr<Item> itemFromJson(const json::Value& value, std::string& error);

} // namespace rpg
