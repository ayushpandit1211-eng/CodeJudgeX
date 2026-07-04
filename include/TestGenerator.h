#pragma once
#include <string>
#include <vector>
#include <random>

class TestGenerator {
private:
    std::mt19937 rng;

public:
    TestGenerator();
    std::vector<int> generateArray(int testId);
    void writeInputFile(const std::string& filePath, const std::vector<int>& arr);
};
