#pragma once
#include "Item.h"
#include <vector>
#include <memory>
#include <map>
#include <string>

class Inventory {
public:
    Inventory();

    void addItem(std::shared_ptr<Item> item);
    void removeItem(std::shared_ptr<Item> item);
    const std::vector<std::shared_ptr<Item>>& getItems() const;

    std::vector<std::map<std::string, std::string>> serialize() const;
    void loadFromSerialized(const std::vector<std::map<std::string, std::string>>& dataList);

private:
    std::vector<std::shared_ptr<Item>> m_items;
};
