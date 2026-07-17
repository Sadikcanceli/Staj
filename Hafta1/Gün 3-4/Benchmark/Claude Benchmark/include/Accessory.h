#pragma once
#include "Item.h"
#include "Stats.h"

namespace RPG {

class Accessory : public Item {
public:
    explicit Accessory(AccessorySlot slot = AccessorySlot::Ring);

    void applyBonus(Character& ch)  const override;
    void removeBonus(Character& ch) const override;
    [[nodiscard]] EquipmentSlot getSlotType() const override;
    [[nodiscard]] JsonValue toJson()           const override;
    void fromJson(const JsonValue& jv)               override;

    [[nodiscard]] Stats         statBonuses()   const { return m_statBonuses; }
    [[nodiscard]] std::string   passiveEffect() const { return m_passiveEffect; }
    [[nodiscard]] AccessorySlot accessorySlot() const { return m_accessorySlot; }

    void setStatBonuses(const Stats& b)          { m_statBonuses = b; }
    void setPassiveEffect(const std::string& e)  { m_passiveEffect = e; }
    void setAccessorySlot(AccessorySlot s)        { m_accessorySlot = s; }

private:
    Stats         m_statBonuses;
    std::string   m_passiveEffect;
    AccessorySlot m_accessorySlot = AccessorySlot::Ring;
};

} // namespace RPG
