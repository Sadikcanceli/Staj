#pragma once
#include <string>
#include <vector>

/**
 * @file ValidationResult.h
 * @brief Doğrulama sonucunu taşıyan value object. Qt bağımlılığı yok.
 */

namespace RPG {

class ValidationResult {
public:
    static ValidationResult success()                         { return {true, {}}; }
    static ValidationResult failure(const std::string& msg)  { return {false, {msg}}; }
    static ValidationResult failure(std::vector<std::string> msgs) { return {false, std::move(msgs)}; }

    [[nodiscard]] bool isValid()   const { return m_valid; }
    [[nodiscard]] bool isInvalid() const { return !m_valid; }
    [[nodiscard]] const std::vector<std::string>& errors() const { return m_errors; }
    [[nodiscard]] std::string firstError() const {
        return m_errors.empty() ? std::string{} : m_errors.front();
    }

private:
    ValidationResult(bool valid, std::vector<std::string> errors)
        : m_valid(valid), m_errors(std::move(errors)) {}

    bool m_valid;
    std::vector<std::string> m_errors;
};

} // namespace RPG
