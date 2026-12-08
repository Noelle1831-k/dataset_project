#include "common.hpp"
using namespace std;
using namespace engine;

string engine::met_task_line(const Task &task) {
    return "TASK id=" + task.id + " pri=" + to_string(task.pri) + " start=" + to_string(task.start) +
           " dur=" + to_string(task.dur) + " done=" + to_string(task.done) +
           " score=" + to_string(dom_score(task));
}

string engine::met_report(const Registry &registry) {
    vector<Task> tasks;
    for (const auto &entry : registry.tasks) tasks.push_back(entry.second);
    Counts counts = registry.counters();
    int duration = 0;
    vector<int> scores;
    for (const Task &task : tasks) {
        duration += task.dur;
        scores.push_back(dom_score(task));
    }
    sort(scores.begin(), scores.end());
    int average = 0;
    int median = 0;
    int p90 = 0;
    if (counts.total > 0) {
        i64 sum = 0;
        for (int value : scores) sum += value;
        average = static_cast<int>(sum / counts.total);
        median = scores[static_cast<size_t>((counts.total - 1) / 2)];
        p90 = scores[static_cast<size_t>(((counts.total - 1) * 9) / 10)];
    }
    string earliest = "-";
    string latest = "-";
    int earliest_start = 0;
    int latest_start = 0;
    for (const Task &task : tasks) {
        if (earliest == "-" || task.start < earliest_start ||
            (task.start == earliest_start && task.id < earliest)) {
            earliest = task.id;
            earliest_start = task.start;
        }
        if (latest == "-" || task.start > latest_start ||
            (task.start == latest_start && task.id < latest)) {
            latest = task.id;
            latest_start = task.start;
        }
    }
    return "REPORT count=" + to_string(counts.total) + " pending=" + to_string(counts.pending) +
           " done=" + to_string(counts.done) + " dur_total=" + to_string(duration) +
           " avg_score=" + to_string(average) + " median_score=" + to_string(median) +
           " p90_score=" + to_string(p90) + " earliest=" + earliest + " latest=" + latest;
}
