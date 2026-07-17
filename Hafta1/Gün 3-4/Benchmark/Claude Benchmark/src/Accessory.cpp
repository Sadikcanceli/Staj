#include "Accessory.h"
#include "Character.h"

namespace RPG {

Accessory::Accessory(AccessorySlot slot)
    : Item(ItemType::Accessory), m_accessorySlot(slot) {}

EquipmentSlot Accessory::getSlotType() const {
    switch (m_accessorySlot) {
    case AccessorySlot::Ring:     return EquipmentSlot::Ring1; // Ring1 veya Ring2; manager yönetir
    case AccessorySlot::Necklace: return EquipmentSlot::Necklace;
    }
    return EquipmentSlot::Ring1;
}

void Accessory::applyBonus(Character& ch) const {
    ch.applyStatBonus(m_statBonuses);
}

void Accessory::removeBonus(Character& ch) const {
    ch.removeStatBonus(m_statBonuses);
}

JsonValue Accessory::toJson() const {
    JsonValue jv(JsonValue::JsonObject{});
    baseToJson(jv);

    JsonValue bonuses(JsonValue::JsonObject{});
    bonuses["hp"]          = JsonValue(m_statBonuses.hp);
    bonuses["maxHp"]       = JsonValue(m_statBonuses.maxHp);
    bonuses["mana"]        = JsonValue(m_statBonuses.mana);
    bonuses["maxMana"]     = JsonValue(m_statBonuses.maxMana);
    bonuses["strength"]    = JsonValue(m_statBonuses.strength);
    bonuses["dexterity"]   = JsonValue(m_statBonuses.dexterity);
    bonuses["intelligence"]= JsonValue(m_statBonuses.intelligence);
    bonuses["defense"]     = JsonValue(m_statBonuses.defense);

    jv["statBonuses"]   = bonuses;
    jv["passiveEffect"] = JsonValue(m_passiveEffect);
    jv["accessorySlot"] = JsonValue(toString(m_accessorySlot));
    return jv;
}

void Accessory::fromJson(const JsonValue& jv) {
    baseFromJson(jv);
    const JsonValue& b = jv["statBonuses"];
    m_statBonuses.hp          = b["hp"].getInt();
    m_statBonuses.maxHp       = b["maxHp"].getInt();
    m_statBonuses.mana        = b["mana"].getInt();
    m_statBonuses.maxMana     = b["maxMana"].getInt();
    m_statBonuses.strength    = b["strength"].getInt();
    m_statBonuses.dexterity   = b["dexterity"].getInt();
    m_statBonuses.intelligence= b["intelligence"].getInt();
    m_statBonuses.defense     = b["defense"].getInt();

    m_passiveEffect  = jv["passiveEffect"].getString();
    m_accessorySlot  = accessorySlotFromString(jv["accessorySlot"].getString("Ring"));
}

} // namespace RPG
