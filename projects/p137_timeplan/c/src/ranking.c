#include "app.h"

int compare_tasks(const void *left_ptr, const void *right_ptr) {
    const Task *left = (const Task *)left_ptr;
    const Task *right = (const Task *)right_ptr;
    if (left->priority != right->priority) {
        return left->priority > right->priority ? -1 : 1;
    }
    if (left->deadline != right->deadline) {
        return left->deadline < right->deadline ? -1 : 1;
    }
    if (left->duration != right->duration) {
        return left->duration < right->duration ? -1 : 1;
    }
    if (left->id == right->id) {
        return 0;
    }
    return left->id < right->id ? -1 : 1;
}

int schedule_order(const Store *store, Task *ordered) {
    int count = 0;
    int index = 0;
    while (index < store->task_count) {
        if (!store->tasks[index].done) {
            ordered[count] = store->tasks[index];
            count += 1;
        }
        index += 1;
    }
    qsort(ordered, (size_t)count, sizeof(Task), compare_tasks);
    return count;
}
