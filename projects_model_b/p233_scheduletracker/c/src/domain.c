#include "common.h"

void dom_make_task(Task *task, int64_t task_id, const char *name, int64_t start,
                   int64_t duration, int64_t priority) {
    size_t length = strlen(name);
    if (length >= NAME_LEN) {
        length = NAME_LEN - 1;
    }
    task->task_id = task_id;
    memcpy(task->name, name, length);
    task->name[length] = '\0';
    task->start = start;
    task->duration = duration;
    task->priority = priority;
}

void dom_build_update(Task *task, const Task *previous, int64_t start,
                      int64_t duration, int64_t priority) {
    *task = *previous;
    task->start = start;
    task->duration = duration;
    task->priority = priority;
}

const char *dom_priority_label(int64_t priority) {
    if (priority >= 5) return "CRITICAL";
    if (priority >= 4) return "HIGH";
    if (priority >= 3) return "NORMAL";
    if (priority >= 2) return "LOW";
    return "MINIMAL";
}

int64_t dom_finish(const Task *task) {
    return task->start + task->duration;
}

int64_t dom_score(const Task *task) {
    return task->priority * 1000 + task->duration * 10 - task->start / 10;
}

bool dom_overlaps(const Task *left, const Task *right) {
    return left->start < dom_finish(right) && right->start < dom_finish(left);
}
