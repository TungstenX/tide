#include "WindowManager.hpp"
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

    // If menu is open, render overlay on top of sidebar anchored 1 line below hamburger
    if (menuOpen) {
        renderMenuOverlay(contentStartRow, 1, 16);
    }

    // Right Top: Editor View
    renderEditor(buffer, highlighter, errors, contentStartRow, rightCol, dims.editorHeight, rightWidth, activeLineIndex);

    // Right Bottom: Output / Build Console
    int outputStartRow = contentStartRow + dims.editorHeight;
    renderOutputPanel(buildEngine, outputStartRow, rightCol, dims.outputHeight, rightWidth);

    // Bottom Bar: Status Line
    renderStatusBar(buffer, activeLineIndex, activeColIndex, dims.totalCols);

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
            std::string header = "📁 PROJECT";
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
    std::cout << "\033[1;38;5;208;48;5;236m 🔨 BUILD OUTPUT (Terminal Block) \033[0m";
    for (int k = 38; k < width; ++k) std::cout << " ";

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

    std::ostringstream oss;
    oss << "  C++20 | Line: " << (row + 1) << ", Col: " << (col + 1) 
        << " | " << (buffer.isModified() ? "[MODIFIED]" : "[SAVED]")
        << " | Ready ";

    std::string text = oss.str();
    std::cout << "\033[1;37;48;5;24m" << text; // Deep blue status bar
    for (int i = text.size(); i < totalCols; ++i) std::cout << " ";
    std::cout << "\033[0m";
}

void WindowManager::setNextMenuItem() {
    if (!menuItems.empty()) {
        selectedMenuIndex = (selectedMenuIndex + 1) % menuItems.size();
    }
}

void WindowManager::setPrevMenuItem() {
    if (!menuItems.empty()) {
        selectedMenuIndex = (selectedMenuIndex + menuItems.size() - 1) % menuItems.size();
    }
}

void WindowManager::renderMenuOverlay(int startRow, int startCol, int width) {
    Terminal& term = Terminal::instance();

    for (size_t i = 0; i < menuItems.size(); ++i) {
        term.setCursorPosition(startRow + i, startCol);
        bool isSelected = (i == selectedMenuIndex);

        if (isSelected) {
            std::cout << "\033[1;30;48;5;220m"; // Bold black on molten gold (Highlighted File >)
        } else {
            std::cout << "\033[38;5;255;48;5;238m"; // White on dark grey
        }

        std::string item = " " + menuItems[i];
        std::cout << item;
        for (int k = item.size(); k < width; ++k) std::cout << " ";
        std::cout << "\033[0m\033[38;5;240m│\033[0m";
    }

    term.setCursorPosition(startRow + menuItems.size(), startCol);
    std::cout << "\033[38;5;240;48;5;238m";
    for (int k = 0; k < width; ++k) std::cout << "─";
    std::cout << "┘\033[0m";
}

} // namespace Tide
