#include "SaveLoadManager.h"
#include "CharacterFactory.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <cctype>

// Helper to trim strings
static inline void ltrim(std::string &s) {
    s.erase(s.begin(), std::find_if(s.begin(), s.end(), [](unsigned char ch) {
        return !std::isspace(ch);
    }));
}
static inline void rtrim(std::string &s) {
    s.erase(std::find_if(s.rbegin(), s.rend(), [](unsigned char ch) {
        return !std::isspace(ch);
    }).base(), s.end());
}
static inline void trim(std::string &s) {
    ltrim(s);
    rtrim(s);
}

bool SaveLoadManager::saveCharacter(std::shared_ptr<Character> character, const std::string& filepath) {
    if (!character) return false;

    std::ofstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Could not open file for writing: " << filepath << std::endl;
        return false;
    }

    file << "[Character]\n";
    auto charData = character->serialize();
    for (const auto& pair : charData) {
        file << pair.first << "=" << pair.second << "\n";
    }

    file << "\n[Inventory]\n";
    auto invData = character->getInventory()->serialize();
    for (const auto& itemData : invData) {
        bool first = true;
        for (const auto& pair : itemData) {
            if (!first) file << ";";
            file << pair.first << ":" << pair.second;
            first = false;
        }
        file << "\n";
    }

    file << "\n[Equipment]\n";
    auto eqData = character->getEquipment()->serialize();
    for (const auto& slotPair : eqData) {
        file << slotPair.first << "=";
        bool first = true;
        for (const auto& pair : slotPair.second) {
            if (!first) file << ";";
            file << pair.first << ":" << pair.second;
            first = false;
        }
        file << "\n";
    }

    file.close();
    return true;
}

std::shared_ptr<Character> SaveLoadManager::loadCharacter(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Could not open file for reading: " << filepath << std::endl;
        return nullptr;
    }

    std::string line;
    std::string currentSection = "";
    
    std::map<std::string, std::string> charData;
    std::vector<std::map<std::string, std::string>> invData;
    std::map<std::string, std::map<std::string, std::string>> eqData;

    while (std::getline(file, line)) {
        trim(line);
        if (line.empty() || line[0] == '#') continue;

        if (line[0] == '[' && line.back() == ']') {
            currentSection = line.substr(1, line.length() - 2);
            continue;
        }

        if (currentSection == "Character") {
            auto pos = line.find('=');
            if (pos != std::string::npos) {
                std::string key = line.substr(0, pos);
                std::string val = line.substr(pos + 1);
                trim(key); trim(val);
                charData[key] = val;
            }
        } 
        else if (currentSection == "Inventory" || currentSection == "Equipment") {
            std::string itemsPart = line;
            std::string eqSlot = "";
            
            if (currentSection == "Equipment") {
                auto eqPos = line.find('=');
                if (eqPos != std::string::npos) {
                    eqSlot = line.substr(0, eqPos);
                    itemsPart = line.substr(eqPos + 1);
                    trim(eqSlot); trim(itemsPart);
                } else {
                    continue;
                }
            }

            if (itemsPart.empty()) continue;

            std::map<std::string, std::string> itemMap;
            std::stringstream ss(itemsPart);
            std::string token;
            while (std::getline(ss, token, ';')) {
                auto colonPos = token.find(':');
                if (colonPos != std::string::npos) {
                    std::string key = token.substr(0, colonPos);
                    std::string val = token.substr(colonPos + 1);
                    trim(key); trim(val);
                    itemMap[key] = val;
                }
            }
            
            if (currentSection == "Inventory") {
                invData.push_back(itemMap);
            } else {
                eqData[eqSlot] = itemMap;
            }
        }
    }
    file.close();

    auto character = CharacterFactory::createCharacterFromMap(charData);
    if (character) {
        character->getInventory()->loadFromSerialized(invData);
        character->getEquipment()->loadFromSerialized(eqData);
    }

    return character;
}
