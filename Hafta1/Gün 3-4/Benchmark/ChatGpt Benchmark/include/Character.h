#pragma once

#include "Equipment.h"
#include "Inventory.h"
#include "Stats.h"

#include <memory>
#include <string>

namespace rpg {

enum class CharacterClass {
    Warrior,
    Mage,
    Archer
};

std::string toString(CharacterClass characterClass);
bool characterClassFromString(const std::string& value, CharacterClass& characterClass);

class Character {
public:
    Character(std::string id, std::string name, int level, int experience, int gold);
    virtual ~Character() = default;

    const std::string& id() const;
    const std::string& name() const;
    int level() const;
    int experience() const;
    int gold() const;
    const Stats& baseStats() const;
    Stats totalStats() const;
    Inventory& inventory();
    const Inventory& inventory() const;
    Equipment& equipment();
    const Equipment& equipment() const;

    void addGold(int amount);
    void gainExperience(int amount);
    int experienceRequiredForNextLevel() const;
    EquipResult equipFromInventory(const std::string& itemId, EquipmentSlot slot);
    bool unequipToInventory(EquipmentSlot slot);

    virtual CharacterClass characterClass() const = 0;
    virtual Stats initialStats() const = 0;
    virtual Stats levelUpBonus() const = 0;

    void setBaseStats(const Stats& stats);
    void setInventory(Inventory inventory);
    void setEquipment(Equipment equipment);

private:
    static int requiredExperienceForLevel(int level);
    void applyLevelUp();

    std::string id_;
    std::string name_;
    int level_;
    int experience_;
    int gold_;
    Stats baseStats_;
    Inventory inventory_;
    Equipment equipment_;
};

class Warrior final : public Character {
public:
    explicit Warrior(std::string id, std::string name);
    Warrior(std::string id, std::string name, int level, int experience, int gold, Stats stats);
    CharacterClass characterClass() const override;
    Stats initialStats() const override;
    Stats levelUpBonus() const override;
};

class Mage final : public Character {
public:
    explicit Mage(std::string id, std::string name);
    Mage(std::string id, std::string name, int level, int experience, int gold, Stats stats);
    CharacterClass characterClass() const override;
    Stats initialStats() const override;
    Stats levelUpBonus() const override;
};

class Archer final : public Character {
public:
    explicit Archer(std::string id, std::string name);
    Archer(std::string id, std::string name, int level, int experience, int gold, Stats stats);
    CharacterClass characterClass() const override;
    Stats initialStats() const override;
    Stats levelUpBonus() const override;
};

} // namespace rpg
