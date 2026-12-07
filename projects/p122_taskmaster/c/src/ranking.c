#include "app.h"

int ranking_pressure(const Task *task) {
    int slack = task->deadline - task->duration;
    if (slack < 0) {
        return 0;
    }
    return slack;
}

int ranking_compare(const Task *left, const Task *right) {
    if (left->priority != right->priority) {
        return left->priority > right->priority ? -1 : 1;
    }
    if (left->deadline != right->deadline) {
        return left->deadline < right->deadline ? -1 : 1;
    }
    if (left->duration != right->duration) {
        return left->duration < right->duration ? -1 : 1;
    }
    if (left->tid != right->tid) {
        return left->tid < right->tid ? -1 : 1;
    }
    return 0;
}

void ranking_sort_ptrs(Task **items, int count) {
    int index = 1;
    while (index < count) {
        Task *value = items[index];
        int position = index - 1;
        while (position >= 0) {
            if (ranking_compare(items[position], value) <= 0) {
                break;
            }
            items[position + 1] = items[position];
            position -= 1;
        }
        items[position + 1] = value;
        index += 1;
    }
}
