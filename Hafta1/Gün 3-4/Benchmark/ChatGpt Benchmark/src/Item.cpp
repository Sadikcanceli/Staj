#include "Item.h"

#include <algorithm>
#include <cctype>
#include <sstream>
#include <utility>

namespace rpg {
namespace {

std::string lower(std::string value)
{
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char ch) {
        return static_cast<char>(std::tolower(ch));
    });
    return value;
}

bool getString(const json::Value::Object& object, const std::string& key, std::string& output)
{
    const auto it = object.find(key);
    if (it == object.end() || !it->second.isString()) {
        return false;
    }
    output = it->second.asString();
    return true;
}

bool getNumber(const json::Value::Object& object, const std::string& key, double& output)
{
    const auto it = object.find(key);
    if (it == object.end() || !it->second.isNumber()) {
        return false;
    }
    output = it->second.asNumber();
    return true;
}

json::Value statsToJson(const Stats& stats)
{
    return json::Value(json::Value::Object{
        {"hp", json::Value(static_cast<double>(stats.hp))},
        {"mana", json::Value(static_cast<double>(stats.mana))},
        {"strength", json::Value(static_cast<double>(stats.strength))},
        {"dexterity", json::Value(static_cast<double>(stats.dexterity))},
        {"intelligence", json::Value(static_cast<double>(stats.intelligence))},
        {"defense", json::Value(static_cast<double>(stats.defense))},
    });
}

bool statsFromJson(const json::Value& value, Stats& stats)
{
    if (!value.isObject()) {
        return false;
    }
    const auto& object = value.asObject();
    double hp = 0.0;
    double mana = 0.0;
    double strength = 0.0;
    double dexterity = 0.0;
    double intelligence = 0.0;
    double defense = 0.0;
    if (!getNumber(object, "hp", hp) || !getNumber(object, "mana", mana)
        || !getNumber(object, "strength", strength) || !getNumber(object, "dexterity", dexterity)
        || !getNumber(object, "intelligence", intelligence) || !getNumber(object, "defense", defense)) {
        return false;
    }
    stats = {static_cast<int>(hp),
             static_cast<int>(mana),
             static_cast<int>(strength),
             static_cast<int>(dexterity),
             static_cast<int>(intelligence),
             static_cast<int>(defense)};
    return true;
}

std::string statsLine(const Stats& stats)
{
    std::ostringstream out;
    out << "HP " << stats.hp << ", Mana " << stats.mana << ", STR " << stats.strength << ", DEX " << stats.dexterity
        << ", INT " << stats.intelligence << ", DEF " << stats.defense;
    return out.str();
}

} // namespace

std::string toString(ItemType type)
{
    switch (type) {
    case ItemType::Weapon: return "Weapon";
    case ItemType::Armor: return "Armor";
    case ItemType::Potion: return "Potion";
    case ItemType::Accessory: return "Accessory";
    }
    return "Unknown";
}

std::string toString(EquipmentSlot slot)
{
    switch (slot) {
    case EquipmentSlot::Weapon: return "Weapon";
    case EquipmentSlot::Helmet: return "Helmet";
    case EquipmentSlot::Chest: return "Chest";
    case EquipmentSlot::Gloves: return "Gloves";
    case EquipmentSlot::Boots: return "Boots";
    case EquipmentSlot::Ring1: return "Ring1";
    case EquipmentSlot::Ring2: return "Ring2";
    case EquipmentSlot::Necklace: return "Necklace";
    }
    return "Unknown";
}

std::string toString(Rarity rarity)
{
    switch (rarity) {
    case Rarity::Common: return "Common";
    case Rarity::Uncommon: return "Uncommon";
    case Rarity::Rare: return "Rare";
    case Rarity::Epic: return "Epic";
    case Rarity::Legendary: return "Legendary";
    }
    return "Unknown";
}

bool itemTypeFromString(const std::string& value, ItemType& type)
{
    const std::string normalized = lower(value);
    if (normalized == "weapon") {
        type = ItemType::Weapon;
        return true;
    }
    if (normalized == "armor") {
        type = ItemType::Armor;
        return true;
    }
    if (normalized == "potion") {
        type = ItemType::Potion;
        return true;
    }
    if (normalized == "accessory") {
        type = ItemType::Accessory;
        return true;
    }
    return false;
}

bool equipmentSlotFromString(const std::string& value, EquipmentSlot& slot)
{
    const std::string normalized = lower(value);
    if (normalized == "weapon") {
        slot = EquipmentSlot::Weapon;
    } else if (normalized == "helmet") {
        slot = EquipmentSlot::Helmet;
    } else if (normalized == "chest") {
        slot = EquipmentSlot::Chest;
    } else if (normalized == "gloves") {
        slot = EquipmentSlot::Gloves;
    } else if (normalized == "boots") {
        slot = EquipmentSlot::Boots;
    } else if (normalized == "ring1") {
        slot = EquipmentSlot::Ring1;
    } else if (normalized == "ring2") {
        slot = EquipmentSlot::Ring2;
    } else if (normalized == "necklace") {
        slot = EquipmentSlot::Necklace;
    } else {
        return false;
    }
    return true;
}

bool rarityFromString(const std::string& value, Rarity& rarity)
{
    const std::string normalized = lower(value);
    if (normalized == "common") {
        rarity = Rarity::Common;
    } else if (normalized == "uncommon") {
        rarity = Rarity::Uncommon;
    } else if (normalized == "rare") {
        rarity = Rarity::Rare;
    } else if (normalized == "epic") {
        rarity = Rarity::Epic;
    } else if (normalized == "legendary") {
        rarity = Rarity::Legendary;
    } else {
        return false;
    }
    return true;
}

Item::Item(std::string id, std::string name, std::string description, double weight, int value, int requiredLevel, Rarity rarity)
    : id_(std::move(id))
    , name_(std::move(name))
    , description_(std::move(description))
    , weight_(weight)
    , value_(value)
    , requiredLevel_(requiredLevel)
    , rarity_(rarity)
{
}

const std::string& Item::id() const { return id_; }
const std::string& Item::name() const { return name_; }
const std::string& Item::description() const { return description_; }
double Item::weight() const { return weight_; }
int Item::value() const { return value_; }
int Item::requiredLevel() const { return requiredLevel_; }
Rarity Item::rarity() const { return rarity_; }
Stats Item::statBonus() const { return {}; }
bool Item::isEquippable() const { return false; }
bool Item::canEquipTo(EquipmentSlot) const { return false; }

std::string Item::details() const
{
    std::ostringstream out;
    out << name_ << " [" << toString(type()) << ", " << toString(rarity_) << "]\n"
        << description_ << "\nWeight: " << weight_ << ", Value: " << value_ << ", Required Level: " << requiredLevel_;
    return out.str();
}

json::Value::Object Item::baseJson() const
{
    return {
        {"id", json::Value(id_)},
        {"name", json::Value(name_)},
        {"description", json::Value(description_)},
        {"weight", json::Value(weight_)},
        {"value", json::Value(static_cast<double>(value_))},
        {"requiredLevel", json::Value(static_cast<double>(requiredLevel_))},
        {"rarity", json::Value(toString(rarity_))},
        {"type", json::Value(toString(type()))},
    };
}

Weapon::Weapon(std::string id, std::string name, std::string description, double weight, int value, int requiredLevel, Rarity rarity, int damage, Stats bonus)
    : Item(std::move(id), std::move(name), std::move(description), weight, value, requiredLevel, rarity)
    , damage_(damage)
    , bonus_(bonus)
{
}

int Weapon::damage() const { return damage_; }
ItemType Weapon::type() const { return ItemType::Weapon; }
Stats Weapon::statBonus() const
{
    Stats stats = bonus_;
    stats.strength += damage_;
    return stats;
}
bool Weapon::isEquippable() const { return true; }
bool Weapon::canEquipTo(EquipmentSlot slot) const { return slot == EquipmentSlot::Weapon; }
json::Value Weapon::toJson() const
{
    auto object = baseJson();
    object["damage"] = json::Value(static_cast<double>(damage_));
    object["bonus"] = statsToJson(bonus_);
    return json::Value(std::move(object));
}
std::string Weapon::details() const
{
    return Item::details() + "\nDamage: " + std::to_string(damage_) + "\nBonus: " + statsLine(statBonus());
}

Armor::Armor(std::string id, std::string name, std::string description, double weight, int value, int requiredLevel, Rarity rarity, EquipmentSlot slot, int armorRating, Stats bonus)
    : Item(std::move(id), std::move(name), std::move(description), weight, value, requiredLevel, rarity)
    , slot_(slot)
    , armorRating_(armorRating)
    , bonus_(bonus)
{
}

EquipmentSlot Armor::slot() const { return slot_; }
int Armor::armorRating() const { return armorRating_; }
ItemType Armor::type() const { return ItemType::Armor; }
Stats Armor::statBonus() const
{
    Stats stats = bonus_;
    stats.defense += armorRating_;
    return stats;
}
bool Armor::isEquippable() const { return true; }
bool Armor::canEquipTo(EquipmentSlot slot) const { return slot == slot_; }
json::Value Armor::toJson() const
{
    auto object = baseJson();
    object["slot"] = json::Value(toString(slot_));
    object["armorRating"] = json::Value(static_cast<double>(armorRating_));
    object["bonus"] = statsToJson(bonus_);
    return json::Value(std::move(object));
}
std::string Armor::details() const
{
    return Item::details() + "\nSlot: " + toString(slot_) + "\nArmor Rating: " + std::to_string(armorRating_)
        + "\nBonus: " + statsLine(statBonus());
}

Potion::Potion(std::string id, std::string name, std::string description, double weight, int value, int requiredLevel, Rarity rarity, int restoreHp, int restoreMana)
    : Item(std::move(id), std::move(name), std::move(description), weight, value, requiredLevel, rarity)
    , restoreHp_(restoreHp)
    , restoreMana_(restoreMana)
{
}

int Potion::restoreHp() const { return restoreHp_; }
int Potion::restoreMana() const { return restoreMana_; }
ItemType Potion::type() const { return ItemType::Potion; }
json::Value Potion::toJson() const
{
    auto object = baseJson();
    object["restoreHp"] = json::Value(static_cast<double>(restoreHp_));
    object["restoreMana"] = json::Value(static_cast<double>(restoreMana_));
    return json::Value(std::move(object));
}
std::string Potion::details() const
{
    return Item::details() + "\nRestores HP: " + std::to_string(restoreHp_) + "\nRestores Mana: " + std::to_string(restoreMana_);
}

Accessory::Accessory(std::string id, std::string name, std::string description, double weight, int value, int requiredLevel, Rarity rarity, EquipmentSlot slot, Stats bonus)
    : Item(std::move(id), std::move(name), std::move(description), weight, value, requiredLevel, rarity)
    , slot_(slot)
    , bonus_(bonus)
{
}

EquipmentSlot Accessory::slot() const { return slot_; }
ItemType Accessory::type() const { return ItemType::Accessory; }
Stats Accessory::statBonus() const { return bonus_; }
bool Accessory::isEquippable() const { return true; }
bool Accessory::canEquipTo(EquipmentSlot slot) const
{
    if (slot_ == EquipmentSlot::Ring1) {
        return slot == EquipmentSlot::Ring1 || slot == EquipmentSlot::Ring2;
    }
    return slot == slot_;
}
json::Value Accessory::toJson() const
{
    auto object = baseJson();
    object["slot"] = json::Value(toString(slot_));
    object["bonus"] = statsToJson(bonus_);
    return json::Value(std::move(object));
}
std::string Accessory::details() const
{
    return Item::details() + "\nSlot: " + toString(slot_) + "\nBonus: " + statsLine(statBonus());
}

std::unique_ptr<Item> itemFromJson(const json::Value& value, std::string& error)
{
    if (!value.isObject()) {
        error = "Item must be a JSON object.";
        return nullptr;
    }

    const auto& object = value.asObject();
    std::string id;
    std::string name;
    std::string description;
    std::string typeText;
    std::string rarityText;
    double weight = 0.0;
    double itemValue = 0.0;
    double requiredLevel = 0.0;
    if (!getString(object, "id", id) || !getString(object, "name", name) || !getString(object, "description", description)
        || !getString(object, "type", typeText) || !getString(object, "rarity", rarityText) || !getNumber(object, "weight", weight)
        || !getNumber(object, "value", itemValue) || !getNumber(object, "requiredLevel", requiredLevel)) {
        error = "Item has missing or invalid base fields.";
        return nullptr;
    }

    ItemType itemType;
    Rarity rarity;
    if (!itemTypeFromString(typeText, itemType) || !rarityFromString(rarityText, rarity)) {
        error = "Item has invalid type or rarity.";
        return nullptr;
    }
    if (id.empty() || name.empty() || weight < 0.0 || itemValue < 0.0 || requiredLevel < 1.0) {
        error = "Item has invalid base values.";
        return nullptr;
    }

    Stats bonus;
    const auto bonusIt = object.find("bonus");
    if (bonusIt != object.end() && !statsFromJson(bonusIt->second, bonus)) {
        error = "Item has invalid bonus stats.";
        return nullptr;
    }

    if (itemType == ItemType::Weapon) {
        double damage = 0.0;
        if (!getNumber(object, "damage", damage) || damage < 0.0) {
            error = "Weapon has invalid damage.";
            return nullptr;
        }
        return std::make_unique<Weapon>(id, name, description, weight, static_cast<int>(itemValue), static_cast<int>(requiredLevel), rarity, static_cast<int>(damage), bonus);
    }

    if (itemType == ItemType::Armor) {
        std::string slotText;
        double armorRating = 0.0;
        EquipmentSlot slot;
        if (!getString(object, "slot", slotText) || !equipmentSlotFromString(slotText, slot)
            || !getNumber(object, "armorRating", armorRating) || armorRating < 0.0) {
            error = "Armor has invalid slot or armor rating.";
            return nullptr;
        }
        return std::make_unique<Armor>(id, name, description, weight, static_cast<int>(itemValue), static_cast<int>(requiredLevel), rarity, slot, static_cast<int>(armorRating), bonus);
    }

    if (itemType == ItemType::Potion) {
        double restoreHp = 0.0;
        double restoreMana = 0.0;
        if (!getNumber(object, "restoreHp", restoreHp) || !getNumber(object, "restoreMana", restoreMana)
            || restoreHp < 0.0 || restoreMana < 0.0) {
            error = "Potion has invalid restore values.";
            return nullptr;
        }
        return std::make_unique<Potion>(id, name, description, weight, static_cast<int>(itemValue), static_cast<int>(requiredLevel), rarity, static_cast<int>(restoreHp), static_cast<int>(restoreMana));
    }

    std::string slotText;
    EquipmentSlot slot;
    if (!getString(object, "slot", slotText) || !equipmentSlotFromString(slotText, slot)) {
        error = "Accessory has invalid slot.";
        return nullptr;
    }
    return std::make_unique<Accessory>(id, name, description, weight, static_cast<int>(itemValue), static_cast<int>(requiredLevel), rarity, slot, bonus);
}

} // namespace rpg
