#include "BuildEngine.hpp"
#include <cassert>
#include <iostream>

int main() {
    std::cout << "[UNIT TEST] BuildEngine Testing..." << std::endl;
    Tide::BuildEngine engine;

    // Test 1: Successful command execution
    bool ok = engine.runBuild("echo 'compilation test'");
    assert(ok);
    assert(engine.getStatus() == Tide::BuildStatus::Success);
    assert(!engine.getOutput().empty());

    // Test 2: Error line classification
    bool fail = engine.runBuild("echo 'error: syntax error in main.cpp' && false");
    assert(!fail);
    assert(engine.getStatus() == Tide::BuildStatus::Failed);

    bool foundClassifiedError = false;
    for (const auto& line : engine.getOutput()) {
        if (line.isError) {
            foundClassifiedError = true;
            break;
        }
    }
    assert(foundClassifiedError);

    std::cout << "  ✓ BuildEngine Unit Tests Passed!" << std::endl;
    return 0;
}
