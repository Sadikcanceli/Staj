#pragma once

#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include "../../common/Enums.h"

/**
 * @file NewCharacterDialog.h
 * @brief Yeni karakter oluşturma diyalog penceresi.
 */

namespace RPG {

class NewCharacterDialog : public QDialog
{
    Q_OBJECT

public:
    explicit NewCharacterDialog(QWidget* parent = nullptr);

    [[nodiscard]] QString        characterName()  const;
    [[nodiscard]] CharacterClass characterClass() const;

private slots:
    void onAccepted();

private:
    void setupUi();

    QLineEdit*   m_nameEdit   = nullptr;
    QComboBox*   m_classCombo = nullptr;
    QPushButton* m_btnOk      = nullptr;
    QPushButton* m_btnCancel  = nullptr;
};

} // namespace RPG
