#include "LevelSystem.h"
#include <cmath>
#include <algorithm>

namespace RPG {

int LevelSystem::totalExpForLevel(int level) const {
    if (level <= 1) return 0;
    // Kümülatif eşik: her level için gereken ek EXP geometrik büyür
    // EXP(n) = BASE * GROWTH^(n-2)   =>   toplam = sigma_{n=2}^{level}
    int total = 0;
    for (int lv = 2; lv <= level; ++lv) {
        total += static_cast<int>(
            Constants::BASE_EXP_REQUIRED
            * std::pow(Constants::EXP_GROWTH_FACTOR, lv - 2));
    }
    return total;
}

int LevelSystem::calculateLevel(int totalExp) const {
    int level = 1;
    while (level < Constants::MAX_LEVEL
           && totalExp >= totalExpForLevel(level + 1)) {
        ++level;
    }
    return level;
}

int LevelSystem::expToNextLevel(int totalExp, int currentLevel) const {
    if (currentLevel >= Constants::MAX_LEVEL) return 0;
    return totalExpForLevel(currentLevel + 1) - totalExp;
}

} // namespace RPG
