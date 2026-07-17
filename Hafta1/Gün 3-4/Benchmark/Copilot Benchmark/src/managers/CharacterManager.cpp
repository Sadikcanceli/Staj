#include "managers/CharacterManager.h"
#include "managers/CharacterFactory.h"
#include "managers/SaveManager.h"

CharacterManager::CharacterManager() = default;

bool CharacterManager::createCharacter(const std::string& name, CharacterClass characterClass)
{
    if (name.empty()) {
        return false;
    }

    character_ = CharacterFactory::createCharacter(1, name, characterClass);
    inventoryManager_ = std::make_unique<InventoryManager>(*character_);
    return true;
}

bool CharacterManager::saveCharacter(const std::string& path) const
{
    if (!character_ || !inventoryManager_) {
        return false;
    }
    SaveManager saveManager;
    return saveManager.saveCharacter(*character_, *inventoryManager_, path);
}

bool CharacterManager::loadCharacter(const std::string& path)
{
    SaveManager saveManager;
    std::unique_ptr<Character> loadedCharacter;
    std::unique_ptr<InventoryManager> loadedInventory;
    const bool result = saveManager.loadCharacter(path, loadedCharacter, loadedInventory);
    if (!result) {
        return false;
    }

    character_ = std::move(loadedCharacter);
    inventoryManager_ = std::move(loadedInventory);
    return true;
}

bool CharacterManager::addItem(std::shared_ptr<Item> item)
{
    if (!character_ || !inventoryManager_) {
        return false;
    }
    return inventoryManager_->addItem(std::move(item));
}

bool CharacterManager::equipItem(std::shared_ptr<Item> item)
{
    if (!character_ || !inventoryManager_) {
        return false;
    }
    return inventoryManager_->equipItem(std::move(item));
}

bool CharacterManager::unequipSlot(EquipmentSlot slot)
{
    if (!character_ || !inventoryManager_) {
        return false;
    }
    return inventoryManager_->unequipSlot(slot);
}

Character* CharacterManager::currentCharacter() const
{
    return character_.get();
}

InventoryManager* CharacterManager::inventoryManager() const
{
    return inventoryManager_.get();
}
