#include "SaveManager.h"
#include "../models/character/Character.h"
#include "../models/character/Warrior.h"
#include "../models/character/Mage.h"
#include "../models/character/Archer.h"
#include "../common/Constants.h"
#include "../common/Enums.h"

#include <QFile>
#include <QDir>
#include <QJsonDocument>
#include <QJsonObject>
#include <QCoreApplication>
#include <QStringList>
#include <QDebug>

namespace RPG {

ValidationResult SaveManager::saveCharacter(const Character& character,
                                             const QString& filePath) const
{
    // Dizin yoksa oluştur
    const QFileInfo info{filePath};
    if (!QDir{}.mkpath(info.absolutePath())) {
        return ValidationResult::failure(
            QString{QStringLiteral("Kayıt dizini oluşturulamadı: %1")}.arg(info.absolutePath()));
    }

    QFile file{filePath};
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        return ValidationResult::failure(
            QString{QStringLiteral("Dosya yazılamadı: %1 — %2")}.arg(filePath, file.errorString()));
    }

    QJsonObject root;
    root[QStringLiteral("version")]   = QStringLiteral(Constants::JSON_VERSION);
    root[QStringLiteral("character")] = character.toJson();

    const QJsonDocument doc{root};
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();

    qInfo() << "[SaveManager] Kaydedildi:" << filePath;
    return ValidationResult::success();
}

std::unique_ptr<Character> SaveManager::loadCharacter(const QString& filePath,
                                                        ValidationResult& outResult) const
{
    // 1. Dosya varlık kontrolü
    if (!QFile::exists(filePath)) {
        outResult = ValidationResult::failure(
            QString{QStringLiteral("Dosya bulunamadı: %1")}.arg(filePath));
        return nullptr;
    }

    QFile file{filePath};
    // 2. Okunabilirlik kontrolü
    if (!file.open(QIODevice::ReadOnly)) {
        outResult = ValidationResult::failure(
            QString{QStringLiteral("Dosya okunamadı: %1")}.arg(file.errorString()));
        return nullptr;
    }

    const QByteArray data = file.readAll();
    file.close();

    // 3. JSON parse kontrolü
    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(data, &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        outResult = ValidationResult::failure(
            QString{QStringLiteral("Bozuk JSON: %1 (offset %2)")}.arg(
                parseError.errorString()).arg(parseError.offset));
        return nullptr;
    }

    if (!doc.isObject()) {
        outResult = ValidationResult::failure(
            QStringLiteral("JSON kök nesne değil."));
        return nullptr;
    }

    const QJsonObject root = doc.object();
    const QJsonObject charObj = root[QStringLiteral("character")].toObject();

    // 4. Alan validasyonu
    outResult = validateCharacterJson(charObj);
    if (outResult.isInvalid()) {
        return nullptr;
    }

    // 5. Karakter sınıfına göre doğru nesneyi üret
    const QString classStr = charObj[QStringLiteral("class")].toString();
    const CharacterClass cls = characterClassFromString(classStr);

    std::unique_ptr<Character> character;
    switch (cls) {
    case CharacterClass::Warrior:
        character = std::make_unique<Warrior>();
        break;
    case CharacterClass::Mage:
        character = std::make_unique<Mage>();
        break;
    case CharacterClass::Archer:
        character = std::make_unique<Archer>();
        break;
    }

    // Stats'ı sıfırla (constructor'da başlangıç statları ekleniyor, override yapacağız)
    character->fromJson(charObj);

    qInfo() << "[SaveManager] Yüklendi:" << filePath;
    outResult = ValidationResult::success();
    return character;
}

QStringList SaveManager::listSaveFiles(const QString& directory) const
{
    QDir dir{directory};
    if (!dir.exists()) return {};

    const QStringList filters = {QStringLiteral("*.json")};
    return dir.entryList(filters, QDir::Files, QDir::Time);
}

QString SaveManager::defaultSaveDirectory()
{
    return QCoreApplication::applicationDirPath()
           + QStringLiteral("/json/characters/");
}

ValidationResult SaveManager::validateCharacterJson(const QJsonObject& json) const
{
    QStringList errors;

    if (!json.contains(QStringLiteral("id")) || json[QStringLiteral("id")].toString().isEmpty())
        errors << QStringLiteral("'id' alanı eksik veya boş.");

    if (!json.contains(QStringLiteral("name")) || json[QStringLiteral("name")].toString().isEmpty())
        errors << QStringLiteral("'name' alanı eksik veya boş.");

    if (!json.contains(QStringLiteral("class")))
        errors << QStringLiteral("'class' alanı eksik.");

    if (!json.contains(QStringLiteral("level")) || json[QStringLiteral("level")].toInt(0) <= 0)
        errors << QStringLiteral("'level' alanı geçersiz.");

    if (!json.contains(QStringLiteral("stats")) || !json[QStringLiteral("stats")].isObject())
        errors << QStringLiteral("'stats' nesnesi eksik.");

    if (!errors.isEmpty()) {
        return ValidationResult::failure(errors);
    }
    return ValidationResult::success();
}

} // namespace RPG
