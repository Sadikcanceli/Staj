#pragma once

#include "Item.h"
#include "../character/Stats.h"
#include "../../common/Enums.h"

/**
 * @file Accessory.h
 * @brief Aksesuar eşyası — Ring veya Necklace slotuna takılır.
 *
 * Stat bonusları Stats struct'ı aracılığıyla uygulanır; bu sayede
 * yeni bir stat eklendiğinde Item/Character kodu değişmez, sadece Stats genişler.
 */

namespace RPG {

class Accessory : public Item
{
public:
    explicit Accessory(AccessorySlot slot = AccessorySlot::Ring);

    // -----------------------------------------------------------------------
    // Item arayüzü
    // -----------------------------------------------------------------------
    void applyBonus(Character& character) const override;
    void removeBonus(Character& character) const override;

    [[nodiscard]] EquipmentSlot getSlotType() const override;

    [[nodiscard]] QJsonObject toJson()  const override;
    void fromJson(const QJsonObject& json)    override;

    // -----------------------------------------------------------------------
    // Accessory'e özel getter/setter
    // -----------------------------------------------------------------------
    [[nodiscard]] Stats         statBonuses()    const { return m_statBonuses; }
    [[nodiscard]] QString       passiveEffect()  const { return m_passiveEffect; }
    [[nodiscard]] AccessorySlot accessorySlot()  const { return m_accessorySlot; }

    void setStatBonuses(const Stats& bonuses)        { m_statBonuses = bonuses; }
    void setPassiveEffect(const QString& effect)     { m_passiveEffect = effect; }
    void setAccessorySlot(AccessorySlot slot)        { m_accessorySlot = slot; }

private:
    Stats         m_statBonuses;
    QString       m_passiveEffect;
    AccessorySlot m_accessorySlot = AccessorySlot::Ring;
};

} // namespace RPG
