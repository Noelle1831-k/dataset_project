#include "app.hpp"

bool inBounds(long long value, long long lo, long long hi) {
    if (value < lo) {
        return false;
    }
    if (value > hi) {
        return false;
    }
    return true;
}

bool boundsOk(long long lo, long long hi) {
    return lo <= hi;
}

std::vector<Point> selectPoints(const Store &store, const std::string &metric,
                                long long lo, long long hi) {
    std::vector<Point> picked;
    std::vector<Point> candidates = collectMetric(store, metric);
    for (std::size_t i = 0; i < candidates.size(); i += 1) {
        if (!inBounds(candidates[i].value, lo, hi)) {
            continue;
        }
        picked.push_back(candidates[i]);
    }
    return picked;
}

std::vector<Point> rangeScan(const Store &store, const std::string &metric,
                             long long lo, long long hi) {
    std::vector<Point> rows = selectPoints(store, metric, lo, hi);
    std::sort(rows.begin(), rows.end(), [](const Point &left, const Point &right) {
        if (left.value != right.value) {
            return left.value < right.value;
        }
        return left.id < right.id;
    });
    return rows;
}
