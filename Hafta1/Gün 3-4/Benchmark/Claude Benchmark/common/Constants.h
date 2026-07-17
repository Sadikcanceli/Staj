#pragma once

/**
 * @file Constants.h
 * @brief Proje genelindeki sabit değerler.
 *
 * Magic number kullanımını ortadan kaldırmak için tüm literal sayılar
 * burada anlamlı isimlerle tanımlanmıştır.
 */

namespace RPG::Constants {

// ---------------------------------------------------------------------------
// Level sistemi
// ---------------------------------------------------------------------------
constexpr int   BASE_EXP_REQUIRED        = 100;   ///< Level 1 → 2 için gereken EXP
constexpr double EXP_GROWTH_FACTOR       = 1.5;   ///< Her level için EXP çarpanı
constexpr int   MAX_LEVEL                = 100;

// ---------------------------------------------------------------------------
// Inventory
// ---------------------------------------------------------------------------
constexpr int MAX_INVENTORY_SIZE         = 50;

// ---------------------------------------------------------------------------
// Rarity renkleri (hex)
// ---------------------------------------------------------------------------
constexpr const char* COLOR_COMMON       = "#9d9d9d";
constexpr const char* COLOR_UNCOMMON     = "#1eff00";
constexpr const char* COLOR_RARE        = "#0070dd";
constexpr const char* COLOR_EPIC        = "#a335ee";
constexpr const char* COLOR_LEGENDARY   = "#ff8000";

// ---------------------------------------------------------------------------
// Başlangıç statsları — Warrior
// ---------------------------------------------------------------------------
constexpr int WARRIOR_INIT_HP           = 120;
constexpr int WARRIOR_INIT_MAX_HP       = 120;
constexpr int WARRIOR_INIT_MANA         = 30;
constexpr int WARRIOR_INIT_MAX_MANA     = 30;
constexpr int WARRIOR_INIT_STRENGTH     = 15;
constexpr int WARRIOR_INIT_DEXTERITY    = 8;
constexpr int WARRIOR_INIT_INTELLIGENCE = 5;
constexpr int WARRIOR_INIT_DEFENSE      = 10;

// ---------------------------------------------------------------------------
// Başlangıç statsları — Mage
// ---------------------------------------------------------------------------
constexpr int MAGE_INIT_HP              = 60;
constexpr int MAGE_INIT_MAX_HP          = 60;
constexpr int MAGE_INIT_MANA            = 150;
constexpr int MAGE_INIT_MAX_MANA        = 150;
constexpr int MAGE_INIT_STRENGTH        = 5;
constexpr int MAGE_INIT_DEXTERITY       = 7;
constexpr int MAGE_INIT_INTELLIGENCE    = 20;
constexpr int MAGE_INIT_DEFENSE         = 4;

// ---------------------------------------------------------------------------
// Başlangıç statsları — Archer
// ---------------------------------------------------------------------------
constexpr int ARCHER_INIT_HP            = 85;
constexpr int ARCHER_INIT_MAX_HP        = 85;
constexpr int ARCHER_INIT_MANA          = 60;
constexpr int ARCHER_INIT_MAX_MANA      = 60;
constexpr int ARCHER_INIT_STRENGTH      = 10;
constexpr int ARCHER_INIT_DEXTERITY     = 18;
constexpr int ARCHER_INIT_INTELLIGENCE  = 8;
constexpr int ARCHER_INIT_DEFENSE       = 6;

// ---------------------------------------------------------------------------
// Level atlandığında stat artışları — Warrior
// ---------------------------------------------------------------------------
constexpr int WARRIOR_LEVEL_HP          = 20;
constexpr int WARRIOR_LEVEL_STRENGTH    = 5;
constexpr int WARRIOR_LEVEL_DEFENSE     = 3;

// ---------------------------------------------------------------------------
// Level atlandığında stat artışları — Mage
// ---------------------------------------------------------------------------
constexpr int MAGE_LEVEL_MANA           = 25;
constexpr int MAGE_LEVEL_INTELLIGENCE   = 6;
constexpr int MAGE_LEVEL_HP             = 5;

// ---------------------------------------------------------------------------
// Level atlandığında stat artışları — Archer
// ---------------------------------------------------------------------------
constexpr int ARCHER_LEVEL_DEXTERITY    = 5;
constexpr int ARCHER_LEVEL_STRENGTH     = 2;
constexpr int ARCHER_LEVEL_HP           = 10;

// ---------------------------------------------------------------------------
// Başlangıç altını
// ---------------------------------------------------------------------------
constexpr int STARTING_GOLD             = 100;
constexpr int STARTING_LEVEL            = 1;
constexpr int STARTING_EXP              = 0;

// ---------------------------------------------------------------------------
// JSON
// ---------------------------------------------------------------------------
constexpr const char* JSON_VERSION      = "1.0";
constexpr const char* JSON_FILE_EXT     = ".json";

} // namespace RPG::Constants
