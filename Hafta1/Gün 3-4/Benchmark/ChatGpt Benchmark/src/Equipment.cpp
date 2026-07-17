#include "Equipment.h"

#include <utility>

namespace rpg {

EquipResult Equipment::canEquipItem(const Item& item, EquipmentSlot slot, int characterLevel) const
{
    if (containsItemId(item.id())) {
        return {false, "This item is already equipped."};
    }
    if (!item.isEquippable()) {
        return {false, "This item cannot be equipped."};
    }
    if (!item.canEquipTo(slot)) {
        return {false, "Item cannot be equipped to " + toString(slot) + "."};
    }
    if (characterLevel < item.requiredLevel()) {
        return {false, "Character level is too low."};
    }
    if (itemAt(slot) != nullptr) {
        return {false, toString(slot) + " slot is occupied."};
    }
    return {true, "Item can be equipped."};
}

EquipResult Equipment::equip(std::unique_ptr<Item> item, EquipmentSlot slot, int characterLevel)
{
    if (!item) {
        return {false, "No item selected."};
    }
    const EquipResult validation = canEquipItem(*item, slot, characterLevel);
    if (!validation.success) {
        return validation;
    }
    slots_[indexOf(slot)] = std::move(item);
    return {true, "Item equipped."};
}

std::unique_ptr<Item> Equipment::unequip(EquipmentSlot slot)
{
    auto& item = slots_[indexOf(slot)];
    auto removed = std::move(item);
    item.reset();
    return removed;
}

const Item* Equipment::itemAt(EquipmentSlot slot) const
{
    return slots_[indexOf(slot)].get();
}

bool Equipment::containsItemId(const std::string& itemId) const
{
    for (const auto& item : slots_) {
        if (item && item->id() == itemId) {
            return true;
        }
    }
    return false;
}

Stats Equipment::totalBonus() const
{
    Stats total;
    for (const auto& item : slots_) {
        if (item) {
            total += item->statBonus();
        }
    }
    return total;
}

json::Value Equipment::toJson() const
{
    json::Value::Object object;
    for (EquipmentSlot slot : allSlots()) {
        if (const Item* item = itemAt(slot)) {
            object[toString(slot)] = item->toJson();
        }
    }
    return json::Value(std::move(object));
}

bool Equipment::loadFromJson(const json::Value& value, std::string& error)
{
    if (!value.isObject()) {
        error = "Equipment must be an object.";
        return false;
    }

    std::array<std::unique_ptr<Item>, SlotCount> loaded;
    const auto& object = value.asObject();
    for (EquipmentSlot slot : allSlots()) {
        const auto it = object.find(toString(slot));
        if (it == object.end() || it->second.isNull()) {
            continue;
        }

        auto item = itemFromJson(it->second, error);
        if (!item) {
            return false;
        }
        if (!item->canEquipTo(slot)) {
            error = "Item cannot be restored to slot: " + toString(slot);
            return false;
        }
        for (const auto& existing : loaded) {
            if (existing && existing->id() == item->id()) {
                error = "Duplicate equipped item id: " + item->id();
                return false;
            }
        }
        loaded[indexOf(slot)] = std::move(item);
    }

    slots_ = std::move(loaded);
    return true;
}

std::array<EquipmentSlot, Equipment::SlotCount> Equipment::allSlots()
{
    return {EquipmentSlot::Weapon,
            EquipmentSlot::Helmet,
            EquipmentSlot::Chest,
            EquipmentSlot::Gloves,
            EquipmentSlot::Boots,
            EquipmentSlot::Ring1,
            EquipmentSlot::Ring2,
            EquipmentSlot::Necklace};
}

std::size_t Equipment::indexOf(EquipmentSlot slot)
{
    switch (slot) {
    case EquipmentSlot::Weapon: return 0;
    case EquipmentSlot::Helmet: return 1;
    case EquipmentSlot::Chest: return 2;
    case EquipmentSlot::Gloves: return 3;
    case EquipmentSlot::Boots: return 4;
    case EquipmentSlot::Ring1: return 5;
    case EquipmentSlot::Ring2: return 6;
    case EquipmentSlot::Necklace: return 7;
    }
    return 0;
}

} // namespace rpg
