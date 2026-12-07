#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::score_run(const Run &run) {
    i64 row_distance = static_cast<i64>(run.height - 1) - run.pos_r;
    i64 col_distance = static_cast<i64>(run.width - 1) - run.pos_c;
    if (row_distance < 0) {
        row_distance = -row_distance;
    }
    if (col_distance < 0) {
        col_distance = -col_distance;
    }
    i64 progress = 1200 - (row_distance + col_distance) * 35;
    if (progress < 0) {
        progress = 0;
    }
    i64 bonus = 0;
    if (run.status == "ESCAPED") {
        bonus = 600;
    } else if (run.status == "EXHAUSTED") {
        bonus = -250;
    }
    i64 raw = 400 + static_cast<i64>(run.level) * 80 + progress +
              static_cast<i64>(run.energy) * 2 - static_cast<i64>(run.traps) * 30 + bonus;
    return raw > 0 ? raw : 0;
}

i64 engine::mean_value(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 engine::median_value(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t index = (values.size() - 1) / 2;
    return values[index];
}

i64 engine::percentile(vector<i64> values, int percent) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    i64 length = static_cast<i64>(values.size());
    i64 rank = (static_cast<i64>(percent) * length + 99) / 100 - 1;
    if (rank < 0) {
        rank = 0;
    }
    if (rank >= length) {
        rank = length - 1;
    }
    return values[static_cast<size_t>(rank)];
}

int engine::count_outliers(const vector<i64> &values, i64 median_steps) {
    int count = 0;
    for (i64 value : values) {
        if (value > median_steps * 2) {
            count += 1;
        }
    }
    return count;
}

string engine::format_ranking(const vector<pair<i64, Run *>> &ranked) {
    if (ranked.empty()) {
        return "none";
    }
    string line;
    for (size_t index = 0; index < ranked.size(); ++index) {
        if (index > 0) {
            line += ",";
        }
        line += "R" + to_string(ranked[index].second->run_id) + ":" +
                to_string(ranked[index].first);
    }
    return line;
}
