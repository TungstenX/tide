#include "BuildEngine.hpp"
#include <array>
#include <memory>
#include <cstdio>
#include <iostream>
#include <filesystem>

namespace Tide {

void BuildEngine::processLine(const std::string& line) {
    BuildOutputLine out;
    out.text = line;

    if (line.find("error:") != std::string::npos || line.find("fatal error:") != std::string::npos) {
        out.isError = true;
    } else if (line.find("warning:") != std::string::npos) {
        out.isWarning = true;
    }

    outputLines.push_back(out);
}

bool BuildEngine::runBuild(const std::string& buildCommand) {
    outputLines.clear();
    status = BuildStatus::Running;

    processLine("[Tide Build] Executing: " + buildCommand);

    std::string fullCmd = buildCommand + " 2>&1";
    struct PipeDeleter { void operator()(FILE* f) const { if (f) pclose(f); } };
    std::unique_ptr<FILE, PipeDeleter> pipe(popen(fullCmd.c_str(), "r"));

    if (!pipe) {
        status = BuildStatus::Failed;
        exitCode = -1;
        processLine("[Tide Build Error] Failed to execute process pipe.");
        return false;
    }

    std::array<char, 256> buffer;
    std::string currentLine;

    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr) {
        for (char c : buffer) {
            if (c == '\0') break;
            if (c == '\n') {
                processLine(currentLine);
                currentLine.clear();
            } else {
                currentLine += c;
            }
        }
    }

    if (!currentLine.empty()) {
        processLine(currentLine);
    }

    int rawCode = pclose(pipe.release());
    exitCode = WEXITSTATUS(rawCode);

    if (exitCode == 0) {
        status = BuildStatus::Success;
        processLine("[Tide Build] SUCCESS! Compilation finished with exit code 0.");
        return true;
    } else {
        status = BuildStatus::Failed;
        processLine("[Tide Build] FAILED with exit code: " + std::to_string(exitCode));
        return false;
    }
}

bool BuildEngine::compileFile(const std::string& sourceFile, const std::string& outputFile) {
    std::string out = outputFile;
    if (out.empty()) {
        size_t dotPos = sourceFile.rfind('.');
        out = (dotPos != std::string::npos) ? sourceFile.substr(0, dotPos) : (sourceFile + ".out");
    }

    std::string incFlag = "";
    if (std::filesystem::exists("include")) {
        incFlag = "-Iinclude ";
    }

    std::string cmd = "g++ -std=c++20 -Wall " + incFlag + sourceFile + " -o " + out;
    return runBuild(cmd);
}

} // namespace Tide
