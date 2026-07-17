#pragma once
#include "Character.h"

class Warrior : public Character {
public:
    Warrior(int id, const std::string& name, int level = 1, int experience = 0, int gold = 0);
    ~Warrior() override = default;

    void applyLevelUpBonus() override;
};
