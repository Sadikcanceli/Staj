#pragma once

#include <map>
#include <memory>
#include <QJsonObject>
#include "../../common/Enums.h"
#include "../../common/ValidationResult.h"

/**
 * @file EquipmentSlots.h
 * @brief Sekiz ekipman slotunu yöneten sınıf.
 *
 * Tek sorumluluk: Hangi slotta hangi eşyanın takılı olduğunu izler.
 * Bonus uygulama ise Character üzerinden yapılır (SRP).
 */

namespace RPG {

class Item;
class Character;

class EquipmentSlots
{
public:
    EquipmentSlots() = default;

    // -----------------------------------------------------------------------
    // Ekipman işlemleri
    // -----------------------------------------------------------------------

    /**
     * @brief Belirtilen slota eşya takılmaya çalışılır.
     *
     * Validasyonlar:
     * - Eşyanın slot tipi bu slot ile uyuşmalı
     * - Eşya zaten başka bir slotta olmamalı
     * - Ring için Ring1 dolu ise Ring2 denenir
     *
     * @param item     Takılacak eşya (shared_ptr)
     * @param slot     Hedef slot
     * @param character Bonus uygulanacak karakter
     * @return Başarı veya hata mesajı içeren ValidationResult
     */
    ValidationResult equip(std::shared_ptr<Item> item,
                            EquipmentSlot slot,
                            Character& character);

    /**
     * @brief Belirtilen slottaki eşyayı çıkarır.
     *
     * @param slot     Boşaltılacak slot
     * @param character Bonus geri alınacak karakter
     * @return Çıkarılan eşyanın shared_ptr'ı (slot boşsa nullptr)
     */
    std::shared_ptr<Item> unequip(EquipmentSlot slot, Character& character);

    // -----------------------------------------------------------------------
    // Sorgular
    // -----------------------------------------------------------------------
    [[nodiscard]] std::shared_ptr<Item> itemAt(EquipmentSlot slot) const;
    [[nodiscard]] bool isSlotOccupied(EquipmentSlot slot) const;
    [[nodiscard]] bool isItemEquipped(const QString& itemId) const;

    /**
     * @brief Verilen eşyayı hangi slotta takılı olduğunu bulur.
     * @return Eşya takılı değilse EquipmentSlot::None
     */
    [[nodiscard]] EquipmentSlot findItemSlot(const QString& itemId) const;

    // -----------------------------------------------------------------------
    // JSON
    // -----------------------------------------------------------------------
    [[nodiscard]] QJsonObject toJson() const;
    void fromJson(const QJsonObject& json,
                  const class InventoryManager& inventory);

private:
    // std::map yerine sabit boyutlu bir yapı kullanmak daha verimli olurdu,
    // ancak okunabilirlik açısından map tercih edildi.
    std::map<EquipmentSlot, std::shared_ptr<Item>> m_slots;

    /**
     * @brief Slot–eşya uyumu doğrular.
     *        Ring eşyaları Ring1 ve Ring2'ye takılabilir.
     */
    [[nodiscard]] bool isCompatible(const Item& item, EquipmentSlot targetSlot) const;
};

} // namespace RPG
