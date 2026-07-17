#pragma once
#include "Item.h"

namespace RPG {

class Weapon : public Item {
public:
    Weapon();

    void applyBonus(Character& ch)  const override;
    void removeBonus(Character& ch) const override;
    [[nodiscard]] EquipmentSlot getSlotType() const override { return EquipmentSlot::Weapon; }
    [[nodiscard]] JsonValue toJson()           const override;
    void fromJson(const JsonValue& jv)               override;

    [[nodiscard]] int    attackBonus()    const { return m_attackBonus; }
    [[nodiscard]] double criticalChance() const { return m_criticalChance; }
    [[nodiscard]] double attackSpeed()    const { return m_attackSpeed; }

    void setAttackBonus(int v)        { m_attackBonus = v; }
    void setCriticalChance(double v)  { m_criticalChance = v; }
    void setAttackSpeed(double v)     { m_attackSpeed = v; }

private:
    int    m_attackBonus    = 0;
    double m_criticalChance = 0.0;
    double m_attackSpeed    = 1.0;
};

} // namespace RPG
