#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::mean_floor(i64 total, i64 count) {
    return count > 0 ? total / count : 0;
}

i64 engine::median_value(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered_values = values;
    sort(ordered_values.begin(), ordered_values.end());
    size_t size = ordered_values.size();
    i64 low = ordered_values[(size - 1) / 2];
    i64 high = ordered_values[size / 2];
    return (low + high) / 2;
}

i64 engine::percentile(const vector<i64> &values, int percent) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered_values = values;
    sort(ordered_values.begin(), ordered_values.end());
    size_t index = static_cast<size_t>((ordered_values.size() - 1) * percent / 100);
    return ordered_values[index];
}

Overall engine::overall_metrics(const vector<i64> &values) {
    Overall summary;
    summary.rolls = static_cast<i64>(values.size());
    for (i64 value : values) {
        summary.total += value;
        summary.high = max(summary.high, value);
        if (summary.low == 0 || value < summary.low) {
            summary.low = value;
        }
    }
    summary.mean = mean_floor(summary.total, summary.rolls);
    summary.median = median_value(values);
    return summary;
}

vector<PlayerRow> engine::player_rows(const vector<Roll> &records, int players) {
    vector<vector<i64>> buckets(static_cast<size_t>(players));
    for (const Roll &record : records) {
        buckets[static_cast<size_t>(record.player - 1)].push_back(record.total);
    }
    vector<PlayerRow> rows;
    for (int index = 0; index < players; ++index) {
        PlayerRow row;
        row.id = index + 1;
        for (i64 value : buckets[static_cast<size_t>(index)]) {
            row.total += value;
        }
        row.rolls = static_cast<i64>(buckets[static_cast<size_t>(index)].size());
        row.mean = mean_floor(row.total, row.rolls);
        rows.push_back(row);
    }
    return rows;
}

vector<RankRow> engine::ranked(const vector<PlayerRow> &rows) {
    vector<PlayerRow> sorted_rows = rows;
    sort(sorted_rows.begin(), sorted_rows.end(), [](const PlayerRow &left, const PlayerRow &right) {
        if (left.total != right.total) {
            return left.total > right.total;
        }
        return left.id < right.id;
    });
    vector<RankRow> ranks;
    for (size_t index = 0; index < sorted_rows.size(); ++index) {
        RankRow row;
        row.id = sorted_rows[index].id;
        row.score = sorted_rows[index].total;
        row.rank = static_cast<int>(index) + 1;
        ranks.push_back(row);
    }
    return ranks;
}

vector<string> engine::render_stats(const vector<Roll> &records, int players) {
    vector<i64> values;
    for (const Roll &record : records) {
        values.push_back(record.total);
    }
    Overall summary = overall_metrics(values);
    vector<string> lines = {"OK STATS rolls=" + to_string(summary.rolls) +
        " total=" + to_string(summary.total) +
        " mean=" + to_string(summary.mean) +
        " median=" + to_string(summary.median) +
        " high=" + to_string(summary.high) +
        " low=" + to_string(summary.low)};
    vector<PlayerRow> rows = player_rows(records, players);
    for (const PlayerRow &row : rows) {
        lines.push_back("PLAYER id=" + to_string(row.id) +
                        " rolls=" + to_string(row.rolls) +
                        " total=" + to_string(row.total) +
                        " mean=" + to_string(row.mean));
    }
    for (const RankRow &row : ranked(rows)) {
        lines.push_back("RANK id=" + to_string(row.id) +
                        " score=" + to_string(row.score) +
                        " rank=" + to_string(row.rank));
    }
    return lines;
}
