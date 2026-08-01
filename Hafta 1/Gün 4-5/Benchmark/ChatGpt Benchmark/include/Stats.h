#pragma once

#include <iosfwd>

namespace rpg {

struct Stats {
    int hp = 0;
    int mana = 0;
    int strength = 0;
    int dexterity = 0;
    int intelligence = 0;
    int defense = 0;

    Stats& operator+=(const Stats& other);
    Stats& operator-=(const Stats& other);
};

Stats operator+(Stats left, const Stats& right);
Stats operator-(Stats left, const Stats& right);
std::ostream& operator<<(std::ostream& os, const Stats& stats);

} // namespace rpg
