#pragma once
#include "Constants.h"

/**
 * @file LevelSystem.h
 * @brief Strategy Pattern — EXP/Level hesaplama mantığı.
 */

namespace RPG {

class LevelSystem {
public:
    LevelSystem() = default;

    /** Verilen levele ulaşmak için gereken toplam EXP eşiği. */
    [[nodiscard]] int totalExpForLevel(int level) const;

    /** Toplam EXP'ye göre kaçıncı levelde olunduğunu hesaplar. */
    [[nodiscard]] int calculateLevel(int totalExp) const;

    /** Bir sonraki levele kalan EXP. */
    [[nodiscard]] int expToNextLevel(int totalExp, int currentLevel) const;
};

} // namespace RPG
