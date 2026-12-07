#include "common.h"

int dom_valid_status(const char *status) {
    return strcmp(status, "TODO") == 0 || strcmp(status, "DOING") == 0 ||
           strcmp(status, "REVIEW") == 0 || strcmp(status, "DONE") == 0;
}

int dom_valid_transition(const char *current, const char *target) {
    if (strcmp(current, target) == 0) return 0;
    if (strcmp(current, "TODO") == 0) return strcmp(target, "DOING") == 0;
    if (strcmp(current, "DOING") == 0) {
        return strcmp(target, "TODO") == 0 || strcmp(target, "REVIEW") == 0;
    }
    if (strcmp(current, "REVIEW") == 0) {
        return strcmp(target, "DOING") == 0 || strcmp(target, "DONE") == 0;
    }
    if (strcmp(current, "DONE") == 0) return strcmp(target, "REVIEW") == 0;
    return 0;
}

Task dom_build_task(const char *id, const char *owner, int64_t priority, int64_t points, int64_t due) {
    Task task;
    memset(&task, 0, sizeof(task));
    strncpy(task.id, id, sizeof(task.id) - 1);
    strncpy(task.owner, owner, sizeof(task.owner) - 1);
    task.priority = priority;
    task.points = points;
    task.due = due;
    strcpy(task.status, "TODO");
    return task;
}

void dom_render_task(const Task *task, char out[LINE_MAX_LEN]) {
    snprintf(out, LINE_MAX_LEN, "TASK %s %s %" PRId64 " %" PRId64 " %" PRId64 " %s",
             task->id, task->owner, task->priority, task->points, task->due, task->status);
}
