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
    std::ostringstream fb;
    fb << "\033[H"; // Home cursor

    renderHeader(fb, dims.totalCols);

    int contentStartRow = 2;
    int rightCol = dims.sidebarWidth + 1;
    int rightWidth = dims.totalCols - dims.sidebarWidth;

    // Left Pane: Project Tree / Explorer
    renderSidebar(fb, projectFiles, contentStartRow, dims.editorHeight + dims.outputHeight, dims.sidebarWidth);

    // Right Top: Editor View
    renderEditor(fb, buffer, highlighter, errors, contentStartRow, rightCol, dims.editorHeight, rightWidth, activeLineIndex);

    // Right Bottom: Output / Build Console
    int outputStartRow = contentStartRow + dims.editorHeight;
    renderOutputPanel(fb, buildEngine, outputStartRow, rightCol, dims.outputHeight, rightWidth);

    // Bottom Bar: Status Line
    renderStatusBar(fb, buffer, activeLineIndex, activeColIndex, dims.totalCols);

    // Top Z-Order Overlay: Render menu overlays LAST so sub-menus overlay editor/console (BR-017)
    if (menuOpen) {
        renderMenuOverlay(fb, contentStartRow, 1, 16);
    }

    // Atomic write of frame buffer (BR-019: Flicker Elimination)
    std::cout << fb.str() << std::flush;
}

void WindowManager::renderHeader(std::ostringstream& out, int cols) {
    out << "\033[1;1H\033[1;37;48;5;236m"; // Dark grey header
    std::string title = TranslationManager::instance().t("HEADER_TITLE", " ☰ | 🌊 T:IDE$ | [Ctrl+B] Build | [Ctrl+S] Save | [Ctrl+Q] Quit | [Alt+\\] Menu ");
    out << title;
    for (size_t i = getDisplayWidth(title); i < static_cast<size_t>(cols); ++i) out << " ";
    out << "\033[0m\n";
}

void WindowManager::renderSidebar(std::ostringstream& out, const std::vector<std::string>& files, int startRow, int height, int width) {
    Terminal& term = Terminal::instance();
    std::string docIcon = term.getIcon("📄", "-");

    for (int i = 0; i < height; ++i) {
        out << "\033[" << (startRow + i) << ";1H\033[48;5;235m"; // Darker background

        if (i == 0) {
            std::string header = " " + TranslationManager::instance().t("PROJECT_EXPLORER", "📁 PROJECT");
            out << "\033[1;38;5;220m" << header;
            for (size_t k = getDisplayWidth(header); k < static_cast<size_t>(width - 1); ++k) out << " ";
        } else if (static_cast<size_t>(i - 1) < files.size()) {
            std::string f = " " + docIcon + " " + files[i - 1];
            if (getDisplayWidth(f) > static_cast<size_t>(width - 2)) {
                f = f.substr(0, width - 4) + "…";
            }
            out << "\033[38;5;250m" << f;
            for (size_t k = getDisplayWidth(f); k < static_cast<size_t>(width - 1); ++k) out << " ";
        } else {
            for (int k = 0; k < width - 1; ++k) out << " ";
        }

        out << "\033[38;5;240m│\033[0m"; // Border
    }
}

void WindowManager::renderEditor(
    std::ostringstream& out,
    const BufferManager& buffer,
    const SyntaxHighlighter& highlighter,
    const std::vector<SyntaxError>& errors,
    int startRow, int startCol, int height, int width,
    size_t cursorRow
) {
    Terminal& term = Terminal::instance();
    bool inComment = false;
    std::string tabIcon = term.getIcon("📑", "#");

    // Header tab
    out << "\033[" << startRow << ";" << startCol << "H";
    std::string tabTitle = " " + tabIcon + " " + (buffer.getFilePath().empty() ? "untitled.cpp" : buffer.getFilePath())
              + (buffer.isModified() ? " * " : "   ");
    out << "\033[48;5;238;38;5;220m" << tabTitle << "\033[0m";
    for (size_t k = getDisplayWidth(tabTitle); k < static_cast<size_t>(width); ++k) out << " ";

    int editorContentHeight = height - 1;
    size_t lineCount = buffer.getLineCount();

    for (int i = 0; i < editorContentHeight; ++i) {
        out << "\033[" << (startRow + 1 + i) << ";" << startCol << "H";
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
            out << "\033[48;5;234m";
            if (hasErr) {
                out << "\033[1;31mERR\033[0m\033[48;5;234m";
            } else {
                out << "\033[38;5;243m " << std::setw(3) << (currentLineIdx + 1) << " \033[0m\033[48;5;234m";
            }
            out << "\033[38;5;240m│\033[0m";

            // Code content with syntax highlighting
            std::string code = buffer.getLine(currentLineIdx);
            std::string highlighted = highlighter.highlightAnsi(code, inComment);

            if (currentLineIdx == cursorRow) {
                out << "\033[48;5;237m" << highlighted << "\033[0m"; // Current line highlight
            } else {
                out << highlighted;
            }

            if (hasErr && !errMsg.empty()) {
                out << "\033[1;31m  <-- [Error: " << errMsg << "]\033[0m";
            }

        } else {
            out << "\033[38;5;240m   ~ │\033[0m";
        }

        out << "\033[K"; // Clear rest of line
    }
}

void WindowManager::renderOutputPanel(std::ostringstream& out, const BuildEngine& buildEngine, int startRow, int startCol, int height, int width) {
    // Top border of output panel
    out << "\033[" << startRow << ";" << startCol << "H";
    std::string outTitle = " " + TranslationManager::instance().t("BUILD_OUTPUT", "🔨 BUILD OUTPUT (Terminal Block)") + " ";
    out << "\033[1;38;5;208;48;5;236m" << outTitle << "\033[0m";
    for (size_t k = getDisplayWidth(outTitle); k < static_cast<size_t>(width); ++k) out << " ";

    const auto& logs = buildEngine.getOutput();
    int contentHeight = height - 1;
    int startLogIdx = std::max(0, static_cast<int>(logs.size()) - contentHeight);

    for (int i = 0; i < contentHeight; ++i) {
        out << "\033[" << (startRow + 1 + i) << ";" << startCol << "H";
        int logIdx = startLogIdx + i;

        if (logIdx < static_cast<int>(logs.size())) {
            const auto& line = logs[logIdx];
            if (line.isError) {
                out << "\033[1;31m✖ " << line.text << "\033[0m";
            } else if (line.isWarning) {
                out << "\033[1;33m⚠ " << line.text << "\033[0m";
            } else {
                out << "\033[38;5;250m  " << line.text << "\033[0m";
            }
        }
        out << "\033[K";
    }
}

void WindowManager::renderStatusBar(std::ostringstream& out, const BufferManager& buffer, size_t row, size_t col, int totalCols) {
    out << "\033[" << dims.totalRows << ";1H";

    auto& tm = TranslationManager::instance();
    std::ostringstream oss;
    oss << "  C++20 | Line: " << (row + 1) << ", Col: " << (col + 1) 
        << " | " << (buffer.isModified() ? tm.t("STATUS_MODIFIED", "[MODIFIED]") : tm.t("STATUS_SAVED", "[SAVED]"))
        << " | " << tm.t("STATUS_READY", "Ready") << " ";

    std::string text = oss.str();
    out << "\033[1;37;48;5;24m" << text; // Deep blue status bar
    for (size_t i = getDisplayWidth(text); i < static_cast<size_t>(totalCols); ++i) out << " ";
    out << "\033[0m";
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

void WindowManager::renderMenuOverlay(std::ostringstream& out, int startRow, int startCol, int width) {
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
        out << "\033[" << (startRow + i) << ";" << startCol << "H";
        bool isSelected = (menuLevel == 0 && i == selectedMenuIndex) || (menuLevel > 0 && i == 0);

        if (isSelected) {
            out << "\033[1;30;48;5;220m"; // Bold black on molten gold
        } else {
            out << "\033[38;5;255;48;5;238m"; // White on dark grey
        }

        std::string item = " " + mainItems[i];
        out << item;
        for (size_t k = getDisplayWidth(item); k < static_cast<size_t>(width); ++k) out << " ";
        out << "\033[0m\033[38;5;240m│\033[0m";
    }

    out << "\033[" << (startRow + mainItems.size()) << ";" << startCol << "H\033[38;5;240;48;5;238m";
    for (int k = 0; k < width; ++k) out << "─";
    out << "┘\033[0m";

    // Render Level 1 (File Sub-Menu) if open
    if (menuLevel >= 1) {
        int subCol = startCol + width + 1;
        int subWidth = 20;

        for (size_t i = 0; i < fileSubItems.size(); ++i) {
            out << "\033[" << (startRow + i) << ";" << subCol << "H";
            bool isSelected = (menuLevel == 1 && i == selectedFileMenuIndex) || (menuLevel > 1 && i == 0);

            if (isSelected) {
                out << "\033[1;30;48;5;220m";
            } else {
                out << "\033[38;5;255;48;5;236m";
            }

            std::string item = " " + fileSubItems[i];
            out << item;
            for (size_t k = getDisplayWidth(item); k < static_cast<size_t>(subWidth); ++k) out << " ";
            out << "\033[0m\033[38;5;240m│\033[0m";
        }

        out << "\033[" << (startRow + fileSubItems.size()) << ";" << subCol << "H\033[38;5;240;48;5;236m";
        for (int k = 0; k < subWidth; ++k) out << "─";
        out << "┘\033[0m";
    }

    // Render Level 2 (New Sub-Menu) if open
    if (menuLevel >= 2) {
        int subCol2 = startCol + width + 22;
        int subWidth2 = 18;

        for (size_t i = 0; i < newSubItems.size(); ++i) {
            out << "\033[" << (startRow + i) << ";" << subCol2 << "H";
            bool isSelected = (menuLevel == 2 && i == selectedNewMenuIndex);

            if (isSelected) {
                out << "\033[1;30;48;5;220m";
            } else {
                out << "\033[38;5;255;48;5;234m";
            }

            std::string item = " " + newSubItems[i];
            out << item;
            for (size_t k = getDisplayWidth(item); k < static_cast<size_t>(subWidth2); ++k) out << " ";
            out << "\033[0m\033[38;5;240m│\033[0m";
        }

        out << "\033[" << (startRow + newSubItems.size()) << ";" << subCol2 << "H\033[38;5;240;48;5;234m";
        for (int k = 0; k < subWidth2; ++k) out << "─";
        out << "┘\033[0m";
    }
}

} // namespace Tide
