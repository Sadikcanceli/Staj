#include "Accessory.h"
#include "../character/Character.h"
#include <QJsonObject>

namespace RPG {

Accessory::Accessory(AccessorySlot slot)
    : Item{ItemType::Accessory}
    , m_accessorySlot{slot}
{
}

EquipmentSlot Accessory::getSlotType() const
{
    switch (m_accessorySlot) {
    case AccessorySlot::Ring:     return EquipmentSlot::Ring1; // Ring1 varsayılan; manager Ring2'yi de yönetir
    case AccessorySlot::Necklace: return EquipmentSlot::Necklace;
    }
    return EquipmentSlot::Ring1;
}

void Accessory::applyBonus(Character& character) const
{
    character.applyStatBonus(m_statBonuses);
}

void Accessory::removeBonus(Character& character) const
{
    character.removeStatBonus(m_statBonuses);
}

QJsonObject Accessory::toJson() const
{
    QJsonObject obj;
    baseToJson(obj);

    QJsonObject bonuses;
    bonuses[QStringLiteral("hp")]          = m_statBonuses.hp;
    bonuses[QStringLiteral("maxHp")]       = m_statBonuses.maxHp;
    bonuses[QStringLiteral("mana")]        = m_statBonuses.mana;
    bonuses[QStringLiteral("maxMana")]     = m_statBonuses.maxMana;
    bonuses[QStringLiteral("strength")]    = m_statBonuses.strength;
    bonuses[QStringLiteral("dexterity")]   = m_statBonuses.dexterity;
    bonuses[QStringLiteral("intelligence")]= m_statBonuses.intelligence;
    bonuses[QStringLiteral("defense")]     = m_statBonuses.defense;

    obj[QStringLiteral("statBonuses")]   = bonuses;
    obj[QStringLiteral("passiveEffect")] = m_passiveEffect;
    obj[QStringLiteral("accessorySlot")] = accessorySlotToString(m_accessorySlot);
    return obj;
}

void Accessory::fromJson(const QJsonObject& json)
{
    baseFromJson(json);

    const QJsonObject bonuses = json[QStringLiteral("statBonuses")].toObject();
    m_statBonuses.hp          = bonuses[QStringLiteral("hp")].toInt();
    m_statBonuses.maxHp       = bonuses[QStringLiteral("maxHp")].toInt();
    m_statBonuses.mana        = bonuses[QStringLiteral("mana")].toInt();
    m_statBonuses.maxMana     = bonuses[QStringLiteral("maxMana")].toInt();
    m_statBonuses.strength    = bonuses[QStringLiteral("strength")].toInt();
    m_statBonuses.dexterity   = bonuses[QStringLiteral("dexterity")].toInt();
    m_statBonuses.intelligence= bonuses[QStringLiteral("intelligence")].toInt();
    m_statBonuses.defense     = bonuses[QStringLiteral("defense")].toInt();

    m_passiveEffect  = json[QStringLiteral("passiveEffect")].toString();
    m_accessorySlot  = accessorySlotFromString(json[QStringLiteral("accessorySlot")].toString());
}

} // namespace RPG
