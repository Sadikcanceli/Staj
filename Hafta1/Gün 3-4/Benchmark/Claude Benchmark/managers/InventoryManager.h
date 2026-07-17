#pragma once

#include <QVector>
#include <QJsonArray>
#include <memory>
#include "../items/Item.h"
#include "../../common/ValidationResult.h"

/**
 * @file InventoryManager.h
 * @brief Karakter envanterini yöneten sınıf.
 *
 * SRP: Yalnızca envanter CRUD sorumluluğunu taşır; ekipman mantığı EquipmentSlots'tadır.
 * Eşya sahipliği shared_ptr ile tutulur; aynı item referansı EquipmentSlots'ta da var olabilir.
 */

namespace RPG {

class InventoryManager
{
public:
    InventoryManager() = default;

    // -----------------------------------------------------------------------
    // CRUD
    // -----------------------------------------------------------------------
    [[nodiscard]] ValidationResult addItem(std::shared_ptr<Item> item);
    [[nodiscard]] ValidationResult removeItem(const QString& itemId);

    [[nodiscard]] std::shared_ptr<Item> findItem(const QString& itemId) const;
    [[nodiscard]] bool containsItem(const QString& itemId) const;

    // -----------------------------------------------------------------------
    // Sorgular
    // -----------------------------------------------------------------------
    [[nodiscard]] const QVector<std::shared_ptr<Item>>& items() const { return m_items; }
    [[nodiscard]] int  count() const { return m_items.size(); }
    [[nodiscard]] bool isEmpty() const { return m_items.isEmpty(); }
    [[nodiscard]] bool isFull()  const;

    // -----------------------------------------------------------------------
    // JSON
    // -----------------------------------------------------------------------
    [[nodiscard]] QJsonArray toJson() const;
    void fromJson(const QJsonArray& array);

private:
    QVector<std::shared_ptr<Item>> m_items;
};

} // namespace RPG
