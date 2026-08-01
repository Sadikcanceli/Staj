#pragma once

#include "Character.h"

/**
 * @file Warrior.h
 * @brief Warrior karakter sınıfı.
 *
 * Yüksek HP ve Defense, düşük Mana ve Intelligence.
 * Level atladığında HP, Strength ve Defense artar.
 */

namespace RPG {

class Warrior : public Character
{
    Q_OBJECT

public:
    explicit Warrior(QObject* parent = nullptr);

protected:
    [[nodiscard]] Stats getInitialStats() const override;
    void applyLevelUpStats() override;
};

} // namespace RPG
