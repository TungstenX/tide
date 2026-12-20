#pragma once

#include <string>
#include <vector>

namespace Tide {

enum class BuildStatus {
    Idle,
    Running,
    Success,
    Failed
};

struct BuildOutputLine {
    std::string text;
    bool isError{false};
    bool isWarning{false};
};

class BuildEngine {
public:
    BuildEngine() = default;

    bool runBuild(const std::string& buildCommand = "make");
    bool compileFile(const std::string& sourceFile, const std::string& outputFile = "");

    BuildStatus getStatus() const { return status; }
    int getExitCode() const { return exitCode; }
    const std::vector<BuildOutputLine>& getOutput() const { return outputLines; }
    void clearOutput() { outputLines.clear(); status = BuildStatus::Idle; }

private:
    BuildStatus status{BuildStatus::Idle};
    int exitCode{0};
    std::vector<BuildOutputLine> outputLines;

    void processLine(const std::string& line);
};

} // namespace Tide
