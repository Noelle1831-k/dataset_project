#include "common.hpp"

using namespace std;
using namespace engine;

MetricsSummary engine::met_evaluate(const vector<MetricRow> &rows) {
    MetricsSummary summary;
    summary.count = static_cast<int>(rows.size());
    for (const MetricRow &row : rows) {
        summary.beatsTotal += row.beats;
        summary.totalComplexity += row.score;
        summary.averageTension += row.tension;
    }
    if (summary.count > 0) {
        summary.averageTension /= summary.count;
    }
    vector<i64> scores;
    scores.reserve(rows.size());
    for (const MetricRow &row : rows) {
        scores.push_back(row.score);
    }
    sort(scores.begin(), scores.end());
    if (!scores.empty()) {
        summary.medianComplexity = scores[scores.size() / 2];
    }
    summary.top = rows;
    sort(summary.top.begin(), summary.top.end(), [](const MetricRow &left, const MetricRow &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return left.cid < right.cid;
    });
    if (summary.top.size() > 3) {
        summary.top.resize(3);
    }
    return summary;
}

vector<string> engine::met_render(const MetricsSummary &summary) {
    vector<string> lines = {
        "COUNT " + to_string(summary.count),
        "BEATS " + to_string(summary.beatsTotal),
        "AVG_TENSION " + to_string(summary.averageTension),
        "TOTAL_COMPLEXITY " + to_string(summary.totalComplexity),
        "MEDIAN_COMPLEXITY " + to_string(summary.medianComplexity)};
    if (summary.top.empty()) {
        lines.push_back("TOP NONE");
    } else {
        for (size_t index = 0; index < summary.top.size(); ++index) {
            lines.push_back("TOP " + to_string(index + 1) + " " + summary.top[index].cid +
                            " " + to_string(summary.top[index].score));
        }
    }
    return lines;
}
