#include "common.hpp"

using namespace std;
using namespace engine;

MetricSummary Metrics::compute(const vector<Task> &tasks) {
    MetricSummary stats;
    stats.count = static_cast<int>(tasks.size());
    vector<int> scores;
    for (const Task &task : tasks) {
        if (task.status == TaskStatus::Done) ++stats.done;
        stats.totalDuration += task.duration;
        scores.push_back(static_cast<int>(scoreOf(task)));
    }
    if (stats.count == 0) {
        return stats;
    }
    sort(scores.begin(), scores.end());
    size_t middle = scores.size() / 2;
    stats.medianScore = scores[middle];
    if (scores.size() % 2 == 0) {
        stats.medianScore = (scores[middle - 1] + scores[middle]) / 2;
    }
    int rank = ((stats.count * 90 + 99) / 100) - 1;
    rank = max(0, min(rank, stats.count - 1));
    stats.p90Score = scores[static_cast<size_t>(rank)];
    i64 total = 0;
    for (int value : scores) total += value;
    stats.meanScore = static_cast<int>(total / stats.count);
    stats.open = stats.count - stats.done;
    stats.completionBp = stats.done * 10000 / stats.count;
    return stats;
}

string Metrics::renderReport(const MetricSummary &stats) {
    return "REPORT count=" + to_string(stats.count) +
           " open=" + to_string(stats.open) + " done=" + to_string(stats.done) +
           " total_duration=" + to_string(stats.totalDuration) +
           " mean_score=" + to_string(stats.meanScore) +
           " median_score=" + to_string(stats.medianScore) +
           " p90_score=" + to_string(stats.p90Score) +
           " completion_bp=" + to_string(stats.completionBp);
}

string Metrics::taskRow(const Task &task) {
    return "ROW " + task.id + " " + task.title + " " + to_string(task.priority) +
           " " + to_string(task.duration) + " " + to_string(task.start) + " " +
           to_string(task.endMinute()) + " " + statusName(task.status) + " " +
           to_string(task.progress) + " " + to_string(scoreOf(task));
}

vector<string> Metrics::renderRows(const vector<Task> &tasks) {
    vector<string> lines{"FILTER total=" + to_string(tasks.size())};
    for (const Task &task : tasks) {
        lines.push_back(taskRow(task));
    }
    return lines;
}

vector<string> Metrics::renderLeaderboard(const vector<Task> &tasks) {
    vector<string> lines{"LEADERBOARD n=" + to_string(tasks.size())};
    for (size_t index = 0; index < tasks.size(); ++index) {
        lines.push_back("RANK " + to_string(index + 1) + " " + tasks[index].id +
                        " " + to_string(scoreOf(tasks[index])));
    }
    return lines;
}
