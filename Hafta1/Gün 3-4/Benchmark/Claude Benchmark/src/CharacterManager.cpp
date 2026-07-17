#include "CharacterManager.h"
#include "Character.h"
#include "Warrior.h"
#include "Mage.h"
#include "Archer.h"
#include <algorithm>
#include <iostream>

namespace RPG {

CharacterManager& CharacterManager::instance() {
    static CharacterManager s;
    return s;
}

Character* CharacterManager::createCharacter(const std::string& name, CharacterClass cls) {
    if (name.empty()) { std::cerr << "[CharacterManager] Karakter adi bos olamaz.\n"; return nullptr; }

    std::unique_ptr<Character> ch;
    switch (cls) {
    case CharacterClass::Warrior: ch = std::make_unique<Warrior>(); break;
    case CharacterClass::Mage:    ch = std::make_unique<Mage>();    break;
    case CharacterClass::Archer:  ch = std::make_unique<Archer>();  break;
    }
    ch->setName(name);
    Character* raw = ch.get();
    m_characters.push_back(std::move(ch));
    return raw;
}

bool CharacterManager::addCharacter(std::unique_ptr<Character> ch) {
    if (!ch) return false;
    // Duplicate ID kontrolü
    const std::string id = ch->id();
    bool dup = std::any_of(m_characters.begin(), m_characters.end(),
        [&id](const std::unique_ptr<Character>& c) { return c && c->id() == id; });
    if (dup) { std::cerr << "[CharacterManager] Duplicate ID: " << id << '\n'; return false; }
    m_characters.push_back(std::move(ch));
    return true;
}

bool CharacterManager::removeCharacter(const std::string& id) {
    auto it = std::find_if(m_characters.begin(), m_characters.end(),
        [&id](const std::unique_ptr<Character>& c) { return c && c->id() == id; });
    if (it == m_characters.end()) return false;
    m_characters.erase(it);
    return true;
}

Character* CharacterManager::findCharacter(const std::string& id) const {
    auto it = std::find_if(m_characters.begin(), m_characters.end(),
        [&id](const std::unique_ptr<Character>& c) { return c && c->id() == id; });
    return (it != m_characters.end()) ? it->get() : nullptr;
}

std::vector<Character*> CharacterManager::allCharacters() const {
    std::vector<Character*> result;
    result.reserve(m_characters.size());
    for (const auto& c : m_characters)
        if (c) result.push_back(c.get());
    return result;
}

int  CharacterManager::count()   const { return static_cast<int>(m_characters.size()); }
bool CharacterManager::isEmpty() const { return m_characters.empty(); }
void CharacterManager::clear()         { m_characters.clear(); }

} // namespace RPG
