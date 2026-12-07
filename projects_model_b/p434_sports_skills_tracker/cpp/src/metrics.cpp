#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::mastery_bp(const Skill &record) {
    i64 target = max(record.target, static_cast<i64>(1));
    i64 rep_part = min(record.reps, target) * 10000 / target;
    return record.best * 60 + rep_part * 40 / 100;
}

Stats engine::aggregate(const vector<i64> &values) {
    Stats stats;
    if (values.empty()) return stats;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 total = 0;
    for (i64 value : ordered) total += value;
    size_t size = ordered.size();
    stats.mean = total / static_cast<i64>(size);
    if (size % 2 == 1) {
        stats.median = ordered[size / 2];
    } else {
        stats.median = (ordered[size / 2 - 1] + ordered[size / 2]) / 2;
    }
    stats.minimum = ordered.front();
    stats.maximum = ordered.back();
    return stats;
}

string engine::summary_line(const vector<i64> &values) {
    Stats stats = aggregate(values);
    return "SUMMARY mean=" + to_string(stats.mean) + " median=" + to_string(stats.median) +
           " min=" + to_string(stats.minimum) + " max=" + to_string(stats.maximum);
}

vector<string> engine::render_filter(const vector<Skill> &rows) {
    vector<string> lines;
    lines.push_back("FILTER " + to_string(rows.size()));
    vector<i64> values;
    for (const Skill &row : rows) {
        i64 score = mastery_bp(row);
        values.push_back(score);
        lines.push_back("SKILL " + row.sid + " " + row.name + " " + row.sport + " " +
                        to_string(row.level) + " " + to_string(score) + " " + to_string(row.reps));
    }
    lines.push_back(summary_line(values));
    return lines;
}

vector<string> engine::render_board(const vector<Skill> &rows) {
    vector<string> lines;
    lines.push_back("LEADERBOARD " + to_string(rows.size()));
    vector<i64> values;
    for (size_t i = 0; i < rows.size(); ++i) {
        const Skill &row = rows[i];
        i64 score = mastery_bp(row);
        values.push_back(score);
        lines.push_back("RANK " + to_string(i + 1) + " " + row.sid + " " + to_string(score) +
                        " " + to_string(row.best) + " " + to_string(row.reps));
    }
    lines.push_back(summary_line(values));
    return lines;
}
