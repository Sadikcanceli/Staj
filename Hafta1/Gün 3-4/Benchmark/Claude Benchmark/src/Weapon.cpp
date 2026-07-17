#include "Weapon.h"
#include "Character.h"

namespace RPG {

Weapon::Weapon() : Item(ItemType::Weapon) {}

void Weapon::applyBonus(Character& ch) const {
    ch.modifyStrength(m_attackBonus);
}

void Weapon::removeBonus(Character& ch) const {
    ch.modifyStrength(-m_attackBonus);
}

JsonValue Weapon::toJson() const {
    JsonValue jv(JsonValue::JsonObject{});
    baseToJson(jv);
    jv["attackBonus"]    = JsonValue(m_attackBonus);
    jv["criticalChance"] = JsonValue(m_criticalChance);
    jv["attackSpeed"]    = JsonValue(m_attackSpeed);
    return jv;
}

void Weapon::fromJson(const JsonValue& jv) {
    baseFromJson(jv);
    m_attackBonus    = jv["attackBonus"].getInt();
    m_criticalChance = jv["criticalChance"].getDouble();
    m_attackSpeed    = jv["attackSpeed"].getDouble(1.0);
}

} // namespace RPG
