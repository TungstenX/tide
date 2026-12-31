#include "BufferManager.hpp"
#include <fstream>
#include <sstream>

namespace Tide {

const std::string BufferManager::emptyLine = "";

bool BufferManager::loadFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return false;
    }

    lines.clear();
    std::string line;
    while (std::getline(file, line)) {
        lines.push_back(line);
    }

    if (lines.empty()) {
        lines.push_back("");
    }

    currentPath = path;
    modified = false;
    return true;
}

bool BufferManager::saveFile(const std::string& path) {
    std::string targetPath = path.empty() ? currentPath : path;
    if (targetPath.empty()) {
        return false;
    }

    std::ofstream file(targetPath);
    if (!file.is_open()) {
        return false;
    }

    for (size_t i = 0; i < lines.size(); ++i) {
        file << lines[i];
        if (i + 1 < lines.size()) {
            file << "\n";
        }
    }

    currentPath = targetPath;
    modified = false;
    return true;
}

void BufferManager::newFile(const std::string& path) {
    lines.clear();
    lines.push_back("");
    currentPath = path.empty() ? "untitled.cpp" : path;
    modified = false;
}

const std::string& BufferManager::getLine(size_t index) const {
    if (index < lines.size()) {
        return lines[index];
    }
    return emptyLine;
}

void BufferManager::setContent(const std::vector<std::string>& newLines) {
    lines = newLines;
    if (lines.empty()) {
        lines.push_back("");
    }
    modified = true;
}

void BufferManager::insertLine(size_t index, const std::string& content) {
    if (index > lines.size()) index = lines.size();
    lines.insert(lines.begin() + index, content);
    modified = true;
}

void BufferManager::updateLine(size_t index, const std::string& content) {
    if (index < lines.size()) {
        lines[index] = content;
        modified = true;
    }
}

void BufferManager::deleteLine(size_t index) {
    if (index < lines.size()) {
        lines.erase(lines.begin() + index);
        if (lines.empty()) {
            lines.push_back("");
        }
        modified = true;
    }
}

} // namespace Tide
