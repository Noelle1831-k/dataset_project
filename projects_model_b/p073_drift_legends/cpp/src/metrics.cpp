#include "common.hpp"
using namespace std;
using namespace engine;

Summary engine::summarize(const vector<Run> &runs) {
    Summary summary;
    vector<i64> scores;
    for (const Run &run : runs) {
        scores.push_back(run.score);
        summary.total += run.score;
        if (run.grade == "LEGEND") {
            summary.legends += 1;
        }
    }
    summary.count = static_cast<i64>(scores.size());
    if (scores.empty()) {
        return summary;
    }
    sort(scores.begin(), scores.end());
    const size_t middle = scores.size() / 2;
    if (scores.size() % 2 == 0) {
        summary.median = (scores[middle - 1] + scores[middle]) / 2;
    } else {
        summary.median = scores[middle];
    }
    summary.mean = summary.total / summary.count;
    summary.best = scores.back();
    summary.spread = scores.back() - scores.front();
    return summary;
}

string engine::renderReport(const Summary &summary) {
    return "OK REPORT count=" + to_string(summary.count) +
        " total=" + to_string(summary.total) + " mean=" + to_string(summary.mean) +
        " median=" + to_string(summary.median) + " best=" + to_string(summary.best) +
        " spread=" + to_string(summary.spread) + " legends=" + to_string(summary.legends);
}

vector<string> engine::renderFilter(const vector<Run> &runs) {
    vector<string> lines = {"OK FILTER count=" + to_string(runs.size())};
    for (const Run &run : runs) {
        lines.push_back("ROW driver=" + run.driver + " car=" + run.car +
            " score=" + to_string(run.score) + " class=" + run.grade);
    }
    return lines;
}

vector<string> engine::renderBoard(const vector<Run> &runs) {
    vector<string> lines = {"OK LEADERBOARD count=" + to_string(runs.size())};
    for (size_t index = 0; index < runs.size(); index += 1) {
        lines.push_back("RANK pos=" + to_string(index + 1) + " driver=" +
            runs[index].driver + " score=" + to_string(runs[index].score));
    }
    return lines;
}
