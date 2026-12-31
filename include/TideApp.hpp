#pragma once

#include "Terminal.hpp"
#include "WindowManager.hpp"
#include "BufferManager.hpp"
#include "SyntaxHighlighter.hpp"
#include "SyntaxChecker.hpp"
#include "BuildEngine.hpp"
#include "ConfigManager.hpp"
#include <string>
#include <vector>

namespace Tide {

class TideApp {
public:
    TideApp();
    ~TideApp();

    bool initialize(const std::string& initialFile = "");
    void run();
    void runHeadlessVerification(const std::string& testFile);

    void triggerBuild();
    void checkSyntax();

    BufferManager& getBuffer() { return buffer; }
    BuildEngine& getBuildEngine() { return buildEngine; }
    ConfigManager& getConfigManager() { return configManager; }
    WindowManager& getWindowManager() { return windowManager; }
    const std::vector<SyntaxError>& getErrors() const { return currentErrors; }

private:
    WindowManager windowManager;
    BufferManager buffer;
    SyntaxHighlighter highlighter;
    SyntaxChecker syntaxChecker;
    BuildEngine buildEngine;
    ConfigManager configManager;

    std::vector<SyntaxError> currentErrors;
    std::vector<std::string> projectFiles;

    size_t cursorRow{0};
    size_t cursorCol{0};
    bool running{false};

    void refreshProjectFiles();
    void render();
    void handleInput(int key);
    void executeMenuAction(MenuAction action);
};

} // namespace Tide
