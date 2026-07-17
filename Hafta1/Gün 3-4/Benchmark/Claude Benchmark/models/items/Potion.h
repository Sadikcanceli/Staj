#pragma once

#include "Item.h"

/**
 * @file Potion.h
 * @brief İksir eşyası — kullanınca HP/Mana yeniler, slot'a takılmaz.
 */

namespace RPG {

class Potion : public Item
{
public:
    Potion();

    // -----------------------------------------------------------------------
    // Item arayüzü
    // -----------------------------------------------------------------------

    /** Potion'ın slot'a takılması anlamsızdır, None döner. */
    [[nodiscard]] EquipmentSlot getSlotType() const override
    {
        return EquipmentSlot::None;
    }

    /** Potion'ın pasif bonusu yoktur. */
    void applyBonus(Character& /*character*/) const override {}
    void removeBonus(Character& /*character*/) const override {}

    [[nodiscard]] QJsonObject toJson()  const override;
    void fromJson(const QJsonObject& json)    override;

    // -----------------------------------------------------------------------
    // Potion'a özel fonksiyon
    // -----------------------------------------------------------------------
    /**
     * @brief Potion'ı karakter üzerinde kullanır.
     *
     * HP ve Mana'yı maxHp/maxMana'yı aşmayacak şekilde yeniler.
     * @return Kullanım başarılıysa true (karakter zaten dolu ise false)
     */
    bool use(Character& character) const;

    // -----------------------------------------------------------------------
    // Getter/setter
    // -----------------------------------------------------------------------
    [[nodiscard]] int healAmount()   const { return m_healAmount; }
    [[nodiscard]] int manaRestore()  const { return m_manaRestore; }
    [[nodiscard]] int cooldown()     const { return m_cooldown; }

    void setHealAmount(int amount)   { m_healAmount = amount; }
    void setManaRestore(int amount)  { m_manaRestore = amount; }
    void setCooldown(int seconds)    { m_cooldown = seconds; }

private:
    int m_healAmount  = 0;
    int m_manaRestore = 0;
    int m_cooldown    = 0; ///< saniye cinsinden (UI gösterimi için)
};

} // namespace RPG
