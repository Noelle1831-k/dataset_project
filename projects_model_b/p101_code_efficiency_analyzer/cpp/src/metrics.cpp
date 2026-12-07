#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

string render_row(const Record &record) {
    return to_string(record.rid) + " " + record.lang + " eff=" + to_string(efficiency(record)) +
           " class=" + classify(record.time) + " time=" + to_string(record.time) +
           " space=" + to_string(record.space);
}

string render_rank(int position, const Record &record, const string &metric, i64 value) {
    return to_string(position) + " " + to_string(record.rid) + " " + metric + "=" +
           to_string(value) + " eff=" + to_string(efficiency(record));
}

string render_report(const Record &record) {
    i64 score = efficiency(record);
    return "REPORT " + to_string(record.rid) + " lang=" + record.lang +
           " time=" + to_string(record.time) + " space=" + to_string(record.space) +
           " loops=" + to_string(record.loops) + " depth=" + to_string(record.depth) +
           " class=" + classify(record.time) + " eff=" + to_string(score) +
           " total=" + to_string(total_units(record)) + " verdict=" + verdict(score);
}

Stats compute_stats(const vector<Record> &records) {
    vector<i64> scores;
    scores.reserve(records.size());
    for (const Record &record : records) {
        scores.push_back(efficiency(record));
    }
    sort(scores.begin(), scores.end());
    Stats stats;
    stats.count = scores.size();
    i64 total = 0;
    i64 outliers = 0;
    for (i64 score : scores) {
        total += score;
        if (score < 4000) {
            outliers += 1;
        }
    }
    stats.mean = stats.count > 0 ? total / static_cast<i64>(stats.count) : 0;
    stats.outliers = outliers;
    if (stats.count > 0) {
        size_t middle = stats.count / 2;
        if (stats.count % 2 == 1) {
            stats.median = scores[middle];
        } else {
            stats.median = (scores[middle - 1] + scores[middle]) / 2;
        }
        i64 index = (90 * static_cast<i64>(stats.count) + 99) / 100 - 1;
        if (index < 0) {
            index = 0;
        }
        if (index >= static_cast<i64>(stats.count)) {
            index = static_cast<i64>(stats.count) - 1;
        }
        stats.p90 = scores[static_cast<size_t>(index)];
    }
    return stats;
}

string render_inspect(const Stats &stats, const Registry &registry, const Journal &journal) {
    return "INSPECT count=" + to_string(stats.count) + " mean_eff=" + to_string(stats.mean) +
           " median_eff=" + to_string(stats.median) + " p90_eff=" + to_string(stats.p90) +
           " outliers=" + to_string(stats.outliers) +
           " mutations=" + to_string(registry.mutations()) +
           " journal=" + to_string(journal.depth());
}

string render_filter_header(size_t count) {
    return "FILTER count=" + to_string(count);
}

string render_board_header(size_t count, const string &metric) {
    return "LEADERBOARD count=" + to_string(count) + " metric=" + metric;
}

}  // namespace engine
