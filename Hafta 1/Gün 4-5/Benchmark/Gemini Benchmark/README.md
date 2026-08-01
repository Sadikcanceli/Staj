# RPG Character and Inventory Manager (Terminal Edition)

Bu proje, C++17 standart kütüphaneleri kullanılarak geliştirilmiş, harici hiçbir kütüphane (Qt, Boost vb.) barındırmayan salt bir konsol uygulamasıdır. 

Projenin amacı sağlam bir yazılım mimarisi, temiz kod (Clean Code) ve nesne yönelimli programlama (OOP) prensiplerini saf C++ ile sergilemektir.

## 1. Sistem Mimarisi

Uygulama temel sınıflara ayrılmıştır ve hepsi `include/` ile `src/` altında yer almaktadır. Arayüz işlemleri senkron bir şekilde `main.cpp` içerisindeki terminal döngüsü ile yürütülmektedir.

- **OOP Katmanı**: Karakter (Warrior, Mage, vb.) ve eşya (Weapon, Armor, vb.) hiyerarşileri kalıtım (inheritance) ve polimorfizm kullanılarak ayrıştırılmıştır.
- **Serialization (Kayıt Sistemi)**: `SaveLoadManager` sınıfı, `std::fstream` kullanarak nesneleri basit, okunabilir özel bir metin formatında (INI / Key-Value benzeri) `data/` klasörüne kaydeder ve geri yükler. Harici JSON kütüphanesi kullanılmamıştır.

## 2. Klasör Yapısı

```text
project/
│── include/            # C++ Header (.h) dosyaları
│── src/                # C++ Kaynak (.cpp) dosyaları ve main.cpp
│── data/               # Kayıt (Save) dosyalarının metin olarak tutulduğu dizin
│── Makefile            # Otomatik derleme dosyası
│── README.md           # Proje açıklaması
```

## 3. Özellikler ve Menü Akışı

Uygulama çalıştırıldığında bir metin menüsü sizi karşılar:
1. **Create Character**: Yeni bir Warrior, Mage veya Archer yaratmanızı sağlar.
2. **Debug: Add Loot & EXP**: Test amaçlı karaktere EXP ve eşyalar (Weapon, Armor, Potion, Accessory) ekler.
3. **View Stats**: Base (temel) statlar ve ekipmandan gelen bonuslarla birlikte toplam statları yazar.
4. **Inventory**: Çantadaki eşyaları listeler.
5. **Equip Item**: Çantadan bir eşya indeksi seçtirir ve bunu uygun olan donanım yuvasına (Slot) yerleştirir.
6. **Unequip Item**: Kuşanılmış eşyaları gösterip, seçileni tekrar çantaya koyar.
7. **Save**: Aktif karakterin tüm durumunu `data/<isim>.txt` olarak kaydeder.
8. **Load**: Girilen isimdeki dosyayı bulup verileri tekrar belleğe (RAM) yükler.

## 4. Derleme Talimatları

Proje saf C++17 ile yazıldığı için doğrudan `g++` kullanarak derlenebilir.

**Yöntem 1: Makefile ile (Linux / Mac / Windows(MinGW/MSYS2))**
Konsolda proje dizinindeyken:
```bash
make
./rpg_manager
```

**Yöntem 2: Tek Satır g++ ile (Tüm İşletim Sistemleri)**
Projeyi manuel derlemek isterseniz, proje kök dizininde (root) aşağıdaki komutu çalıştırabilirsiniz:
```bash
g++ -std=c++17 src/*.cpp -Iinclude -o rpg_manager.exe
rpg_manager.exe
```

## 5. Gelecekte Nasıl Genişletilebileceği

Proje SOLID prensiplerine uygun olarak kodlandığı için genişletmesi kolaydır:
- **Yeni Karakter Ekleme**: `Character` sınıfından yeni bir alt sınıf (Örn: `Paladin`) türetilir. `CharacterFactory::createCharacter` metoduna eklenir.
- **Yeni Eşya Tipi**: `Item` sınıfından yeni tür türetilir. `ItemFactory::createItemFromMap` metoduna eklenir.
- **Büyü veya Yetenek (Skill) Sistemi**: Karakterlere `std::vector<Skill>` gibi bir üye eklenerek menüye "Cast Skill" gibi bir seçenek dahil edilebilir.
