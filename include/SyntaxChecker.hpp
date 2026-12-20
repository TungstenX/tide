#pragma once

#include <string>
#include <vector>

namespace Tide {

struct SyntaxError {
    size_t lineIndex{0};
    size_t colIndex{0};
    std::string message;
};

class SyntaxChecker {
public:
    std::vector<SyntaxError> check(const std::vector<std::string>& lines) const;
    bool hasErrorOnLine(size_t lineIndex, const std::vector<SyntaxError>& errors) const;
    std::string getErrorTextForLine(size_t lineIndex, const std::vector<SyntaxError>& errors) const;
};

} // namespace Tide
