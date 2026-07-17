#include "Character.h"
#include "Weapon.h"
#include "Armor.h"
#include "Accessory.h"
#include <iostream>

Character::Character(int id, const std::string& name, const std::string& charClass, int level, int experience, int hp, int mana, int strength, int dexterity, int intelligence, int defense, int gold)
    : m_id(id), m_name(name), m_charClass(charClass), m_level(level), m_experience(experience), m_hp(hp), m_mana(mana), m_strength(strength), m_dexterity(dexterity), m_intelligence(intelligence), m_defense(defense), m_gold(gold)
{
    m_inventory = std::make_shared<Inventory>();
    m_equipment = std::make_shared<Equipment>();
}

int Character::getId() const { return m_id; }
std::string Character::getName() const { return m_name; }
std::string Character::getCharClass() const { return m_charClass; }
int Character::getLevel() const { return m_level; }
int Character::getExperience() const { return m_experience; }
int Character::getBaseHp() const { return m_hp; }
int Character::getBaseMana() const { return m_mana; }
int Character::getBaseStrength() const { return m_strength; }
int Character::getBaseDexterity() const { return m_dexterity; }
int Character::getBaseIntelligence() const { return m_intelligence; }
int Character::getBaseDefense() const { return m_defense; }
int Character::getGold() const { return m_gold; }

std::shared_ptr<Inventory> Character::getInventory() const { return m_inventory; }
std::shared_ptr<Equipment> Character::getEquipment() const { return m_equipment; }

void Character::addExperience(int amount) {
    if (amount <= 0) return;
    m_experience += amount;
    
    while (m_experience >= getExpForNextLevel()) {
        m_experience -= getExpForNextLevel();
        levelUp();
    }
}

void Character::addGold(int amount) {
    m_gold += amount;
    if (m_gold < 0) m_gold = 0;
}

void Character::levelUp() {
    m_level++;
    applyLevelUpBonus();
    std::cout << "\n*** " << m_name << " leveled up to Level " << m_level << "! ***\n";
}

int Character::getExpForNextLevel() const {
    return m_level * 1000;
}

int Character::getTotalHp() const { return m_hp; }
int Character::getTotalMana() const { return m_mana; }

int Character::getTotalStrength() const {
    int total = m_strength;
    for (int i = 0; i <= static_cast<int>(EquipmentSlot::Necklace); ++i) {
        auto item = m_equipment->getItemInSlot(static_cast<EquipmentSlot>(i));
        if (item && item->getType() == ItemType::Accessory) {
            auto acc = std::static_pointer_cast<Accessory>(item);
            total += acc->getBonusStr();
        }
    }
    return total;
}

int Character::getTotalDexterity() const {
    int total = m_dexterity;
    for (int i = 0; i <= static_cast<int>(EquipmentSlot::Necklace); ++i) {
        auto item = m_equipment->getItemInSlot(static_cast<EquipmentSlot>(i));
        if (item && item->getType() == ItemType::Accessory) {
            auto acc = std::static_pointer_cast<Accessory>(item);
            total += acc->getBonusDex();
        }
    }
    return total;
}

int Character::getTotalIntelligence() const {
    int total = m_intelligence;
    for (int i = 0; i <= static_cast<int>(EquipmentSlot::Necklace); ++i) {
        auto item = m_equipment->getItemInSlot(static_cast<EquipmentSlot>(i));
        if (item && item->getType() == ItemType::Accessory) {
            auto acc = std::static_pointer_cast<Accessory>(item);
            total += acc->getBonusInt();
        }
    }
    return total;
}

int Character::getTotalDefense() const {
    int total = m_defense;
    for (int i = 0; i <= static_cast<int>(EquipmentSlot::Necklace); ++i) {
        auto item = m_equipment->getItemInSlot(static_cast<EquipmentSlot>(i));
        if (item && item->getType() == ItemType::Armor) {
            auto armor = std::static_pointer_cast<Armor>(item);
            total += armor->getDefense();
        }
    }
    return total;
}

int Character::getTotalDamage() const {
    int total = 0;
    auto item = m_equipment->getItemInSlot(EquipmentSlot::Weapon);
    if (item && item->getType() == ItemType::Weapon) {
        auto weapon = std::static_pointer_cast<Weapon>(item);
        total += weapon->getDamage();
    }
    
    if (m_charClass == "Warrior") total += getTotalStrength() / 2;
    else if (m_charClass == "Mage") total += getTotalIntelligence() / 2;
    else if (m_charClass == "Archer") total += getTotalDexterity() / 2;
    
    return total;
}

std::map<std::string, std::string> Character::serialize() const {
    std::map<std::string, std::string> data;
    data["id"] = std::to_string(m_id);
    data["name"] = m_name;
    data["class"] = m_charClass;
    data["level"] = std::to_string(m_level);
    data["experience"] = std::to_string(m_experience);
    data["gold"] = std::to_string(m_gold);
    data["hp"] = std::to_string(m_hp);
    data["mana"] = std::to_string(m_mana);
    data["strength"] = std::to_string(m_strength);
    data["dexterity"] = std::to_string(m_dexterity);
    data["intelligence"] = std::to_string(m_intelligence);
    data["defense"] = std::to_string(m_defense);
    return data;
}

void Character::loadFromSerialized(const std::map<std::string, std::string>& data) {
    if (data.count("id")) m_id = std::stoi(data.at("id"));
    if (data.count("name")) m_name = data.at("name");
    if (data.count("class")) m_charClass = data.at("class");
    if (data.count("level")) m_level = std::stoi(data.at("level"));
    if (data.count("experience")) m_experience = std::stoi(data.at("experience"));
    if (data.count("gold")) m_gold = std::stoi(data.at("gold"));
    if (data.count("hp")) m_hp = std::stoi(data.at("hp"));
    if (data.count("mana")) m_mana = std::stoi(data.at("mana"));
    if (data.count("strength")) m_strength = std::stoi(data.at("strength"));
    if (data.count("dexterity")) m_dexterity = std::stoi(data.at("dexterity"));
    if (data.count("intelligence")) m_intelligence = std::stoi(data.at("intelligence"));
    if (data.count("defense")) m_defense = std::stoi(data.at("defense"));
}
