#include "Potion.h"
#include "Character.h"
#include <algorithm>

namespace RPG {

Potion::Potion() : Item(ItemType::Potion) {}

bool Potion::use(Character& ch) const {
    const bool hpFull   = (ch.hp()   >= ch.maxHp());
    const bool manaFull = (ch.mana() >= ch.maxMana());
    if (hpFull && manaFull) return false;

    ch.restoreHp(m_healAmount);
    ch.restoreMana(m_manaRestore);
    return true;
}

JsonValue Potion::toJson() const {
    JsonValue jv(JsonValue::JsonObject{});
    baseToJson(jv);
    jv["healAmount"]  = JsonValue(m_healAmount);
    jv["manaRestore"] = JsonValue(m_manaRestore);
    jv["cooldown"]    = JsonValue(m_cooldown);
    return jv;
}

void Potion::fromJson(const JsonValue& jv) {
    baseFromJson(jv);
    m_healAmount  = jv["healAmount"].getInt();
    m_manaRestore = jv["manaRestore"].getInt();
    m_cooldown    = jv["cooldown"].getInt();
}

} // namespace RPG
