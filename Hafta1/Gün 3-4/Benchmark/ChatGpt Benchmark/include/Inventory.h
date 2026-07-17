#pragma once

#include "Item.h"
#include "SimpleJson.h"

#include <memory>
#include <string>
#include <vector>

namespace rpg {

class Inventory {
public:
    bool addItem(std::unique_ptr<Item> item);
    std::unique_ptr<Item> removeItemById(const std::string& itemId);
    const Item* findById(const std::string& itemId) const;
    bool contains(const std::string& itemId) const;
    bool empty() const;
    std::size_t size() const;
    const std::vector<std::unique_ptr<Item>>& items() const;

    json::Value toJson() const;
    bool loadFromJson(const json::Value& value, std::string& error);

private:
    std::vector<std::unique_ptr<Item>> items_;
};

} // namespace rpg
