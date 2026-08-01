#include "LevelSystem.h"
#include <cmath>
#include <algorithm>

namespace RPG {

int LevelSystem::thresholdForLevel(int level) const
{
    if (level <= 1) return 0;

    // Kümülatif EXP eşiği: her level için ek gereken EXP büyür
    // Level 2: 100, Level 3: 250, Level 4: 450 ...
    // Ek EXP(n) = BASE * n => toplam = BASE * n*(n+1)/2 - BASE
    // Basit döngü ile hesaplanır; MAX_LEVEL=100 için performans sorun değil
    int total = 0;
    for (int lv = 2; lv <= level; ++lv) {
        total += static_cast<int>(Constants::BASE_EXP_REQUIRED
                                  * std::pow(Constants::EXP_GROWTH_FACTOR, lv - 2));
    }
    return total;
}

int LevelSystem::getRequiredExpForLevel(int level) const
{
    return thresholdForLevel(level);
}

int LevelSystem::calculateLevel(int totalExp) const
{
    int level = 1;
    while (level < Constants::MAX_LEVEL
           && totalExp >= thresholdForLevel(level + 1)) {
        ++level;
    }
    return level;
}

int LevelSystem::expToNextLevel(int totalExp, int currentLevel) const
{
    if (currentLevel >= Constants::MAX_LEVEL) return 0;
    return thresholdForLevel(currentLevel + 1) - totalExp;
}

} // namespace RPG
