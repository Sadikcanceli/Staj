#pragma once
#include <string>
#include <memory>
#include <map>
#include "Inventory.h"
#include "Equipment.h"

class Character {
public:
    Character(int id, const std::string& name, const std::string& charClass, int level, int experience, int hp, int mana, int strength, int dexterity, int intelligence, int defense, int gold);
    virtual ~Character() = default;

    int getId() const;
    std::string getName() const;
    std::string getCharClass() const;
    int getLevel() const;
    int getExperience() const;
    int getBaseHp() const;
    int getBaseMana() const;
    int getBaseStrength() const;
    int getBaseDexterity() const;
    int getBaseIntelligence() const;
    int getBaseDefense() const;
    int getGold() const;

    int getTotalHp() const;
    int getTotalMana() const;
    int getTotalStrength() const;
    int getTotalDexterity() const;
    int getTotalIntelligence() const;
    int getTotalDefense() const;
    int getTotalDamage() const;

    std::shared_ptr<Inventory> getInventory() const;
    std::shared_ptr<Equipment> getEquipment() const;

    void addExperience(int amount);
    void addGold(int amount);

    virtual void applyLevelUpBonus() = 0;

    virtual std::map<std::string, std::string> serialize() const;
    void loadFromSerialized(const std::map<std::string, std::string>& data);

protected:
    void levelUp();

    int m_id;
    std::string m_name;
    std::string m_charClass;
    int m_level;
    int m_experience;
    int m_hp;
    int m_mana;
    int m_strength;
    int m_dexterity;
    int m_intelligence;
    int m_defense;
    int m_gold;

    std::shared_ptr<Inventory> m_inventory;
    std::shared_ptr<Equipment> m_equipment;
    
    int getExpForNextLevel() const;
};
