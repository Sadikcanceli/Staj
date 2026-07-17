#include "Equipment.h"
#include "ItemFactory.h"
#include <iostream>

Equipment::Equipment() {
}

bool Equipment::equip(EquipmentSlot slot, std::shared_ptr<Item> item, int characterLevel) {
    if (!item) return false;
    
    if (item->getRequiredLevel() > characterLevel) {
        std::cout << "Level too low to equip " << item->getName() << "!\n";
        return false;
    }

    if (!isValidSlotForItem(slot, item)) {
        std::cout << "Invalid slot for item type " << item->getName() << "!\n";
        return false;
    }
    
    for (const auto& pair : m_slots) {
        if (pair.second == item) {
            std::cout << "Item is already equipped!\n";
            return false;
        }
    }

    m_slots[slot] = item;
    return true;
}

std::shared_ptr<Item> Equipment::unequip(EquipmentSlot slot) {
    auto it = m_slots.find(slot);
    if (it != m_slots.end()) {
        auto item = it->second;
        m_slots.erase(it);
        return item;
    }
    return nullptr;
}

std::shared_ptr<Item> Equipment::getItemInSlot(EquipmentSlot slot) const {
    auto it = m_slots.find(slot);
    if (it != m_slots.end()) {
        return it->second;
    }
    return nullptr;
}

bool Equipment::isValidSlotForItem(EquipmentSlot slot, std::shared_ptr<Item> item) const {
    ItemType type = item->getType();
    if (slot == EquipmentSlot::Weapon && type != ItemType::Weapon) return false;
    if ((slot == EquipmentSlot::Ring1 || slot == EquipmentSlot::Ring2 || slot == EquipmentSlot::Necklace) && type != ItemType::Accessory) return false;
    if ((slot == EquipmentSlot::Helmet || slot == EquipmentSlot::Chest || slot == EquipmentSlot::Gloves || slot == EquipmentSlot::Boots) && type != ItemType::Armor) return false;
    
    return true;
}

std::string Equipment::slotToString(EquipmentSlot slot) {
    switch (slot) {
        case EquipmentSlot::Weapon: return "Weapon";
        case EquipmentSlot::Helmet: return "Helmet";
        case EquipmentSlot::Chest: return "Chest";
        case EquipmentSlot::Gloves: return "Gloves";
        case EquipmentSlot::Boots: return "Boots";
        case EquipmentSlot::Ring1: return "Ring1";
        case EquipmentSlot::Ring2: return "Ring2";
        case EquipmentSlot::Necklace: return "Necklace";
    }
    return "Unknown";
}

EquipmentSlot Equipment::stringToSlot(const std::string& str) {
    if (str == "Weapon") return EquipmentSlot::Weapon;
    if (str == "Helmet") return EquipmentSlot::Helmet;
    if (str == "Chest") return EquipmentSlot::Chest;
    if (str == "Gloves") return EquipmentSlot::Gloves;
    if (str == "Boots") return EquipmentSlot::Boots;
    if (str == "Ring1") return EquipmentSlot::Ring1;
    if (str == "Ring2") return EquipmentSlot::Ring2;
    if (str == "Necklace") return EquipmentSlot::Necklace;
    return EquipmentSlot::Weapon; // Default fallback
}

std::map<std::string, std::map<std::string, std::string>> Equipment::serialize() const {
    std::map<std::string, std::map<std::string, std::string>> data;
    for (const auto& pair : m_slots) {
        data[slotToString(pair.first)] = pair.second->serialize();
    }
    return data;
}

void Equipment::loadFromSerialized(const std::map<std::string, std::map<std::string, std::string>>& dataMap) {
    m_slots.clear();
    for (const auto& pair : dataMap) {
        EquipmentSlot slot = stringToSlot(pair.first);
        auto item = ItemFactory::createItemFromMap(pair.second);
        if (item) {
            m_slots[slot] = item;
        }
    }
}
