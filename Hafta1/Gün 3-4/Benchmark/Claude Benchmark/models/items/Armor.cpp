#include "Armor.h"
#include "../character/Character.h"
#include <QJsonObject>

namespace RPG {

Armor::Armor(ArmorSlot slot)
    : Item{ItemType::Armor}
    , m_armorSlot{slot}
{
}

EquipmentSlot Armor::getSlotType() const
{
    switch (m_armorSlot) {
    case ArmorSlot::Helmet: return EquipmentSlot::Helmet;
    case ArmorSlot::Chest:  return EquipmentSlot::Chest;
    case ArmorSlot::Gloves: return EquipmentSlot::Gloves;
    case ArmorSlot::Boots:  return EquipmentSlot::Boots;
    }
    return EquipmentSlot::Chest;
}

void Armor::applyBonus(Character& character) const
{
    character.modifyDefense(m_defenseBonus);
    character.modifyIntelligence(m_magicResistance); // Magic res → intelligence'a yansır
}

void Armor::removeBonus(Character& character) const
{
    character.modifyDefense(-m_defenseBonus);
    character.modifyIntelligence(-m_magicResistance);
}

QJsonObject Armor::toJson() const
{
    QJsonObject obj;
    baseToJson(obj);
    obj[QStringLiteral("defenseBonus")]    = m_defenseBonus;
    obj[QStringLiteral("magicResistance")] = m_magicResistance;
    obj[QStringLiteral("durability")]      = m_durability;
    obj[QStringLiteral("armorSlot")]       = armorSlotToString(m_armorSlot);
    return obj;
}

void Armor::fromJson(const QJsonObject& json)
{
    baseFromJson(json);
    m_defenseBonus    = json[QStringLiteral("defenseBonus")].toInt();
    m_magicResistance = json[QStringLiteral("magicResistance")].toInt();
    m_durability      = json[QStringLiteral("durability")].toInt(100);
    m_armorSlot       = armorSlotFromString(json[QStringLiteral("armorSlot")].toString());
}

} // namespace RPG
