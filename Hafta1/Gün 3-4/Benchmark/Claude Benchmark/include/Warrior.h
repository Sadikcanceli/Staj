#pragma once
#include "Character.h"

namespace RPG {
class Warrior : public Character {
public:
    Warrior();
protected:
    [[nodiscard]] Stats getInitialStats()  const override;
    void applyLevelUpStats()                     override;
};
} // namespace RPG
