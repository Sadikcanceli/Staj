#pragma once

#include <QString>
#include <QStringList>

/**
 * @file ValidationResult.h
 * @brief Doğrulama sonucunu tutan value object.
 *
 * Hata durumunu bool ile değil, anlamlı bir nesneyle taşımak için kullanılır.
 * Bu sayede fonksiyonlar hem başarı/başarısızlık hem de hata mesajı döndürebilir.
 */

namespace RPG {

class ValidationResult
{
public:
    // Başarılı sonuç oluşturur
    static ValidationResult success()
    {
        return ValidationResult{true, {}};
    }

    // Tek hata mesajıyla başarısız sonuç oluşturur
    static ValidationResult failure(const QString& message)
    {
        return ValidationResult{false, {message}};
    }

    // Birden fazla hata mesajıyla başarısız sonuç oluşturur
    static ValidationResult failure(const QStringList& messages)
    {
        return ValidationResult{false, messages};
    }

    [[nodiscard]] bool isValid()              const { return m_valid; }
    [[nodiscard]] bool isInvalid()            const { return !m_valid; }
    [[nodiscard]] QStringList errors()        const { return m_errors; }
    [[nodiscard]] QString firstError()        const
    {
        return m_errors.isEmpty() ? QString{} : m_errors.first();
    }

private:
    ValidationResult(bool valid, QStringList errors)
        : m_valid{valid}, m_errors{std::move(errors)} {}

    bool        m_valid;
    QStringList m_errors;
};

} // namespace RPG
