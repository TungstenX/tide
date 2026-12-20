#pragma once

#include <string>
#include <unordered_map>

namespace Tide {

class TranslationManager {
public:
    TranslationManager() = default;

    static TranslationManager& instance();

    bool loadFromBinaryDir(const std::string& execPath, const std::string& lang = "en_GB");
    bool loadFile(const std::string& csvFilePath, const std::string& lang = "en_GB");
    void generateDefaultCSV(const std::string& csvFilePath);

    std::string t(const std::string& key, const std::string& fallback = "") const;
    std::string getLanguage() const { return currentLang; }

private:
    std::unordered_map<std::string, std::string> translations;
    std::string currentLang{"en_GB"};
    bool loaded{false};
};

} // namespace Tide
