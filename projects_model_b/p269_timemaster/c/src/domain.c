#include "common.h"

static bool ascii_alpha(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

bool dom_id_valid(const char *value) {
    size_t index;
    size_t length;
    if (value == NULL) {
        return false;
    }
    length = strlen(value);
    if (length < 1 || length > 16 || !ascii_alpha(value[0])) {
        return false;
    }
    for (index = 0; index < length; ++index) {
        char ch = value[index];
        if (!ascii_alpha(ch) && !(ch >= '0' && ch <= '9') &&
            ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool dom_name_valid(const char *value) {
    size_t index;
    size_t length;
    if (value == NULL) {
        return false;
    }
    length = strlen(value);
    if (length < 1 || length > 24) {
        return false;
    }
    for (index = 0; index < length; ++index) {
        unsigned char ch = (unsigned char)value[index];
        if (ch < 33 || ch > 126) {
            return false;
        }
    }
    return true;
}

FaultCode dom_task_init(Task *task, const char *tid, const char *name,
                        int64_t duration, int64_t priority,
                        int64_t deadline, int64_t seq) {
    if (!dom_id_valid(tid) || !dom_name_valid(name)) {
        return FC_ARG;
    }
    if (duration < 1 || duration > 600 || priority < 1 || priority > 9 ||
        deadline < 0 || deadline > 10000) {
        return FC_ARG;
    }
    memset(task, 0, sizeof(*task));
    strncpy(task->tid, tid, MAX_TID - 1);
    strncpy(task->name, name, MAX_NAME - 1);
    task->duration = duration;
    task->priority = priority;
    task->deadline = deadline;
    task->seq = seq;
    return FC_NONE;
}

const char *dom_status(const Task *task) {
    if (task->progress >= task->duration) {
        return TASK_DONE;
    }
    if (task->progress > 0) {
        return TASK_ACTIVE;
    }
    return TASK_PENDING;
}

int64_t dom_score(const Task *task) {
    int64_t worked = task->progress < task->duration
        ? task->progress : task->duration;
    int64_t ratio = worked * 10000 / task->duration;
    return task->priority * 1000 + ratio / 10;
}

int64_t dom_effective_deadline(const Task *task) {
    return task->deadline == 0 ? NO_DEADLINE : task->deadline;
}

void dom_copy(Task *target, const Task *source) {
    *target = *source;
}
