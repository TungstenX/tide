#include "Terminal.hpp"
#include <unistd.h>
#include <sys/ioctl.h>
#include <iostream>

namespace Tide {

Terminal& Terminal::instance() {
    static Terminal inst;
    return inst;
}

Terminal::~Terminal() {
    disableRawMode();
}

bool Terminal::enableRawMode() {
    if (rawModeEnabled) return true;

    if (tcgetattr(STDIN_FILENO, &origTermios) == -1) {
        return false;
    }

    termios raw = origTermios;
    raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
    raw.c_oflag &= ~(OPOST);
    raw.c_cflag |= (CS8);
    raw.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 1; // 100ms timeout

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1) {
        return false;
    }

    rawModeEnabled = true;
    return true;
}

void Terminal::disableRawMode() {
    if (rawModeEnabled) {
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &origTermios);
        rawModeEnabled = false;
        showCursor();
    }
}

TermSize Terminal::getSize() {
    winsize ws{};
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1 || ws.ws_col == 0) {
        return {24, 80};
    }
    return {ws.ws_row, ws.ws_col};
}

void Terminal::clearScreen() {
    std::cout << "\033[2J\033[H" << std::flush;
}

void Terminal::setCursorPosition(int row, int col) {
    std::cout << "\033[" << row << ";" << col << "H" << std::flush;
}

void Terminal::hideCursor() {
    std::cout << "\033[?25l" << std::flush;
}

void Terminal::showCursor() {
    std::cout << "\033[?25h" << std::flush;
}

int Terminal::readKey() {
    char c = '\0';
    ssize_t nread = read(STDIN_FILENO, &c, 1);
    if (nread <= 0) return 0;

    if (c == '\033') {
        char seq[3];
        if (read(STDIN_FILENO, &seq[0], 1) <= 0) return '\033';
        if (seq[0] == '\\') return 2004; // Alt + \ keymap
        if (read(STDIN_FILENO, &seq[1], 1) <= 0) return '\033';

        if (seq[0] == '[') {
            switch (seq[1]) {
                case 'A': return 1000; // Arrow Up
                case 'B': return 1001; // Arrow Down
                case 'C': return 1002; // Arrow Right
                case 'D': return 1003; // Arrow Left
            }
        }
    }

    return static_cast<unsigned char>(c);
}

bool Terminal::isRealTTYConsole() {
    const char* termEnv = getenv("TERM");
    if (termEnv) {
        std::string t(termEnv);
        if (t == "linux" || t == "console" || t == "vt100" || t == "vt102" || t == "dumb") {
            return true;
        }
    }
    const char* ttyName = ttyname(STDIN_FILENO);
    if (ttyName) {
        std::string name(ttyName);
        if (name.find("/dev/tty") == 0 && name.find("/dev/ttyS") == std::string::npos && name.find("pts") == std::string::npos) {
            return true;
        }
    }
    return false;
}

std::string Terminal::getIcon(const std::string& unicodeIcon, const std::string& asciiFallback) {
    if (isRealTTYConsole()) {
        return asciiFallback;
    }
    return unicodeIcon;
}

} // namespace Tide
