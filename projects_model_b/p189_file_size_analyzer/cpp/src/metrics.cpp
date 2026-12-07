#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

Stats summarize(const vector<Record> &records) {
    vector<i64> sizes;
    for (const Record &record : records) sizes.push_back(record.size);
    sort(sizes.begin(), sizes.end());
    Stats stats;
    stats.count = static_cast<i64>(sizes.size());
    for (i64 size : sizes) stats.total += size;
    if (!sizes.empty()) {
        stats.mean = stats.total / stats.count;
        size_t middle = sizes.size() / 2;
        if (sizes.size() % 2 == 1) {
            stats.median = sizes[middle];
        } else {
            stats.median = (sizes[middle - 1] + sizes[middle]) / 2;
        }
        size_t index = static_cast<size_t>((9 * stats.count + 9) / 10 - 1);
        stats.p90 = sizes[index];
        stats.maximum = sizes.back();
    }
    return stats;
}

string reportLine(const vector<Record> &records) {
    Stats stats = engine::summarize(records);
    return "REPORT count=" + to_string(stats.count) +
           " total=" + to_string(stats.total) +
           " mean=" + to_string(stats.mean) +
           " median=" + to_string(stats.median) +
           " p90=" + to_string(stats.p90) +
           " max=" + to_string(stats.maximum);
}

vector<string> renderFilter(const vector<Record> &rows) {
    vector<string> lines;
    lines.push_back("FILTER count=" + to_string(rows.size()));
    for (const Record &record : rows) lines.push_back("ROW " + describe(record));
    return lines;
}

vector<string> renderLeaderboard(const vector<Record> &rows) {
    vector<string> lines;
    lines.push_back("LEADERBOARD count=" + to_string(rows.size()));
    i64 rank = 1;
    for (const Record &record : rows) {
        lines.push_back("RANK=" + to_string(rank) + " " + describe(record));
        ++rank;
    }
    return lines;
}
}  // namespace engine
