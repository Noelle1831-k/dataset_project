#include "app.hpp"

#include <algorithm>

Stats::Stats()
    : count(0), mean_x1(0), mean_x2(0), mean_y(0),
      median_y(0), min_y(0), max_y(0) {
}

long long floor_div(long long total, long long count) {
    long long quotient = total / count;
    if (total % count != 0 && total < 0) {
        quotient -= 1;
    }
    return quotient;
}

void stats_snapshot(const Store &store, Stats &stats) {
    std::vector<Row> rows = store_rows(store);
    stats.count = static_cast<int>(rows.size());
    if (stats.count == 0) {
        return;
    }
    long long sum_x1 = 0;
    long long sum_x2 = 0;
    long long sum_y = 0;
    std::vector<int> targets;
    for (std::size_t pos = 0; pos < rows.size(); ++pos) {
        sum_x1 += rows[pos].x1;
        sum_x2 += rows[pos].x2;
        sum_y += rows[pos].y;
        targets.push_back(static_cast<int>(rows[pos].y));
    }
    std::sort(targets.begin(), targets.end());
    std::size_t middle = (targets.size() - 1) / 2;
    stats.mean_x1 = floor_div(sum_x1, stats.count);
    stats.mean_x2 = floor_div(sum_x2, stats.count);
    stats.mean_y = floor_div(sum_y, stats.count);
    stats.median_y = targets[middle];
    stats.min_y = targets.front();
    stats.max_y = targets.back();
}

std::string stats_reply(const Store &store) {
    Stats stats;
    stats_snapshot(store, stats);
    if (stats.count == 0) {
        return "OK count=0";
    }
    return "OK count=" + std::to_string(stats.count) +
           " mean_x1=" + std::to_string(stats.mean_x1) +
           " mean_x2=" + std::to_string(stats.mean_x2) +
           " mean_y=" + std::to_string(stats.mean_y) +
           " median_y=" + std::to_string(stats.median_y) +
           " min_y=" + std::to_string(stats.min_y) +
           " max_y=" + std::to_string(stats.max_y);
}
