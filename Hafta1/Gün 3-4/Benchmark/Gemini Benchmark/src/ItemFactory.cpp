#include "ItemFactory.h"
#include "Weapon.h"
#include "Armor.h"
#include "Potion.h"
#include "Accessory.h"

std::shared_ptr<Item> ItemFactory::createItemFromMap(const std::map<std::string, std::string>& data) {
    if (data.find("type") == data.end()) return nullptr;

    std::string type = data.at("type");
    int id = std::stoi(data.at("id"));
    std::string name = data.at("name");
    std::string desc = data.at("description");
    int weight = std::stoi(data.at("weight"));
    int value = std::stoi(data.at("value"));
    int requiredLevel = std::stoi(data.at("requiredLevel"));
    Rarity rarity = Item::stringToRarity(data.at("rarity"));

    if (type == "Weapon") {
        int dmg = data.count("damage") ? std::stoi(data.at("damage")) : 0;
        return std::make_shared<Weapon>(id, name, desc, weight, value, requiredLevel, rarity, dmg);
    } else if (type == "Armor") {
        int def = data.count("defense") ? std::stoi(data.at("defense")) : 0;
        return std::make_shared<Armor>(id, name, desc, weight, value, requiredLevel, rarity, def);
    } else if (type == "Potion") {
        int heal = data.count("healAmount") ? std::stoi(data.at("healAmount")) : 0;
        int mana = data.count("manaAmount") ? std::stoi(data.at("manaAmount")) : 0;
        return std::make_shared<Potion>(id, name, desc, weight, value, requiredLevel, rarity, heal, mana);
    } else if (type == "Accessory") {
        int str = data.count("bonusStr") ? std::stoi(data.at("bonusStr")) : 0;
        int dex = data.count("bonusDex") ? std::stoi(data.at("bonusDex")) : 0;
        int intl = data.count("bonusInt") ? std::stoi(data.at("bonusInt")) : 0;
        return std::make_shared<Accessory>(id, name, desc, weight, value, requiredLevel, rarity, str, dex, intl);
    }

    return nullptr;
}
