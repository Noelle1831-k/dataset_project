#include "app.hpp"

#include <algorithm>

long long color_score(const Stop &stop) {
    long long weighted = 299LL * stop.r + 587LL * stop.g + 114LL * stop.b;
    return (weighted * (stop.a + 1)) / 256;
}

std::vector<RankRow> ranked_stops(const Store &store) {
    std::vector<RankRow> rows;
    for (std::size_t index = 0; index < store.items.size(); ++index) {
        const Stop &item = store.items[index];
        rows.push_back({color_score(item), item.pos, item.sid});
    }
    std::sort(rows.begin(), rows.end(), [](const RankRow &left, const RankRow &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.pos != right.pos) {
            return left.pos < right.pos;
        }
        return left.sid < right.sid;
    });
    return rows;
}

bool top_stop(const Store &store, Stop &result) {
    std::vector<RankRow> rows = ranked_stops(store);
    if (rows.empty()) {
        return false;
    }
    for (std::size_t index = 0; index < store.items.size(); ++index) {
        if (store.items[index].sid == rows[0].sid) {
            result = store.items[index].copy();
            return true;
        }
    }
    return false;
}

std::vector<std::string> format_top(const Store &store, int count) {
    if (count < 1 || count > 50) {
        return {"ERR RANGE"};
    }
    std::vector<RankRow> rows = ranked_stops(store);
    int size = std::min(count, static_cast<int>(rows.size()));
    std::vector<std::string> lines;
    lines.push_back("OK TOP " + std::to_string(size));
    for (int index = 0; index < size; ++index) {
        const RankRow &row = rows[static_cast<std::size_t>(index)];
        lines.push_back("RANK " + std::to_string(index + 1) + " " + row.sid + " " +
            std::to_string(row.score));
    }
    return lines;
}
