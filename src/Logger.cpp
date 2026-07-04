#include "Logger.h"
#include <fstream>
#include <filesystem>

void Logger::initializeReport(const std::string& reportPath) {
    std::filesystem::create_directories("reports");
    std::ofstream fout(reportPath);
    fout << "TestID,Status,InputSize,BruteTimeMs,OptimizedTimeMs,ErrorType\n";
}

void Logger::appendReport(const std::string& reportPath,
                          int testId,
                          const std::string& status,
                          int inputSize,
                          long long bruteTimeMs,
                          long long optimizedTimeMs,
                          const std::string& errorType) {
    std::ofstream fout(reportPath, std::ios::app);
    fout << testId << ","
         << status << ","
         << inputSize << ","
         << bruteTimeMs << ","
         << optimizedTimeMs << ","
         << errorType << "\n";
}

void Logger::saveFailure(int testId,
                         const std::string& inputPath,
                         const std::string& expectedPath,
                         const std::string& actualPath) {
    std::filesystem::create_directories("failed_tests");

    std::filesystem::copy_file(inputPath,
                               "failed_tests/input_" + std::to_string(testId) + ".txt",
                               std::filesystem::copy_options::overwrite_existing);

    std::filesystem::copy_file(expectedPath,
                               "failed_tests/expected_" + std::to_string(testId) + ".txt",
                               std::filesystem::copy_options::overwrite_existing);

    std::filesystem::copy_file(actualPath,
                               "failed_tests/actual_" + std::to_string(testId) + ".txt",
                               std::filesystem::copy_options::overwrite_existing);
}
