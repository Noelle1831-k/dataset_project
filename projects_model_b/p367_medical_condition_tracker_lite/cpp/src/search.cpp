#include "common.hpp"

#include <algorithm>

using namespace std;
using namespace engine;

vector<const Condition *> engine::apply_filter(const vector<const Condition *> &records,
                                                i64 min_severity, i64 min_duration) {
    vector<const Condition *> matches;
    for (const Condition *record : records) {
        if (record->severity >= min_severity && record->duration >= min_duration) {
            matches.push_back(record);
        }
    }
    sort(matches.begin(), matches.end(), [](const Condition *left, const Condition *right) {
        if (left->severity != right->severity) {
            return left->severity > right->severity;
        }
        if (left->duration != right->duration) {
            return left->duration > right->duration;
        }
        return left->id < right->id;
    });
    return matches;
}

vector<const Condition *> engine::rank_burden(const vector<const Condition *> &records,
                                              size_t top_k) {
    vector<const Condition *> ordered = records;
    sort(ordered.begin(), ordered.end(), [](const Condition *left, const Condition *right) {
        i64 left_burden = burden(*left);
        i64 right_burden = burden(*right);
        if (left_burden != right_burden) {
            return left_burden > right_burden;
        }
        if (left->severity != right->severity) {
            return left->severity > right->severity;
        }
        return left->id < right->id;
    });
    if (ordered.size() > top_k) {
        ordered.resize(top_k);
    }
    return ordered;
}

vector<string> engine::render_filter(const vector<const Condition *> &records,
                                     i64 min_severity, i64 min_duration) {
    vector<const Condition *> matches = apply_filter(records, min_severity, min_duration);
    vector<string> lines;
    lines.push_back("OK FILTER count=" + to_string(matches.size()));
    for (const Condition *record : matches) {
        lines.push_back("ITEM id=" + record->id + " severity=" + to_string(record->severity) +
                        " duration=" + to_string(record->duration) + " burden=" +
                        to_string(burden(*record)) + " band=" + band_for(record->severity));
    }
    return lines;
}
