#include "JsonValue.h"
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <cctype>
#include <algorithm>

namespace RPG {

// Null sentinel
const JsonValue JsonValue::Null{};

// ---------------------------------------------------------------------------
// Getter'lar
// ---------------------------------------------------------------------------

bool JsonValue::getBool(bool def) const {
    if (m_type == Type::Bool) return m_bool;
    return def;
}

int JsonValue::getInt(int def) const {
    if (m_type == Type::Int)    return m_int;
    if (m_type == Type::Double) return static_cast<int>(m_double);
    return def;
}

double JsonValue::getDouble(double def) const {
    if (m_type == Type::Double) return m_double;
    if (m_type == Type::Int)    return static_cast<double>(m_int);
    return def;
}

std::string JsonValue::getString(const std::string& def) const {
    if (m_type == Type::String) return m_string;
    return def;
}

// ---------------------------------------------------------------------------
// Object access
// ---------------------------------------------------------------------------

bool JsonValue::hasKey(const std::string& key) const {
    if (m_type != Type::Object || !m_object) return false;
    return m_object->count(key) > 0;
}

const JsonValue& JsonValue::operator[](const std::string& key) const {
    if (m_type != Type::Object || !m_object) return Null;
    auto it = m_object->find(key);
    return (it != m_object->end()) ? it->second : Null;
}

JsonValue& JsonValue::operator[](const std::string& key) {
    if (m_type != Type::Object) {
        m_type   = Type::Object;
        m_object = std::make_shared<JsonObject>();
    }
    return (*m_object)[key];
}

// ---------------------------------------------------------------------------
// Array access
// ---------------------------------------------------------------------------

size_t JsonValue::size() const {
    if (m_type == Type::Array  && m_array)  return m_array->size();
    if (m_type == Type::Object && m_object) return m_object->size();
    return 0;
}

const JsonValue& JsonValue::at(size_t idx) const {
    if (m_type != Type::Array || !m_array || idx >= m_array->size())
        return Null;
    return (*m_array)[idx];
}

// ---------------------------------------------------------------------------
// Serialization
// ---------------------------------------------------------------------------

std::string JsonValue::indent(int level) {
    return std::string(static_cast<size_t>(level) * 2, ' ');
}

std::string JsonValue::escapeString(const std::string& s) {
    std::string out;
    out.reserve(s.size() + 4);
    out += '"';
    for (unsigned char c : s) {
        switch (c) {
        case '"':  out += "\\\""; break;
        case '\\': out += "\\\\"; break;
        case '\n': out += "\\n";  break;
        case '\r': out += "\\r";  break;
        case '\t': out += "\\t";  break;
        default:
            if (c < 0x20) {
                // control characters
                char buf[8];
                snprintf(buf, sizeof(buf), "\\u%04x", c);
                out += buf;
            } else {
                out += static_cast<char>(c);
            }
        }
    }
    out += '"';
    return out;
}

std::string JsonValue::serialize(int lvl) const {
    const std::string ind0 = indent(lvl);
    const std::string ind1 = indent(lvl + 1);

    switch (m_type) {
    case Type::Null:   return "null";
    case Type::Bool:   return m_bool ? "true" : "false";
    case Type::Int:    return std::to_string(m_int);
    case Type::Double: {
        std::ostringstream oss;
        // 6 significant digits, trim trailing zeros
        oss << std::setprecision(10) << m_double;
        return oss.str();
    }
    case Type::String: return escapeString(m_string);
    case Type::Array: {
        if (!m_array || m_array->empty()) return "[]";
        std::string result = "[\n";
        for (size_t i = 0; i < m_array->size(); ++i) {
            result += ind1 + (*m_array)[i].serialize(lvl + 1);
            if (i + 1 < m_array->size()) result += ',';
            result += '\n';
        }
        result += ind0 + ']';
        return result;
    }
    case Type::Object: {
        if (!m_object || m_object->empty()) return "{}";
        std::string result = "{\n";
        size_t i = 0;
        const size_t total = m_object->size();
        for (auto it = m_object->begin(); it != m_object->end(); ++it) {
            result += ind1 + escapeString(it->first) + ": " + it->second.serialize(lvl + 1);
            if (++i < total) result += ',';
            result += '\n';
        }
        result += ind0 + '}';
        return result;
    }
    }
    return "null";
}

// ---------------------------------------------------------------------------
// Parser
// ---------------------------------------------------------------------------

JsonValue JsonValue::parse(const std::string& jsonStr) {
    Parser p(jsonStr);
    p.skipWS();
    JsonValue result = p.parseValue();
    p.skipWS();
    // Allow trailing content to be ignored (lenient)
    return result;
}

// --- Parser methods ---

void JsonValue::Parser::skipWS() {
    while (pos < src.size() && std::isspace(static_cast<unsigned char>(src[pos])))
        ++pos;
}

char JsonValue::Parser::peek() const {
    if (pos >= src.size()) return '\0';
    return src[pos];
}

char JsonValue::Parser::consume() {
    if (pos >= src.size())
        throw JsonParseException("Unexpected end of input", pos);
    return src[pos++];
}

void JsonValue::Parser::expect(char c) {
    skipWS();
    char got = consume();
    if (got != c) {
        throw JsonParseException(
            std::string("Expected '") + c + "' got '" + got + "'", pos - 1);
    }
}

JsonValue JsonValue::Parser::parseValue() {
    skipWS();
    if (pos >= src.size())
        throw JsonParseException("Unexpected end of input", pos);

    char c = peek();
    if (c == '{')  return parseObject();
    if (c == '[')  return parseArray();
    if (c == '"')  return JsonValue(parseStringContent());
    if (c == 't' || c == 'f' || c == 'n') return parseLiteral();
    if (c == '-' || std::isdigit(static_cast<unsigned char>(c))) return parseNumber();

    throw JsonParseException(std::string("Unexpected character '") + c + "'", pos);
}

JsonValue JsonValue::Parser::parseObject() {
    expect('{');
    JsonObject obj;
    skipWS();
    if (peek() == '}') { consume(); return JsonValue(std::move(obj)); }

    while (true) {
        skipWS();
        if (peek() != '"')
            throw JsonParseException("Expected string key in object", pos);
        std::string key = parseStringContent();

        skipWS();
        expect(':');
        skipWS();
        obj[key] = parseValue();
        skipWS();

        char sep = peek();
        if (sep == '}') { consume(); break; }
        if (sep == ',') { consume(); continue; }
        throw JsonParseException("Expected ',' or '}' in object", pos);
    }
    return JsonValue(std::move(obj));
}

JsonValue JsonValue::Parser::parseArray() {
    expect('[');
    JsonArray arr;
    skipWS();
    if (peek() == ']') { consume(); return JsonValue(std::move(arr)); }

    while (true) {
        skipWS();
        arr.push_back(parseValue());
        skipWS();

        char sep = peek();
        if (sep == ']') { consume(); break; }
        if (sep == ',') { consume(); continue; }
        throw JsonParseException("Expected ',' or ']' in array", pos);
    }
    return JsonValue(std::move(arr));
}

std::string JsonValue::Parser::parseStringContent() {
    expect('"');
    std::string result;
    while (true) {
        if (pos >= src.size())
            throw JsonParseException("Unterminated string", pos);
        char c = src[pos++];
        if (c == '"') break;
        if (c == '\\') {
            if (pos >= src.size())
                throw JsonParseException("Unterminated escape", pos);
            char esc = src[pos++];
            switch (esc) {
            case '"':  result += '"';  break;
            case '\\': result += '\\'; break;
            case '/':  result += '/';  break;
            case 'n':  result += '\n'; break;
            case 'r':  result += '\r'; break;
            case 't':  result += '\t'; break;
            case 'b':  result += '\b'; break;
            case 'f':  result += '\f'; break;
            case 'u': {
                // 4-hex unicode (ASCII subset only)
                if (pos + 4 > src.size())
                    throw JsonParseException("Bad unicode escape", pos);
                std::string hex = src.substr(pos, 4);
                pos += 4;
                unsigned int cp = std::stoul(hex, nullptr, 16);
                if (cp < 0x80) {
                    result += static_cast<char>(cp);
                } else {
                    result += '?'; // simplified: non-ASCII → ?
                }
                break;
            }
            default:
                throw JsonParseException(std::string("Unknown escape \\") + esc, pos);
            }
        } else {
            result += c;
        }
    }
    return result;
}

JsonValue JsonValue::Parser::parseNumber() {
    size_t start = pos;
    bool isDouble = false;

    if (peek() == '-') ++pos;
    while (pos < src.size() && std::isdigit(static_cast<unsigned char>(src[pos]))) ++pos;
    if (pos < src.size() && src[pos] == '.') { isDouble = true; ++pos; }
    while (pos < src.size() && std::isdigit(static_cast<unsigned char>(src[pos]))) ++pos;
    if (pos < src.size() && (src[pos] == 'e' || src[pos] == 'E')) {
        isDouble = true;
        ++pos;
        if (pos < src.size() && (src[pos] == '+' || src[pos] == '-')) ++pos;
        while (pos < src.size() && std::isdigit(static_cast<unsigned char>(src[pos]))) ++pos;
    }

    std::string numStr = src.substr(start, pos - start);
    try {
        if (isDouble) {
            return JsonValue(std::stod(numStr));
        } else {
            return JsonValue(std::stoi(numStr));
        }
    } catch (...) {
        throw JsonParseException("Invalid number: " + numStr, start);
    }
}

JsonValue JsonValue::Parser::parseLiteral() {
    if (src.compare(pos, 4, "true") == 0) { pos += 4; return JsonValue(true); }
    if (src.compare(pos, 5, "false") == 0) { pos += 5; return JsonValue(false); }
    if (src.compare(pos, 4, "null") == 0) { pos += 4; return JsonValue(); }
    throw JsonParseException("Unknown literal at pos " + std::to_string(pos), pos);
}

} // namespace RPG
