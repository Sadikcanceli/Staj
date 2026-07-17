#include "SaveManager.h"
#include "Character.h"
#include "Warrior.h"
#include "Mage.h"
#include "Archer.h"
#include "JsonValue.h"
#include "Constants.h"
#include "Enums.h"

#include <fstream>
#include <sstream>
#include <iostream>
#include <cstdio>
#include <cstring>
#include <sys/stat.h>

// Platform uyumlu dizin işlemleri
#if defined(_WIN32)
#   include <direct.h>
#   include <io.h>
#   define MKDIR(p) _mkdir(p)
#   define STAT(p, s) _stat(p, s)
    using StatStruct = struct _stat;
#   include <windows.h>       // FindFirstFile
#else
#   include <dirent.h>
#   include <unistd.h>
#   define MKDIR(p) mkdir(p, 0755)
#   define STAT(p, s) stat(p, s)
    using StatStruct = struct stat;
#endif

namespace {

/** @return Dosya/dizin var mı? */
bool pathExists(const std::string& p) {
    StatStruct st{};
    return STAT(p.c_str(), &st) == 0;
}

/** @return Dizin oluşturuldu mu / zaten var mıydı? */
bool ensureDirectory(const std::string& dir) {
    if (pathExists(dir)) return true;
    return MKDIR(dir.c_str()) == 0;
}

/** Dizindeki .json dosyalarını listele */
std::vector<std::string> listJson(const std::string& dir) {
    std::vector<std::string> files;
#if defined(_WIN32)
    WIN32_FIND_DATAA fd;
    const std::string pattern = dir + "*.json";
    HANDLE hFind = FindFirstFileA(pattern.c_str(), &fd);
    if (hFind == INVALID_HANDLE_VALUE) return files;
    do {
        files.push_back(dir + fd.cFileName);
    } while (FindNextFileA(hFind, &fd));
    FindClose(hFind);
#else
    DIR* d = opendir(dir.c_str());
    if (!d) return files;
    struct dirent* entry;
    while ((entry = readdir(d)) != nullptr) {
        std::string fname = entry->d_name;
        if (fname.size() > 5 && fname.substr(fname.size() - 5) == ".json")
            files.push_back(dir + fname);
    }
    closedir(d);
#endif
    return files;
}

} // anonymous namespace

namespace RPG {

// ---------------------------------------------------------------------------
// Save
// ---------------------------------------------------------------------------

ValidationResult SaveManager::saveCharacter(const Character& ch,
                                             const std::string& filePath) const
{
    // data/ gibi üst dizini oluştur
    const auto sep = filePath.find_last_of("/\\");
    if (sep != std::string::npos) {
        const std::string dir = filePath.substr(0, sep + 1);
        if (!dir.empty() && !ensureDirectory(dir))
            return ValidationResult::failure("Dizin olusturulamadi: " + dir);
    }

    std::ofstream file(filePath);
    if (!file.is_open())
        return ValidationResult::failure("Dosya acilamadi: " + filePath);

    JsonValue root(JsonValue::JsonObject{});
    root["version"]   = JsonValue(std::string(Constants::JSON_VERSION));
    root["character"] = ch.toJson();

    file << root.serialize();
    file.close();

    if (!file) return ValidationResult::failure("Dosyaya yazma hatasi: " + filePath);
    return ValidationResult::success();
}

// ---------------------------------------------------------------------------
// Load
// ---------------------------------------------------------------------------

std::unique_ptr<Character> SaveManager::loadCharacter(const std::string& filePath,
                                                        ValidationResult& outResult) const
{
    // 1. Dosya varlık kontrolü
    if (!pathExists(filePath)) {
        outResult = ValidationResult::failure("Dosya bulunamadi: " + filePath);
        return nullptr;
    }

    // 2. Okuma
    std::ifstream file(filePath);
    if (!file.is_open()) {
        outResult = ValidationResult::failure("Dosya acilamadi: " + filePath);
        return nullptr;
    }

    std::ostringstream oss;
    oss << file.rdbuf();
    const std::string content = oss.str();

    // 3. JSON parse — bozuk JSON uygulamayı çökertemez
    JsonValue root;
    try {
        root = JsonValue::parse(content);
    } catch (const JsonParseException& e) {
        outResult = ValidationResult::failure(std::string("Bozuk JSON: ") + e.what());
        return nullptr;
    } catch (const std::exception& e) {
        outResult = ValidationResult::failure(std::string("Parse hatasi: ") + e.what());
        return nullptr;
    }

    // 4. Alan validasyonu
    const JsonValue& charObj = root["character"];
    outResult = validateJson(charObj);
    if (outResult.isInvalid()) return nullptr;

    // 5. Karakter sınıfına göre üretim
    const std::string cls = charObj["class"].getString();
    std::unique_ptr<Character> character;

    switch (characterClassFromString(cls)) {
    case CharacterClass::Warrior: character = std::make_unique<Warrior>(); break;
    case CharacterClass::Mage:    character = std::make_unique<Mage>();    break;
    case CharacterClass::Archer:  character = std::make_unique<Archer>();  break;
    }

    // fromJson stat'ları overwrite eder (constructor stat'ları silinir)
    character->fromJson(charObj);

    outResult = ValidationResult::success();
    return character;
}

// ---------------------------------------------------------------------------
// Dosya listeleme
// ---------------------------------------------------------------------------

std::vector<std::string> SaveManager::listSaveFiles(const std::string& directory) const {
    return listJson(directory);
}

std::string SaveManager::defaultSaveDirectory() {
    return std::string(Constants::DATA_DIR);
}

// ---------------------------------------------------------------------------
// JSON validasyon
// ---------------------------------------------------------------------------

ValidationResult SaveManager::validateJson(const JsonValue& jv) const {
    std::vector<std::string> errors;

    if (!jv.isObject())
        return ValidationResult::failure("'character' nesnesi bulunamadi.");

    if (jv["id"].getString().empty())
        errors.push_back("'id' alani eksik veya bos.");
    if (jv["name"].getString().empty())
        errors.push_back("'name' alani eksik veya bos.");
    if (!jv.hasKey("class"))
        errors.push_back("'class' alani eksik.");
    if (jv["level"].getInt(0) <= 0)
        errors.push_back("'level' alani gecersiz.");
    if (!jv["stats"].isObject())
        errors.push_back("'stats' nesnesi eksik.");

    return errors.empty() ? ValidationResult::success()
                          : ValidationResult::failure(errors);
}

} // namespace RPG
