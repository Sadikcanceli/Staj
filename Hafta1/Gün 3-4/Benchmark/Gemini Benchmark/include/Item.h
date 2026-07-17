#pragma once
#include <string>
#include <memory>
#include <map>

enum class ItemType {
    Weapon,
    Armor,
    Potion,
    Accessory
};

enum class Rarity {
    Common,
    Uncommon,
    Rare,
    Epic,
    Legendary
};

class Item {
public:
    Item(int id, const std::string& name, const std::string& description, int weight, int value, int requiredLevel, Rarity rarity);
    virtual ~Item() = default;

    int getId() const;
    std::string getName() const;
    std::string getDescription() const;
    int getWeight() const;
    int getValue() const;
    int getRequiredLevel() const;
    Rarity getRarity() const;

    virtual ItemType getType() const = 0;
    
    virtual std::map<std::string, std::string> serialize() const;
    static std::string rarityToString(Rarity rarity);
    static Rarity stringToRarity(const std::string& str);

protected:
    int m_id;
    std::string m_name;
    std::string m_description;
    int m_weight;
    int m_value;
    int m_requiredLevel;
    Rarity m_rarity;
};
