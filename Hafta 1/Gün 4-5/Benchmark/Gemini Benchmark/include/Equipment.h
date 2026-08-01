#pragma once
#include "Item.h"
#include <map>
#include <memory>
#include <string>

enum class EquipmentSlot {
    Weapon,
    Helmet,
    Chest,
    Gloves,
    Boots,
    Ring1,
    Ring2,
    Necklace
};

class Equipment {
public:
    Equipment();

    bool equip(EquipmentSlot slot, std::shared_ptr<Item> item, int characterLevel);
    std::shared_ptr<Item> unequip(EquipmentSlot slot);
    std::shared_ptr<Item> getItemInSlot(EquipmentSlot slot) const;

    std::map<std::string, std::map<std::string, std::string>> serialize() const;
    void loadFromSerialized(const std::map<std::string, std::map<std::string, std::string>>& dataMap);

    static std::string slotToString(EquipmentSlot slot);
    static EquipmentSlot stringToSlot(const std::string& str);

private:
    std::map<EquipmentSlot, std::shared_ptr<Item>> m_slots;
    bool isValidSlotForItem(EquipmentSlot slot, std::shared_ptr<Item> item) const;
};
