#include "common.hpp"

using namespace std;
using namespace engine;

static i64 mean_value(const vector<i64> &values) {
    i64 total = 0;
    for (i64 value : values) total += value;
    return total / static_cast<i64>(values.size());
}

static i64 median_value(const vector<i64> &values) {
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    return ordered[(ordered.size() - 1) / 2];
}

static i64 percentile90(const vector<i64> &values) {
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t rank = (9 * ordered.size() + 9) / 10;
    return ordered[rank - 1];
}

string engine::metrics_rank(int position, const Record &record) {
    return "OK RANK rank=" + to_string(position) + " id=" + record.ident +
        " score=" + to_string(record.score()) + " risk=" + record.risk();
}

string engine::metrics_inspection(const Record &record) {
    string advice;
    vector<string> suggestions = record.suggestions();
    for (size_t index = 0; index < suggestions.size(); ++index) {
        if (index != 0) advice += "|";
        advice += suggestions[index];
    }
    return "OK INSPECT id=" + record.ident + " score=" + to_string(record.score()) +
        " risk=" + record.risk() + " cyclomatic=" + to_string(record.cyclomatic) +
        " nesting=" + to_string(record.nesting) +
        " duplication=" + to_string(record.duplication) +
        " loc=" + to_string(record.loc) +
        " revisions=" + to_string(record.revisions) +
        " suggestions=" + advice;
}

string engine::metrics_report(const vector<Record> &records) {
    vector<i64> scores;
    map<string, i64> counts = {
        {"LOW", 0}, {"MEDIUM", 0}, {"HIGH", 0}, {"CRITICAL", 0}
    };
    for (const Record &record : records) {
        scores.push_back(record.score());
        counts[record.risk()] += 1;
    }
    i64 lowest = *min_element(scores.begin(), scores.end());
    i64 highest = *max_element(scores.begin(), scores.end());
    return "OK REPORT count=" + to_string(records.size()) +
        " mean=" + to_string(mean_value(scores)) +
        " median=" + to_string(median_value(scores)) +
        " p90=" + to_string(percentile90(scores)) +
        " min=" + to_string(lowest) + " max=" + to_string(highest) +
        " low=" + to_string(counts["LOW"]) +
        " medium=" + to_string(counts["MEDIUM"]) +
        " high=" + to_string(counts["HIGH"]) +
        " critical=" + to_string(counts["CRITICAL"]);
}
