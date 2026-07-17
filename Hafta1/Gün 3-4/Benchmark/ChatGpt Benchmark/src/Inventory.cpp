#include "Inventory.h"

#include <algorithm>
#include <utility>

namespace rpg {

bool Inventory::addItem(std::unique_ptr<Item> item)
{
    if (!item || contains(item->id())) {
        return false;
    }
    items_.push_back(std::move(item));
    return true;
}

std::unique_ptr<Item> Inventory::removeItemById(const std::string& itemId)
{
    const auto it = std::find_if(items_.begin(), items_.end(), [&itemId](const auto& item) {
        return item->id() == itemId;
    });
    if (it == items_.end()) {
        return nullptr;
    }

    auto item = std::move(*it);
    items_.erase(it);
    return item;
}

const Item* Inventory::findById(const std::string& itemId) const
{
    const auto it = std::find_if(items_.begin(), items_.end(), [&itemId](const auto& item) {
        return item->id() == itemId;
    });
    return it == items_.end() ? nullptr : it->get();
}

bool Inventory::contains(const std::string& itemId) const
{
    return findById(itemId) != nullptr;
}

bool Inventory::empty() const
{
    return items_.empty();
}

std::size_t Inventory::size() const
{
    return items_.size();
}

const std::vector<std::unique_ptr<Item>>& Inventory::items() const
{
    return items_;
}

json::Value Inventory::toJson() const
{
    json::Value::Array array;
    for (const auto& item : items_) {
        array.push_back(item->toJson());
    }
    return json::Value(std::move(array));
}

bool Inventory::loadFromJson(const json::Value& value, std::string& error)
{
    if (!value.isArray()) {
        error = "Inventory must be an array.";
        return false;
    }

    std::vector<std::unique_ptr<Item>> loaded;
    for (const auto& entry : value.asArray()) {
        auto item = itemFromJson(entry, error);
        if (!item) {
            return false;
        }
        const bool duplicate = std::any_of(loaded.begin(), loaded.end(), [&item](const auto& existing) {
            return existing->id() == item->id();
        });
        if (duplicate) {
            error = "Duplicate item id in inventory: " + item->id();
            return false;
        }
        loaded.push_back(std::move(item));
    }

    items_ = std::move(loaded);
    return true;
}

} // namespace rpg
