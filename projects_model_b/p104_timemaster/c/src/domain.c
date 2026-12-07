#include "common.h"

bool dom_in_range(int64_t value, int64_t lo, int64_t hi) {
    return value >= lo && value <= hi;
}

bool dom_range_ok(const char *field, int64_t value) {
    if (strcmp(field, "day") == 0) {
        return dom_in_range(value, 0, 6);
    }
    if (strcmp(field, "start") == 0) {
        return dom_in_range(value, 0, 1439);
    }
    if (strcmp(field, "dur") == 0) {
        return dom_in_range(value, 1, 720);
    }
    if (strcmp(field, "pri") == 0) {
        return dom_in_range(value, 1, 5);
    }
    return false;
}

const char *dom_state_name(TaskState state) {
    if (state == ST_DONE) {
        return "done";
    }
    if (state == ST_SKIPPED) {
        return "skipped";
    }
    return "pending";
}

bool dom_parse_state(const char *text, TaskState *out) {
    if (strcmp(text, "pending") == 0) {
        *out = ST_PENDING;
        return true;
    }
    if (strcmp(text, "done") == 0) {
        *out = ST_DONE;
        return true;
    }
    if (strcmp(text, "skipped") == 0) {
        *out = ST_SKIPPED;
        return true;
    }
    return false;
}

int64_t dom_end(const Task *task) {
    return task->start + task->dur;
}

bool dom_overlaps(const Task *a, const Task *b) {
    return a->day == b->day && a->start < dom_end(b) && b->start < dom_end(a);
}

Task dom_task_make(const char *id, int64_t day, int64_t start, int64_t dur, int64_t pri) {
    Task task;
    memset(&task, 0, sizeof(task));
    snprintf(task.id, sizeof(task.id), "%s", id);
    task.day = day;
    task.start = start;
    task.dur = dur;
    task.pri = pri;
    task.state = ST_PENDING;
    return task;
}
