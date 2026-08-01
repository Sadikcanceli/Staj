#pragma once

#include <memory>
#include <string>

#include "models/Character.h"
#include "models/Item.h"
#include "managers/InventoryManager.h"

class SaveManager
{
public:
    bool saveCharacter(const Character& character, const InventoryManager& inventory, const std::string& path) const;
    bool loadCharacter(const std::string& path, std::unique_ptr<Character>& character, std::unique_ptr<InventoryManager>& inventory) const;
};
