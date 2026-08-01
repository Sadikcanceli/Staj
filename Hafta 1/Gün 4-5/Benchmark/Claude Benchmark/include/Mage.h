#pragma once
#include "Character.h"

namespace RPG {
class Mage : public Character {
public:
    Mage();
protected:
    [[nodiscard]] Stats getInitialStats()  const override;
    void applyLevelUpStats()                     override;
};
} // namespace RPG
