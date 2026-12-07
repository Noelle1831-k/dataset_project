#include "app.hpp"
#include <algorithm>

namespace ranking {
int pressure(const Task &task) {
    int slack = task.deadline - task.duration;
    if (slack < 0) {
        return 0;
    }
    return slack;
}

int compare_tasks(const Task &left, const Task &right) {
    if (left.priority != right.priority) {
        return left.priority > right.priority ? -1 : 1;
    }
    if (left.deadline != right.deadline) {
        return left.deadline < right.deadline ? -1 : 1;
    }
    if (left.duration != right.duration) {
        return left.duration < right.duration ? -1 : 1;
    }
    if (left.tid != right.tid) {
        return left.tid < right.tid ? -1 : 1;
    }
    return 0;
}

void sort_tasks(std::vector<Task> &tasks) {
    std::sort(tasks.begin(), tasks.end(), [](const Task &left, const Task &right) {
        return compare_tasks(left, right) < 0;
    });
}

std::vector<Task> top_tasks(std::vector<Task> tasks, int limit) {
    if (limit <= 0) {
        return std::vector<Task>();
    }
    sort_tasks(tasks);
    if (static_cast<int>(tasks.size()) > limit) {
        tasks.resize(static_cast<std::size_t>(limit));
    }
    return tasks;
}
}
