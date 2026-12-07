#include "app.hpp"

using namespace std;

int median_duration(const vector<Task> &tasks) {
    if (tasks.empty()) {
        return 0;
    }
    vector<int> values;
    for (size_t index = 0; index < tasks.size(); index += 1) {
        values.push_back(tasks[index].duration);
    }
    std::sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    int total = values[middle - 1] + values[middle];
    return total / 2;
}

Stats compute_stats(Store &db) {
    Stats stats;
    vector<int> ids = sort_ids(db);
    vector<Task> tasks;
    for (size_t index = 0; index < ids.size(); index += 1) {
        Task *task = find_task(db, ids[index]);
        if (task != NULL) {
            tasks.push_back(*task);
        }
    }
    for (size_t index = 0; index < tasks.size(); index += 1) {
        Task &task = tasks[index];
        if (task.done) {
            stats.done += 1;
        } else {
            stats.todo += 1;
        }
        stats.duration_sum += task.duration;
        stats.avg_priority += task.priority;
        if (stats.min_deadline < 0 || task.deadline < stats.min_deadline) {
            stats.min_deadline = task.deadline;
        }
    }
    stats.total = static_cast<int>(tasks.size());
    if (stats.total > 0) {
        stats.avg_priority = stats.avg_priority / stats.total;
    }
    stats.median_duration = median_duration(tasks);
    return stats;
}

vector<string> handle_stats(Store &db) {
    Stats stats = compute_stats(db);
    string line = "STATS " + to_string(stats.total) + " " + to_string(stats.todo);
    line += " " + to_string(stats.done) + " " + to_string(stats.duration_sum);
    line += " " + to_string(stats.avg_priority) + " " + to_string(stats.median_duration);
    line += " " + to_string(stats.min_deadline);
    return vector<string>(1, line);
}
