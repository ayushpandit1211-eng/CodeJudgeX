#pragma once
#include <string>

class Logger {
public:
    void initializeReport(const std::string& reportPath);
    void appendReport(const std::string& reportPath,
                      int testId,
                      const std::string& status,
                      int inputSize,
                      long long bruteTimeMs,
                      long long optimizedTimeMs,
                      const std::string& errorType);

    void saveFailure(int testId,
                     const std::string& inputPath,
                     const std::string& expectedPath,
                     const std::string& actualPath);
};
