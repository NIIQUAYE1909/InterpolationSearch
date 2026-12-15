// test_search.cpp - prints the test table and writes test_results.csv (run from any folder).
#include <fstream>
#include <iomanip>
#include <iostream>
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
};

static std::string describe(const std::vector<int>& v, int target) {
    std::string s = "[";
    for (std::size_t i = 0; i < v.size() && i < 6; ++i) s += (i ? "," : "") + std::to_string(v[i]);
    if (v.size() > 6) s += ",... n=" + std::to_string(v.size());
    return s + "] t=" + std::to_string(target);
}

int main() {
    std::vector<int> big;
    for (int i = 0; i < 100000; ++i) big.push_back(i * 2);
    std::vector<int> powers;
    for (int i = 0; i < 30; ++i) powers.push_back(1 << i);

    std::vector<TestCase> cases = {
        {"Random sorted, middle", {3, 8, 14, 21, 27, 35, 42, 50, 58, 66}, 27, {4}, false},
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
    };

    std::ofstream csv("test_results.csv");
    csv << "Test case,Input,Expected,Actual,Result\n";
    std::cout << std::left << std::setw(30) << "Test case" << std::setw(36) << "Input" << std::setw(18)
              << "Expected" << std::setw(10) << "Actual" << "Result\n";
    int passed = 0;
    for (const auto& c : cases) {
        std::string actual, expectedText;
        bool ok = false;
        try {
            SearchResult r = interpolationSearch(c.data, c.target);
            actual = std::to_string(r.index);
            for (int e : c.expected) if (e == r.index) ok = true;
            // cross-check present/absent against binary search
            ok = ok && ((binarySearch(c.data, c.target).index == kNotFound) == (r.index == kNotFound));
        } catch (const std::invalid_argument&) {
            actual = "rejected";
            ok = c.expectError;
        }
        if (c.expectError) expectedText = "rejected";
        else for (std::size_t i = 0; i < c.expected.size(); ++i) expectedText += (i ? "/" : "") + std::to_string(c.expected[i]);
        passed += ok;
        std::string in = describe(c.data, c.target);
        std::cout << std::left << std::setw(30) << c.name << std::setw(36) << in << std::setw(18)
                  << expectedText << std::setw(10) << actual << (ok ? "PASS" : "FAIL") << "\n";
        csv << '"' << c.name << "\",\"" << in << "\",\"" << expectedText << "\"," << actual << ","
            << (ok ? "PASS" : "FAIL") << "\n";
    }
    std::cout << "\n" << passed << "/" << cases.size() << " passed. Saved test_results.csv\n";
    return passed == static_cast<int>(cases.size()) ? 0 : 1;
}
