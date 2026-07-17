#include "Character.h"

#include <algorithm>
#include <cctype>
#include <utility>

namespace rpg {
namespace {

constexpr int InitialLevel = 1;
constexpr int InitialExperience = 0;
constexpr int InitialGold = 50;
constexpr int BaseExperienceRequirement = 100;
constexpr int ExperienceGrowthPerLevel = 50;

std::string lower(std::string value)
{
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char ch) {
        return static_cast<char>(std::tolower(ch));
    });
    return value;
}

} // namespace

std::string toString(CharacterClass characterClass)
{
    switch (characterClass) {
    case CharacterClass::Warrior: return "Warrior";
    case CharacterClass::Mage: return "Mage";
    case CharacterClass::Archer: return "Archer";
    }
    return "Unknown";
}

bool characterClassFromString(const std::string& value, CharacterClass& characterClass)
{
    const std::string normalized = lower(value);
    if (normalized == "warrior") {
        characterClass = CharacterClass::Warrior;
        return true;
    }
    if (normalized == "mage") {
        characterClass = CharacterClass::Mage;
        return true;
    }
    if (normalized == "archer") {
        characterClass = CharacterClass::Archer;
        return true;
    }
    return false;
}

Character::Character(std::string id, std::string name, int level, int experience, int gold)
    : id_(std::move(id))
    , name_(std::move(name))
    , level_(level)
    , experience_(experience)
    , gold_(gold)
{
}

const std::string& Character::id() const { return id_; }
const std::string& Character::name() const { return name_; }
int Character::level() const { return level_; }
int Character::experience() const { return experience_; }
int Character::gold() const { return gold_; }
const Stats& Character::baseStats() const { return baseStats_; }
Stats Character::totalStats() const { return baseStats_ + equipment_.totalBonus(); }
Inventory& Character::inventory() { return inventory_; }
const Inventory& Character::inventory() const { return inventory_; }
Equipment& Character::equipment() { return equipment_; }
const Equipment& Character::equipment() const { return equipment_; }

void Character::addGold(int amount)
{
    gold_ += amount;
    if (gold_ < 0) {
        gold_ = 0;
    }
}

void Character::gainExperience(int amount)
{
    if (amount <= 0) {
        return;
    }
    experience_ += amount;
    while (experience_ >= requiredExperienceForLevel(level_)) {
        experience_ -= requiredExperienceForLevel(level_);
        applyLevelUp();
    }
}

int Character::experienceRequiredForNextLevel() const
{
    return requiredExperienceForLevel(level_);
}

EquipResult Character::equipFromInventory(const std::string& itemId, EquipmentSlot slot)
{
    const Item* candidate = inventory_.findById(itemId);
    if (!candidate) {
        return {false, "Item not found in inventory."};
    }

    const EquipResult validation = equipment_.canEquipItem(*candidate, slot, level_);
    if (!validation.success) {
        return validation;
    }

    auto item = inventory_.removeItemById(itemId);
    return equipment_.equip(std::move(item), slot, level_);
}

bool Character::unequipToInventory(EquipmentSlot slot)
{
    auto item = equipment_.unequip(slot);
    if (!item) {
        return false;
    }
    return inventory_.addItem(std::move(item));
}

void Character::setBaseStats(const Stats& stats)
{
    baseStats_ = stats;
}

void Character::setInventory(Inventory inventory)
{
    inventory_ = std::move(inventory);
}

void Character::setEquipment(Equipment equipment)
{
    equipment_ = std::move(equipment);
}

int Character::requiredExperienceForLevel(int level)
{
    return BaseExperienceRequirement + ((level - 1) * ExperienceGrowthPerLevel);
}

void Character::applyLevelUp()
{
    ++level_;
    baseStats_ += levelUpBonus();
}

Warrior::Warrior(std::string id, std::string name)
    : Character(std::move(id), std::move(name), InitialLevel, InitialExperience, InitialGold)
{
    setBaseStats(initialStats());
}

Warrior::Warrior(std::string id, std::string name, int level, int experience, int gold, Stats stats)
    : Character(std::move(id), std::move(name), level, experience, gold)
{
    setBaseStats(stats);
}

CharacterClass Warrior::characterClass() const { return CharacterClass::Warrior; }
Stats Warrior::initialStats() const { return {140, 30, 16, 8, 4, 12}; }
Stats Warrior::levelUpBonus() const { return {18, 3, 4, 1, 0, 3}; }

Mage::Mage(std::string id, std::string name)
    : Character(std::move(id), std::move(name), InitialLevel, InitialExperience, InitialGold)
{
    setBaseStats(initialStats());
}

Mage::Mage(std::string id, std::string name, int level, int experience, int gold, Stats stats)
    : Character(std::move(id), std::move(name), level, experience, gold)
{
    setBaseStats(stats);
}

CharacterClass Mage::characterClass() const { return CharacterClass::Mage; }
Stats Mage::initialStats() const { return {85, 140, 4, 8, 18, 5}; }
Stats Mage::levelUpBonus() const { return {8, 18, 0, 1, 5, 1}; }

Archer::Archer(std::string id, std::string name)
    : Character(std::move(id), std::move(name), InitialLevel, InitialExperience, InitialGold)
{
    setBaseStats(initialStats());
}

Archer::Archer(std::string id, std::string name, int level, int experience, int gold, Stats stats)
    : Character(std::move(id), std::move(name), level, experience, gold)
{
    setBaseStats(stats);
}

CharacterClass Archer::characterClass() const { return CharacterClass::Archer; }
Stats Archer::initialStats() const { return {105, 55, 9, 17, 7, 7}; }
Stats Archer::levelUpBonus() const { return {12, 6, 2, 4, 1, 2}; }

} // namespace rpg
