#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

namespace {
bool overlaps(const Task &task, long long begin, long long end) {
    if (begin >= end) {
        return false;
    }
    return task.start < end && task.finish() > begin;
}
}

vector<Task> selectTasks(Store &store, long long begin, long long end,
                         int minPriority, bool hasMinimum) {
    vector<Task> chosen;
    for (const Task &task : store.allTasks()) {
        if (!overlaps(task, begin, end)) {
            continue;
        }
        if (hasMinimum && task.priority < minPriority) {
            continue;
        }
        chosen.push_back(task);
    }
    sort(chosen.begin(), chosen.end(), [](const Task &a, const Task &b) {
        if (a.start != b.start) {
            return a.start < b.start;
        }
        return a.ident < b.ident;
    });
    return chosen;
}

vector<string> queryTasks(Store &store, long long begin, long long end,
                          int minPriority, bool hasMinimum) {
    vector<Task> rows = selectTasks(store, begin, end, minPriority,
                                    hasMinimum);
    vector<string> lines;
    lines.push_back("RESULT " + to_string(rows.size()));
    for (const Task &task : rows) {
        lines.push_back("TASK " + to_string(task.ident) + " " + task.title +
                        " " + to_string(task.priority) + " " +
                        to_string(task.start) + " " +
                        to_string(task.duration) + " " + task.tag);
    }
    return lines;
}
