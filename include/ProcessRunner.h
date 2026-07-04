#pragma once
#include <string>

class ProcessRunner {
public:
    int runProgram(const std::string& executablePath,
                   const std::string& inputPath,
                   const std::string& outputPath);
};
