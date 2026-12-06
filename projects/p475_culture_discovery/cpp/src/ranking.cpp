#include "app.hpp"

#include <algorithm>

static bool rankLess(const Entry &left, const Entry &right) {
    long long left_score = scoreEntry(left);
    long long right_score = scoreEntry(right);
    if (left_score != right_score) {
        return left_score > right_score;
    }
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

std::vector<Entry> rankEntries(const Store &store, long long limit,
                               const std::string &region,
                               const std::string &kind) {
    std::vector<Entry> candidates;
    for (std::map<std::string, Entry>::const_iterator it = store.items.begin();
         it != store.items.end(); ++it) {
        if (matchesEntry(it->second, region, kind, 0)) {
            candidates.push_back(it->second);
        }
    }
    std::sort(candidates.begin(), candidates.end(), rankLess);
    if (limit < static_cast<long long>(candidates.size())) {
        candidates.resize(static_cast<size_t>(limit));
    }
    return candidates;
}

std::string rankRow(long long position, const Entry &entry) {
    return std::to_string(position) + " " + entry.id + " " + entry.title +
           " " + entry.region + " " + entry.kind + " " +
           std::to_string(scoreEntry(entry));
}

std::vector<std::string> orderedRank(const Store &store, long long limit,
                                     const std::string &region,
                                     const std::string &kind) {
    std::vector<std::string> rows;
    std::vector<Entry> entries = rankEntries(store, limit, region, kind);
    for (size_t i = 0; i < entries.size(); i += 1) {
        rows.push_back(rankRow(static_cast<long long>(i + 1), entries[i]));
    }
    return rows;
}
