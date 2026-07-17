#include "EquipmentSlots.h"
#include "../items/Item.h"
#include "../items/Accessory.h"
#include "Character.h"
#include "../../managers/InventoryManager.h"
#include <algorithm>

namespace RPG {

bool EquipmentSlots::isCompatible(const Item& item, EquipmentSlot targetSlot) const
{
    const EquipmentSlot itemSlot = item.getSlotType();

    // Aksesuar Ring1 veya Ring2 slotuna takılabilir
    if (itemSlot == EquipmentSlot::Ring1) {
        return targetSlot == EquipmentSlot::Ring1 || targetSlot == EquipmentSlot::Ring2;
    }

    return itemSlot == targetSlot;
}

ValidationResult EquipmentSlots::equip(std::shared_ptr<Item> item,
                                        EquipmentSlot slot,
                                        Character& character)
{
    if (!item) {
        return ValidationResult::failure(QStringLiteral("Geçersiz eşya."));
    }
    if (item->getSlotType() == EquipmentSlot::None) {
        return ValidationResult::failure(QStringLiteral("Bu eşya bir slota takılamaz."));
    }
    if (!isCompatible(*item, slot)) {
        return ValidationResult::failure(
            QString{QStringLiteral("Bu eşya '%1' slotuna takılamaz.")}.arg(
                equipmentSlotToString(slot)));
    }
    if (isItemEquipped(item->id())) {
        return ValidationResult::failure(QStringLiteral("Bu eşya zaten takılı."));
    }

    // Slot doluysa önce eski eşyayı çıkar
    if (isSlotOccupied(slot)) {
        unequip(slot, character);
    }

    item->applyBonus(character);
    m_slots[slot] = std::move(item);
    return ValidationResult::success();
}

std::shared_ptr<Item> EquipmentSlots::unequip(EquipmentSlot slot, Character& character)
{
    auto it = m_slots.find(slot);
    if (it == m_slots.end() || !it->second) {
        return nullptr;
    }

    it->second->removeBonus(character);
    auto removed = it->second;
    m_slots.erase(it);
    return removed;
}

std::shared_ptr<Item> EquipmentSlots::itemAt(EquipmentSlot slot) const
{
    const auto it = m_slots.find(slot);
    return (it != m_slots.end()) ? it->second : nullptr;
}

bool EquipmentSlots::isSlotOccupied(EquipmentSlot slot) const
{
    const auto it = m_slots.find(slot);
    return it != m_slots.end() && it->second != nullptr;
}

bool EquipmentSlots::isItemEquipped(const QString& itemId) const
{
    return std::any_of(m_slots.begin(), m_slots.end(),
        [&itemId](const auto& pair) {
            return pair.second && pair.second->id() == itemId;
        });
}

EquipmentSlot EquipmentSlots::findItemSlot(const QString& itemId) const
{
    for (const auto& [slot, item] : m_slots) {
        if (item && item->id() == itemId) {
            return slot;
        }
    }
    return EquipmentSlot::None;
}

QJsonObject EquipmentSlots::toJson() const
{
    QJsonObject obj;
    const QList<EquipmentSlot> allSlots = {
        EquipmentSlot::Weapon,
        EquipmentSlot::Helmet,
        EquipmentSlot::Chest,
        EquipmentSlot::Gloves,
        EquipmentSlot::Boots,
        EquipmentSlot::Ring1,
        EquipmentSlot::Ring2,
        EquipmentSlot::Necklace
    };

    for (EquipmentSlot slot : allSlots) {
        const QString key = equipmentSlotToString(slot);
        const auto it = m_slots.find(slot);
        if (it != m_slots.end() && it->second) {
            obj[key] = it->second->id();
        } else {
            obj[key] = QJsonValue::Null;
        }
    }
    return obj;
}

void EquipmentSlots::fromJson(const QJsonObject& json, const InventoryManager& inventory)
{
    m_slots.clear();

    const QList<EquipmentSlot> allSlots = {
        EquipmentSlot::Weapon,
        EquipmentSlot::Helmet,
        EquipmentSlot::Chest,
        EquipmentSlot::Gloves,
        EquipmentSlot::Boots,
        EquipmentSlot::Ring1,
        EquipmentSlot::Ring2,
        EquipmentSlot::Necklace
    };

    for (EquipmentSlot slot : allSlots) {
        const QString key = equipmentSlotToString(slot);
        const QJsonValue val = json[key];
        if (val.isNull() || val.isUndefined()) continue;

        const QString itemId = val.toString();
        if (itemId.isEmpty()) continue;

        // Envanterde bu ID'yi bul ve slot'a yerleştir (bonus uygulanmaz; Character::fromJson sonrası uygulanır)
        auto item = inventory.findItem(itemId);
        if (item) {
            m_slots[slot] = std::move(item);
        }
    }
}

} // namespace RPG
