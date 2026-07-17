#include "Item.h"
#include <QJsonObject>
#include <QUuid>
#include "../../common/Enums.h"

namespace RPG {

Item::Item(ItemType type)
    : m_itemType{type}
    , m_id{QUuid::createUuid().toString(QUuid::WithoutBraces)}
{
}

void Item::baseToJson(QJsonObject& obj) const
{
    obj[QStringLiteral("id")]           = m_id;
    obj[QStringLiteral("type")]         = itemTypeToString(m_itemType);
    obj[QStringLiteral("name")]         = m_name;
    obj[QStringLiteral("description")]  = m_description;
    obj[QStringLiteral("weight")]       = m_weight;
    obj[QStringLiteral("value")]        = m_value;
    obj[QStringLiteral("requiredLevel")]= m_requiredLevel;
    obj[QStringLiteral("rarity")]       = rarityToString(m_rarity);
}

void Item::baseFromJson(const QJsonObject& json)
{
    m_id           = json[QStringLiteral("id")].toString();
    m_name         = json[QStringLiteral("name")].toString();
    m_description  = json[QStringLiteral("description")].toString();
    m_weight       = json[QStringLiteral("weight")].toDouble();
    m_value        = json[QStringLiteral("value")].toInt();
    m_requiredLevel= json[QStringLiteral("requiredLevel")].toInt(1);
    m_rarity       = rarityFromString(json[QStringLiteral("rarity")].toString());
}

QJsonObject Item::toJson() const
{
    QJsonObject obj;
    baseToJson(obj);
    return obj;
}

void Item::fromJson(const QJsonObject& json)
{
    baseFromJson(json);
}

} // namespace RPG
