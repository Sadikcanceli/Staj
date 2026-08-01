#pragma once

#include <string>
#include "Stats.h"
#include "LevelSystem.h"
#include "EquipmentSlots.h"
#include "InventoryManager.h"
#include "Enums.h"
#include "ValidationResult.h"
#include "JsonValue.h"

/**
 * @file Character.h
 * @brief Tüm karakter tiplerinin türediği soyut temel sınıf (pure C++17, Qt yok).
 *
 * Template Method Pattern: onLevelUp() iskeletini bu sınıf yönetir;
 * applyLevelUpStats() her alt sınıfta override edilir.
 *
 * Qt signal/slot yerine: UI, refresh() çağrısını kendisi yönetir.
 */

namespace RPG {

class Item;

class Character {
public:
    explicit Character(CharacterClass cls);
    virtual ~Character() = default;

    Character(const Character&)            = delete;
    Character& operator=(const Character&) = delete;

    // -----------------------------------------------------------------------
    // Bilgi getter'ları
    // -----------------------------------------------------------------------
    [[nodiscard]] const std::string& id()            const { return m_id; }
    [[nodiscard]] const std::string& name()          const { return m_name; }
    [[nodiscard]] CharacterClass characterClass()    const { return m_class; }
    [[nodiscard]] int level()      const { return m_level; }
    [[nodiscard]] int experience() const { return m_experience; }
    [[nodiscard]] int gold()       const { return m_gold; }

    // -----------------------------------------------------------------------
    // Stat getter'ları
    // -----------------------------------------------------------------------
    [[nodiscard]] int hp()           const { return m_stats.hp; }
    [[nodiscard]] int maxHp()        const { return m_stats.maxHp; }
    [[nodiscard]] int mana()         const { return m_stats.mana; }
    [[nodiscard]] int maxMana()      const { return m_stats.maxMana; }
    [[nodiscard]] int strength()     const { return m_stats.strength; }
    [[nodiscard]] int dexterity()    const { return m_stats.dexterity; }
    [[nodiscard]] int intelligence() const { return m_stats.intelligence; }
    [[nodiscard]] int defense()      const { return m_stats.defense; }

    // -----------------------------------------------------------------------
    // Stat modifier'lar (item bonus sistemi için)
    // -----------------------------------------------------------------------
    void modifyStrength(int delta);
    void modifyDexterity(int delta);
    void modifyIntelligence(int delta);
    void modifyDefense(int delta);
    void modifyMaxHp(int delta);
    void modifyMaxMana(int delta);
    void applyStatBonus(const Stats& bonus);
    void removeStatBonus(const Stats& bonus);
    void restoreHp(int amount);
    void restoreMana(int amount);
    void setName(const std::string& name) { m_name = name; }
    void addGold(int amount);
    void spendGold(int amount);

    // -----------------------------------------------------------------------
    // Level / EXP sistemi — Template Method
    // -----------------------------------------------------------------------
    /**
     * @brief EXP kazanır; gerekirse onLevelUp() çağrılır.
     * @return Level atlandıysa true
     */
    bool gainExperience(int amount);
    [[nodiscard]] int expToNextLevel() const;

    // -----------------------------------------------------------------------
    // Ekipman sistemi
    // -----------------------------------------------------------------------
    [[nodiscard]] ValidationResult equipItem(const std::string& itemId, EquipmentSlot slot);
    [[nodiscard]] ValidationResult unequipItem(EquipmentSlot slot);

    [[nodiscard]] const EquipmentSlots&  equipment()  const { return m_equipment; }
    [[nodiscard]] const InventoryManager& inventory() const { return m_inventory; }
    [[nodiscard]]       InventoryManager& inventory()       { return m_inventory; }

    // -----------------------------------------------------------------------
    // JSON
    // -----------------------------------------------------------------------
    [[nodiscard]] virtual JsonValue toJson() const;
    virtual void fromJson(const JsonValue& jv);

protected:
    [[nodiscard]] virtual Stats getInitialStats() const = 0;
    virtual void applyLevelUpStats() = 0;

private:
    void onLevelUp(int times);

    std::string     m_id;
    std::string     m_name;
    CharacterClass  m_class;
    int             m_level      = 1;
    int             m_experience = 0;
    int             m_gold       = 0;

    Stats           m_stats;
    LevelSystem     m_levelSystem;
    InventoryManager m_inventory;
    EquipmentSlots  m_equipment;
};

} // namespace RPG
