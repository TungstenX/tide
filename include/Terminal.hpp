#pragma once

#include <string>
#include <termios.h>

namespace Tide {

struct TermSize {
    int rows{24};
    int cols{80};
};

class Terminal {
public:
    static Terminal& instance();

    bool enableRawMode();
    void disableRawMode();
    TermSize getSize();

    void clearScreen();
    void setCursorPosition(int row, int col);
    void hideCursor();
    void showCursor();

    int readKey();

    bool isRealTTYConsole();
    std::string getIcon(const std::string& unicodeIcon, const std::string& asciiFallback);

private:
    Terminal() = default;
    ~Terminal();

    termios origTermios{};
    bool rawModeEnabled{false};
};

} // namespace Tide
