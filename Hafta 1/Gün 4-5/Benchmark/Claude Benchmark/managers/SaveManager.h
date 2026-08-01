#pragma once

#include <QString>
#include <memory>
#include "../common/ValidationResult.h"

/**
 * @file SaveManager.h
 * @brief JSON tabanlı karakter kayıt/yükleme ve validasyon sistemi.
 *
 * SRP: Yalnızca serializasyon ve dosya I/O sorumluluğunu taşır.
 *      Bozuk JSON durumunda uygulama çökmez; ValidationResult döner.
 */

namespace RPG {

class Character;

class SaveManager
{
public:
    SaveManager() = default;

    /**
     * @brief Karakteri JSON formatında belirtilen dosya yoluna kaydeder.
     *
     * @param character Kaydedilecek karakter
     * @param filePath  Çıktı dosya yolu (.json uzantısı önerilir)
     * @return Başarı veya hata mesajı
     */
    [[nodiscard]] ValidationResult saveCharacter(const Character& character,
                                                  const QString& filePath) const;

    /**
     * @brief JSON dosyasından karakter yükler.
     *
     * Validasyon adımları:
     * 1. Dosya var mı?
     * 2. Okunabilir mi?
     * 3. Geçerli JSON mu?
     * 4. Gerekli alanlar mevcut mu?
     * 5. Karakter sınıfı geçerli mi?
     *
     * @return Başarıyla yüklenen karakter veya nullptr (hata mesajı loglanır)
     */
    [[nodiscard]] std::unique_ptr<Character> loadCharacter(const QString& filePath,
                                                            ValidationResult& outResult) const;

    /**
     * @brief Kayıt dizinindeki tüm .json dosyalarını listeler.
     */
    [[nodiscard]] QStringList listSaveFiles(const QString& directory) const;

    /**
     * @brief Varsayılan kayıt dizini yolunu döndürür.
     *        Platform bağımsız: uygulama dizini altında json/characters/
     */
    [[nodiscard]] static QString defaultSaveDirectory();

private:
    /**
     * @brief JSON nesnesinin zorunlu karakter alanlarını kontrol eder.
     */
    [[nodiscard]] ValidationResult validateCharacterJson(const QJsonObject& json) const;
};

} // namespace RPG
