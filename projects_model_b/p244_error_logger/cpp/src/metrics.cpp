#include "common.hpp"

#include <algorithm>

using namespace std;
using namespace engine;

namespace engine {

i64 median_value(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    const size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

i64 percentile_value(vector<i64> values, i64 percent) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    i64 index = (percent * static_cast<i64>(values.size()) + 99) / 100 - 1;
    if (index < 0) index = 0;
    if (index >= static_cast<i64>(values.size())) index = static_cast<i64>(values.size()) - 1;
    return values[static_cast<size_t>(index)];
}

Metrics compute_metrics(const Registry &registry) {
    Metrics stats;
    stats.tick = registry.tick();
    const vector<Record> records = registry.all();
    if (records.empty()) return stats;
    vector<i64> scores;
    scores.reserve(records.size());
    for (const Record &record : records) scores.push_back(risk_score(record, registry.tick()));
    stats.total = static_cast<i64>(records.size());
    stats.projects = static_cast<i64>(registry.project_total());
    for (const Record &record : records) {
        if (record.status == "OPEN") stats.open += 1;
        else stats.resolved += 1;
    }
    for (i64 value : scores) stats.sum += value;
    stats.mean = stats.sum / stats.total;
    const i64 threshold = stats.mean + 1500;
    for (i64 value : scores) if (value >= threshold) stats.outliers += 1;
    stats.median = median_value(scores);
    stats.p90 = percentile_value(scores, 90);
    stats.maximum = *max_element(scores.begin(), scores.end());
    return stats;
}

Lines format_report(const Metrics &stats) {
    return {"REPORT total=" + to_string(stats.total) + " open=" + to_string(stats.open) +
            " resolved=" + to_string(stats.resolved) + " projects=" + to_string(stats.projects) +
            " sum=" + to_string(stats.sum) + " mean=" + to_string(stats.mean) +
            " median=" + to_string(stats.median) + " p90=" + to_string(stats.p90) +
            " max=" + to_string(stats.maximum) + " outliers=" + to_string(stats.outliers) +
            " tick=" + to_string(stats.tick)};
}

Lines format_record(const Record &record, i64 tick) {
    const i64 score = risk_score(record, tick);
    return {"RECORD id=" + record.id + " project=" + record.project + " module=" + record.module +
            " severity=" + record.severity + " status=" + record.status +
            " occurrences=" + to_string(record.occurrences) + " msg=" + record.msg +
            " created=" + to_string(record.created) + " updated=" + to_string(record.updated) +
            " score=" + to_string(score) + " band=" + risk_band(score)};
}

}  // namespace engine
