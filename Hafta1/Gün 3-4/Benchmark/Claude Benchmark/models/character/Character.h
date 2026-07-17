#pragma once

#include <QString>
#include <QJsonObject>
#include <QObject>
#include <memory>

#include "Stats.h"
#include "LevelSystem.h"
#include "EquipmentSlots.h"
#include "../../common/Enums.h"
#include "../../common/ValidationResult.h"
#include "../../managers/InventoryManager.h"

/**
 * @file Character.h
 * @brief Tüm karakter tiplerinin türediği soyut temel sınıf.
 *
 * Template Method Pattern: onLevelUp() şablonu bu sınıfta tanımlanır,
 * her subclass kendi stat artışını applyLevelUpStats() override ederek sağlar.
 *
 * Observer Pattern: QObject'ten türediği için Qt signal/slot mekanizmasıyla
 * UI panelleri otomatik güncellenebilir.
 *
 * SOLID:
 * - SRP: Character yalnızca karaktere dair statları ve ekipman bağlamını tutar.
 * - OCP: Yeni karakter tipi eklemek için Character'ı extend etmek yeterlidir.
 * - LSP: Tüm alt sınıflar Character olarak kullanılabilir.
 */

namespace RPG {

class Item;

class Character : public QObject
{
    Q_OBJECT

public:
    explicit Character(CharacterClass cls, QObject* parent = nullptr);
    ~Character() override = default;

    // Kopyalanabilir değil (QObject sınırlaması); taşınabilir de değil (parent chain).
    Character(const Character&)            = delete;
    Character& operator=(const Character&) = delete;

    // -----------------------------------------------------------------------
    // Karakter bilgileri
    // -----------------------------------------------------------------------
    [[nodiscard]] QString        id()            const { return m_id; }
    [[nodiscard]] QString        name()          const { return m_name; }
    [[nodiscard]] CharacterClass characterClass()const { return m_class; }
    [[nodiscard]] int            level()         const { return m_level; }
    [[nodiscard]] int            experience()    const { return m_experience; }

    // -----------------------------------------------------------------------
    // Stat getter'ları (const correctness)
    // -----------------------------------------------------------------------
    [[nodiscard]] int hp()          const { return m_stats.hp; }
    [[nodiscard]] int maxHp()       const { return m_stats.maxHp; }
    [[nodiscard]] int mana()        const { return m_stats.mana; }
    [[nodiscard]] int maxMana()     const { return m_stats.maxMana; }
    [[nodiscard]] int strength()    const { return m_stats.strength; }
    [[nodiscard]] int dexterity()   const { return m_stats.dexterity; }
    [[nodiscard]] int intelligence()const { return m_stats.intelligence; }
    [[nodiscard]] int defense()     const { return m_stats.defense; }
    [[nodiscard]] int gold()        const { return m_gold; }

    // -----------------------------------------------------------------------
    // Stat modifier'ları — Item bonus sistemi için kullanılır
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

    void setName(const QString& name);
    void addGold(int amount);
    void spendGold(int amount);

    // -----------------------------------------------------------------------
    // Level / EXP sistemi
    // -----------------------------------------------------------------------

    /**
     * @brief Verilen miktarda EXP kazanır; gerekirse level atlar.
     *
     * Template Method: gainExperience(), onLevelUp()'ı çağırır.
     * onLevelUp() ise applyLevelUpStats()'ı çağırır (subclass override eder).
     */
    void gainExperience(int amount);

    [[nodiscard]] int expToNextLevel() const;

    // -----------------------------------------------------------------------
    // Ekipman sistemi
    // -----------------------------------------------------------------------

    /**
     * @brief Belirtilen slota eşya takar.
     *
     * Validasyonlar:
     * - Eşya envanterde olmalı
     * - Seviye gereksinimi karşılanmalı
     * - Slot uyumu doğru olmalı
     * - Aynı eşya iki kez takılamaz
     */
    [[nodiscard]] ValidationResult equipItem(const QString& itemId,
                                              EquipmentSlot slot);

    /**
     * @brief Belirtilen slottaki eşyayı çıkarır, envantere geri koyar.
     * @return Başarı veya hata
     */
    [[nodiscard]] ValidationResult unequipItem(EquipmentSlot slot);

    [[nodiscard]] const EquipmentSlots& equipment()  const { return m_equipment; }
    [[nodiscard]] const InventoryManager& inventory() const { return m_inventory; }
    [[nodiscard]]       InventoryManager& inventory()       { return m_inventory; }

    // -----------------------------------------------------------------------
    // JSON Serializasyon
    // -----------------------------------------------------------------------
    [[nodiscard]] virtual QJsonObject toJson()       const;
    virtual void                      fromJson(const QJsonObject& json);

signals:
    /** UI panellerini otomatik güncellemek için yayımlanır. */
    void statsChanged();
    void levelUp(int newLevel);
    void inventoryChanged();

protected:
    /**
     * @brief Alt sınıfların başlangıç statlarını döndürmesi gerekir.
     *        Template Method Pattern'in bir parçasıdır.
     */
    [[nodiscard]] virtual Stats getInitialStats() const = 0;

    /**
     * @brief Level atlandığında çağrılır; alt sınıf kendi stat artışını uygular.
     *        Template Method Pattern.
     */
    virtual void applyLevelUpStats() = 0;

private:
    /** @brief Level atladıktan sonra çağrılır; ortak işlemleri yürütür. */
    void onLevelUp(int timesLeveledUp);

    QString         m_id;
    QString         m_name;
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
