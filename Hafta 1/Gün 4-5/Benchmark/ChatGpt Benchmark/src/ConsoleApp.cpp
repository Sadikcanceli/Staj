#include "ConsoleApp.h"

#include "CharacterFactory.h"
#include "CharacterSerializer.h"

#include <iostream>
#include <limits>

namespace rpg {
namespace {

constexpr int MenuMin = 1;
constexpr int MenuMax = 9;

std::string defaultSavePath(const Character& character)
{
    return "data/" + character.name() + ".json";
}

} // namespace

void ConsoleApp::run()
{
    bool running = true;
    while (running) {
        std::cout << "\n=== RPG Character Manager ===\n";
        if (const Character* current = selectedCharacter()) {
            std::cout << "Selected: " << current->name() << " (" << toString(current->characterClass()) << ")\n";
        } else {
            std::cout << "Selected: none\n";
        }
        std::cout << "1. Create Character\n"
                  << "2. Select Character\n"
                  << "3. View Stats\n"
                  << "4. Inventory\n"
                  << "5. Equip Item\n"
                  << "6. Unequip Item\n"
                  << "7. Save\n"
                  << "8. Load\n"
                  << "9. Exit\n";

        const int choice = readInt("Choose: ", MenuMin, MenuMax);
        switch (choice) {
        case 1: createCharacter(); break;
        case 2: selectCharacter(); break;
        case 3: viewStats(); break;
        case 4: viewInventory(); break;
        case 5: equipItem(); break;
        case 6: unequipItem(); break;
        case 7: saveCharacter(); break;
        case 8: loadCharacter(); break;
        case 9: running = false; break;
        default: break;
        }
    }
}

void ConsoleApp::createCharacter()
{
    const std::string name = readLine("Character name: ");
    if (name.empty()) {
        std::cout << "Name cannot be empty.\n";
        return;
    }

    std::cout << "1. Warrior\n2. Mage\n3. Archer\n";
    const int classChoice = readInt("Class: ", 1, 3);
    CharacterClass characterClass = CharacterClass::Warrior;
    if (classChoice == 2) {
        characterClass = CharacterClass::Mage;
    } else if (classChoice == 3) {
        characterClass = CharacterClass::Archer;
    }

    auto character = CharacterFactory::create(characterClass, name);
    CharacterFactory::addStarterItems(*character);
    characters_.push_back(std::move(character));
    selectedIndex_ = static_cast<int>(characters_.size()) - 1;
    std::cout << "Character created and selected.\n";
}

void ConsoleApp::selectCharacter()
{
    if (characters_.empty()) {
        std::cout << "No characters available. Create or load one first.\n";
        return;
    }

    for (std::size_t i = 0; i < characters_.size(); ++i) {
        const Character& character = *characters_[i];
        std::cout << i + 1 << ". " << character.name() << " - " << toString(character.characterClass())
                  << " level " << character.level() << '\n';
    }
    selectedIndex_ = readInt("Select character: ", 1, static_cast<int>(characters_.size())) - 1;
}

void ConsoleApp::viewStats() const
{
    if (!requireSelection()) {
        return;
    }

    const Character& character = *selectedCharacter();
    std::cout << "\nName: " << character.name() << '\n'
              << "Class: " << toString(character.characterClass()) << '\n'
              << "Level: " << character.level() << '\n'
              << "Experience: " << character.experience() << "/" << character.experienceRequiredForNextLevel() << '\n'
              << "Gold: " << character.gold() << "\n\n"
              << "Base Stats\n"
              << character.baseStats() << "\n\n"
              << "Total Stats\n"
              << character.totalStats() << '\n';
}

void ConsoleApp::viewInventory() const
{
    if (!requireSelection()) {
        return;
    }

    const Inventory& inventory = selectedCharacter()->inventory();
    if (inventory.empty()) {
        std::cout << "Inventory is empty.\n";
        return;
    }

    for (std::size_t i = 0; i < inventory.items().size(); ++i) {
        printItem(*inventory.items()[i], i);
    }
}

void ConsoleApp::equipItem()
{
    if (!requireSelection()) {
        return;
    }

    Character& character = *selectedCharacter();
    if (character.inventory().empty()) {
        std::cout << "Inventory is empty.\n";
        return;
    }

    viewInventory();
    const int itemChoice = readInt("Item number to equip: ", 1, static_cast<int>(character.inventory().size()));
    const std::string itemId = character.inventory().items()[static_cast<std::size_t>(itemChoice - 1)]->id();
    const EquipmentSlot slot = readSlot();
    const EquipResult result = character.equipFromInventory(itemId, slot);
    std::cout << result.message << '\n';
}

void ConsoleApp::unequipItem()
{
    if (!requireSelection()) {
        return;
    }

    Character& character = *selectedCharacter();
    for (EquipmentSlot slot : Equipment::allSlots()) {
        const Item* item = character.equipment().itemAt(slot);
        std::cout << toString(slot) << ": " << (item ? item->name() : "Empty") << '\n';
    }

    const EquipmentSlot slot = readSlot();
    if (character.unequipToInventory(slot)) {
        std::cout << "Item unequipped.\n";
    } else {
        std::cout << "Selected slot is empty.\n";
    }
}

void ConsoleApp::saveCharacter() const
{
    if (!requireSelection()) {
        return;
    }

    const Character& character = *selectedCharacter();
    std::string path = readLine("Save path (empty for " + defaultSavePath(character) + "): ");
    if (path.empty()) {
        path = defaultSavePath(character);
    }

    std::string error;
    if (CharacterSerializer::saveToFile(character, path, error)) {
        std::cout << "Saved to " << path << '\n';
    } else {
        std::cout << "Save failed: " << error << '\n';
    }
}

void ConsoleApp::loadCharacter()
{
    const std::string path = readLine("Load path: ");
    if (path.empty()) {
        std::cout << "Path cannot be empty.\n";
        return;
    }

    std::string error;
    auto character = CharacterSerializer::loadFromFile(path, error);
    if (!character) {
        std::cout << "Load failed: " << error << '\n';
        return;
    }

    characters_.push_back(std::move(character));
    selectedIndex_ = static_cast<int>(characters_.size()) - 1;
    std::cout << "Character loaded and selected.\n";
}

Character* ConsoleApp::selectedCharacter()
{
    if (selectedIndex_ < 0 || selectedIndex_ >= static_cast<int>(characters_.size())) {
        return nullptr;
    }
    return characters_[static_cast<std::size_t>(selectedIndex_)].get();
}

const Character* ConsoleApp::selectedCharacter() const
{
    if (selectedIndex_ < 0 || selectedIndex_ >= static_cast<int>(characters_.size())) {
        return nullptr;
    }
    return characters_[static_cast<std::size_t>(selectedIndex_)].get();
}

bool ConsoleApp::requireSelection() const
{
    if (selectedCharacter()) {
        return true;
    }
    std::cout << "No selected character. Create, load, or select a character first.\n";
    return false;
}

int ConsoleApp::readInt(const std::string& prompt, int min, int max)
{
    while (true) {
        std::cout << prompt;
        int value = 0;
        if (std::cin >> value && value >= min && value <= max) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cout << "Enter a number between " << min << " and " << max << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string ConsoleApp::readLine(const std::string& prompt)
{
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

EquipmentSlot ConsoleApp::readSlot()
{
    std::cout << "1. Weapon\n"
              << "2. Helmet\n"
              << "3. Chest\n"
              << "4. Gloves\n"
              << "5. Boots\n"
              << "6. Ring1\n"
              << "7. Ring2\n"
              << "8. Necklace\n";
    const int choice = readInt("Slot: ", 1, 8);
    return Equipment::allSlots()[static_cast<std::size_t>(choice - 1)];
}

void ConsoleApp::printItem(const Item& item, std::size_t index)
{
    std::cout << index + 1 << ". " << item.details() << "\n\n";
}

} // namespace rpg
