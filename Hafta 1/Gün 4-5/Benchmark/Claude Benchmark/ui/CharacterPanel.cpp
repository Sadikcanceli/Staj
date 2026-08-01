#include "CharacterPanel.h"
#include "../models/character/Character.h"
#include "../common/Enums.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QFont>

namespace RPG {

CharacterPanel::CharacterPanel(QWidget* parent)
    : QWidget{parent}
{
    setupUi();
}

void CharacterPanel::setupUi()
{
    auto* mainLayout = new QVBoxLayout{this};
    mainLayout->setSpacing(12);
    mainLayout->setContentsMargins(16, 16, 16, 16);

    setupInfoGroup();
    setupResourcesGroup();
    setupStatsGroup();

    mainLayout->addStretch();
}

void CharacterPanel::setupInfoGroup()
{
    auto* group  = new QGroupBox{QStringLiteral("Karakter Bilgileri"), this};
    auto* layout = new QGridLayout{group};
    layout->setSpacing(8);

    // Avatar / sınıf ikonu
    m_lblClass = new QLabel{this};
    m_lblClass->setAlignment(Qt::AlignCenter);
    m_lblClass->setObjectName(QStringLiteral("characterClassIcon"));
    layout->addWidget(m_lblClass, 0, 0, 3, 1);

    m_lblName  = new QLabel{QStringLiteral("—"), this};
    m_lblName->setObjectName(QStringLiteral("characterName"));
    layout->addWidget(m_lblName,  0, 1);

    auto* lvlWidget = new QWidget{this};
    auto* lvlLayout = new QHBoxLayout{lvlWidget};
    lvlLayout->setContentsMargins(0,0,0,0);
    QLabel* lvlPre = new QLabel{QStringLiteral("Level:"), this};
    m_lblLevel = new QLabel{QStringLiteral("1"), this};
    m_lblLevel->setObjectName(QStringLiteral("characterLevel"));
    lvlLayout->addWidget(lvlPre);
    lvlLayout->addWidget(m_lblLevel);
    lvlLayout->addStretch();
    layout->addWidget(lvlWidget, 1, 1);

    auto* goldWidget = new QWidget{this};
    auto* goldLayout = new QHBoxLayout{goldWidget};
    goldLayout->setContentsMargins(0,0,0,0);
    QLabel* goldPre = new QLabel{QStringLiteral("💰 Altın:"), this};
    m_lblGold = new QLabel{QStringLiteral("0"), this};
    m_lblGold->setObjectName(QStringLiteral("characterGold"));
    goldLayout->addWidget(goldPre);
    goldLayout->addWidget(m_lblGold);
    goldLayout->addStretch();
    layout->addWidget(goldWidget, 2, 1);

    qobject_cast<QVBoxLayout*>(this->layout())->addWidget(group);
}

void CharacterPanel::setupResourcesGroup()
{
    auto* group  = new QGroupBox{QStringLiteral("Kaynaklar"), this};
    auto* layout = new QVBoxLayout{group};
    layout->setSpacing(8);

    // EXP
    auto* expRow = new QWidget{this};
    auto* expLayout = new QHBoxLayout{expRow};
    expLayout->setContentsMargins(0,0,0,0);
    QLabel* expPre = new QLabel{QStringLiteral("EXP"), this};
    expPre->setFixedWidth(60);
    m_expBar = new QProgressBar{this};
    m_expBar->setObjectName(QStringLiteral("expBar"));
    m_expBar->setTextVisible(false);
    m_lblExp = new QLabel{QStringLiteral("0 / 100"), this};
    m_lblExp->setFixedWidth(100);
    expLayout->addWidget(expPre);
    expLayout->addWidget(m_expBar);
    expLayout->addWidget(m_lblExp);
    layout->addWidget(expRow);

    // HP
    auto* hpRow = new QWidget{this};
    auto* hpLayout = new QHBoxLayout{hpRow};
    hpLayout->setContentsMargins(0,0,0,0);
    QLabel* hpPre = new QLabel{QStringLiteral("HP"), this};
    hpPre->setFixedWidth(60);
    m_hpBar = new QProgressBar{this};
    m_hpBar->setObjectName(QStringLiteral("hpBar"));
    m_hpBar->setTextVisible(false);
    m_lblHp = new QLabel{QStringLiteral("0 / 0"), this};
    m_lblHp->setFixedWidth(100);
    hpLayout->addWidget(hpPre);
    hpLayout->addWidget(m_hpBar);
    hpLayout->addWidget(m_lblHp);
    layout->addWidget(hpRow);

    // Mana
    auto* manaRow = new QWidget{this};
    auto* manaLayout = new QHBoxLayout{manaRow};
    manaLayout->setContentsMargins(0,0,0,0);
    QLabel* manaPre = new QLabel{QStringLiteral("Mana"), this};
    manaPre->setFixedWidth(60);
    m_manaBar = new QProgressBar{this};
    m_manaBar->setObjectName(QStringLiteral("manaBar"));
    m_manaBar->setTextVisible(false);
    m_lblMana = new QLabel{QStringLiteral("0 / 0"), this};
    m_lblMana->setFixedWidth(100);
    manaLayout->addWidget(manaPre);
    manaLayout->addWidget(m_manaBar);
    manaLayout->addWidget(m_lblMana);
    layout->addWidget(manaRow);

    qobject_cast<QVBoxLayout*>(this->layout())->addWidget(group);
}

void CharacterPanel::setupStatsGroup()
{
    auto* group  = new QGroupBox{QStringLiteral("Temel Özellikler"), this};
    auto* layout = new QGridLayout{group};
    layout->setSpacing(8);

    addStatRow(layout, 0, QStringLiteral("⚔️  Güç"),       m_lblStrength,     QStringLiteral("STR"));
    addStatRow(layout, 1, QStringLiteral("🏹  Çeviklik"),   m_lblDexterity,    QStringLiteral("DEX"));
    addStatRow(layout, 2, QStringLiteral("🔮  Zeka"),       m_lblIntelligence, QStringLiteral("INT"));
    addStatRow(layout, 3, QStringLiteral("🛡️  Savunma"),    m_lblDefense,      QStringLiteral("DEF"));

    qobject_cast<QVBoxLayout*>(this->layout())->addWidget(group);
}

void CharacterPanel::addStatRow(QGridLayout* layout, int row,
                                const QString& label, QLabel*& valueLabel,
                                const QString& /*iconText*/)
{
    auto* lbl = new QLabel{label, this};
    lbl->setObjectName(QStringLiteral("statLabel"));

    valueLabel = new QLabel{QStringLiteral("0"), this};
    valueLabel->setObjectName(QStringLiteral("statValue"));
    valueLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    layout->addWidget(lbl,        row, 0);
    layout->addWidget(valueLabel, row, 1);
}

void CharacterPanel::setCharacter(Character* character)
{
    m_character = character;
    refresh();
}

void CharacterPanel::refresh()
{
    if (!m_character) {
        clearDisplay();
        return;
    }

    // Genel bilgi
    m_lblName->setText(m_character->name());
    m_lblLevel->setText(QString::number(m_character->level()));
    m_lblGold->setText(QString::number(m_character->gold()));

    // Sınıf ikonu
    const QString classEmoji = [](CharacterClass cls) -> QString {
        switch (cls) {
        case CharacterClass::Warrior: return QStringLiteral("⚔️\nWarrior");
        case CharacterClass::Mage:    return QStringLiteral("🔮\nMage");
        case CharacterClass::Archer:  return QStringLiteral("🏹\nArcher");
        }
        return QStringLiteral("?");
    }(m_character->characterClass());
    m_lblClass->setText(classEmoji);

    // EXP Bar
    const int expToNext = m_character->expToNextLevel();
    const int expCurrent = m_character->experience();
    // Determine exp range for current level
    m_expBar->setRange(0, expToNext > 0 ? expToNext + (expCurrent) : 100);
    m_expBar->setValue(expCurrent);
    m_lblExp->setText(QString{QStringLiteral("EXP yok: %1")}.arg(expToNext));

    // HP Bar
    m_hpBar->setRange(0, m_character->maxHp());
    m_hpBar->setValue(m_character->hp());
    m_lblHp->setText(QString{QStringLiteral("%1 / %2")}.arg(m_character->hp()).arg(m_character->maxHp()));

    // Mana Bar
    m_manaBar->setRange(0, qMax(1, m_character->maxMana()));
    m_manaBar->setValue(m_character->mana());
    m_lblMana->setText(QString{QStringLiteral("%1 / %2")}.arg(m_character->mana()).arg(m_character->maxMana()));

    // Statlar
    m_lblStrength->setText(QString::number(m_character->strength()));
    m_lblDexterity->setText(QString::number(m_character->dexterity()));
    m_lblIntelligence->setText(QString::number(m_character->intelligence()));
    m_lblDefense->setText(QString::number(m_character->defense()));
}

void CharacterPanel::clearDisplay()
{
    m_lblName->setText(QStringLiteral("—"));
    m_lblClass->setText(QStringLiteral("?"));
    m_lblLevel->setText(QStringLiteral("—"));
    m_lblGold->setText(QStringLiteral("—"));
    m_expBar->setValue(0);
    m_hpBar->setValue(0);
    m_manaBar->setValue(0);
    m_lblExp->setText(QStringLiteral("—"));
    m_lblHp->setText(QStringLiteral("—"));
    m_lblMana->setText(QStringLiteral("—"));
    m_lblStrength->setText(QStringLiteral("—"));
    m_lblDexterity->setText(QStringLiteral("—"));
    m_lblIntelligence->setText(QStringLiteral("—"));
    m_lblDefense->setText(QStringLiteral("—"));
}

} // namespace RPG
