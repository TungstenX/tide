#pragma once

#include <string>
#include <vector>
#include <unordered_set>

namespace Tide {

enum class TokenType {
    Normal,
    Keyword,
    Type,
    Preprocessor,
    String,
    Number,
    Comment
};

struct Token {
    TokenType type;
    std::string text;
};

class SyntaxHighlighter {
public:
    SyntaxHighlighter();

    std::vector<Token> tokenize(const std::string& line, bool& inMultiLineComment) const;
    std::string highlightAnsi(const std::string& line, bool& inMultiLineComment) const;

private:
    std::unordered_set<std::string> keywords;
    std::unordered_set<std::string> types;
    std::unordered_set<std::string> preprocessors;
};

} // namespace Tide
