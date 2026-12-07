#include "common.hpp"
using namespace std;
using namespace engine;

static i64 median_of(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

Stats engine::analyze(const Registry &registry) {
    Stats stats;
    vector<i64> spent_values;
    for (const Task &task : registry.all()) {
        stats.count += 1;
        stats.total_est += task.est;
        stats.total_spent += task.spent;
        spent_values.push_back(task.spent);
        Status status = task_status(task);
        if (status == Status::Done) {
            stats.done += 1;
        } else if (status == Status::Planned) {
            stats.planned += 1;
        } else {
            stats.open += 1;
        }
        if (!stats.has_top || task.priority > stats.top.priority ||
            (task.priority == stats.top.priority && task.spent > stats.top.spent) ||
            (task.priority == stats.top.priority && task.spent == stats.top.spent && task.id < stats.top.id)) {
            stats.top = task;
            stats.has_top = true;
        }
    }
    stats.mean = stats.count > 0 ? stats.total_spent / stats.count : 0;
    stats.median = median_of(spent_values);
    stats.util = stats.total_est > 0 ? (stats.total_spent * 10000) / stats.total_est : 0;
    stats.completion = stats.count > 0 ? (stats.done * 10000) / stats.count : 0;
    return stats;
}

string engine::render_task(const Task &task) {
    return "TASK id=" + task.id + " title=" + task.title + " priority=" + to_string(task.priority) +
           " est=" + to_string(task.est) + " spent=" + to_string(task.spent) +
           " status=" + status_name(task_status(task)) + " deadline=" + to_string(task.deadline) +
           " start=" + to_string(task.start) + " len=" + to_string(task.length);
}

vector<string> engine::render(const Stats &stats) {
    string top_id = stats.has_top ? stats.top.id : "-";
    i64 top_priority = stats.has_top ? stats.top.priority : 0;
    i64 top_spent = stats.has_top ? stats.top.spent : 0;
    return {
        "REPORT count=" + to_string(stats.count) + " done=" + to_string(stats.done) +
            " planned=" + to_string(stats.planned) + " open=" + to_string(stats.open),
        "REPORT total_est=" + to_string(stats.total_est) + " total_spent=" + to_string(stats.total_spent) +
            " mean=" + to_string(stats.mean) + " median=" + to_string(stats.median) +
            " util_bp=" + to_string(stats.util) + " completion_bp=" + to_string(stats.completion),
        "REPORT top=" + top_id + " priority=" + to_string(top_priority) + " spent=" + to_string(top_spent),
    };
}
