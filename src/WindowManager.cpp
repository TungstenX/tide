#include "WindowManager.hpp"
#include "TranslationManager.hpp"
#include <iostream>
#include <sstream>
#include <iomanip>

namespace Tide {

WindowManager::WindowManager() {
    recalculateLayout({24, 80});
}

void WindowManager::recalculateLayout(const TermSize& size) {
    dims.totalRows = size.rows;
    dims.totalCols = size.cols;

    // Sidebar: 22 cols or 25%
    dims.sidebarWidth = std::max(18, std::min(30, size.cols / 4));

    // Usable height excluding top banner (1 line) and bottom status bar (1 line)
    int usableHeight = std::max(10, size.rows - 2);

    // Output console: 25% to 30% of usable height (minimum 4 lines)
    dims.outputHeight = std::max(4, std::min(10, usableHeight / 3));

    // Editor height: remainder
    dims.editorHeight = usableHeight - dims.outputHeight;
}

void WindowManager::render(
    const BufferManager& buffer,
    const SyntaxHighlighter& highlighter,
    const std::vector<SyntaxError>& errors,
    const BuildEngine& buildEngine,
    const std::vector<std::string>& projectFiles,
    size_t activeLineIndex,
    size_t activeColIndex
) {
    Terminal& term = Terminal::instance();
    term.setCursorPosition(1, 1);

    renderHeader(dims.totalCols);

    int contentStartRow = 2;
    int rightCol = dims.sidebarWidth + 1;
    int rightWidth = dims.totalCols - dims.sidebarWidth;

    // Left Pane: Project Tree / Explorer
    renderSidebar(projectFiles, contentStartRow, dims.editorHeight + dims.outputHeight, dims.sidebarWidth);

    // Right Top: Editor View
    renderEditor(buffer, highlighter, errors, contentStartRow, rightCol, dims.editorHeight, rightWidth, activeLineIndex);

    // Right Bottom: Output / Build Console
    int outputStartRow = contentStartRow + dims.editorHeight;
    renderOutputPanel(buildEngine, outputStartRow, rightCol, dims.outputHeight, rightWidth);

    // Bottom Bar: Status Line
    renderStatusBar(buffer, activeLineIndex, activeColIndex, dims.totalCols);

    // Top Z-Order Overlay: Render menu overlays LAST so sub-menus overlay editor/console (BR-017)
    if (menuOpen) {
        renderMenuOverlay(contentStartRow, 1, 16);
    }

    std::cout << std::flush;
}

void WindowManager::renderHeader(int cols) {
    std::cout << "\033[1;37;48;5;236m"; // Dark grey header
    std::string title = " ☰ | 🌊 T:IDE$ | [Ctrl+B] Build | [Ctrl+S] Save | [Ctrl+Q] Quit | [Alt+\\] Menu ";
    std::cout << title;
    for (int i = title.size(); i < cols; ++i) std::cout << " ";
    std::cout << "\033[0m\n";
}

void WindowManager::renderSidebar(const std::vector<std::string>& files, int startRow, int height, int width) {
    Terminal& term = Terminal::instance();

    for (int i = 0; i < height; ++i) {
        term.setCursorPosition(startRow + i, 1);
        std::cout << "\033[48;5;235m"; // Darker background

        if (i == 0) {
            std::string header = TranslationManager::instance().t("PROJECT_EXPLORER", "📁 PROJECT");
            std::cout << "\033[1;38;5;220m " << header;
            for (int k = header.size() + 2; k < width; ++k) std::cout << " ";
        } else if (static_cast<size_t>(i - 1) < files.size()) {
            std::string f = " 📄 " + files[i - 1];
            if (f.size() > static_cast<size_t>(width - 1)) f = f.substr(0, width - 2) + "…";
            std::cout << "\033[38;5;250m" << f;
            for (int k = f.size(); k < width; ++k) std::cout << " ";
        } else {
            for (int k = 0; k < width; ++k) std::cout << " ";
        }

        std::cout << "\033[38;5;240m│\033[0m"; // Border
    }
}

void WindowManager::renderEditor(
    const BufferManager& buffer,
    const SyntaxHighlighter& highlighter,
    const std::vector<SyntaxError>& errors,
    int startRow, int startCol, int height, int width,
    size_t cursorRow
) {
    Terminal& term = Terminal::instance();
    bool inComment = false;

    // Header tab
    term.setCursorPosition(startRow, startCol);
    std::cout << "\033[48;5;238;38;5;220m 📑 " << (buffer.getFilePath().empty() ? "untitled.cpp" : buffer.getFilePath())
              << (buffer.isModified() ? " * " : "   ") << "\033[0m";
    for (int k = buffer.getFilePath().size() + 10; k < width; ++k) std::cout << " ";

    int editorContentHeight = height - 1;
    size_t lineCount = buffer.getLineCount();

    for (int i = 0; i < editorContentHeight; ++i) {
        term.setCursorPosition(startRow + 1 + i, startCol);
        size_t currentLineIdx = i;

        if (currentLineIdx < lineCount) {
            bool hasErr = false;
            std::string errMsg = "";
            for (const auto& err : errors) {
                if (err.lineIndex == currentLineIdx) {
                    hasErr = true;
                    errMsg = err.message;
                    break;
                }
            }

            // Gutter: Line number + error marker
            std::cout << "\033[48;5;234m";
            if (hasErr) {
                std::cout << "\033[1;31mERR\033[0m\033[48;5;234m";
            } else {
                std::cout << "\033[38;5;243m " << std::setw(3) << (currentLineIdx + 1) << " \033[0m\033[48;5;234m";
            }
            std::cout << "\033[38;5;240m│\033[0m";

            // Code content with syntax highlighting
            std::string code = buffer.getLine(currentLineIdx);
            std::string highlighted = highlighter.highlightAnsi(code, inComment);

            if (currentLineIdx == cursorRow) {
                std::cout << "\033[48;5;237m" << highlighted << "\033[0m"; // Current line highlight
            } else {
                std::cout << highlighted;
            }

            if (hasErr && !errMsg.empty()) {
                std::cout << "\033[1;31m  <-- [Error: " << errMsg << "]\033[0m";
            }

        } else {
            std::cout << "\033[38;5;240m   ~ │\033[0m";
        }

        std::cout << "\033[K"; // Clear rest of line
    }
}

void WindowManager::renderOutputPanel(const BuildEngine& buildEngine, int startRow, int startCol, int height, int width) {
    Terminal& term = Terminal::instance();

    // Top border of output panel
    term.setCursorPosition(startRow, startCol);
    std::string outTitle = " " + TranslationManager::instance().t("BUILD_OUTPUT", "🔨 BUILD OUTPUT (Terminal Block)") + " ";
    std::cout << "\033[1;38;5;208;48;5;236m" << outTitle << "\033[0m";
    for (int k = outTitle.size(); k < width; ++k) std::cout << " ";

    const auto& logs = buildEngine.getOutput();
    int contentHeight = height - 1;
    int startLogIdx = std::max(0, static_cast<int>(logs.size()) - contentHeight);

    for (int i = 0; i < contentHeight; ++i) {
        term.setCursorPosition(startRow + 1 + i, startCol);
        int logIdx = startLogIdx + i;

        if (logIdx < static_cast<int>(logs.size())) {
            const auto& line = logs[logIdx];
            if (line.isError) {
                std::cout << "\033[1;31m✖ " << line.text << "\033[0m";
            } else if (line.isWarning) {
                std::cout << "\033[1;33m⚠ " << line.text << "\033[0m";
            } else {
                std::cout << "\033[38;5;250m  " << line.text << "\033[0m";
            }
        }
        std::cout << "\033[K";
    }
}

void WindowManager::renderStatusBar(const BufferManager& buffer, size_t row, size_t col, int totalCols) {
    Terminal& term = Terminal::instance();
    term.setCursorPosition(dims.totalRows, 1);

    auto& tm = TranslationManager::instance();
    std::ostringstream oss;
    oss << "  C++20 | Line: " << (row + 1) << ", Col: " << (col + 1) 
        << " | " << (buffer.isModified() ? tm.t("STATUS_MODIFIED", "[MODIFIED]") : tm.t("STATUS_SAVED", "[SAVED]"))
        << " | " << tm.t("STATUS_READY", "Ready") << " ";

    std::string text = oss.str();
    std::cout << "\033[1;37;48;5;24m" << text; // Deep blue status bar
    for (int i = text.size(); i < totalCols; ++i) std::cout << " ";
    std::cout << "\033[0m";
}

size_t WindowManager::getDisplayWidth(const std::string& str) {
    size_t width = 0;
    size_t i = 0;
    while (i < str.size()) {
        unsigned char c = str[i];
        if ((c & 0x80) == 0) { // ASCII
            width += 1;
            i += 1;
        } else if ((c & 0xE0) == 0xC0) { // 2-byte UTF-8
            width += 1;
            i += 2;
        } else if ((c & 0xF0) == 0xE0) { // 3-byte UTF-8 (e.g. ⚙️)
            width += 2;
            i += 3;
            if (i + 2 < str.size() && static_cast<unsigned char>(str[i]) == 0xEF) {
                i += 3;
            }
        } else if ((c & 0xF8) == 0xF0) { // 4-byte UTF-8 (e.g. 📁)
            width += 2;
            i += 4;
        } else {
            width += 1;
            i += 1;
        }
    }
    return width;
}

void WindowManager::openSubMenu() {
    if (menuLevel == 0 && selectedMenuIndex == 0) { // File > selected
        menuLevel = 1;
        selectedFileMenuIndex = 0; // New > is default highlighted in level 1
    } else if (menuLevel == 1 && selectedFileMenuIndex == 0) { // New > selected
        menuLevel = 2;
        selectedNewMenuIndex = 0; // Project... is default highlighted in level 2
    }
}

void WindowManager::closeSubMenu() {
    if (menuLevel == 2) {
        menuLevel = 1;
    } else if (menuLevel == 1) {
        menuLevel = 0;
    } else {
        menuOpen = false;
    }
}

MenuAction WindowManager::triggerCurrentMenuAction() {
    if (!menuOpen) return MenuAction::None;

    if (menuLevel == 1) {
        switch (selectedFileMenuIndex) {
            case 0:
                openSubMenu(); // New > -> Level 2
                return MenuAction::None;
            case 1: menuOpen = false; return MenuAction::FileOpen;
            case 2: menuOpen = false; return MenuAction::FileRecent;
            case 3: menuOpen = false; return MenuAction::FileClose;
            case 4: menuOpen = false; return MenuAction::FileSettings;
            case 5: menuOpen = false; return MenuAction::FileExit;
        }
    } else if (menuLevel == 2) {
        menuOpen = false;
        switch (selectedNewMenuIndex) {
            case 0: return MenuAction::FileNewProject;
            case 1: return MenuAction::FileNewFile;
            case 2: return MenuAction::FileNewCpp;
            case 3: return MenuAction::FileNewH;
            case 4: return MenuAction::FileNewDir;
        }
    } else if (menuLevel == 0) {
        if (selectedMenuIndex == 0) {
            openSubMenu(); // File > -> Level 1
            return MenuAction::None;
        }
    }

    return MenuAction::None;
}

std::string WindowManager::showInputDialog(const std::string& title, const std::string& prompt, const std::string& defaultVal) {
    Terminal& term = Terminal::instance();
    std::string input = defaultVal;

    int boxWidth = std::max(50, std::min(dims.totalCols - 4, static_cast<int>(prompt.size()) + 20));
    int boxHeight = 6;
    int startRow = std::max(2, (dims.totalRows - boxHeight) / 2);
    int startCol = std::max(2, (dims.totalCols - boxWidth) / 2);

    auto redrawDialog = [&]() {
        std::ostringstream dlg;
        dlg << "\033[" << startRow << ";" << startCol << "H\033[1;30;48;5;220m " << title;
        for (size_t k = getDisplayWidth(title) + 1; k < static_cast<size_t>(boxWidth); ++k) dlg << " ";
        dlg << "\033[0m";

        dlg << "\033[" << (startRow + 1) << ";" << startCol << "H\033[38;5;255;48;5;236m " << prompt;
        for (size_t k = getDisplayWidth(prompt) + 1; k < static_cast<size_t>(boxWidth); ++k) dlg << " ";
        dlg << "\033[0m";

        dlg << "\033[" << (startRow + 2) << ";" << startCol << "H\033[38;5;255;48;5;236m > \033[1;37;48;5;238m" << input;
        for (size_t k = getDisplayWidth(input) + 3; k < static_cast<size_t>(boxWidth - 1); ++k) dlg << " ";
        dlg << "\033[0m\033[48;5;236m \033[0m";

        std::string help = " [Enter] Confirm   [Esc] Cancel";
        dlg << "\033[" << (startRow + 3) << ";" << startCol << "H\033[38;5;245;48;5;236m" << help;
        for (size_t k = getDisplayWidth(help); k < static_cast<size_t>(boxWidth); ++k) dlg << " ";
        dlg << "\033[0m";

        dlg << "\033[" << (startRow + 4) << ";" << startCol << "H\033[38;5;240;48;5;236m";
        for (int k = 0; k < boxWidth; ++k) dlg << "─";
        dlg << "\033[0m";

        dlg << "\033[" << (startRow + 2) << ";" << (startCol + 3 + getDisplayWidth(input)) << "H\033[?25h";
        std::cout << dlg.str() << std::flush;
    };

    redrawDialog();

    while (true) {
        int key = term.readKey();
        if (key == 10 || key == 13) {
            term.hideCursor();
            return input;
        } else if (key == 27) {
            term.hideCursor();
            return "";
        } else if (key == 127 || key == 8) {
            if (!input.empty()) {
                input.pop_back();
                redrawDialog();
            }
        } else if (key >= 32 && key <= 126) {
            input += static_cast<char>(key);
            redrawDialog();
        }
    }
}

void WindowManager::showMessageDialog(const std::string& title, const std::string& message) {
    Terminal& term = Terminal::instance();
    int boxWidth = std::max(50, std::min(dims.totalCols - 4, static_cast<int>(message.size()) + 10));
    int boxHeight = 6;
    int startRow = std::max(2, (dims.totalRows - boxHeight) / 2);
    int startCol = std::max(2, (dims.totalCols - boxWidth) / 2);

    std::ostringstream dlg;
    dlg << "\033[" << startRow << ";" << startCol << "H\033[1;30;48;5;220m " << title;
    for (size_t k = getDisplayWidth(title) + 1; k < static_cast<size_t>(boxWidth); ++k) dlg << " ";
    dlg << "\033[0m";

    dlg << "\033[" << (startRow + 2) << ";" << startCol << "H\033[38;5;255;48;5;236m " << message;
    for (size_t k = getDisplayWidth(message) + 1; k < static_cast<size_t>(boxWidth); ++k) dlg << " ";
    dlg << "\033[0m";

    std::string help = " Press [Enter] or [Space] to close";
    dlg << "\033[" << (startRow + 4) << ";" << startCol << "H\033[38;5;245;48;5;236m" << help;
    for (size_t k = getDisplayWidth(help); k < static_cast<size_t>(boxWidth); ++k) dlg << " ";
    dlg << "\033[0m";

    std::cout << dlg.str() << std::flush;

    while (true) {
        int key = term.readKey();
        if (key == 10 || key == 13 || key == ' ' || key == 27) {
            break;
        }
    }
}

void WindowManager::setNextMenuItem() {
    if (menuLevel == 0) {
        selectedMenuIndex = (selectedMenuIndex + 1) % 5;
    } else if (menuLevel == 1) {
        selectedFileMenuIndex = (selectedFileMenuIndex + 1) % 6;
    } else if (menuLevel == 2) {
        selectedNewMenuIndex = (selectedNewMenuIndex + 1) % 5;
    }
}

void WindowManager::setPrevMenuItem() {
    if (menuLevel == 0) {
        selectedMenuIndex = (selectedMenuIndex + 4) % 5;
    } else if (menuLevel == 1) {
        selectedFileMenuIndex = (selectedFileMenuIndex + 5) % 6;
    } else if (menuLevel == 2) {
        selectedNewMenuIndex = (selectedNewMenuIndex + 4) % 5;
    }
}

void WindowManager::renderMenuOverlay(int startRow, int startCol, int width) {
    Terminal& term = Terminal::instance();
    auto& tm = TranslationManager::instance();

    std::vector<std::string> mainItems = {
        tm.t("MENU_FILE", "File >"),
        tm.t("MENU_EDIT", "Edit >"),
        tm.t("MENU_VIEW", "View >"),
        tm.t("MENU_BUILD", "Build >"),
        tm.t("MENU_HELP", "Help >")
    };

    std::vector<std::string> fileSubItems = {
        tm.t("SUBMENU_NEW", "New >"),
        tm.t("SUBMENU_OPEN", "📁 Open ..."),
        tm.t("SUBMENU_RECENT", "Recent Projects >"),
        tm.t("SUBMENU_CLOSE", "Close Project"),
        tm.t("SUBMENU_SETTINGS", "⚙️ Settings..."),
        tm.t("SUBMENU_EXIT", "Exit")
    };

    std::vector<std::string> newSubItems = {
        tm.t("NEW_PROJECT", "Project..."),
        tm.t("NEW_FILE", "File..."),
        tm.t("NEW_CPP", "C/CPP File..."),
        tm.t("NEW_H", "H File..."),
        tm.t("NEW_DIR", "Directory...")
    };

    // Render Level 0 (Main Menu)
    for (size_t i = 0; i < mainItems.size(); ++i) {
        term.setCursorPosition(startRow + i, startCol);
        bool isSelected = (menuLevel == 0 && i == selectedMenuIndex) || (menuLevel > 0 && i == 0);

        if (isSelected) {
            std::cout << "\033[1;30;48;5;220m"; // Bold black on molten gold
        } else {
            std::cout << "\033[38;5;255;48;5;238m"; // White on dark grey
        }

        std::string item = " " + mainItems[i];
        std::cout << item;
        for (size_t k = getDisplayWidth(item); k < static_cast<size_t>(width); ++k) std::cout << " ";
        std::cout << "\033[0m\033[38;5;240m│\033[0m";
    }

    term.setCursorPosition(startRow + mainItems.size(), startCol);
    std::cout << "\033[38;5;240;48;5;238m";
    for (int k = 0; k < width; ++k) std::cout << "─";
    std::cout << "┘\033[0m";

    // Render Level 1 (File Sub-Menu) if open
    if (menuLevel >= 1) {
        int subCol = startCol + width + 1;
        int subWidth = 20;

        for (size_t i = 0; i < fileSubItems.size(); ++i) {
            term.setCursorPosition(startRow + i, subCol);
            bool isSelected = (menuLevel == 1 && i == selectedFileMenuIndex) || (menuLevel > 1 && i == 0);

            if (isSelected) {
                std::cout << "\033[1;30;48;5;220m";
            } else {
                std::cout << "\033[38;5;255;48;5;236m";
            }

            std::string item = " " + fileSubItems[i];
            std::cout << item;
            for (size_t k = getDisplayWidth(item); k < static_cast<size_t>(subWidth); ++k) std::cout << " ";
            std::cout << "\033[0m\033[38;5;240m│\033[0m";
        }

        term.setCursorPosition(startRow + fileSubItems.size(), subCol);
        std::cout << "\033[38;5;240;48;5;236m";
        for (int k = 0; k < subWidth; ++k) std::cout << "─";
        std::cout << "┘\033[0m";
    }

    // Render Level 2 (New Sub-Menu) if open
    if (menuLevel >= 2) {
        int subCol2 = startCol + width + 22;
        int subWidth2 = 18;

        for (size_t i = 0; i < newSubItems.size(); ++i) {
            term.setCursorPosition(startRow + i, subCol2);
            bool isSelected = (menuLevel == 2 && i == selectedNewMenuIndex);

            if (isSelected) {
                std::cout << "\033[1;30;48;5;220m";
            } else {
                std::cout << "\033[38;5;255;48;5;234m";
            }

            std::string item = " " + newSubItems[i];
            std::cout << item;
            for (size_t k = getDisplayWidth(item); k < static_cast<size_t>(subWidth2); ++k) std::cout << " ";
            std::cout << "\033[0m\033[38;5;240m│\033[0m";
        }

        term.setCursorPosition(startRow + newSubItems.size(), subCol2);
        std::cout << "\033[38;5;240;48;5;234m";
        for (int k = 0; k < subWidth2; ++k) std::cout << "─";
        std::cout << "┘\033[0m";
    }
}

} // namespace Tide
