#pragma once

#include <string>
#include <memory>
#include "Enums.h"
#include "JsonValue.h"

/**
 * @file Item.h
 * @brief Tüm eşya tiplerinin türediği soyut temel sınıf (pure C++17, Qt yok).
 *
 * OCP: Yeni eşya tipi eklemek için Item'ı extend etmek yeterlidir.
 * LSP: Tüm alt sınıflar Item* olarak kullanılabilir.
 */

namespace RPG {

class Character; // forward declare

class Item {
public:
    explicit Item(ItemType type);
    virtual ~Item() = default;

    Item(const Item&)            = default;
    Item& operator=(const Item&) = default;
    Item(Item&&)                 = default;
    Item& operator=(Item&&)      = default;

    // -----------------------------------------------------------------------
    // Saf sanal — her alt sınıf implement etmek zorunda
    // -----------------------------------------------------------------------
    virtual void applyBonus(Character& ch)  const = 0;
    virtual void removeBonus(Character& ch) const = 0;
    [[nodiscard]] virtual EquipmentSlot getSlotType() const = 0;
    [[nodiscard]] virtual JsonValue toJson()           const;
    virtual void fromJson(const JsonValue& jv);

    // -----------------------------------------------------------------------
    // Ortak getter/setter
    // -----------------------------------------------------------------------
    [[nodiscard]] const std::string& id()          const { return m_id; }
    [[nodiscard]] const std::string& name()        const { return m_name; }
    [[nodiscard]] const std::string& description() const { return m_description; }
    [[nodiscard]] double  weight()       const { return m_weight; }
    [[nodiscard]] int     value()        const { return m_value; }
    [[nodiscard]] int     requiredLevel()const { return m_requiredLevel; }
    [[nodiscard]] Rarity  rarity()       const { return m_rarity; }
    [[nodiscard]] ItemType itemType()    const { return m_itemType; }

    void setId(const std::string& id)                { m_id = id; }
    void setName(const std::string& n)               { m_name = n; }
    void setDescription(const std::string& d)        { m_description = d; }
    void setWeight(double w)                         { m_weight = w; }
    void setValue(int v)                             { m_value = v; }
    void setRequiredLevel(int lv)                    { m_requiredLevel = lv; }
    void setRarity(Rarity r)                         { m_rarity = r; }

protected:
    void baseToJson(JsonValue& obj) const;
    void baseFromJson(const JsonValue& jv);

private:
    ItemType    m_itemType;
    std::string m_id;
    std::string m_name;
    std::string m_description;
    double      m_weight        = 0.0;
    int         m_value         = 0;
    int         m_requiredLevel = 1;
    Rarity      m_rarity        = Rarity::Common;
};

} // namespace RPG
