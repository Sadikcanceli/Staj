#pragma once

#include "../../common/Constants.h"

/**
 * @file LevelSystem.h
 * @brief EXP/Level hesaplama stratejisi.
 *
 * Strategy Pattern: Level hesaplama mantığı Character'dan soyutlanmıştır.
 * İleride farklı bir formül (linear, prestige vb.) kullanmak istenirse
 * yalnızca bu sınıf değişir; Character kodu dokunulmaz kalır.
 */

namespace RPG {

class LevelSystem
{
public:
    LevelSystem() = default;

    /**
     * @brief Verilen level'a ulaşmak için gereken toplam EXP'yi döndürür.
     *
     * Formül: BASE * GROWTH^(level-1)
     * Level 1 → 100 EXP
     * Level 2 → 250 EXP  (100 + 150)
     * Level 3 → 450 EXP  (100 + 150 + 200)
     */
    [[nodiscard]] int getRequiredExpForLevel(int level) const;

    /**
     * @brief Mevcut EXP ile hangi levelde olunması gerektiğini hesaplar.
     *
     * @param totalExp Karakterin toplamda kazandığı EXP
     * @return Hesaplanan level (1-MAX_LEVEL arası)
     */
    [[nodiscard]] int calculateLevel(int totalExp) const;

    /**
     * @brief Bir sonraki level için gereken kalan EXP miktarı.
     */
    [[nodiscard]] int expToNextLevel(int totalExp, int currentLevel) const;

private:
    /**
     * @brief level numarasına karşılık gelen EXP eşiğini hesaplar.
     *        Level 1 için 100, level 2 için 250, ...
     */
    [[nodiscard]] int thresholdForLevel(int level) const;
};

} // namespace RPG
