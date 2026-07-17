#pragma once
#include "Character.h"

namespace RPG {
class Archer : public Character {
public:
    Archer();
protected:
    [[nodiscard]] Stats getInitialStats()  const override;
    void applyLevelUpStats()                     override;
};
} // namespace RPG
