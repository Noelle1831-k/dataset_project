#include "common.hpp"

using namespace std;
using namespace engine;

Report engine::computeReport(const vector<Activity> &entries) {
    vector<i64> values;
    for (const Activity &activity : entries) {
        values.push_back(activity.minutes);
    }
    sort(values.begin(), values.end());
    i64 count = static_cast<i64>(values.size());
    if (count == 0) {
        return Report{0, 0, 0, 0, 0, 0, 0};
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    i64 mean = total / count;
    i64 median = 0;
    i64 middle = count / 2;
    if (count % 2 == 0) {
        median = (values[static_cast<size_t>(middle - 1)]
                  + values[static_cast<size_t>(middle)]) / 2;
    } else {
        median = values[static_cast<size_t>(middle)];
    }
    size_t p90Index = static_cast<size_t>((9 * count - 1) / 10);
    return Report{count, total, mean, median, values[p90Index],
                  values[static_cast<size_t>(count - 1)], values[0]};
}

string engine::renderReport(const Report &report) {
    return "REPORT " + to_string(report.count) + " " + to_string(report.total)
        + " " + to_string(report.mean) + " " + to_string(report.median)
        + " " + to_string(report.p90) + " " + to_string(report.maximum)
        + " " + to_string(report.minimum);
}

vector<string> engine::renderQuery(size_t matched, const vector<Activity> &rows) {
    vector<string> lines;
    lines.push_back("RESULT " + to_string(matched));
    for (const Activity &activity : rows) {
        lines.push_back(canonicalRow(activity));
    }
    return lines;
}

vector<string> engine::renderBoard(const Leaderboard &board) {
    vector<string> lines;
    lines.push_back("BOARD " + to_string(board.selected.size()) + " "
                    + to_string(board.groups.size()));
    for (const CategoryRow &row : board.selected) {
        lines.push_back("CAT " + row.category + " " + to_string(row.total)
                        + " " + to_string(row.count));
    }
    return lines;
}
