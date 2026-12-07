#include "common.h"

bool dom_valid_slot(int duration, int start) {
    return duration >= MIN_DURATION && duration <= MAX_DURATION &&
           start >= 0 && start < DAY_MINUTES && start + duration <= DAY_MINUTES;
}

bool dom_make_task(const char *id, const char *title, int priority,
                   int duration, int start, Task *out) {
    if (priority < MIN_PRIORITY || priority > MAX_PRIORITY ||
        !dom_valid_slot(duration, start)) {
        return false;
    }
    memset(out, 0, sizeof(*out));
    snprintf(out->id, sizeof(out->id), "%s", id);
    snprintf(out->title, sizeof(out->title), "%s", title);
    out->priority = priority;
    out->duration = duration;
    out->start = start;
    out->status = 0;
    out->progress = 0;
    return true;
}

int dom_end(const Task *task) {
    return task->start + task->duration;
}

int dom_score(const Task *task) {
    int base = task->progress * (6 - task->priority);
    return base + (task->status == 1 ? 50 : 0);
}

const char *dom_status_name(int status) {
    return status == 1 ? "DONE" : "OPEN";
}

bool dom_parse_status(const char *text, int *status) {
    char upper[16];
    lex_upper_copy(text, upper, sizeof(upper));
    if (strcmp(upper, "OPEN") == 0) {
        *status = 0;
        return true;
    }
    if (strcmp(upper, "DONE") == 0) {
        *status = 1;
        return true;
    }
    return false;
}
