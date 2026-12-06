#include "app.hpp"

#include <algorithm>

bool matchesEntry(const Entry &entry, const std::string &region,
                  const std::string &kind, long long min_quality) {
    if (region != "*" && entry.region != region) {
        return false;
    }
    if (kind != "*" && entry.kind != kind) {
        return false;
    }
    return entry.quality >= min_quality;
}

static bool listLess(const Entry &left, const Entry &right) {
    if (left.quality != right.quality) {
        return left.quality > right.quality;
    }
    if (left.popularity != right.popularity) {
        return left.popularity > right.popularity;
    }
    if (left.visits != right.visits) {
        return left.visits > right.visits;
    }
    return left.id < right.id;
}

std::vector<Entry> selectEntries(const Store &store, const std::string &region,
                                 const std::string &kind, long long min_quality,
                                 long long limit) {
    std::vector<Entry> chosen;
    std::vector<Entry> entries = allEntries(store);
    for (size_t i = 0; i < entries.size(); i += 1) {
        if (matchesEntry(entries[i], region, kind, min_quality)) {
            chosen.push_back(entries[i]);
        }
    }
    std::sort(chosen.begin(), chosen.end(), listLess);
    if (limit < static_cast<long long>(chosen.size())) {
        chosen.resize(static_cast<size_t>(limit));
    }
    return chosen;
}

long long scoreEntry(const Entry &entry) {
    return entry.quality * 100 + entry.popularity;
}

std::string listingRow(const Entry &entry) {
    return entry.id + " " + entry.title + " " + entry.region + " " +
           entry.kind + " " + std::to_string(entry.quality) + " " +
           std::to_string(entry.popularity) + " " +
           std::to_string(entry.visits) + " " +
           std::to_string(scoreEntry(entry));
}
