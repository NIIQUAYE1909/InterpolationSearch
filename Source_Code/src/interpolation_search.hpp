// interpolation_search.hpp - core algorithms for CE/DS 373 Group 9 (Interpolation Search).
// No GUI code and no built-in search/sort functions are used here.
#pragma once
#include <cstddef>
#include <string>
#include <vector>

namespace isearch {

constexpr int kNotDone = -2;   // Step::found while the search is still running
constexpr int kNotFound = -1;  // Step::found / SearchResult::index when target is absent
constexpr std::size_t kMaxDatasetItems = 100;
constexpr long long kMinElementValue = -1000000000LL;
constexpr long long kMaxElementValue = 1000000000LL;

// One snapshot of the algorithm's state (recorded for the GUI to replay).
struct Step {
    int low;
    int high;
    int pos;          // probe position, -1 if none this step
    int comparisons;  // comparisons made so far
    int found;        // kNotDone, kNotFound, or the index where the target was found
    std::string message;
};

struct SearchResult {
    int index;                // index of target or kNotFound
    long long comparisons;    // one comparison is counted per probe
};

// True if arr is in non-decreasing order (an empty or single-element array is sorted).
bool isSortedAscending(const std::vector<int>& arr);

// Simple insertion sort, used only to preprocess unsorted user input in the GUI.
void insertionSort(std::vector<int>& arr);

// Parses whole numbers separated by whitespace, commas, or semicolons;
// returns false and sets `error` on empty, non-integer, out-of-range, or oversized input.
bool parseDataset(const std::string& text, std::vector<int>& out, std::string& error,
                  std::size_t maxItems = kMaxDatasetItems);

// Parses a single whole-number target within [kMinElementValue, kMaxElementValue];
// returns false and sets `error` on empty, non-integer, or out-of-range input.
bool parseTarget(const std::string& text, int& out, std::string& error);

// Interpolation search. Requires ascending data; throws std::invalid_argument otherwise
// (set validate=false to skip the O(n) check, e.g. inside benchmarks).
// If trace is not null, every step is appended to it. With duplicates, any matching index may be returned.
SearchResult interpolationSearch(const std::vector<int>& arr, int target,
                                 std::vector<Step>* trace = nullptr, bool validate = true);

// Reference algorithms used for comparison in tests/benchmarks.
SearchResult binarySearch(const std::vector<int>& arr, int target);
SearchResult linearSearch(const std::vector<int>& arr, int target);

}  // namespace isearch
