#include "ConfigManager.hpp"
#include <fstream>
#include <sstream>
#include <filesystem>
#include <unistd.h>
#include <algorithm>

namespace fs = std::filesystem;

namespace Tide {

std::string ConfigManager::resolveBinaryDir(const std::string& execPath) {
    char result[1024];
    ssize_t count = readlink("/proc/self/exe", result, sizeof(result) - 1);
    if (count > 0) {
        result[count] = '\0';
        return fs::path(result).parent_path().string();
    }

    if (!execPath.empty()) {
        try {
            return fs::absolute(execPath).parent_path().string();
        } catch (...) {}
    }

    return ".";
}

bool ConfigManager::loadFromBinaryDir(const std::string& execPath) {
    std::string binDir = resolveBinaryDir(execPath);
    std::string configFile = binDir + "/config.conf";

    if (fs::exists(configFile)) {
        return loadFile(configFile);
    }
    return false;
}

bool ConfigManager::loadFile(const std::string& configFilePath) {
    std::ifstream file(configFilePath);
    if (!file.is_open()) {
        return false;
    }

    configMap.clear();
    configPath = configFilePath;
    std::string line;

    while (std::getline(file, line)) {
        // Trim line
        line.erase(0, line.find_first_not_of(" \t\r\n"));
        line.erase(line.find_last_not_of(" \t\r\n") + 1);

        if (line.empty() || line[0] == '#' || line[0] == ';') {
            continue;
        }

        size_t eqPos = line.find('=');
        if (eqPos != std::string::npos) {
            std::string key = line.substr(0, eqPos);
            std::string val = line.substr(eqPos + 1);

            key.erase(0, key.find_first_not_of(" \t"));
            key.erase(key.find_last_not_of(" \t") + 1);
            val.erase(0, val.find_first_not_of(" \t\"'"));
            val.erase(val.find_last_not_of(" \t\"'") + 1);

            configMap[key] = val;
        }
    }

    loaded = true;
    return true;
}

std::string ConfigManager::getString(const std::string& key, const std::string& defaultValue) const {
    auto it = configMap.find(key);
    if (it != configMap.end()) {
        return it->second;
    }
    return defaultValue;
}

int ConfigManager::getInt(const std::string& key, int defaultValue) const {
    auto it = configMap.find(key);
    if (it != configMap.end()) {
        try {
            return std::stoi(it->second);
        } catch (...) {}
    }
    return defaultValue;
}

bool ConfigManager::getBool(const std::string& key, bool defaultValue) const {
    auto it = configMap.find(key);
    if (it != configMap.end()) {
        std::string val = it->second;
        std::transform(val.begin(), val.end(), val.begin(), ::tolower);
        return (val == "true" || val == "1" || val == "yes" || val == "on");
    }
    return defaultValue;
}

} // namespace Tide
