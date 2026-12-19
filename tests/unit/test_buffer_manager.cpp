#include "BufferManager.hpp"
#include <cassert>
#include <iostream>

int main() {
    std::cout << "[UNIT TEST] BufferManager Testing..." << std::endl;
    Tide::BufferManager buffer;

    buffer.setContent({"int main() {", "    return 0;", "}"});
    assert(buffer.getLineCount() == 3);
    assert(buffer.getLine(0) == "int main() {");
    assert(buffer.getLine(1) == "    return 0;");
    assert(buffer.getLine(2) == "}");

    buffer.insertLine(1, "    // Added comment");
    assert(buffer.getLineCount() == 4);
    assert(buffer.getLine(1) == "    // Added comment");

    buffer.updateLine(1, "    int x = 42;");
    assert(buffer.getLine(1) == "    int x = 42;");

    buffer.deleteLine(1);
    assert(buffer.getLineCount() == 3);

    std::cout << "  ✓ BufferManager Unit Tests Passed!" << std::endl;
    return 0;
}
