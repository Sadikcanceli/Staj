#include "Potion.h"
#include "../character/Character.h"
#include <QJsonObject>

namespace RPG {

Potion::Potion()
    : Item{ItemType::Potion}
{
}

bool Potion::use(Character& character) const
{
    const bool hpFull   = (character.hp()   >= character.maxHp());
    const bool manaFull = (character.mana() >= character.maxMana());

    if (hpFull && manaFull) {
        return false; // Kullanmaya gerek yok
    }

    character.restoreHp(m_healAmount);
    character.restoreMana(m_manaRestore);
    return true;
}

QJsonObject Potion::toJson() const
{
    QJsonObject obj;
    baseToJson(obj);
    obj[QStringLiteral("healAmount")]  = m_healAmount;
    obj[QStringLiteral("manaRestore")] = m_manaRestore;
    obj[QStringLiteral("cooldown")]    = m_cooldown;
    return obj;
}

void Potion::fromJson(const QJsonObject& json)
{
    baseFromJson(json);
    m_healAmount  = json[QStringLiteral("healAmount")].toInt();
    m_manaRestore = json[QStringLiteral("manaRestore")].toInt();
    m_cooldown    = json[QStringLiteral("cooldown")].toInt();
}

} // namespace RPG
