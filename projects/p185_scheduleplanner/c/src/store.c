#include "app.h"

Task make_task(const char *id, long long dur, long long prio, long long deadline) {
    Task task;
    memset(&task, 0, sizeof(Task));
    strncpy(task.id, id, sizeof(task.id) - 1);
    task.id[sizeof(task.id) - 1] = '\0';
    task.dur = dur;
    task.prio = prio;
    task.deadline = deadline;
    task.status = STATUS_PENDING;
    task.start = -1;
    task.end = -1;
    task.progress = 0;
    return task;
}

Store *store_new(void) {
    Store *state = (Store *)malloc(sizeof(Store));
    if (state == NULL) {
        return NULL;
    }
    memset(state, 0, sizeof(Store));
    state->count = 0;
    state->hist_head = 0;
    state->hist_count = 0;
    return state;
}

void store_free(Store *state) {
    free(state);
}

int find_index(const Store *state, const char *id) {
    int index = 0;
    while (index < state->count) {
        if (strcmp(state->tasks[index].id, id) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

Task *at(Store *state, int index) {
    return &state->tasks[index];
}

int append_task(Store *state, Task task) {
    if (state->count >= MAX_TASKS) {
        return -1;
    }
    state->tasks[state->count] = task;
    state->count += 1;
    return state->count - 1;
}

bool remove_at(Store *state, int index) {
    int pos = index;
    while (pos + 1 < state->count) {
        state->tasks[pos] = state->tasks[pos + 1];
        pos += 1;
    }
    if (state->count <= 0) {
        return false;
    }
    state->count -= 1;
    return true;
}

void snapshot_store(const Store *state, Snapshot *snap) {
    int i = 0;
    snap->count = state->count;
    for (i = 0; i < state->count; i += 1) {
        snap->tasks[i] = state->tasks[i];
    }
}

void restore_store(Store *state, const Snapshot *snap) {
    int i = 0;
    state->count = snap->count;
    for (i = 0; i < snap->count; i += 1) {
        state->tasks[i] = snap->tasks[i];
    }
}
