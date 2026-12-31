#pragma once

#include <string>
#include <vector>

namespace Tide {

class BufferManager {
public:
    BufferManager() = default;

    bool loadFile(const std::string& path);
    bool saveFile(const std::string& path = "");
    void newFile(const std::string& path = "untitled.cpp");

    const std::vector<std::string>& getLines() const { return lines; }
    size_t getLineCount() const { return lines.size(); }
    const std::string& getLine(size_t index) const;

    void setContent(const std::vector<std::string>& newLines);
    void insertLine(size_t index, const std::string& content);
    void updateLine(size_t index, const std::string& content);
    void deleteLine(size_t index);

    std::string getFilePath() const { return currentPath; }
    bool isModified() const { return modified; }

private:
    std::vector<std::string> lines;
    std::string currentPath;
    bool modified{false};
    static const std::string emptyLine;
};

} // namespace Tide
