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

private:
    LayoutDimensions dims;

    void renderHeader(int cols);
    void renderSidebar(const std::vector<std::string>& files, int startRow, int height, int width);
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
