#include "app.hpp"

bool record_matches(const Dir &record, long long low, long long high, const std::string &owner) {
    if (record.size < low || record.size > high) {
        return false;
    }
    if (owner != "*" && record.owner != owner) {
        return false;
    }
    return true;
}

std::vector<Dir> query_range(const Store &store, long long low, long long high, const std::string &owner) {
    std::vector<Dir> snapshot = store_snapshot(store);
    std::vector<Dir> hits;
    for (size_t index = 0; index < snapshot.size(); index += 1) {
        if (!record_matches(snapshot[index], low, high, owner)) {
            continue;
        }
        hits.push_back(snapshot[index]);
    }
    std::sort(hits.begin(), hits.end(), [](const Dir &left, const Dir &right) {
        return left.id < right.id;
    });
    return hits;
}

std::vector<std::string> render_rows(const std::vector<Dir> &records) {
    std::vector<std::string> lines;
    for (size_t index = 0; index < records.size(); index += 1) {
        const Dir &record = records[index];
        std::string line = "DIR " + std::to_string(record.id) + " " + record.name + " ";
        line += std::to_string(record.size) + " " + record.owner + " " + std::to_string(record.depth);
        lines.push_back(line);
    }
    return lines;
}
