#pragma once
#include "Character.h"

class Archer : public Character {
public:
    Archer(int id, const std::string& name, int level = 1, int experience = 0, int gold = 0);
    ~Archer() override = default;

    void applyLevelUpBonus() override;
};
