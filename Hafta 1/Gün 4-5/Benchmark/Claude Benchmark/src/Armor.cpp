#include "Armor.h"
#include "Character.h"

namespace RPG {

Armor::Armor(ArmorSlot slot)
    : Item(ItemType::Armor), m_armorSlot(slot) {}

EquipmentSlot Armor::getSlotType() const {
    switch (m_armorSlot) {
    case ArmorSlot::Helmet: return EquipmentSlot::Helmet;
    case ArmorSlot::Chest:  return EquipmentSlot::Chest;
    case ArmorSlot::Gloves: return EquipmentSlot::Gloves;
    case ArmorSlot::Boots:  return EquipmentSlot::Boots;
    }
    return EquipmentSlot::Chest;
}

void Armor::applyBonus(Character& ch) const {
    ch.modifyDefense(m_defenseBonus);
    ch.modifyIntelligence(m_magicResistance);
}

void Armor::removeBonus(Character& ch) const {
    ch.modifyDefense(-m_defenseBonus);
    ch.modifyIntelligence(-m_magicResistance);
}

JsonValue Armor::toJson() const {
    JsonValue jv(JsonValue::JsonObject{});
    baseToJson(jv);
    jv["defenseBonus"]    = JsonValue(m_defenseBonus);
    jv["magicResistance"] = JsonValue(m_magicResistance);
    jv["durability"]      = JsonValue(m_durability);
    jv["armorSlot"]       = JsonValue(toString(m_armorSlot));
    return jv;
}

void Armor::fromJson(const JsonValue& jv) {
    baseFromJson(jv);
    m_defenseBonus    = jv["defenseBonus"].getInt();
    m_magicResistance = jv["magicResistance"].getInt();
    m_durability      = jv["durability"].getInt(100);
    m_armorSlot       = armorSlotFromString(jv["armorSlot"].getString("Chest"));
}

} // namespace RPG
