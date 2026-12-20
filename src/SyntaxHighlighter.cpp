#include "SyntaxHighlighter.hpp"
#include <cctype>
#include <sstream>

namespace Tide {

SyntaxHighlighter::SyntaxHighlighter() {
    keywords = {
        "if", "else", "for", "while", "do", "switch", "case", "default",
        "return", "break", "continue", "goto", "try", "catch", "throw",
        "class", "struct", "union", "enum", "namespace", "using", "typedef",
        "public", "private", "protected", "virtual", "override", "final",
        "template", "typename", "concept", "requires", "const", "constexpr",
        "consteval", "static", "inline", "explicit", "mutable", "friend",
        "new", "delete", "sizeof", "alignof", "decltype", "noexcept"
    };

    types = {
        "int", "char", "short", "long", "float", "double", "bool", "void",
        "auto", "size_t", "ssize_t", "uint8_t", "uint16_t", "uint32_t",
        "uint64_t", "int8_t", "int16_t", "int32_t", "int64_t", "string",
        "vector", "map", "set", "unordered_map", "unordered_set", "pair"
    };

    preprocessors = {
        "#include", "#define", "#pragma", "#ifdef", "#ifndef", "#endif",
        "#if", "#else", "#elif", "#undef", "#error"
    };
}

std::vector<Token> SyntaxHighlighter::tokenize(const std::string& line, bool& inMultiLineComment) const {
    std::vector<Token> tokens;
    size_t i = 0;
    size_t n = line.size();

    while (i < n) {
        // Multi-line comment continuation
        if (inMultiLineComment) {
            size_t endComment = line.find("*/", i);
            if (endComment != std::string::npos) {
                tokens.push_back({TokenType::Comment, line.substr(i, endComment - i + 2)});
                i = endComment + 2;
                inMultiLineComment = false;
            } else {
                tokens.push_back({TokenType::Comment, line.substr(i)});
                break;
            }
            continue;
        }

        // Single line comment
        if (i + 1 < n && line[i] == '/' && line[i + 1] == '/') {
            tokens.push_back({TokenType::Comment, line.substr(i)});
            break;
        }

        // Multi-line comment start
        if (i + 1 < n && line[i] == '/' && line[i + 1] == '*') {
            inMultiLineComment = true;
            size_t endComment = line.find("*/", i + 2);
            if (endComment != std::string::npos) {
                tokens.push_back({TokenType::Comment, line.substr(i, endComment - i + 2)});
                i = endComment + 2;
                inMultiLineComment = false;
            } else {
                tokens.push_back({TokenType::Comment, line.substr(i)});
                break;
            }
            continue;
        }

        // Preprocessor directive
        if (line[i] == '#') {
            size_t start = i;
            while (i < n && !std::isspace(static_cast<unsigned char>(line[i]))) {
                i++;
            }
            std::string word = line.substr(start, i - start);
            if (preprocessors.count(word)) {
                tokens.push_back({TokenType::Preprocessor, word});
            } else {
                tokens.push_back({TokenType::Normal, word});
            }
            continue;
        }

        // String literal
        if (line[i] == '"' || line[i] == '\'') {
            char quote = line[i];
            size_t start = i++;
            while (i < n && line[i] != quote) {
                if (line[i] == '\\' && i + 1 < n) {
                    i += 2;
                } else {
                    i++;
                }
            }
            if (i < n && line[i] == quote) i++;
            tokens.push_back({TokenType::String, line.substr(start, i - start)});
            continue;
        }

        // Number literal
        if (std::isdigit(static_cast<unsigned char>(line[i]))) {
            size_t start = i;
            while (i < n && (std::isalnum(static_cast<unsigned char>(line[i])) || line[i] == '.')) {
                i++;
            }
            tokens.push_back({TokenType::Number, line.substr(start, i - start)});
            continue;
        }

        // Identifier / Keyword / Type
        if (std::isalpha(static_cast<unsigned char>(line[i])) || line[i] == '_') {
            size_t start = i;
            while (i < n && (std::isalnum(static_cast<unsigned char>(line[i])) || line[i] == '_')) {
                i++;
            }
            std::string word = line.substr(start, i - start);
            if (keywords.count(word)) {
                tokens.push_back({TokenType::Keyword, word});
            } else if (types.count(word)) {
                tokens.push_back({TokenType::Type, word});
            } else {
                tokens.push_back({TokenType::Normal, word});
            }
            continue;
        }

        // Other characters / whitespace
        tokens.push_back({TokenType::Normal, std::string(1, line[i])});
        i++;
    }

    return tokens;
}

std::string SyntaxHighlighter::highlightAnsi(const std::string& line, bool& inMultiLineComment) const {
    auto tokens = tokenize(line, inMultiLineComment);
    std::ostringstream oss;

    for (const auto& token : tokens) {
        switch (token.type) {
            case TokenType::Keyword:
                oss << "\033[1;38;5;208m" << token.text << "\033[0m"; // Flame Orange bold
                break;
            case TokenType::Type:
                oss << "\033[1;38;5;39m" << token.text << "\033[0m";  // Cyan bold
                break;
            case TokenType::Preprocessor:
                oss << "\033[38;5;220m" << token.text << "\033[0m";   // Molten Gold
                break;
            case TokenType::String:
                oss << "\033[38;5;82m" << token.text << "\033[0m";    // Green
                break;
            case TokenType::Number:
                oss << "\033[38;5;141m" << token.text << "\033[0m";   // Purple
                break;
            case TokenType::Comment:
                oss << "\033[38;5;244m" << token.text << "\033[0m";   // Dim Grey
                break;
            default:
                oss << token.text;
                break;
        }
    }

    return oss.str();
}

} // namespace Tide
