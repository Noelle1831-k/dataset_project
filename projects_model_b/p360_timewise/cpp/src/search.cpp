#include "common.hpp"

using namespace std;
using namespace engine;

bool matches(const Task& task, const string& status, int low, int high) {
    if (status != "ALL" && task.status() != status) return false;
    return task.priority >= low && task.priority <= high;
}

vector<Task> engine::filter_tasks(const vector<Task>& tasks, const string& status,
                                   int low, int high, int limit) {
    vector<Task> selected;
    for (const Task& task : tasks) {
        if (matches(task, status, low, high)) selected.push_back(task);
    }
    sort(selected.begin(), selected.end(), [](const Task& left, const Task& right) {
        if (left.priority != right.priority) return left.priority > right.priority;
        if (left.progress_bps() != right.progress_bps()) {
            return left.progress_bps() > right.progress_bps();
        }
        return left.id < right.id;
    });
    if (selected.size() > static_cast<size_t>(limit)) {
        selected.resize(static_cast<size_t>(limit));
    }
    return selected;
}
