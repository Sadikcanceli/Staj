#include "EquipmentPanel.h"
#include "../models/character/Character.h"
#include "../models/items/Item.h"
#include "../common/Constants.h"

#include <QVBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QMenu>
#include <QMessageBox>

namespace RPG {

EquipmentPanel::EquipmentPanel(QWidget* parent)
    : QWidget{parent}
{
    setupUi();
}

void EquipmentPanel::setupUi()
{
    auto* mainLayout = new QVBoxLayout{this};
    mainLayout->setContentsMargins(12, 12, 12, 12);

    auto* title = new QLabel{QStringLiteral("🗡️ Ekipman Slotları"), this};
    title->setObjectName(QStringLiteral("panelTitle"));
    mainLayout->addWidget(title);

    auto* group  = new QGroupBox{this};
    m_layout = new QGridLayout{group};
    m_layout->setSpacing(8);

    // Slot yerleşimi:
    //   [Helmet ]    [Necklace]
    //   [Weapon ]    [Chest   ]
    //   [Gloves ]    [Ring1   ]
    //   [Boots  ]    [Ring2   ]

    setupSlotButton(EquipmentSlot::Helmet,   QStringLiteral("Kask"),     0, 0);
    setupSlotButton(EquipmentSlot::Necklace, QStringLiteral("Kolye"),    0, 1);
    setupSlotButton(EquipmentSlot::Weapon,   QStringLiteral("Silah"),    1, 0);
    setupSlotButton(EquipmentSlot::Chest,    QStringLiteral("Gövde"),    1, 1);
    setupSlotButton(EquipmentSlot::Gloves,   QStringLiteral("Eldivenler"), 2, 0);
    setupSlotButton(EquipmentSlot::Ring1,    QStringLiteral("Yüzük 1"), 2, 1);
    setupSlotButton(EquipmentSlot::Boots,    QStringLiteral("Çizmeler"), 3, 0);
    setupSlotButton(EquipmentSlot::Ring2,    QStringLiteral("Yüzük 2"), 3, 1);

    mainLayout->addWidget(group);
    mainLayout->addStretch();
}

void EquipmentPanel::setupSlotButton(EquipmentSlot slot, const QString& label,
                                      int row, int col)
{
    auto* btn = new QPushButton{this};
    btn->setObjectName(QStringLiteral("equipSlotButton"));
    btn->setMinimumSize(140, 60);
    btn->setText(slotEmoji(slot) + QStringLiteral("\n") + label + QStringLiteral("\n[Boş]"));
    btn->setCheckable(false);

    connect(btn, &QPushButton::clicked, this, [this, slot]() {
        onSlotClicked(slot);
    });

    m_layout->addWidget(btn, row, col);
    m_buttons.append(SlotButton{btn, slot});
}

void EquipmentPanel::setCharacter(Character* character)
{
    m_character = character;
    refresh();
}

void EquipmentPanel::refresh()
{
    for (const auto& sb : m_buttons) {
        updateSlotButton(sb.slot);
    }
}

void EquipmentPanel::updateSlotButton(EquipmentSlot slot)
{
    // Slot'a karşılık gelen butonu bul
    auto* btn = [this, slot]() -> QPushButton* {
        for (const auto& sb : m_buttons) {
            if (sb.slot == slot) return sb.button;
        }
        return nullptr;
    }();

    if (!btn) return;

    const QString slotName = [slot]() -> QString {
        switch(slot) {
        case EquipmentSlot::Weapon:   return QStringLiteral("Silah");
        case EquipmentSlot::Helmet:   return QStringLiteral("Kask");
        case EquipmentSlot::Chest:    return QStringLiteral("Gövde");
        case EquipmentSlot::Gloves:   return QStringLiteral("Eldivenler");
        case EquipmentSlot::Boots:    return QStringLiteral("Çizmeler");
        case EquipmentSlot::Ring1:    return QStringLiteral("Yüzük 1");
        case EquipmentSlot::Ring2:    return QStringLiteral("Yüzük 2");
        case EquipmentSlot::Necklace: return QStringLiteral("Kolye");
        default:                      return QStringLiteral("Slot");
        }
    }();

    if (!m_character || !m_character->equipment().isSlotOccupied(slot)) {
        btn->setText(slotEmoji(slot) + QStringLiteral("\n") + slotName + QStringLiteral("\n[Boş]"));
        btn->setStyleSheet(QString{});
        return;
    }

    auto item = m_character->equipment().itemAt(slot);
    if (!item) return;

    // Rarity rengini uygula
    const QString rarityColor = [&]() -> QString {
        switch (item->rarity()) {
        case Rarity::Common:    return QStringLiteral(Constants::COLOR_COMMON);
        case Rarity::Uncommon:  return QStringLiteral(Constants::COLOR_UNCOMMON);
        case Rarity::Rare:      return QStringLiteral(Constants::COLOR_RARE);
        case Rarity::Epic:      return QStringLiteral(Constants::COLOR_EPIC);
        case Rarity::Legendary: return QStringLiteral(Constants::COLOR_LEGENDARY);
        }
        return QStringLiteral("#ffffff");
    }();

    btn->setText(slotEmoji(slot) + QStringLiteral("\n") + item->name());
    btn->setStyleSheet(
        QString{QStringLiteral("QPushButton { color: %1; font-weight: bold; border: 2px solid %1; }")}.arg(rarityColor));
}

QString EquipmentPanel::slotEmoji(EquipmentSlot slot) const
{
    switch(slot) {
    case EquipmentSlot::Weapon:   return QStringLiteral("⚔️");
    case EquipmentSlot::Helmet:   return QStringLiteral("⛑️");
    case EquipmentSlot::Chest:    return QStringLiteral("🥋");
    case EquipmentSlot::Gloves:   return QStringLiteral("🧤");
    case EquipmentSlot::Boots:    return QStringLiteral("👢");
    case EquipmentSlot::Ring1:    return QStringLiteral("💍");
    case EquipmentSlot::Ring2:    return QStringLiteral("💍");
    case EquipmentSlot::Necklace: return QStringLiteral("📿");
    default:                      return QStringLiteral("?");
    }
}

void EquipmentPanel::onSlotClicked(EquipmentSlot slot)
{
    if (!m_character) return;

    if (!m_character->equipment().isSlotOccupied(slot)) {
        QMessageBox::information(this, QStringLiteral("Boş Slot"),
            QStringLiteral("Bu slot boş. Ekipman takmak için envanter panelini kullanın."));
        return;
    }

    auto item = m_character->equipment().itemAt(slot);
    if (!item) return;

    QMenu menu{this};
    QAction* unequipAction = menu.addAction(
        QString{QStringLiteral("❌ '%1' Çıkar")}.arg(item->name()));

    if (menu.exec(QCursor::pos()) == unequipAction) {
        const auto result = m_character->unequipItem(slot);
        if (result.isInvalid()) {
            QMessageBox::warning(this, QStringLiteral("Hata"), result.firstError());
        }
        refresh();
    }
}

} // namespace RPG
