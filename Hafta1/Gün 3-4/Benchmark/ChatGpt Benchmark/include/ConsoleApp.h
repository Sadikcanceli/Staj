#pragma once

#include "Character.h"

#include <memory>
#include <string>
#include <vector>

namespace rpg {

class ConsoleApp {
public:
    void run();

private:
    void createCharacter();
    void selectCharacter();
    void viewStats() const;
    void viewInventory() const;
    void equipItem();
    void unequipItem();
    void saveCharacter() const;
    void loadCharacter();

    Character* selectedCharacter();
    const Character* selectedCharacter() const;
    bool requireSelection() const;

    static int readInt(const std::string& prompt, int min, int max);
    static std::string readLine(const std::string& prompt);
    static EquipmentSlot readSlot();
    static void printItem(const Item& item, std::size_t index);

    std::vector<std::unique_ptr<Character>> characters_;
    int selectedIndex_ = -1;
};

} // namespace rpg
