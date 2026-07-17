#include "models/LevelUpStrategy.h"
#include "models/Character.h"

void WarriorLevelUpStrategy::apply(Character& character)
{
    character.applyStatDelta(StatType::HP, 20);
    character.applyStatDelta(StatType::Strength, 5);
    character.applyStatDelta(StatType::Defense, 3);
}
