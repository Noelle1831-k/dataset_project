#include "app.h"

const char *status_name(int code) {
    if (code == STATUS_PLANNED) {
        return "planned";
    }
    if (code == STATUS_DONE) {
        return "done";
    }
    return "pending";
}

void format_task(const Task *task, char *buf, size_t cap) {
    snprintf(buf, cap, "%s %s %lld %lld %lld %lld %lld",
             task->id,
             status_name(task->status),
             task->dur,
             task->prio,
             task->deadline,
             task->start,
             task->end);
}

int count_status(const Store *state, int code) {
    int total = 0;
    int index = 0;
    for (index = 0; index < state->count; index += 1) {
        if (state->tasks[index].status == code) {
            total += 1;
        }
    }
    return total;
}

int collect_sorted(const Store *state, Task *out, int cap) {
    int n = 0;
    int i = 0;
    int j = 0;
    Task key;
    if (state->count < cap) {
        n = state->count;
    } else {
        n = cap;
    }
    for (i = 0; i < n; i += 1) {
        out[i] = state->tasks[i];
    }
    for (i = 1; i < n; i += 1) {
        key = out[i];
        j = i - 1;
        while (j >= 0 && strcmp(out[j].id, key.id) > 0) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = key;
    }
    return n;
}
