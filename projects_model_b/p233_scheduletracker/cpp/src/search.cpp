#include "common.hpp"

using namespace std;
using namespace engine;

vector<Task> search::filter_tasks(const vector<Task> &tasks, i64 from,
                                  i64 to, i64 min_priority) {
    vector<Task> selected;
    for (const Task &task : tasks) {
        if (task.start >= to || task.finish() <= from) {
            continue;
        }
        if (task.priority < min_priority) {
            continue;
        }
        selected.push_back(task);
    }
    std::sort(selected.begin(), selected.end(), [](const Task &left, const Task &right) {
        if (left.start != right.start) return left.start < right.start;
        if (left.priority != right.priority) return left.priority > right.priority;
        if (left.duration != right.duration) return left.duration > right.duration;
        return left.task_id < right.task_id;
    });
    return selected;
}

vector<Task> search::leaderboard(const vector<Task> &tasks, i64 limit) {
    vector<Task> ranked = tasks;
    std::sort(ranked.begin(), ranked.end(), [](const Task &left, const Task &right) {
        if (left.score() != right.score()) return left.score() > right.score();
        if (left.priority != right.priority) return left.priority > right.priority;
        if (left.duration != right.duration) return left.duration > right.duration;
        if (left.start != right.start) return left.start < right.start;
        return left.task_id < right.task_id;
    });
    if (limit == 0 || ranked.empty()) {
        return vector<Task>();
    }
    size_t wanted = static_cast<size_t>(limit);
    if (wanted > ranked.size()) {
        wanted = ranked.size();
    }
    return vector<Task>(ranked.begin(), ranked.begin() + static_cast<long>(wanted));
}

bool search::best_task(const vector<Task> &tasks, Task &result) {
    vector<Task> top = leaderboard(tasks, 1);
    if (top.empty()) {
        return false;
    }
    result = top[0];
    return true;
}

vector<string> search::render_filter(const vector<Task> &tasks) {
    vector<string> lines;
    lines.push_back("RESULT " + to_string(tasks.size()));
    for (const Task &task : tasks) {
        lines.push_back("TASK " + to_string(task.task_id) + " " + task.name + " " +
                        to_string(task.start) + " " + to_string(task.duration) + " " +
                        to_string(task.priority));
    }
    return lines;
}

vector<string> search::render_leaderboard(const vector<Task> &tasks) {
    vector<string> lines;
    lines.push_back("LEADERBOARD " + to_string(tasks.size()));
    i64 position = 1;
    for (const Task &task : tasks) {
        lines.push_back("RANK " + to_string(position) + " " + to_string(task.task_id) +
                        " " + task.name + " " + to_string(task.score()));
        position += 1;
    }
    return lines;
}
