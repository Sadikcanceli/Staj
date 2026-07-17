#pragma once

#include <string>
#include <vector>
#include <map>
#include <memory>
#include <stdexcept>

/**
 * @file JsonValue.h
 * @brief Harici kütüphane kullanmadan sıfırdan yazılmış JSON value sistemi.
 *
 * Desteklenen tipler: Null, Bool, Int, Double, String, Array, Object
 * - serialize()  : JsonValue → JSON string (pretty print destekli)
 * - parse()      : JSON string → JsonValue (recursive descent parser)
 *
 * Hata yönetimi: Bozuk JSON, JsonParseException fırlatır; uygulama çökmez.
 */

namespace RPG {

class JsonParseException : public std::runtime_error {
public:
    explicit JsonParseException(const std::string& msg, size_t pos = 0)
        : std::runtime_error("JSON parse error at pos " + std::to_string(pos) + ": " + msg)
        , m_pos(pos) {}
    size_t position() const { return m_pos; }
private:
    size_t m_pos;
};

class JsonValue {
public:
    enum class Type { Null, Bool, Int, Double, String, Array, Object };
    using JsonArray  = std::vector<JsonValue>;
    using JsonObject = std::map<std::string, JsonValue>;

    // -----------------------------------------------------------------------
    // Constructors
    // -----------------------------------------------------------------------
    JsonValue()                         : m_type(Type::Null)   {}
    explicit JsonValue(bool b)          : m_type(Type::Bool),   m_bool(b)          {}
    explicit JsonValue(int i)           : m_type(Type::Int),    m_int(i)           {}
    explicit JsonValue(double d)        : m_type(Type::Double), m_double(d)        {}
    explicit JsonValue(const std::string& s) : m_type(Type::String), m_string(s)  {}
    explicit JsonValue(std::string&& s) : m_type(Type::String), m_string(std::move(s)) {}
    explicit JsonValue(const char* s)   : m_type(Type::String), m_string(s ? s : "") {}
    explicit JsonValue(const JsonArray& a)
        : m_type(Type::Array),  m_array(std::make_shared<JsonArray>(a))  {}
    explicit JsonValue(JsonArray&& a)
        : m_type(Type::Array),  m_array(std::make_shared<JsonArray>(std::move(a))) {}
    explicit JsonValue(const JsonObject& o)
        : m_type(Type::Object), m_object(std::make_shared<JsonObject>(o)) {}
    explicit JsonValue(JsonObject&& o)
        : m_type(Type::Object), m_object(std::make_shared<JsonObject>(std::move(o))) {}

    // -----------------------------------------------------------------------
    // Type checks
    // -----------------------------------------------------------------------
    [[nodiscard]] Type type()     const { return m_type; }
    [[nodiscard]] bool isNull()   const { return m_type == Type::Null;   }
    [[nodiscard]] bool isBool()   const { return m_type == Type::Bool;   }
    [[nodiscard]] bool isInt()    const { return m_type == Type::Int;    }
    [[nodiscard]] bool isDouble() const { return m_type == Type::Double || m_type == Type::Int; }
    [[nodiscard]] bool isString() const { return m_type == Type::String; }
    [[nodiscard]] bool isArray()  const { return m_type == Type::Array;  }
    [[nodiscard]] bool isObject() const { return m_type == Type::Object; }

    // -----------------------------------------------------------------------
    // Value getters (with safe defaults)
    // -----------------------------------------------------------------------
    [[nodiscard]] bool        getBool(bool def = false)          const;
    [[nodiscard]] int         getInt(int def = 0)                const;
    [[nodiscard]] double      getDouble(double def = 0.0)        const;
    [[nodiscard]] std::string getString(const std::string& def = "") const;

    [[nodiscard]] const JsonObject* getObject() const { return m_object.get(); }
    [[nodiscard]] const JsonArray*  getArray()  const { return m_array.get(); }

    // -----------------------------------------------------------------------
    // Object access
    // -----------------------------------------------------------------------
    [[nodiscard]] bool hasKey(const std::string& key) const;
    const JsonValue& operator[](const std::string& key) const;
          JsonValue& operator[](const std::string& key);

    // -----------------------------------------------------------------------
    // Array access
    // -----------------------------------------------------------------------
    [[nodiscard]] size_t size() const;
    const JsonValue& at(size_t idx) const;

    // -----------------------------------------------------------------------
    // Serialization / Deserialization
    // -----------------------------------------------------------------------
    [[nodiscard]] std::string serialize(int indentLevel = 0) const;

    /**
     * @brief JSON string'i parse eder.
     * @throws JsonParseException Bozuk JSON durumunda
     */
    static JsonValue parse(const std::string& jsonStr);

    // Null sentinel (missing key için)
    static const JsonValue Null;

private:
    Type        m_type   = Type::Null;
    bool        m_bool   = false;
    int         m_int    = 0;
    double      m_double = 0.0;
    std::string m_string;
    std::shared_ptr<JsonArray>  m_array;
    std::shared_ptr<JsonObject> m_object;

    // -----------------------------------------------------------------------
    // Recursive descent parser
    // -----------------------------------------------------------------------
    struct Parser {
        const std::string& src;
        size_t pos = 0;

        explicit Parser(const std::string& s) : src(s) {}

        void        skipWS();
        char        peek()  const;
        char        consume();
        void        expect(char c);

        JsonValue   parseValue();
        JsonValue   parseObject();
        JsonValue   parseArray();
        std::string parseStringContent();
        JsonValue   parseNumber();
        JsonValue   parseLiteral(); // true / false / null
    };

    // Serialize helpers
    static std::string escapeString(const std::string& s);
    static std::string indent(int level);
};

} // namespace RPG
