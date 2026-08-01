#pragma once

/**
 * @file Constants.h
 * @brief Tüm magic number'lar anlamlı sabitler olarak tanımlanmıştır.
 */

namespace RPG::Constants {

// Level sistemi
constexpr int    BASE_EXP_REQUIRED    = 100;
constexpr double EXP_GROWTH_FACTOR    = 1.5;
constexpr int    MAX_LEVEL            = 100;

// Envanter
constexpr int    MAX_INVENTORY_SIZE   = 50;

// Başlangıç altını / level / exp
constexpr int    STARTING_GOLD        = 100;
constexpr int    STARTING_LEVEL       = 1;
constexpr int    STARTING_EXP         = 0;

// Warrior başlangıç
constexpr int WARRIOR_INIT_HP           = 120;
constexpr int WARRIOR_INIT_MAX_HP       = 120;
constexpr int WARRIOR_INIT_MANA         = 30;
constexpr int WARRIOR_INIT_MAX_MANA     = 30;
constexpr int WARRIOR_INIT_STRENGTH     = 15;
constexpr int WARRIOR_INIT_DEXTERITY    = 8;
constexpr int WARRIOR_INIT_INTELLIGENCE = 5;
constexpr int WARRIOR_INIT_DEFENSE      = 10;

// Mage başlangıç
constexpr int MAGE_INIT_HP              = 60;
constexpr int MAGE_INIT_MAX_HP          = 60;
constexpr int MAGE_INIT_MANA            = 150;
constexpr int MAGE_INIT_MAX_MANA        = 150;
constexpr int MAGE_INIT_STRENGTH        = 5;
constexpr int MAGE_INIT_DEXTERITY       = 7;
constexpr int MAGE_INIT_INTELLIGENCE    = 20;
constexpr int MAGE_INIT_DEFENSE         = 4;

// Archer başlangıç
constexpr int ARCHER_INIT_HP            = 85;
constexpr int ARCHER_INIT_MAX_HP        = 85;
constexpr int ARCHER_INIT_MANA          = 60;
constexpr int ARCHER_INIT_MAX_MANA      = 60;
constexpr int ARCHER_INIT_STRENGTH      = 10;
constexpr int ARCHER_INIT_DEXTERITY     = 18;
constexpr int ARCHER_INIT_INTELLIGENCE  = 8;
constexpr int ARCHER_INIT_DEFENSE       = 6;

// Level-up artışları
constexpr int WARRIOR_LEVEL_HP          = 20;
constexpr int WARRIOR_LEVEL_STRENGTH    = 5;
constexpr int WARRIOR_LEVEL_DEFENSE     = 3;

constexpr int MAGE_LEVEL_MANA           = 25;
constexpr int MAGE_LEVEL_INTELLIGENCE   = 6;
constexpr int MAGE_LEVEL_HP             = 5;

constexpr int ARCHER_LEVEL_DEXTERITY    = 5;
constexpr int ARCHER_LEVEL_STRENGTH     = 2;
constexpr int ARCHER_LEVEL_HP           = 10;

// JSON
constexpr const char* JSON_VERSION      = "1.0";
constexpr const char* DATA_DIR          = "data/";

} // namespace RPG::Constants
