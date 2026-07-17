#include "NewCharacterDialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QDialogButtonBox>
#include <QMessageBox>

namespace RPG {

NewCharacterDialog::NewCharacterDialog(QWidget* parent)
    : QDialog{parent}
{
    setupUi();
    setWindowTitle(QStringLiteral("Yeni Karakter Oluştur"));
    setModal(true);
    setMinimumWidth(320);
}

void NewCharacterDialog::setupUi()
{
    auto* layout = new QVBoxLayout{this};
    layout->setSpacing(12);
    layout->setContentsMargins(20, 20, 20, 20);

    // Başlık
    auto* title = new QLabel{QStringLiteral("⚔️ Yeni Kahraman"), this};
    title->setObjectName(QStringLiteral("dialogTitle"));
    title->setAlignment(Qt::AlignCenter);
    layout->addWidget(title);

    // Form
    auto* form = new QFormLayout{};

    m_nameEdit = new QLineEdit{this};
    m_nameEdit->setPlaceholderText(QStringLiteral("Karakter adını girin..."));
    m_nameEdit->setMaxLength(30);
    form->addRow(QStringLiteral("Ad:"), m_nameEdit);

    m_classCombo = new QComboBox{this};
    m_classCombo->addItem(QStringLiteral("⚔️  Warrior — Güçlü ve dayanıklı"), QVariant::fromValue(0));
    m_classCombo->addItem(QStringLiteral("🔮  Mage   — Yüksek büyü gücü"),    QVariant::fromValue(1));
    m_classCombo->addItem(QStringLiteral("🏹  Archer — Hızlı ve çevik"),       QVariant::fromValue(2));
    form->addRow(QStringLiteral("Sınıf:"), m_classCombo);

    layout->addLayout(form);

    // Butonlar
    auto* buttonBox = new QDialogButtonBox{QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this};
    buttonBox->button(QDialogButtonBox::Ok)->setText(QStringLiteral("Oluştur"));
    buttonBox->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("İptal"));

    connect(buttonBox, &QDialogButtonBox::accepted, this, &NewCharacterDialog::onAccepted);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    layout->addWidget(buttonBox);
}

void NewCharacterDialog::onAccepted()
{
    if (m_nameEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("Hata"),
                             QStringLiteral("Karakter adı boş olamaz."));
        return;
    }
    accept();
}

QString NewCharacterDialog::characterName() const
{
    return m_nameEdit->text().trimmed();
}

CharacterClass NewCharacterDialog::characterClass() const
{
    switch (m_classCombo->currentIndex()) {
    case 1: return CharacterClass::Mage;
    case 2: return CharacterClass::Archer;
    default: return CharacterClass::Warrior;
    }
}

} // namespace RPG
