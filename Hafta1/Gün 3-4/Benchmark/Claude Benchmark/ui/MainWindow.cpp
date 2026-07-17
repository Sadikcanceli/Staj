#include "MainWindow.h"
#include "CharacterPanel.h"
#include "InventoryPanel.h"
#include "EquipmentPanel.h"
#include "DetailPanel.h"
#include "NewCharacterDialog.h"

#include "../managers/CharacterManager.h"
#include "../managers/SaveManager.h"
#include "../models/character/Character.h"
#include "../factories/ItemFactory.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QToolBar>
#include <QStatusBar>
#include <QFileDialog>
#include <QMessageBox>
#include <QListWidgetItem>
#include <QApplication>
#include <QSplitter>
#include <QGroupBox>
#include <QLabel>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow{parent}
{
    setWindowTitle(QStringLiteral("RPG Karakter & Envanter Yöneticisi"));
    setMinimumSize(1200, 700);
    resize(1400, 800);

    setupUi();
    setupMenuBar();
    setupStatusBar();
    setupConnections();
    applyStyleSheet();

    showMessage(QStringLiteral("Uygulama hazır. 'Yeni Karakter' ile başlayın."));
}

// ---------------------------------------------------------------------------
// UI Kurulum
// ---------------------------------------------------------------------------

void MainWindow::setupUi()
{
    m_mainSplitter = new QSplitter{Qt::Horizontal, this};
    m_mainSplitter->setHandleWidth(2);

    // -----------------------------------------------------------------------
    // Sol Panel — Karakter Listesi
    // -----------------------------------------------------------------------
    m_leftPanel = new QWidget{this};
    auto* leftLayout = new QVBoxLayout{m_leftPanel};
    leftLayout->setContentsMargins(8, 8, 8, 8);
    leftLayout->setSpacing(6);

    auto* listTitle = new QLabel{QStringLiteral("👤 Karakterler"), m_leftPanel};
    listTitle->setObjectName(QStringLiteral("sidebarTitle"));
    leftLayout->addWidget(listTitle);

    m_characterList = new QListWidget{m_leftPanel};
    m_characterList->setObjectName(QStringLiteral("characterList"));
    leftLayout->addWidget(m_characterList);

    // Buton grubu
    auto* btnLayout = new QVBoxLayout{};
    m_btnNewChar  = new QPushButton{QStringLiteral("➕ Yeni Karakter"),  m_leftPanel};
    m_btnLoadChar = new QPushButton{QStringLiteral("📂 Yükle"),          m_leftPanel};
    m_btnSaveChar = new QPushButton{QStringLiteral("💾 Kaydet"),         m_leftPanel};
    m_btnDeleteChar = new QPushButton{QStringLiteral("🗑️ Sil"),          m_leftPanel};

    m_btnNewChar->setObjectName(QStringLiteral("primaryButton"));
    m_btnSaveChar->setObjectName(QStringLiteral("secondaryButton"));
    m_btnDeleteChar->setObjectName(QStringLiteral("dangerButton"));

    btnLayout->addWidget(m_btnNewChar);
    btnLayout->addWidget(m_btnLoadChar);
    btnLayout->addWidget(m_btnSaveChar);
    btnLayout->addWidget(m_btnDeleteChar);
    leftLayout->addLayout(btnLayout);

    m_leftPanel->setFixedWidth(220);
    m_mainSplitter->addWidget(m_leftPanel);

    // -----------------------------------------------------------------------
    // Sağ Panel — Tab'lı İçerik
    // -----------------------------------------------------------------------
    m_tabWidget = new QTabWidget{this};
    m_tabWidget->setObjectName(QStringLiteral("mainTabWidget"));
    m_tabWidget->setDocumentMode(true);

    m_characterPanel  = new RPG::CharacterPanel{this};
    m_inventoryPanel  = new RPG::InventoryPanel{this};
    m_equipmentPanel  = new RPG::EquipmentPanel{this};
    m_detailPanel     = new RPG::DetailPanel{this};

    // Detay paneli envantere bağla
    m_inventoryPanel->setDetailPanel(m_detailPanel);

    // Tab'lar
    m_tabWidget->addTab(m_characterPanel,  QStringLiteral("📊 Karakter"));
    m_tabWidget->addTab(m_inventoryPanel,  QStringLiteral("📦 Envanter"));
    m_tabWidget->addTab(m_equipmentPanel,  QStringLiteral("🗡️ Ekipman"));
    m_tabWidget->addTab(m_detailPanel,     QStringLiteral("🔍 Detay"));

    m_mainSplitter->addWidget(m_tabWidget);
    m_mainSplitter->setStretchFactor(1, 1);

    setCentralWidget(m_mainSplitter);
}

void MainWindow::setupMenuBar()
{
    auto* fileMenu = menuBar()->addMenu(QStringLiteral("Dosya"));

    auto* newAction  = fileMenu->addAction(QStringLiteral("Yeni Karakter"), this, &MainWindow::onNewCharacter);
    newAction->setShortcut(QKeySequence::New);

    auto* loadAction = fileMenu->addAction(QStringLiteral("Yükle"), this, &MainWindow::onLoadCharacter);
    loadAction->setShortcut(QKeySequence::Open);

    auto* saveAction = fileMenu->addAction(QStringLiteral("Kaydet"), this, &MainWindow::onSaveCharacter);
    saveAction->setShortcut(QKeySequence::Save);

    fileMenu->addSeparator();
    fileMenu->addAction(QStringLiteral("Çıkış"), qApp, &QApplication::quit, QKeySequence::Quit);

    auto* helpMenu  = menuBar()->addMenu(QStringLiteral("Yardım"));
    helpMenu->addAction(QStringLiteral("Hakkında"), this, [this]() {
        QMessageBox::about(this, QStringLiteral("Hakkında"),
            QStringLiteral("RPG Karakter & Envanter Yöneticisi\n"
                           "Versiyon 1.0\n\n"
                           "C++17 + Qt6 ile geliştirilmiştir.\n"
                           "SOLID, Clean Code, OOP prensipleri uygulanmıştır."));
    });
}

void MainWindow::setupStatusBar()
{
    statusBar()->showMessage(QStringLiteral("Hazır"));
}

void MainWindow::setupConnections()
{
    connect(m_btnNewChar,   &QPushButton::clicked, this, &MainWindow::onNewCharacter);
    connect(m_btnLoadChar,  &QPushButton::clicked, this, &MainWindow::onLoadCharacter);
    connect(m_btnSaveChar,  &QPushButton::clicked, this, &MainWindow::onSaveCharacter);
    connect(m_btnDeleteChar,&QPushButton::clicked, this, &MainWindow::onDeleteCharacter);

    connect(m_characterList, &QListWidget::currentRowChanged,
            this,            &MainWindow::onCharacterSelected);
}

// ---------------------------------------------------------------------------
// StyleSheet
// ---------------------------------------------------------------------------

void MainWindow::applyStyleSheet()
{
    const QString qss = QStringLiteral(R"(
        QMainWindow {
            background-color: #1a1a2e;
        }
        QWidget {
            background-color: #1a1a2e;
            color: #e0e0e0;
            font-family: 'Segoe UI', Arial, sans-serif;
            font-size: 13px;
        }
        QMenuBar {
            background-color: #16213e;
            color: #e0e0e0;
            border-bottom: 1px solid #0f3460;
        }
        QMenuBar::item:selected {
            background-color: #0f3460;
        }
        QMenu {
            background-color: #16213e;
            color: #e0e0e0;
            border: 1px solid #0f3460;
        }
        QMenu::item:selected {
            background-color: #0f3460;
        }
        QTabWidget::pane {
            border: 1px solid #0f3460;
            background-color: #16213e;
        }
        QTabBar::tab {
            background-color: #1a1a2e;
            color: #9d9d9d;
            padding: 8px 16px;
            border: 1px solid #0f3460;
            border-bottom: none;
        }
        QTabBar::tab:selected {
            background-color: #16213e;
            color: #e0e0e0;
            border-top: 2px solid #e94560;
        }
        QGroupBox {
            border: 1px solid #0f3460;
            border-radius: 6px;
            margin-top: 12px;
            padding-top: 8px;
            color: #9d9d9d;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            subcontrol-position: top left;
            padding: 0 4px;
            color: #a0aec0;
        }
        QListWidget#characterList {
            background-color: #16213e;
            border: 1px solid #0f3460;
            border-radius: 4px;
            color: #e0e0e0;
        }
        QListWidget#characterList::item:selected {
            background-color: #0f3460;
            color: #ffffff;
        }
        QListWidget#characterList::item:hover {
            background-color: #1a3a5c;
        }
        QTableWidget {
            background-color: #16213e;
            alternate-background-color: #1a2745;
            border: 1px solid #0f3460;
            gridline-color: #0f3460;
            color: #e0e0e0;
        }
        QTableWidget::item:selected {
            background-color: #0f3460;
        }
        QHeaderView::section {
            background-color: #0f3460;
            color: #a0aec0;
            padding: 6px;
            border: none;
            border-right: 1px solid #1a1a2e;
        }
        QPushButton {
            background-color: #0f3460;
            color: #e0e0e0;
            border: 1px solid #1a5276;
            border-radius: 4px;
            padding: 6px 12px;
        }
        QPushButton:hover {
            background-color: #1a5276;
        }
        QPushButton:pressed {
            background-color: #0a2540;
        }
        QPushButton#primaryButton {
            background-color: #e94560;
            border-color: #c0392b;
            color: #ffffff;
            font-weight: bold;
        }
        QPushButton#primaryButton:hover {
            background-color: #c0392b;
        }
        QPushButton#dangerButton {
            background-color: #7b241c;
            border-color: #922b21;
        }
        QPushButton#dangerButton:hover {
            background-color: #922b21;
        }
        QPushButton#equipSlotButton {
            background-color: #16213e;
            border: 2px dashed #0f3460;
            border-radius: 8px;
            color: #6c757d;
            font-size: 11px;
        }
        QPushButton#equipSlotButton:hover {
            border-color: #e94560;
            color: #e0e0e0;
        }
        QProgressBar {
            border: 1px solid #0f3460;
            border-radius: 3px;
            background-color: #0a0a1a;
            height: 14px;
        }
        QProgressBar#hpBar::chunk {
            background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                stop:0 #c0392b, stop:1 #e74c3c);
            border-radius: 2px;
        }
        QProgressBar#manaBar::chunk {
            background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                stop:0 #1a6ba0, stop:1 #2980b9);
            border-radius: 2px;
        }
        QProgressBar#expBar::chunk {
            background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                stop:0 #d4ac0d, stop:1 #f4d03f);
            border-radius: 2px;
        }
        QLabel#panelTitle {
            color: #e0e0e0;
            font-size: 16px;
            font-weight: bold;
            padding: 4px 0;
            border-bottom: 1px solid #0f3460;
        }
        QLabel#characterName {
            color: #e0e0e0;
            font-size: 18px;
            font-weight: bold;
        }
        QLabel#characterLevel {
            color: #f4d03f;
            font-weight: bold;
        }
        QLabel#characterGold {
            color: #f4d03f;
        }
        QLabel#characterClassIcon {
            font-size: 28px;
            color: #e94560;
            min-width: 60px;
        }
        QLabel#statLabel {
            color: #a0aec0;
        }
        QLabel#statValue {
            color: #e0e0e0;
            font-weight: bold;
        }
        QLabel#sidebarTitle {
            color: #e0e0e0;
            font-size: 15px;
            font-weight: bold;
            padding: 4px 0;
        }
        QLabel#itemName {
            color: #e0e0e0;
            font-size: 15px;
            font-weight: bold;
        }
        QLabel#dialogTitle {
            color: #e0e0e0;
            font-size: 18px;
            font-weight: bold;
            padding: 8px;
        }
        QTextEdit {
            background-color: #0a0a1a;
            color: #c0c0c0;
            border: 1px solid #0f3460;
            border-radius: 4px;
        }
        QLineEdit {
            background-color: #16213e;
            color: #e0e0e0;
            border: 1px solid #0f3460;
            border-radius: 4px;
            padding: 4px 8px;
        }
        QLineEdit:focus {
            border-color: #e94560;
        }
        QComboBox {
            background-color: #16213e;
            color: #e0e0e0;
            border: 1px solid #0f3460;
            border-radius: 4px;
            padding: 4px 8px;
        }
        QComboBox::drop-down {
            border: none;
        }
        QComboBox QAbstractItemView {
            background-color: #16213e;
            color: #e0e0e0;
            selection-background-color: #0f3460;
        }
        QScrollBar:vertical {
            background-color: #1a1a2e;
            width: 10px;
            border: none;
        }
        QScrollBar::handle:vertical {
            background-color: #0f3460;
            border-radius: 4px;
            min-height: 20px;
        }
        QScrollBar::handle:vertical:hover {
            background-color: #1a5276;
        }
        QStatusBar {
            background-color: #0f3460;
            color: #a0aec0;
        }
        QSplitter::handle {
            background-color: #0f3460;
        }
        QDialog {
            background-color: #1a1a2e;
        }
        QDialogButtonBox QPushButton {
            min-width: 80px;
        }
    )");

    qApp->setStyleSheet(qss);
}

// ---------------------------------------------------------------------------
// Slot Implementasyonları
// ---------------------------------------------------------------------------

void MainWindow::onNewCharacter()
{
    RPG::NewCharacterDialog dlg{this};
    if (dlg.exec() != QDialog::Accepted) return;

    auto& manager = RPG::CharacterManager::instance();
    RPG::Character* ch = manager.createCharacter(dlg.characterName(), dlg.characterClass());
    if (!ch) {
        showMessage(QStringLiteral("Karakter oluşturulamadı."));
        return;
    }

    // Demo eşyalar ekle
    auto& factory = RPG::ItemFactory::instance();
    ch->inventory().addItem(factory.createSteelSword());
    ch->inventory().addItem(factory.createLeatherArmor());
    ch->inventory().addItem(factory.createHealthPotion());
    ch->inventory().addItem(factory.createManaPotion());
    ch->inventory().addItem(factory.createAgilityRing());
    ch->inventory().addItem(factory.createPlateHelmet());

    refreshCharacterList();
    selectCharacter(ch);
    showMessage(QString{QStringLiteral("'%1' oluşturuldu.")}.arg(ch->name()));
}

void MainWindow::onLoadCharacter()
{
    const QString saveDir = RPG::SaveManager::defaultSaveDirectory();
    const QString filePath = QFileDialog::getOpenFileName(
        this,
        QStringLiteral("Karakter Yükle"),
        saveDir,
        QStringLiteral("JSON Dosyaları (*.json)"));

    if (filePath.isEmpty()) return;

    RPG::SaveManager saveManager;
    RPG::ValidationResult result = RPG::ValidationResult::success();
    auto character = saveManager.loadCharacter(filePath, result);

    if (!character || result.isInvalid()) {
        QMessageBox::critical(this, QStringLiteral("Yükleme Hatası"),
            result.firstError().isEmpty()
                ? QStringLiteral("Bilinmeyen hata.")
                : result.firstError());
        return;
    }

    RPG::Character* raw = character.get();
    if (!RPG::CharacterManager::instance().addCharacter(std::move(character))) {
        QMessageBox::warning(this, QStringLiteral("Uyarı"),
                             QStringLiteral("Bu karakter zaten yüklü."));
        return;
    }

    refreshCharacterList();
    selectCharacter(raw);
    showMessage(QString{QStringLiteral("'%1' yüklendi.")}.arg(raw->name()));
}

void MainWindow::onSaveCharacter()
{
    if (!m_activeCharacter) {
        showMessage(QStringLiteral("Önce bir karakter seçin."));
        return;
    }

    const QString saveDir = RPG::SaveManager::defaultSaveDirectory();
    const QString defaultFile = saveDir + m_activeCharacter->name()
                                + QStringLiteral(".json");

    const QString filePath = QFileDialog::getSaveFileName(
        this,
        QStringLiteral("Karakter Kaydet"),
        defaultFile,
        QStringLiteral("JSON Dosyaları (*.json)"));

    if (filePath.isEmpty()) return;

    RPG::SaveManager saveManager;
    const auto result = saveManager.saveCharacter(*m_activeCharacter, filePath);
    if (result.isInvalid()) {
        QMessageBox::critical(this, QStringLiteral("Kayıt Hatası"), result.firstError());
    } else {
        showMessage(QString{QStringLiteral("'%1' kaydedildi.")}.arg(m_activeCharacter->name()));
    }
}

void MainWindow::onDeleteCharacter()
{
    if (!m_activeCharacter) return;

    const auto reply = QMessageBox::question(
        this,
        QStringLiteral("Sil"),
        QString{QStringLiteral("'%1' silinsin mi?")}.arg(m_activeCharacter->name()),
        QMessageBox::Yes | QMessageBox::No);

    if (reply != QMessageBox::Yes) return;

    RPG::CharacterManager::instance().removeCharacter(m_activeCharacter->id());
    m_activeCharacter = nullptr;
    refreshCharacterList();
    updatePanels();
}

void MainWindow::onCharacterSelected(int index)
{
    if (index < 0) {
        m_activeCharacter = nullptr;
        updatePanels();
        return;
    }

    auto* item = m_characterList->item(index);
    if (!item) return;

    const QString id = item->data(Qt::UserRole).toString();
    RPG::Character* ch = RPG::CharacterManager::instance().findCharacter(id);
    selectCharacter(ch);
}

void MainWindow::onCharacterStatsChanged()
{
    updatePanels();
}

void MainWindow::onCharacterLevelUp(int newLevel)
{
    if (!m_activeCharacter) return;
    QMessageBox::information(this,
        QStringLiteral("🎉 Level Atlandı!"),
        QString{QStringLiteral("%1 artık %2. seviyede!")}.arg(m_activeCharacter->name()).arg(newLevel));
}

// ---------------------------------------------------------------------------
// Yardımcı fonksiyonlar
// ---------------------------------------------------------------------------

void MainWindow::refreshCharacterList()
{
    m_characterList->clear();
    const auto chars = RPG::CharacterManager::instance().allCharacters();
    for (RPG::Character* ch : chars) {
        auto* item = new QListWidgetItem{
            QString{QStringLiteral("%1\nLv.%2 %3")}
                .arg(ch->name())
                .arg(ch->level())
                .arg(RPG::characterClassToString(ch->characterClass()))};
        item->setData(Qt::UserRole, ch->id());
        m_characterList->addItem(item);
    }
}

void MainWindow::selectCharacter(RPG::Character* character)
{
    // Eski bağlantıları kes
    if (m_activeCharacter) {
        disconnect(m_activeCharacter, &RPG::Character::statsChanged,
                   this, &MainWindow::onCharacterStatsChanged);
        disconnect(m_activeCharacter, &RPG::Character::levelUp,
                   this, &MainWindow::onCharacterLevelUp);
    }

    m_activeCharacter = character;

    // Yeni bağlantılar (Observer Pattern)
    if (m_activeCharacter) {
        connect(m_activeCharacter, &RPG::Character::statsChanged,
                this, &MainWindow::onCharacterStatsChanged, Qt::UniqueConnection);
        connect(m_activeCharacter, &RPG::Character::levelUp,
                this, &MainWindow::onCharacterLevelUp, Qt::UniqueConnection);
    }

    updatePanels();
}

void MainWindow::updatePanels()
{
    m_characterPanel->setCharacter(m_activeCharacter);
    m_inventoryPanel->setCharacter(m_activeCharacter);
    m_equipmentPanel->setCharacter(m_activeCharacter);
    m_detailPanel->clear();

    const bool hasChar = (m_activeCharacter != nullptr);
    m_btnSaveChar->setEnabled(hasChar);
    m_btnDeleteChar->setEnabled(hasChar);
}

void MainWindow::showMessage(const QString& message, int timeoutMs)
{
    statusBar()->showMessage(message, timeoutMs);
}
