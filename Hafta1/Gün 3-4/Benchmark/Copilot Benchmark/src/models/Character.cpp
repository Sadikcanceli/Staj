#include "models/Character.h"
#include "models/LevelUpStrategy.h"

#include <algorithm>
#include <stdexcept>

namespace
{
constexpr int kDefaultLevel = 1;
constexpr int kDefaultExperience = 0;
constexpr int kDefaultGold = 100;
}

Character::Character(int id, const std::string& name, CharacterClass characterClass, std::shared_ptr<LevelUpStrategy> strategy)
    : id_(id)
    , name_(name)
    , characterClass_(characterClass)
    , level_(kDefaultLevel)
    , experience_(kDefaultExperience)
    , gold_(kDefaultGold)
    , stats_({120, 40, 10, 8, 6, 10})
    , levelUpStrategy_(std::move(strategy))
{
}

std::string Character::className() const
{
    return characterClassToString(characterClass_);
}

int Character::id() const
{
    return id_;
}

const std::string& Character::name() const
{
    return name_;
}

CharacterClass Character::characterClass() const
{
    return characterClass_;
}

int Character::level() const
{
    return level_;
}

int Character::experience() const
{
    return experience_;
}

int Character::gold() const
{
    return gold_;
}

int Character::stat(StatType type) const
{
    return stats_.at(static_cast<std::size_t>(type));
}

const std::array<int, 6>& Character::stats() const
{
    return stats_;
}

void Character::setName(const std::string& name)
{
    name_ = name;
}

void Character::setGold(int gold)
{
    gold_ = gold;
}

void Character::addExperience(int amount)
{
    if (amount < 0) {
        throw std::invalid_argument("Experience amount cannot be negative.");
    }

    experience_ += amount;
    while (experience_ >= 100 + (level_ - 1) * 150) {
        levelUp();
    }
}

void Character::addGold(int amount)
{
    if (amount < 0) {
        throw std::invalid_argument("Gold amount cannot be negative.");
    }

    gold_ += amount;
}

void Character::setStat(StatType type, int value)
{
    if (value < 0) {
        throw std::invalid_argument("Stat values cannot be negative.");
    }

    stats_.at(static_cast<std::size_t>(type)) = value;
}

void Character::applyStatDelta(StatType type, int delta)
{
    const auto index = static_cast<std::size_t>(type);
    const int nextValue = stats_.at(index) + delta;
    if (nextValue < 0) {
        throw std::invalid_argument("Stat values cannot become negative.");
    }
    stats_.at(index) = nextValue;
}

void Character::levelUp()
{
    ++level_;
    if (levelUpStrategy_) {
        levelUpStrategy_->apply(*this);
    }
}

std::string characterClassToString(CharacterClass characterClass)
{
    switch (characterClass) {
    case CharacterClass::Warrior:
        return "Warrior";
    case CharacterClass::Mage:
        return "Mage";
    case CharacterClass::Archer:
        return "Archer";
    }
    return "Unknown";
}

CharacterClass stringToCharacterClass(const std::string& text)
{
    if (text == "Warrior") {
        return CharacterClass::Warrior;
    }
    if (text == "Mage") {
        return CharacterClass::Mage;
    }
    if (text == "Archer") {
        return CharacterClass::Archer;
    }
    return CharacterClass::Warrior;
}

std::string statTypeToString(StatType type)
{
    switch (type) {
    case StatType::HP:
        return "HP";
    case StatType::Mana:
        return "Mana";
    case StatType::Strength:
        return "Strength";
    case StatType::Dexterity:
        return "Dexterity";
    case StatType::Intelligence:
        return "Intelligence";
    case StatType::Defense:
        return "Defense";
    }
    return "Unknown";
}
