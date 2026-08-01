#pragma once
#include "Character.h"

class Mage : public Character {
public:
    Mage(int id, const std::string& name, int level = 1, int experience = 0, int gold = 0);
    ~Mage() override = default;

    void applyLevelUpBonus() override;
};
