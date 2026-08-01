# RPG Character and Inventory Manager

A terminal-based C++17 OOP RPG character and inventory manager.

## Build

On Linux/macOS:

```bash
make
./rpg_manager
```

On Windows with MinGW or MSVC toolchain:

```bash
g++ -std=c++17 src/*.cpp src/models/*.cpp src/managers/*.cpp -Iinclude -o rpg_manager.exe
rpg_manager.exe
```

## Features

- Character creation with Warrior, Mage, Archer
- Level progression and stat growth
- Inventory management and equipment slots
- Save/load to a simple text file
- Clean terminal menu interface
