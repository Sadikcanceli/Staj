#include "ConsoleApp.h"

#include <exception>
#include <iostream>

int main()
{
    try {
        rpg::ConsoleApp app;
        app.run();
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "Fatal error: " << ex.what() << '\n';
        return 1;
    }
}
