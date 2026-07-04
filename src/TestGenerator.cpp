#include "TestGenerator.h"
#include <fstream>
#include <chrono>
#include <algorithm>

TestGenerator::TestGenerator() {
    rng.seed((unsigned)std::chrono::steady_clock::now().time_since_epoch().count());
}

std::vector<int> TestGenerator::generateArray(int testId) {
    // Mix fixed edge cases with random tests.
    if (testId == 1) return {-5};                         // single negative
    if (testId == 2) return {0};                          // single zero
    if (testId == 3) return {-5, -2, -8, -1};             // all negative
    if (testId == 4) return {1, 2, 3, 4, 5};              // all positive
    if (testId == 5) return {5, -10, 7, -2, 3};           // mixed
    if (testId == 6) return {1000000000, -1, 1000000000}; // overflow check if int used badly

    std::uniform_int_distribution<int> nDist(1, 100);
    std::uniform_int_distribution<int> valDist(-1000, 1000);

    int n = nDist(rng);
    std::vector<int> arr(n);

    for (int i = 0; i < n; i++) {
        arr[i] = valDist(rng);
    }

    return arr;
}

void TestGenerator::writeInputFile(const std::string& filePath, const std::vector<int>& arr) {
    std::ofstream fout(filePath);
    fout << arr.size() << "\n";
    for (int i = 0; i < (int)arr.size(); i++) {
        fout << arr[i] << (i + 1 == (int)arr.size() ? '\n' : ' ');
    }
}
