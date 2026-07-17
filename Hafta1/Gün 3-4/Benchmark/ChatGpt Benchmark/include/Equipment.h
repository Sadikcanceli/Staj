#pragma once

#include "Item.h"
#include "SimpleJson.h"
#include "Stats.h"

#include <array>
#include <memory>
#include <string>

namespace rpg {

struct EquipResult {
    bool success = false;
    std::string message;
};

class Equipment {
public:
    static constexpr std::size_t SlotCount = 8;

    EquipResult canEquipItem(const Item& item, EquipmentSlot slot, int characterLevel) const;
    EquipResult equip(std::unique_ptr<Item> item, EquipmentSlot slot, int characterLevel);
    std::unique_ptr<Item> unequip(EquipmentSlot slot);
    const Item* itemAt(EquipmentSlot slot) const;
    bool containsItemId(const std::string& itemId) const;
    Stats totalBonus() const;

    json::Value toJson() const;
    bool loadFromJson(const json::Value& value, std::string& error);

    static std::array<EquipmentSlot, SlotCount> allSlots();

private:
    static std::size_t indexOf(EquipmentSlot slot);

    std::array<std::unique_ptr<Item>, SlotCount> slots_;
};

} // namespace rpg
