#pragma once

#include "Character.h"

/**
 * @file Archer.h
 * @brief Archer karakter sınıfı.
 *
 * Yüksek Dexterity, dengeli HP ve Strength.
 * Level atladığında Dexterity, Strength ve HP artar.
 */

namespace RPG {

class Archer : public Character
{
    Q_OBJECT

public:
    explicit Archer(QObject* parent = nullptr);

protected:
    [[nodiscard]] Stats getInitialStats() const override;
    void applyLevelUpStats() override;
};

} // namespace RPG
