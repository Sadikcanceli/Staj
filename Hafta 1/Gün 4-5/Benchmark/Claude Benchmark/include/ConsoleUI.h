#pragma once
#include <string>

/**
 * @file ConsoleUI.h
 * @brief Terminal tabanlı kullanıcı arayüzü.
 *        Menü döngüsünü ve tüm etkileşimleri yönetir.
 */

namespace RPG {

class Character;

class ConsoleUI {
public:
    ConsoleUI() = default;

    /** Ana menü döngüsünü başlatır; 'Exit' seçilene kadar döner. */
    void run();

private:
    // -----------------------------------------------------------------------
    // Ana menü eylemleri
    // -----------------------------------------------------------------------
    void menuCreateCharacter();
    void menuSelectCharacter();
    void menuViewStats();
    void menuInventory();
    void menuEquipItem();
    void menuUnequipItem();
    void menuUsePotion();
    void menuAddExperience();  // Debug / test
    void menuSave();
    void menuLoad();

    // -----------------------------------------------------------------------
    // Alt menüler
    // -----------------------------------------------------------------------
    void showInventoryList();
    void showEquipmentSlots();

    // -----------------------------------------------------------------------
    // UI yardımcıları
    // -----------------------------------------------------------------------
    void printHeader(const std::string& title) const;
    void printSeparator()                       const;
    void printSuccess(const std::string& msg)  const;
    void printError(const std::string& msg)    const;
    void printInfo(const std::string& msg)     const;
    void printCharacterBrief(Character* ch)    const;

    int  readInt(const std::string& prompt, int min, int max) const;
    std::string readLine(const std::string& prompt)           const;
    void waitForEnter()                                       const;
    void clearScreen()                                        const;

    Character* m_selected = nullptr;  // Seçili karakter (sahiplik manager'da)
};

} // namespace RPG
