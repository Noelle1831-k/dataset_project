#include "app.hpp"

#include <algorithm>

static bool rank_before(const DecoRecord &left, const DecoRecord &right) {
    if (left.area != right.area) {
        return left.area > right.area;
    }
    return left.id < right.id;
}

std::vector<std::string> run_top(const Store &store, int limit, const std::string &kind) {
    std::vector<DecoRecord> records;
    for (const auto &record : store.all_records()) {
        if (kind.empty() || record.kind == kind) {
            records.push_back(record);
        }
    }
    std::sort(records.begin(), records.end(), rank_before);
    std::size_t shown = std::min(static_cast<std::size_t>(limit), records.size());
    std::vector<std::string> lines;
    lines.push_back("TOP " + std::to_string(shown));
    for (std::size_t i = 0; i < shown; ++i) {
        lines.push_back("R " + std::to_string(i + 1) + " " + records[i].id + " " +
                        std::to_string(records[i].area));
    }
    return lines;
}

std::vector<std::string> run_hist(const Store &store, const std::string &field) {
    std::map<std::string, int> counts;
    for (const auto &record : store.all_records()) {
        const std::string &key = field == "kind" ? record.kind : record.color;
        counts[key] += 1;
    }
    std::vector<std::pair<std::string, int>> ordered(counts.begin(), counts.end());
    std::sort(ordered.begin(), ordered.end(), [](const std::pair<std::string, int> &left,
                                                 const std::pair<std::string, int> &right) {
        if (left.second != right.second) {
            return left.second > right.second;
        }
        return left.first < right.first;
    });
    std::vector<std::string> lines;
    lines.push_back("HIST " + std::to_string(ordered.size()));
    for (const auto &entry : ordered) {
        lines.push_back("B " + entry.first + " " + std::to_string(entry.second));
    }
    return lines;
}
