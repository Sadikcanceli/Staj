#pragma once

#include <array>
#include <map>
#include <memory>
#include <vector>

#include "models/Character.h"
#include "models/Item.h"
#include "models/Weapon.h"
#include "models/Armor.h"
#include "models/Potion.h"
#include "models/Accessory.h"

class InventoryManager
{
public:
    explicit InventoryManager(Character& character);

    bool addItem(std::shared_ptr<Item> item);
    bool equipItem(std::shared_ptr<Item> item);
    bool unequipSlot(EquipmentSlot slot);
    const std::vector<std::shared_ptr<Item>>& items() const;
    const std::map<EquipmentSlot, std::shared_ptr<Item>>& equippedItems() const;

    void updateCharacterStats();

private:
    bool isAlreadyEquipped(const Item& item) const;

    Character& character_;
    std::vector<std::shared_ptr<Item>> items_;
    std::map<EquipmentSlot, std::shared_ptr<Item>> equippedItems_;
    std::array<int, 6> activeBonuses_;
};
