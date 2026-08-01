#pragma once

#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QLabel>

namespace RPG {
class Character;
class Item;
class DetailPanel;
}

/**
 * @file InventoryPanel.h
 * @brief Karakter envanterini tablo formatında gösteren panel.
 *
 * Özellikler:
 * - Rarity'ye göre renk kodlaması
 * - Eşya seçildiğinde detay paneli güncellenir
 * - Sağ tık menüsü: Kuy / Çıkar / İksir Kullan
 */

namespace RPG {

class InventoryPanel : public QWidget
{
    Q_OBJECT

public:
    explicit InventoryPanel(QWidget* parent = nullptr);

    void setCharacter(Character* character);
    void setDetailPanel(DetailPanel* detailPanel);
    void refresh();

signals:
    void itemSelected(std::shared_ptr<Item> item);

private slots:
    void onItemDoubleClicked(int row, int col);
    void onContextMenuRequested(const QPoint& pos);
    void onEquipItem();
    void onUnequipItem();
    void onUsePotion();

private:
    void setupUi();
    void populateTable();
    void applyRarityColor(int row, Rarity rarity);
    std::shared_ptr<Item> itemAtRow(int row) const;

    QTableWidget* m_table        = nullptr;
    QPushButton*  m_btnRefresh   = nullptr;
    QLabel*       m_lblCount     = nullptr;

    Character*   m_character    = nullptr;
    DetailPanel* m_detailPanel  = nullptr;
};

} // namespace RPG
