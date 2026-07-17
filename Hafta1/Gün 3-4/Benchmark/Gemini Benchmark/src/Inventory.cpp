#include "Inventory.h"
#include "ItemFactory.h"
#include <algorithm>

Inventory::Inventory() {
}

void Inventory::addItem(std::shared_ptr<Item> item) {
    if (item) {
        m_items.push_back(item);
    }
}

void Inventory::removeItem(std::shared_ptr<Item> item) {
    auto it = std::find(m_items.begin(), m_items.end(), item);
    if (it != m_items.end()) {
        m_items.erase(it);
    }
}

const std::vector<std::shared_ptr<Item>>& Inventory::getItems() const {
    return m_items;
}

std::vector<std::map<std::string, std::string>> Inventory::serialize() const {
    std::vector<std::map<std::string, std::string>> array;
    for (const auto& item : m_items) {
        array.push_back(item->serialize());
    }
    return array;
}

void Inventory::loadFromSerialized(const std::vector<std::map<std::string, std::string>>& dataList) {
    m_items.clear();
    for (const auto& dataMap : dataList) {
        auto item = ItemFactory::createItemFromMap(dataMap);
        if (item) {
            m_items.push_back(item);
        }
    }
}
