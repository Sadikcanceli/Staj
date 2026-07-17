#include "Stats.h"

#include <ostream>

namespace rpg {

Stats& Stats::operator+=(const Stats& other)
{
    hp += other.hp;
    mana += other.mana;
    strength += other.strength;
    dexterity += other.dexterity;
    intelligence += other.intelligence;
    defense += other.defense;
    return *this;
}

Stats& Stats::operator-=(const Stats& other)
{
    hp -= other.hp;
    mana -= other.mana;
    strength -= other.strength;
    dexterity -= other.dexterity;
    intelligence -= other.intelligence;
    defense -= other.defense;
    return *this;
}

Stats operator+(Stats left, const Stats& right)
{
    left += right;
    return left;
}

Stats operator-(Stats left, const Stats& right)
{
    left -= right;
    return left;
}

std::ostream& operator<<(std::ostream& os, const Stats& stats)
{
    os << "HP: " << stats.hp << '\n'
       << "Mana: " << stats.mana << '\n'
       << "Strength: " << stats.strength << '\n'
       << "Dexterity: " << stats.dexterity << '\n'
       << "Intelligence: " << stats.intelligence << '\n'
       << "Defense: " << stats.defense;
    return os;
}

} // namespace rpg
