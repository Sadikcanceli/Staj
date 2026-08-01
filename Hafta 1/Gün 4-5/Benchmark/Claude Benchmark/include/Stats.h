#pragma once
#include <algorithm>

/**
 * @file Stats.h
 * @brief Karakter stat verilerini tutan value object.
 *        operator+= / operator-= ile negatif stat koruması sağlar.
 */

namespace RPG {

struct Stats {
    int hp           = 0;
    int maxHp        = 0;
    int mana         = 0;
    int maxMana      = 0;
    int strength     = 0;
    int dexterity    = 0;
    int intelligence = 0;
    int defense      = 0;

    Stats& operator+=(const Stats& o) {
        hp           = std::max(0, hp           + o.hp);
        maxHp        = std::max(0, maxHp        + o.maxHp);
        mana         = std::max(0, mana         + o.mana);
        maxMana      = std::max(0, maxMana      + o.maxMana);
        strength     = std::max(0, strength     + o.strength);
        dexterity    = std::max(0, dexterity    + o.dexterity);
        intelligence = std::max(0, intelligence + o.intelligence);
        defense      = std::max(0, defense      + o.defense);
        return *this;
    }
    Stats& operator-=(const Stats& o) {
        hp           = std::max(0, hp           - o.hp);
        maxHp        = std::max(0, maxHp        - o.maxHp);
        mana         = std::max(0, mana         - o.mana);
        maxMana      = std::max(0, maxMana      - o.maxMana);
        strength     = std::max(0, strength     - o.strength);
        dexterity    = std::max(0, dexterity    - o.dexterity);
        intelligence = std::max(0, intelligence - o.intelligence);
        defense      = std::max(0, defense      - o.defense);
        return *this;
    }
};

} // namespace RPG
