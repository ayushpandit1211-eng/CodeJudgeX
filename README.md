# CodeJudgeX — Automated Test Case Generator and Validator

CodeJudgeX is a C++ based stress-testing framework for validating optimized DSA solutions against brute-force implementations.

## Why this project?

While solving DSA problems, many solutions pass sample test cases but fail on hidden edge cases. CodeJudgeX automates this process by:

- generating random and edge-case inputs,
- running both brute-force and optimized solutions,
- comparing expected vs actual output,
- measuring execution time,
- logging failed test cases for reproducible debugging,
- generating a CSV report.

## Architecture

```text
Test Generator
      ↓
Input File
      ↓
Brute Force Runner → expected.txt
      ↓
Optimized Runner → actual.txt
      ↓
Output Comparator
      ↓
Failure Logger + CSV Report
```

## CS fundamentals used

- **DSA:** brute-force vs optimized validation
- **OOPs:** modular classes for generation, execution, comparison, logging and timing
- **OS:** process execution and I/O redirection
- **File System:** input/output files, failure logs and CSV reports
- **SDET Concepts:** test-case generation, expected-vs-actual comparison, edge-case testing and reproducible bug reports

## Folder Structure

```text
CodeJudgeX/
├── include/
│   ├── Comparator.h
│   ├── Logger.h
│   ├── ProcessRunner.h
│   ├── TestGenerator.h
│   └── Timer.h
├── src/
│   ├── main.cpp
│   ├── Comparator.cpp
│   ├── Logger.cpp
│   ├── ProcessRunner.cpp
│   ├── TestGenerator.cpp
│   └── Timer.cpp
├── problems/
│   └── max_subarray/
│       ├── brute.cpp
│       └── optimized.cpp
├── reports/
└── failed_tests/
```

## Build

### Linux / GitHub Codespaces

```bash
g++ -std=c++17 -O2 problems/max_subarray/brute.cpp -o brute
g++ -std=c++17 -O2 problems/max_subarray/optimized.cpp -o optimized

g++ -std=c++17 -O2 -I include \
    src/main.cpp src/Comparator.cpp src/Logger.cpp \
    src/ProcessRunner.cpp src/TestGenerator.cpp src/Timer.cpp \
    -o codejudgex
```

### Windows MinGW

```bash
g++ -std=c++17 -O2 problems/max_subarray/brute.cpp -o brute.exe
g++ -std=c++17 -O2 problems/max_subarray/optimized.cpp -o optimized.exe

g++ -std=c++17 -O2 -I include src/main.cpp src/Comparator.cpp src/Logger.cpp src/ProcessRunner.cpp src/TestGenerator.cpp src/Timer.cpp -o codejudgex.exe
```

## Run

```bash
./codejudgex 1000
```

On Windows:

```bash
codejudgex.exe 1000
```

## Sample Output

```text
========== CodeJudgeX Summary ==========
Total Tests Run     : 1000
Passed              : 1000
Failed              : 0
Report Saved To     : reports/report.csv
=======================================
```
The framework was tested successfully on 1000 generated test cases for the Maximum Subarray Sum problem.

If a mismatch occurs, the failing input, expected output and actual output are saved inside `failed_tests/`.

## Current Sample Problem

The included sample problem is **Maximum Subarray Sum**.

- `brute.cpp` uses an O(n^2) approach.
- `optimized.cpp` uses Kadane's algorithm.

This can be extended to other DSA problems by replacing the brute and optimized solution files.
