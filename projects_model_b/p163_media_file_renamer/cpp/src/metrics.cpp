#include "common.hpp"
using namespace std;
using namespace engine;

Stats engine::summarize(const vector<i64> &values) {
    Stats stats;
    if (values.empty()) {
        return stats;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    stats.count = ordered.size();
    for (i64 value : ordered) {
        stats.total += value;
    }
    stats.mean = stats.total / static_cast<i64>(stats.count);
    if (stats.count % 2 == 1) {
        stats.median = ordered[stats.count / 2];
    } else {
        stats.median = (ordered[stats.count / 2 - 1] + ordered[stats.count / 2]) / 2;
    }
    i64 rank = (90 * static_cast<i64>(stats.count) + 99) / 100;
    size_t index = rank <= 1 ? 0 : static_cast<size_t>(rank - 1);
    stats.p90 = ordered[index];
    stats.min = ordered.front();
    stats.max = ordered.back();
    return stats;
}

vector<Group> engine::groupValues(const vector<MediaFile> &records,
                                  const string &by) {
    map<string, vector<i64>> buckets;
    for (const MediaFile &record : records) {
        string key = by == "kind" ? record.kind : record.folder;
        buckets[key].push_back(record.size);
    }
    vector<Group> groups;
    for (const auto &entry : buckets) {
        groups.push_back(Group{entry.first, entry.second});
    }
    return groups;
}

string engine::formatGroup(const string &key, const vector<i64> &values) {
    Stats stats = summarize(values);
    return "GROUP key=" + key + " count=" + to_string(stats.count) +
           " total=" + to_string(stats.total) + " mean=" + to_string(stats.mean) +
           " median=" + to_string(stats.median) + " min=" + to_string(stats.min) +
           " max=" + to_string(stats.max) + " p90=" + to_string(stats.p90);
}
