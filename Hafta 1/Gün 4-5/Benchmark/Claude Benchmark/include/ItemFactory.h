#pragma once

#include <memory>
#include "Enums.h"
#include "Item.h"
#include "Weapon.h"
#include "Armor.h"
#include "Potion.h"
#include "Accessory.h"
#include "JsonValue.h"

/**
 * @file ItemFactory.h
 * @brief Factory Pattern — eşya nesneleri üretir.
 *
 * Gerekçe: JSON'dan restore ederken "type" alanına göre doğru alt sınıfı üretmek,
 * bu kararı tek bir yerde toplamak (DIP), yeni item tipi eklenince sadece
 * bu sınıf genişlerse yeterlidir (OCP).
 */

namespace RPG {

class ItemFactory {
public:
    static ItemFactory& instance();
    ItemFactory(const ItemFactory&)            = delete;
    ItemFactory& operator=(const ItemFactory&) = delete;

    // Tip bazlı üreticiler
    [[nodiscard]] std::shared_ptr<Weapon>    createWeapon()                                const;
    [[nodiscard]] std::shared_ptr<Armor>     createArmor(ArmorSlot slot = ArmorSlot::Chest)const;
    [[nodiscard]] std::shared_ptr<Potion>    createPotion()                                const;
    [[nodiscard]] std::shared_ptr<Accessory> createAccessory(AccessorySlot slot = AccessorySlot::Ring) const;

    // JSON'dan polimorfik üretim
    [[nodiscard]] std::shared_ptr<Item> createFromJson(const JsonValue& jv) const;

    // Demo eşyalar (başlangıç karakteri için)
    [[nodiscard]] std::shared_ptr<Weapon>    createSteelSword()     const;
    [[nodiscard]] std::shared_ptr<Weapon>    createLegendaryBlade() const;
    [[nodiscard]] std::shared_ptr<Armor>     createLeatherArmor()   const;
    [[nodiscard]] std::shared_ptr<Armor>     createIronHelmet()     const;
    [[nodiscard]] std::shared_ptr<Potion>    createHealthPotion()   const;
    [[nodiscard]] std::shared_ptr<Potion>    createManaPotion()     const;
    [[nodiscard]] std::shared_ptr<Accessory> createAgilityRing()    const;
    [[nodiscard]] std::shared_ptr<Accessory> createWisdomNecklace() const;

private:
    ItemFactory() = default;
};

} // namespace RPG
