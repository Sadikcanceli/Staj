#include "InventoryManager.h"
#include "ItemFactory.h"
#include "Constants.h"
#include <algorithm>

namespace RPG {

ValidationResult InventoryManager::addItem(std::shared_ptr<Item> item) {
    if (!item) return ValidationResult::failure("Gecersiz esya referansi.");
    if (isFull()) return ValidationResult::failure("Envanter dolu.");
    if (containsItem(item->id())) return ValidationResult::failure("Bu esya zaten envanterde.");
    m_items.push_back(std::move(item));
    return ValidationResult::success();
}

ValidationResult InventoryManager::removeItem(const std::string& itemId) {
    auto it = std::find_if(m_items.begin(), m_items.end(),
        [&itemId](const std::shared_ptr<Item>& i) {
            return i && i->id() == itemId;
        });
    if (it == m_items.end())
        return ValidationResult::failure("Esya envanterde bulunamadi.");
    m_items.erase(it);
    return ValidationResult::success();
}

std::shared_ptr<Item> InventoryManager::findItem(const std::string& itemId) const {
    auto it = std::find_if(m_items.begin(), m_items.end(),
        [&itemId](const std::shared_ptr<Item>& i) {
            return i && i->id() == itemId;
        });
    return (it != m_items.end()) ? *it : nullptr;
}

bool InventoryManager::containsItem(const std::string& itemId) const {
    return findItem(itemId) != nullptr;
}

bool InventoryManager::isFull() const {
    return static_cast<int>(m_items.size()) >= Constants::MAX_INVENTORY_SIZE;
}

JsonValue InventoryManager::toJson() const {
    JsonValue::JsonArray arr;
    for (const auto& item : m_items) {
        if (item) arr.push_back(item->toJson());
    }
    return JsonValue(std::move(arr));
}

void InventoryManager::fromJson(const JsonValue& arr) {
    m_items.clear();
    if (!arr.isArray()) return;
    const auto* a = arr.getArray();
    if (!a) return;
    for (const auto& jv : *a) {
        auto item = ItemFactory::instance().createFromJson(jv);
        if (item) m_items.push_back(std::move(item));
    }
}

} // namespace RPG
