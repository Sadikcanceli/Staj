#include "managers/SaveManager.h"
#include "managers/CharacterFactory.h"
#include "models/Weapon.h"
#include "models/Armor.h"
#include "models/Potion.h"
#include "models/Accessory.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace
{
std::string trim(const std::string& input)
{
    const auto begin = input.find_first_not_of(" \t\r\n");
    if (begin == std::string::npos) {
        return "";
    }
    const auto end = input.find_last_not_of(" \t\r\n");
    return input.substr(begin, end - begin + 1);
}

std::shared_ptr<Item> createItemFromLine(const std::string& line)
{
    std::stringstream stream(line);
    std::string token;
    std::vector<std::string> parts;
    while (std::getline(stream, token, '|')) {
        parts.push_back(trim(token));
    }
    if (parts.size() < 8) {
        return nullptr;
    }

    const int id = std::stoi(parts[0]);
    const std::string name = parts[1];
    const std::string description = parts[2];
    const double weight = std::stod(parts[3]);
    const int value = std::stoi(parts[4]);
    const int requiredLevel = std::stoi(parts[5]);
    const Rarity rarity = stringToRarity(parts[6]);
    const std::string type = parts[7];

    if (type == "weapon") {
        return std::make_shared<Weapon>(id, name, description, weight, value, requiredLevel, rarity,
                                         std::stoi(parts[8]), std::stoi(parts[9]), std::stod(parts[10]));
    }
    if (type == "armor") {
        return std::make_shared<Armor>(id, name, description, weight, value, requiredLevel, rarity,
                                       std::stoi(parts[8]), std::stoi(parts[9]), std::stoi(parts[10]));
    }
    if (type == "potion") {
        return std::make_shared<Potion>(id, name, description, weight, value, requiredLevel, rarity,
                                        std::stoi(parts[8]), std::stoi(parts[9]), std::stoi(parts[10]));
    }
    return std::make_shared<Accessory>(id, name, description, weight, value, requiredLevel, rarity,
                                       std::stoi(parts[8]), parts.size() > 9 ? parts[9] : "");
}
}

bool SaveManager::saveCharacter(const Character& character, const InventoryManager& inventory, const std::string& path) const
{
    std::ofstream output(path, std::ios::trunc);
    if (!output.is_open()) {
        std::cerr << "Unable to open file for writing: " << path << '\n';
        return false;
    }

    output << "character|" << character.id() << '|'
           << character.name() << '|'
           << character.className() << '|'
           << character.level() << '|'
           << character.experience() << '|'
           << character.gold() << '|';
    for (const int stat : character.stats()) {
        output << stat << ',';
    }
    output << '\n';

    for (const auto& item : inventory.items()) {
        if (!item) {
            continue;
        }
        output << "item|" << item->id() << '|'
               << item->name() << '|'
               << item->description() << '|'
               << item->weight() << '|'
               << item->value() << '|'
               << item->requiredLevel() << '|'
               << item->rarityText() << '|'
               << item->typeName() << '|';

        if (const auto weapon = std::dynamic_pointer_cast<Weapon>(item)) {
            output << weapon->attackBonus() << '|' << weapon->criticalChance() << '|' << weapon->attackSpeed();
        } else if (const auto armor = std::dynamic_pointer_cast<Armor>(item)) {
            output << armor->defenseBonus() << '|' << armor->magicResistance() << '|' << armor->durability();
        } else if (const auto potion = std::dynamic_pointer_cast<Potion>(item)) {
            output << potion->healAmount() << '|' << potion->manaRestore() << '|' << potion->cooldown();
        } else if (const auto accessory = std::dynamic_pointer_cast<Accessory>(item)) {
            output << accessory->statBonus() << '|' << accessory->passiveEffect();
        }
        output << '\n';
    }

    for (const auto& entry : inventory.equippedItems()) {
        const auto& item = entry.second;
        if (item) {
            output << "equipped|" << equipmentSlotToString(entry.first) << '|' << item->id() << '\n';
        }
    }

    output.close();
    return true;
}

bool SaveManager::loadCharacter(const std::string& path, std::unique_ptr<Character>& character, std::unique_ptr<InventoryManager>& inventory) const
{
    std::ifstream input(path);
    if (!input.is_open()) {
        std::cerr << "Unable to open file for reading: " << path << '\n';
        return false;
    }

    std::string line;
    std::getline(input, line);
    if (line.empty()) {
        return false;
    }

    std::stringstream stream(line);
    std::string token;
    std::vector<std::string> parts;
    while (std::getline(stream, token, '|')) {
        parts.push_back(trim(token));
    }

    if (parts.size() < 7) {
        return false;
    }

    const int id = std::stoi(parts[1]);
    const std::string name = parts[2];
    const CharacterClass characterClass = stringToCharacterClass(parts[3]);

    auto loadedCharacter = CharacterFactory::createCharacter(id, name, characterClass);
    loadedCharacter->setGold(std::stoi(parts[6]));
    loadedCharacter->addExperience(std::stoi(parts[5]));

    std::stringstream statsStream(parts[7]);
    std::string statToken;
    std::vector<int> stats;
    while (std::getline(statsStream, statToken, ',')) {
        if (!statToken.empty()) {
            stats.push_back(std::stoi(trim(statToken)));
        }
    }
    for (std::size_t index = 0; index < stats.size() && index < 6; ++index) {
        loadedCharacter->setStat(static_cast<StatType>(index), stats[index]);
    }

    character = std::move(loadedCharacter);
    inventory = std::make_unique<InventoryManager>(*character);

    while (std::getline(input, line)) {
        if (line.rfind("item|", 0) == 0) {
            const auto item = createItemFromLine(line.substr(5));
            if (item) {
                inventory->addItem(item);
            }
        } else if (line.rfind("equipped|", 0) == 0) {
            std::stringstream equippedStream(line.substr(9));
            std::string slotText;
            std::getline(equippedStream, slotText, '|');
            std::string idText;
            std::getline(equippedStream, idText, '|');
            const EquipmentSlot slot = stringToEquipmentSlot(trim(slotText));
            const int itemId = std::stoi(trim(idText));
            for (const auto& item : inventory->items()) {
                if (item && item->id() == itemId) {
                    inventory->equipItem(item);
                    break;
                }
            }
            (void)slot;
        }
    }

    return true;
}
