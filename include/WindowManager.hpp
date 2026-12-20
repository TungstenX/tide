#pragma once

#include "Terminal.hpp"
#include "BufferManager.hpp"
#include "SyntaxHighlighter.hpp"
#include "SyntaxChecker.hpp"
#include "BuildEngine.hpp"
#include <string>
#include <vector>

namespace Tide {

struct LayoutDimensions {
    int sidebarWidth{22};
    int editorHeight{16};
    int outputHeight{6};
    int totalRows{24};
    int totalCols{80};
};

class WindowManager {
public:
    WindowManager();

    void recalculateLayout(const TermSize& size);
    void render(
        const BufferManager& buffer,
        const SyntaxHighlighter& highlighter,
        const std::vector<SyntaxError>& errors,
        const BuildEngine& buildEngine,
        const std::vector<std::string>& projectFiles,
        size_t activeLineIndex,
        size_t activeColIndex
    );

    const LayoutDimensions& getDimensions() const { return dims; }

    void toggleMenu() { menuOpen = !menuOpen; if (menuOpen) selectedMenuIndex = 0; }
    void setMenuOpen(bool open) { menuOpen = open; if (open) selectedMenuIndex = 0; }
    bool isMenuOpen() const { return menuOpen; }
    size_t getSelectedMenuIndex() const { return selectedMenuIndex; }
    void setNextMenuItem();
    void setPrevMenuItem();

private:
    LayoutDimensions dims;
    bool menuOpen{false};
    size_t selectedMenuIndex{0};
    std::vector<std::string> menuItems{"File >", "Edit >", "View >", "Build >", "Help >"};

    void renderHeader(int cols);
    void renderSidebar(const std::vector<std::string>& files, int startRow, int height, int width);
    void renderMenuOverlay(int startRow, int startCol, int width);
    void renderEditor(
        const BufferManager& buffer,
        const SyntaxHighlighter& highlighter,
        const std::vector<SyntaxError>& errors,
        int startRow, int startCol, int height, int width,
        size_t cursorRow
    );
    void renderOutputPanel(const BuildEngine& buildEngine, int startRow, int startCol, int height, int width);
    void renderStatusBar(const BufferManager& buffer, size_t row, size_t col, int totalCols);
};

} // namespace Tide
