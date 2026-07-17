#include "ItemFactory.h"
#include "Enums.h"
#include <iostream>

namespace RPG {

ItemFactory& ItemFactory::instance() {
    static ItemFactory s;
    return s;
}

std::shared_ptr<Weapon>    ItemFactory::createWeapon()              const { return std::make_shared<Weapon>(); }
std::shared_ptr<Armor>     ItemFactory::createArmor(ArmorSlot s)    const { return std::make_shared<Armor>(s); }
std::shared_ptr<Potion>    ItemFactory::createPotion()              const { return std::make_shared<Potion>(); }
std::shared_ptr<Accessory> ItemFactory::createAccessory(AccessorySlot s) const { return std::make_shared<Accessory>(s); }

// ---------------------------------------------------------------------------
// JSON'dan polimorfik üretim — Factory Method deseni
// ---------------------------------------------------------------------------
std::shared_ptr<Item> ItemFactory::createFromJson(const JsonValue& jv) const {
    if (jv.isNull()) { std::cerr << "[ItemFactory] Null JSON — esya atlaniyor.\n"; return nullptr; }

    const std::string typeStr = jv["type"].getString();
    if (typeStr.empty()) { std::cerr << "[ItemFactory] 'type' alani eksik.\n"; return nullptr; }

    std::shared_ptr<Item> item;
    const ItemType type = itemTypeFromString(typeStr);

    switch (type) {
    case ItemType::Weapon:
        item = std::make_shared<Weapon>();
        break;
    case ItemType::Armor: {
        const std::string slotStr = jv["armorSlot"].getString("Chest");
        item = std::make_shared<Armor>(armorSlotFromString(slotStr));
        break;
    }
    case ItemType::Potion:
        item = std::make_shared<Potion>();
        break;
    case ItemType::Accessory: {
        const std::string slotStr = jv["accessorySlot"].getString("Ring");
        item = std::make_shared<Accessory>(accessorySlotFromString(slotStr));
        break;
    }
    }

    if (item) item->fromJson(jv);
    return item;
}

// ---------------------------------------------------------------------------
// Demo / hazır eşyalar
// ---------------------------------------------------------------------------

std::shared_ptr<Weapon> ItemFactory::createSteelSword() const {
    auto w = std::make_shared<Weapon>();
    w->setName("Steel Sword");
    w->setDescription("Saglam bir celik kilic. Savascilarin gozdesi.");
    w->setWeight(5.5); w->setValue(250); w->setRequiredLevel(3);
    w->setRarity(Rarity::Uncommon);
    w->setAttackBonus(15); w->setCriticalChance(0.05); w->setAttackSpeed(1.2);
    return w;
}

std::shared_ptr<Weapon> ItemFactory::createLegendaryBlade() const {
    auto w = std::make_shared<Weapon>();
    w->setName("Dragonbane");
    w->setDescription("Ejderha kemiginden yapilmis efsanevi kilic.");
    w->setWeight(7.0); w->setValue(9500); w->setRequiredLevel(20);
    w->setRarity(Rarity::Legendary);
    w->setAttackBonus(80); w->setCriticalChance(0.25); w->setAttackSpeed(1.8);
    return w;
}

std::shared_ptr<Armor> ItemFactory::createLeatherArmor() const {
    auto a = std::make_shared<Armor>(ArmorSlot::Chest);
    a->setName("Leather Armor");
    a->setDescription("Hafif deri zirh. Hizli savasciler icin ideal.");
    a->setWeight(8.0); a->setValue(150); a->setRequiredLevel(1);
    a->setRarity(Rarity::Common);
    a->setDefenseBonus(8); a->setMagicResistance(2); a->setDurability(80);
    return a;
}

std::shared_ptr<Armor> ItemFactory::createIronHelmet() const {
    auto a = std::make_shared<Armor>(ArmorSlot::Helmet);
    a->setName("Iron Helmet");
    a->setDescription("Demir migfer. Kafa darbelerine karsi koruma saglar.");
    a->setWeight(4.0); a->setValue(200); a->setRequiredLevel(5);
    a->setRarity(Rarity::Uncommon);
    a->setDefenseBonus(12); a->setMagicResistance(4); a->setDurability(100);
    return a;
}

std::shared_ptr<Potion> ItemFactory::createHealthPotion() const {
    auto p = std::make_shared<Potion>();
    p->setName("Health Potion");
    p->setDescription("Kirmizi iksir. HP'yi aninda yeniler.");
    p->setWeight(0.5); p->setValue(50); p->setRequiredLevel(1);
    p->setRarity(Rarity::Common);
    p->setHealAmount(50); p->setManaRestore(0); p->setCooldown(30);
    return p;
}

std::shared_ptr<Potion> ItemFactory::createManaPotion() const {
    auto p = std::make_shared<Potion>();
    p->setName("Mana Potion");
    p->setDescription("Mavi iksir. Mana'yi hizla yeniler.");
    p->setWeight(0.5); p->setValue(60); p->setRequiredLevel(1);
    p->setRarity(Rarity::Common);
    p->setHealAmount(0); p->setManaRestore(60); p->setCooldown(30);
    return p;
}

std::shared_ptr<Accessory> ItemFactory::createAgilityRing() const {
    auto a = std::make_shared<Accessory>(AccessorySlot::Ring);
    a->setName("Ring of Agility");
    a->setDescription("Giyen kisiye hiz ve ceviklik katar.");
    a->setWeight(0.1); a->setValue(400); a->setRequiredLevel(8);
    a->setRarity(Rarity::Rare);
    a->setPassiveEffect("Hiz +10%");
    Stats b; b.dexterity = 10; b.strength = 3;
    a->setStatBonuses(b);
    return a;
}

std::shared_ptr<Accessory> ItemFactory::createWisdomNecklace() const {
    auto a = std::make_shared<Accessory>(AccessorySlot::Necklace);
    a->setName("Necklace of Wisdom");
    a->setDescription("Antik bilgeligi tasir. Buyuculerin favorisi.");
    a->setWeight(0.2); a->setValue(750); a->setRequiredLevel(12);
    a->setRarity(Rarity::Epic);
    a->setPassiveEffect("Buyu hasari +15%");
    Stats b; b.intelligence = 15; b.maxMana = 50;
    a->setStatBonuses(b);
    return a;
}

} // namespace RPG
