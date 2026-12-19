#include "SyntaxChecker.hpp"
#include <stack>
#include <cctype>

namespace Tide {

std::vector<SyntaxError> SyntaxChecker::check(const std::vector<std::string>& lines) const {
    std::vector<SyntaxError> errors;
    std::stack<std::pair<char, size_t>> bracketStack; // char and lineIndex

    for (size_t row = 0; row < lines.size(); ++row) {
        const std::string& line = lines[row];
        bool inString = false;
        char stringChar = '\0';
        size_t stringStartCol = 0;

        for (size_t col = 0; col < line.size(); ++col) {
            char c = line[col];

            // Ignore comments
            if (!inString && col + 1 < line.size() && line[col] == '/' && line[col + 1] == '/') {
                break;
            }

            // String literals
            if (c == '"' || c == '\'') {
                if (!inString) {
                    inString = true;
                    stringChar = c;
                    stringStartCol = col;
                } else if (stringChar == c) {
                    if (col == 0 || line[col - 1] != '\\') {
                        inString = false;
                    }
                }
                continue;
            }

            if (inString) continue;

            // Bracket checking
            if (c == '(' || c == '{' || c == '[') {
                bracketStack.push({c, row});
            } else if (c == ')' || c == '}' || c == ']') {
                if (bracketStack.empty()) {
                    errors.push_back({row, col, std::string("Unexpected closing bracket '") + c + "'"});
                } else {
                    char open = bracketStack.top().first;
                    bracketStack.pop();
                    if ((c == ')' && open != '(') ||
                        (c == '}' && open != '{') ||
                        (c == ']' && open != '[')) {
                        errors.push_back({row, col, std::string("Mismatched bracket '") + c + "', expected match for '" + open + "'"});
                    }
                }
            }
        }

        // Unclosed string literal on line
        if (inString) {
            errors.push_back({row, stringStartCol, "Unclosed string literal"});
        }

        // Missing semicolon check (heuristic for return, var declaration lines)
        std::string trimmed = line;
        while (!trimmed.empty() && std::isspace(static_cast<unsigned char>(trimmed.back()))) {
            trimmed.pop_back();
        }
        if (!trimmed.empty() && trimmed.back() != ';' && trimmed.back() != '{' && trimmed.back() != '}' && trimmed.back() != ':' && trimmed.front() != '#') {
            if (trimmed.rfind("return", 0) == 0 || trimmed.rfind("int ", 0) == 0 || trimmed.rfind("double ", 0) == 0 || trimmed.rfind("auto ", 0) == 0) {
                errors.push_back({row, trimmed.size(), "Possible missing semicolon ';'"});
            }
        }
    }

    // Unclosed open brackets at EOF
    while (!bracketStack.empty()) {
        auto [open, row] = bracketStack.top();
        bracketStack.pop();
        errors.push_back({row, 0, std::string("Unclosed bracket '") + open + "'"});
    }

    return errors;
}

bool SyntaxChecker::hasErrorOnLine(size_t lineIndex, const std::vector<SyntaxError>& errors) const {
    for (const auto& err : errors) {
        if (err.lineIndex == lineIndex) return true;
    }
    return false;
}

std::string SyntaxChecker::getErrorTextForLine(size_t lineIndex, const std::vector<SyntaxError>& errors) const {
    for (const auto& err : errors) {
        if (err.lineIndex == lineIndex) return err.message;
    }
    return "";
}

} // namespace Tide
