#pragma once

#include <map>
#include <memory>
#include <vector>
#include "Enums.h"
#include "ValidationResult.h"
#include "JsonValue.h"

/**
 * @file EquipmentSlots.h
 * @brief Sekiz ekipman slotunu yöneten sınıf. SRP: Yalnızca slot mantığını taşır.
 */

namespace RPG {

class Item;
class Character;
class InventoryManager;

class EquipmentSlots {
public:
    EquipmentSlots() = default;

    ValidationResult equip(std::shared_ptr<Item> item,
                            EquipmentSlot slot,
                            Character& character);

    std::shared_ptr<Item> unequip(EquipmentSlot slot, Character& character);

    [[nodiscard]] std::shared_ptr<Item> itemAt(EquipmentSlot slot)     const;
    [[nodiscard]] bool isSlotOccupied(EquipmentSlot slot)              const;
    [[nodiscard]] bool isItemEquipped(const std::string& itemId)       const;
    [[nodiscard]] EquipmentSlot findItemSlot(const std::string& itemId)const;

    // Tüm dolu slotları listeler (UI için)
    [[nodiscard]] std::vector<std::pair<EquipmentSlot, std::shared_ptr<Item>>> allEquipped() const;

    [[nodiscard]] JsonValue toJson() const;
    void fromJson(const JsonValue& jv, const InventoryManager& inventory);

private:
    std::map<EquipmentSlot, std::shared_ptr<Item>> m_slots;

    [[nodiscard]] bool isCompatible(const Item& item, EquipmentSlot targetSlot) const;
};

} // namespace RPG
