#include "app.hpp"

#include <algorithm>

bool predicate(const Record &record, const std::string &category, int low, int high) {
    if (category != "ALL" && record.category != category) {
        return false;
    }
    return low <= record.severity && record.severity <= high;
}

std::vector<Record> filter_records(const Store &store, const std::string &category,
                                   int low, int high) {
    std::vector<Record> selected;
    for (const Record &record : store.all()) {
        if (predicate(record, category, low, high)) {
            selected.push_back(record);
        }
    }
    std::sort(selected.begin(), selected.end(), [](const Record &left, const Record &right) {
        if (left.severity != right.severity) {
            return left.severity > right.severity;
        }
        return left.id < right.id;
    });
    return selected;
}

std::vector<Record> scan_sources(const Store &store, const std::string &fragment) {
    std::vector<Record> hits;
    std::string lowered = fragment;
    for (std::size_t index = 0; index < lowered.size(); index += 1) {
        if (lowered[index] >= 'A' && lowered[index] <= 'Z') {
            lowered[index] = static_cast<char>(lowered[index] + 32);
        }
    }
    for (const Record &record : store.all()) {
        std::string source = record.source;
        std::size_t at = 0;
        bool found = false;
        while (at + lowered.size() <= source.size() && lowered.size() > 0) {
            bool same = true;
            for (std::size_t offset = 0; offset < lowered.size(); offset += 1) {
                char value = source[at + offset];
                if (value >= 'A' && value <= 'Z') {
                    value = static_cast<char>(value + 32);
                }
                if (value != lowered[offset]) {
                    same = false;
                    break;
                }
            }
            if (same) {
                found = true;
                break;
            }
            at += 1;
        }
        if (lowered.empty() || found) {
            hits.push_back(record);
        }
    }
    return hits;
}

std::vector<int> category_scan(const Store &store, const std::string &category) {
    std::vector<int> matches;
    for (const Record &record : store.all()) {
        if (record.category == category) {
            matches.push_back(record.id);
        }
    }
    return matches;
}
