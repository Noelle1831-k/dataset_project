#include "app.hpp"

#include <algorithm>

bool rankLess(const Task &left, const Task &right) {
    if (left.priority != right.priority) {
        return left.priority > right.priority;
    }
    if (left.duration != right.duration) {
        return left.duration > right.duration;
    }
    return left.id < right.id;
}

std::vector<Task> sortedTasks(const Store &db) {
    std::vector<Task> ordered = allTasks(db);
    std::sort(ordered.begin(), ordered.end(), rankLess);
    return ordered;
}

void topK(const Store &db, int limit, std::vector<Task> &out) {
    out.clear();
    std::vector<Task> ordered = sortedTasks(db);
    int index = 0;
    while (index < static_cast<int>(ordered.size()) && index < limit) {
        out.push_back(ordered[index]);
        index += 1;
    }
}
