#pragma once

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QGridLayout>
#include "../../common/Enums.h"

namespace RPG {
class Character;
class Item;
}

/**
 * @file EquipmentPanel.h
 * @brief Sekiz ekipman slotunu görsel olarak gösteren panel.
 *
 * Her slot bir QPushButton olarak temsil edilir.
 * Dolu slotlar eşya adı ve rarity rengiyle gösterilir.
 * Tıklanınca equip/unequip menüsü açılır.
 */

namespace RPG {

class EquipmentPanel : public QWidget
{
    Q_OBJECT

public:
    explicit EquipmentPanel(QWidget* parent = nullptr);

    void setCharacter(Character* character);
    void refresh();

private slots:
    void onSlotClicked(EquipmentSlot slot);

private:
    void setupUi();
    void setupSlotButton(EquipmentSlot slot, const QString& label,
                         int row, int col);
    void updateSlotButton(EquipmentSlot slot);
    QString slotEmoji(EquipmentSlot slot) const;

    struct SlotButton {
        QPushButton*  button     = nullptr;
        EquipmentSlot slot       = EquipmentSlot::None;
    };

    QGridLayout*         m_layout    = nullptr;
    QVector<SlotButton>  m_buttons;
    Character*           m_character = nullptr;
};

} // namespace RPG
