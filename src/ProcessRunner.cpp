#include "ProcessRunner.h"
#include <cstdlib>

int ProcessRunner::runProgram(const std::string& executablePath,
                              const std::string& inputPath,
                              const std::string& outputPath) {
#ifdef _WIN32
    std::string command = executablePath + " < " + inputPath + " > " + outputPath;
#else
    std::string command = "./" + executablePath + " < " + inputPath + " > " + outputPath;
#endif
    return system(command.c_str());
}
