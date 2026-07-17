#pragma once

#include <QWidget>
#include <QLabel>
#include <QProgressBar>
#include <QGridLayout>
#include <QGroupBox>

namespace RPG { class Character; }

/**
 * @file CharacterPanel.h
 * @brief Karakter stat bilgilerini gösteren panel.
 *
 * Observer Pattern: Character'dan gelen statsChanged() sinyaline bağlanır,
 * her stat değişikliğinde otomatik güncellenir.
 */

namespace RPG {

class CharacterPanel : public QWidget
{
    Q_OBJECT

public:
    explicit CharacterPanel(QWidget* parent = nullptr);

    void setCharacter(Character* character);
    void refresh();

private:
    void setupUi();
    void setupInfoGroup();
    void setupStatsGroup();
    void setupResourcesGroup();
    void clearDisplay();

    // Yardımcı — stat satırı oluşturur
    void addStatRow(QGridLayout* layout, int row,
                    const QString& label, QLabel*& valueLabel,
                    const QString& iconText = QString{});

    // -----------------------------------------------------------------------
    // Widget'lar
    // -----------------------------------------------------------------------
    // Genel bilgi
    QLabel* m_lblName       = nullptr;
    QLabel* m_lblClass      = nullptr;
    QLabel* m_lblLevel      = nullptr;
    QLabel* m_lblGold       = nullptr;

    // EXP bar
    QProgressBar* m_expBar  = nullptr;
    QLabel*       m_lblExp  = nullptr;

    // HP bar
    QProgressBar* m_hpBar   = nullptr;
    QLabel*       m_lblHp   = nullptr;

    // Mana bar
    QProgressBar* m_manaBar = nullptr;
    QLabel*       m_lblMana = nullptr;

    // Statlar
    QLabel* m_lblStrength     = nullptr;
    QLabel* m_lblDexterity    = nullptr;
    QLabel* m_lblIntelligence = nullptr;
    QLabel* m_lblDefense      = nullptr;

    Character* m_character = nullptr;
};

} // namespace RPG
