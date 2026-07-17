#include "Weapon.h"
#include "../character/Character.h"
#include <QJsonObject>

namespace RPG {

Weapon::Weapon()
    : Item{ItemType::Weapon}
{
}

void Weapon::applyBonus(Character& character) const
{
    // Silahın attack bonusu Strength'e eklenir
    character.modifyStrength(m_attackBonus);
}

void Weapon::removeBonus(Character& character) const
{
    character.modifyStrength(-m_attackBonus);
}

QJsonObject Weapon::toJson() const
{
    QJsonObject obj;
    baseToJson(obj);
    obj[QStringLiteral("attackBonus")]    = m_attackBonus;
    obj[QStringLiteral("criticalChance")] = m_criticalChance;
    obj[QStringLiteral("attackSpeed")]    = m_attackSpeed;
    return obj;
}

void Weapon::fromJson(const QJsonObject& json)
{
    baseFromJson(json);
    m_attackBonus    = json[QStringLiteral("attackBonus")].toInt();
    m_criticalChance = json[QStringLiteral("criticalChance")].toDouble();
    m_attackSpeed    = json[QStringLiteral("attackSpeed")].toDouble(1.0);
}

} // namespace RPG
