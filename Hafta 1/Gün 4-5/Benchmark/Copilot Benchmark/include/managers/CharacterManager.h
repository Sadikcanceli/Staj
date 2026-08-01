#pragma once

#include <memory>
#include <string>

#include "models/Character.h"
#include "models/Item.h"
#include "managers/InventoryManager.h"

class CharacterManager
{
public:
    CharacterManager();

    bool createCharacter(const std::string& name, CharacterClass characterClass);
    bool saveCharacter(const std::string& path) const;
    bool loadCharacter(const std::string& path);
    bool addItem(std::shared_ptr<Item> item);
    bool equipItem(std::shared_ptr<Item> item);
    bool unequipSlot(EquipmentSlot slot);
    Character* currentCharacter() const;
    InventoryManager* inventoryManager() const;

private:
    std::unique_ptr<Character> character_;
    std::unique_ptr<InventoryManager> inventoryManager_;
};
