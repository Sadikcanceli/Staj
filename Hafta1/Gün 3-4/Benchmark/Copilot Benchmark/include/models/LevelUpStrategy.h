#pragma once

#include <memory>

class Character;

class LevelUpStrategy
{
public:
    virtual ~LevelUpStrategy() = default;
    virtual void apply(Character& character) = 0;
};

class WarriorLevelUpStrategy : public LevelUpStrategy
{
public:
    void apply(Character& character) override;
};

class MageLevelUpStrategy : public LevelUpStrategy
{
public:
    void apply(Character& character) override;
};

class ArcherLevelUpStrategy : public LevelUpStrategy
{
public:
    void apply(Character& character) override;
};
