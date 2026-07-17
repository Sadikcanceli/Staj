#pragma once

#include <vector>
#include <memory>
#include "Item.h"
#include "ValidationResult.h"
#include "JsonValue.h"

/**
 * @file InventoryManager.h
 * @brief Karakter envanterini yöneten sınıf (SRP).
 *        shared_ptr kullanılarak eşya sahipliği ekipman slotlarıyla paylaşılır.
 */

namespace RPG {

class InventoryManager {
public:
    InventoryManager() = default;

    [[nodiscard]] ValidationResult addItem(std::shared_ptr<Item> item);
    [[nodiscard]] ValidationResult removeItem(const std::string& itemId);

    [[nodiscard]] std::shared_ptr<Item> findItem(const std::string& itemId) const;
    [[nodiscard]] bool containsItem(const std::string& itemId) const;

    [[nodiscard]] const std::vector<std::shared_ptr<Item>>& items() const { return m_items; }
    [[nodiscard]] int  count()  const { return static_cast<int>(m_items.size()); }
    [[nodiscard]] bool isEmpty()const { return m_items.empty(); }
    [[nodiscard]] bool isFull() const;

    [[nodiscard]] JsonValue toJson() const;
    void fromJson(const JsonValue& arr);

private:
    std::vector<std::shared_ptr<Item>> m_items;
};

} // namespace RPG
