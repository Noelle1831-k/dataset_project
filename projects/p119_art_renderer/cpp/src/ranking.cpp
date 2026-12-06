#include "app.hpp"

int compute_score(const Layer &layer, const Metrics &metrics) {
    int mean = metrics.count > 0 ? metrics.total / metrics.count : 0;
    int spread = metrics.high - metrics.low;
    int score = mean * 2;
    score += ink_bps(metrics) / 50;
    score += layer.texture / 20;
    score += layer.stroke * 3;
    score += spread / 8;
    score += layer.edits;
    return score;
}

struct RankEntry {
    int score;
    std::string lid;
};

std::vector<std::string> rank(const Store &store, int limit) {
    std::vector<std::string> lines;
    std::vector<RankEntry> entries;
    std::map<std::string, Layer>::const_iterator walker = store.layers.begin();
    while (walker != store.layers.end()) {
        RankEntry entry;
        entry.score = compute_score(walker->second, scan_layer(walker->second));
        entry.lid = walker->first;
        entries.push_back(entry);
        ++walker;
    }
    if (entries.empty()) {
        lines.push_back("RANK_EMPTY");
        return lines;
    }
    std::sort(entries.begin(), entries.end(), [](const RankEntry &a, const RankEntry &b) {
        if (a.score != b.score) {
            return a.score > b.score;
        }
        return compare_id(a.lid, b.lid);
    });
    int position = 1;
    for (size_t index = 0; index < entries.size(); index += 1) {
        if (position > limit) {
            break;
        }
        lines.push_back("RANK " + std::to_string(position) + " " + entries[index].lid + " " + std::to_string(entries[index].score));
        position += 1;
    }
    return lines;
}

std::vector<std::string> handle_rank(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return std::vector<std::string>(1, "ERR ARGS");
    }
    std::string code;
    int limit = 0;
    if (!parse_in_range(args[0], 1, 1000, limit, code)) {
        return std::vector<std::string>(1, "ERR " + code);
    }
    return rank(store, limit);
}
