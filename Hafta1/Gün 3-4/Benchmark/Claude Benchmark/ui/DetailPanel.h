#pragma once

#include <QWidget>
#include <QLabel>
#include <QTextEdit>
#include <memory>

namespace RPG { class Item; }

/**
 * @file DetailPanel.h
 * @brief Seçili eşyanın detaylarını gösteren panel.
 */

namespace RPG {

class DetailPanel : public QWidget
{
    Q_OBJECT

public:
    explicit DetailPanel(QWidget* parent = nullptr);

    void setItem(std::shared_ptr<Item> item);
    void clear();

private:
    void setupUi();
    void refresh();

    QLabel*   m_lblName        = nullptr;
    QLabel*   m_lblRarity      = nullptr;
    QLabel*   m_lblType        = nullptr;
    QLabel*   m_lblReqLevel    = nullptr;
    QLabel*   m_lblWeight      = nullptr;
    QLabel*   m_lblValue       = nullptr;
    QTextEdit* m_txtDescription = nullptr;
    QTextEdit* m_txtBonuses     = nullptr;

    std::shared_ptr<Item> m_item;
};

} // namespace RPG
