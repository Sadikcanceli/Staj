#pragma once

#include <QVector>
#include <memory>
#include "../common/Enums.h"
#include "../common/ValidationResult.h"

/**
 * @file CharacterManager.h
 * @brief Karakter listesini yöneten merkezi sınıf.
 *
 * Singleton Pattern gerekçesi:
 * Uygulama genelinde tek bir karakter listesi olmalıdır. UI, save ve diğer
 * bileşenler aynı listeye erişmeli; birden fazla instance anlamsızdır.
 *
 * SRP: Yalnızca karakter CRUD ve factory sorumluluğunu taşır.
 */

namespace RPG {

class Character;

class CharacterManager
{
public:
    static CharacterManager& instance();

    CharacterManager(const CharacterManager&)            = delete;
    CharacterManager& operator=(const CharacterManager&) = delete;

    // -----------------------------------------------------------------------
    // Karakter CRUD
    // -----------------------------------------------------------------------

    /**
     * @brief Yeni bir karakter oluşturur ve listeye ekler.
     *
     * @param name  Karakter adı (boş olamaz)
     * @param cls   Karakter sınıfı
     * @return Başarıyla oluşturulmuş karakter (raw pointer, ownership manager'da)
     *         Hata durumunda nullptr
     */
    Character* createCharacter(const QString& name, CharacterClass cls);

    /**
     * @brief Dış kaynaktan (JSON) yüklenmiş bir karakteri listeye ekler.
     *        Ownership manager'a transfer edilir.
     * @return Ekleme başarılıysa true
     */
    bool addCharacter(std::unique_ptr<Character> character);

    bool removeCharacter(const QString& characterId);

    // -----------------------------------------------------------------------
    // Sorgular
    // -----------------------------------------------------------------------
    [[nodiscard]] Character*              findCharacter(const QString& id) const;
    [[nodiscard]] QVector<Character*>     allCharacters()                  const;
    [[nodiscard]] int                     count()                          const;
    [[nodiscard]] bool                    isEmpty()                        const;

    void clear();

private:
    CharacterManager() = default;

    QVector<std::unique_ptr<Character>> m_characters;
};

} // namespace RPG
