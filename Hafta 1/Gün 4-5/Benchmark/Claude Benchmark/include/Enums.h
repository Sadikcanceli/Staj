#pragma once

#include <string>
#include <stdexcept>

/**
 * @file Enums.h
 * @brief Proje genelindeki enum tanımları ve yardımcı dönüşüm fonksiyonları.
 *        Qt bağımlılığı yoktur; yalnızca std::string kullanılır.
 */

namespace RPG {

enum class CharacterClass { Warrior, Mage, Archer };
enum class Rarity          { Common, Uncommon, Rare, Epic, Legendary };
enum class EquipmentSlot   { Weapon, Helmet, Chest, Gloves, Boots, Ring1, Ring2, Necklace, None };
enum class ItemType        { Weapon, Armor, Potion, Accessory };
enum class ArmorSlot       { Helmet, Chest, Gloves, Boots };
enum class AccessorySlot   { Ring, Necklace };

// ---------------------------------------------------------------------------
// CharacterClass
// ---------------------------------------------------------------------------
inline std::string toString(CharacterClass c) {
    switch (c) {
    case CharacterClass::Warrior: return "Warrior";
    case CharacterClass::Mage:    return "Mage";
    case CharacterClass::Archer:  return "Archer";
    }
    return "Warrior";
}
inline CharacterClass characterClassFromString(const std::string& s) {
    if (s == "Mage")   return CharacterClass::Mage;
    if (s == "Archer") return CharacterClass::Archer;
    return CharacterClass::Warrior;
}

// ---------------------------------------------------------------------------
// Rarity
// ---------------------------------------------------------------------------
inline std::string toString(Rarity r) {
    switch (r) {
    case Rarity::Common:    return "Common";
    case Rarity::Uncommon:  return "Uncommon";
    case Rarity::Rare:      return "Rare";
    case Rarity::Epic:      return "Epic";
    case Rarity::Legendary: return "Legendary";
    }
    return "Common";
}
inline Rarity rarityFromString(const std::string& s) {
    if (s == "Uncommon")  return Rarity::Uncommon;
    if (s == "Rare")      return Rarity::Rare;
    if (s == "Epic")      return Rarity::Epic;
    if (s == "Legendary") return Rarity::Legendary;
    return Rarity::Common;
}
// ANSI renk kodu (terminal renkli gösterim)
inline std::string rarityColor(Rarity r) {
    switch (r) {
    case Rarity::Common:    return "\033[37m";   // beyaz
    case Rarity::Uncommon:  return "\033[32m";   // yeşil
    case Rarity::Rare:      return "\033[34m";   // mavi
    case Rarity::Epic:      return "\033[35m";   // mor
    case Rarity::Legendary: return "\033[33m";   // turuncu/sarı
    }
    return "\033[0m";
}
constexpr const char* ANSI_RESET  = "\033[0m";
constexpr const char* ANSI_BOLD   = "\033[1m";
constexpr const char* ANSI_CYAN   = "\033[36m";
constexpr const char* ANSI_YELLOW = "\033[33m";
constexpr const char* ANSI_GREEN  = "\033[32m";
constexpr const char* ANSI_RED    = "\033[31m";

// ---------------------------------------------------------------------------
// EquipmentSlot
// ---------------------------------------------------------------------------
inline std::string toString(EquipmentSlot s) {
    switch (s) {
    case EquipmentSlot::Weapon:   return "Weapon";
    case EquipmentSlot::Helmet:   return "Helmet";
    case EquipmentSlot::Chest:    return "Chest";
    case EquipmentSlot::Gloves:   return "Gloves";
    case EquipmentSlot::Boots:    return "Boots";
    case EquipmentSlot::Ring1:    return "Ring1";
    case EquipmentSlot::Ring2:    return "Ring2";
    case EquipmentSlot::Necklace: return "Necklace";
    case EquipmentSlot::None:     return "None";
    }
    return "None";
}
inline EquipmentSlot equipmentSlotFromString(const std::string& s) {
    if (s == "Weapon")   return EquipmentSlot::Weapon;
    if (s == "Helmet")   return EquipmentSlot::Helmet;
    if (s == "Chest")    return EquipmentSlot::Chest;
    if (s == "Gloves")   return EquipmentSlot::Gloves;
    if (s == "Boots")    return EquipmentSlot::Boots;
    if (s == "Ring1")    return EquipmentSlot::Ring1;
    if (s == "Ring2")    return EquipmentSlot::Ring2;
    if (s == "Necklace") return EquipmentSlot::Necklace;
    return EquipmentSlot::None;
}

// ---------------------------------------------------------------------------
// ItemType
// ---------------------------------------------------------------------------
inline std::string toString(ItemType t) {
    switch (t) {
    case ItemType::Weapon:    return "Weapon";
    case ItemType::Armor:     return "Armor";
    case ItemType::Potion:    return "Potion";
    case ItemType::Accessory: return "Accessory";
    }
    return "Weapon";
}
inline ItemType itemTypeFromString(const std::string& s) {
    if (s == "Armor")     return ItemType::Armor;
    if (s == "Potion")    return ItemType::Potion;
    if (s == "Accessory") return ItemType::Accessory;
    return ItemType::Weapon;
}

// ---------------------------------------------------------------------------
// ArmorSlot
// ---------------------------------------------------------------------------
inline std::string toString(ArmorSlot s) {
    switch (s) {
    case ArmorSlot::Helmet: return "Helmet";
    case ArmorSlot::Chest:  return "Chest";
    case ArmorSlot::Gloves: return "Gloves";
    case ArmorSlot::Boots:  return "Boots";
    }
    return "Chest";
}
inline ArmorSlot armorSlotFromString(const std::string& s) {
    if (s == "Helmet") return ArmorSlot::Helmet;
    if (s == "Gloves") return ArmorSlot::Gloves;
    if (s == "Boots")  return ArmorSlot::Boots;
    return ArmorSlot::Chest;
}

// ---------------------------------------------------------------------------
// AccessorySlot
// ---------------------------------------------------------------------------
inline std::string toString(AccessorySlot s) {
    switch (s) {
    case AccessorySlot::Ring:     return "Ring";
    case AccessorySlot::Necklace: return "Necklace";
    }
    return "Ring";
}
inline AccessorySlot accessorySlotFromString(const std::string& s) {
    if (s == "Necklace") return AccessorySlot::Necklace;
    return AccessorySlot::Ring;
}

} // namespace RPG
