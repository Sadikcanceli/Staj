#pragma once

#include "Item.h"

/**
 * @file Weapon.h
 * @brief Silah eşyası — Weapon slotuna takılır.
 */

namespace RPG {

class Weapon : public Item
{
public:
    Weapon();

    // -----------------------------------------------------------------------
    // Item arayüzü
    // -----------------------------------------------------------------------
    void applyBonus(Character& character) const override;
    void removeBonus(Character& character) const override;

    [[nodiscard]] EquipmentSlot getSlotType() const override
    {
        return EquipmentSlot::Weapon;
    }

    [[nodiscard]] QJsonObject toJson()        const override;
    void fromJson(const QJsonObject& json)          override;

    // -----------------------------------------------------------------------
    // Weapon'a özel getter/setter'lar
    // -----------------------------------------------------------------------
    [[nodiscard]] int    attackBonus()    const { return m_attackBonus; }
    [[nodiscard]] double criticalChance() const { return m_criticalChance; }
    [[nodiscard]] double attackSpeed()    const { return m_attackSpeed; }

    void setAttackBonus(int bonus)           { m_attackBonus = bonus; }
    void setCriticalChance(double chance)    { m_criticalChance = chance; }
    void setAttackSpeed(double speed)        { m_attackSpeed = speed; }

private:
    int    m_attackBonus    = 0;
    double m_criticalChance = 0.0;  ///< 0.0 – 1.0 arası
    double m_attackSpeed    = 1.0;  ///< 1.0 = normal hız
};

} // namespace RPG
