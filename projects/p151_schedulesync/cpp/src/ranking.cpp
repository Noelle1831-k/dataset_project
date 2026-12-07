#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

namespace {
bool rankBefore(const Task &a, const Task &b) {
    if (a.priority != b.priority) {
        return a.priority > b.priority;
    }
    if (a.start != b.start) {
        return a.start < b.start;
    }
    if (a.duration != b.duration) {
        return a.duration > b.duration;
    }
    return a.ident < b.ident;
}
}

vector<string> rankTasks(Store &store, long long limit) {
    vector<Task> ordered = store.allTasks();
    sort(ordered.begin(), ordered.end(), rankBefore);
    size_t count = ordered.size();
    if (limit < static_cast<long long>(count)) {
        count = static_cast<size_t>(limit);
    }
    vector<string> lines;
    lines.push_back("RANK " + to_string(count));
    for (size_t index = 0; index < count; index += 1) {
        const Task &task = ordered[index];
        lines.push_back("ITEM " + to_string(index + 1) + " " +
                        to_string(task.ident) + " " +
                        to_string(task.priority) + " " +
                        to_string(task.start));
    }
    return lines;
}
