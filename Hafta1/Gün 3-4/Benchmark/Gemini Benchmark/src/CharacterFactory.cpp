#include "CharacterFactory.h"
#include "Warrior.h"
#include "Mage.h"
#include "Archer.h"

std::shared_ptr<Character> CharacterFactory::createCharacter(const std::string& charClass, const std::string& name, int id) {
    if (charClass == "Warrior") return std::make_shared<Warrior>(id, name);
    if (charClass == "Mage") return std::make_shared<Mage>(id, name);
    if (charClass == "Archer") return std::make_shared<Archer>(id, name);
    return nullptr;
}

std::shared_ptr<Character> CharacterFactory::createCharacterFromMap(const std::map<std::string, std::string>& data) {
    if (data.find("class") == data.end()) return nullptr;

    std::string charClass = data.at("class");
    std::string name = data.count("name") ? data.at("name") : "Unknown";
    int id = data.count("id") ? std::stoi(data.at("id")) : 1;
    int level = data.count("level") ? std::stoi(data.at("level")) : 1;
    int exp = data.count("experience") ? std::stoi(data.at("experience")) : 0;
    int gold = data.count("gold") ? std::stoi(data.at("gold")) : 0;

    std::shared_ptr<Character> character = nullptr;
    if (charClass == "Warrior") character = std::make_shared<Warrior>(id, name, level, exp, gold);
    else if (charClass == "Mage") character = std::make_shared<Mage>(id, name, level, exp, gold);
    else if (charClass == "Archer") character = std::make_shared<Archer>(id, name, level, exp, gold);

    if (character) {
        character->loadFromSerialized(data);
    }
    return character;
}
