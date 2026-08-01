#pragma once

#include <memory>
#include <QJsonObject>
#include "../common/Enums.h"

/**
 * @file ItemFactory.h
 * @brief Factory Pattern implementasyonu — eşya nesneleri üretir.
 *
 * Factory Pattern gerekçesi:
 * - JSON'dan item restore ederken hangi alt sınıfın üretileceği "type" alanına göre belirlenir.
 * - Bu karar mantığı tek bir yerde toplanır; InventoryManager veya UI kodunun
 *   bunu bilmesi gerekmez (Dependency Inversion).
 * - Yeni bir item tipi eklemek için yalnızca createFromJson()'daki switch genişletilir.
 *
 * Singleton: Factory'nin state'i yoktur, dolayısıyla instance() basit bir yoldur.
 */

namespace RPG {

class Item;
class Weapon;
class Armor;
class Potion;
class Accessory;

class ItemFactory
{
public:
    static ItemFactory& instance();

    // Kopya ve taşıma yasak (singleton)
    ItemFactory(const ItemFactory&)            = delete;
    ItemFactory& operator=(const ItemFactory&) = delete;

    // -----------------------------------------------------------------------
    // Belirli tip üreticiler — konfigurasyon kolaylığı için
    // -----------------------------------------------------------------------
    [[nodiscard]] std::shared_ptr<Weapon>    createWeapon()    const;
    [[nodiscard]] std::shared_ptr<Armor>     createArmor(ArmorSlot slot = ArmorSlot::Chest) const;
    [[nodiscard]] std::shared_ptr<Potion>    createPotion()    const;
    [[nodiscard]] std::shared_ptr<Accessory> createAccessory(AccessorySlot slot = AccessorySlot::Ring) const;

    // -----------------------------------------------------------------------
    // JSON'dan polimorfik üretim
    // -----------------------------------------------------------------------
    /**
     * @brief JSON nesnesindeki "type" alanına göre doğru Item alt sınıfını üretir.
     * @return Bozuk/bilinmeyen tip için nullptr döner (uygulama çökmez).
     */
    [[nodiscard]] std::shared_ptr<Item> createFromJson(const QJsonObject& json) const;

    // -----------------------------------------------------------------------
    // Hazır örnek eşyalar (demo/test için)
    // -----------------------------------------------------------------------
    [[nodiscard]] std::shared_ptr<Weapon>    createSteelSword()       const;
    [[nodiscard]] std::shared_ptr<Weapon>    createLegendaryBlade()   const;
    [[nodiscard]] std::shared_ptr<Armor>     createLeatherArmor()     const;
    [[nodiscard]] std::shared_ptr<Armor>     createPlateHelmet()      const;
    [[nodiscard]] std::shared_ptr<Potion>    createHealthPotion()     const;
    [[nodiscard]] std::shared_ptr<Potion>    createManaPotion()       const;
    [[nodiscard]] std::shared_ptr<Accessory> createAgilityRing()      const;
    [[nodiscard]] std::shared_ptr<Accessory> createWisdomNecklace()   const;

private:
    ItemFactory() = default;
};

} // namespace RPG
