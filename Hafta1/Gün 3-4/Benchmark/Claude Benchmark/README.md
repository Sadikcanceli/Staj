# RPG Karakter & Envanter Yöneticisi

**Pure C++17 · STL Only · Harici Kütüphane Yok**

## Mimari

```
include/           ← Header dosyaları
├── Enums.h        ← Tüm enum tanımları (CharacterClass, Rarity, ...)
├── Constants.h    ← Magic number yok; tüm sabitler burada
├── ValidationResult.h  ← Value object; hata yönetimi
├── Stats.h        ← Stat value object (operator+=, -=)
├── JsonValue.h    ← Sıfırdan yazılmış JSON sistemi
├── LevelSystem.h  ← Strategy Pattern (EXP/Level hesabı)
├── Item.h         ← Abstract base (OCP, LSP)
├── Weapon.h / Armor.h / Potion.h / Accessory.h
├── EquipmentSlots.h    ← 8 slot yönetimi (SRP)
├── InventoryManager.h  ← Envanter CRUD (SRP)
├── Character.h    ← Abstract base (Template Method)
├── Warrior.h / Mage.h / Archer.h
├── CharacterManager.h  ← Singleton (CRUD)
├── ItemFactory.h  ← Factory Pattern (OCP, DIP)
├── SaveManager.h  ← JSON kayıt/yükleme (SRP)
└── ConsoleUI.h    ← Terminal arayüzü

src/               ← Implementasyonlar (her header için bir .cpp)
data/              ← Kayıt dosyaları (.json)
Makefile
README.md
```

## Derleme

### Windows (MinGW ile)

```cmd
g++ -std=c++17 src/*.cpp -Iinclude -o rpg_manager.exe
rpg_manager.exe
```

veya Makefile ile:

```cmd
make
rpg_manager.exe
```

### Linux / macOS

```bash
g++ -std=c++17 src/*.cpp -Iinclude -o rpg_manager
./rpg_manager
```

> **Not:** `std::filesystem` için GCC 8+ veya Clang 7+ gerekir.
> Linux'ta gerekirse `-lstdc++fs` ekleyin.

## Terminal Menüsü

```
  ANA MENU
  --------
   1. Karakter Olustur
   2. Karakter Sec
   3. Statslar
   4. Envanter
   5. Esya Kusan
   6. Esya Cikar
   7. Iksir Kullan
   8. EXP Kazan (test)
   9. Kaydet
  10. Yukle
  11. Cikis
```

## Tasarım Desenleri

| Pattern         | Kullanıldığı Yer                                     |
|-----------------|------------------------------------------------------|
| Factory Method  | `ItemFactory` → JSON'dan polimorfik üretim           |
| Singleton       | `CharacterManager`, `ItemFactory`                    |
| Template Method | `Character::gainExperience()` → `applyLevelUpStats()`|
| Strategy        | `LevelSystem` → EXP/level hesaplama soyutlaması     |

## SOLID Uyumu

- **SRP**: `EquipmentSlots`, `InventoryManager`, `SaveManager` tek sorumlu
- **OCP**: Yeni karakter/eşya tipi → sadece mevcut sınıf extend edilir
- **LSP**: `Character*` ile `Warrior*`, `Mage*`, `Archer*` değiştirilebilir
- **ISP**: Küçük, odaklı arayüzler (Item alt sınıfları)
- **DIP**: `CharacterManager` somut tiplere değil `Character*` abstraction'ına bağlı

## JSON Formatı (örnek kayıt)

```json
{
  "version": "1.0",
  "character": {
    "id": "uuid...",
    "name": "Aragorn",
    "class": "Warrior",
    "level": 5,
    "experience": 820,
    "gold": 350,
    "stats": {
      "hp": 220, "maxHp": 220,
      "mana": 30, "maxMana": 30,
      "strength": 35, "dexterity": 8,
      "intelligence": 5, "defense": 25
    },
    "inventory": [...],
    "equipment": {
      "Weapon": "item-uuid",
      "Chest": "item-uuid"
    }
  }
}
```
