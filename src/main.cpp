#include "TestGenerator.h"
#include "ProcessRunner.h"
#include "Comparator.h"
#include "Logger.h"
#include "Timer.h"

#include <iostream>
#include <filesystem>
#include <string>
#include <vector>
#include <cstdlib>

int main(int argc, char* argv[]) {
    int totalTests = 100;
    if (argc >= 2) {
        totalTests = std::atoi(argv[1]);
        if (totalTests <= 0) totalTests = 100;
    }

#ifdef _WIN32
    std::string bruteExe = "brute.exe";
    std::string optimizedExe = "optimized.exe";
#else
    std::string bruteExe = "brute";
    std::string optimizedExe = "optimized";
#endif

    std::filesystem::create_directories("temp");
    std::filesystem::create_directories("reports");
    std::filesystem::create_directories("failed_tests");

    std::string inputPath = "temp/input.txt";
    std::string expectedPath = "temp/expected.txt";
    std::string actualPath = "temp/actual.txt";
    std::string reportPath = "reports/report.csv";

    TestGenerator generator;
    ProcessRunner runner;
    Comparator comparator;
    Logger logger;
    Timer timer;

    logger.initializeReport(reportPath);

    int passed = 0;
    int failed = 0;

    for (int testId = 1; testId <= totalTests; testId++) {
        std::vector<int> arr = generator.generateArray(testId);
        generator.writeInputFile(inputPath, arr);

        timer.start();
        int bruteCode = runner.runProgram(bruteExe, inputPath, expectedPath);
        long long bruteTime = timer.stopMilliseconds();

        timer.start();
        int optimizedCode = runner.runProgram(optimizedExe, inputPath, actualPath);
        long long optimizedTime = timer.stopMilliseconds();

        bool sameOutput = false;
        std::string errorType = "None";

        if (bruteCode != 0 || optimizedCode != 0) {
            errorType = "RuntimeError";
        } else {
            sameOutput = comparator.compareFiles(expectedPath, actualPath);
            if (!sameOutput) errorType = "WrongAnswer";
        }

        if (errorType == "None") {
            passed++;
            logger.appendReport(reportPath, testId, "PASS", (int)arr.size(), bruteTime, optimizedTime, "None");
        } else {
            failed++;
            logger.appendReport(reportPath, testId, "FAIL", (int)arr.size(), bruteTime, optimizedTime, errorType);
            logger.saveFailure(testId, inputPath, expectedPath, actualPath);

            std::cout << "\nWrong Answer / Error Found on Test " << testId << "\n";
            std::cout << "Failing files saved inside failed_tests/\n";
            std::cout << "Stopping after first failure for easy debugging.\n";
            break;
        }
    }

    std::cout << "\n========== CodeJudgeX Summary ==========\n";
    std::cout << "Total Tests Run     : " << passed + failed << "\n";
    std::cout << "Passed              : " << passed << "\n";
    std::cout << "Failed              : " << failed << "\n";
    std::cout << "Report Saved To     : " << reportPath << "\n";
    std::cout << "=======================================\n";

    return 0;
}
