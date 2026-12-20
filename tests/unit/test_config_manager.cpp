#include "ConfigManager.hpp"
#include <cassert>
#include <iostream>
#include <fstream>
#include <filesystem>

int main() {
    std::cout << "[UNIT TEST] ConfigManager Testing..." << std::endl;
    Tide::ConfigManager config;

    // 1. Create a mock config.conf
    std::string testConfig = "/tmp/tide_test_config.conf";
    {
        std::ofstream out(testConfig);
        out << "# Tide Configuration\n";
        out << "build_command = make -j4\n";
        out << "tab_size = 4\n";
        out << "show_line_numbers = true\n";
        out << "theme = molten-gold\n";
    }

    bool loaded = config.loadFile(testConfig);
    assert(loaded);
    assert(config.isLoaded());

    assert(config.getString("build_command") == "make -j4");
    assert(config.getInt("tab_size") == 4);
    assert(config.getBool("show_line_numbers") == true);
    assert(config.getString("theme") == "molten-gold");
    assert(config.getString("non_existent", "default_val") == "default_val");

    std::filesystem::remove(testConfig);

    std::cout << "  ✓ ConfigManager Unit Tests Passed!" << std::endl;
    return 0;
}
