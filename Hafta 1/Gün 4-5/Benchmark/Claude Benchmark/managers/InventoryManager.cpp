#include "InventoryManager.h"
#include "../factories/ItemFactory.h"
#include "../../common/Constants.h"
#include <QJsonArray>
#include <algorithm>

namespace RPG {

ValidationResult InventoryManager::addItem(std::shared_ptr<Item> item)
{
    if (!item) {
        return ValidationResult::failure(QStringLiteral("Geçersiz eşya referansı."));
    }
    if (isFull()) {
        return ValidationResult::failure(QStringLiteral("Envanter dolu."));
    }
    if (containsItem(item->id())) {
        return ValidationResult::failure(QStringLiteral("Bu eşya zaten envanterde mevcut."));
    }

    m_items.append(std::move(item));
    return ValidationResult::success();
}

ValidationResult InventoryManager::removeItem(const QString& itemId)
{
    const auto it = std::find_if(m_items.begin(), m_items.end(),
        [&itemId](const std::shared_ptr<Item>& item) {
            return item && item->id() == itemId;
        });

    if (it == m_items.end()) {
        return ValidationResult::failure(QStringLiteral("Eşya envanterde bulunamadı."));
    }

    m_items.erase(it);
    return ValidationResult::success();
}

std::shared_ptr<Item> InventoryManager::findItem(const QString& itemId) const
{
    const auto it = std::find_if(m_items.begin(), m_items.end(),
        [&itemId](const std::shared_ptr<Item>& item) {
            return item && item->id() == itemId;
        });

    return (it != m_items.end()) ? *it : nullptr;
}

bool InventoryManager::containsItem(const QString& itemId) const
{
    return findItem(itemId) != nullptr;
}

bool InventoryManager::isFull() const
{
    return m_items.size() >= Constants::MAX_INVENTORY_SIZE;
}

QJsonArray InventoryManager::toJson() const
{
    QJsonArray array;
    for (const auto& item : m_items) {
        if (item) {
            array.append(item->toJson());
        }
    }
    return array;
}

void InventoryManager::fromJson(const QJsonArray& array)
{
    m_items.clear();
    for (const auto& val : array) {
        if (!val.isObject()) continue;
        auto item = ItemFactory::instance().createFromJson(val.toObject());
        if (item) {
            m_items.append(std::move(item));
        }
    }
}

} // namespace RPG
