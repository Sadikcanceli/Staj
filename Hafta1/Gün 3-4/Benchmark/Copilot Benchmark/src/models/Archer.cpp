#include "models/LevelUpStrategy.h"
#include "models/Character.h"

void ArcherLevelUpStrategy::apply(Character& character)
{
    character.applyStatDelta(StatType::Dexterity, 5);
    character.applyStatDelta(StatType::Strength, 2);
    character.applyStatDelta(StatType::HP, 10);
}
