#include "TranslationManager.hpp"
#include <cassert>
#include <iostream>
#include <fstream>
#include <filesystem>

int main() {
    std::cout << "[UNIT TEST] TranslationManager Testing..." << std::endl;
    Tide::TranslationManager tm;

    // 1. Generate & load mock Translations.csv
    std::string testCSV = "/tmp/test_Translations.csv";
    tm.generateDefaultCSV(testCSV);

    bool loaded = tm.loadFile(testCSV, "en_GB");
    assert(loaded);

    assert(tm.t("PROJECT_EXPLORER") == "📁 PROJECT");
    assert(tm.t("SUBMENU_OPEN") == "📁 Open ...");
    assert(tm.t("SUBMENU_SETTINGS") == "⚙️ Settings...");
    assert(tm.t("NEW_PROJECT") == "Project...");
    assert(tm.t("NON_EXISTENT_KEY", "Fallback String") == "Fallback String");

    std::filesystem::remove(testCSV);

    std::cout << "  ✓ TranslationManager Unit Tests Passed!" << std::endl;
    return 0;
}
