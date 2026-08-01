#include "ItemFactory.h"
#include "../models/items/Weapon.h"
#include "../models/items/Armor.h"
#include "../models/items/Potion.h"
#include "../models/items/Accessory.h"
#include "../common/Enums.h"
#include <QDebug>

namespace RPG {

ItemFactory& ItemFactory::instance()
{
    static ItemFactory s_instance;
    return s_instance;
}

// -----------------------------------------------------------------------
// Belirli tip üreticiler
// -----------------------------------------------------------------------

std::shared_ptr<Weapon> ItemFactory::createWeapon() const
{
    return std::make_shared<Weapon>();
}

std::shared_ptr<Armor> ItemFactory::createArmor(ArmorSlot slot) const
{
    return std::make_shared<Armor>(slot);
}

std::shared_ptr<Potion> ItemFactory::createPotion() const
{
    return std::make_shared<Potion>();
}

std::shared_ptr<Accessory> ItemFactory::createAccessory(AccessorySlot slot) const
{
    return std::make_shared<Accessory>(slot);
}

// -----------------------------------------------------------------------
// JSON'dan polimorfik üretim
// -----------------------------------------------------------------------

std::shared_ptr<Item> ItemFactory::createFromJson(const QJsonObject& json) const
{
    if (json.isEmpty()) {
        qWarning() << "[ItemFactory] Boş JSON nesnesi — eşya atlanıyor.";
        return nullptr;
    }

    const QString typeStr = json[QStringLiteral("type")].toString();
    if (typeStr.isEmpty()) {
        qWarning() << "[ItemFactory] 'type' alanı eksik — eşya atlanıyor.";
        return nullptr;
    }

    const ItemType type = itemTypeFromString(typeStr);
    std::shared_ptr<Item> item;

    switch (type) {
    case ItemType::Weapon:
        item = std::make_shared<Weapon>();
        break;
    case ItemType::Armor: {
        const QString slotStr = json[QStringLiteral("armorSlot")].toString(QStringLiteral("Chest"));
        item = std::make_shared<Armor>(armorSlotFromString(slotStr));
        break;
    }
    case ItemType::Potion:
        item = std::make_shared<Potion>();
        break;
    case ItemType::Accessory: {
        const QString slotStr = json[QStringLiteral("accessorySlot")].toString(QStringLiteral("Ring"));
        item = std::make_shared<Accessory>(accessorySlotFromString(slotStr));
        break;
    }
    }

    if (item) {
        item->fromJson(json);
    }
    return item;
}

// -----------------------------------------------------------------------
// Hazır örnek eşyalar
// -----------------------------------------------------------------------

std::shared_ptr<Weapon> ItemFactory::createSteelSword() const
{
    auto w = std::make_shared<Weapon>();
    w->setName(QStringLiteral("Steel Sword"));
    w->setDescription(QStringLiteral("Sağlam bir çelik kılıç. Savaşçıların gözdesi."));
    w->setWeight(5.5);
    w->setValue(250);
    w->setRequiredLevel(3);
    w->setRarity(Rarity::Uncommon);
    w->setAttackBonus(15);
    w->setCriticalChance(0.05);
    w->setAttackSpeed(1.2);
    return w;
}

std::shared_ptr<Weapon> ItemFactory::createLegendaryBlade() const
{
    auto w = std::make_shared<Weapon>();
    w->setName(QStringLiteral("Dragonbane"));
    w->setDescription(QStringLiteral("Ejderha kemiğinden yapılmış efsanevi kılıç. Görenleri büyüler."));
    w->setWeight(7.0);
    w->setValue(9500);
    w->setRequiredLevel(20);
    w->setRarity(Rarity::Legendary);
    w->setAttackBonus(80);
    w->setCriticalChance(0.25);
    w->setAttackSpeed(1.8);
    return w;
}

std::shared_ptr<Armor> ItemFactory::createLeatherArmor() const
{
    auto a = std::make_shared<Armor>(ArmorSlot::Chest);
    a->setName(QStringLiteral("Leather Armor"));
    a->setDescription(QStringLiteral("Hafif deri zırh. Hızlı savaşçılar için ideal."));
    a->setWeight(8.0);
    a->setValue(150);
    a->setRequiredLevel(1);
    a->setRarity(Rarity::Common);
    a->setDefenseBonus(8);
    a->setMagicResistance(2);
    a->setDurability(80);
    return a;
}

std::shared_ptr<Armor> ItemFactory::createPlateHelmet() const
{
    auto a = std::make_shared<Armor>(ArmorSlot::Helmet);
    a->setName(QStringLiteral("Iron Helmet"));
    a->setDescription(QStringLiteral("Demir miğfer. Kafa darbelere karşı koruma sağlar."));
    a->setWeight(4.0);
    a->setValue(200);
    a->setRequiredLevel(5);
    a->setRarity(Rarity::Uncommon);
    a->setDefenseBonus(12);
    a->setMagicResistance(4);
    a->setDurability(100);
    return a;
}

std::shared_ptr<Potion> ItemFactory::createHealthPotion() const
{
    auto p = std::make_shared<Potion>();
    p->setName(QStringLiteral("Health Potion"));
    p->setDescription(QStringLiteral("Kırmızı renkli iksir. HP'yi anında yeniler."));
    p->setWeight(0.5);
    p->setValue(50);
    p->setRequiredLevel(1);
    p->setRarity(Rarity::Common);
    p->setHealAmount(50);
    p->setManaRestore(0);
    p->setCooldown(30);
    return p;
}

std::shared_ptr<Potion> ItemFactory::createManaPotion() const
{
    auto p = std::make_shared<Potion>();
    p->setName(QStringLiteral("Mana Potion"));
    p->setDescription(QStringLiteral("Mavi renkli iksir. Mana'yı hızla yeniler."));
    p->setWeight(0.5);
    p->setValue(60);
    p->setRequiredLevel(1);
    p->setRarity(Rarity::Common);
    p->setHealAmount(0);
    p->setManaRestore(60);
    p->setCooldown(30);
    return p;
}

std::shared_ptr<Accessory> ItemFactory::createAgilityRing() const
{
    auto acc = std::make_shared<Accessory>(AccessorySlot::Ring);
    acc->setName(QStringLiteral("Ring of Agility"));
    acc->setDescription(QStringLiteral("Giyen kişiye hız ve çeviklik katar."));
    acc->setWeight(0.1);
    acc->setValue(400);
    acc->setRequiredLevel(8);
    acc->setRarity(Rarity::Rare);
    acc->setPassiveEffect(QStringLiteral("Hız +10%"));

    Stats bonus;
    bonus.dexterity = 10;
    bonus.strength  = 3;
    acc->setStatBonuses(bonus);
    return acc;
}

std::shared_ptr<Accessory> ItemFactory::createWisdomNecklace() const
{
    auto acc = std::make_shared<Accessory>(AccessorySlot::Necklace);
    acc->setName(QStringLiteral("Necklace of Wisdom"));
    acc->setDescription(QStringLiteral("Antik bilgeliğin kolyesi. Büyücülerin favorisi."));
    acc->setWeight(0.2);
    acc->setValue(750);
    acc->setRequiredLevel(12);
    acc->setRarity(Rarity::Epic);
    acc->setPassiveEffect(QStringLiteral("Büyü hasarı +15%"));

    Stats bonus;
    bonus.intelligence = 15;
    bonus.maxMana      = 50;
    acc->setStatBonuses(bonus);
    return acc;
}

} // namespace RPG
