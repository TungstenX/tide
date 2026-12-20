#include "TideApp.hpp"
#include "TranslationManager.hpp"
#include <iostream>
#include <filesystem>
#include <unistd.h>

namespace fs = std::filesystem;

namespace Tide {

TideApp::TideApp() {
    refreshProjectFiles();
}

TideApp::~TideApp() {
    Terminal::instance().disableRawMode();
}

void TideApp::refreshProjectFiles() {
    projectFiles.clear();
    try {
        for (const auto& entry : fs::directory_iterator(".")) {
            if (entry.is_regular_file()) {
                std::string ext = entry.path().extension().string();
                if (ext == ".cpp" || ext == ".hpp" || ext == ".c" || ext == ".h" || ext == ".txt" || ext == ".md") {
                    projectFiles.push_back(entry.path().filename().string());
                }
            }
        }
    } catch (...) {}

    if (projectFiles.empty()) {
        projectFiles = {"main.cpp", "CMakeLists.txt", "README.md"};
    }
}

bool TideApp::initialize(const std::string& initialFile) {
    Terminal& term = Terminal::instance();
    if (!term.enableRawMode()) {
        std::cerr << "Failed to enable raw terminal mode." << std::endl;
        return false;
    }

    term.hideCursor();

    // Auto-load config.conf and Translations.csv from binary directory if present (BR-011, BR-014)
    configManager.loadFromBinaryDir("");
    TranslationManager::instance().loadFromBinaryDir("");

    if (!initialFile.empty()) {
        buffer.loadFile(initialFile);
    } else if (!projectFiles.empty()) {
        buffer.loadFile(projectFiles.front());
    }

    checkSyntax();
    windowManager.recalculateLayout(term.getSize());
    running = true;
    return true;
}

void TideApp::checkSyntax() {
    currentErrors = syntaxChecker.check(buffer.getLines());
}

void TideApp::triggerBuild() {
    std::string path = buffer.getFilePath();
    if (!path.empty()) {
        buildEngine.compileFile(path);
    } else {
        buildEngine.runBuild("make");
    }
}

void TideApp::render() {
    Terminal& term = Terminal::instance();
    windowManager.recalculateLayout(term.getSize());
    windowManager.render(buffer, highlighter, currentErrors, buildEngine, projectFiles, cursorRow, cursorCol);
}

void TideApp::handleInput(int key) {
    if (key == 17) { // Ctrl+Q
        running = false;
        return;
    }

    if (key == 2004) { // Alt + \ -> Toggle menu window (BR-012)
        windowManager.toggleMenu();
        return;
    }

    if (windowManager.isMenuOpen()) {
        if (key == 1000) { // Up
            windowManager.setPrevMenuItem();
            return;
        } else if (key == 1001) { // Down
            windowManager.setNextMenuItem();
            return;
        } else if (key == 1002 || key == 10) { // Right Arrow or Enter -> Open sub-menu (BR-015 & BR-016)
            windowManager.openSubMenu();
            return;
        } else if (key == 1003) { // Left Arrow -> Close sub-menu level
            windowManager.closeSubMenu();
            return;
        } else if (key == 27) { // Escape -> Close menu
            windowManager.setMenuOpen(false);
            return;
        }
    }

    if (key == 2) { // Ctrl+B -> Build project
        triggerBuild();
        return;
    }

    if (key == 19) { // Ctrl+S -> Save file
        buffer.saveFile();
        return;
    }

    // Arrow keys
    if (key == 1000) { // Up
        if (cursorRow > 0) cursorRow--;
    } else if (key == 1001) { // Down
        if (cursorRow + 1 < buffer.getLineCount()) cursorRow++;
    } else if (key == 1002) { // Right
        cursorCol++;
    } else if (key == 1003) { // Left
        if (cursorCol > 0) cursorCol--;
    }
}

void TideApp::run() {
    while (running) {
        render();
        int key = Terminal::instance().readKey();
        if (key != 0) {
            handleInput(key);
            checkSyntax();
        }
        usleep(30000); // 30ms frame loop (~30 FPS)
    }
}

void TideApp::runHeadlessVerification(const std::string& testFile) {
    std::cout << "[TideApp Headless] Initializing verification session with file: " << testFile << std::endl;
    buffer.loadFile(testFile);
    refreshProjectFiles();
    checkSyntax();

    // Verify config auto-load (BR-011)
    configManager.loadFromBinaryDir("");
    std::cout << "[TideApp Headless] Config auto-load check: " 
              << (configManager.isLoaded() ? "Loaded from " + configManager.getConfigPath() : "No config.conf found (using defaults)") << std::endl;

    // Verify menu window toggle and initial highlight (BR-012, BR-013)
    windowManager.setMenuOpen(true);
    std::cout << "[TideApp Headless] Menu window open: " << (windowManager.isMenuOpen() ? "YES" : "NO")
              << " | Initial selected item: index " << windowManager.getSelectedMenuIndex() << " (File >)" << std::endl;

    std::cout << "[TideApp Headless] Loaded " << buffer.getLineCount() << " lines." << std::endl;
    std::cout << "[TideApp Headless] Syntax errors detected: " << currentErrors.size() << std::endl;
    for (const auto& err : currentErrors) {
        std::cout << "  -> Line " << (err.lineIndex + 1) << ": " << err.message << std::endl;
    }

    std::cout << "[TideApp Headless] Triggering internal build compilation..." << std::endl;
    triggerBuild();

    std::cout << "[TideApp Headless] Build finished. Output lines: " << buildEngine.getOutput().size() << std::endl;
    for (const auto& line : buildEngine.getOutput()) {
        std::cout << "  " << (line.isError ? "[ERROR] " : "[LOG] ") << line.text << std::endl;
    }
}

} // namespace Tide
