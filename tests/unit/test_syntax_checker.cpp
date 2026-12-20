#include "SyntaxChecker.hpp"
#include <cassert>
#include <iostream>

int main() {
    std::cout << "[UNIT TEST] SyntaxChecker Testing..." << std::endl;
    Tide::SyntaxChecker checker;

    // Test 1: Valid C++ code has 0 errors
    std::vector<std::string> validCode = {
        "#include <iostream>",
        "int main() {",
        "    return 0;",
        "}"
    };
    auto errors1 = checker.check(validCode);
    assert(errors1.empty());

    // Test 2: Mismatched bracket error detection
    std::vector<std::string> badCode1 = {
        "int main() {",
        "    return 0;]"
    };
    auto errors2 = checker.check(badCode1);
    assert(!errors2.empty());
    assert(checker.hasErrorOnLine(1, errors2));

    // Test 3: Unclosed string literal detection
    std::vector<std::string> badCode2 = {
        "auto str = \"unclosed string;",
        "return 0;"
    };
    auto errors3 = checker.check(badCode2);
    assert(!errors3.empty());
    assert(checker.hasErrorOnLine(0, errors3));

    std::cout << "  ✓ SyntaxChecker Unit Tests Passed!" << std::endl;
    return 0;
}
