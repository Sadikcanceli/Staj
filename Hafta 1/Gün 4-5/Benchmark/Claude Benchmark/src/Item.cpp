#include "Item.h"
#include "JsonValue.h"
#include "Enums.h"
#include <random>
#include <sstream>
#include <iomanip>

namespace RPG {

// ---------------------------------------------------------------------------
// UUID generator (Qt'nin QUuid'ı yerine saf C++17)
// ---------------------------------------------------------------------------
static std::string generateUuid() {
    static std::random_device rd;
    static std::mt19937_64 gen(rd());
    std::uniform_int_distribution<uint32_t> dis32;

    uint32_t d1 = dis32(gen);
    uint32_t d2 = dis32(gen);
    uint32_t d3 = (dis32(gen) & 0x0FFF) | 0x4000; // version 4
    uint32_t d4 = (dis32(gen) & 0x3FFF) | 0x8000; // variant
    uint32_t d5a = dis32(gen);
    uint16_t d5b = static_cast<uint16_t>(dis32(gen));

    std::ostringstream oss;
    oss << std::hex << std::setfill('0')
        << std::setw(8) << d1  << '-'
        << std::setw(4) << (d2 >> 16) << '-'
        << std::setw(4) << d3  << '-'
        << std::setw(4) << d4  << '-'
        << std::setw(8) << d5a
        << std::setw(4) << d5b;
    return oss.str();
}

// ---------------------------------------------------------------------------
// Item
// ---------------------------------------------------------------------------

Item::Item(ItemType type)
    : m_itemType(type)
    , m_id(generateUuid())
{}

void Item::baseToJson(JsonValue& obj) const {
    obj["id"]            = JsonValue(m_id);
    obj["type"]          = JsonValue(toString(m_itemType));
    obj["name"]          = JsonValue(m_name);
    obj["description"]   = JsonValue(m_description);
    obj["weight"]        = JsonValue(m_weight);
    obj["value"]         = JsonValue(m_value);
    obj["requiredLevel"] = JsonValue(m_requiredLevel);
    obj["rarity"]        = JsonValue(toString(m_rarity));
}

void Item::baseFromJson(const JsonValue& jv) {
    m_id           = jv["id"].getString();
    m_name         = jv["name"].getString();
    m_description  = jv["description"].getString();
    m_weight       = jv["weight"].getDouble();
    m_value        = jv["value"].getInt();
    m_requiredLevel= jv["requiredLevel"].getInt(1);
    m_rarity       = rarityFromString(jv["rarity"].getString("Common"));
}

JsonValue Item::toJson() const {
    JsonValue::JsonObject obj;
    JsonValue jv(obj);
    baseToJson(jv);
    return jv;
}

void Item::fromJson(const JsonValue& jv) {
    baseFromJson(jv);
}

} // namespace RPG
