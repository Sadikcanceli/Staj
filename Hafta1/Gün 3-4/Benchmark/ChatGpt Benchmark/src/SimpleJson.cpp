#include "SimpleJson.h"

#include <cctype>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace rpg::json {
namespace {

std::string escapeString(const std::string& input)
{
    std::ostringstream out;
    for (char ch : input) {
        switch (ch) {
        case '"': out << "\\\""; break;
        case '\\': out << "\\\\"; break;
        case '\b': out << "\\b"; break;
        case '\f': out << "\\f"; break;
        case '\n': out << "\\n"; break;
        case '\r': out << "\\r"; break;
        case '\t': out << "\\t"; break;
        default:
            if (static_cast<unsigned char>(ch) < 0x20) {
                out << "\\u" << std::hex << std::setw(4) << std::setfill('0') << static_cast<int>(ch);
            } else {
                out << ch;
            }
        }
    }
    return out.str();
}

std::string spaces(int count)
{
    return std::string(static_cast<std::size_t>(count), ' ');
}

class Parser {
public:
    explicit Parser(const std::string& text)
        : text_(text)
    {
    }

    bool parse(Value& out, std::string& error)
    {
        try {
            skipWhitespace();
            out = parseValue();
            skipWhitespace();
            if (pos_ != text_.size()) {
                throw std::runtime_error("Unexpected trailing characters.");
            }
            return true;
        } catch (const std::exception& ex) {
            error = ex.what();
            return false;
        }
    }

private:
    Value parseValue()
    {
        if (pos_ >= text_.size()) {
            throw std::runtime_error("Unexpected end of JSON.");
        }

        const char ch = text_[pos_];
        if (ch == 'n') {
            consumeLiteral("null");
            return Value();
        }
        if (ch == 't') {
            consumeLiteral("true");
            return Value(true);
        }
        if (ch == 'f') {
            consumeLiteral("false");
            return Value(false);
        }
        if (ch == '"') {
            return Value(parseString());
        }
        if (ch == '[') {
            return Value(parseArray());
        }
        if (ch == '{') {
            return Value(parseObject());
        }
        if (ch == '-' || std::isdigit(static_cast<unsigned char>(ch))) {
            return Value(parseNumber());
        }
        throw std::runtime_error("Unexpected JSON token.");
    }

    Value::Array parseArray()
    {
        expect('[');
        skipWhitespace();
        Value::Array array;
        if (match(']')) {
            return array;
        }

        while (true) {
            skipWhitespace();
            array.push_back(parseValue());
            skipWhitespace();
            if (match(']')) {
                break;
            }
            expect(',');
        }
        return array;
    }

    Value::Object parseObject()
    {
        expect('{');
        skipWhitespace();
        Value::Object object;
        if (match('}')) {
            return object;
        }

        while (true) {
            skipWhitespace();
            if (pos_ >= text_.size() || text_[pos_] != '"') {
                throw std::runtime_error("Object key must be a string.");
            }
            const std::string key = parseString();
            skipWhitespace();
            expect(':');
            skipWhitespace();
            object[key] = parseValue();
            skipWhitespace();
            if (match('}')) {
                break;
            }
            expect(',');
        }
        return object;
    }

    std::string parseString()
    {
        expect('"');
        std::string result;
        while (pos_ < text_.size()) {
            const char ch = text_[pos_++];
            if (ch == '"') {
                return result;
            }
            if (ch != '\\') {
                result.push_back(ch);
                continue;
            }
            if (pos_ >= text_.size()) {
                throw std::runtime_error("Invalid string escape.");
            }
            const char escaped = text_[pos_++];
            switch (escaped) {
            case '"': result.push_back('"'); break;
            case '\\': result.push_back('\\'); break;
            case '/': result.push_back('/'); break;
            case 'b': result.push_back('\b'); break;
            case 'f': result.push_back('\f'); break;
            case 'n': result.push_back('\n'); break;
            case 'r': result.push_back('\r'); break;
            case 't': result.push_back('\t'); break;
            default: throw std::runtime_error("Unsupported string escape.");
            }
        }
        throw std::runtime_error("Unterminated string.");
    }

    double parseNumber()
    {
        const std::size_t start = pos_;
        if (text_[pos_] == '-') {
            ++pos_;
        }
        while (pos_ < text_.size() && std::isdigit(static_cast<unsigned char>(text_[pos_]))) {
            ++pos_;
        }
        if (pos_ < text_.size() && text_[pos_] == '.') {
            ++pos_;
            while (pos_ < text_.size() && std::isdigit(static_cast<unsigned char>(text_[pos_]))) {
                ++pos_;
            }
        }
        return std::stod(text_.substr(start, pos_ - start));
    }

    void consumeLiteral(const std::string& literal)
    {
        if (text_.compare(pos_, literal.size(), literal) != 0) {
            throw std::runtime_error("Invalid JSON literal.");
        }
        pos_ += literal.size();
    }

    bool match(char expected)
    {
        if (pos_ < text_.size() && text_[pos_] == expected) {
            ++pos_;
            return true;
        }
        return false;
    }

    void expect(char expected)
    {
        if (!match(expected)) {
            throw std::runtime_error(std::string("Expected '") + expected + "'.");
        }
    }

    void skipWhitespace()
    {
        while (pos_ < text_.size() && std::isspace(static_cast<unsigned char>(text_[pos_]))) {
            ++pos_;
        }
    }

    const std::string& text_;
    std::size_t pos_ = 0;
};

} // namespace

Value::Value()
    : type_(Type::Null)
{
}

Value::Value(bool value)
    : type_(Type::Bool)
    , boolValue_(value)
{
}

Value::Value(double value)
    : type_(Type::Number)
    , numberValue_(value)
{
}

Value::Value(std::string value)
    : type_(Type::String)
    , stringValue_(std::move(value))
{
}

Value::Value(Array value)
    : type_(Type::Array)
    , arrayValue_(std::move(value))
{
}

Value::Value(Object value)
    : type_(Type::Object)
    , objectValue_(std::move(value))
{
}

Value::Type Value::type() const { return type_; }
bool Value::isNull() const { return type_ == Type::Null; }
bool Value::isBool() const { return type_ == Type::Bool; }
bool Value::isNumber() const { return type_ == Type::Number; }
bool Value::isString() const { return type_ == Type::String; }
bool Value::isArray() const { return type_ == Type::Array; }
bool Value::isObject() const { return type_ == Type::Object; }
bool Value::asBool() const { return boolValue_; }
double Value::asNumber() const { return numberValue_; }
const std::string& Value::asString() const { return stringValue_; }
const Value::Array& Value::asArray() const { return arrayValue_; }
const Value::Object& Value::asObject() const { return objectValue_; }
Value::Array& Value::asArray() { return arrayValue_; }
Value::Object& Value::asObject() { return objectValue_; }

std::string Value::stringify(int indent) const
{
    std::ostringstream out;
    switch (type_) {
    case Type::Null:
        out << "null";
        break;
    case Type::Bool:
        out << (boolValue_ ? "true" : "false");
        break;
    case Type::Number:
        out << std::setprecision(15) << numberValue_;
        break;
    case Type::String:
        out << '"' << escapeString(stringValue_) << '"';
        break;
    case Type::Array: {
        out << "[";
        if (!arrayValue_.empty()) {
            out << "\n";
            for (std::size_t i = 0; i < arrayValue_.size(); ++i) {
                out << spaces(indent + 2) << arrayValue_[i].stringify(indent + 2);
                if (i + 1 < arrayValue_.size()) {
                    out << ",";
                }
                out << "\n";
            }
            out << spaces(indent);
        }
        out << "]";
        break;
    }
    case Type::Object: {
        out << "{";
        if (!objectValue_.empty()) {
            out << "\n";
            std::size_t index = 0;
            for (const auto& entry : objectValue_) {
                out << spaces(indent + 2) << '"' << escapeString(entry.first) << "\": " << entry.second.stringify(indent + 2);
                if (++index < objectValue_.size()) {
                    out << ",";
                }
                out << "\n";
            }
            out << spaces(indent);
        }
        out << "}";
        break;
    }
    }
    return out.str();
}

bool parse(const std::string& text, Value& out, std::string& error)
{
    Parser parser(text);
    return parser.parse(out, error);
}

} // namespace rpg::json
