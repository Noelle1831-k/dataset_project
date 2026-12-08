#include "common.hpp"

using namespace std;
using namespace engine;

vector<Row> engine::srch_frequency(const Dataset &dataset) {
    map<i64, long long> counts;
    for (i64 value : dataset.values) {
        counts[value] += 1;
    }
    vector<Row> rows;
    rows.reserve(counts.size());
    for (const auto &entry : counts) {
        Row row;
        row.value = entry.first;
        row.count = entry.second;
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), [](const Row &left, const Row &right) {
        if (left.count != right.count) {
            return left.count > right.count;
        }
        return left.value < right.value;
    });
    return rows;
}

vector<Row> engine::srch_leaderboard(const Dataset &dataset, size_t limit) {
    vector<Row> rows = srch_frequency(dataset);
    if (rows.size() > limit) {
        rows.resize(limit);
    }
    return rows;
}

Scan engine::srch_range(const Dataset &dataset, i64 low, i64 high) {
    Scan scan;
    for (i64 value : dataset.values) {
        if (value < low) {
            scan.below += 1;
        } else if (value > high) {
            scan.above += 1;
        } else {
            scan.inside += 1;
        }
    }
    return scan;
}

std::pair<i64, i64> engine::srch_extremes(const Dataset &dataset) {
    i64 smallest = dataset.values.front();
    i64 largest = dataset.values.front();
    for (i64 value : dataset.values) {
        if (value < smallest) {
            smallest = value;
        }
        if (value > largest) {
            largest = value;
        }
    }
    return std::make_pair(smallest, largest);
}
