#include "common.h"

const char *dom_status_name(TaskStatus status) {
    if (status == STATUS_DONE) {
        return "done";
    }
    if (status == STATUS_PLANNED) {
        return "planned";
    }
    return "open";
}

TaskStatus dom_status(const Task *task) {
    if (task->spent >= task->est) {
        return STATUS_DONE;
    }
    if (task->length > 0) {
        return STATUS_PLANNED;
    }
    return STATUS_OPEN;
}

int64_t dom_remaining(const Task *task) {
    return task->est - task->spent;
}

int64_t dom_deadline_limit(const Task *task) {
    return (task->deadline + 1) * DAY_MINUTES;
}

void dom_init_task(Task *task, const char *id, const char *title, int64_t priority,
                   int64_t est, int64_t deadline) {
    memset(task, 0, sizeof(*task));
    strncpy(task->id, id, MAX_ID_LEN);
    strncpy(task->title, title, MAX_TITLE_LEN);
    task->priority = priority;
    task->est = est;
    task->deadline = deadline;
}

void dom_copy_task(Task *dest, const Task *source) {
    memcpy(dest, source, sizeof(Task));
}
