#pragma once

#include "Item.h"
#include "../../common/Enums.h"

/**
 * @file Armor.h
 * @brief Zırh eşyası — Helmet/Chest/Gloves/Boots slotlarından birine takılır.
 */

namespace RPG {

class Armor : public Item
{
public:
    explicit Armor(ArmorSlot slot = ArmorSlot::Chest);

    // -----------------------------------------------------------------------
    // Item arayüzü
    // -----------------------------------------------------------------------
    void applyBonus(Character& character) const override;
    void removeBonus(Character& character) const override;

    [[nodiscard]] EquipmentSlot getSlotType() const override;

    [[nodiscard]] QJsonObject toJson()        const override;
    void fromJson(const QJsonObject& json)          override;

    // -----------------------------------------------------------------------
    // Armor'a özel getter/setter'lar
    // -----------------------------------------------------------------------
    [[nodiscard]] int       defenseBonus()     const { return m_defenseBonus; }
    [[nodiscard]] int       magicResistance()  const { return m_magicResistance; }
    [[nodiscard]] int       durability()       const { return m_durability; }
    [[nodiscard]] ArmorSlot armorSlot()        const { return m_armorSlot; }

    void setDefenseBonus(int bonus)           { m_defenseBonus = bonus; }
    void setMagicResistance(int resistance)   { m_magicResistance = resistance; }
    void setDurability(int durability)        { m_durability = durability; }
    void setArmorSlot(ArmorSlot slot)         { m_armorSlot = slot; }

private:
    int       m_defenseBonus    = 0;
    int       m_magicResistance = 0;
    int       m_durability      = 100;
    ArmorSlot m_armorSlot       = ArmorSlot::Chest;
};

} // namespace RPG
