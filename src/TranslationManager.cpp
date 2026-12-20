#include "TranslationManager.hpp"
#include "ConfigManager.hpp"
#include "Terminal.hpp"
#include <fstream>
#include <sstream>
#include <filesystem>

namespace fs = std::filesystem;

namespace Tide {

TranslationManager& TranslationManager::instance() {
    static TranslationManager inst;
    return inst;
}

void TranslationManager::generateDefaultCSV(const std::string& csvFilePath) {
    std::ofstream out(csvFilePath);
    if (!out.is_open()) return;

    Terminal& term = Terminal::instance();
    std::string hamburger = term.getIcon("☰", "[=]");
    std::string wave = term.getIcon("🌊", "~");
    std::string folder = term.getIcon("📁", "+");
    std::string hammer = term.getIcon("🔨", "[B]");
    std::string gear = term.getIcon("⚙️", "*");

    out << "KEY,LANGUAGE,TRANSLATION\n";
    out << "HEADER_TITLE,en_GB,\" " << hamburger << " | " << wave << " T:IDE$ | [Ctrl+B] Build | [Ctrl+S] Save | [Ctrl+Q] Quit | [Alt+\\\\] Menu \"\n";
    out << "PROJECT_EXPLORER,en_GB,\"" << folder << " PROJECT\"\n";
    out << "BUILD_OUTPUT,en_GB,\"" << hammer << " BUILD OUTPUT (Terminal Block)\"\n";
    out << "MENU_FILE,en_GB,\"File >\"\n";
    out << "MENU_EDIT,en_GB,\"Edit >\"\n";
    out << "MENU_VIEW,en_GB,\"View >\"\n";
    out << "MENU_BUILD,en_GB,\"Build >\"\n";
    out << "MENU_HELP,en_GB,\"Help >\"\n";
    out << "SUBMENU_NEW,en_GB,\"New >\"\n";
    out << "SUBMENU_OPEN,en_GB,\"" << folder << " Open ...\"\n";
    out << "SUBMENU_RECENT,en_GB,\"Recent Projects >\"\n";
    out << "SUBMENU_CLOSE,en_GB,\"Close Project\"\n";
    out << "SUBMENU_SETTINGS,en_GB,\"" << gear << " Settings...\"\n";
    out << "SUBMENU_EXIT,en_GB,\"Exit\"\n";
    out << "NEW_PROJECT,en_GB,\"Project...\"\n";
    out << "NEW_FILE,en_GB,\"File...\"\n";
    out << "NEW_CPP,en_GB,\"C/CPP File...\"\n";
    out << "NEW_H,en_GB,\"H File...\"\n";
    out << "NEW_DIR,en_GB,\"Directory...\"\n";
    out << "STATUS_READY,en_GB,\"Ready\"\n";
    out << "STATUS_MODIFIED,en_GB,\"[MODIFIED]\"\n";
    out << "STATUS_SAVED,en_GB,\"[SAVED]\"\n";
}

bool TranslationManager::loadFromBinaryDir(const std::string& execPath, const std::string& lang) {
    std::string binDir = ConfigManager::resolveBinaryDir(execPath);
    std::string csvPath = binDir + "/Translations.csv";

    if (!fs::exists(csvPath)) {
        generateDefaultCSV(csvPath);
    }
    return loadFile(csvPath, lang);
}

bool TranslationManager::loadFile(const std::string& csvFilePath, const std::string& lang) {
    std::ifstream file(csvFilePath);
    if (!file.is_open()) return false;

    currentLang = lang;
    translations.clear();
    std::string line;

    // Header line
    if (!std::getline(file, line)) return false;

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string key, itemLang, text;

        if (std::getline(ss, key, ',') && std::getline(ss, itemLang, ',')) {
            std::getline(ss, text);

            // Trim quotes if enclosed
            if (text.size() >= 2 && text.front() == '"' && text.back() == '"') {
                text = text.substr(1, text.size() - 2);
            }

            // Unescape escaped quotes or backslashes
            size_t pos = 0;
            while ((pos = text.find("\\\"", pos)) != std::string::npos) {
                text.replace(pos, 2, "\"");
                pos += 1;
            }

            if (itemLang == lang || itemLang == "en_GB") {
                translations[key] = text;
            }
        }
    }

    loaded = true;
    return true;
}

std::string TranslationManager::t(const std::string& key, const std::string& fallback) const {
    auto it = translations.find(key);
    if (it != translations.end()) {
        return it->second;
    }
    return fallback.empty() ? key : fallback;
}

} // namespace Tide
