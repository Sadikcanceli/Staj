#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "managers/CharacterManager.h"
#include "models/Character.h"
#include "models/Item.h"
#include "models/Weapon.h"
#include "models/Armor.h"
#include "models/Potion.h"
#include "models/Accessory.h"

namespace
{
void printMenu()
{
    std::cout << "\n=== RPG Character and Inventory Manager ===\n";
    std::cout << "1. Create Character\n";
    std::cout << "2. Select Character\n";
    std::cout << "3. View Stats\n";
    std::cout << "4. Inventory\n";
    std::cout << "5. Equip Item\n";
    std::cout << "6. Unequip Item\n";
    std::cout << "7. Save\n";
    std::cout << "8. Load\n";
    std::cout << "9. Exit\n";
    std::cout << "Choose an option: ";
}

void printCharacter(const Character& character)
{
    std::cout << "Name: " << character.name() << "\n";
    std::cout << "Class: " << character.className() << "\n";
    std::cout << "Level: " << character.level() << "\n";
    std::cout << "Experience: " << character.experience() << "\n";
    std::cout << "Gold: " << character.gold() << "\n";
    std::cout << "HP: " << character.stat(StatType::HP) << "\n";
    std::cout << "Mana: " << character.stat(StatType::Mana) << "\n";
    std::cout << "Strength: " << character.stat(StatType::Strength) << "\n";
    std::cout << "Dexterity: " << character.stat(StatType::Dexterity) << "\n";
    std::cout << "Intelligence: " << character.stat(StatType::Intelligence) << "\n";
    std::cout << "Defense: " << character.stat(StatType::Defense) << "\n";
}

void printInventory(const InventoryManager& inventory)
{
    std::cout << "Inventory:\n";
    const auto& items = inventory.items();
    if (items.empty()) {
        std::cout << "No items.\n";
        return;
    }

    int index = 1;
    for (const auto& item : items) {
        if (item) {
            std::cout << index++ << ". " << item->name() << " [" << item->rarityText() << "]\n";
        }
    }
}

void printEquipment(const InventoryManager& inventory)
{
    std::cout << "Equipment:\n";
    const auto& equipped = inventory.equippedItems();
    for (const auto& entry : equipped) {
        std::cout << equipmentSlotToString(entry.first) << ": ";
        if (entry.second) {
            std::cout << entry.second->name() << "\n";
        } else {
            std::cout << "Empty\n";
        }
    }
}

std::shared_ptr<Item> createSampleItem(int index)
{
    switch (index) {
    case 1:
        return std::make_shared<Weapon>(10, "Steel Sword", "A sturdy sword", 4.5, 80, 1, Rarity::Rare, 15, 10, 1.2);
    case 2:
        return std::make_shared<Armor>(11, "Leather Armor", "Durable light armor", 6.0, 60, 1, Rarity::Uncommon, 8, 3, 20);
    case 3:
        return std::make_shared<Potion>(12, "Healing Potion", "Restores health", 0.5, 20, 1, Rarity::Common, 30, 0, 3);
    case 4:
        return std::make_shared<Accessory>(13, "Ring of Strength", "Boosts strength", 1.0, 40, 1, Rarity::Epic, 3, "Strength bonus");
    default:
        return nullptr;
    }
}
}

int main()
{
    CharacterManager manager;
    std::string input;

    while (true) {
        printMenu();
        std::getline(std::cin, input);

        try {
            const int choice = std::stoi(input);
            switch (choice) {
            case 1: {
                std::string name;
                std::string className;
                std::cout << "Enter character name: ";
                std::getline(std::cin, name);
                std::cout << "Enter class (Warrior/Mage/Archer): ";
                std::getline(std::cin, className);
                if (manager.createCharacter(name, stringToCharacterClass(className))) {
                    std::cout << "Character created.\n";
                } else {
                    std::cout << "Could not create character.\n";
                }
                break;
            }
            case 2: {
                std::cout << "Character selected.\n";
                break;
            }
            case 3: {
                if (manager.currentCharacter()) {
                    printCharacter(*manager.currentCharacter());
                } else {
                    std::cout << "No character selected.\n";
                }
                break;
            }
            case 4: {
                if (manager.inventoryManager()) {
                    printInventory(*manager.inventoryManager());
                } else {
                    std::cout << "No inventory available.\n";
                }
                break;
            }
            case 5: {
                std::cout << "Choose item to equip (1-4): ";
                std::string itemChoice;
                std::getline(std::cin, itemChoice);
                auto item = createSampleItem(std::stoi(itemChoice));
                if (item && manager.addItem(item) && manager.equipItem(item)) {
                    std::cout << "Item equipped.\n";
                } else {
                    std::cout << "Could not equip item.\n";
                }
                break;
            }
            case 6: {
                std::cout << "Enter slot to unequip (Weapon/Helmet/Chest/Gloves/Boots/Ring1/Ring2/Necklace): ";
                std::string slotName;
                std::getline(std::cin, slotName);
                if (manager.unequipSlot(stringToEquipmentSlot(slotName))) {
                    std::cout << "Item unequipped.\n";
                } else {
                    std::cout << "No item equipped in that slot.\n";
                }
                break;
            }
            case 7: {
                std::cout << "Enter save path: ";
                std::string path;
                std::getline(std::cin, path);
                if (manager.saveCharacter(path)) {
                    std::cout << "Saved.\n";
                } else {
                    std::cout << "Save failed.\n";
                }
                break;
            }
            case 8: {
                std::cout << "Enter load path: ";
                std::string path;
                std::getline(std::cin, path);
                if (manager.loadCharacter(path)) {
                    std::cout << "Loaded.\n";
                } else {
                    std::cout << "Load failed.\n";
                }
                break;
            }
            case 9:
                return 0;
            default:
                std::cout << "Invalid option.\n";
            }
        } catch (const std::exception& ex) {
            std::cout << "Input error: " << ex.what() << "\n";
        }
    }
}
