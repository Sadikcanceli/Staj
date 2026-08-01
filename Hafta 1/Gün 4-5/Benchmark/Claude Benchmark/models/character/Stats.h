#pragma once

/**
 * @file Stats.h
 * @brief Karakter stat verilerini tutan value object.
 *
 * Stats, Character'ın raw veri deposudur. Bunun ayrı bir struct olması:
 * - Stat grubunu bir bütün olarak geçirebilmemizi sağlar (item bonus uygulama vb.)
 * - Karakter sınıfları arası başlangıç stat paylaşımını kolaylaştırır.
 */

namespace RPG {

struct Stats
{
    int hp           = 0;
    int maxHp        = 0;
    int mana         = 0;
    int maxMana      = 0;
    int strength     = 0;
    int dexterity    = 0;
    int intelligence = 0;
    int defense      = 0;

    // Negatif değerlere izin vermeden iki stat toplanır
    Stats& operator+=(const Stats& other)
    {
        hp           = qMax(0, hp + other.hp);
        maxHp        = qMax(0, maxHp + other.maxHp);
        mana         = qMax(0, mana + other.mana);
        maxMana      = qMax(0, maxMana + other.maxMana);
        strength     = qMax(0, strength + other.strength);
        dexterity    = qMax(0, dexterity + other.dexterity);
        intelligence = qMax(0, intelligence + other.intelligence);
        defense      = qMax(0, defense + other.defense);
        return *this;
    }

    Stats& operator-=(const Stats& other)
    {
        hp           = qMax(0, hp - other.hp);
        maxHp        = qMax(0, maxHp - other.maxHp);
        mana         = qMax(0, mana - other.mana);
        maxMana      = qMax(0, maxMana - other.maxMana);
        strength     = qMax(0, strength - other.strength);
        dexterity    = qMax(0, dexterity - other.dexterity);
        intelligence = qMax(0, intelligence - other.intelligence);
        defense      = qMax(0, defense - other.defense);
        return *this;
    }
};

} // namespace RPG
