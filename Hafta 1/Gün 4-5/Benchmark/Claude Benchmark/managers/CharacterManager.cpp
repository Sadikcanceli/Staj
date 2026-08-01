#include "CharacterManager.h"
#include "../models/character/Warrior.h"
#include "../models/character/Mage.h"
#include "../models/character/Archer.h"
#include <algorithm>
#include <QDebug>

namespace RPG {

CharacterManager& CharacterManager::instance()
{
    static CharacterManager s_instance;
    return s_instance;
}

Character* CharacterManager::createCharacter(const QString& name, CharacterClass cls)
{
    if (name.trimmed().isEmpty()) {
        qWarning() << "[CharacterManager] Karakter adı boş olamaz.";
        return nullptr;
    }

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

    character->setName(name.trimmed());
    Character* raw = character.get();
    m_characters.append(std::move(character));
    return raw;
}

bool CharacterManager::addCharacter(std::unique_ptr<Character> character)
{
    if (!character) {
        qWarning() << "[CharacterManager] Null karakter eklenemez.";
        return false;
    }

    // Duplicate ID kontrolü
    const QString id = character->id();
    const bool duplicate = std::any_of(m_characters.begin(), m_characters.end(),
        [&id](const std::unique_ptr<Character>& c) {
            return c && c->id() == id;
        });

    if (duplicate) {
        qWarning() << "[CharacterManager] Duplicate ID:" << id;
        return false;
    }

    m_characters.append(std::move(character));
    return true;
}

bool CharacterManager::removeCharacter(const QString& characterId)
{
    const auto it = std::find_if(m_characters.begin(), m_characters.end(),
        [&characterId](const std::unique_ptr<Character>& c) {
            return c && c->id() == characterId;
        });

    if (it == m_characters.end()) {
        return false;
    }

    m_characters.erase(it);
    return true;
}

Character* CharacterManager::findCharacter(const QString& id) const
{
    const auto it = std::find_if(m_characters.begin(), m_characters.end(),
        [&id](const std::unique_ptr<Character>& c) {
            return c && c->id() == id;
        });

    return (it != m_characters.end()) ? it->get() : nullptr;
}

QVector<Character*> CharacterManager::allCharacters() const
{
    QVector<Character*> result;
    result.reserve(m_characters.size());
    for (const auto& c : m_characters) {
        if (c) result.append(c.get());
    }
    return result;
}

int CharacterManager::count() const
{
    return static_cast<int>(m_characters.size());
}

bool CharacterManager::isEmpty() const
{
    return m_characters.isEmpty();
}

void CharacterManager::clear()
{
    m_characters.clear();
}

} // namespace RPG
