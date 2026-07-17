#include "CharacterSerializer.h"

#include <fstream>
#include <sstream>
#include <utility>

namespace rpg {
namespace {

bool getObjectField(const json::Value::Object& object, const std::string& key, const json::Value*& output)
{
    const auto it = object.find(key);
    if (it == object.end()) {
        return false;
    }
    output = &it->second;
    return true;
}

bool getString(const json::Value::Object& object, const std::string& key, std::string& output)
{
    const auto it = object.find(key);
    if (it == object.end() || !it->second.isString()) {
        return false;
    }
    output = it->second.asString();
    return true;
}

bool getNumber(const json::Value::Object& object, const std::string& key, double& output)
{
    const auto it = object.find(key);
    if (it == object.end() || !it->second.isNumber()) {
        return false;
    }
    output = it->second.asNumber();
    return true;
}

json::Value statsToJson(const Stats& stats)
{
    return json::Value(json::Value::Object{
        {"hp", json::Value(static_cast<double>(stats.hp))},
        {"mana", json::Value(static_cast<double>(stats.mana))},
        {"strength", json::Value(static_cast<double>(stats.strength))},
        {"dexterity", json::Value(static_cast<double>(stats.dexterity))},
        {"intelligence", json::Value(static_cast<double>(stats.intelligence))},
        {"defense", json::Value(static_cast<double>(stats.defense))},
    });
}

bool statsFromJson(const json::Value& value, Stats& stats)
{
    if (!value.isObject()) {
        return false;
    }

    const auto& object = value.asObject();
    double hp = 0.0;
    double mana = 0.0;
    double strength = 0.0;
    double dexterity = 0.0;
    double intelligence = 0.0;
    double defense = 0.0;
    if (!getNumber(object, "hp", hp) || !getNumber(object, "mana", mana)
        || !getNumber(object, "strength", strength) || !getNumber(object, "dexterity", dexterity)
        || !getNumber(object, "intelligence", intelligence) || !getNumber(object, "defense", defense)) {
        return false;
    }

    stats = {static_cast<int>(hp),
             static_cast<int>(mana),
             static_cast<int>(strength),
             static_cast<int>(dexterity),
             static_cast<int>(intelligence),
             static_cast<int>(defense)};
    return true;
}

bool hasDuplicateAcrossInventoryAndEquipment(const Inventory& inventory, const Equipment& equipment, std::string& duplicateId)
{
    for (const auto& item : inventory.items()) {
        if (equipment.containsItemId(item->id())) {
            duplicateId = item->id();
            return true;
        }
    }
    return false;
}

} // namespace

bool CharacterSerializer::saveToFile(const Character& character, const std::string& filePath, std::string& error)
{
    std::ofstream file(filePath);
    if (!file) {
        error = "Cannot open file for writing: " + filePath;
        return false;
    }

    file << toJson(character).stringify() << '\n';
    return true;
}

std::unique_ptr<Character> CharacterSerializer::loadFromFile(const std::string& filePath, std::string& error)
{
    std::ifstream file(filePath);
    if (!file) {
        error = "Cannot open file for reading: " + filePath;
        return nullptr;
    }

    std::ostringstream buffer;
    buffer << file.rdbuf();

    json::Value root;
    if (!json::parse(buffer.str(), root, error)) {
        error = "Invalid JSON: " + error;
        return nullptr;
    }

    return fromJson(root, error);
}

json::Value CharacterSerializer::toJson(const Character& character)
{
    json::Value::Object characterObject{
        {"id", json::Value(character.id())},
        {"name", json::Value(character.name())},
        {"class", json::Value(toString(character.characterClass()))},
        {"level", json::Value(static_cast<double>(character.level()))},
        {"experience", json::Value(static_cast<double>(character.experience()))},
        {"gold", json::Value(static_cast<double>(character.gold()))},
        {"stats", statsToJson(character.baseStats())},
    };

    return json::Value(json::Value::Object{
        {"schemaVersion", json::Value(1.0)},
        {"character", json::Value(std::move(characterObject))},
        {"inventory", character.inventory().toJson()},
        {"equipment", character.equipment().toJson()},
    });
}

std::unique_ptr<Character> CharacterSerializer::fromJson(const json::Value& value, std::string& error)
{
    if (!value.isObject()) {
        error = "Save root must be a JSON object.";
        return nullptr;
    }

    const auto& root = value.asObject();
    double schemaVersion = 0.0;
    if (!getNumber(root, "schemaVersion", schemaVersion) || static_cast<int>(schemaVersion) != 1) {
        error = "Unsupported or missing schemaVersion.";
        return nullptr;
    }

    const json::Value* characterValue = nullptr;
    const json::Value* inventoryValue = nullptr;
    const json::Value* equipmentValue = nullptr;
    if (!getObjectField(root, "character", characterValue) || !getObjectField(root, "inventory", inventoryValue)
        || !getObjectField(root, "equipment", equipmentValue) || !characterValue->isObject()) {
        error = "Save file is missing required root fields.";
        return nullptr;
    }

    const auto& characterObject = characterValue->asObject();
    std::string id;
    std::string name;
    std::string className;
    double level = 0.0;
    double experience = 0.0;
    double gold = 0.0;
    const json::Value* statsValue = nullptr;
    if (!getString(characterObject, "id", id) || !getString(characterObject, "name", name)
        || !getString(characterObject, "class", className) || !getNumber(characterObject, "level", level)
        || !getNumber(characterObject, "experience", experience) || !getNumber(characterObject, "gold", gold)
        || !getObjectField(characterObject, "stats", statsValue)) {
        error = "Character has missing or invalid fields.";
        return nullptr;
    }

    CharacterClass characterClass;
    Stats stats;
    if (!characterClassFromString(className, characterClass) || !statsFromJson(*statsValue, stats)) {
        error = "Character class or stats are invalid.";
        return nullptr;
    }
    if (id.empty() || name.empty() || level < 1.0 || experience < 0.0 || gold < 0.0) {
        error = "Character contains invalid values.";
        return nullptr;
    }

    std::unique_ptr<Character> character;
    switch (characterClass) {
    case CharacterClass::Warrior:
        character = std::make_unique<Warrior>(id, name, static_cast<int>(level), static_cast<int>(experience), static_cast<int>(gold), stats);
        break;
    case CharacterClass::Mage:
        character = std::make_unique<Mage>(id, name, static_cast<int>(level), static_cast<int>(experience), static_cast<int>(gold), stats);
        break;
    case CharacterClass::Archer:
        character = std::make_unique<Archer>(id, name, static_cast<int>(level), static_cast<int>(experience), static_cast<int>(gold), stats);
        break;
    }

    Inventory inventory;
    Equipment equipment;
    if (!inventory.loadFromJson(*inventoryValue, error) || !equipment.loadFromJson(*equipmentValue, error)) {
        return nullptr;
    }

    for (EquipmentSlot slot : Equipment::allSlots()) {
        const Item* item = equipment.itemAt(slot);
        if (item && item->requiredLevel() > static_cast<int>(level)) {
            error = "Equipped item requires a higher level: " + item->name();
            return nullptr;
        }
    }

    std::string duplicateId;
    if (hasDuplicateAcrossInventoryAndEquipment(inventory, equipment, duplicateId)) {
        error = "Same item appears in inventory and equipment: " + duplicateId;
        return nullptr;
    }

    character->setInventory(std::move(inventory));
    character->setEquipment(std::move(equipment));
    return character;
}

} // namespace rpg
