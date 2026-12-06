#include "app.hpp"

#include <algorithm>

bool priorityLess(const Task &left, const Task &right) {
    if (left.priority != right.priority) {
        return left.priority > right.priority;
    }
    return left.id < right.id;
}

bool scheduleLess(const Task &left, const Task &right) {
    if (left.priority != right.priority) {
        return left.priority > right.priority;
    }
    if (left.slot != right.slot) {
        return left.slot < right.slot;
    }
    return left.id < right.id;
}

void filterTasks(const Store &db, int minPriority, std::vector<Task> &out) {
    out.clear();
    std::vector<Task> rows = allTasks(db);
    for (std::size_t i = 0; i < rows.size(); ++i) {
        if (rows[i].priority >= minPriority) {
            out.push_back(rows[i]);
        }
    }
    std::sort(out.begin(), out.end(), priorityLess);
}

void plan(const Store &db, std::vector<ScheduleItem> &items, int &makespan) {
    items.clear();
    std::vector<Task> ordered = allTasks(db);
    std::sort(ordered.begin(), ordered.end(), scheduleLess);
    int cursor = 0;
    for (std::size_t i = 0; i < ordered.size(); ++i) {
        int start = cursor > ordered[i].slot ? cursor : ordered[i].slot;
        int end = start + ordered[i].duration;
        ScheduleItem item;
        item.id = ordered[i].id;
        item.start = start;
        item.end = end;
        items.push_back(item);
        cursor = end;
    }
    makespan = cursor;
}

bool overlapping(const Task &left, const Task &right) {
    int leftEnd = left.slot + left.duration;
    int rightEnd = right.slot + right.duration;
    if (left.slot < rightEnd && right.slot < leftEnd) {
        return true;
    }
    return false;
}

int overlapPairs(const Store &db) {
    std::vector<Task> tasks = allTasks(db);
    int total = 0;
    int i = 0;
    while (i < static_cast<int>(tasks.size())) {
        int j = i + 1;
        while (j < static_cast<int>(tasks.size())) {
            if (overlapping(tasks[i], tasks[j])) {
                total += 1;
            }
            j += 1;
        }
        i += 1;
    }
    return total;
}
