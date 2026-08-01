#include "managers/InventoryManager.h"

#include <algorithm>
#include <stdexcept>

InventoryManager::InventoryManager(Character& character)
    : character_(character)
    , activeBonuses_({0, 0, 0, 0, 0, 0})
{
}

bool InventoryManager::addItem(std::shared_ptr<Item> item)
{
    if (!item) {
        return false;
    }
    if (character_.level() < item->requiredLevel()) {
        return false;
    }
    items_.push_back(std::move(item));
    return true;
}

bool InventoryManager::equipItem(std::shared_ptr<Item> item)
{
    if (!item) {
        return false;
    }
    if (character_.level() < item->requiredLevel()) {
        return false;
    }
    if (isAlreadyEquipped(*item)) {
        return false;
    }

    const EquipmentSlot slot = item->slot();
    if (equippedItems_.count(slot) != 0) {
        return false;
    }

    equippedItems_[slot] = item;
    updateCharacterStats();
    return true;
}

bool InventoryManager::unequipSlot(EquipmentSlot slot)
{
    auto it = equippedItems_.find(slot);
    if (it == equippedItems_.end()) {
        return false;
    }
    equippedItems_.erase(it);
    updateCharacterStats();
    return true;
}

const std::vector<std::shared_ptr<Item>>& InventoryManager::items() const
{
    return items_;
}

const std::map<EquipmentSlot, std::shared_ptr<Item>>& InventoryManager::equippedItems() const
{
    return equippedItems_;
}

void InventoryManager::updateCharacterStats()
{
    std::array<int, 6> baseStats = character_.stats();
    for (std::size_t index = 0; index < activeBonuses_.size(); ++index) {
        baseStats[index] -= activeBonuses_[index];
    }

    activeBonuses_ = {0, 0, 0, 0, 0, 0};
    for (const auto& entry : equippedItems_) {
        const auto& item = entry.second;
        if (!item) {
            continue;
        }

        if (const auto weapon = std::dynamic_pointer_cast<Weapon>(item)) {
            activeBonuses_[static_cast<std::size_t>(StatType::Strength)] += weapon->attackBonus() / 10;
        }
        if (const auto armor = std::dynamic_pointer_cast<Armor>(item)) {
            activeBonuses_[static_cast<std::size_t>(StatType::Defense)] += armor->defenseBonus();
        }
        if (const auto potion = std::dynamic_pointer_cast<Potion>(item)) {
            activeBonuses_[static_cast<std::size_t>(StatType::HP)] += potion->healAmount() / 10;
        }
        if (const auto accessory = std::dynamic_pointer_cast<Accessory>(item)) {
            activeBonuses_[static_cast<std::size_t>(StatType::Strength)] += accessory->statBonus();
        }
    }

    for (std::size_t index = 0; index < activeBonuses_.size(); ++index) {
        character_.setStat(static_cast<StatType>(index), std::max(0, baseStats[index] + activeBonuses_[index]));
    }
}

bool InventoryManager::isAlreadyEquipped(const Item& item) const
{
    for (const auto& entry : equippedItems_) {
        const auto& equippedItem = entry.second;
        if (equippedItem && equippedItem->id() == item.id()) {
            return true;
        }
    }
    return false;
}
