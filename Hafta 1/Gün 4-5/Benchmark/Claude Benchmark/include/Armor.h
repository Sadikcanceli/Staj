#pragma once
#include "Item.h"

namespace RPG {

class Armor : public Item {
public:
    explicit Armor(ArmorSlot slot = ArmorSlot::Chest);

    void applyBonus(Character& ch)  const override;
    void removeBonus(Character& ch) const override;
    [[nodiscard]] EquipmentSlot getSlotType() const override;
    [[nodiscard]] JsonValue toJson()           const override;
    void fromJson(const JsonValue& jv)               override;

    [[nodiscard]] int      defenseBonus()    const { return m_defenseBonus; }
    [[nodiscard]] int      magicResistance() const { return m_magicResistance; }
    [[nodiscard]] int      durability()      const { return m_durability; }
    [[nodiscard]] ArmorSlot armorSlot()      const { return m_armorSlot; }

    void setDefenseBonus(int v)       { m_defenseBonus = v; }
    void setMagicResistance(int v)    { m_magicResistance = v; }
    void setDurability(int v)         { m_durability = v; }
    void setArmorSlot(ArmorSlot s)    { m_armorSlot = s; }

private:
    int      m_defenseBonus    = 0;
    int      m_magicResistance = 0;
    int      m_durability      = 100;
    ArmorSlot m_armorSlot      = ArmorSlot::Chest;
};

} // namespace RPG
