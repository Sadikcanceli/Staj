# RPG Character and Inventory Manager

Saf C++17 STL ile yazılmış terminal tabanlı RPG karakter ve envanter yöneticisi. Qt, CMake, GUI framework veya harici JSON kütüphanesi kullanılmaz.

## Proje Yapısı

```text
project/
|-- include/
|   |-- Character.h
|   |-- CharacterFactory.h
|   |-- CharacterSerializer.h
|   |-- ConsoleApp.h
|   |-- Equipment.h
|   |-- Inventory.h
|   |-- Item.h
|   |-- SimpleJson.h
|   `-- Stats.h
|-- src/
|   |-- Character.cpp
|   |-- CharacterFactory.cpp
|   |-- CharacterSerializer.cpp
|   |-- ConsoleApp.cpp
|   |-- Equipment.cpp
|   |-- Inventory.cpp
|   |-- Item.cpp
|   |-- SimpleJson.cpp
|   |-- Stats.cpp
|   `-- main.cpp
|-- data/
|-- Makefile
`-- README.md
```

## Mimari

Uygulama üç ana katmana ayrılmıştır:

- Domain: `Character`, `Warrior`, `Mage`, `Archer`, `Item`, `Weapon`, `Armor`, `Potion`, `Accessory`, `Inventory`, `Equipment`.
- Persistence: `CharacterSerializer` ve `SimpleJson`.
- Presentation: `ConsoleApp`.

`Inventory` ve `Equipment`, item sahipliğini `std::unique_ptr<Item>` ile yönetir. Item equip edildiğinde inventory'den çıkar ve equipment slotuna taşınır; unequip edildiğinde ters yönde taşınır. Böylece aynı item iki yerde aynı anda bulunamaz.

## UML

```mermaid
classDiagram
    class Character {
        <<abstract>>
        +gainExperience(int)
        +equipFromInventory(string, EquipmentSlot) EquipResult
        +unequipToInventory(EquipmentSlot) bool
        +totalStats() Stats
        +characterClass()* CharacterClass
        +initialStats()* Stats
        +levelUpBonus()* Stats
    }
    Character <|-- Warrior
    Character <|-- Mage
    Character <|-- Archer
    Character *-- Inventory
    Character *-- Equipment

    class Item {
        <<abstract>>
        +type()* ItemType
        +statBonus() Stats
        +canEquipTo(EquipmentSlot) bool
        +toJson() Value
    }
    Item <|-- Weapon
    Item <|-- Armor
    Item <|-- Potion
    Item <|-- Accessory
    Inventory *-- Item
    Equipment *-- Item

    CharacterSerializer --> Character
    CharacterSerializer --> Value
    ConsoleApp --> Character
```

## Tasarım Kararları

- Polymorphism: Karakter sınıfları level-up bonuslarını, item sınıfları ekipman ve stat bonus davranışlarını kendi içinde tanımlar.
- Composition: `Character`, `Inventory` ve `Equipment` bileşenlerinden oluşur.
- Factory: `CharacterFactory`, karakter oluşturma ve starter item üretimini merkezileştirir.
- RAII: Bellek yönetimi `std::unique_ptr` ve STL container'ları ile yapılır.
- Validation: Load sırasında schema version, alan tipleri, enum değerleri, duplicate item ID, yanlış slot ve level uyumsuzluğu kontrol edilir.

## JSON Modeli

Kayıt dosyaları `schemaVersion`, `character`, `inventory` ve `equipment` kök alanlarını içerir.

```json
{
  "schemaVersion": 1,
  "character": {
    "id": "char-123",
    "name": "Ayla",
    "class": "Mage",
    "level": 2,
    "experience": 40,
    "gold": 50,
    "stats": {
      "hp": 93,
      "mana": 158,
      "strength": 4,
      "dexterity": 9,
      "intelligence": 23,
      "defense": 6
    }
  },
  "inventory": [],
  "equipment": {
    "Weapon": {
      "id": "item-1",
      "name": "Iron Training Sword",
      "description": "A balanced starter blade.",
      "weight": 4.2,
      "value": 35,
      "requiredLevel": 1,
      "rarity": "Common",
      "type": "Weapon",
      "damage": 4,
      "bonus": {
        "hp": 0,
        "mana": 0,
        "strength": 1,
        "dexterity": 0,
        "intelligence": 0,
        "defense": 0
      }
    }
  }
}
```

JSON işlemleri için harici kütüphane kullanılmaz. `SimpleJson` sınıfı object, array, string, number, bool ve null tiplerini parse/serialize eder.

## Terminal Menüsü

```text
1. Create Character
2. Select Character
3. View Stats
4. Inventory
5. Equip Item
6. Unequip Item
7. Save
8. Load
9. Exit
```

## Derleme ve Çalıştırma

Linux/macOS veya Make bulunan ortamlarda:

```bash
make
./rpg_manager
```

Windows için tek komut:

```powershell
g++ -std=c++17 src/*.cpp -Iinclude -o rpg_manager.exe
.\rpg_manager.exe
```

Temizlik:

```bash
make clean
```

## Genişletme

- Yeni karakter sınıfı için `Character` türevi ekleyip `CharacterFactory` ve serializer switch bloklarını güncelleyin.
- Yeni item türü için `Item` türevi, enum dönüşümü ve `itemFromJson` branch'i ekleyin.
- Yeni equipment slotu için `EquipmentSlot`, `Equipment::allSlots()` ve terminal slot menüsünü güncelleyin.
- Combat, shop veya quest sistemi domain servisleri olarak eklenebilir.
