#include "common.hpp"
#include <sstream>
using namespace std;
using namespace engine;

namespace engine {
namespace met {
i64 median(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

i64 percentile(vector<i64> values, i64 percent) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    i64 rank = (percent * static_cast<i64>(values.size()) + 99) / 100;
    if (rank < 1) rank = 1;
    return values[static_cast<size_t>(rank - 1)];
}

string renderRecord(const Record& record) {
    ostringstream out;
    out << "REC id=" << record.id << " kind=" << record.kind << " src=" << record.src
        << " dst=" << record.dst << " size=" << record.size << " priority=" << record.priority
        << " status=" << record.status << " score=" << record.score
        << " attempts=" << record.attempts;
    return out.str();
}

string renderMetrics(const Registry& registry, size_t journalDepth) {
    vector<Record> records = registry.all();
    vector<i64> sizes, scores;
    i64 total = 0;
    for (const Record& record : records) {
        sizes.push_back(record.size);
        scores.push_back(record.score);
        total += record.size;
    }
    i64 med = median(sizes);
    i64 outliers = 0;
    if (med > 0) {
        for (i64 size : sizes) if (size > 2 * med) ++outliers;
    }
    map<string, i64> kinds = registry.kindCounts();
    string topKind = "none";
    i64 topCount = 0;
    for (const auto& entry : kinds) {
        if (entry.second > topCount) { topKind = entry.first; topCount = entry.second; }
    }
    i64 mean = sizes.empty() ? 0 : total / static_cast<i64>(sizes.size());
    i64 scoreTotal = 0;
    for (i64 score : scores) scoreTotal += score;
    i64 avgScore = scores.empty() ? 0 : scoreTotal / static_cast<i64>(scores.size());
    i64 maxSize = 0;
    for (i64 size : sizes) maxSize = max(maxSize, size);
    ostringstream out;
    out << "METRICS total=" << records.size()
        << " queued=" << registry.statusCount("queued")
        << " converted=" << registry.statusCount("converted")
        << " failed=" << registry.statusCount("failed")
        << " total_kb=" << total << " mean_kb=" << mean << " median_kb=" << med
        << " p90_kb=" << percentile(sizes, 90) << " max_kb=" << maxSize
        << " avg_score=" << avgScore << " outlier_kb=" << outliers
        << " top_kind=" << topKind << " journal=" << journalDepth;
    return out.str();
}
}
}
