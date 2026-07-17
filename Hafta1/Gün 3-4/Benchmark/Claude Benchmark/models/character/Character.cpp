#include "Character.h"
#include "../items/Item.h"
#include "../../common/Constants.h"

#include <QUuid>
#include <QJsonObject>
#include <QJsonArray>
#include <algorithm>

namespace RPG {

Character::Character(CharacterClass cls, QObject* parent)
    : QObject{parent}
    , m_id{QUuid::createUuid().toString(QUuid::WithoutBraces)}
    , m_class{cls}
    , m_level{Constants::STARTING_LEVEL}
    , m_experience{Constants::STARTING_EXP}
    , m_gold{Constants::STARTING_GOLD}
{
    // Başlangıç statları subclass'tan alınır (Template Method)
    // Not: getInitialStats() virtual çağrısı constructor içinde tehlikelidir;
    // bu nedenle subclass constructor'larında initializeStats() çağrılmalıdır.
}

// -----------------------------------------------------------------------
// Stat modifier'ları
// -----------------------------------------------------------------------

void Character::modifyStrength(int delta)
{
    m_stats.strength = qMax(0, m_stats.strength + delta);
    emit statsChanged();
}

void Character::modifyDexterity(int delta)
{
    m_stats.dexterity = qMax(0, m_stats.dexterity + delta);
    emit statsChanged();
}

void Character::modifyIntelligence(int delta)
{
    m_stats.intelligence = qMax(0, m_stats.intelligence + delta);
    emit statsChanged();
}

void Character::modifyDefense(int delta)
{
    m_stats.defense = qMax(0, m_stats.defense + delta);
    emit statsChanged();
}

void Character::modifyMaxHp(int delta)
{
    m_stats.maxHp = qMax(1, m_stats.maxHp + delta);
    m_stats.hp    = qMin(m_stats.hp, m_stats.maxHp);
    emit statsChanged();
}

void Character::modifyMaxMana(int delta)
{
    m_stats.maxMana = qMax(0, m_stats.maxMana + delta);
    m_stats.mana    = qMin(m_stats.mana, m_stats.maxMana);
    emit statsChanged();
}

void Character::applyStatBonus(const Stats& bonus)
{
    m_stats += bonus;
    emit statsChanged();
}

void Character::removeStatBonus(const Stats& bonus)
{
    m_stats -= bonus;
    emit statsChanged();
}

void Character::restoreHp(int amount)
{
    m_stats.hp = qMin(m_stats.hp + amount, m_stats.maxHp);
    emit statsChanged();
}

void Character::restoreMana(int amount)
{
    m_stats.mana = qMin(m_stats.mana + amount, m_stats.maxMana);
    emit statsChanged();
}

void Character::setName(const QString& name)
{
    m_name = name;
}

void Character::addGold(int amount)
{
    m_gold = qMax(0, m_gold + amount);
    emit statsChanged();
}

void Character::spendGold(int amount)
{
    m_gold = qMax(0, m_gold - amount);
    emit statsChanged();
}

// -----------------------------------------------------------------------
// Level / EXP sistemi
// -----------------------------------------------------------------------

void Character::gainExperience(int amount)
{
    if (m_level >= Constants::MAX_LEVEL) return;

    m_experience += amount;

    const int newLevel = m_levelSystem.calculateLevel(m_experience);
    if (newLevel > m_level) {
        const int levelsGained = newLevel - m_level;
        onLevelUp(levelsGained);
    }

    emit statsChanged();
}

void Character::onLevelUp(int timesLeveledUp)
{
    for (int i = 0; i < timesLeveledUp; ++i) {
        ++m_level;
        applyLevelUpStats();  // Template Method: subclass implement eder
    }
    emit levelUp(m_level);
}

int Character::expToNextLevel() const
{
    return m_levelSystem.expToNextLevel(m_experience, m_level);
}

// -----------------------------------------------------------------------
// Ekipman sistemi
// -----------------------------------------------------------------------

ValidationResult Character::equipItem(const QString& itemId, EquipmentSlot slot)
{
    auto item = m_inventory.findItem(itemId);
    if (!item) {
        return ValidationResult::failure(QStringLiteral("Eşya envanterde bulunamadı."));
    }

    // Seviye gereksinimi kontrolü
    if (item->requiredLevel() > m_level) {
        return ValidationResult::failure(
            QString{QStringLiteral("Bu eşya için en az %1. level gereklidir.")}.arg(
                item->requiredLevel()));
    }

    // Delegate to equipment slots
    auto result = m_equipment.equip(item, slot, *this);
    if (result.isValid()) {
        emit statsChanged();
    }
    return result;
}

ValidationResult Character::unequipItem(EquipmentSlot slot)
{
    auto removed = m_equipment.unequip(slot, *this);
    if (!removed) {
        return ValidationResult::failure(QStringLiteral("Bu slotta takılı eşya yok."));
    }

    emit statsChanged();
    return ValidationResult::success();
}

// -----------------------------------------------------------------------
// JSON Serializasyon
// -----------------------------------------------------------------------

QJsonObject Character::toJson() const
{
    QJsonObject obj;
    obj[QStringLiteral("id")]         = m_id;
    obj[QStringLiteral("name")]       = m_name;
    obj[QStringLiteral("class")]      = characterClassToString(m_class);
    obj[QStringLiteral("level")]      = m_level;
    obj[QStringLiteral("experience")] = m_experience;
    obj[QStringLiteral("gold")]       = m_gold;

    QJsonObject stats;
    stats[QStringLiteral("hp")]           = m_stats.hp;
    stats[QStringLiteral("maxHp")]        = m_stats.maxHp;
    stats[QStringLiteral("mana")]         = m_stats.mana;
    stats[QStringLiteral("maxMana")]      = m_stats.maxMana;
    stats[QStringLiteral("strength")]     = m_stats.strength;
    stats[QStringLiteral("dexterity")]    = m_stats.dexterity;
    stats[QStringLiteral("intelligence")] = m_stats.intelligence;
    stats[QStringLiteral("defense")]      = m_stats.defense;
    obj[QStringLiteral("stats")]      = stats;

    obj[QStringLiteral("inventory")]  = m_inventory.toJson();
    obj[QStringLiteral("equipment")]  = m_equipment.toJson();

    return obj;
}

void Character::fromJson(const QJsonObject& json)
{
    m_id         = json[QStringLiteral("id")].toString();
    m_name       = json[QStringLiteral("name")].toString();
    m_level      = json[QStringLiteral("level")].toInt(Constants::STARTING_LEVEL);
    m_experience = json[QStringLiteral("experience")].toInt(Constants::STARTING_EXP);
    m_gold       = json[QStringLiteral("gold")].toInt(Constants::STARTING_GOLD);

    const QJsonObject stats = json[QStringLiteral("stats")].toObject();
    m_stats.hp          = stats[QStringLiteral("hp")].toInt();
    m_stats.maxHp       = stats[QStringLiteral("maxHp")].toInt(1);
    m_stats.mana        = stats[QStringLiteral("mana")].toInt();
    m_stats.maxMana     = stats[QStringLiteral("maxMana")].toInt();
    m_stats.strength    = stats[QStringLiteral("strength")].toInt();
    m_stats.dexterity   = stats[QStringLiteral("dexterity")].toInt();
    m_stats.intelligence= stats[QStringLiteral("intelligence")].toInt();
    m_stats.defense     = stats[QStringLiteral("defense")].toInt();

    // Envanter önce yüklenir (ekipman ona referans eder)
    m_inventory.fromJson(json[QStringLiteral("inventory")].toArray());
    m_equipment.fromJson(json[QStringLiteral("equipment")].toObject(), m_inventory);
}

} // namespace RPG
