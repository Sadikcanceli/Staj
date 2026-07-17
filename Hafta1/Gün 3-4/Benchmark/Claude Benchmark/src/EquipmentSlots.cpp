#include "EquipmentSlots.h"
#include "Item.h"
#include "Character.h"
#include "InventoryManager.h"
#include "Accessory.h"
#include <algorithm>

namespace RPG {

bool EquipmentSlots::isCompatible(const Item& item, EquipmentSlot targetSlot) const {
    const EquipmentSlot itemSlot = item.getSlotType();
    // Ring aksesuar her iki ring slotuna da takılabilir
    if (itemSlot == EquipmentSlot::Ring1) {
        return targetSlot == EquipmentSlot::Ring1 || targetSlot == EquipmentSlot::Ring2;
    }
    return itemSlot == targetSlot;
}

ValidationResult EquipmentSlots::equip(std::shared_ptr<Item> item,
                                        EquipmentSlot slot,
                                        Character& character)
{
    if (!item)
        return ValidationResult::failure("Gecersiz esya referansi.");
    if (item->getSlotType() == EquipmentSlot::None)
        return ValidationResult::failure("Bu esya bir slota takilamaz.");
    if (!isCompatible(*item, slot))
        return ValidationResult::failure("Bu esya '" + toString(slot) + "' slotuna takilamaz.");
    if (isItemEquipped(item->id()))
        return ValidationResult::failure("Bu esya zaten takili.");

    // Slot doluysa önce çıkar
    if (isSlotOccupied(slot))
        unequip(slot, character);

    item->applyBonus(character);
    m_slots[slot] = std::move(item);
    return ValidationResult::success();
}

std::shared_ptr<Item> EquipmentSlots::unequip(EquipmentSlot slot, Character& character) {
    auto it = m_slots.find(slot);
    if (it == m_slots.end() || !it->second) return nullptr;

    it->second->removeBonus(character);
    auto removed = it->second;
    m_slots.erase(it);
    return removed;
}

std::shared_ptr<Item> EquipmentSlots::itemAt(EquipmentSlot slot) const {
    auto it = m_slots.find(slot);
    return (it != m_slots.end()) ? it->second : nullptr;
}

bool EquipmentSlots::isSlotOccupied(EquipmentSlot slot) const {
    auto it = m_slots.find(slot);
    return it != m_slots.end() && it->second != nullptr;
}

bool EquipmentSlots::isItemEquipped(const std::string& itemId) const {
    for (const auto& kv : m_slots) {
        if (kv.second && kv.second->id() == itemId) return true;
    }
    return false;
}

EquipmentSlot EquipmentSlots::findItemSlot(const std::string& itemId) const {
    for (const auto& kv : m_slots) {
        if (kv.second && kv.second->id() == itemId) return kv.first;
    }
    return EquipmentSlot::None;
}

std::vector<std::pair<EquipmentSlot, std::shared_ptr<Item>>>
EquipmentSlots::allEquipped() const {
    std::vector<std::pair<EquipmentSlot, std::shared_ptr<Item>>> result;
    for (const auto& kv : m_slots) {
        if (kv.second) result.push_back(std::make_pair(kv.first, kv.second));
    }
    return result;
}

JsonValue EquipmentSlots::toJson() const {
    JsonValue jv(JsonValue::JsonObject{});
    const std::vector<EquipmentSlot> allSlots = {
        EquipmentSlot::Weapon, EquipmentSlot::Helmet, EquipmentSlot::Chest,
        EquipmentSlot::Gloves, EquipmentSlot::Boots,  EquipmentSlot::Ring1,
        EquipmentSlot::Ring2,  EquipmentSlot::Necklace
    };
    for (size_t i = 0; i < allSlots.size(); ++i) {
        EquipmentSlot slot = allSlots[i];
        auto it = m_slots.find(slot);
        if (it != m_slots.end() && it->second)
            jv[toString(slot)] = JsonValue(it->second->id());
        else
            jv[toString(slot)] = JsonValue();
    }
    return jv;
}

void EquipmentSlots::fromJson(const JsonValue& jv, const InventoryManager& inventory) {
    m_slots.clear();
    const std::vector<EquipmentSlot> allSlots = {
        EquipmentSlot::Weapon, EquipmentSlot::Helmet, EquipmentSlot::Chest,
        EquipmentSlot::Gloves, EquipmentSlot::Boots,  EquipmentSlot::Ring1,
        EquipmentSlot::Ring2,  EquipmentSlot::Necklace
    };
    for (size_t i = 0; i < allSlots.size(); ++i) {
        EquipmentSlot slot = allSlots[i];
        const JsonValue& val = jv[toString(slot)];
        if (val.isNull() || val.getString().empty()) continue;
        auto item = inventory.findItem(val.getString());
        if (item) m_slots[slot] = std::move(item);
    }
}

} // namespace RPG
