#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

bool compareEntries(const Entry &left, const Entry &right) {
    if (left.size != right.size) {
        return left.size > right.size;
    }
    if (left.name != right.name) {
        return left.name < right.name;
    }
    return left.eid < right.eid;
}

std::vector<Entry> sortEntries(std::vector<Entry> rows) {
    std::sort(rows.begin(), rows.end(), compareEntries);
    return rows;
}

std::vector<Entry> topEntries(const Store &store, int k) {
    std::vector<Entry> rows = sortEntries(store.live());
    if (k < static_cast<int>(rows.size())) {
        rows.resize(static_cast<std::size_t>(k));
    }
    return rows;
}

std::vector<std::string> topRows(const Store &store, int k) {
    std::vector<Entry> picked = topEntries(store, k);
    std::vector<std::string> lines;
    lines.push_back("OK " + std::to_string(picked.size()));
    for (std::size_t i = 0; i < picked.size(); ++i) {
        const Entry &entry = picked[i];
        int rank = static_cast<int>(i) + 1;
        lines.push_back(std::to_string(rank) + " " + std::to_string(entry.eid) + " " +
                        entry.name + " " + std::to_string(entry.size) + " " + entry.folder);
    }
    return lines;
}
