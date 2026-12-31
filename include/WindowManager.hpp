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

enum class MenuAction {
    None,
    FileNewProject,
    FileNewFile,
    FileNewCpp,
    FileNewH,
    FileNewDir,
    FileOpen,
    FileRecent,
    FileClose,
    FileSettings,
    FileExit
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

    void toggleMenu() { menuOpen = !menuOpen; if (menuOpen) { menuLevel = 0; selectedMenuIndex = 0; } }
    void setMenuOpen(bool open) { menuOpen = open; if (open) { menuLevel = 0; selectedMenuIndex = 0; } }
    bool isMenuOpen() const { return menuOpen; }
    int getMenuLevel() const { return menuLevel; }
    size_t getSelectedMenuIndex() const { return selectedMenuIndex; }
    size_t getSelectedFileMenuIndex() const { return selectedFileMenuIndex; }
    size_t getSelectedNewMenuIndex() const { return selectedNewMenuIndex; }
    
    void openSubMenu();
    void closeSubMenu();
    MenuAction triggerCurrentMenuAction();
    void setNextMenuItem();
    void setPrevMenuItem();

    std::string showInputDialog(const std::string& title, const std::string& prompt, const std::string& defaultVal = "");
    void showMessageDialog(const std::string& title, const std::string& message);

    static size_t getDisplayWidth(const std::string& str);

private:
    LayoutDimensions dims;
    bool menuOpen{false};
    int menuLevel{0}; // 0 = Main, 1 = File Submenu, 2 = New Submenu
    size_t selectedMenuIndex{0};
    size_t selectedFileMenuIndex{0};
    size_t selectedNewMenuIndex{0};

    std::vector<std::string> menuItems;
    std::vector<std::string> fileMenuItems;
    std::vector<std::string> newMenuItems;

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
