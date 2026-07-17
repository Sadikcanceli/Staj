#pragma once

#include <array>
#include <memory>
#include <vector>
#include <string>

enum class CharacterClass
{
    Warrior,
    Mage,
    Archer
};

enum class StatType
{
    HP,
    Mana,
    Strength,
    Dexterity,
    Intelligence,
    Defense
};

class LevelUpStrategy;

class Character
{
public:
    Character(int id, const std::string& name, CharacterClass characterClass, std::shared_ptr<LevelUpStrategy> strategy);
    virtual ~Character() = default;

    virtual std::string className() const;

    int id() const;
    const std::string& name() const;
    CharacterClass characterClass() const;
    int level() const;
    int experience() const;
    int gold() const;
    int stat(StatType type) const;
    const std::array<int, 6>& stats() const;

    void setName(const std::string& name);
    void setGold(int gold);
    void addExperience(int amount);
    void addGold(int amount);
    void setStat(StatType type, int value);
    void applyStatDelta(StatType type, int delta);

protected:
    void levelUp();

private:
    int id_;
    std::string name_;
    CharacterClass characterClass_;
    int level_;
    int experience_;
    int gold_;
    std::array<int, 6> stats_;
    std::shared_ptr<LevelUpStrategy> levelUpStrategy_;
};

std::string characterClassToString(CharacterClass characterClass);
CharacterClass stringToCharacterClass(const std::string& text);
std::string statTypeToString(StatType type);
