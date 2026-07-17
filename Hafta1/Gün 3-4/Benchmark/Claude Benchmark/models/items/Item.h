#pragma once

#include <QString>
#include <QJsonObject>
#include "../../common/Enums.h"

/**
 * @file Item.h
 * @brief Tüm eşya tiplerinin türediği soyut temel sınıf.
 *
 * Open/Closed Principle: Yeni bir eşya tipi eklemek için Item'ı extend etmek yeterlidir;
 * mevcut kod değişmez.
 *
 * Interface Segregation: applyBonus / removeBonus / use fonksiyonları alt sınıflarda
 * anlamsızsa no-op olarak bırakılabilir.
 */

namespace RPG {

// İleriye dönük bildirim
class Character;

class Item
{
public:
    explicit Item(ItemType type);
    virtual ~Item() = default;

    // Copy/move — value semantic uyumu için
    Item(const Item&)            = default;
    Item& operator=(const Item&) = default;
    Item(Item&&)                 = default;
    Item& operator=(Item&&)      = default;

    // -----------------------------------------------------------------------
    // Saf sanal — her alt sınıf implement etmek zorunda
    // -----------------------------------------------------------------------

    /** Karakter bu eşyayı kuşandığında stat bonuslarını uygular. */
    virtual void applyBonus(Character& character) const = 0;

    /** Eşya çıkarıldığında bonusları geri alır. */
    virtual void removeBonus(Character& character) const = 0;

    /**
     * @brief Bu eşyanın takılabileceği ekipman slotunu döndürür.
     *        Envanterde tutulabilen ama slot'a takılamayan eşyalar (Potion) None döndürür.
     */
    [[nodiscard]] virtual EquipmentSlot getSlotType() const = 0;

    /** @brief JSON'a serileştirir. Alt sınıflar üst sınıf nesnesini çağırarak genişletir. */
    [[nodiscard]] virtual QJsonObject toJson() const;

    /** @brief JSON'dan veri yükler. */
    virtual void fromJson(const QJsonObject& json);

    // -----------------------------------------------------------------------
    // Ortak getter/setter'lar
    // -----------------------------------------------------------------------
    [[nodiscard]] QString   id()           const { return m_id; }
    [[nodiscard]] QString   name()         const { return m_name; }
    [[nodiscard]] QString   description()  const { return m_description; }
    [[nodiscard]] double    weight()       const { return m_weight; }
    [[nodiscard]] int       value()        const { return m_value; }
    [[nodiscard]] int       requiredLevel()const { return m_requiredLevel; }
    [[nodiscard]] Rarity    rarity()       const { return m_rarity; }
    [[nodiscard]] ItemType  itemType()     const { return m_itemType; }

    void setId(const QString& id)                  { m_id = id; }
    void setName(const QString& name)              { m_name = name; }
    void setDescription(const QString& desc)       { m_description = desc; }
    void setWeight(double weight)                  { m_weight = weight; }
    void setValue(int value)                       { m_value = value; }
    void setRequiredLevel(int level)               { m_requiredLevel = level; }
    void setRarity(Rarity rarity)                  { m_rarity = rarity; }

protected:
    /** @brief Ortak alanları JSON'a yazar. Alt sınıflar bunu çağırır. */
    void baseToJson(QJsonObject& obj) const;

    /** @brief JSON'dan ortak alanları okur. */
    void baseFromJson(const QJsonObject& json);

private:
    ItemType m_itemType;
    QString  m_id;
    QString  m_name;
    QString  m_description;
    double   m_weight        = 0.0;
    int      m_value         = 0;
    int      m_requiredLevel = 1;
    Rarity   m_rarity        = Rarity::Common;
};

} // namespace RPG
