#include "DetailPanel.h"
#include "../models/items/Item.h"
#include "../models/items/Weapon.h"
#include "../models/items/Armor.h"
#include "../models/items/Potion.h"
#include "../models/items/Accessory.h"
#include "../common/Enums.h"
#include "../common/Constants.h"

#include <QVBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QScrollArea>

namespace RPG {

DetailPanel::DetailPanel(QWidget* parent)
    : QWidget{parent}
{
    setupUi();
}

void DetailPanel::setupUi()
{
    auto* mainLayout = new QVBoxLayout{this};
    mainLayout->setContentsMargins(12, 12, 12, 12);
    mainLayout->setSpacing(10);

    auto* title = new QLabel{QStringLiteral("🔍 Eşya Detayı"), this};
    title->setObjectName(QStringLiteral("panelTitle"));
    mainLayout->addWidget(title);

    // Temel bilgiler
    auto* infoGroup   = new QGroupBox{QStringLiteral("Bilgiler"), this};
    auto* formLayout  = new QFormLayout{infoGroup};

    m_lblName      = new QLabel{QStringLiteral("—"), this};
    m_lblName->setObjectName(QStringLiteral("itemName"));
    m_lblRarity    = new QLabel{QStringLiteral("—"), this};
    m_lblType      = new QLabel{QStringLiteral("—"), this};
    m_lblReqLevel  = new QLabel{QStringLiteral("—"), this};
    m_lblWeight    = new QLabel{QStringLiteral("—"), this};
    m_lblValue     = new QLabel{QStringLiteral("—"), this};

    formLayout->addRow(QStringLiteral("İsim:"),       m_lblName);
    formLayout->addRow(QStringLiteral("Nadirlik:"),   m_lblRarity);
    formLayout->addRow(QStringLiteral("Tür:"),        m_lblType);
    formLayout->addRow(QStringLiteral("Min. Level:"), m_lblReqLevel);
    formLayout->addRow(QStringLiteral("Ağırlık:"),    m_lblWeight);
    formLayout->addRow(QStringLiteral("Değer:"),      m_lblValue);
    mainLayout->addWidget(infoGroup);

    // Açıklama
    auto* descGroup  = new QGroupBox{QStringLiteral("Açıklama"), this};
    auto* descLayout = new QVBoxLayout{descGroup};
    m_txtDescription = new QTextEdit{this};
    m_txtDescription->setReadOnly(true);
    m_txtDescription->setMaximumHeight(80);
    descLayout->addWidget(m_txtDescription);
    mainLayout->addWidget(descGroup);

    // Bonuslar
    auto* bonusGroup  = new QGroupBox{QStringLiteral("Bonuslar"), this};
    auto* bonusLayout = new QVBoxLayout{bonusGroup};
    m_txtBonuses = new QTextEdit{this};
    m_txtBonuses->setReadOnly(true);
    bonusLayout->addWidget(m_txtBonuses);
    mainLayout->addWidget(bonusGroup);

    mainLayout->addStretch();
}

void DetailPanel::setItem(std::shared_ptr<Item> item)
{
    m_item = std::move(item);
    refresh();
}

void DetailPanel::clear()
{
    m_item.reset();
    m_lblName->setText(QStringLiteral("—"));
    m_lblRarity->setText(QStringLiteral("—"));
    m_lblType->setText(QStringLiteral("—"));
    m_lblReqLevel->setText(QStringLiteral("—"));
    m_lblWeight->setText(QStringLiteral("—"));
    m_lblValue->setText(QStringLiteral("—"));
    m_txtDescription->clear();
    m_txtBonuses->clear();
    m_lblRarity->setStyleSheet(QString{});
}

void DetailPanel::refresh()
{
    if (!m_item) {
        clear();
        return;
    }

    m_lblName->setText(m_item->name());
    m_lblReqLevel->setText(QString::number(m_item->requiredLevel()));
    m_lblWeight->setText(QString{QStringLiteral("%1 kg")}.arg(m_item->weight(), 0, 'f', 1));
    m_lblValue->setText(QString{QStringLiteral("%1 💰")}.arg(m_item->value()));
    m_txtDescription->setText(m_item->description());

    // Rarity rengi
    const QString rarityStr = rarityToString(m_item->rarity());
    const QString colorHex = [&]() -> QString {
        switch (m_item->rarity()) {
        case Rarity::Common:    return QStringLiteral(Constants::COLOR_COMMON);
        case Rarity::Uncommon:  return QStringLiteral(Constants::COLOR_UNCOMMON);
        case Rarity::Rare:      return QStringLiteral(Constants::COLOR_RARE);
        case Rarity::Epic:      return QStringLiteral(Constants::COLOR_EPIC);
        case Rarity::Legendary: return QStringLiteral(Constants::COLOR_LEGENDARY);
        }
        return QStringLiteral("#ffffff");
    }();

    m_lblRarity->setText(rarityStr);
    m_lblRarity->setStyleSheet(
        QString{QStringLiteral("color: %1; font-weight: bold;")}.arg(colorHex));

    // Tür
    m_lblType->setText(itemTypeToString(m_item->itemType()));

    // Bonuslar — tip bazlı
    QString bonusText;
    switch (m_item->itemType()) {
    case ItemType::Weapon: {
        auto* w = dynamic_cast<Weapon*>(m_item.get());
        if (w) {
            bonusText += QString{QStringLiteral("⚔️ Atak Bonusu: +%1\n")}.arg(w->attackBonus());
            bonusText += QString{QStringLiteral("🎯 Kritik Şans: %1%\n")}.arg(w->criticalChance() * 100.0, 0, 'f', 1);
            bonusText += QString{QStringLiteral("⚡ Atak Hızı: %1x")}.arg(w->attackSpeed(), 0, 'f', 1);
        }
        break;
    }
    case ItemType::Armor: {
        auto* a = dynamic_cast<Armor*>(m_item.get());
        if (a) {
            bonusText += QString{QStringLiteral("🛡️ Savunma: +%1\n")}.arg(a->defenseBonus());
            bonusText += QString{QStringLiteral("✨ Büyü Direnci: +%1\n")}.arg(a->magicResistance());
            bonusText += QString{QStringLiteral("🔧 Dayanıklılık: %1")}.arg(a->durability());
        }
        break;
    }
    case ItemType::Potion: {
        auto* p = dynamic_cast<Potion*>(m_item.get());
        if (p) {
            bonusText += QString{QStringLiteral("❤️ HP Yenileme: +%1\n")}.arg(p->healAmount());
            bonusText += QString{QStringLiteral("💙 Mana Yenileme: +%1\n")}.arg(p->manaRestore());
            bonusText += QString{QStringLiteral("⏱️ Bekleme: %1 sn")}.arg(p->cooldown());
        }
        break;
    }
    case ItemType::Accessory: {
        auto* acc = dynamic_cast<Accessory*>(m_item.get());
        if (acc) {
            const Stats& b = acc->statBonuses();
            if (b.strength)     bonusText += QString{QStringLiteral("⚔️ Güç: +%1\n")}.arg(b.strength);
            if (b.dexterity)    bonusText += QString{QStringLiteral("🏹 Çeviklik: +%1\n")}.arg(b.dexterity);
            if (b.intelligence) bonusText += QString{QStringLiteral("🔮 Zeka: +%1\n")}.arg(b.intelligence);
            if (b.defense)      bonusText += QString{QStringLiteral("🛡️ Savunma: +%1\n")}.arg(b.defense);
            if (b.maxHp)        bonusText += QString{QStringLiteral("❤️ Max HP: +%1\n")}.arg(b.maxHp);
            if (b.maxMana)      bonusText += QString{QStringLiteral("💙 Max Mana: +%1\n")}.arg(b.maxMana);
            if (!acc->passiveEffect().isEmpty())
                bonusText += QString{QStringLiteral("✨ Pasif: %1")}.arg(acc->passiveEffect());
        }
        break;
    }
    }

    m_txtBonuses->setText(bonusText.trimmed().isEmpty() ? QStringLiteral("Bonus yok.") : bonusText);
}

} // namespace RPG
