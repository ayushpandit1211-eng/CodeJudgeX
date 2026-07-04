#include "Comparator.h"
#include <fstream>
#include <string>

bool Comparator::compareFiles(const std::string& expectedPath, const std::string& actualPath) {
    std::ifstream expected(expectedPath);
    std::ifstream actual(actualPath);

    std::string a, b;

    while (true) {
        bool hasExpected = (expected >> a);
        bool hasActual = (actual >> b);

        if (!hasExpected && !hasActual) return true;
        if (hasExpected != hasActual) return false;
        if (a != b) return false;
    }
}
