#include "Character.h"
#include "Item.h"
#include "Constants.h"
#include "Enums.h"
#include <algorithm>
#include <random>
#include <sstream>
#include <iomanip>

namespace RPG {

// UUID helper (Item.cpp'de de var; burada bağımsız tanımlıyoruz)
static std::string genId() {
    static std::random_device rd;
    static std::mt19937_64 gen(rd());
    std::uniform_int_distribution<uint32_t> d;
    std::ostringstream oss;
    oss << std::hex << std::setfill('0')
        << std::setw(8) << d(gen) << '-'
        << std::setw(4) << (d(gen) >> 16) << '-'
        << std::setw(4) << ((d(gen) & 0x0FFF) | 0x4000) << '-'
        << std::setw(4) << ((d(gen) & 0x3FFF) | 0x8000) << '-'
        << std::setw(8) << d(gen)
        << std::setw(4) << static_cast<uint16_t>(d(gen));
    return oss.str();
}

Character::Character(CharacterClass cls)
    : m_id(genId())
    , m_class(cls)
    , m_level(Constants::STARTING_LEVEL)
    , m_experience(Constants::STARTING_EXP)
    , m_gold(Constants::STARTING_GOLD)
{}

// ---------------------------------------------------------------------------
// Stat modifier'lar
// ---------------------------------------------------------------------------

void Character::modifyStrength(int delta)     { m_stats.strength     = std::max(0, m_stats.strength     + delta); }
void Character::modifyDexterity(int delta)    { m_stats.dexterity    = std::max(0, m_stats.dexterity    + delta); }
void Character::modifyIntelligence(int delta) { m_stats.intelligence = std::max(0, m_stats.intelligence + delta); }
void Character::modifyDefense(int delta)      { m_stats.defense      = std::max(0, m_stats.defense      + delta); }

void Character::modifyMaxHp(int delta) {
    m_stats.maxHp = std::max(1, m_stats.maxHp + delta);
    m_stats.hp    = std::min(m_stats.hp, m_stats.maxHp);
}
void Character::modifyMaxMana(int delta) {
    m_stats.maxMana = std::max(0, m_stats.maxMana + delta);
    m_stats.mana    = std::min(m_stats.mana, m_stats.maxMana);
}

void Character::applyStatBonus(const Stats& bonus) { m_stats += bonus; }
void Character::removeStatBonus(const Stats& bonus) { m_stats -= bonus; }

void Character::restoreHp(int amount) {
    m_stats.hp = std::min(m_stats.hp + amount, m_stats.maxHp);
}
void Character::restoreMana(int amount) {
    m_stats.mana = std::min(m_stats.mana + amount, m_stats.maxMana);
}

void Character::addGold(int amount)  { m_gold = std::max(0, m_gold + amount); }
void Character::spendGold(int amount){ m_gold = std::max(0, m_gold - amount); }

// ---------------------------------------------------------------------------
// Level / EXP — Template Method
// ---------------------------------------------------------------------------

bool Character::gainExperience(int amount) {
    if (m_level >= Constants::MAX_LEVEL) return false;
    m_experience += amount;
    const int newLevel = m_levelSystem.calculateLevel(m_experience);
    if (newLevel > m_level) {
        onLevelUp(newLevel - m_level);
        return true;
    }
    return false;
}

void Character::onLevelUp(int times) {
    for (int i = 0; i < times; ++i) {
        ++m_level;
        applyLevelUpStats(); // Template Method: alt sınıf override eder
    }
}

int Character::expToNextLevel() const {
    return m_levelSystem.expToNextLevel(m_experience, m_level);
}

// ---------------------------------------------------------------------------
// Ekipman sistemi
// ---------------------------------------------------------------------------

ValidationResult Character::equipItem(const std::string& itemId, EquipmentSlot slot) {
    auto item = m_inventory.findItem(itemId);
    if (!item) return ValidationResult::failure("Esya envanterde bulunamadi.");
    if (item->requiredLevel() > m_level)
        return ValidationResult::failure(
            "Bu esya icin en az " + std::to_string(item->requiredLevel()) + ". level gereklidir.");
    return m_equipment.equip(item, slot, *this);
}

ValidationResult Character::unequipItem(EquipmentSlot slot) {
    auto removed = m_equipment.unequip(slot, *this);
    if (!removed) return ValidationResult::failure("Bu slotta takili esya yok.");
    return ValidationResult::success();
}

// ---------------------------------------------------------------------------
// JSON
// ---------------------------------------------------------------------------

JsonValue Character::toJson() const {
    JsonValue jv(JsonValue::JsonObject{});
    jv["id"]         = JsonValue(m_id);
    jv["name"]       = JsonValue(m_name);
    jv["class"]      = JsonValue(toString(m_class));
    jv["level"]      = JsonValue(m_level);
    jv["experience"] = JsonValue(m_experience);
    jv["gold"]       = JsonValue(m_gold);

    JsonValue stats(JsonValue::JsonObject{});
    stats["hp"]           = JsonValue(m_stats.hp);
    stats["maxHp"]        = JsonValue(m_stats.maxHp);
    stats["mana"]         = JsonValue(m_stats.mana);
    stats["maxMana"]      = JsonValue(m_stats.maxMana);
    stats["strength"]     = JsonValue(m_stats.strength);
    stats["dexterity"]    = JsonValue(m_stats.dexterity);
    stats["intelligence"] = JsonValue(m_stats.intelligence);
    stats["defense"]      = JsonValue(m_stats.defense);
    jv["stats"]     = stats;

    jv["inventory"] = m_inventory.toJson();
    jv["equipment"] = m_equipment.toJson();
    return jv;
}

void Character::fromJson(const JsonValue& jv) {
    m_id         = jv["id"].getString();
    m_name       = jv["name"].getString();
    m_level      = jv["level"].getInt(1);
    m_experience = jv["experience"].getInt(0);
    m_gold       = jv["gold"].getInt(100);

    const JsonValue& s = jv["stats"];
    m_stats.hp          = s["hp"].getInt();
    m_stats.maxHp       = s["maxHp"].getInt(1);
    m_stats.mana        = s["mana"].getInt();
    m_stats.maxMana     = s["maxMana"].getInt();
    m_stats.strength    = s["strength"].getInt();
    m_stats.dexterity   = s["dexterity"].getInt();
    m_stats.intelligence= s["intelligence"].getInt();
    m_stats.defense     = s["defense"].getInt();

    m_inventory.fromJson(jv["inventory"]);
    m_equipment.fromJson(jv["equipment"], m_inventory);
}

} // namespace RPG
