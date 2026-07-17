#include "ConsoleUI.h"
#include "Character.h"
#include "CharacterManager.h"
#include "SaveManager.h"
#include "ItemFactory.h"
#include "InventoryManager.h"
#include "EquipmentSlots.h"
#include "Potion.h"
#include "Enums.h"
#include "Constants.h"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <limits>
#include <vector>
#include <string>
#include <algorithm>
#include <utility>

namespace RPG {

// ============================================================================
// run()
// ============================================================================

void ConsoleUI::run() {
    clearScreen();
    std::cout << ANSI_BOLD << ANSI_CYAN
              << "==========================================\n"
              << "    RPG CHARACTER MANAGER  v1.0\n"
              << "   Pure C++17 | OOP | SOLID\n"
              << "==========================================\n"
              << ANSI_RESET << '\n';

    bool running = true;
    while (running) {
        printSeparator();
        if (m_selected) {
            std::cout << ANSI_GREEN << "  Aktif: " << ANSI_BOLD
                      << m_selected->name() << ANSI_RESET
                      << " (" << toString(m_selected->characterClass())
                      << " | Lv." << m_selected->level() << ")\n";
        } else {
            std::cout << ANSI_YELLOW << "  [Karakter secilmedi]\n" << ANSI_RESET;
        }
        printSeparator();

        std::cout << "\n  ANA MENU\n"
                  << "  --------\n"
                  << "   1. Karakter Olustur\n"
                  << "   2. Karakter Sec\n"
                  << "   3. Statslar\n"
                  << "   4. Envanter\n"
                  << "   5. Esya Kusan\n"
                  << "   6. Esya Cikar\n"
                  << "   7. Iksir Kullan\n"
                  << "   8. EXP Kazan (test)\n"
                  << "   9. Kaydet\n"
                  << "  10. Yukle\n"
                  << "  11. Cikis\n\n";

        const int choice = readInt("Secim", 1, 11);

        switch (choice) {
        case  1: menuCreateCharacter(); break;
        case  2: menuSelectCharacter(); break;
        case  3: menuViewStats();       break;
        case  4: menuInventory();       break;
        case  5: menuEquipItem();       break;
        case  6: menuUnequipItem();     break;
        case  7: menuUsePotion();       break;
        case  8: menuAddExperience();   break;
        case  9: menuSave();            break;
        case 10: menuLoad();            break;
        case 11: running = false;       break;
        }
    }

    std::cout << ANSI_CYAN << "\nGule gule! RPG Manager kapatildi.\n" << ANSI_RESET;
}

// ============================================================================
// Ana menü eylemleri
// ============================================================================

void ConsoleUI::menuCreateCharacter() {
    printHeader("YENİ KARAKTER OLUSTUR");

    const std::string name = readLine("Karakter adi");
    if (name.empty()) { printError("Ad bos olamaz."); return; }

    std::cout << "  Sinif secin:\n"
              << "   1. Warrior  (Yuksek HP/Defense)\n"
              << "   2. Mage     (Yuksek Mana/INT)\n"
              << "   3. Archer   (Yuksek Dexterity)\n";

    const int cls = readInt("Sinif", 1, 3);
    CharacterClass charClass = CharacterClass::Warrior;
    if (cls == 2) charClass = CharacterClass::Mage;
    if (cls == 3) charClass = CharacterClass::Archer;

    Character* ch = CharacterManager::instance().createCharacter(name, charClass);
    if (!ch) { printError("Karakter olusturulamadi."); return; }

    // Demo envanter
    InventoryManager& inv  = ch->inventory();
    ItemFactory&      fact = ItemFactory::instance();
    inv.addItem(fact.createSteelSword());
    inv.addItem(fact.createLeatherArmor());
    inv.addItem(fact.createHealthPotion());
    inv.addItem(fact.createManaPotion());
    inv.addItem(fact.createAgilityRing());
    inv.addItem(fact.createIronHelmet());

    m_selected = ch;
    printSuccess("'" + name + "' olusturuldu ve secildi! (6 demo esya eklendi)");
    waitForEnter();
}

void ConsoleUI::menuSelectCharacter() {
    printHeader("KARAKTER SEC");
    std::vector<Character*> chars = CharacterManager::instance().allCharacters();
    if (chars.empty()) {
        printError("Hicbir karakter yok. Once olusturun.");
        waitForEnter();
        return;
    }

    for (int i = 0; i < static_cast<int>(chars.size()); ++i) {
        std::cout << "  " << (i + 1) << ". ";
        printCharacterBrief(chars[static_cast<size_t>(i)]);
    }

    const int idx = readInt("Secim", 1, static_cast<int>(chars.size()));
    m_selected = chars[static_cast<size_t>(idx - 1)];
    printSuccess("'" + m_selected->name() + "' secildi.");
    waitForEnter();
}

void ConsoleUI::menuViewStats() {
    if (!m_selected) { printError("Once karakter secin."); waitForEnter(); return; }
    printHeader("KARAKTER STATSLAR");

    const Character& c = *m_selected;
    const int barLen = 20;
    auto bar = [barLen](int val, int max) -> std::string {
        if (max <= 0) return std::string(barLen, '-');
        int filled = static_cast<int>((static_cast<double>(val) / max) * barLen);
        filled = std::min(filled, barLen);
        return std::string(filled, '#') + std::string(barLen - filled, '-');
    };

    std::cout << '\n'
              << "  " << ANSI_BOLD << c.name() << ANSI_RESET << "  |  "
              << toString(c.characterClass()) << "  |  "
              << ANSI_YELLOW << "Lv." << c.level() << ANSI_RESET << "  |  "
              << ANSI_YELLOW << c.gold() << " Gold" << ANSI_RESET << "\n\n";

    const int expToNext = c.expToNextLevel();
    std::cout << "  HP   [" << ANSI_RED    << bar(c.hp(),   c.maxHp())   << ANSI_RESET << "] "
              << c.hp() << "/" << c.maxHp() << "\n";
    std::cout << "  Mana [" << ANSI_CYAN   << bar(c.mana(), c.maxMana()) << ANSI_RESET << "] "
              << c.mana() << "/" << c.maxMana() << "\n";
    std::cout << "  EXP  [" << ANSI_YELLOW << bar(c.experience(), c.experience() + expToNext)
              << ANSI_RESET << "] Sonraki level: " << expToNext << " EXP\n\n";

    auto statRow = [](const std::string& sname, int val) {
        std::cout << "  " << std::left << std::setw(16) << sname
                  << ANSI_BOLD << val << ANSI_RESET << "\n";
    };

    std::cout << "  -- Temel Ozellikler --\n";
    statRow("Strength",     c.strength());
    statRow("Dexterity",    c.dexterity());
    statRow("Intelligence", c.intelligence());
    statRow("Defense",      c.defense());

    std::cout << "\n  -- Takili Ekipmanlar --\n";
    std::vector<std::pair<EquipmentSlot, std::shared_ptr<Item>>> equipped = c.equipment().allEquipped();
    if (equipped.empty()) {
        std::cout << "  (hic ekipman takili degil)\n";
    } else {
        for (size_t i = 0; i < equipped.size(); ++i) {
            EquipmentSlot       sl  = equipped[i].first;
            std::shared_ptr<Item> it = equipped[i].second;
            std::cout << "  " << std::left << std::setw(10) << toString(sl) << " : "
                      << rarityColor(it->rarity()) << it->name() << ANSI_RESET
                      << " [" << toString(it->rarity()) << "]\n";
        }
    }

    waitForEnter();
}

void ConsoleUI::menuInventory() {
    if (!m_selected) { printError("Once karakter secin."); waitForEnter(); return; }
    printHeader("ENVANTER");
    showInventoryList();
    waitForEnter();
}

void ConsoleUI::menuEquipItem() {
    if (!m_selected) { printError("Once karakter secin."); waitForEnter(); return; }
    printHeader("ESYA KUSAN");
    showInventoryList();

    const std::vector<std::shared_ptr<Item>>& items = m_selected->inventory().items();
    if (items.empty()) { printError("Envanter bos."); waitForEnter(); return; }

    const int idx = readInt("Kusmak istediginiz esya numarasi (0=iptal)", 0,
                             static_cast<int>(items.size()));
    if (idx == 0) return;

    const std::shared_ptr<Item>& item = items[static_cast<size_t>(idx - 1)];
    if (!item) return;

    EquipmentSlot slot = item->getSlotType();
    if (slot == EquipmentSlot::None) {
        printError("Bu esya bir slota takilamaz.");
        waitForEnter();
        return;
    }

    if (slot == EquipmentSlot::Ring1) {
        std::cout << "  Hangi yuzuk slotuna takayim?\n"
                  << "   1. Ring1\n"
                  << "   2. Ring2\n";
        const int ringChoice = readInt("Secim", 1, 2);
        slot = (ringChoice == 2) ? EquipmentSlot::Ring2 : EquipmentSlot::Ring1;
    }

    ValidationResult result = m_selected->equipItem(item->id(), slot);
    if (result.isValid())
        printSuccess("'" + item->name() + "' " + toString(slot) + " slotuna takildi!");
    else
        printError(result.firstError());

    waitForEnter();
}

void ConsoleUI::menuUnequipItem() {
    if (!m_selected) { printError("Once karakter secin."); waitForEnter(); return; }
    printHeader("ESYA CIKAR");
    showEquipmentSlots();

    std::vector<std::pair<EquipmentSlot, std::shared_ptr<Item>>> equipped =
        m_selected->equipment().allEquipped();
    if (equipped.empty()) { printError("Hic esya takili degil."); waitForEnter(); return; }

    const int idx = readInt("Cikarmak istediginiz slot numarasi (0=iptal)", 0,
                             static_cast<int>(equipped.size()));
    if (idx == 0) return;

    EquipmentSlot         slot     = equipped[static_cast<size_t>(idx - 1)].first;
    std::shared_ptr<Item> itemPtr  = equipped[static_cast<size_t>(idx - 1)].second;
    const std::string     itemName = itemPtr ? itemPtr->name() : "?";

    ValidationResult result = m_selected->unequipItem(slot);
    if (result.isValid())
        printSuccess("'" + itemName + "' cikarildi.");
    else
        printError(result.firstError());

    waitForEnter();
}

void ConsoleUI::menuUsePotion() {
    if (!m_selected) { printError("Once karakter secin."); waitForEnter(); return; }
    printHeader("IKSIR KULLAN");

    const std::vector<std::shared_ptr<Item>>& items = m_selected->inventory().items();
    std::vector<std::shared_ptr<Item>> potions;
    for (size_t i = 0; i < items.size(); ++i) {
        if (items[i] && items[i]->itemType() == ItemType::Potion)
            potions.push_back(items[i]);
    }

    if (potions.empty()) { printError("Envanterde iksir yok."); waitForEnter(); return; }

    std::cout << "\n  Iksirlerin:\n";
    for (int i = 0; i < static_cast<int>(potions.size()); ++i) {
        const std::shared_ptr<Item>& it = potions[static_cast<size_t>(i)];
        Potion* p = dynamic_cast<Potion*>(it.get());
        std::cout << "  " << (i + 1) << ". " << it->name();
        if (p) std::cout << " (HP+" << p->healAmount() << " / Mana+" << p->manaRestore() << ")";
        std::cout << "\n";
    }

    const int idx = readInt("Iksir numarasi (0=iptal)", 0, static_cast<int>(potions.size()));
    if (idx == 0) return;

    std::shared_ptr<Item> chosen = potions[static_cast<size_t>(idx - 1)];
    Potion* potion = dynamic_cast<Potion*>(chosen.get());
    if (!potion) return;

    if (!potion->use(*m_selected)) {
        printError("HP ve Mana zaten dolu.");
    } else {
        m_selected->inventory().removeItem(chosen->id());
        printSuccess("'" + chosen->name() + "' kullanildi! HP/Mana yenilendi.");
    }
    waitForEnter();
}

void ConsoleUI::menuAddExperience() {
    if (!m_selected) { printError("Once karakter secin."); waitForEnter(); return; }
    printHeader("EXP KAZAN");

    const int amount = readInt("Kazanilacak EXP miktari (1-10000)", 1, 10000);
    const int oldLevel = m_selected->level();
    const bool leveled = m_selected->gainExperience(amount);

    std::cout << "\n  " << amount << " EXP kazanildi!\n";
    std::cout << "  Toplam EXP: " << m_selected->experience() << "\n";

    if (leveled) {
        std::cout << ANSI_YELLOW << ANSI_BOLD
                  << "\n  *** LEVEL ATLADI! "
                  << oldLevel << " --> " << m_selected->level() << " ***\n"
                  << ANSI_RESET;
    }
    waitForEnter();
}

void ConsoleUI::menuSave() {
    if (!m_selected) { printError("Once karakter secin."); waitForEnter(); return; }
    printHeader("KAYDET");

    SaveManager sm;
    const std::string dir  = SaveManager::defaultSaveDirectory();
    const std::string file = dir + m_selected->name() + ".json";
    std::cout << "  Kayit dosyasi: " << file << "\n";

    ValidationResult result = sm.saveCharacter(*m_selected, file);
    if (result.isValid())
        printSuccess("'" + m_selected->name() + "' basariyla kaydedildi.");
    else
        printError(result.firstError());

    waitForEnter();
}

void ConsoleUI::menuLoad() {
    printHeader("YUKLE");

    SaveManager sm;
    const std::string dir   = SaveManager::defaultSaveDirectory();
    std::vector<std::string> files = sm.listSaveFiles(dir);

    if (files.empty()) {
        printError("'" + dir + "' dizininde kayit dosyasi bulunamadi.");
        waitForEnter();
        return;
    }

    std::cout << "\n  Kayit dosyalari:\n";
    for (int i = 0; i < static_cast<int>(files.size()); ++i)
        std::cout << "  " << (i + 1) << ". " << files[static_cast<size_t>(i)] << "\n";

    const int idx = readInt("Dosya numarasi (0=iptal)", 0, static_cast<int>(files.size()));
    if (idx == 0) return;

    ValidationResult result = ValidationResult::success();
    std::unique_ptr<Character> ch = sm.loadCharacter(files[static_cast<size_t>(idx - 1)], result);

    if (!ch || result.isInvalid()) {
        printError("Yukleme hatasi: " + result.firstError());
        waitForEnter();
        return;
    }

    Character* raw = ch.get();
    if (!CharacterManager::instance().addCharacter(std::move(ch))) {
        printError("Bu karakter zaten yuklu (duplicate ID).");
        waitForEnter();
        return;
    }

    m_selected = raw;
    printSuccess("'" + m_selected->name() + "' yuklendi ve secildi.");
    waitForEnter();
}

// ============================================================================
// Alt menüler
// ============================================================================

void ConsoleUI::showInventoryList() {
    const std::vector<std::shared_ptr<Item>>& items = m_selected->inventory().items();
    std::cout << "\n  Envanter (" << items.size() << "/"
              << Constants::MAX_INVENTORY_SIZE << "):\n";

    if (items.empty()) { std::cout << "  (bos)\n"; return; }

    std::cout << "  " << std::left
              << std::setw(3)  << "#"
              << std::setw(22) << "Isim"
              << std::setw(10) << "Tur"
              << std::setw(12) << "Nadirlik"
              << std::setw(8)  << "Agirlik"
              << "Deger\n";
    std::cout << "  " << std::string(65, '-') << "\n";

    for (int i = 0; i < static_cast<int>(items.size()); ++i) {
        const std::shared_ptr<Item>& item = items[static_cast<size_t>(i)];
        if (!item) continue;
        const bool equipped = m_selected->equipment().isItemEquipped(item->id());
        std::cout << "  " << std::setw(3) << (i + 1);
        std::cout << rarityColor(item->rarity())
                  << std::setw(22) << (item->name() + (equipped ? "*" : ""))
                  << ANSI_RESET;
        std::cout << std::setw(10) << toString(item->itemType())
                  << std::setw(12) << toString(item->rarity())
                  << std::setw(8)  << item->weight()
                  << item->value() << " G\n";
    }
    std::cout << "  (* = takili)\n";
}

void ConsoleUI::showEquipmentSlots() {
    std::vector<std::pair<EquipmentSlot, std::shared_ptr<Item>>> equipped =
        m_selected->equipment().allEquipped();
    std::cout << "\n  Takili Ekipmanlar:\n";
    if (equipped.empty()) { std::cout << "  (hic esya takili degil)\n"; return; }
    for (int i = 0; i < static_cast<int>(equipped.size()); ++i) {
        EquipmentSlot         sl  = equipped[static_cast<size_t>(i)].first;
        std::shared_ptr<Item> it  = equipped[static_cast<size_t>(i)].second;
        std::cout << "  " << std::setw(3) << (i + 1) << ". "
                  << std::setw(10) << toString(sl) << " : "
                  << rarityColor(it->rarity()) << it->name() << ANSI_RESET
                  << " [" << toString(it->rarity()) << "]\n";
    }
}

// ============================================================================
// UI yardımcıları
// ============================================================================

void ConsoleUI::printHeader(const std::string& title) const {
    std::cout << '\n' << ANSI_BOLD << ANSI_CYAN
              << "  === " << title << " ===\n"
              << ANSI_RESET;
}

void ConsoleUI::printSeparator() const {
    std::cout << "  " << std::string(40, '-') << "\n";
}

void ConsoleUI::printSuccess(const std::string& msg) const {
    std::cout << ANSI_GREEN << "  [OK] " << msg << ANSI_RESET << "\n";
}

void ConsoleUI::printError(const std::string& msg) const {
    std::cout << ANSI_RED << "  [HATA] " << msg << ANSI_RESET << "\n";
}

void ConsoleUI::printInfo(const std::string& msg) const {
    std::cout << ANSI_YELLOW << "  [!] " << msg << ANSI_RESET << "\n";
}

void ConsoleUI::printCharacterBrief(Character* ch) const {
    if (!ch) return;
    std::cout << ch->name()
              << " [" << toString(ch->characterClass()) << "]"
              << " Lv." << ch->level()
              << " | HP:" << ch->hp() << "/" << ch->maxHp()
              << " | Gold:" << ch->gold() << "\n";
}

int ConsoleUI::readInt(const std::string& prompt, int minVal, int maxVal) const {
    int value;
    while (true) {
        std::cout << "  " << prompt << " (" << minVal << "-" << maxVal << "): ";
        if (std::cin >> value && value >= minVal && value <= maxVal) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << ANSI_RED << "  Gecersiz giris. Lutfen " << minVal
                  << "-" << maxVal << " arasinda bir deger girin.\n" << ANSI_RESET;
    }
}

std::string ConsoleUI::readLine(const std::string& prompt) const {
    std::cout << "  " << prompt << ": ";
    std::string line;
    std::getline(std::cin, line);
    const std::string::size_type begin = line.find_first_not_of(" \t");
    const std::string::size_type end   = line.find_last_not_of(" \t");
    return (begin == std::string::npos) ? std::string{} : line.substr(begin, end - begin + 1);
}

void ConsoleUI::waitForEnter() const {
    std::cout << "\n  Devam etmek icin Enter'a basin...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void ConsoleUI::clearScreen() const {
#if defined(_WIN32)
    std::system("cls");
#else
    std::system("clear");
#endif
}

} // namespace RPG
