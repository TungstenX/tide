#include "TideApp.hpp"
#include "TranslationManager.hpp"
#include <iostream>
#include <fstream>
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
        } else if (key == 10 || key == 13) { // Enter -> Trigger Action or open sub-menu (BR-022 - BR-024)
            MenuAction act = windowManager.triggerCurrentMenuAction();
            if (act != MenuAction::None) {
                executeMenuAction(act);
            }
            return;
        } else if (key == 1002) { // Right Arrow -> Open sub-menu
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

void TideApp::executeMenuAction(MenuAction action) {
    switch (action) {
        case MenuAction::FileNewCpp: {
            std::string dir = windowManager.showInputDialog("New C/C++ Source File", "Enter directory path:", ".");
            if (dir.empty()) dir = ".";
            std::string filename = windowManager.showInputDialog("New C/C++ Source File", "Enter file name:", "main.cpp");
            if (!filename.empty()) {
                if (filename.size() < 4 || filename.substr(filename.size() - 4) != ".cpp") {
                    filename += ".cpp";
                }
                std::string fullPath = (dir == "." ? filename : dir + "/" + filename);
                std::ofstream f(fullPath);
                f << "// " << filename << "\n";
                f.close();
                buffer.newFile(fullPath);
                cursorRow = 0;
                cursorCol = 0;
                refreshProjectFiles();
                checkSyntax();
            }
            break;
        }
        case MenuAction::FileNewH: {
            std::string dir = windowManager.showInputDialog("New Header File", "Enter directory path:", "include");
            if (dir.empty()) dir = ".";
            std::string filename = windowManager.showInputDialog("New Header File", "Enter header name:", "header.hpp");
            if (!filename.empty()) {
                if (filename.size() < 2 || (filename.substr(filename.size() - 2) != ".h" && (filename.size() < 4 || filename.substr(filename.size() - 4) != ".hpp"))) {
                    filename += ".h";
                }
                std::string fullPath = (dir == "." ? filename : dir + "/" + filename);
                std::ofstream f(fullPath);
                f << "#pragma once\n";
                f.close();
                buffer.newFile(fullPath);
                cursorRow = 0;
                cursorCol = 0;
                refreshProjectFiles();
                checkSyntax();
            }
            break;
        }
        case MenuAction::FileNewFile: {
            std::string fullPath = windowManager.showInputDialog("New File", "Enter full file path:", "newfile.txt");
            if (!fullPath.empty()) {
                std::ofstream f(fullPath);
                f.close();
                buffer.newFile(fullPath);
                cursorRow = 0;
                cursorCol = 0;
                refreshProjectFiles();
                checkSyntax();
            }
            break;
        }
        case MenuAction::FileNewDir: {
            std::string dirPath = windowManager.showInputDialog("New Directory", "Enter directory name to create:", "src/new_dir");
            if (!dirPath.empty()) {
                std::filesystem::create_directories(dirPath);
                refreshProjectFiles();
            }
            break;
        }
        case MenuAction::FileNewProject: {
            std::string projName = windowManager.showInputDialog("New Project", "Enter project name / directory:", "my_project");
            if (!projName.empty()) {
                std::filesystem::create_directories(projName + "/src");
                std::filesystem::create_directories(projName + "/include");
                std::ofstream mainF(projName + "/src/main.cpp");
                mainF << "#include <iostream>\n\nint main() {\n    return 0;\n}\n";
                mainF.close();
                buffer.newFile(projName + "/src/main.cpp");
                cursorRow = 0;
                cursorCol = 0;
                refreshProjectFiles();
                checkSyntax();
            }
            break;
        }
        case MenuAction::FileOpen: {
            std::string filePath = windowManager.showInputDialog("Open File", "Enter file path to open:", buffer.getFilePath());
            if (!filePath.empty()) {
                if (buffer.loadFile(filePath)) {
                    cursorRow = 0;
                    cursorCol = 0;
                    refreshProjectFiles();
                    checkSyntax();
                } else {
                    windowManager.showMessageDialog("Error", "Could not open file: " + filePath);
                }
            }
            break;
        }
        case MenuAction::FileRecent: {
            windowManager.showMessageDialog("Recent Projects", "No previous projects registered.");
            break;
        }
        case MenuAction::FileClose: {
            buffer.newFile("untitled.cpp");
            cursorRow = 0;
            cursorCol = 0;
            checkSyntax();
            break;
        }
        case MenuAction::FileSettings: {
            std::string tabSize = std::to_string(configManager.getInt("tab_size", 4));
            std::string buildCmd = configManager.getString("build_command", "make");
            std::string msg = "Build: " + buildCmd + " | Tab Size: " + tabSize + " | Conf: " + configManager.getConfigPath();
            windowManager.showMessageDialog("Settings", msg);
            break;
        }
        case MenuAction::FileExit: {
            running = false;
            break;
        }
        default:
            break;
    }
}

} // namespace Tide
