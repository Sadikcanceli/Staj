#include "models/LevelUpStrategy.h"
#include "models/Character.h"

void MageLevelUpStrategy::apply(Character& character)
{
    character.applyStatDelta(StatType::Mana, 25);
    character.applyStatDelta(StatType::Intelligence, 6);
    character.applyStatDelta(StatType::HP, 5);
}
