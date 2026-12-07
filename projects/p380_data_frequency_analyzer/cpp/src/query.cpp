#include "app.hpp"

int lowerBound(const std::vector<long long> &arr, long long target) {
    int low = 0;
    int high = (int)arr.size();
    while (low < high) {
        int mid = (low + high) / 2;
        if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    return low;
}

int upperBound(const std::vector<long long> &arr, long long target) {
    int low = 0;
    int high = (int)arr.size();
    while (low < high) {
        int mid = (low + high) / 2;
        if (arr[mid] <= target) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    return low;
}

void freqTable(const Dataset &ds, bool hasLow, long long low, bool hasHigh, long long high,
               std::vector<FreqRow> &table, long long &matched) {
    std::vector<long long> ordered = ds.values;
    std::sort(ordered.begin(), ordered.end());
    int begin = hasLow ? lowerBound(ordered, low) : 0;
    int end = hasHigh ? upperBound(ordered, high) : (int)ordered.size();
    table.clear();
    int i = begin;
    while (i < end) {
        long long value = ordered[i];
        int count = 0;
        while (i < end && ordered[i] == value) {
            count += 1;
            i += 1;
        }
        FreqRow row;
        row.value = value;
        row.count = count;
        table.push_back(row);
    }
    matched = end - begin;
}

int findFirst(const Dataset &ds, long long value) {
    int i = 0;
    while (i < (int)ds.values.size()) {
        if (ds.values[i] == value) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int countDistinct(const Dataset &ds) {
    if (ds.values.size() == 0) {
        return 0;
    }
    std::vector<long long> ordered = ds.values;
    std::sort(ordered.begin(), ordered.end());
    int total = 1;
    int i = 1;
    while (i < (int)ordered.size()) {
        if (ordered[i] != ordered[i - 1]) {
            total += 1;
        }
        i += 1;
    }
    return total;
}
