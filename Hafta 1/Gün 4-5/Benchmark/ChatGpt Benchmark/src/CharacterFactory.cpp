#include "CharacterFactory.h"

#include <atomic>
#include <chrono>
#include <sstream>
#include <utility>

namespace rpg {
namespace {

std::atomic<unsigned long long> sequence{0};

} // namespace

std::unique_ptr<Character> CharacterFactory::create(CharacterClass characterClass, const std::string& name)
{
    const std::string id = createId("char");
    switch (characterClass) {
    case CharacterClass::Warrior:
        return std::make_unique<Warrior>(id, name);
    case CharacterClass::Mage:
        return std::make_unique<Mage>(id, name);
    case CharacterClass::Archer:
        return std::make_unique<Archer>(id, name);
    }
    return std::make_unique<Warrior>(id, name);
}

void CharacterFactory::addStarterItems(Character& character)
{
    character.inventory().addItem(std::make_unique<Weapon>(
        createId("item"), "Iron Training Sword", "A balanced starter blade.", 4.2, 35, 1, Rarity::Common, 4, Stats{0, 0, 1, 0, 0, 0}));
    character.inventory().addItem(std::make_unique<Armor>(
        createId("item"), "Leather Chestguard", "Light armor suitable for travel.", 6.5, 45, 1, Rarity::Common, EquipmentSlot::Chest, 3, Stats{5, 0, 0, 1, 0, 0}));
    character.inventory().addItem(std::make_unique<Potion>(
        createId("item"), "Minor Healing Potion", "Restores a modest amount of HP.", 0.3, 15, 1, Rarity::Common, 35, 0));
    character.inventory().addItem(std::make_unique<Accessory>(
        createId("item"), "Apprentice Ring", "A simple ring with a faint magical pulse.", 0.1, 60, 1, Rarity::Uncommon, EquipmentSlot::Ring1, Stats{0, 8, 0, 0, 2, 0}));
    character.inventory().addItem(std::make_unique<Armor>(
        createId("item"), "Veteran Helmet", "A sturdy helmet reserved for experienced heroes.", 2.8, 120, 3, Rarity::Rare, EquipmentSlot::Helmet, 5, Stats{10, 0, 1, 0, 0, 1}));
}

std::string CharacterFactory::createId(const std::string& prefix)
{
    const auto now = std::chrono::steady_clock::now().time_since_epoch().count();
    std::ostringstream out;
    out << prefix << "-" << now << "-" << sequence.fetch_add(1);
    return out.str();
}

} // namespace rpg
