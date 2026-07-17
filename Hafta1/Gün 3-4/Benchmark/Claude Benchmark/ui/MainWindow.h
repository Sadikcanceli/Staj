#pragma once

#include <QMainWindow>
#include <QStackedWidget>
#include <QListWidget>
#include <QLabel>
#include <QPushButton>
#include <QSplitter>
#include <QTabWidget>
#include <memory>

/**
 * @file MainWindow.h
 * @brief Ana uygulama penceresi.
 *
 * Observer Pattern: Character'dan gelen statsChanged() sinyallerini
 * dinler ve ilgili panelleri günceller.
 *
 * Layout: Sol panel (karakter listesi) + Sağ panel (tab'lı içerik)
 */

namespace RPG {
class Character;
class CharacterPanel;
class InventoryPanel;
class EquipmentPanel;
class DetailPanel;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override = default;

private slots:
    void onNewCharacter();
    void onLoadCharacter();
    void onSaveCharacter();
    void onDeleteCharacter();
    void onCharacterSelected(int index);
    void onCharacterStatsChanged();
    void onCharacterLevelUp(int newLevel);

private:
    void setupUi();
    void setupMenuBar();
    void setupToolBar();
    void setupStatusBar();
    void setupCentralWidget();
    void setupConnections();
    void applyStyleSheet();

    void refreshCharacterList();
    void selectCharacter(RPG::Character* character);
    void updatePanels();
    void showMessage(const QString& message, int timeoutMs = 3000);

    // -----------------------------------------------------------------------
    // Widget'lar
    // -----------------------------------------------------------------------
    QSplitter*        m_mainSplitter    = nullptr;

    // Sol panel — karakter listesi
    QWidget*          m_leftPanel       = nullptr;
    QListWidget*      m_characterList   = nullptr;
    QPushButton*      m_btnNewChar      = nullptr;
    QPushButton*      m_btnLoadChar     = nullptr;
    QPushButton*      m_btnSaveChar     = nullptr;
    QPushButton*      m_btnDeleteChar   = nullptr;

    // Sağ panel — sekmeli içerik
    QTabWidget*            m_tabWidget       = nullptr;
    RPG::CharacterPanel*   m_characterPanel  = nullptr;
    RPG::InventoryPanel*   m_inventoryPanel  = nullptr;
    RPG::EquipmentPanel*   m_equipmentPanel  = nullptr;
    RPG::DetailPanel*      m_detailPanel     = nullptr;

    // Durum
    RPG::Character*        m_activeCharacter = nullptr;
};
