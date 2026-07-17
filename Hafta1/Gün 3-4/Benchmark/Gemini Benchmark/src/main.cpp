#include <iostream>
#include <string>
#include <memory>
#include "CharacterFactory.h"
#include "SaveLoadManager.h"
#include "Weapon.h"
#include "Armor.h"
#include "Potion.h"
#include "Accessory.h"

std::shared_ptr<Character> currentCharacter = nullptr;

void printMenu() {
    std::cout << "\n=== RPG Character and Inventory Manager ===\n";
    std::cout << "1. Create Character\n";
    std::cout << "2. Debug: Add Loot & EXP\n";
    std::cout << "3. View Stats\n";
    std::cout << "4. Inventory\n";
    std::cout << "5. Equip Item\n";
    std::cout << "6. Unequip Item\n";
    std::cout << "7. Save\n";
    std::cout << "8. Load\n";
    std::cout << "9. Exit\n";
    std::cout << "Choose an option: ";
}

void createCharacter() {
    std::string name, charClass;
    int classChoice;
    std::cout << "Enter character name: ";
    std::cin >> name;
    std::cout << "Choose class (1: Warrior, 2: Mage, 3: Archer): ";
    std::cin >> classChoice;

    if (classChoice == 1) charClass = "Warrior";
    else if (classChoice == 2) charClass = "Mage";
    else if (classChoice == 3) charClass = "Archer";
    else {
        std::cout << "Invalid class choice.\n";
        return;
    }

    currentCharacter = CharacterFactory::createCharacter(charClass, name);
    std::cout << "Character created successfully!\n";
}

void debugAddLoot() {
    if (!currentCharacter) {
        std::cout << "No active character.\n";
        return;
    }
    
    currentCharacter->addExperience(500);

    static int idCounter = 1000;
    currentCharacter->getInventory()->addItem(std::make_shared<Weapon>(idCounter++, "Excalibur", "A legendary sword", 10, 1000, 1, Rarity::Legendary, 50));
    currentCharacter->getInventory()->addItem(std::make_shared<Armor>(idCounter++, "Mithril Chest", "Shiny armor", 15, 800, 1, Rarity::Epic, 40));
    currentCharacter->getInventory()->addItem(std::make_shared<Potion>(idCounter++, "Health Potion", "Heals 200 HP", 1, 100, 1, Rarity::Uncommon, 200, 0));
    currentCharacter->getInventory()->addItem(std::make_shared<Accessory>(idCounter++, "Ring of Strength", "Adds STR", 1, 500, 1, Rarity::Rare, 10, 0, 0));

    std::cout << "Added 500 EXP and random loot to inventory.\n";
}

void viewStats() {
    if (!currentCharacter) {
        std::cout << "No active character.\n";
        return;
    }
    std::cout << "\n--- Stats for " << currentCharacter->getName() << " (" << currentCharacter->getCharClass() << ") ---\n";
    std::cout << "Level: " << currentCharacter->getLevel() << " | EXP: " << currentCharacter->getExperience() << "\n";
    std::cout << "Gold: " << currentCharacter->getGold() << "\n";
    std::cout << "HP: " << currentCharacter->getTotalHp() << " (Base: " << currentCharacter->getBaseHp() << ")\n";
    std::cout << "Mana: " << currentCharacter->getTotalMana() << " (Base: " << currentCharacter->getBaseMana() << ")\n";
    std::cout << "Strength: " << currentCharacter->getTotalStrength() << " (Base: " << currentCharacter->getBaseStrength() << ")\n";
    std::cout << "Dexterity: " << currentCharacter->getTotalDexterity() << " (Base: " << currentCharacter->getBaseDexterity() << ")\n";
    std::cout << "Intelligence: " << currentCharacter->getTotalIntelligence() << " (Base: " << currentCharacter->getBaseIntelligence() << ")\n";
    std::cout << "Defense: " << currentCharacter->getTotalDefense() << " (Base: " << currentCharacter->getBaseDefense() << ")\n";
    std::cout << "Damage: " << currentCharacter->getTotalDamage() << "\n";
}

void viewInventory() {
    if (!currentCharacter) {
        std::cout << "No active character.\n";
        return;
    }
    const auto& items = currentCharacter->getInventory()->getItems();
    std::cout << "\n--- Inventory ---\n";
    if (items.empty()) {
        std::cout << "Inventory is empty.\n";
        return;
    }
    for (size_t i = 0; i < items.size(); ++i) {
        std::cout << "[" << i << "] " << items[i]->getName() << " (" << Item::rarityToString(items[i]->getRarity()) << ")\n";
    }
}

void equipItem() {
    if (!currentCharacter) {
        std::cout << "No active character.\n";
        return;
    }
    viewInventory();
    const auto& items = currentCharacter->getInventory()->getItems();
    if (items.empty()) return;

    int index;
    std::cout << "Enter item index to equip (-1 to cancel): ";
    std::cin >> index;

    if (index >= 0 && index < items.size()) {
        auto item = items[index];
        EquipmentSlot slot = EquipmentSlot::Weapon;
        
        if (item->getType() == ItemType::Weapon) slot = EquipmentSlot::Weapon;
        else if (item->getType() == ItemType::Armor) {
            std::cout << "Select slot (1: Helmet, 2: Chest, 3: Gloves, 4: Boots): ";
            int s; std::cin >> s;
            if (s == 1) slot = EquipmentSlot::Helmet;
            else if (s == 2) slot = EquipmentSlot::Chest;
            else if (s == 3) slot = EquipmentSlot::Gloves;
            else slot = EquipmentSlot::Boots;
        }
        else if (item->getType() == ItemType::Accessory) {
            std::cout << "Select slot (1: Ring1, 2: Ring2, 3: Necklace): ";
            int s; std::cin >> s;
            if (s == 1) slot = EquipmentSlot::Ring1;
            else if (s == 2) slot = EquipmentSlot::Ring2;
            else slot = EquipmentSlot::Necklace;
        }
        else if (item->getType() == ItemType::Potion) {
            std::cout << "Used potion " << item->getName() << "\n";
            currentCharacter->getInventory()->removeItem(item);
            return;
        }

        if (currentCharacter->getEquipment()->equip(slot, item, currentCharacter->getLevel())) {
            currentCharacter->getInventory()->removeItem(item);
            std::cout << "Equipped " << item->getName() << " successfully.\n";
        }
    }
}

void unequipItem() {
    if (!currentCharacter) {
        std::cout << "No active character.\n";
        return;
    }
    std::cout << "\n--- Equipment ---\n";
    for (int i = 0; i <= static_cast<int>(EquipmentSlot::Necklace); ++i) {
        EquipmentSlot slot = static_cast<EquipmentSlot>(i);
        auto item = currentCharacter->getEquipment()->getItemInSlot(slot);
        std::cout << "[" << i << "] " << Equipment::slotToString(slot) << ": " << (item ? item->getName() : "Empty") << "\n";
    }

    int index;
    std::cout << "Enter slot index to unequip (-1 to cancel): ";
    std::cin >> index;

    if (index >= 0 && index <= static_cast<int>(EquipmentSlot::Necklace)) {
        EquipmentSlot slot = static_cast<EquipmentSlot>(index);
        auto item = currentCharacter->getEquipment()->unequip(slot);
        if (item) {
            currentCharacter->getInventory()->addItem(item);
            std::cout << "Unequipped " << item->getName() << ".\n";
        } else {
            std::cout << "Slot is already empty.\n";
        }
    }
}

void saveGame() {
    if (!currentCharacter) {
        std::cout << "No active character.\n";
        return;
    }
    std::string path = "data/" + currentCharacter->getName() + ".txt";
    if (SaveLoadManager::saveCharacter(currentCharacter, path)) {
        std::cout << "Character saved to " << path << "\n";
    }
}

void loadGame() {
    std::string name;
    std::cout << "Enter character name to load: ";
    std::cin >> name;
    std::string path = "data/" + name + ".txt";
    
    auto loaded = SaveLoadManager::loadCharacter(path);
    if (loaded) {
        currentCharacter = loaded;
        std::cout << "Character loaded successfully.\n";
    } else {
        std::cout << "Failed to load character.\n";
    }
}

int main() {
    bool running = true;
    int choice;

    while (running) {
        printMenu();
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {
            case 1: createCharacter(); break;
            case 2: debugAddLoot(); break;
            case 3: viewStats(); break;
            case 4: viewInventory(); break;
            case 5: equipItem(); break;
            case 6: unequipItem(); break;
            case 7: saveGame(); break;
            case 8: loadGame(); break;
            case 9: running = false; break;
            default: std::cout << "Invalid choice.\n"; break;
        }
    }

    return 0;
}
