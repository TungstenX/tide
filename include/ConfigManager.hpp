#pragma once

#include <string>
#include <unordered_map>

namespace Tide {

class ConfigManager {
public:
    ConfigManager() = default;

    bool loadFromBinaryDir(const std::string& execPath);
    bool loadFile(const std::string& configFilePath);

    std::string getString(const std::string& key, const std::string& defaultValue = "") const;
    int getInt(const std::string& key, int defaultValue = 0) const;
    bool getBool(const std::string& key, bool defaultValue = false) const;

    bool isLoaded() const { return loaded; }
    std::string getConfigPath() const { return configPath; }

    static std::string resolveBinaryDir(const std::string& execPath);

private:
    std::unordered_map<std::string, std::string> configMap;
    std::string configPath;
    bool loaded{false};
};

} // namespace Tide
