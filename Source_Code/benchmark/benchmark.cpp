// benchmark.cpp - counts comparisons and measures time for interpolation, binary and linear search.
// Writes benchmark_results.csv (raw performance data for the report).
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include "interpolation_search.hpp"

using namespace isearch;

template <typename Fn>
static void measure(const Fn& fn, const std::vector<int>& arr, const std::vector<int>& targets,
                    double& avgComparisons, double& avgMicroseconds) {
    long long total = 0;
    auto start = std::chrono::steady_clock::now();
    for (int t : targets) total += fn(arr, t).comparisons;
    auto end = std::chrono::steady_clock::now();
    avgComparisons = static_cast<double>(total) / targets.size();
    avgMicroseconds = std::chrono::duration<double, std::micro>(end - start).count() / targets.size();
}

int main() {
    std::mt19937 rng(373);
    std::ofstream csv("benchmark_results.csv");
    csv << "distribution,n,algorithm,avg_comparisons,avg_time_us\n";
    std::cout << std::left << std::setw(14) << "Distribution" << std::setw(10) << "n" << std::setw(16)
              << "Algorithm" << std::setw(14) << "AvgComps" << "AvgTime(us)\n";

    auto interp = [](const std::vector<int>& a, int t) { return interpolationSearch(a, t, nullptr, false); };
    auto bin = [](const std::vector<int>& a, int t) { return binarySearch(a, t); };
    auto lin = [](const std::vector<int>& a, int t) { return linearSearch(a, t); };

    for (const std::string dist : {"uniform", "skewed"}) {
        std::vector<int> sizes = dist == "uniform" ? std::vector<int>{1000, 10000, 100000, 1000000}
                                                   : std::vector<int>{5, 10, 15, 20, 25, 30};
        for (int n : sizes) {
            std::vector<int> arr(n);
            if (dist == "uniform") {
                for (int i = 0; i < n; ++i) arr[i] = i * 10 + static_cast<int>(rng() % 10);  // sorted, ~uniform
            } else {
                for (int i = 0; i < n; ++i) arr[i] = 1 << i;  // exponential growth: worst case
            }
            std::vector<int> targets(n >= 100000 ? 2000 : 5000);
            for (int& t : targets) t = arr[rng() % n];  // successful searches
            auto run = [&](const std::string& name, auto fn) {
                double c, us;
                measure(fn, arr, targets, c, us);
                csv << dist << "," << n << "," << name << "," << c << "," << us << "\n";
                std::cout << std::left << std::setw(14) << dist << std::setw(10) << n << std::setw(16) << name
                          << std::setw(14) << std::fixed << std::setprecision(2) << c << std::setprecision(4)
                          << us << "\n";
            };
            run("interpolation", interp);
            run("binary", bin);
            if (n <= 100000) run("linear", lin);
        }
    }
    std::cout << "Saved benchmark_results.csv\n";
    return 0;
}
