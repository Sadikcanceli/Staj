#include "ConsoleUI.h"

/**
 * @file main.cpp
 * @brief Giriş noktası. Yalnızca ConsoleUI'yi başlatır.
 *        Tüm iş mantığı ayrı katmanlarda (SRP, DIP).
 */

int main() {
    RPG::ConsoleUI ui;
    ui.run();
    return 0;
}
