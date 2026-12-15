// test_search.cpp - prints the test table and writes test_results.csv (run from any folder).
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

#include "interpolation_search.hpp"

using namespace isearch;

struct TestCase {
    std::string name;
    std::vector<int> data;
    int target;
    std::vector<int> expected;  // acceptable indices
    bool expectError;
    bool preprocessSort = false;
};

static std::string describe(const std::vector<int>& v, int target) {
    std::string s = "[";
    for (std::size_t i = 0; i < v.size() && i < 6; ++i) s += (i ? "," : "") + std::to_string(v[i]);
    if (v.size() > 6) s += ",... n=" + std::to_string(v.size());
    return s + "] t=" + std::to_string(target);
}

static std::string formatExpected(const std::vector<int>& expected) {
    std::string out;
    for (std::size_t i = 0; i < expected.size(); ++i) out += (i ? "/" : "") + std::to_string(expected[i]);
    return out;
}

int main() {
    std::vector<int> big;
    for (int i = 0; i < 100000; ++i) big.push_back(i * 2);
    std::vector<int> powers;
    for (int i = 0; i < 30; ++i) powers.push_back(1 << i);

    std::mt19937 rng(373);
    std::vector<int> randomSorted;
    while (randomSorted.size() < 25) {
        int val = static_cast<int>(rng() % 500) - 100;
        if (std::find(randomSorted.begin(), randomSorted.end(), val) == randomSorted.end()) {
            randomSorted.push_back(val);
        }
    }
    insertionSort(randomSorted);
    int randPresentIdx = 12;
    int randPresentTarget = randomSorted[randPresentIdx];
    int randAbsentTarget = randomSorted[12] + 1;
    while (std::find(randomSorted.begin(), randomSorted.end(), randAbsentTarget) != randomSorted.end()) {
        ++randAbsentTarget;
    }

    std::vector<TestCase> cases = {
        {"Sorted dataset, middle", {3, 8, 14, 21, 27, 35, 42, 50, 58, 66}, 27, {4}, false},
        {"Random sorted (PRNG), present", randomSorted, randPresentTarget, {randPresentIdx}, false},
        {"Random sorted (PRNG), absent", randomSorted, randAbsentTarget, {-1}, false},
        {"Target at first position", {3, 8, 14, 21, 27}, 3, {0}, false},
        {"Target at last position", {3, 8, 14, 21, 27}, 27, {4}, false},
        {"Absent (inside range)", {3, 8, 14, 21, 27}, 15, {-1}, false},
        {"Absent (below minimum)", {3, 8, 14, 21, 27}, -5, {-1}, false},
        {"Absent (above maximum)", {3, 8, 14, 21, 27}, 99, {-1}, false},
        {"Empty dataset", {}, 5, {-1}, false},
        {"Single element, present", {7}, 7, {0}, false},
        {"Single element, absent", {7}, 8, {-1}, false},
        {"Duplicates (any index ok)", {1, 2, 2, 2, 5}, 2, {1, 2, 3}, false},
        {"All values equal", {4, 4, 4, 4}, 4, {0, 1, 2, 3}, false},
        {"Negative values", {-40, -17, -3, 0, 12}, -17, {1}, false},
        {"Large (100,000), present", big, 123456, {61728}, false},
        {"Large (100,000), absent", big, 123457, {-1}, false},
        {"Skewed (powers of 2)", powers, 1 << 20, {20}, false},
        {"Unsorted input rejected", {5, 1, 4}, 4, {}, true},
        {"Reverse-sorted rejected", {50, 40, 30, 20, 10}, 20, {}, true},
        {"Reverse-sorted preprocessed", {50, 40, 30, 20, 10}, 20, {1}, false, true},
    };

    std::ofstream csv("test_results.csv");
    csv << "Test case,Input,Expected,Actual,Result\n";
    std::cout << std::left << std::setw(34) << "Test case" << std::setw(42) << "Input" << std::setw(14)
              << "Expected" << std::setw(12) << "Actual" << "Result\n";
    int passed = 0;
    int total = 0;

    auto recordRow = [&](const std::string& name, const std::string& in, const std::string& expectedText,
                         const std::string& actual, bool ok) {
        ++total;
        passed += ok;
        std::cout << std::left << std::setw(34) << name << std::setw(42) << in << std::setw(14)
                  << expectedText << std::setw(12) << actual << (ok ? "PASS" : "FAIL") << "\n";
        csv << '"' << name << "\",\"" << in << "\",\"" << expectedText << "\",\"" << actual << "\","
            << (ok ? "PASS" : "FAIL") << "\n";
    };

    for (const auto& c : cases) {
        std::string actual;
        std::string expectedText = c.expectError ? "rejected" : formatExpected(c.expected);
        bool ok = false;
        std::vector<int> arr = c.data;
        if (c.preprocessSort) insertionSort(arr);
        try {
            std::vector<Step> trace;
            SearchResult r = interpolationSearch(arr, c.target, c.name == "All values equal" ? &trace : nullptr);
            actual = std::to_string(r.index);
            for (int e : c.expected) if (e == r.index) ok = true;
            // cross-check present/absent against binary search
            ok = ok && ((binarySearch(arr, c.target).index == kNotFound) == (r.index == kNotFound));
            if (c.name == "All values equal") {
                bool hasEqualMsg = false, hasDivZero = false;
                for (const auto& s : trace) {
                    if (s.message.find("All remaining values equal") != std::string::npos) hasEqualMsg = true;
                    if (s.message.find("/(4-4)") != std::string::npos) hasDivZero = true;
                }
                ok = ok && hasEqualMsg && !hasDivZero;
            }
        } catch (const std::invalid_argument&) {
            actual = "rejected";
            ok = c.expectError;
        }
        recordRow(c.name, describe(c.data, c.target), expectedText, actual, ok);
    }

    // Input validation tests matching GUI dataset/target parsing rules
    std::string over100;
    for (int i = 0; i <= static_cast<int>(kMaxDatasetItems); ++i) over100 += (i ? "," : "") + std::to_string(i);

    struct ValidationCase {
        std::string name;
        std::string raw;
        bool isTarget;
        bool expectValid;
        std::string inputDesc;
    };

    std::vector<ValidationCase> valCases = {
        {"Invalid dataset: empty", "", false, false, "''"},
        {"Invalid dataset: non-numeric", "3, abc, 9", false, false, "'3, abc, 9'"},
        {"Invalid dataset: decimal", "3, 4.5, 9", false, false, "'3, 4.5, 9'"},
        {"Invalid dataset: out of range", "3, 1000000001", false, false, "'3, 1000000001'"},
        {"Invalid dataset: >100 items", over100, false, false, "101 elements"},
        {"Valid dataset: mixed delimiters", " -10, 0 ; 10 ", false, true, "' -10, 0 ; 10 '"},
        {"Invalid target: empty", "   ", true, false, "t='   '"},
        {"Invalid target: non-numeric", "xyz", true, false, "t='xyz'"},
        {"Invalid target: out of range", "9999999999", true, false, "t='9999999999'"},
        {"Valid target: whitespace trimmed", " -42 ", true, true, "t=' -42 '"},
    };

    for (const auto& vc : valCases) {
        std::string err;
        bool valid = false;
        if (vc.isTarget) {
            int out = 0;
            valid = parseTarget(vc.raw, out, err);
        } else {
            std::vector<int> out;
            valid = parseDataset(vc.raw, out, err);
        }
        std::string expectedText = vc.expectValid ? "accepted" : "rejected";
        std::string actual = valid ? "accepted" : "rejected";
        recordRow(vc.name, vc.inputDesc, expectedText, actual, valid == vc.expectValid);
    }

    std::cout << "\n" << passed << "/" << total << " passed. Saved test_results.csv\n";
    return passed == total ? 0 : 1;
}
