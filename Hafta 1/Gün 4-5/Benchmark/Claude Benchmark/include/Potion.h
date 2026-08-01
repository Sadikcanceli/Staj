#pragma once
#include "Item.h"

namespace RPG {

class Potion : public Item {
public:
    Potion();

    // Slot'a takılamaz, None döner
    [[nodiscard]] EquipmentSlot getSlotType() const override { return EquipmentSlot::None; }
    void applyBonus(Character&)  const override {}
    void removeBonus(Character&) const override {}

    [[nodiscard]] JsonValue toJson()  const override;
    void fromJson(const JsonValue& jv)      override;

    /**
     * @brief Potion'ı kullanır; HP ve Mana'yı yeniler.
     * @return Karakter zaten dolu ise false
     */
    bool use(Character& ch) const;

    [[nodiscard]] int healAmount()  const { return m_healAmount; }
    [[nodiscard]] int manaRestore() const { return m_manaRestore; }
    [[nodiscard]] int cooldown()    const { return m_cooldown; }

    void setHealAmount(int v)  { m_healAmount = v; }
    void setManaRestore(int v) { m_manaRestore = v; }
    void setCooldown(int v)    { m_cooldown = v; }

private:
    int m_healAmount  = 0;
    int m_manaRestore = 0;
    int m_cooldown    = 0;
};

} // namespace RPG
