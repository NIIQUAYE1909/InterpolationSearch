// interpolation_search.cpp - implementation of the core algorithms.
#include "interpolation_search.hpp"

#include <cctype>
#include <cerrno>
#include <cstdlib>
#include <sstream>
#include <stdexcept>

namespace isearch {

namespace {

bool parseBoundedInt(const std::string& token, int& out) {
    if (token.empty() || std::isspace(static_cast<unsigned char>(token.front()))) return false;
    errno = 0;
    char* end = nullptr;
    long long value = std::strtoll(token.c_str(), &end, 10);
    if (end == token.c_str() || errno == ERANGE || *end != '\0') return false;
    if (value < kMinElementValue || value > kMaxElementValue) return false;
    out = static_cast<int>(value);
    return true;
}

}  // namespace

bool isSortedAscending(const std::vector<int>& arr) {
    for (std::size_t i = 1; i < arr.size(); ++i) {
        if (arr[i - 1] > arr[i]) return false;
    }
    return true;
}

void insertionSort(std::vector<int>& arr) {
    for (std::size_t i = 1; i < arr.size(); ++i) {
        int key = arr[i];
        std::size_t j = i;
        while (j > 0 && arr[j - 1] > key) {
            arr[j] = arr[j - 1];
            --j;
        }
        arr[j] = key;
    }
}

bool parseDataset(const std::string& text, std::vector<int>& out, std::string& error, std::size_t maxItems) {
    out.clear();
    std::string cleaned = text;
    for (char& ch : cleaned) {
        if (ch == ',' || ch == ';') ch = ' ';
    }
    std::istringstream in(cleaned);
    std::string token;
    while (in >> token) {
        int value = 0;
        if (!parseBoundedInt(token, value)) {
            error = "Invalid number '" + token + "' (use whole numbers within +-1,000,000,000)";
            out.clear();
            return false;
        }
        if (out.size() >= maxItems) {
            error = "Too many elements (maximum " + std::to_string(maxItems) + ")";
            out.clear();
            return false;
        }
        out.push_back(value);
    }
    if (out.empty()) {
        error = "Dataset is empty";
        return false;
    }
    error.clear();
    return true;
}

bool parseTarget(const std::string& text, int& out, std::string& error) {
    std::size_t first = 0;
    while (first < text.size() && std::isspace(static_cast<unsigned char>(text[first]))) ++first;
    std::size_t last = text.size();
    while (last > first && std::isspace(static_cast<unsigned char>(text[last - 1]))) --last;
    std::string trimmed = text.substr(first, last - first);
    if (trimmed.empty()) {
        error = "Target cannot be empty";
        return false;
    }
    if (!parseBoundedInt(trimmed, out)) {
        error = "Invalid target '" + trimmed + "' (use a whole number within +-1,000,000,000)";
        return false;
    }
    error.clear();
    return true;
}

SearchResult interpolationSearch(const std::vector<int>& arr, int target,
                                 std::vector<Step>* trace, bool validate) {
    if (validate && !isSortedAscending(arr)) {
        throw std::invalid_argument("Interpolation search requires data sorted in ascending order.");
    }
    int low = 0;
    int high = static_cast<int>(arr.size()) - 1;
    long long comparisons = 0;

    auto record = [&](int pos, int found, const std::string& message) {
        if (trace) trace->push_back({low, high, pos, static_cast<int>(comparisons), found, message});
    };

    if (trace) {
        record(-1, kNotDone, "Start: low=" + std::to_string(low) + ", high=" + std::to_string(high) +
                                 ", target=" + std::to_string(target));
    }

    // The loop condition also guarantees the target lies inside [arr[low], arr[high]].
    while (low <= high && arr[low] <= target && target <= arr[high]) {
        int pos;
        const bool equalEndpoints = (arr[high] == arr[low]);
        if (equalEndpoints) {
            pos = low;  // all remaining values are equal: avoid division by zero
        } else {
            long long offset = (static_cast<long long>(target) - arr[low]) * (high - low) /
                               (static_cast<long long>(arr[high]) - arr[low]);
            pos = low + static_cast<int>(offset);
        }
        ++comparisons;
        if (trace) {
            const std::string probeMsg =
                equalEndpoints
                    ? "All remaining values equal (" + std::to_string(arr[low]) + "): pos = low = " +
                          std::to_string(pos) + ";  arr[" + std::to_string(pos) + "] = " + std::to_string(arr[pos])
                    : "Probe pos = " + std::to_string(low) + " + (" + std::to_string(target) + "-" +
                          std::to_string(arr[low]) + ")*(" + std::to_string(high) + "-" + std::to_string(low) +
                          ")/(" + std::to_string(arr[high]) + "-" + std::to_string(arr[low]) + ") = " +
                          std::to_string(pos) + ";  arr[" + std::to_string(pos) + "] = " + std::to_string(arr[pos]);
            record(pos, kNotDone, probeMsg);
        }
        if (arr[pos] == target) {
            record(pos, pos, "Found " + std::to_string(target) + " at index " + std::to_string(pos));
            return {pos, comparisons};
        }
        if (arr[pos] < target) {
            low = pos + 1;
            if (trace) record(pos, kNotDone, std::to_string(arr[pos]) + " < " + std::to_string(target) +
                                                ": search right, low = " + std::to_string(low));
        } else {
            high = pos - 1;
            if (trace) record(pos, kNotDone, std::to_string(arr[pos]) + " > " + std::to_string(target) +
                                                ": search left, high = " + std::to_string(high));
        }
    }
    record(-1, kNotFound, "Target " + std::to_string(target) + " is outside the remaining range: not found");
    return {kNotFound, comparisons};
}

SearchResult binarySearch(const std::vector<int>& arr, int target) {
    int low = 0, high = static_cast<int>(arr.size()) - 1;
    long long comparisons = 0;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        ++comparisons;
        if (arr[mid] == target) return {mid, comparisons};
        if (arr[mid] < target) low = mid + 1;
        else high = mid - 1;
    }
    return {kNotFound, comparisons};
}

SearchResult linearSearch(const std::vector<int>& arr, int target) {
    for (std::size_t i = 0; i < arr.size(); ++i) {
        if (arr[i] == target) return {static_cast<int>(i), static_cast<long long>(i) + 1};
    }
    return {kNotFound, static_cast<long long>(arr.size())};
}

}  // namespace isearch
