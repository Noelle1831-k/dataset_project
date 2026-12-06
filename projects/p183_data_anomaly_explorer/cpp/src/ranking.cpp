#include "app.hpp"

static bool rowLess(const RankRow &left, const RankRow &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    if (left.dev != right.dev) {
        return left.dev > right.dev;
    }
    return left.id < right.id;
}

std::vector<RankRow> rankTop(const Store &store, const std::string &metric, long long k) {
    Stats stats = describe(store, metric);
    std::vector<Point> items = collectMetric(store, metric);
    std::vector<RankRow> rows;
    for (std::size_t i = 0; i < items.size(); i += 1) {
        RankRow row;
        row.dev = deviation(items[i].value, stats.mean);
        row.score = scoreBp(row.dev, stats.scale);
        row.id = items[i].id;
        row.value = items[i].value;
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), rowLess);
    std::vector<RankRow> limited;
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        if (static_cast<long long>(i) >= k) {
            break;
        }
        limited.push_back(rows[i]);
    }
    return limited;
}

void scanAnomalies(const Store &store, const std::string &metric, long long bp,
                   long long k, long long &total, std::vector<RankRow> &rows) {
    Stats stats = describe(store, metric);
    std::vector<Point> items = collectMetric(store, metric);
    std::vector<RankRow> flagged;
    for (std::size_t i = 0; i < items.size(); i += 1) {
        RankRow row;
        row.dev = deviation(items[i].value, stats.mean);
        row.score = scoreBp(row.dev, stats.scale);
        row.id = items[i].id;
        row.value = items[i].value;
        if (row.score >= bp) {
            flagged.push_back(row);
        }
    }
    std::sort(flagged.begin(), flagged.end(), rowLess);
    total = static_cast<long long>(flagged.size());
    rows.clear();
    for (std::size_t i = 0; i < flagged.size(); i += 1) {
        if (static_cast<long long>(i) >= k) {
            break;
        }
        rows.push_back(flagged[i]);
    }
}
