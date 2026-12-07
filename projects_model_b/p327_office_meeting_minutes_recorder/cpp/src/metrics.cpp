#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::mean_floor(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 engine::median_int(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 engine::percentile_nearest_rank(const vector<i64> &values, i64 percentile) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 count = static_cast<i64>(ordered.size());
    i64 rank = (percentile * count + 99) / 100;
    if (rank < 1) {
        rank = 1;
    }
    if (rank > count) {
        rank = count;
    }
    return ordered[static_cast<size_t>(rank - 1)];
}

Summary engine::summarize(const vector<Record> &records) {
    Summary summary;
    summary.count = static_cast<i64>(records.size());
    if (records.empty()) {
        return summary;
    }
    vector<i64> durations;
    vector<i64> scores;
    for (const Record &record : records) {
        durations.push_back(record.duration);
        scores.push_back(record.score());
        summary.total_duration += record.duration;
        summary.actions += record.actions;
        summary.decisions += record.decisions;
    }
    summary.avg_duration = mean_floor(durations);
    summary.median_duration = median_int(durations);
    summary.p90_duration = percentile_nearest_rank(durations, 90);
    summary.avg_score = mean_floor(scores);
    return summary;
}

const Record *engine::best_record(const vector<Record> &records) {
    if (records.empty()) {
        return nullptr;
    }
    const Record *best = &records[0];
    for (const Record &record : records) {
        if (record.score() > best->score() ||
            (record.score() == best->score() && record.id < best->id)) {
            best = &record;
        }
    }
    return best;
}

vector<string> engine::render_report(const vector<Record> &records) {
    Summary stats = summarize(records);
    if (stats.count == 0) {
        return {"OK REPORT count=0"};
    }
    ostringstream line;
    line << "OK REPORT count=" << stats.count
         << " total_duration=" << stats.total_duration
         << " avg_duration=" << stats.avg_duration
         << " median_duration=" << stats.median_duration
         << " p90_duration=" << stats.p90_duration
         << " actions=" << stats.actions
         << " decisions=" << stats.decisions
         << " avg_score=" << stats.avg_score;
    vector<string> lines = {line.str()};
    const Record *best = best_record(records);
    if (best != nullptr) {
        lines.push_back("TOP id=" + best->id + " score=" + to_string(best->score()));
    }
    return lines;
}
