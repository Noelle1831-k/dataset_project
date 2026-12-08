#include "common.h"

const char *dom_status(const Task *task) {
    if (task->spent <= 0) return "OPEN";
    if (task->spent >= task->estimate) return "DONE";
    return "ACTIVE";
}

int64_t dom_progress(const Task *task) {
    if (task->estimate <= 0) return 0;
    int64_t value = task->spent * 10000 / task->estimate;
    return value > 10000 ? 10000 : value;
}

int64_t dom_remaining(const Task *task) {
    return task->spent >= task->estimate ? 0 : task->estimate - task->spent;
}

void dom_init(Task *task, const char *id, const char *title, int priority,
              int64_t estimate) {
    memset(task, 0, sizeof(*task));
    snprintf(task->id, sizeof(task->id), "%s", id);
    snprintf(task->title, sizeof(task->title), "%s", title);
    task->priority = priority;
    task->estimate = estimate;
    task->spent = 0;
}
