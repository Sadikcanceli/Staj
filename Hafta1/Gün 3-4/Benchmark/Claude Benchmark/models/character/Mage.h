#pragma once

#include "Character.h"

/**
 * @file Mage.h
 * @brief Mage karakter sınıfı.
 *
 * Yüksek Mana ve Intelligence, düşük HP ve Defense.
 * Level atladığında Mana, Intelligence ve az miktarda HP artar.
 */

namespace RPG {

class Mage : public Character
{
    Q_OBJECT

public:
    explicit Mage(QObject* parent = nullptr);

protected:
    [[nodiscard]] Stats getInitialStats() const override;
    void applyLevelUpStats() override;
};

} // namespace RPG
