#pragma once

#include <QString>

/**
 * @file Enums.h
 * @brief Proje genelinde kullanılan enum tanımları.
 *
 * Magic number kullanımını önlemek ve tip güvenliği sağlamak amacıyla
 * tüm sabit kategoriler burada merkezi olarak tanımlanmıştır.
 */

namespace RPG {

// ---------------------------------------------------------------------------
// Karakter sınıfı
// ---------------------------------------------------------------------------
enum class CharacterClass {
    Warrior,
    Mage,
    Archer
};

// ---------------------------------------------------------------------------
// Eşya nadirliği
// ---------------------------------------------------------------------------
enum class Rarity {
    Common,
    Uncommon,
    Rare,
    Epic,
    Legendary
};

// ---------------------------------------------------------------------------
// Ekipman slotları — her slot yalnızca belirli eşya tiplerine kabul eder
// ---------------------------------------------------------------------------
enum class EquipmentSlot {
    Weapon,
    Helmet,
    Chest,
    Gloves,
    Boots,
    Ring1,
    Ring2,
    Necklace,
    None   // Envanterde ama takılı değil (örn. Potion)
};

// ---------------------------------------------------------------------------
// Eşya türü — JSON serialize/deserialize ve factory için
// ---------------------------------------------------------------------------
enum class ItemType {
    Weapon,
    Armor,
    Potion,
    Accessory
};

// ---------------------------------------------------------------------------
// Zırh alt tipi — hangi slota takılabileceğini belirler
// ---------------------------------------------------------------------------
enum class ArmorSlot {
    Helmet,
    Chest,
    Gloves,
    Boots
};

// ---------------------------------------------------------------------------
// Aksesuar alt tipi — hangi slota takılabileceğini belirler
// ---------------------------------------------------------------------------
enum class AccessorySlot {
    Ring,
    Necklace
};

// ---------------------------------------------------------------------------
// Yardımcı dönüşüm fonksiyonları
// ---------------------------------------------------------------------------

inline QString characterClassToString(CharacterClass cls)
{
    switch (cls) {
    case CharacterClass::Warrior: return QStringLiteral("Warrior");
    case CharacterClass::Mage:    return QStringLiteral("Mage");
    case CharacterClass::Archer:  return QStringLiteral("Archer");
    }
    return QStringLiteral("Unknown");
}

inline CharacterClass characterClassFromString(const QString& str)
{
    if (str == QStringLiteral("Mage"))   return CharacterClass::Mage;
    if (str == QStringLiteral("Archer")) return CharacterClass::Archer;
    return CharacterClass::Warrior;
}

inline QString rarityToString(Rarity rarity)
{
    switch (rarity) {
    case Rarity::Common:    return QStringLiteral("Common");
    case Rarity::Uncommon:  return QStringLiteral("Uncommon");
    case Rarity::Rare:      return QStringLiteral("Rare");
    case Rarity::Epic:      return QStringLiteral("Epic");
    case Rarity::Legendary: return QStringLiteral("Legendary");
    }
    return QStringLiteral("Common");
}

inline Rarity rarityFromString(const QString& str)
{
    if (str == QStringLiteral("Uncommon"))  return Rarity::Uncommon;
    if (str == QStringLiteral("Rare"))      return Rarity::Rare;
    if (str == QStringLiteral("Epic"))      return Rarity::Epic;
    if (str == QStringLiteral("Legendary")) return Rarity::Legendary;
    return Rarity::Common;
}

inline QString equipmentSlotToString(EquipmentSlot slot)
{
    switch (slot) {
    case EquipmentSlot::Weapon:   return QStringLiteral("Weapon");
    case EquipmentSlot::Helmet:   return QStringLiteral("Helmet");
    case EquipmentSlot::Chest:    return QStringLiteral("Chest");
    case EquipmentSlot::Gloves:   return QStringLiteral("Gloves");
    case EquipmentSlot::Boots:    return QStringLiteral("Boots");
    case EquipmentSlot::Ring1:    return QStringLiteral("Ring1");
    case EquipmentSlot::Ring2:    return QStringLiteral("Ring2");
    case EquipmentSlot::Necklace: return QStringLiteral("Necklace");
    case EquipmentSlot::None:     return QStringLiteral("None");
    }
    return QStringLiteral("None");
}

inline EquipmentSlot equipmentSlotFromString(const QString& str)
{
    if (str == QStringLiteral("Weapon"))   return EquipmentSlot::Weapon;
    if (str == QStringLiteral("Helmet"))   return EquipmentSlot::Helmet;
    if (str == QStringLiteral("Chest"))    return EquipmentSlot::Chest;
    if (str == QStringLiteral("Gloves"))   return EquipmentSlot::Gloves;
    if (str == QStringLiteral("Boots"))    return EquipmentSlot::Boots;
    if (str == QStringLiteral("Ring1"))    return EquipmentSlot::Ring1;
    if (str == QStringLiteral("Ring2"))    return EquipmentSlot::Ring2;
    if (str == QStringLiteral("Necklace")) return EquipmentSlot::Necklace;
    return EquipmentSlot::None;
}

inline QString itemTypeToString(ItemType type)
{
    switch (type) {
    case ItemType::Weapon:    return QStringLiteral("Weapon");
    case ItemType::Armor:     return QStringLiteral("Armor");
    case ItemType::Potion:    return QStringLiteral("Potion");
    case ItemType::Accessory: return QStringLiteral("Accessory");
    }
    return QStringLiteral("Weapon");
}

inline ItemType itemTypeFromString(const QString& str)
{
    if (str == QStringLiteral("Armor"))     return ItemType::Armor;
    if (str == QStringLiteral("Potion"))    return ItemType::Potion;
    if (str == QStringLiteral("Accessory")) return ItemType::Accessory;
    return ItemType::Weapon;
}

inline QString armorSlotToString(ArmorSlot slot)
{
    switch (slot) {
    case ArmorSlot::Helmet:  return QStringLiteral("Helmet");
    case ArmorSlot::Chest:   return QStringLiteral("Chest");
    case ArmorSlot::Gloves:  return QStringLiteral("Gloves");
    case ArmorSlot::Boots:   return QStringLiteral("Boots");
    }
    return QStringLiteral("Chest");
}

inline ArmorSlot armorSlotFromString(const QString& str)
{
    if (str == QStringLiteral("Helmet")) return ArmorSlot::Helmet;
    if (str == QStringLiteral("Gloves")) return ArmorSlot::Gloves;
    if (str == QStringLiteral("Boots"))  return ArmorSlot::Boots;
    return ArmorSlot::Chest;
}

inline QString accessorySlotToString(AccessorySlot slot)
{
    switch (slot) {
    case AccessorySlot::Ring:     return QStringLiteral("Ring");
    case AccessorySlot::Necklace: return QStringLiteral("Necklace");
    }
    return QStringLiteral("Ring");
}

inline AccessorySlot accessorySlotFromString(const QString& str)
{
    if (str == QStringLiteral("Necklace")) return AccessorySlot::Necklace;
    return AccessorySlot::Ring;
}

} // namespace RPG
