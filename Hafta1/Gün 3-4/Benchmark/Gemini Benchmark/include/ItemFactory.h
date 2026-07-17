#pragma once
#include "Item.h"
#include <memory>
#include <map>
#include <string>

class ItemFactory {
public:
    static std::shared_ptr<Item> createItemFromMap(const std::map<std::string, std::string>& data);
};
