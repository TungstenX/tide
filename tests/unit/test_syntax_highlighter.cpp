#include "SyntaxHighlighter.hpp"
#include <cassert>
#include <iostream>

int main() {
    std::cout << "[UNIT TEST] SyntaxHighlighter Testing..." << std::endl;
    Tide::SyntaxHighlighter hl;
    bool inComment = false;

    // Test 1: Preprocessor & Type
    auto tokens1 = hl.tokenize("#include <iostream>", inComment);
    assert(!tokens1.empty());
    assert(tokens1[0].type == Tide::TokenType::Preprocessor);

    // Test 2: Keywords & Strings
    auto tokens2 = hl.tokenize("if (x == 10) return \"hello\";", inComment);
    bool foundKeywordIf = false;
    bool foundKeywordReturn = false;
    bool foundString = false;
    for (const auto& t : tokens2) {
        if (t.type == Tide::TokenType::Keyword && t.text == "if") foundKeywordIf = true;
        if (t.type == Tide::TokenType::Keyword && t.text == "return") foundKeywordReturn = true;
        if (t.type == Tide::TokenType::String && t.text == "\"hello\"") foundString = true;
    }
    assert(foundKeywordIf);
    assert(foundKeywordReturn);
    assert(foundString);

    // Test 3: Single line comment
    auto tokens3 = hl.tokenize("// This is a comment", inComment);
    assert(tokens3[0].type == Tide::TokenType::Comment);

    std::cout << "  ✓ SyntaxHighlighter Unit Tests Passed!" << std::endl;
    return 0;
}
