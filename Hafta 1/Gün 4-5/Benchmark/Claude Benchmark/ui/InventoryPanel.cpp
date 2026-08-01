#include "InventoryPanel.h"
#include "DetailPanel.h"
#include "../models/character/Character.h"
#include "../models/items/Item.h"
#include "../models/items/Potion.h"
#include "../common/Enums.h"
#include "../common/Constants.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMenu>
#include <QAction>
#include <QMessageBox>
#include <QInputDialog>
#include <QColor>

namespace RPG {

InventoryPanel::InventoryPanel(QWidget* parent)
    : QWidget{parent}
{
    setupUi();
}

void InventoryPanel::setupUi()
{
    auto* layout = new QVBoxLayout{this};
    layout->setContentsMargins(12, 12, 12, 12);
    layout->setSpacing(8);

    // Başlık satırı
    auto* topRow = new QHBoxLayout{};
    auto* title  = new QLabel{QStringLiteral("📦 Envanter"), this};
    title->setObjectName(QStringLiteral("panelTitle"));
    m_lblCount = new QLabel{QStringLiteral("0 / 50"), this};
    topRow->addWidget(title);
    topRow->addStretch();
    topRow->addWidget(m_lblCount);
    layout->addLayout(topRow);

    // Tablo
    m_table = new QTableWidget{this};
    m_table->setColumnCount(5);
    m_table->setHorizontalHeaderLabels({
        QStringLiteral("Tür"),
        QStringLiteral("İsim"),
        QStringLiteral("Nadirlik"),
        QStringLiteral("Ağırlık"),
        QStringLiteral("Değer")
    });

    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(true);
    m_table->setContextMenuPolicy(Qt::CustomContextMenu);
    m_table->verticalHeader()->setVisible(false);

    connect(m_table, &QTableWidget::cellDoubleClicked,
            this,    &InventoryPanel::onItemDoubleClicked);
    connect(m_table, &QTableWidget::customContextMenuRequested,
            this,    &InventoryPanel::onContextMenuRequested);
    connect(m_table, &QTableWidget::cellClicked, this,
        [this](int row, int /*col*/) {
            auto item = itemAtRow(row);
            if (item && m_detailPanel) {
                m_detailPanel->setItem(item);
            }
        });

    layout->addWidget(m_table);
}

void InventoryPanel::setCharacter(Character* character)
{
    m_character = character;
    refresh();
}

void InventoryPanel::setDetailPanel(DetailPanel* detailPanel)
{
    m_detailPanel = detailPanel;
}

void InventoryPanel::refresh()
{
    m_table->setRowCount(0);

    if (!m_character) {
        m_lblCount->setText(QStringLiteral("0 / 50"));
        return;
    }

    populateTable();
    m_lblCount->setText(
        QString{QStringLiteral("%1 / %2")}
            .arg(m_character->inventory().count())
            .arg(Constants::MAX_INVENTORY_SIZE));
}

void InventoryPanel::populateTable()
{
    const auto& items = m_character->inventory().items();
    m_table->setRowCount(static_cast<int>(items.size()));

    const auto typeIcon = [](ItemType t) -> QString {
        switch(t) {
        case ItemType::Weapon:    return QStringLiteral("⚔️");
        case ItemType::Armor:     return QStringLiteral("🛡️");
        case ItemType::Potion:    return QStringLiteral("🧪");
        case ItemType::Accessory: return QStringLiteral("💍");
        }
        return QStringLiteral("?");
    };

    for (int i = 0; i < items.size(); ++i) {
        const auto& item = items[i];
        if (!item) continue;

        auto* typeItem   = new QTableWidgetItem{typeIcon(item->itemType())};
        auto* nameItem   = new QTableWidgetItem{item->name()};
        auto* rarityItem = new QTableWidgetItem{rarityToString(item->rarity())};
        auto* weightItem = new QTableWidgetItem{QString::number(item->weight(), 'f', 1)};
        auto* valueItem  = new QTableWidgetItem{QString::number(item->value())};

        // ID'yi user data olarak sakla
        nameItem->setData(Qt::UserRole, item->id());

        typeItem->setTextAlignment(Qt::AlignCenter);
        weightItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        valueItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);

        m_table->setItem(i, 0, typeItem);
        m_table->setItem(i, 1, nameItem);
        m_table->setItem(i, 2, rarityItem);
        m_table->setItem(i, 3, weightItem);
        m_table->setItem(i, 4, valueItem);

        applyRarityColor(i, item->rarity());

        // Takılı eşyaları işaretle
        if (m_character->equipment().isItemEquipped(item->id())) {
            nameItem->setText(item->name() + QStringLiteral(" [Takılı]"));
            QFont f = nameItem->font();
            f.setBold(true);
            nameItem->setFont(f);
        }
    }
}

void InventoryPanel::applyRarityColor(int row, Rarity rarity)
{
    const QString colorHex = [&]() -> QString {
        switch (rarity) {
        case Rarity::Common:    return QStringLiteral(Constants::COLOR_COMMON);
        case Rarity::Uncommon:  return QStringLiteral(Constants::COLOR_UNCOMMON);
        case Rarity::Rare:      return QStringLiteral(Constants::COLOR_RARE);
        case Rarity::Epic:      return QStringLiteral(Constants::COLOR_EPIC);
        case Rarity::Legendary: return QStringLiteral(Constants::COLOR_LEGENDARY);
        }
        return QStringLiteral("#ffffff");
    }();

    const QColor color{colorHex};
    for (int col = 0; col < m_table->columnCount(); ++col) {
        if (auto* cell = m_table->item(row, col)) {
            cell->setForeground(color);
        }
    }
}

std::shared_ptr<Item> InventoryPanel::itemAtRow(int row) const
{
    if (!m_character || row < 0) return nullptr;
    auto* nameCell = m_table->item(row, 1);
    if (!nameCell) return nullptr;

    const QString itemId = nameCell->data(Qt::UserRole).toString();
    return m_character->inventory().findItem(itemId);
}

void InventoryPanel::onItemDoubleClicked(int row, int /*col*/)
{
    auto item = itemAtRow(row);
    if (!item) return;

    if (m_detailPanel) {
        m_detailPanel->setItem(item);
    }
}

void InventoryPanel::onContextMenuRequested(const QPoint& pos)
{
    if (!m_character) return;

    const int row = m_table->rowAt(pos.y());
    if (row < 0) return;

    auto item = itemAtRow(row);
    if (!item) return;

    QMenu menu{this};

    if (item->itemType() == ItemType::Potion) {
        QAction* useAction = menu.addAction(QStringLiteral("🧪 İksiri Kullan"));
        connect(useAction, &QAction::triggered, this, &InventoryPanel::onUsePotion);
    } else {
        const bool equipped = m_character->equipment().isItemEquipped(item->id());
        if (!equipped) {
            QAction* equipAction = menu.addAction(QStringLiteral("✅ Kuşan"));
            connect(equipAction, &QAction::triggered, this, &InventoryPanel::onEquipItem);
        } else {
            QAction* unequipAction = menu.addAction(QStringLiteral("❌ Çıkar"));
            connect(unequipAction, &QAction::triggered, this, &InventoryPanel::onUnequipItem);
        }
    }

    menu.exec(m_table->viewport()->mapToGlobal(pos));
}

void InventoryPanel::onEquipItem()
{
    const int row = m_table->currentRow();
    auto item = itemAtRow(row);
    if (!item || !m_character) return;

    const EquipmentSlot slot = item->getSlotType();
    if (slot == EquipmentSlot::None) {
        QMessageBox::warning(this, QStringLiteral("Hata"),
                             QStringLiteral("Bu eşya bir slota takılamaz."));
        return;
    }

    const auto result = m_character->equipItem(item->id(), slot);
    if (result.isInvalid()) {
        QMessageBox::warning(this, QStringLiteral("Kuşanma Hatası"), result.firstError());
    }
    refresh();
}

void InventoryPanel::onUnequipItem()
{
    const int row = m_table->currentRow();
    auto item = itemAtRow(row);
    if (!item || !m_character) return;

    const EquipmentSlot slot = m_character->equipment().findItemSlot(item->id());
    if (slot == EquipmentSlot::None) {
        QMessageBox::warning(this, QStringLiteral("Hata"),
                             QStringLiteral("Bu eşya takılı değil."));
        return;
    }

    const auto result = m_character->unequipItem(slot);
    if (result.isInvalid()) {
        QMessageBox::warning(this, QStringLiteral("Hata"), result.firstError());
    }
    refresh();
}

void InventoryPanel::onUsePotion()
{
    const int row = m_table->currentRow();
    auto item = itemAtRow(row);
    if (!item || !m_character) return;

    auto* potion = dynamic_cast<Potion*>(item.get());
    if (!potion) return;

    if (!potion->use(*m_character)) {
        QMessageBox::information(this, QStringLiteral("Bilgi"),
                                 QStringLiteral("HP ve Mana zaten dolu."));
        return;
    }

    m_character->inventory().removeItem(item->id());
    refresh();
}

} // namespace RPG
